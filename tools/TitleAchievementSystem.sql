-- Run with sqlcmd -b -d SRO_VT_SHARD -i tools/TitleAchievementSystem.sql from repository root.
SET XACT_ABORT ON;
IF SCHEMA_ID('TA') IS NULL EXEC('CREATE SCHEMA TA AUTHORIZATION dbo');
GO
BEGIN TRAN;
IF OBJECT_ID('TA.Title') IS NULL CREATE TABLE TA.Title(ID int PRIMARY KEY, Minutes int NOT NULL, Opt int NOT NULL, Value int NOT NULL);
IF OBJECT_ID('TA.Achievement') IS NULL CREATE TABLE TA.Achievement(ID int PRIMARY KEY,UnlockLevel int NOT NULL,Reward int REFERENCES TA.Title,Starts date NOT NULL,Ends date NOT NULL);
IF OBJECT_ID('TA.ConditionDef') IS NULL CREATE TABLE TA.ConditionDef(ID int PRIMARY KEY,Ach int NOT NULL REFERENCES TA.Achievement,Goal bigint NOT NULL CHECK(Goal>0),Kind int NOT NULL,Target int NOT NULL);
IF OBJECT_ID('TA.Player') IS NULL CREATE TABLE TA.Player(CharID int PRIMARY KEY, ActiveID int NOT NULL DEFAULT 0, Rev bigint NOT NULL DEFAULT 0, MaxLv int NOT NULL DEFAULT 0);
IF OBJECT_ID('TA.Owned') IS NULL CREATE TABLE TA.Owned(CharID int NOT NULL,TitleID int NOT NULL REFERENCES TA.Title,Expires datetime2,PRIMARY KEY(CharID,TitleID));
IF OBJECT_ID('TA.Progress') IS NULL CREATE TABLE TA.Progress(CharID int NOT NULL,RuleID int NOT NULL REFERENCES TA.ConditionDef,Amount bigint NOT NULL CHECK(Amount>=0),PRIMARY KEY(CharID,RuleID));
IF OBJECT_ID('TA.Completed') IS NULL CREATE TABLE TA.Completed(CharID int NOT NULL,Ach int NOT NULL REFERENCES TA.Achievement,Completed datetime2 NOT NULL DEFAULT SYSUTCDATETIME(),PRIMARY KEY(CharID,Ach));
IF OBJECT_ID('TA.EventResult') IS NULL CREATE TABLE TA.EventResult(
 Kind int NOT NULL CHECK(Kind IN (19,22)), EventID bigint NOT NULL CHECK(EventID>0),
 CharID int NOT NULL, Recorded datetime2 NOT NULL DEFAULT SYSUTCDATETIME(),
 PRIMARY KEY(Kind,EventID,CharID));
COMMIT;
GO
:r tools/TitleData.sql
CREATE OR ALTER PROCEDURE TA.ApplyEvent @CharID int,@Level int,@Kind int=-1,@Target int=0,@Amount bigint=0
AS
BEGIN
 SET NOCOUNT ON;
 SET XACT_ABORT ON;
 IF @CharID<=0 OR @Level NOT BETWEEN 1 AND 255 OR @Kind NOT IN(-2,-1,0,1,6,8,10,17,19,20,21,22) OR @Amount<0
    THROW 51001,'Invalid title event',1;
 DECLARE @now datetime2=SYSUTCDATETIME(),@lock int,@key nvarchar(80)=CONCAT('TA:',@CharID),@result int=1;
 DECLARE @out table(K int,I int,V bigint,A bigint);
 BEGIN TRAN;
 EXEC @lock=sys.sp_getapplock @Resource=@key,@LockMode='Exclusive',@LockOwner='Transaction',@LockTimeout=3000;
 IF @lock<0 THROW 51002,'Title lock timeout',1;
 IF NOT EXISTS(SELECT 1 FROM TA.Player WHERE CharID=@CharID)
   INSERT TA.Player(CharID) VALUES(@CharID);
 UPDATE TA.Player SET MaxLv=IIF(MaxLv<@Level,@Level,MaxLv),Rev=Rev+1 WHERE CharID=@CharID;
 SELECT @Level=MaxLv FROM TA.Player WHERE CharID=@CharID;
 DELETE TA.Owned WHERE CharID=@CharID AND Expires<=@now;
 UPDATE TA.Player SET ActiveID=0 WHERE CharID=@CharID AND ActiveID<>0 AND NOT EXISTS
  (SELECT 1 FROM TA.Owned WHERE CharID=@CharID AND TitleID=ActiveID);
 ;WITH eligible AS (
 SELECT r.ID,r.Goal,CASE WHEN r.Kind=8 THEN CONVERT(bigint,1) ELSE @Amount END AS Delta
 FROM TA.ConditionDef r JOIN TA.Achievement a ON a.ID=r.Ach
 WHERE @Level>=a.UnlockLevel AND CONVERT(date,@now) BETWEEN a.Starts AND a.Ends
 AND ((r.Kind=8 AND @Level>=r.Target) OR (r.Kind=@Kind AND r.Kind<>8 AND @Amount>0 AND r.Target>=0 AND r.Target=@Target))
 AND NOT EXISTS(SELECT 1 FROM TA.Completed WHERE CharID=@CharID AND Ach=a.ID))
 MERGE TA.Progress AS p USING eligible AS e ON p.CharID=@CharID AND p.RuleID=e.ID
 WHEN MATCHED AND p.Amount<e.Goal THEN UPDATE SET Amount=CASE WHEN e.Delta>=e.Goal-p.Amount THEN e.Goal ELSE p.Amount+e.Delta END
 WHEN NOT MATCHED THEN INSERT VALUES(@CharID,e.ID,IIF(e.Delta>=e.Goal,e.Goal,e.Delta));
 DECLARE @new table(Ach int);
 INSERT TA.Completed(CharID,Ach) OUTPUT inserted.Ach INTO @new
 SELECT @CharID,r.Ach FROM TA.ConditionDef r LEFT JOIN TA.Progress p ON p.CharID=@CharID AND p.RuleID=r.ID
 WHERE NOT EXISTS(SELECT 1 FROM TA.Completed WHERE CharID=@CharID AND Ach=r.Ach)
 GROUP BY r.Ach HAVING MIN(CASE WHEN p.Amount>=r.Goal THEN 1 ELSE 0 END)=1;
 INSERT TA.Owned(CharID,TitleID,Expires)
 SELECT DISTINCT @CharID,t.ID,CASE WHEN t.Minutes>0 THEN DATEADD(minute,t.Minutes,@now) END
 FROM @new n JOIN TA.Achievement a ON a.ID=n.Ach JOIN TA.Title t ON t.ID=a.Reward
 WHERE NOT EXISTS(SELECT 1 FROM TA.Owned WHERE CharID=@CharID AND TitleID=t.ID);
 IF @Kind=-2
 BEGIN
   IF @Target=0 OR EXISTS(SELECT 1 FROM TA.Owned WHERE CharID=@CharID AND TitleID=@Target)
      UPDATE TA.Player SET ActiveID=@Target WHERE CharID=@CharID;
   ELSE SET @result=3;
 END
 INSERT @out SELECT 0,ActiveID,Rev,@result FROM TA.Player WHERE CharID=@CharID;
 INSERT @out SELECT 1,TitleID,ISNULL(DATEDIFF_BIG(second,@now,Expires),-1),0 FROM TA.Owned WHERE CharID=@CharID;
 INSERT @out SELECT 2,RuleID,Amount,0 FROM TA.Progress WHERE CharID=@CharID;
 INSERT @out SELECT 3,Ach,1,0 FROM TA.Completed WHERE CharID=@CharID;
 INSERT @out SELECT 4,ID,1,0 FROM TA.Achievement WHERE UnlockLevel<=@Level AND CONVERT(date,@now) BETWEEN Starts AND Ends;
 COMMIT;
 SELECT K,I,V,A FROM @out ORDER BY K,I;
END
GO
-- Only the server that owns the final match/delivery result should call this.
CREATE OR ALTER PROCEDURE TA.RecordResult @Kind int,@EventID bigint,@CharID int
AS
BEGIN
 SET NOCOUNT ON;
 SET XACT_ABORT ON;
 IF @Kind NOT IN(19,22) OR @EventID<=0 OR @CharID<=0 OR
    @Kind IS NULL OR @EventID IS NULL OR @CharID IS NULL
   THROW 51120,'Invalid final result',1;
 DECLARE @level int;
 SELECT @level=MaxLevel FROM dbo._Char WHERE CharID=@CharID;
 IF ISNULL(@level,0)<1 THROW 51121,'Unknown character',1;
 BEGIN TRAN;
 IF NOT EXISTS(SELECT 1 FROM TA.EventResult WITH(UPDLOCK,HOLDLOCK)
               WHERE Kind=@Kind AND EventID=@EventID AND CharID=@CharID)
 BEGIN
    INSERT TA.EventResult(Kind,EventID,CharID) VALUES(@Kind,@EventID,@CharID);
    DECLARE @snapshot table(K int,I int,V bigint,A bigint);
    INSERT @snapshot EXEC TA.ApplyEvent @CharID,@level,@Kind,0,1;
 END
 COMMIT;
END
GO

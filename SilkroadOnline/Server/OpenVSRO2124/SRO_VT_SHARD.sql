CREATE TABLE $(Fixture)._CharCOS(ID int PRIMARY KEY);
CREATE TABLE $(Fixture)._InvCOS(COSID int,ItemID bigint);
CREATE TABLE $(Fixture)._ItemPool(ItemID bigint,InUse bit);
CREATE TABLE $(Fixture)._RentItemInfo(nItemDBID bigint);
CREATE TABLE $(Fixture)._Guild(ID int PRIMARY KEY);
CREATE TABLE $(Fixture)._GPHistory(ID int PRIMARY KEY,GuildID int);
CREATE TABLE $(Fixture)._Char(CharID int,CharName16 varchar(64));
CREATE TABLE $(Fixture)._CharTrijob(CharID int,JobType tinyint,[Level] tinyint,Exp int,Contribution int,Reward int);
GO
SET NOCOUNT ON;
DECLARE @r int;
INSERT $(Fixture)._CharCOS VALUES(1),(2),(3);
INSERT $(Fixture)._InvCOS VALUES(2,22),(3,33),(4,44);
INSERT $(Fixture)._ItemPool VALUES(22,1),(44,1);
INSERT $(Fixture)._RentItemInfo VALUES(22),(33),(44);
EXEC @r=$(Fixture)._ClearCOSInvItems 99;
IF @r<>-1 RAISERROR('missing COS',16,1);
EXEC @r=$(Fixture)._ClearCOSInvItems 1;
IF @r<>1 RAISERROR('empty COS',16,1);
EXEC @r=$(Fixture)._ClearCOSInvItems 2;
IF @r<>1 OR EXISTS(SELECT 1 FROM $(Fixture)._ItemPool WHERE ItemID=22 AND InUse=1) RAISERROR('pool',16,1);
EXEC @r=$(Fixture)._ClearCOSInvItems 3;
IF @r<>1 OR (SELECT COUNT(*) FROM $(Fixture)._InvCOS)<>1 OR
   (SELECT COUNT(*) FROM $(Fixture)._RentItemInfo)<>1 OR
   NOT EXISTS(SELECT 1 FROM $(Fixture)._InvCOS WHERE COSID=4 AND ItemID=44) RAISERROR('orphan',16,1);
INSERT $(Fixture)._Guild VALUES (1),(2);
INSERT $(Fixture)._GPHistory VALUES (20000,2);
EXEC @r=$(Fixture)._DeleteGPHistory 99;
IF @r<>-1 RAISERROR('missing guild',16,1);
DECLARE @n int=0;
WHILE @n<=10100
BEGIN
    DELETE $(Fixture)._GPHistory WHERE GuildID=1;
    ;WITH nums AS (SELECT 1 AS i UNION ALL SELECT i+1 FROM nums WHERE i<@n)
    INSERT $(Fixture)._GPHistory SELECT i,1 FROM nums WHERE i<=@n OPTION(MAXRECURSION 0);
    EXEC @r=$(Fixture)._DeleteGPHistory 1;
    IF @r<>CASE WHEN @n=0 THEN -2 WHEN @n<=100 THEN 0 ELSE @n-100 END
       OR (SELECT COUNT(*) FROM $(Fixture)._GPHistory WHERE GuildID=1)<>CASE WHEN @n<=100 THEN @n ELSE 100 END
       OR EXISTS(SELECT 1 FROM $(Fixture)._GPHistory WHERE GuildID=1 AND ID<=@n-100)
       OR NOT EXISTS(SELECT 1 FROM $(Fixture)._GPHistory WHERE GuildID=2) RAISERROR('GP retention',16,1);
    EXEC @r=$(Fixture)._DeleteGPHistory 1;
    IF @r<>CASE WHEN @n=0 THEN -2 ELSE 0 END RAISERROR('GP repeat',16,1);
    SET @n=CASE @n WHEN 0 THEN 100 WHEN 100 THEN 101 WHEN 101 THEN 255 WHEN 255 THEN 256 WHEN 256 THEN 10100 ELSE 10101 END;
END
INSERT $(Fixture)._Char VALUES(1,'one'),(2,'two');
INSERT $(Fixture)._CharTrijob VALUES(1,1,1,0,0,0);
DECLARE @out table(v int);
INSERT @out EXEC $(Fixture)._SMC_EDIT_TRIJOB 'missing',2,3,4,5,6;
IF NOT EXISTS(SELECT 1 FROM @out WHERE v=-1) RAISERROR('missing char',16,1);
DELETE @out;
INSERT @out EXEC $(Fixture)._SMC_EDIT_TRIJOB 'two',2,3,4,5,6;
IF NOT EXISTS(SELECT 1 FROM @out WHERE v=-2) RAISERROR('missing job',16,1);
DELETE @out;
INSERT @out EXEC $(Fixture)._SMC_EDIT_TRIJOB 'one',2,3,4,5,6;
IF NOT EXISTS(SELECT 1 FROM @out WHERE v=1) OR NOT EXISTS(SELECT 1 FROM $(Fixture)._CharTrijob
 WHERE CharID=1 AND JobType=2 AND [Level]=3 AND Exp=4 AND Contribution=5 AND Reward=6) RAISERROR('job update',16,1);

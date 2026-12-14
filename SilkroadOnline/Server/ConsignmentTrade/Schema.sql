SET QUOTED_IDENTIFIER ON;
SET ANSI_NULLS ON;
GO
-- Run with sqlcmd -b. No database switch. Shared with isolated test fixtures.
IF SCHEMA_ID('CT') IS NULL EXEC('CREATE SCHEMA CT AUTHORIZATION dbo');
GO
IF OBJECT_ID('CT.Settings') IS NULL
BEGIN
 CREATE TABLE CT.Settings(ID int PRIMARY KEY CHECK(ID=1),Capacity int NOT NULL CHECK(Capacity BETWEEN 5 AND 1000000),
  HourUTC int NOT NULL CHECK(HourUTC BETWEEN 0 AND 23),
  RewardGold int NOT NULL CHECK(RewardGold BETWEEN 0 AND 1000000000),
  RewardExp int NOT NULL CHECK(RewardExp BETWEEN 0 AND 70000),
  BonusGold int NOT NULL CHECK(BonusGold BETWEEN 0 AND 1000000000),
  BonusExp int NOT NULL CHECK(BonusExp BETWEEN 0 AND 70000));
 INSERT CT.Settings VALUES(1,1000,17,1000000,10000,250000,2500);
 CREATE TABLE CT.Route(Side int NOT NULL CHECK(Side IN(2,3)),StepNo int NOT NULL CHECK(StepNo BETWEEN 0 AND 31),
  RegionID int NOT NULL CHECK(RegionID BETWEEN 1 AND 32767),X int NOT NULL CHECK(X BETWEEN 0 AND 1919),
  Y int NOT NULL,Z int NOT NULL CHECK(Z BETWEEN 0 AND 1919),PRIMARY KEY(Side,StepNo));
 -- Test lanes converging on the two guards at Jangan south.
 INSERT CT.Route VALUES (2,0,24744,1010,-28,600),(2,1,24744,1010,-15,950),(2,2,24744,1010,0,1300),
 (2,3,24744,1010,0,1650),(2,4,24744,1010,0,1895),(2,5,25000,1010,0,45),
 (3,0,24744,960,-28,600),(3,1,24744,960,-15,950),(3,2,24744,960,0,1300),
 (3,3,24744,960,0,1650),(3,4,24744,960,0,1895),(3,5,25000,960,0,45);
 CREATE TABLE CT.Round(ID int IDENTITY PRIMARY KEY,Phase int NOT NULL CHECK(Phase IN(0,1,2,3,4)),
  Total int NOT NULL DEFAULT 0,Due datetime NOT NULL,Closed datetime NULL,
  RewardGold int NOT NULL,RewardExp int NOT NULL,BonusGold int NOT NULL,BonusExp int NOT NULL);
 CREATE TABLE CT.Investment(ItemID bigint PRIMARY KEY,RoundID int NOT NULL REFERENCES CT.Round,
  CharID int NOT NULL,Side int NOT NULL CHECK(Side IN (2,3)),Qty int NOT NULL CHECK(Qty BETWEEN 1 AND 5),
  Received datetime NOT NULL DEFAULT GETUTCDATE());
 CREATE INDEX IX_CTInvest ON CT.Investment(RoundID,Side,CharID);
 CREATE TABLE CT.Convoy(RoundID int REFERENCES CT.Round,Side int CHECK(Side IN(2,3)),StepNo int NOT NULL DEFAULT 0,
   Outcome int NOT NULL DEFAULT 0 CHECK(Outcome IN(0,1,2,3)),PRIMARY KEY(RoundID,Side));
 CREATE TABLE CT.Payout(ID int IDENTITY PRIMARY KEY,RoundID int NOT NULL,Side int NOT NULL,CharID int NOT NULL,
   Job int NOT NULL,Gold int NOT NULL,Exp int NOT NULL,Reserved datetime NULL,Applied datetime NULL,
   UNIQUE(RoundID,Side,CharID),FOREIGN KEY(RoundID,Side) REFERENCES CT.Convoy);
 CREATE TABLE CT.Audit(ID int IDENTITY PRIMARY KEY,Stamp datetime NOT NULL DEFAULT GETUTCDATE(),
  RoundID int,ActionID int,Actor int,Side int,Detail int);
END;
GO
CREATE OR ALTER PROCEDURE CT.Run
 @op int=0,@id int=0,@side int=0,@actor int=0,@arg int=0,@item bigint=0,@qty int=0,@roster xml=NULL
AS
BEGIN
 SET ANSI_WARNINGS ON;
 SET ARITHABORT ON;
 SET XACT_ABORT ON;
 SET NOCOUNT ON;
 -- 0 poll, 1 start/resume, 2 pause, 3 end, 4 invest, 5 waypoint, 6 arrival,
 -- 7 destruction, 8 reserve payout, 9 acknowledge saved payout, 10 release an unapplied reservation.
 DECLARE @now datetime=GETUTCDATE(),@round int,@phase int,@total int,@due datetime,
  @cap int,@hour int,@rc int=1,@lock int,@gold bigint=0,@exp bigint=0,@step int,@last int;
 BEGIN TRAN;
 EXEC @lock=sys.sp_getapplock @Resource='CT.Round',@LockMode='Exclusive',@LockOwner='Transaction',@LockTimeout=3000;
 IF @lock<0 THROW 51001,'CT lock failed',1;
 SELECT @cap=Capacity,@hour=HourUTC FROM CT.Settings WHERE ID=1;
 SELECT TOP 1 @round=ID,@phase=Phase,@total=Total,@due=Due FROM CT.Round WHERE Closed IS NULL ORDER BY ID DESC;
 IF @round IS NULL
 BEGIN
   SET @due=DATEADD(hour,@hour,DATEADD(day,DATEDIFF(day,0,@now),0));
   IF @due<=@now SET @due=DATEADD(day,1,@due);
   INSERT CT.Round(Phase,Due,RewardGold,RewardExp,BonusGold,BonusExp)
   SELECT 0,@due,RewardGold,RewardExp,BonusGold,BonusExp FROM CT.Settings;
   SELECT @round=CONVERT(int,SCOPE_IDENTITY()),@phase=0,@total=0;
 END
 IF @op=0 AND @phase=0 AND @total=0 AND @now>=@due
   UPDATE CT.Round SET Due=DATEADD(day,1,Due) WHERE ID=@round;
 IF @op IN(1,2,3) AND @id>0 AND @id<>@round SET @rc=2;
 ELSE IF @op=1 AND @phase=2 UPDATE CT.Round SET Phase=1 WHERE ID=@round;
 ELSE IF @op=2 AND @phase=1 UPDATE CT.Round SET Phase=2 WHERE ID=@round;
 ELSE IF @op=3 AND @phase IN(1,2)
 BEGIN
   UPDATE CT.Convoy SET Outcome=3 WHERE RoundID=@round AND Outcome=0;
   UPDATE CT.Round SET Phase=4,Closed=@now WHERE ID=@round;
 END
 ELSE IF @op IN(1,2,3) AND NOT(@op=1 AND @phase=0) SET @rc=2;
 IF @op=4
 BEGIN
   IF @phase<>0 OR @id<>@round OR @now>=@due OR @total+CONVERT(bigint,@qty)>@cap SET @rc=2;
   ELSE IF @side NOT IN(2,3) OR @qty NOT BETWEEN 1 AND 5 OR @arg NOT BETWEEN 13 AND 111
    OR NOT EXISTS(SELECT 1 FROM dbo._CharTrijob WHERE CharID=@actor AND JobType=@side)
    OR EXISTS(SELECT 1 FROM CT.Investment WHERE RoundID=@round AND CharID=@actor AND Side<>@side)
    OR EXISTS(SELECT 1 FROM CT.Investment WHERE ItemID=@item) SET @rc=3;
   ELSE
   BEGIN
     UPDATE inv SET ItemID=0 FROM dbo._Inventory inv
     JOIN dbo._Items i WITH(UPDLOCK,HOLDLOCK) ON i.ID64=inv.ItemID
     WHERE inv.CharID=@actor AND inv.Slot=@arg AND inv.ItemID=@item AND i.RefItemID=38025 AND i.Data=@qty;
     IF @@ROWCOUNT<>1 SET @rc=3;
     ELSE
     BEGIN
       INSERT CT.Investment(ItemID,RoundID,CharID,Side,Qty) VALUES(@item,@round,@actor,@side,@qty);
       SET @total=@total+@qty;
       UPDATE CT.Round SET Total=@total WHERE ID=@round;
     END
   END
 END
 IF @phase=0 AND ((@op=1 AND @rc=1) OR (@op IN(0,4) AND @total>0 AND (@now>=@due OR @total>=@cap)))
 BEGIN
   INSERT CT.Convoy(RoundID,Side) VALUES(@round,2),(@round,3);
   UPDATE CT.Round SET Phase=1 WHERE ID=@round;
 END
 IF @op IN(5,6,7)
 BEGIN
   SELECT @step=StepNo FROM CT.Convoy WHERE RoundID=@id AND Side=@side AND Outcome=0;
   SELECT @last=MAX(StepNo) FROM CT.Route WHERE Side=@side;
   IF @id<>@round OR @phase<>1 OR @step IS NULL OR @last IS NULL SET @rc=2;
   ELSE IF @op=5
   BEGIN
     IF @arg=@step+1 AND @arg<@last UPDATE CT.Convoy SET StepNo=@arg WHERE RoundID=@id AND Side=@side;
     ELSE SET @rc=2;
   END
   ELSE IF @op=6 AND (@step<>@last-1 OR @arg<>@last) SET @rc=2;
   ELSE
   BEGIN
     DECLARE @w TABLE(CharID int PRIMARY KEY,Weight bigint);
     IF @op=6
       INSERT @w SELECT CharID,SUM(Qty) FROM CT.Investment WHERE RoundID=@id AND Side=@side GROUP BY CharID;
     ELSE IF EXISTS(SELECT 1 FROM CT.Investment WHERE RoundID=@id AND Side=@side)
       INSERT @w SELECT DISTINCT j.CharID,1 FROM @roster.nodes('/r/p') AS t(p)
       JOIN dbo._CharTrijob j ON j.CharID=t.p.value('@id','int') AND j.JobType=5-@side
       WHERE NOT EXISTS(SELECT 1 FROM CT.Investment i WHERE i.RoundID=@id AND i.Side=@side AND i.CharID=j.CharID);
     DECLARE @sum bigint;
     SELECT @sum=SUM(Weight) FROM @w;
     SELECT @gold=CASE WHEN @op=6 THEN RewardGold ELSE BonusGold END,
       @exp=CASE WHEN @op=6 THEN RewardExp ELSE BonusExp END FROM CT.Round WHERE ID=@id;
     ;WITH s AS (SELECT CharID,@gold*Weight/@sum AS g,@exp*Weight/@sum AS x,
       ROW_NUMBER() OVER(ORDER BY @gold*Weight%@sum DESC,CharID) AS gr,
       ROW_NUMBER() OVER(ORDER BY @exp*Weight%@sum DESC,CharID) AS xr FROM @w)
     INSERT CT.Payout(RoundID,Side,CharID,Job,Gold,Exp)
      SELECT @id,@side,CharID,CASE WHEN @op=6 THEN @side ELSE 5-@side END,
       g+CASE WHEN gr<=@gold-SUM(g) OVER() THEN 1 ELSE 0 END,
       x+CASE WHEN xr<=@exp-SUM(x) OVER() THEN 1 ELSE 0 END FROM s;
     UPDATE CT.Convoy SET Outcome=@op-5 WHERE RoundID=@id AND Side=@side;
     IF NOT EXISTS(SELECT 1 FROM CT.Convoy WHERE RoundID=@id AND Outcome=0)
       UPDATE CT.Round SET Phase=3,Closed=@now WHERE ID=@id;
   END
 END
 IF @op=8
 BEGIN
   UPDATE CT.Payout SET Reserved=@now WHERE ID=@id AND CharID=@actor AND Job=@side AND Reserved IS NULL;
   IF @@ROWCOUNT<>1 SET @rc=2;
   ELSE SELECT @gold=Gold,@exp=Exp FROM CT.Payout WHERE ID=@id;
 END
 IF @op=9
   UPDATE CT.Payout SET Applied=@now WHERE ID=@id AND CharID=@actor AND Reserved IS NOT NULL AND Applied IS NULL;
 IF @op=10
   UPDATE CT.Payout SET Reserved=NULL WHERE ID=@id AND CharID=@actor AND Job=@side AND Applied IS NULL;
 IF @op NOT IN(0,8,9,10) AND @rc=1 INSERT CT.Audit(RoundID,ActionID,Actor,Side,Detail) VALUES(@round,@op,@actor,@side,@arg);
 COMMIT;
 IF @op<>0 SELECT @rc,CONVERT(int,@gold),CONVERT(int,@exp),0,0,0,0,0;
 ELSE
 BEGIN
   SELECT 0 AS K,ID,Phase,Total,@cap,0,0,0 FROM CT.Round WHERE ID=@round
   UNION ALL SELECT 1,c.Side,c.StepNo,r.StepNo,r.RegionID,r.X,r.Y,r.Z FROM CT.Convoy c
     JOIN CT.Route r ON r.Side=c.Side WHERE c.RoundID=@round AND c.Outcome=0
   UNION ALL SELECT 2,ID,CharID,Job,0,0,0,0 FROM CT.Payout WHERE Reserved IS NULL
   ORDER BY 1,2,4;
 END
END;
GO

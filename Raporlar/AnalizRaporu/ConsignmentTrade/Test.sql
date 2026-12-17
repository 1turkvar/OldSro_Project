-- sqlcmd -S . -E -C -b -d tempdb -i Test.sql
:ON ERROR EXIT
SET NOCOUNT ON;
SET XACT_ABORT ON;
IF DB_NAME()<>'tempdb' OR @@TRANCOUNT<>0 OR SCHEMA_ID('CTSim') IS NOT NULL
 THROW 51100,'Require tempdb without existing CTSim',1;
BEGIN TRAN;
GO
:r Simulation.sql
GO
INSERT CTSim.Player(CharID,Side,Boxes) VALUES(1,'H',5),(2,'H',4),(3,'T',3),(4,'H',0);
INSERT CTSim.Event(EventID,DueUTC,Capacity,ArrivalGold,ArrivalExp,RaidGold,RaidExp)
VALUES(1,DATEADD(day,1,SYSUTCDATETIME()),5,100,11,21,5),
      (2,DATEADD(day,1,SYSUTCDATETIME()),9,90,10,20,4);
DECLARE @a uniqueidentifier=NEWID(),@b uniqueidentifier=NEWID(),@c uniqueidentifier=NEWID(),
        @d uniqueidentifier=NEWID(),@h uniqueidentifier,@t uniqueidentifier,@rc int;
EXEC @rc=CTSim.Invest 1,4,1,@a;
IF @rc<>13 THROW 51101,'No box',1;
EXEC @rc=CTSim.Invest 1,1,6,@a;
IF @rc<>12 THROW 51102,'Capacity',1;
EXEC CTSim.Invest 1,1,1,@a;
EXEC @rc=CTSim.Invest 1,1,1,@a;
IF @rc<>0 OR (SELECT Boxes FROM CTSim.Player WHERE CharID=1)<>4 THROW 51103,'Duplicate',1;
EXEC @rc=CTSim.Invest 1,2,1,@a;
IF @rc<>11 THROW 51104,'Changed payload',1;
EXEC CTSim.Invest 1,2,2,@b;
IF EXISTS(SELECT 1 FROM CTSim.Caravan) THROW 51105,'Premature',1;
EXEC CTSim.Invest 1,3,2,@c;
EXEC CTSim.Tick 1;
IF (SELECT COUNT(*) FROM CTSim.Caravan)<>2 THROW 51106,'Pair',1;
EXEC @rc=CTSim.Invest 1,3,1,@d;
IF @rc<>12 THROW 51107,'Late deposit',1;
SELECT @h=Token FROM CTSim.Caravan WHERE Side='H';
SELECT @t=Token FROM CTSim.Caravan WHERE Side='T';
EXEC @rc=CTSim.Finish @h,'A';
IF @rc<>31 THROW 51108,'Early finish',1;
EXEC CTSim.SpawnAck @h;
EXEC CTSim.SpawnAck @h;
EXEC CTSim.SpawnAck @t;
EXEC CTSim.Finish @h,'A';
EXEC CTSim.Finish @h,'A';
EXEC @rc=CTSim.Finish @h,'D';
IF @rc<>31 THROW 51109,'Result conflict',1;
IF NOT EXISTS(SELECT 1 FROM CTSim.Player WHERE CharID=1 AND Gold=33 AND JobExp=4)
 OR NOT EXISTS(SELECT 1 FROM CTSim.Player WHERE CharID=2 AND Gold=67 AND JobExp=7)
 THROW 51110,'Proportional rounding',1;
INSERT CTSim.Combat VALUES(@t,3);
EXEC @rc=CTSim.Finish @t,'D';
IF @rc<>32 THROW 51111,'Friendly kill',1;
INSERT CTSim.Combat VALUES(@t,1),(@t,4);
EXEC CTSim.Finish @t,'D';
EXEC CTSim.Finish @t,'D';
IF EXISTS(SELECT 1 FROM CTSim.Payout WHERE CharID=3)
 OR NOT EXISTS(SELECT 1 FROM CTSim.Player WHERE CharID=1 AND Gold=44 AND JobExp=7)
 OR NOT EXISTS(SELECT 1 FROM CTSim.Player WHERE CharID=4 AND Gold=10 AND JobExp=2)
 OR (SELECT SUM(Gold) FROM CTSim.Player)<>121 OR (SELECT SUM(JobExp) FROM CTSim.Player)<>16
 THROW 51112,'Raid ledger',1;
SELECT * FROM CTSim.Player ORDER BY CharID;
EXEC CTSim.Invest 2,3,1,@d;
UPDATE CTSim.Event SET DueUTC=DATEADD(second,-1,SYSUTCDATETIME()) WHERE EventID=2;
DECLARE @late uniqueidentifier=NEWID();
EXEC @rc=CTSim.Invest 2,1,1,@late;
IF @rc<>12 THROW 51116,'Expired window',1;
EXEC CTSim.TickDue;
EXEC CTSim.TickDue;
IF (SELECT COUNT(*) FROM CTSim.Caravan WHERE EventID=2)<>2 THROW 51113,'Clock',1;
SELECT @h=Token FROM CTSim.Caravan WHERE EventID=2 AND Side='H';
SELECT @t=Token FROM CTSim.Caravan WHERE EventID=2 AND Side='T';
EXEC CTSim.SpawnAck @h;
EXEC CTSim.SpawnAck @t;
EXEC CTSim.Finish @h,'A';
EXEC CTSim.Finish @t,'A';
IF EXISTS(SELECT 1 FROM CTSim.Payout WHERE Token=@h)
 OR NOT EXISTS(SELECT 1 FROM CTSim.Player WHERE CharID=3 AND Gold=90 AND JobExp=10 AND Boxes=0)
 THROW 51114,'Empty side or cross-event',1;
ROLLBACK;
IF SCHEMA_ID('CTSim') IS NOT NULL THROW 51115,'Cleanup',1;
PRINT 'PASS - two events, four caravans, rollback OK';
GO

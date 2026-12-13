-- SQLCMD, SQL Server 2012+. Run only via Test.sql in tempdb.
:ON ERROR EXIT
IF DB_NAME() <> 'tempdb' OR @@TRANCOUNT <> 1 OR SCHEMA_ID('CTSim') IS NOT NULL
    THROW 51000, 'Use Test.sql in a clean tempdb session', 1;
GO
CREATE SCHEMA CTSim;
GO
CREATE TABLE CTSim.Player(
 CharID int PRIMARY KEY, Side char(1) NOT NULL CHECK(Side IN ('H','T')),
 Boxes int NOT NULL CHECK(Boxes>=0), Gold bigint NOT NULL DEFAULT 0,
 JobExp bigint NOT NULL DEFAULT 0
);
CREATE TABLE CTSim.Event(
 EventID int PRIMARY KEY, DueUTC datetime2 NOT NULL,
 Capacity int NOT NULL CHECK(Capacity>0), Total int NOT NULL DEFAULT 0,
 ArrivalGold int NOT NULL CHECK(ArrivalGold>=0), ArrivalExp int NOT NULL CHECK(ArrivalExp>=0),
 RaidGold int NOT NULL CHECK(RaidGold>=0), RaidExp int NOT NULL CHECK(RaidExp>=0),
 QueuedUTC datetime2 NULL, CHECK(Total BETWEEN 0 AND Capacity)
);
CREATE TABLE CTSim.Deposit(
 RequestID uniqueidentifier PRIMARY KEY, EventID int NOT NULL REFERENCES CTSim.Event,
 CharID int NOT NULL REFERENCES CTSim.Player, Side char(1) NOT NULL CHECK(Side IN ('H','T')),
 Qty int NOT NULL CHECK(Qty>0), CreatedUTC datetime2 NOT NULL DEFAULT SYSUTCDATETIME()
);
CREATE INDEX IX_Deposit ON CTSim.Deposit(EventID,Side,CharID) INCLUDE(Qty);
-- Q = spawn outbox, M = moving, A = arrived, D = destroyed.
CREATE TABLE CTSim.Caravan(
 EventID int NOT NULL REFERENCES CTSim.Event, Side char(1) NOT NULL CHECK(Side IN ('H','T')),
 Token uniqueidentifier NOT NULL UNIQUE DEFAULT NEWID(), State char(1) NOT NULL DEFAULT 'Q'
 CHECK(State IN ('Q','M','A','D')), FinishedUTC datetime2 NULL,
 PRIMARY KEY(EventID,Side)
);
-- Test fixture: eligible combatants verified by GameServer before settlement.
CREATE TABLE CTSim.Combat(
 Token uniqueidentifier NOT NULL REFERENCES CTSim.Caravan(Token),
 CharID int NOT NULL REFERENCES CTSim.Player, PRIMARY KEY(Token,CharID)
);
CREATE TABLE CTSim.Payout(
 Token uniqueidentifier NOT NULL REFERENCES CTSim.Caravan(Token),
 CharID int NOT NULL REFERENCES CTSim.Player, Kind char(1) NOT NULL CHECK(Kind IN ('A','D')),
 Gold bigint NOT NULL CHECK(Gold>=0), JobExp bigint NOT NULL CHECK(JobExp>=0),
 PRIMARY KEY(Token,CharID)
);
GO
CREATE PROCEDURE CTSim.Tick @EventID int
AS
BEGIN
 SET NOCOUNT ON;
 SET XACT_ABORT ON;
 BEGIN TRAN;
 UPDATE CTSim.Event SET QueuedUTC=SYSUTCDATETIME()
 WHERE EventID=@EventID AND QueuedUTC IS NULL AND Total>0
 AND (Total=Capacity OR DueUTC<=SYSUTCDATETIME());
 IF @@ROWCOUNT=1
    INSERT CTSim.Caravan(EventID,Side) VALUES(@EventID,'H'),(@EventID,'T');
 COMMIT;
END;
GO
-- Call periodically from a trusted worker. Tick rechecks the event under lock.
CREATE PROCEDURE CTSim.TickDue
AS
BEGIN
 SET NOCOUNT ON;
 DECLARE @id int;
 DECLARE due CURSOR LOCAL FAST_FORWARD FOR
 SELECT EventID FROM CTSim.Event WHERE QueuedUTC IS NULL AND Total>0
 AND DueUTC<=SYSUTCDATETIME() ORDER BY EventID;
 OPEN due;
 FETCH NEXT FROM due INTO @id;
 WHILE @@FETCH_STATUS=0
 BEGIN
    EXEC CTSim.Tick @id;
    FETCH NEXT FROM due INTO @id;
 END
 CLOSE due;
 DEALLOCATE due;
END;
GO
CREATE PROCEDURE CTSim.Invest @EventID int,@CharID int,@Qty int,@RequestID uniqueidentifier
AS
BEGIN
 SET NOCOUNT ON;
 SET XACT_ABORT ON;
 IF @Qty IS NULL OR @Qty<=0 OR @RequestID IS NULL RETURN 10;
 BEGIN TRAN;
 DECLARE @free int,@side char(1),@rc int=0;
 SELECT @free=Capacity-Total FROM CTSim.Event WITH(UPDLOCK,HOLDLOCK)
 WHERE EventID=@EventID AND QueuedUTC IS NULL AND DueUTC>SYSUTCDATETIME();
 IF EXISTS(SELECT 1 FROM CTSim.Deposit WITH(UPDLOCK,HOLDLOCK) WHERE RequestID=@RequestID)
 BEGIN
    IF NOT EXISTS(SELECT 1 FROM CTSim.Deposit WHERE RequestID=@RequestID
       AND EventID=@EventID AND CharID=@CharID AND Qty=@Qty) OR @CharID IS NULL OR @EventID IS NULL
       SET @rc=11;
 END
 ELSE IF @free IS NULL OR @Qty>@free SET @rc=12;
 ELSE
 BEGIN
    SELECT @side=Side FROM CTSim.Player WITH(UPDLOCK,HOLDLOCK) WHERE CharID=@CharID AND Boxes>=@Qty;
    IF @side IS NULL SET @rc=13;
    ELSE IF EXISTS(SELECT 1 FROM CTSim.Deposit WHERE EventID=@EventID AND CharID=@CharID AND Side<>@side)
       SET @rc=14;
    ELSE
    BEGIN
       UPDATE CTSim.Player SET Boxes=Boxes-@Qty WHERE CharID=@CharID;
       INSERT CTSim.Deposit(RequestID,EventID,CharID,Side,Qty) VALUES(@RequestID,@EventID,@CharID,@side,@Qty);
       UPDATE CTSim.Event SET Total=Total+@Qty WHERE EventID=@EventID;
       EXEC CTSim.Tick @EventID;
    END
 END
 COMMIT;
 RETURN @rc;
END;
GO
CREATE PROCEDURE CTSim.SpawnAck @Token uniqueidentifier
AS
BEGIN
 SET NOCOUNT ON;
 UPDATE CTSim.Caravan SET State='M' WHERE Token=@Token AND State='Q';
 IF @@ROWCOUNT=0 AND NOT EXISTS(SELECT 1 FROM CTSim.Caravan WHERE Token=@Token AND State='M') RETURN 20;
 RETURN 0;
END;
GO
CREATE PROCEDURE CTSim.Finish @Token uniqueidentifier,@Result char(1)
AS
BEGIN
 SET NOCOUNT ON;
 SET XACT_ABORT ON;
 IF @Result IS NULL OR @Result NOT IN ('A','D') RETURN 30;
 BEGIN TRAN;
 DECLARE @event int,@side char(1),@state char(1),@gold bigint,@xp bigint,@sum bigint,@rc int=0;
 SELECT @event=EventID,@side=Side,@state=State FROM CTSim.Caravan WITH(UPDLOCK,HOLDLOCK) WHERE Token=@Token;
 IF @state IS NULL OR @state NOT IN ('M',@Result) SET @rc=31;
 ELSE IF @state='M'
 BEGIN
    DECLARE @w TABLE(CharID int PRIMARY KEY,Weight bigint NOT NULL);
    IF @Result='A'
       INSERT @w SELECT CharID,SUM(CONVERT(bigint,Qty)) FROM CTSim.Deposit
       WHERE EventID=@event AND Side=@side GROUP BY CharID;
    ELSE
       INSERT @w SELECT c.CharID,1 FROM CTSim.Combat c WITH(HOLDLOCK)
       JOIN CTSim.Player p WITH(HOLDLOCK) ON p.CharID=c.CharID
       WHERE c.Token=@Token AND p.Side<>@side AND NOT EXISTS
       (SELECT 1 FROM CTSim.Deposit d WHERE d.EventID=@event AND d.CharID=c.CharID AND d.Side=@side);
    SELECT @sum=SUM(Weight) FROM @w;
    IF @Result='D' AND @sum IS NULL SET @rc=32;
    ELSE
    BEGIN
       SELECT @gold=CASE WHEN @Result='A' THEN ArrivalGold ELSE RaidGold END,
              @xp=CASE WHEN @Result='A' THEN ArrivalExp ELSE RaidExp END
       FROM CTSim.Event WHERE EventID=@event;
       ;WITH shares AS (
          SELECT CharID,@gold*Weight/@sum AS g,@xp*Weight/@sum AS x,
            ROW_NUMBER() OVER(ORDER BY (@gold*Weight)%@sum DESC,CharID) AS gr,
            ROW_NUMBER() OVER(ORDER BY (@xp*Weight)%@sum DESC,CharID) AS xr
          FROM @w
       )
       INSERT CTSim.Payout(Token,CharID,Kind,Gold,JobExp)
       SELECT @Token,CharID,@Result,
          g+CASE WHEN gr<=@gold-SUM(g) OVER() THEN 1 ELSE 0 END,
          x+CASE WHEN xr<=@xp-SUM(x) OVER() THEN 1 ELSE 0 END FROM shares;
       UPDATE p SET Gold=p.Gold+r.Gold,JobExp=p.JobExp+r.JobExp
       FROM CTSim.Player p JOIN CTSim.Payout r ON p.CharID=r.CharID WHERE r.Token=@Token;
       UPDATE CTSim.Caravan SET State=@Result,FinishedUTC=SYSUTCDATETIME() WHERE Token=@Token;
    END
 END
 COMMIT;
 RETURN @rc;
END;
GO

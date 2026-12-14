-- Local server date, account-wide. Requires ItemChest.Install.sql.
SET XACT_ABORT ON;
BEGIN TRANSACTION;
IF OBJECT_ID('ItemChest.Attendance','U') IS NULL
    CREATE TABLE ItemChest.Attendance (JID int NOT NULL, Stamp date NOT NULL, PRIMARY KEY(JID,Stamp));
IF OBJECT_ID('ItemChest.RollClaim','U') IS NULL
    CREATE TABLE ItemChest.RollClaim (JID int NOT NULL, Period date NOT NULL, EventID tinyint NOT NULL,
        RequestID uniqueidentifier NOT NULL, PRIMARY KEY(JID,Period,EventID),
        FOREIGN KEY(JID,RequestID) REFERENCES ItemChest.Purchase(UserJID,RequestID));
IF OBJECT_ID('ItemChest.RollReward','U') IS NULL
BEGIN
    CREATE TABLE ItemChest.RollReward(EventID tinyint NOT NULL CHECK(EventID BETWEEN 1 AND 10),
        DaysNeeded tinyint NOT NULL CHECK(DaysNeeded BETWEEN 1 AND 31), Cumulative bit NOT NULL,
        Code varchar(128) NOT NULL, Qty smallint NOT NULL CHECK(Qty>0), PRIMARY KEY(EventID,Code));
    INSERT ItemChest.RollReward VALUES
    (1,1,0,'ITEM_MALL_RESURRECTION_100P_SCROLL',3),
    (2,3,0,'ITEM_MALL_REVERSE_RETURN_SCROLL',5),
    (3,7,0,'ITEM_MALL_DAMAGE_INC_20P_SCROLL',3),
    (4,14,0,'ITEM_MALL_GLOBAL_CHATTING',5),
    (5,21,0,'ITEM_MALL_SILVER_TIME_SERVICE_TICKET_1D',1),
    (6,1,1,'ITEM_DAILYLOGIN_SUMMON_FLOWER_01',3),
    (7,7,1,'ITEM_DAILYLOGIN_SUMMON_FLOWER_02',3),
    (8,14,1,'ITEM_DAILYLOGIN_SUMMON_FLOWER_03',3),
    (9,21,1,'ITEM_DAILYLOGIN_SUMMON_FLOWER_04',3),
    (10,28,1,'ITEM_DAILYLOGIN_SUMMON_FLOWER_05',5);
END;
COMMIT;
GO
CREATE OR ALTER PROCEDURE ItemChest.RollBook
    @JID int,@CharID int,@Action int,@Year int=0,@Month int=0,@Event int=0,@Selected int=0
AS
BEGIN
 SET NOCOUNT ON;
 SET XACT_ABORT ON;
 DECLARE @Today date=CONVERT(date,GETDATE()), @Period date, @Lock int, @Key nvarchar(80)=CONCAT('ItemChest:',@JID);
 IF @Action NOT IN (1,2,3) OR @JID<=0 OR @CharID<=0 THROW 51200,'Invalid account or action.',1;
 IF @Action<>1 OR (@Year=0 AND @Month=0)
    SELECT @Year=YEAR(@Today),@Month=MONTH(@Today);
 IF @Year NOT BETWEEN 2020 AND 2099 OR @Month NOT BETWEEN 1 AND 12 THROW 51201,'Invalid calendar month.',1;
 SET @Period=DATEFROMPARTS(@Year,@Month,1);
 DECLARE @Result int=1,@Mask int=0,@Claims int=0,@Total int=0,@Best int=0,@Checked int=0,
         @Qty int=0,@ID uniqueidentifier=NEWID(),@Payload xml;
 BEGIN TRY
    BEGIN TRANSACTION;
    EXEC @Lock=sys.sp_getapplock @Resource=@Key,@LockMode='Exclusive',@LockOwner='Transaction',@LockTimeout=3000;
    IF @Lock<0 OR NOT EXISTS(SELECT 1 FROM dbo._User WHERE UserJID=@JID AND CharID=@CharID)
       THROW 51202,'Attendance ownership check failed.',1;
    IF EXISTS(SELECT 1 FROM ItemChest.Attendance WHERE JID=@JID AND Stamp=@Today) SET @Checked=1;
    IF @Action=2
    BEGIN
       IF @Checked=1 SET @Result=2;
       ELSE BEGIN INSERT ItemChest.Attendance VALUES(@JID,@Today); SET @Checked=1; END;
    END;
    ;WITH Stamps AS (
       SELECT DAY(Stamp) AS D, DAY(Stamp)-ROW_NUMBER() OVER(ORDER BY Stamp) AS Island
       FROM ItemChest.Attendance WHERE JID=@JID AND Stamp BETWEEN @Period AND EOMONTH(@Period) AND Stamp<=@Today
    ), Runs AS (
       SELECT D,COUNT(*) OVER(PARTITION BY Island) AS RunLength FROM Stamps
    )
    SELECT @Mask=ISNULL(SUM(POWER(2,D-1)),0),@Total=COUNT(*),@Best=ISNULL(MAX(RunLength),0) FROM Runs;
    DECLARE @Rewards TABLE(EventID int, DaysNeeded int, Cumulative int, RefID int, Qty int);
    INSERT @Rewards
       SELECT a.EventID,a.DaysNeeded,a.Cumulative,r.ID,a.Qty FROM ItemChest.RollReward a
       JOIN dbo._RefObjCommon r ON r.CodeName128 COLLATE DATABASE_DEFAULT=a.Code AND r.Service=1 AND r.TypeID1=3 AND r.TypeID2=3
       JOIN dbo._RefObjItem i ON i.ID=r.Link AND i.MaxStack>=a.Qty;
    IF @Action=3
    BEGIN
       SELECT @Qty=Qty FROM @Rewards WHERE EventID=@Event AND RefID=@Selected
         AND DaysNeeded<=CASE WHEN Cumulative=1 THEN @Total ELSE @Best END;
       IF EXISTS(SELECT 1 FROM ItemChest.RollClaim WHERE JID=@JID AND Period=@Period AND EventID=@Event)
          SET @Result=2;
       ELSE IF @Qty=0 SET @Result=3;
       ELSE BEGIN
          SET @Payload=(SELECT @Selected AS [@ref],@Qty AS [@qty] FOR XML PATH('item'),ROOT('items'),TYPE);
          EXEC ItemChest.Deposit @JID,@CharID,@ID,0,0,0,0,@Payload,1;
          INSERT ItemChest.RollClaim VALUES(@JID,@Period,@Event,@ID);
       END;
    END;
    SELECT @Claims=ISNULL(SUM(POWER(2,EventID-1)),0) FROM ItemChest.RollClaim WHERE JID=@JID AND Period=@Period;
    COMMIT;
    SELECT @Result,YEAR(@Today),MONTH(@Today),DAY(@Today),@Year,@Month,DAY(EOMONTH(@Period)),
       DAY(EOMONTH(@Period,-1)),DATEDIFF(day,'19000107',@Period)%7,@Mask,@Claims,@Total,@Best,@Checked,@Qty;
    IF @Action=1 SELECT * FROM @Rewards ORDER BY EventID,RefID;
 END TRY
 BEGIN CATCH
    IF XACT_STATE()<>0 ROLLBACK;
    THROW;
 END CATCH
END;
GO

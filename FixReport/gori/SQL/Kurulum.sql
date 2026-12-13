SET NOCOUNT ON;
SET XACT_ABORT ON;
BEGIN TRANSACTION;
GO
-- SRO_VT_SHARD, SQL Server 2016 SP1+. Run with sqlcmd -b.
SET XACT_ABORT ON;
BEGIN TRANSACTION;
IF OBJECT_ID('dbo._GoriReward','U') IS NULL
CREATE TABLE dbo._GoriReward(
 CouponID int NOT NULL, Position tinyint NOT NULL CHECK(Position BETWEEN 1 AND 9),
 RewardID int NOT NULL, Enabled bit NOT NULL DEFAULT 0,
 PRIMARY KEY(CouponID,Position), UNIQUE(CouponID,RewardID),
 CHECK(CouponID<>RewardID)
);
IF OBJECT_ID('dbo._GoriPayment','U') IS NULL
CREATE TABLE dbo._GoriPayment(
 PaymentID bigint IDENTITY PRIMARY KEY, PaidAt datetime2 NOT NULL DEFAULT SYSUTCDATETIME(),
 CharID int NOT NULL, Slot tinyint NOT NULL, ItemID bigint NOT NULL,
 SourceID int NOT NULL, TargetID int NOT NULL, Coupon bit NOT NULL, Gold bigint NOT NULL
);
GO
CREATE OR ALTER VIEW dbo._GoriChoices AS
SELECT r.CouponID,r.Position,r.RewardID,i.MaxStack,
 CASE WHEN t.TypeID3 IN (5,12) THEN 1 ELSE CONVERT(int,d.Dur_L) END AS RewardData
FROM dbo._GoriReward r
JOIN dbo._RefObjCommon c ON c.ID=r.CouponID AND c.Service=1 AND c.TypeID1=3 AND c.TypeID2=3
JOIN dbo._RefObjItem i ON i.ID=c.Link AND i.MaxStack>=1
JOIN dbo._RefObjCommon t ON t.ID=r.RewardID AND t.Service=1 AND t.TypeID1=3 AND t.TypeID2=1 AND t.TypeID3 IN (1,2,3,4,5,6,9,10,11,12)
JOIN dbo._RefObjItem d ON d.ID=t.Link
WHERE r.Enabled=1 AND (c.TypeID3=9 OR (c.TypeID3=3 AND c.TypeID4=16));
GO
CREATE OR ALTER PROCEDURE dbo._GoriExchange
 @Char int,@Slot tinyint,@Item bigint,@Source int,@Target int,@Coupon bit,@Fee bigint,
 @Plus tinyint,@White bigint,@Data int,@Count tinyint,
 @M1 bigint,@M2 bigint,@M3 bigint,@M4 bigint,@M5 bigint,@M6 bigint,@M7 bigint,@M8 bigint,@M9 bigint,@M10 bigint,@M11 bigint,@M12 bigint
AS
BEGIN
 SET NOCOUNT ON;
 SET XACT_ABORT ON;
 BEGIN TRY
  BEGIN TRANSACTION;
  IF @Slot<13 OR @Item<=0 OR @Source=@Target OR @Fee<0 OR @Count>12
    THROW 51000,'Invalid Gori exchange',1;
  IF @Coupon=1
  BEGIN
   IF @Fee<>0 OR @Data<1 OR @Plus<>0 OR @White<>0 OR @Count<>0 OR
      NOT EXISTS (SELECT 1 FROM dbo._GoriChoices WITH (HOLDLOCK)
                  WHERE CouponID=@Source AND RewardID=@Target AND RewardData=@Data)
     THROW 51001,'Gori reward unavailable',1;
  END
  ELSE
  BEGIN
   IF NOT EXISTS (SELECT 1 FROM dbo._RefObjCommon s JOIN dbo._RefObjCommon t ON t.ID=@Target
      WHERE s.ID=@Source AND s.Service=1 AND t.Service=1 AND s.TypeID1=3 AND t.TypeID1=3
      AND s.TypeID2=1 AND t.TypeID2=1 AND s.Country=t.Country AND s.Rarity=t.Rarity
      AND ((s.TypeID3=6 AND t.TypeID3=6) OR
       (s.TypeID3 IN (1,2,3,9,10,11) AND t.TypeID3 IN (1,2,3,9,10,11) AND s.TypeID4=t.TypeID4)))
     THROW 51002,'Invalid equipment',1;
   IF @Fee>0
   BEGIN
    UPDATE dbo._Char SET RemainGold=RemainGold-@Fee WHERE CharID=@Char AND RemainGold>=@Fee;
    IF @@ROWCOUNT<>1 THROW 51003,'Gori balance changed',1;
   END
  END
  UPDATE dbo._Items SET RefItemID=@Target,OptLevel=@Plus,Variance=@White,Data=@Data,MagParamNum=@Count,
   MagParam1=@M1,
   MagParam2=@M2,
   MagParam3=@M3,
   MagParam4=@M4,
   MagParam5=@M5,
   MagParam6=@M6,
   MagParam7=@M7,
   MagParam8=@M8,
   MagParam9=@M9,
   MagParam10=@M10,
   MagParam11=@M11,
   MagParam12=@M12
  WHERE ID64=@Item AND RefItemID=@Source AND (@Coupon=0 OR Data=1)
   AND EXISTS(SELECT 1 FROM dbo._Inventory WITH (UPDLOCK,HOLDLOCK)
              WHERE CharID=@Char AND Slot=@Slot AND ItemID=@Item);
  IF @@ROWCOUNT<>1 THROW 51004,'Gori item changed',1;
  INSERT dbo._GoriPayment(CharID,Slot,ItemID,SourceID,TargetID,Coupon,Gold)
  VALUES(@Char,@Slot,@Item,@Source,@Target,@Coupon,@Fee);
  COMMIT TRANSACTION;
 END TRY
 BEGIN CATCH
  IF @@TRANCOUNT>0 ROLLBACK TRANSACTION;
  THROW;
 END CATCH
END;
GO
CREATE OR ALTER PROCEDURE dbo._GoriStack
 @Char int,@Slot tinyint,@Item bigint,@Source int,@Target int,@Expected int,@Dest tinyint,@Data int
AS
BEGIN
 SET NOCOUNT ON;
 SET XACT_ABORT ON;
 BEGIN TRY
  BEGIN TRANSACTION;
  DECLARE @New bigint=0,@Serial bigint=0,@Capacity int;
  SELECT @Capacity=InventorySize FROM dbo._Char WITH (UPDLOCK,HOLDLOCK) WHERE CharID=@Char AND Deleted=0;
  IF @Capacity IS NULL OR @Slot<13 OR @Dest<13 OR @Slot>=@Capacity OR @Dest>=@Capacity
    OR @Dest=@Slot OR @Expected<2 OR @Item<=0 OR @Data<1 OR NOT EXISTS
    (SELECT 1 FROM dbo._GoriChoices WITH (HOLDLOCK) WHERE CouponID=@Source AND RewardID=@Target
      AND RewardData=@Data AND MaxStack>=@Expected)
    THROW 51006,'Invalid stack or reward',1;
  IF NOT EXISTS(SELECT 1 FROM dbo._Inventory WITH (UPDLOCK,HOLDLOCK)
                WHERE CharID=@Char AND Slot=@Dest AND ItemID=0)
    THROW 51007,'Reward slot occupied',1;
  UPDATE dbo._Items SET Data=Data-1 WHERE ID64=@Item AND RefItemID=@Source AND Data=@Expected
    AND EXISTS(SELECT 1 FROM dbo._Inventory WITH (UPDLOCK,HOLDLOCK)
               WHERE CharID=@Char AND Slot=@Slot AND ItemID=@Item);
  IF @@ROWCOUNT<>1 THROW 51008,'Coupon stack changed',1;
  EXEC dbo._STRG_ADD_EQUIP_NORMAL_NoTX @New OUTPUT,@Serial OUTPUT,14,@Char,@Dest,@Target,0,0,@Data;
  IF ISNULL(@New,0)<=0 OR @New=@Item OR NOT EXISTS
    (SELECT 1 FROM dbo._Inventory v JOIN dbo._Items i ON i.ID64=v.ItemID
     WHERE v.CharID=@Char AND v.Slot=@Dest AND i.ID64=@New AND i.RefItemID=@Target
       AND i.Data=@Data AND i.OptLevel=0 AND i.Variance=0 AND i.MagParamNum=0)
    THROW 51009,'Reward allocation failed',1;
  SELECT @Serial=Serial64 FROM dbo._Items WHERE ID64=@New;
  IF @Serial IS NULL THROW 51009,'Missing serial',1;
  INSERT dbo._GoriPayment(CharID,Slot,ItemID,SourceID,TargetID,Coupon,Gold)
  VALUES(@Char,@Slot,@Item,@Source,@Target,1,0);
  COMMIT TRANSACTION;
  SELECT 1 AS GoriCommitted,@New AS RewardItemID,@Serial AS RewardSerial;
 END TRY
 BEGIN CATCH
  IF @@TRANCOUNT>0 ROLLBACK TRANSACTION;
  THROW;
 END CATCH
END;
GO
COMMIT TRANSACTION;
GO

GO
-- Optional test mapping. Only install in a test shard.
SET XACT_ABORT ON;
BEGIN TRANSACTION;
IF NOT EXISTS (SELECT 1 FROM dbo._GoriReward WITH (UPDLOCK,HOLDLOCK) WHERE CouponID=24857)
 INSERT dbo._GoriReward(CouponID,Position,RewardID,Enabled)
 VALUES(24857,1,5772,1),(24857,2,5808,1),(24857,3,5844,1);
IF (SELECT COUNT(*) FROM dbo._GoriChoices WHERE CouponID=24857 AND RewardID IN (5772,5808,5844))<>3
 THROW 51005,'Check existing ROC mapping and shard references',1;
COMMIT TRANSACTION;

GO
SET XACT_ABORT ON;
BEGIN TRANSACTION;
DECLARE @Map TABLE(CouponID int,Position tinyint,RewardID int);
INSERT @Map VALUES
(5889,1,11251),
(5889,2,11287),
(5889,3,11323),
(5889,4,11359),
(5889,5,11395),
(5889,6,11431),
(5889,7,11467),
(5889,8,11503),
(5889,9,11539),
(5890,1,13933),
(5890,2,14005),
(5890,3,14041),
(5890,4,14077),
(5890,5,14113),
(5890,6,14149),
(5891,1,14797),
(5891,2,14833),
(5891,3,14869),
(5892,1,11611);
INSERT dbo._GoriReward(CouponID,Position,RewardID,Enabled)
 SELECT m.CouponID,m.Position,m.RewardID,1 FROM @Map m
 WHERE NOT EXISTS(SELECT 1 FROM dbo._GoriReward r WITH(UPDLOCK,HOLDLOCK)
 WHERE r.CouponID=m.CouponID AND r.Position=m.Position);
IF EXISTS(SELECT CouponID,Position,RewardID FROM @Map EXCEPT
 SELECT CouponID,Position,RewardID FROM dbo._GoriChoices WHERE MaxStack=35 AND RewardData>0)
 THROW 51010,'Stack mapping mismatch',1;
COMMIT TRANSACTION;
GO

IF (SELECT COUNT(*) FROM dbo._GoriChoices WHERE CouponID IN (24857,5889,5890,5891,5892))<>22 THROW 51203,'Check Gori mappings',1;
COMMIT TRANSACTION;
SELECT CouponID,COUNT(*) AS Choices FROM dbo._GoriChoices GROUP BY CouponID;
GO

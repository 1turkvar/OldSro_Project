SET ANSI_NULLS ON;
SET QUOTED_IDENTIFIER ON;
GO
IF SCHEMA_ID('ItemChest') IS NULL EXEC ('CREATE SCHEMA ItemChest AUTHORIZATION dbo');
GO
IF OBJECT_ID('ItemChest.Purchase', 'U') IS NULL
BEGIN
    SET XACT_ABORT ON;
    BEGIN TRANSACTION;
    CREATE TABLE ItemChest.Purchase
    (
        UserJID int NOT NULL,
        RequestID uniqueidentifier NOT NULL,
        CharID int NOT NULL,
        PackageID int NOT NULL,
        OwnCost int NOT NULL,
        GiftCost int NOT NULL,
        PointCost int NOT NULL,
        Payload nvarchar(max) NOT NULL,
        CreatedAt datetime2 NOT NULL DEFAULT SYSUTCDATETIME(),
        CONSTRAINT PK_ItemChestPurchase PRIMARY KEY (UserJID, RequestID)
    );

    CREATE TABLE ItemChest.Entry
    (
        ID int IDENTITY NOT NULL PRIMARY KEY,
        UserJID int NOT NULL,
        RequestID uniqueidentifier NOT NULL,
        RefItemID int NOT NULL,
        Amount int NOT NULL CHECK (Amount > 0),
        PendingCharID int NULL,
        ReceivedCharID int NULL,
        ReceivedItemID bigint NULL,
        ReceivedAt datetime2 NULL,
        FOREIGN KEY (UserJID, RequestID) REFERENCES ItemChest.Purchase (UserJID, RequestID),
        CHECK ((ReceivedAt IS NULL AND ReceivedItemID IS NULL AND ReceivedCharID IS NULL)
            OR (ReceivedAt IS NOT NULL AND ReceivedItemID IS NOT NULL AND ReceivedCharID IS NOT NULL AND PendingCharID IS NULL))
    );
    CREATE INDEX IX_ItemChestEntry_Account ON ItemChest.Entry (UserJID, ReceivedAt, ID);
    COMMIT TRANSACTION;
END;
GO
-- Trusted server/API input. Prices and the item list must be resolved server-side.
CREATE OR ALTER PROCEDURE ItemChest.Deposit
    @UserJID int, @CharID int, @RequestID uniqueidentifier, @PackageID int,
    @OwnCost int, @GiftCost int, @PointCost int, @Items xml, @Silent bit=0
AS
BEGIN
    SET NOCOUNT ON;
    SET XACT_ABORT ON;
    IF @UserJID IS NULL OR @CharID IS NULL OR @RequestID IS NULL OR @PackageID IS NULL
        OR @OwnCost IS NULL OR @GiftCost IS NULL OR @PointCost IS NULL OR @Items IS NULL
        OR @UserJID <= 0 OR @CharID <= 0 OR @PackageID < 0
        OR @OwnCost < 0 OR @GiftCost < 0 OR @PointCost < 0
        OR CONVERT(bigint, @OwnCost) + @GiftCost + @PointCost > 2147483647
        OR (@PackageID = 0 AND (@OwnCost > 0 OR @GiftCost > 0 OR @PointCost > 0))
        THROW 51000, 'Invalid Item Chest deposit.', 1;

    DECLARE @Rows table (RefItemID int NOT NULL, Amount int NOT NULL);
    INSERT @Rows(RefItemID, Amount)
        SELECT n.value('@ref', 'int'), n.value('@qty', 'int') FROM @Items.nodes('/items/item') AS x(n);
    DECLARE @Count int = (SELECT COUNT(*) FROM @Rows);
    IF @Count NOT BETWEEN 1 AND 60 OR EXISTS (SELECT 1 FROM @Rows WHERE RefItemID <= 0 OR Amount <= 0)
        THROW 51001, 'Invalid Item Chest item list.', 1;

    DECLARE @Payload nvarchar(max) = CONVERT(nvarchar(max), @Items);
    DECLARE @Lock int, @Result int;
    DECLARE @Resource nvarchar(80) = CONCAT('ItemChest:', @UserJID);
    DECLARE @Own int = @OwnCost, @Gift int = @GiftCost, @Point int = @PointCost;

    BEGIN TRY
        BEGIN TRANSACTION;
        EXEC @Lock = sys.sp_getapplock @Resource=@Resource, @LockMode='Exclusive', @LockOwner='Transaction', @LockTimeout=3000;
        IF @Lock < 0 THROW 51002, 'Item Chest account is busy.', 1;
        IF NOT EXISTS (SELECT 1 FROM dbo._User WHERE UserJID=@UserJID AND CharID=@CharID)
            THROW 51003, 'Item Chest character ownership mismatch.', 1;

        IF EXISTS (SELECT 1 FROM ItemChest.Purchase WHERE UserJID=@UserJID AND RequestID=@RequestID)
        BEGIN
            IF NOT EXISTS (SELECT 1 FROM ItemChest.Purchase WHERE UserJID=@UserJID AND RequestID=@RequestID
                AND CharID=@CharID AND PackageID=@PackageID AND OwnCost=@OwnCost AND GiftCost=@GiftCost
                AND PointCost=@PointCost AND Payload COLLATE Latin1_General_BIN2=@Payload COLLATE Latin1_General_BIN2)
                THROW 51004, 'Item Chest request parameters changed.', 1;
            IF @PackageID>0
            BEGIN
                SELECT @Own=silk_own,@Gift=silk_gift,@Point=silk_point
                    FROM SRO_VT_ACCOUNT.dbo.sk_silk WHERE JID=@UserJID;
                IF @@ROWCOUNT<>1 THROW 51007, 'Item Chest Silk account not available.', 1;
            END;
            COMMIT TRANSACTION;
            IF @Silent=0 SELECT CAST(2 AS int) AS ResultCode,@Own AS OwnSilk,@Gift AS GiftSilk,@Point AS SilkPoint;
            RETURN;
        END;

        IF @Count + (SELECT COUNT(*) FROM ItemChest.Entry WHERE UserJID=@UserJID AND ReceivedAt IS NULL) > 60
            THROW 51005, 'Item Chest is full.', 1;
        IF EXISTS
        (
            SELECT 1 FROM @Rows k
            LEFT JOIN dbo._RefObjCommon r ON r.ID=k.RefItemID AND r.Service=1 AND r.TypeID1=3 AND r.TypeID2=3
            LEFT JOIN dbo._RefObjItem i ON i.ID=r.Link
            WHERE i.ID IS NULL OR i.MaxStack IS NULL OR k.Amount>i.MaxStack
        ) THROW 51006, 'Unsupported Item Chest item or quantity.', 1;

        INSERT ItemChest.Purchase(UserJID,RequestID,CharID,PackageID,OwnCost,GiftCost,PointCost,Payload)
            VALUES(@UserJID,@RequestID,@CharID,@PackageID,@OwnCost,@GiftCost,@PointCost,@Payload);
        INSERT ItemChest.Entry(UserJID,RequestID,RefItemID,Amount)
            SELECT @UserJID,@RequestID,RefItemID,Amount FROM @Rows;

        IF @OwnCost > 0 OR @GiftCost > 0 OR @PointCost > 0
        BEGIN
            EXEC @Result = SRO_VT_ACCOUNT.dbo._ConsumeSilkByGameServer
                @UserJID, @Own OUTPUT, @Gift OUTPUT, @Point OUTPUT, 0, @CharID, @PackageID, 0;
            IF @Result IS NULL OR @Result <> 1 THROW 51007, 'Item Chest Silk payment failed.', 1;
        END;

        COMMIT TRANSACTION;
        IF @Silent=0 SELECT CAST(1 AS int) AS ResultCode,@Own AS OwnSilk,@Gift AS GiftSilk,@Point AS SilkPoint;
    END TRY
    BEGIN CATCH
        IF XACT_STATE() <> 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH;
END;
GO
CREATE OR ALTER PROCEDURE ItemChest.RequestClaim @UserJID int, @CharID int, @EntryID int
AS
BEGIN
    SET NOCOUNT ON;
    IF NOT EXISTS (SELECT 1 FROM dbo._User WHERE UserJID=@UserJID AND CharID=@CharID) RETURN;
    UPDATE ItemChest.Entry SET PendingCharID=@CharID
        WHERE UserJID=@UserJID AND ID=@EntryID AND ReceivedAt IS NULL
            AND (PendingCharID IS NULL OR PendingCharID=@CharID);
    IF @@ROWCOUNT=1 SELECT CAST(1 AS int) AS ResultCode;
END;
GO
-- Call before GameServer loads the character's inventory, after the previous session was saved.
CREATE OR ALTER PROCEDURE ItemChest.DeliverPending @UserJID int, @CharID int
AS
BEGIN
    SET NOCOUNT ON;
    SET XACT_ABORT ON;
    DECLARE @Resource nvarchar(80) = CONCAT('ItemChest:', @UserJID);
    DECLARE @Lock int, @ID int, @Ref int, @Amount int, @Slot tinyint, @ItemID int, @Serial bigint;
    BEGIN TRY
        BEGIN TRANSACTION;
        EXEC @Lock = sys.sp_getapplock @Resource=@Resource, @LockMode='Exclusive', @LockOwner='Transaction', @LockTimeout=3000;
        IF @Lock < 0 THROW 51002, 'Item Chest account is busy.', 1;
        IF NOT EXISTS (SELECT 1 FROM dbo._User WHERE UserJID=@UserJID AND CharID=@CharID)
            THROW 51003, 'Item Chest character ownership mismatch.', 1;

        WHILE 1=1
        BEGIN
            SET @ID=NULL;
            SELECT TOP (1) @ID=e.ID,@Ref=e.RefItemID,@Amount=e.Amount
            FROM ItemChest.Entry e WITH (UPDLOCK)
            JOIN dbo._RefObjCommon r ON r.ID=e.RefItemID AND r.Service=1 AND r.TypeID1=3 AND r.TypeID2=3
            JOIN dbo._RefObjItem i ON i.ID=r.Link AND e.Amount<=i.MaxStack
            WHERE e.UserJID=@UserJID AND e.PendingCharID=@CharID AND e.ReceivedAt IS NULL
            ORDER BY e.ID;
            IF @ID IS NULL BREAK;

            SET @Slot=NULL;
            SELECT TOP (1) @Slot=i.Slot FROM dbo._Inventory i WITH (UPDLOCK,HOLDLOCK)
            JOIN dbo._Char c ON c.CharID=i.CharID
            WHERE i.CharID=@CharID AND i.Slot>=13 AND i.Slot<c.InventorySize AND i.Slot<255 AND i.ItemID=0
            ORDER BY i.Slot;
            IF @Slot IS NULL BREAK;

            SET @Serial=0;
            EXEC @ItemID=dbo._STRG_ALLOC_ITEM_NoTX @Serial OUTPUT;
            IF @ItemID IS NULL OR @ItemID<=0 OR @Serial IS NULL OR @Serial<=0
                THROW 51008, 'Item Chest allocation failed.', 1;
            UPDATE dbo._Items SET RefItemID=@Ref,Data=@Amount,OptLevel=0,Variance=0,MagParamNum=0
                WHERE ID64=@ItemID AND Serial64=@Serial AND RefItemID=0;
            IF @@ROWCOUNT<>1 THROW 51009, 'Item Chest item initialization failed.', 1;
            UPDATE dbo._Inventory SET ItemID=@ItemID WHERE CharID=@CharID AND Slot=@Slot AND ItemID=0;
            IF @@ROWCOUNT<>1 THROW 51010, 'Item Chest inventory slot changed.', 1;
            UPDATE ItemChest.Entry SET PendingCharID=NULL,ReceivedCharID=@CharID,ReceivedItemID=@ItemID,
                ReceivedAt=SYSUTCDATETIME() WHERE ID=@ID AND ReceivedAt IS NULL;
            IF @@ROWCOUNT<>1 THROW 51011, 'Item Chest claim state changed.', 1;
        END;
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF XACT_STATE() <> 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH;
END;
GO

-- A 1 at position slot+1 means that the locked GameServer inventory also has a free slot.
CREATE OR ALTER PROCEDURE ItemChest.TakeLive
    @JID int, @CharID int, @EntryID int, @All bit, @Free varchar(255)
AS
BEGIN
    SET NOCOUNT ON;
    SET XACT_ABORT ON;
    DECLARE @Key nvarchar(80)=CONCAT('ItemChest:',@JID), @Lock int, @N int, @I int=1,
            @ID int, @Ref int, @Qty int, @Slot tinyint, @Item int, @Serial bigint;
    DECLARE @Rows TABLE(N int PRIMARY KEY, ID int UNIQUE, Ref int, Qty int, Slot tinyint, Item int, Serial bigint);
    BEGIN TRY
        BEGIN TRANSACTION;
        EXEC @Lock=sys.sp_getapplock @Resource=@Key,@LockMode='Exclusive',@LockOwner='Transaction',@LockTimeout=3000;
        IF @Lock<0 THROW 51300,'Chest busy',1;
        IF NOT EXISTS(SELECT 1 FROM dbo._User WITH(HOLDLOCK) WHERE UserJID=@JID AND CharID=@CharID)
            THROW 51301,'Character mismatch',1;
        INSERT @Rows(N,ID,Ref,Qty)
        SELECT ROW_NUMBER() OVER(ORDER BY ID),ID,RefItemID,Amount
        FROM ItemChest.Entry WITH(UPDLOCK,HOLDLOCK)
        WHERE UserJID=@JID AND ReceivedAt IS NULL AND (PendingCharID IS NULL OR PendingCharID=@CharID)
          AND (ID=@EntryID OR (@All=1 AND ID<@EntryID));
        SET @N=@@ROWCOUNT;
        IF @N>60 OR EXISTS(SELECT 1 FROM @Rows t WHERE NOT EXISTS(
            SELECT 1 FROM dbo._RefObjCommon r JOIN dbo._RefObjItem i ON i.ID=r.Link
            WHERE r.ID=t.Ref AND r.Service=1 AND r.TypeID1=3 AND r.TypeID2=3 AND t.Qty BETWEEN 1 AND i.MaxStack))
            THROW 51302,'Invalid entry',1;
        ;WITH Slots AS (
            SELECT ROW_NUMBER() OVER(ORDER BY i.Slot) AS N,i.Slot
            FROM dbo._Inventory i WITH(UPDLOCK,HOLDLOCK) JOIN dbo._Char c ON c.CharID=i.CharID
            WHERE i.CharID=@CharID AND i.Slot>=13 AND i.Slot<c.InventorySize AND i.Slot<255
              AND i.ItemID=0 AND SUBSTRING(@Free,CONVERT(int,i.Slot)+1,1)='1'
        )
        UPDATE t SET Slot=s.Slot FROM @Rows t JOIN Slots s ON s.N=t.N;
        IF @@ROWCOUNT<>@N
        BEGIN
            COMMIT;
            SELECT 0 AS ID,0 AS Ref,0 AS Qty,0 AS Slot,0 AS Item,CAST(0 AS bigint) AS Serial;
            RETURN;
        END;
        WHILE @I<=@N
        BEGIN
            SELECT @ID=ID,@Ref=Ref,@Qty=Qty,@Slot=Slot FROM @Rows WHERE N=@I;
            SET @Serial=0;
            EXEC @Item=dbo._STRG_ALLOC_ITEM_NoTX @Serial OUTPUT;
            IF ISNULL(@Item,0)<=0 OR ISNULL(@Serial,0)<=0 THROW 51303,'Allocation failed',1;
            UPDATE dbo._Items SET RefItemID=@Ref,Data=@Qty,OptLevel=0,Variance=0,MagParamNum=0
                WHERE ID64=@Item AND Serial64=@Serial AND RefItemID=0;
            IF @@ROWCOUNT<>1 THROW 51304,'Item mismatch',1;
            UPDATE dbo._Inventory SET ItemID=@Item WHERE CharID=@CharID AND Slot=@Slot AND ItemID=0;
            IF @@ROWCOUNT<>1 THROW 51305,'Inventory changed',1;
            UPDATE ItemChest.Entry SET PendingCharID=NULL,ReceivedCharID=@CharID,ReceivedItemID=@Item,
                ReceivedAt=SYSUTCDATETIME() WHERE UserJID=@JID AND ID=@ID AND ReceivedAt IS NULL;
            IF @@ROWCOUNT<>1 THROW 51306,'Already received',1;
            UPDATE @Rows SET Item=@Item,Serial=@Serial WHERE N=@I;
            SET @I+=1;
        END;
        COMMIT;
        SELECT ID,Ref,Qty,Slot,Item,Serial FROM @Rows ORDER BY N;
    END TRY
    BEGIN CATCH
        IF XACT_STATE()<>0 ROLLBACK;
        THROW;
    END CATCH;
END;
GO

-- Only queue entries visible at the time the user pressed Take All.
CREATE OR ALTER PROCEDURE ItemChest.RequestAll @JID int,@CharID int,@LastID int
AS
BEGIN
    SET NOCOUNT ON;
    UPDATE e SET PendingCharID=@CharID FROM ItemChest.Entry e
    WHERE e.UserJID=@JID AND e.ID<=@LastID AND e.PendingCharID IS NULL AND e.ReceivedAt IS NULL
        AND EXISTS(SELECT 1 FROM dbo._User WHERE UserJID=@JID AND CharID=@CharID);
    IF @@ROWCOUNT>0 SELECT CAST(1 AS int) AS ResultCode;
END;
GO

IF COL_LENGTH('ItemChest.Purchase','RewardSource') IS NULL
    ALTER TABLE ItemChest.Purchase ADD RewardSource tinyint NULL;
GO
CREATE OR ALTER PROCEDURE ItemChest.GrantReward
    @JID int,@CharID int,@Code varchar(128),@Amount int,@Source int,@Request uniqueidentifier,
    @Issuer int=0
AS
BEGIN
    SET NOCOUNT ON;
    SET XACT_ABORT ON;
    DECLARE @Ref int,@Payload xml,@Previous tinyint;
    IF @Source NOT IN(3,4,5,6,7) OR @Amount NOT BETWEEN 1 AND 65535 OR @Request IS NULL
        THROW 51230,'Invalid reward.',1;
    SELECT @Ref=r.ID FROM dbo._RefObjCommon r JOIN dbo._RefObjItem i ON i.ID=r.Link
        WHERE r.Service=1 AND r.CodeName128=@Code AND r.TypeID1=3 AND r.TypeID2=3 AND i.MaxStack>=@Amount;
    IF @Ref IS NULL RETURN 0;
    SET @Payload=(SELECT @Ref AS [@ref], @Amount AS [@qty] FOR XML PATH('item'),ROOT('items'),TYPE);
    BEGIN TRY
        BEGIN TRANSACTION;
        EXEC ItemChest.Deposit @JID,@CharID,@Request,0,0,0,0,@Payload,1;
        SELECT @Previous=RewardSource FROM ItemChest.Purchase WHERE UserJID=@JID AND RequestID=@Request;
        IF @Previous IS NOT NULL AND @Previous<>@Source THROW 51231,'Conflicting reward source.',1;
        UPDATE ItemChest.Purchase SET RewardSource=@Source WHERE UserJID=@JID AND RequestID=@Request;
        COMMIT;
        RETURN 1;
    END TRY
    BEGIN CATCH
        IF XACT_STATE()<>0 ROLLBACK;
        IF ERROR_NUMBER() IN(51003,51005,51006) RETURN 0;
        THROW;
    END CATCH
END;
GO
IF OBJECT_ID('ItemChest.GiftBatch','U') IS NULL
    CREATE TABLE ItemChest.GiftBatch(RequestID uniqueidentifier PRIMARY KEY, Issuer int NOT NULL,
        Code varchar(128) NOT NULL, Amount int NOT NULL, CreatedAt datetime2 NOT NULL DEFAULT SYSUTCDATETIME(),
        RecipientCount int NOT NULL DEFAULT 0, Delivered int NULL);
GO
CREATE OR ALTER PROCEDURE ItemChest.Gift
    @Issuer int,@Request uniqueidentifier,@Code varchar(128),@Amount int,@Name varchar(64),@Online xml
AS
BEGIN
    SET NOCOUNT ON;
    SET XACT_ABORT ON;
    DECLARE @Users TABLE(JID int PRIMARY KEY,CharID int);
    IF @Name<>''
        INSERT @Users SELECT u.UserJID,u.CharID FROM dbo._User u JOIN dbo._Char c ON c.CharID=u.CharID
          WHERE c.CharName16=@Name AND c.Deleted=0;
    ELSE
        INSERT @Users SELECT n.value('@j','int'),n.value('@c','int') FROM @Online.nodes('/u') AS x(n);
    INSERT ItemChest.GiftBatch(RequestID,Issuer,Code,Amount,RecipientCount)
        SELECT @Request,@Issuer,@Code,@Amount,COUNT(*) FROM @Users;
    DECLARE @JID int,@CharID int,@Result int,@Sent int=0;
    DECLARE recipients CURSOR LOCAL FAST_FORWARD FOR SELECT JID,CharID FROM @Users;
    OPEN recipients;
    FETCH NEXT FROM recipients INTO @JID,@CharID;
    WHILE @@FETCH_STATUS=0
    BEGIN
        EXEC @Result=ItemChest.GrantReward @JID,@CharID,@Code,@Amount,5,@Request,@Issuer;
        IF @Result=1 SET @Sent+=1;
        FETCH NEXT FROM recipients INTO @JID,@CharID;
    END;
    CLOSE recipients;
    DEALLOCATE recipients;
    UPDATE ItemChest.GiftBatch SET Delivered=@Sent WHERE RequestID=@Request;
    SELECT @Sent AS Delivered;
END;
GO

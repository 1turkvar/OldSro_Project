-- SRO_VT_SHARD. Receipts are permanent; only committed requests are visible.
IF OBJECT_ID('dbo._SilkPurchaseReceipt','U') IS NULL
CREATE TABLE dbo._SilkPurchaseReceipt
(
    RequestID uniqueidentifier NOT NULL PRIMARY KEY NONCLUSTERED,
    JID int NOT NULL, CharID int NOT NULL, PackageID int NOT NULL,
    OwnCost int NOT NULL, GiftCost int NOT NULL, PointCost int NOT NULL,
    CreatedUTC datetime2 NOT NULL DEFAULT SYSUTCDATETIME()
);
GO
CREATE OR ALTER PROCEDURE dbo._SilkPurchase
    @JID int, @CharID int, @PackageID int, @Count smallint, @ShopID int,
    @Own int OUTPUT, @Gift int OUTPUT, @Point int OUTPUT,
    @RequestID uniqueidentifier, @Expected varchar(2550),
    @Legacy tinyint=0, @Slot tinyint=NULL, @Ref int=NULL, @Data int=NULL,
    @Opt tinyint=0, @Variance bigint=0, @Item bigint=NULL OUTPUT, @Serial bigint=NULL OUTPUT
AS
BEGIN
    SET NOCOUNT ON;
    SET XACT_ABORT ON;
    DECLARE @err int=-2001,@pay int,@size int,@name varchar(64),@owner int,
            @code varchar(129),@copies int,@qty int,@kind int,@t3 int,@t4 int,
            @magic tinyint,@m1 bigint,@m2 bigint,@m3 bigint,@m4 bigint,@m5 bigint,@m6 bigint,
            @m7 bigint,@m8 bigint,@m9 bigint,@m10 bigint,@m11 bigint,@m12 bigint,
            @left int,@off int=1,@bin varbinary(1275),@actual int=0,
            @a int=@Own,@g int=@Gift,@p int=@Point;
    DECLARE @slots TABLE(Slot tinyint PRIMARY KEY,Ref int NOT NULL);
    DECLARE @rows TABLE(Operation tinyint,Slot int,RefItemSerial64 bigint,RefItemDBID bigint,
                        RefItemID int,Type tinyint,SubType tinyint);
    SELECT @Item=0,@Serial=0;
    IF @@TRANCOUNT<>0 THROW 51603,'Silk purchase requires its own transaction',1;
    BEGIN TRY
        BEGIN TRANSACTION;
        IF ISNULL(@Own,-1)<0 OR ISNULL(@Gift,-1)<0 OR ISNULL(@Point,-1)<0 GOTO Reject;
        SET @err=-2002;
        IF @Own=0 AND @Gift=0 AND @Point=0 GOTO Reject;
        IF @RequestID IS NULL SET @RequestID=NEWID();
        IF @RequestID='00000000-0000-0000-0000-000000000000' GOTO Reject;
        SET @err=-6001;
        SELECT @owner=UserJID FROM dbo._User WITH(HOLDLOCK) WHERE CharID=@CharID;
        IF @@ROWCOUNT<>1 OR @owner IS NULL OR @owner<=0 OR (@JID IS NOT NULL AND @JID<>@owner) GOTO Reject;
        SET @JID=@owner;
        SELECT @size=InventorySize,@name=CharName16 FROM dbo._Char WITH(UPDLOCK,HOLDLOCK)
            WHERE CharID=@CharID AND Deleted=0;
        IF @@ROWCOUNT<>1 OR @size IS NULL GOTO Reject;
        SET @err=-6003;
        IF EXISTS(SELECT 1 FROM dbo._SilkPurchaseReceipt WITH(UPDLOCK,HOLDLOCK) WHERE RequestID=@RequestID) GOTO Reject;
        SET @err=-1001;
        IF @Legacy=0
        BEGIN
            IF ISNULL(@Count,0)<1 OR ISNULL(@PackageID,0)<=0 GOTO Reject;
            SELECT @code=CodeName128 FROM dbo._RefPackageItem WITH(HOLDLOCK) WHERE ID=@PackageID AND Service=1;
            IF @@ROWCOUNT<>1 GOTO Reject;
            SELECT @qty=COUNT(*) FROM dbo._RefScrapOfPackageItem WITH(HOLDLOCK)
                WHERE Service=1 AND RefPackageItemCodeName=@code;
            IF @qty=0 GOTO Reject;
            EXEC @copies=dbo._GetNeededSlotCountByBuyPackageItem @code,@Count;
            IF @copies NOT BETWEEN 1 AND 5 OR @copies*@qty>@size-13 GOTO Reject;
            IF @Expected IS NOT NULL
            BEGIN
                IF DATALENGTH(@Expected)<>10*@copies*@qty GOTO Reject;
                SET @bin=CONVERT(varbinary(1275),@Expected,2);
                WHILE @off<=DATALENGTH(@bin)
                BEGIN
                    INSERT @slots VALUES(CONVERT(tinyint,SUBSTRING(@bin,@off,1)),CONVERT(int,SUBSTRING(@bin,@off+1,4)));
                    SET @off+=5;
                END;
            END;
            IF @ShopID IS NOT NULL
            BEGIN
                SET @err=-200;
                -- The stock table can use a different collation from the reference tables.
                DECLARE @shopCode varchar(129);
                SELECT @shopCode=CodeName128 FROM dbo._RefShopGroup WITH(HOLDLOCK) WHERE ID=@ShopID;
                IF @@ROWCOUNT<>1 GOTO Reject;
                UPDATE dbo._ShopItemStockQuantity SET StockQuantity=StockQuantity-@copies
                WHERE RefShopGroupCodeName=@shopCode AND RefPackageItemCodeName=@code AND StockQuantity>=@copies;
                IF @@ROWCOUNT<>1 GOTO Reject;
            END;
        END
        ELSE
        BEGIN
            IF @Legacy NOT IN (1,2) OR @Slot IS NULL OR @Ref IS NULL OR @Data IS NULL GOTO Reject;
            SET @PackageID=0;
            SELECT @qty=1,@copies=1;
        END;
        INSERT dbo._SilkPurchaseReceipt(RequestID,JID,CharID,PackageID,OwnCost,GiftCost,PointCost)
            VALUES(@RequestID,@JID,@CharID,@PackageID,@Own,@Gift,@Point);
        -- Single-item legacy calls have no package ID. Shard and IP follow _UPDATE_COST.
        EXEC @pay=SRO_VT_ACCOUNT.dbo._ConsumeSilkByGameServer
            @JID,@a OUTPUT,@g OUTPUT,@p OUTPUT,0,@CharID,@PackageID,0;
        IF ISNULL(@pay,0)<>1
        BEGIN
            SET @err=CASE WHEN @pay<0 THEN @pay ELSE -3003 END;
            GOTO Reject;
        END;
        IF @Legacy=0
        BEGIN
            DECLARE parts CURSOR LOCAL FAST_FORWARD FOR
            SELECT r.ID,r.TypeID2,r.TypeID3,r.TypeID4,s.OptLevel,s.Variance,s.Data,s.MagParamNum,
                   s.MagParam1,s.MagParam2,s.MagParam3,s.MagParam4,s.MagParam5,s.MagParam6,
                   s.MagParam7,s.MagParam8,s.MagParam9,s.MagParam10,s.MagParam11,s.MagParam12
            FROM dbo._RefScrapOfPackageItem s JOIN dbo._RefObjCommon r WITH(HOLDLOCK)
              ON r.CodeName128=s.RefItemCodeName AND r.TypeID1=3 AND r.Service=1
            WHERE s.RefPackageItemCodeName=@code AND s.Service=1 ORDER BY s.[Index];
            OPEN parts;
        END;
        SET @err=-1002;
        WHILE @actual<@qty*@copies
        BEGIN
            IF @Legacy=0
            BEGIN
                FETCH NEXT FROM parts INTO @Ref,@kind,@t3,@t4,@Opt,@Variance,@Data,@magic,
                    @m1,@m2,@m3,@m4,@m5,@m6,@m7,@m8,@m9,@m10,@m11,@m12;
                IF @@FETCH_STATUS<>0 GOTO Reject;
                IF @qty=1 AND @kind=3 AND @Data=0 SET @Data=@Count;
            END;
            SET @left=@copies;
            WHILE @left>0
            BEGIN
                IF @Legacy=0
                BEGIN
                    SET @Slot=NULL;
                    IF @Expected IS NULL
                        SELECT TOP(1) @Slot=Slot FROM dbo._Inventory WITH(UPDLOCK,HOLDLOCK)
                        WHERE CharID=@CharID AND Slot>=13 AND Slot<@size AND ItemID=0 ORDER BY Slot;
                    ELSE
                    BEGIN
                        SELECT TOP(1) @Slot=Slot FROM @slots WHERE Ref=@Ref ORDER BY Slot;
                        DELETE @slots WHERE Slot=@Slot;
                    END;
                END;
                IF @Slot IS NULL OR @Slot<13 OR @Slot>=@size OR NOT EXISTS
                    (SELECT 1 FROM dbo._Inventory WITH(UPDLOCK,HOLDLOCK) WHERE CharID=@CharID AND Slot=@Slot AND ItemID=0) GOTO Reject;
                SELECT @Item=0,@Serial=0;
                IF @Legacy=1
                    EXEC dbo._STRG_ADD_EXPENDABLE_NoTX @Item OUTPUT,@Serial OUTPUT,8,@CharID,@Slot,@Ref,@Data;
                ELSE IF @Legacy=2
                    EXEC dbo._STRG_ADD_EQUIP_NORMAL_NoTX @Item OUTPUT,@Serial OUTPUT,8,@CharID,@Slot,@Ref,@Opt,@Variance,@Data;
                ELSE IF @kind=1 AND @magic=0
                    EXEC dbo._STRG_ADD_EQUIP_NORMAL_NoTX @Item OUTPUT,@Serial OUTPUT,24,@CharID,@Slot,@Ref,@Opt,@Variance,@Data;
                ELSE IF @kind=1 OR (@kind IN (2,3) AND @t3=14 AND @t4=2)
                    EXEC dbo._STRG_ADD_ITEM_MAGIC_NoTX @Item OUTPUT,@Serial OUTPUT,8,@CharID,@Slot,@Ref,@Opt,@Variance,@Data,
                        @magic,@m1,@m2,@m3,@m4,@m5,@m6,@m7,@m8,@m9,@m10,@m11,@m12;
                ELSE IF @kind IN (2,3) AND @t3=11 AND @t4 IN (1,2)
                    EXEC dbo._STRG_ADD_ALCHEMYSTONE_NoTX @Item OUTPUT,@Serial OUTPUT,8,@CharID,@Slot,@Ref,@Opt,@Data;
                ELSE IF @kind IN (2,3) AND @t3=8
                    GOTO Reject; -- trade specialties require a COS inventory, not the mall
                ELSE IF @kind IN (2,3)
                    EXEC dbo._STRG_ADD_EXPENDABLE_NoTX @Item OUTPUT,@Serial OUTPUT,24,@CharID,@Slot,@Ref,@Data;
                IF ISNULL(@Item,0)<=0 OR ISNULL(@Serial,0)=0 OR NOT EXISTS
                    (SELECT 1 FROM dbo._Inventory v JOIN dbo._Items i ON i.ID64=v.ItemID
                     WHERE v.CharID=@CharID AND v.Slot=@Slot AND i.ID64=@Item AND i.RefItemID=@Ref AND i.Serial64=@Serial)
                    GOTO Reject;
                INSERT @rows VALUES(24,@Slot,@Serial,@Item,@Ref,0,1);
                SET @left-=1;
                SET @actual+=1;
            END;
        END;
        IF @Legacy=0
        BEGIN
            CLOSE parts;
            DEALLOCATE parts;
            INSERT @rows VALUES(24,255,@a,2,0,1,0),(24,254,@g,4,0,1,0),(24,253,@p,16,0,1,0);
        END;
        COMMIT TRANSACTION;
        SELECT @Own=@a,@Gift=@g,@Point=@p;
        IF @Legacy=0 SELECT * FROM @rows ORDER BY Type,Slot;
        RETURN 1;
Reject:
        ROLLBACK TRANSACTION;
        SELECT @Item=@err,@Serial=0;
        IF @Legacy=0 SELECT CAST(24 AS tinyint),CONVERT(int,CASE WHEN @err=-200 THEN 0x80010002 ELSE 0x80010003 END),
            CAST(0 AS bigint),CAST(0 AS bigint),0,CAST(2 AS tinyint),CAST(0 AS tinyint);
        RETURN @err;
    END TRY
    BEGIN CATCH
        IF XACT_STATE()<>0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO
CREATE OR ALTER PROCEDURE dbo._STRG_BUY_CASHITEM_EXP
    @NewItemID bigint OUTPUT,@Serial64 bigint OUTPUT,@JID int,@CharID int,@Slot tinyint,
    @RefItemID int,@Data int,@Silk_Own int OUTPUT,@Silk_Gift int OUTPUT,@Mileage int OUTPUT,
    @RequestID uniqueidentifier=NULL
AS
BEGIN
    SET NOCOUNT ON;
    IF ISNULL(@JID,0)<=0
    BEGIN
        SELECT @NewItemID=-6001,@Serial64=0;
        RETURN;
    END;
    EXEC dbo._SilkPurchase @JID,@CharID,0,1,NULL,@Silk_Own OUTPUT,@Silk_Gift OUTPUT,@Mileage OUTPUT,
        @RequestID,NULL,1,@Slot,@RefItemID,@Data,0,0,@NewItemID OUTPUT,@Serial64 OUTPUT;
END;
GO
CREATE OR ALTER PROCEDURE dbo._STRG_BUY_CASHITEM_EQUIP_NORMAL
    @NewItemID bigint OUTPUT,@Serial64 bigint OUTPUT,@JID int,@CharID int,@Slot tinyint,
    @RefItemID int,@OptLevel tinyint,@Variance bigint,@Data int,@Silk_Own int OUTPUT,@Silk_Gift int OUTPUT,@Mileage int OUTPUT,
    @RequestID uniqueidentifier=NULL
AS
BEGIN
    SET NOCOUNT ON;
    IF ISNULL(@JID,0)<=0
    BEGIN
        SELECT @NewItemID=-6001,@Serial64=0;
        RETURN;
    END;
    EXEC dbo._SilkPurchase @JID,@CharID,0,1,NULL,@Silk_Own OUTPUT,@Silk_Gift OUTPUT,@Mileage OUTPUT,
        @RequestID,NULL,2,@Slot,@RefItemID,@Data,@OptLevel,@Variance,@NewItemID OUTPUT,@Serial64 OUTPUT;
END;
GO
-- Keep the existing shop code for operations 8, 19 and 43.
-- Insert the dispatch before any stock, allocation or transaction in the two old entry points.
DECLARE @stock bit=0,@proc sysname,@sql nvarchar(max),@pos int,@dispatch nvarchar(max);
WHILE 1=1
BEGIN
    SET @proc=CASE WHEN @stock=0 THEN '_STRG_ADD_PACKAGEITEM_CORE' ELSE '_STRG_ADD_PACKAGEITEM_WITH_STOCKQUANTITY' END;
    SET @sql=OBJECT_DEFINITION(OBJECT_ID('dbo.'+@proc));
    IF @sql IS NULL THROW 51611,'Package entry point not found',1;
    IF CHARINDEX('dbo._SilkPurchase',@sql)=0
    BEGIN
        SET @pos=CHARINDEX('CREATE',@sql COLLATE Latin1_General_CI_AS);
        IF @pos=0 THROW 51612,'Review changed package procedure before installing',1;
        SET @sql=STUFF(@sql,1,@pos+5,'ALTER');
        SET @pos=CHARINDEX('@CreaterName',@sql COLLATE Latin1_General_CI_AS);
        IF @pos=0 THROW 51613,'Unexpected creator parameter',1;
        SET @pos=CHARINDEX('AS',@sql COLLATE Latin1_General_CI_AS,@pos);
        IF @pos=0 THROW 51614,'Unexpected package signature',1;
        SET @dispatch=N'
    IF @Operation=24
    BEGIN
        DECLARE @silkResult int;
        IF (@PaymentDevice & ~22)<>0 OR (@PaymentDevice & 22)=0 RETURN -2001;
        EXEC @silkResult=dbo._SilkPurchase NULL,@CharID,@RefPackageItemID,@Count,'+
            CASE WHEN @stock=1 THEN '@RefShopGroupID' ELSE 'NULL' END+N',
            @OwnSilkToPay,@GiftSilkToPay,@MileageToPay,NULL,NULL;
        RETURN @silkResult;
    END;
';
        SET @sql=STUFF(@sql,@pos+2,0,@dispatch);
        EXEC sys.sp_executesql @sql;
    END;
    IF @stock=1 BREAK;
    SET @stock=1;
END;
GO

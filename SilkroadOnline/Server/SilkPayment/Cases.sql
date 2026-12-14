-- Only run via Test.ps1. Both catalogs must belong to the same disposable run.
IF DB_NAME() NOT LIKE N'SilkShard[_]%' OR DB_ID(N'SilkAccount_'+SUBSTRING(DB_NAME(),11,32)) IS NULL
    THROW 51700,'Expected paired isolated test databases',1;
SET NOCOUNT ON;
DECLARE @r int,@own int=1,@gift int=31,@point int=1,@key uniqueidentifier=NEWID(),@id bigint,@sn bigint;
EXEC @r=SRO_VT_ACCOUNT.dbo._ConsumeSilkByGameServer 1,@own OUTPUT,@gift OUTPUT,@point OUTPUT,0,7,9,0;
IF @r<>-5002 OR (SELECT silk_own FROM SRO_VT_ACCOUNT.dbo.SK_Silk WHERE JID=1)<>100 THROW 51701,'Partial gift debit',1;
EXEC @r=dbo._SilkPurchase 1,7,9,1,3,1,1,21,NULL,'0D00000065';
IF @r<>-6002 THROW 51702,'Insufficient points',1;
EXEC @r=dbo._SilkPurchase 1,7,9,1,3,-1,0,0,NULL,'0D00000065';
IF @r<>-2001 THROW 51703,'Negative',1;
EXEC @r=dbo._SilkPurchase 1,7,9,1,3,0,0,0,NULL,'0D00000065';
IF @r<>-2002 THROW 51704,'Zero',1;
EXEC @r=dbo._SilkPurchase 2,7,9,1,3,1,0,0,NULL,'0D00000065';
IF @r<>-6001 THROW 51705,'Ownership',1;
EXEC @r=dbo._SilkPurchase 1,7,10,1,3,1,0,0,NULL,'0D000000650E00000065';
IF @r<>-1002 OR EXISTS(SELECT 1 FROM dbo._Items) OR EXISTS(SELECT 1 FROM dbo._SilkPurchaseReceipt)
    OR EXISTS(SELECT 1 FROM dbo._ItemPool) OR (SELECT LatestItemSerial FROM dbo._LatestItemSerial)<>10000
    OR EXISTS(SELECT 1 FROM SRO_VT_ACCOUNT.dbo.SK_PackageItemSaleLog)
    OR EXISTS(SELECT 1 FROM dbo._Inventory WHERE ItemID<>0)
    OR (SELECT StockQuantity FROM dbo._ShopItemStockQuantity WHERE RefPackageItemCodeName='Both')<>1
    THROW 51706,'Partial multi-item rollback',1;
EXEC @r=dbo._SilkPurchase 1,7,9,3,3,10,2,5,@key,'0D00000065';
IF @r<>1 OR NOT EXISTS(SELECT 1 FROM dbo._Items WHERE Data=3 AND RefItemID=101) THROW 51707,'Stack delivery',1;
EXEC @r=dbo._SilkPurchase 1,7,9,3,3,10,2,5,@key,'0E00000065';
IF @r<>-6003 THROW 51708,'Replay',1;
EXEC @r=dbo._SilkPurchase 1,7,9,3,3,10,2,5,NULL,'0D00000065';
IF @r<>-1002 OR (SELECT StockQuantity FROM dbo._ShopItemStockQuantity WHERE RefPackageItemCodeName='Pack')<>1
    OR NOT EXISTS(SELECT 1 FROM SRO_VT_ACCOUNT.dbo.SK_Silk WHERE JID=1 AND silk_own=90 AND silk_gift=28 AND silk_point=15)
    THROW 51709,'Slot and balance rollback',1;
EXEC @r=dbo._SilkPurchase 1,7,10,1,3,1,0,0,NULL,'0E000000660F00000065';
IF @r<>1 OR NOT EXISTS(SELECT 1 FROM dbo._Inventory v JOIN dbo._Items i ON i.ID64=v.ItemID
    WHERE v.CharID=7 AND v.Slot=14 AND i.RefItemID=102 AND i.OptLevel=2 AND i.Variance=123)
    THROW 51710,'Mixed delivery',1;
EXEC @r=dbo._STRG_ADD_PACKAGEITEM_WITH_STOCKQUANTITY 24,7,2,3,10,1,0,1,0,0,0,'Test';
IF @r<>-200 THROW 51711,'Out of stock',1;
EXEC @r=dbo._STRG_ADD_PACKAGEITEM 24,7,2,9,1,0,1,0,0,0,'Test';
IF @r<>1 THROW 51712,'Old wrapper',1;
SELECT @own=5,@gift=1,@point=2;
EXEC dbo._STRG_BUY_CASHITEM_EXP @id OUTPUT,@sn OUTPUT,1,7,17,101,2,@own OUTPUT,@gift OUTPUT,@point OUTPUT;
IF @id<=0 OR @sn=0 OR @own<>83 OR @gift<>27 OR @point<>13 THROW 51713,'Legacy EXP outputs',1;
SELECT @own=1,@gift=0,@point=0,@key=NEWID();
EXEC dbo._STRG_BUY_CASHITEM_EQUIP_NORMAL @id OUTPUT,@sn OUTPUT,1,7,18,102,3,123,99,@own OUTPUT,@gift OUTPUT,@point OUTPUT,@key;
IF @id<=0 OR @sn=0 OR @own<>82 THROW 51714,'Legacy equip outputs',1;
EXEC dbo._STRG_BUY_CASHITEM_EQUIP_NORMAL @id OUTPUT,@sn OUTPUT,1,7,19,102,3,123,99,@own OUTPUT,@gift OUTPUT,@point OUTPUT,@key;
IF @id<>-6003 OR @sn<>0 OR @@TRANCOUNT<>0 OR (SELECT COUNT(*) FROM dbo._SilkPurchaseReceipt)<>5
    OR (SELECT COUNT(*) FROM SRO_VT_ACCOUNT.dbo.SK_PackageItemSaleLog)<>5 THROW 51715,'Replay or transaction leak',1;
UPDATE dbo._RefScrapOfPackageItem SET MagParamNum=1,MagParam1=9123 WHERE RefItemCodeName='B';
INSERT dbo._Inventory VALUES(7,21,0);
UPDATE dbo._RefObjCommon SET TypeID3=11,TypeID4=1 WHERE ID=101;
EXEC @r=dbo._SilkPurchase 1,7,10,1,NULL,2,0,0,NULL,'14000000651500000066';
IF @r<>1 OR NOT EXISTS(SELECT 1 FROM dbo._Items WHERE RefItemID=102 AND MagParam1=9123)
    OR (SELECT LatestItemSerial FROM dbo._LatestItemSerial)<>10008 THROW 51716,'Magic and stone serials',1;
-- Force a log write failure after the balance update.
ALTER TABLE SRO_VT_ACCOUNT.dbo.SK_PackageItemSaleLog ADD CONSTRAINT CK_TestLog CHECK(Silk_Own<>17);
BEGIN TRY
    EXEC dbo._SilkPurchase 1,7,9,1,3,17,0,0,NULL,'1300000065';
    THROW 51717,'Log failure was not raised',1;
END TRY
BEGIN CATCH
    IF ERROR_NUMBER()<>547 THROW;
END CATCH;
IF @@TRANCOUNT<>0 OR (SELECT silk_own FROM SRO_VT_ACCOUNT.dbo.SK_Silk WHERE JID=1)<>80
    OR (SELECT StockQuantity FROM dbo._ShopItemStockQuantity WHERE RefPackageItemCodeName='Pack')<>1
    OR (SELECT COUNT(*) FROM dbo._SilkPurchaseReceipt)<>6 THROW 51718,'Log rollback',1;
-- The Item Chest contract supplies its own outer transaction.
BEGIN TRANSACTION;
SELECT @own=1,@gift=0,@point=0;
EXEC @r=SRO_VT_ACCOUNT.dbo._ConsumeSilkByGameServer 1,@own OUTPUT,@gift OUTPUT,@point OUTPUT,0,7,9,0;
IF @r<>1 OR @own<>79 OR @@TRANCOUNT<>1 THROW 51719,'Caller transaction',1;
ROLLBACK TRANSACTION;
IF (SELECT silk_own FROM SRO_VT_ACCOUNT.dbo.SK_Silk WHERE JID=1)<>80 THROW 51720,'Caller rollback',1;

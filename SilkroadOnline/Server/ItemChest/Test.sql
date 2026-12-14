-- Run in an isolated fixture database after Install.sql. The test account database is substituted by the runner.
INSERT dbo._User VALUES(11,101),(22,202);
INSERT dbo._Char(CharID,InventorySize) VALUES(101,15),(202,15);
INSERT dbo._Inventory VALUES(101,12,0),(101,13,0),(101,14,0),(101,15,0),(202,13,0);
INSERT dbo._RefObjCommon(ID,Service,TypeID1,TypeID2,Link) VALUES(50,1,3,3,5),(51,1,3,3,5),(52,1,3,2,5);
INSERT dbo._RefObjItem VALUES(5,10);
INSERT SRO_VT_ACCOUNT.dbo.TestSilk VALUES(11,50,10,0),(22,10,20,0);

DECLARE @Order uniqueidentifier='00000000-0000-0000-0000-000000000001';
DECLARE @Failed uniqueidentifier='00000000-0000-0000-0000-000000000002';
DECLARE @Free uniqueidentifier='00000000-0000-0000-0000-000000000003';
DECLARE @Payload xml='<items><item ref="50" qty="3"/><item ref="51" qty="2"/></items>';
EXEC ItemChest.Deposit 11,101,@Order,10,20,2,0,@Payload;
EXEC ItemChest.Deposit 11,101,@Order,10,20,2,0,@Payload;
IF (SELECT COUNT(*) FROM ItemChest.Entry WHERE UserJID=11)<>2 THROW 51100,'Duplicate deposits.',1;
IF NOT EXISTS (SELECT 1 FROM SRO_VT_ACCOUNT.dbo.TestSilk WHERE UserJID=11 AND Own=30 AND Gift=8)
    THROW 51101,'Silk balance mismatch.',1;

BEGIN TRY
    EXEC ItemChest.Deposit 11,101,@Order,10,21,2,0,@Payload;
    THROW 51102,'Conflicting replay accepted.',1;
END TRY
BEGIN CATCH
    IF ERROR_NUMBER()<>51004 THROW;
END CATCH;

BEGIN TRY
    -- The payment fixture deducts Own before rejecting the Gift debit.
    EXEC ItemChest.Deposit 11,101,@Failed,10,2,99,0,@Payload;
    THROW 51103,'Partial payment accepted.',1;
END TRY
BEGIN CATCH
    IF ERROR_NUMBER()<>51007 THROW;
END CATCH;
IF EXISTS(SELECT 1 FROM ItemChest.Purchase WHERE RequestID=@Failed) OR
   EXISTS(SELECT 1 FROM SRO_VT_ACCOUNT.dbo.TestSilk WHERE UserJID=11 AND Own<>30)
    THROW 51104,'Payment failure did not roll back both databases.',1;

DECLARE @ID int=(SELECT MIN(ID) FROM ItemChest.Entry);
EXEC ItemChest.RequestClaim 22,202,@ID;
EXEC ItemChest.RequestClaim 11,202,@ID;
IF EXISTS (SELECT 1 FROM ItemChest.Entry WHERE ID=@ID AND PendingCharID IS NOT NULL)
    THROW 51105,'Foreign claim accepted.',1;
EXEC ItemChest.RequestClaim 11,101,@ID;
UPDATE dbo._Inventory SET ItemID=99 WHERE CharID=101 AND Slot IN (13,14);
EXEC ItemChest.DeliverPending 11,101;
IF NOT EXISTS (SELECT 1 FROM ItemChest.Entry WHERE ID=@ID AND ReceivedAt IS NULL AND PendingCharID=101)
    THROW 51106,'Full inventory lost reward.',1;
UPDATE dbo._Inventory SET ItemID=0 WHERE CharID=101 AND Slot=13;
INSERT dbo.TestFailAllocation VALUES(1);
BEGIN TRY
    EXEC ItemChest.DeliverPending 11,101;
    THROW 51109,'Allocation failure accepted.',1;
END TRY
BEGIN CATCH
    IF ERROR_NUMBER()<>51008 THROW;
END CATCH;
IF EXISTS (SELECT 1 FROM dbo._Items) OR
   EXISTS (SELECT 1 FROM dbo._Inventory WHERE CharID=101 AND Slot=13 AND ItemID<>0) OR
   NOT EXISTS (SELECT 1 FROM ItemChest.Entry WHERE ID=@ID AND PendingCharID=101 AND ReceivedAt IS NULL)
    THROW 51110,'Allocation failure changed delivery state.',1;
DELETE dbo.TestFailAllocation;
EXEC ItemChest.DeliverPending 11,101;
EXEC ItemChest.DeliverPending 11,101;
IF NOT EXISTS (SELECT 1 FROM ItemChest.Entry e JOIN dbo._Inventory i ON i.ItemID=e.ReceivedItemID
               JOIN dbo._Items v ON v.ID64=i.ItemID
               WHERE e.ID=@ID AND e.ReceivedCharID=101 AND i.CharID=101 AND i.Slot=13 AND v.RefItemID=50 AND v.Data=3)
    OR (SELECT COUNT(*) FROM dbo._Items)<>1
    THROW 51107,'Delivery did not preserve one item.',1;

EXEC ItemChest.Deposit 11,101,@Free,0,0,0,0,'<items><item ref="50" qty="1"/></items>';
IF (SELECT COUNT(*) FROM ItemChest.Entry WHERE UserJID=11)<>3 THROW 51108,'Free reward missing.',1;
EXEC ItemChest.RequestClaim 11,101,@ID;
IF EXISTS (SELECT 1 FROM ItemChest.Entry WHERE ID=@ID AND PendingCharID IS NOT NULL)
    THROW 51111,'Already delivered item queued again.',1;
BEGIN TRY
    EXEC ItemChest.Deposit 11,101,@Failed,10,1,0,0,'<items><item ref="50" qty="11"/></items>';
    THROW 51112,'Excess stack accepted.',1;
END TRY
BEGIN CATCH
    IF ERROR_NUMBER()<>51006 THROW;
END CATCH;
DECLARE @Fill uniqueidentifier=NEWID();
DECLARE @Bulk xml='<items>'+REPLICATE('<item ref="50" qty="1"/>',58)+'</items>';
EXEC ItemChest.Deposit 11,101,@Fill,0,0,0,0,@Bulk;
BEGIN TRY
    EXEC ItemChest.Deposit 11,101,@Failed,10,1,0,0,@Payload;
    THROW 51113,'Full chest accepted order.',1;
END TRY
BEGIN CATCH
    IF ERROR_NUMBER()<>51005 THROW;
END CATCH;
IF (SELECT COUNT(*) FROM ItemChest.Entry WHERE UserJID=11 AND ReceivedAt IS NULL)<>60
    OR NOT EXISTS (SELECT 1 FROM SRO_VT_ACCOUNT.dbo.TestSilk WHERE UserJID=11 AND Own=30 AND Gift=8)
    THROW 51114,'Capacity or balance mismatch.',1;
DECLARE @Last int=(SELECT MAX(ID)-1 FROM ItemChest.Entry WHERE UserJID=11);
EXEC ItemChest.RequestAll 22,202,@Last;
EXEC ItemChest.RequestAll 11,101,@Last;
EXEC ItemChest.RequestAll 11,101,@Last;
IF (SELECT COUNT(*) FROM ItemChest.Entry WHERE PendingCharID=101)<>59 OR
   EXISTS(SELECT 1 FROM ItemChest.Entry WHERE PendingCharID=202 OR (ID>@Last AND PendingCharID IS NOT NULL))
    THROW 51115,'Batch claim invalid.',1;
SELECT 'PASS: batch claim, debit, replay, payment rollback, ownership, full bag, allocation rollback, one delivery, free reward, stack, capacity' AS Result;

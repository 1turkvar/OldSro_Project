-- Isolated test database only. Emulate an online character with three ordinary slots.
INSERT dbo._User VALUES(33,303);
INSERT dbo._Char(CharID,InventorySize) VALUES(303,16);
INSERT dbo._Inventory VALUES(303,12,0),(303,13,0),(303,14,0),(303,15,0),(303,16,0);
DECLARE @k uniqueidentifier=NEWID(),@free varchar(255)=REPLICATE('1',255),
        @one varchar(255)=REPLICATE('0',14)+'1',@last int,@first int;
EXEC ItemChest.Deposit 33,303,@k,0,0,0,0,'<items><item ref="44110" qty="3"/><item ref="44111" qty="2"/></items>';
SELECT @first=MIN(ID),@last=MAX(ID) FROM ItemChest.Entry WHERE UserJID=33;
BEGIN TRY
    EXEC ItemChest.TakeLive 33,101,@first,0,@free;
    THROW 51400,'Wrong character accepted',1;
END TRY
BEGIN CATCH
    IF ERROR_NUMBER()<>51301 THROW;
END CATCH;
EXEC ItemChest.TakeLive 33,303,@last,1,@one;
IF EXISTS(SELECT 1 FROM ItemChest.Entry WHERE UserJID=33 AND ReceivedAt IS NOT NULL)
    THROW 51401,'Full bag changed chest',1;
EXEC ItemChest.TakeLive 33,303,@first,0,@one;
EXEC ItemChest.TakeLive 33,303,@first,0,@free;
IF (SELECT COUNT(*) FROM dbo._Inventory WHERE CharID=303 AND ItemID<>0)<>1 OR NOT EXISTS(
    SELECT 1 FROM dbo._Inventory i JOIN dbo._Items a ON i.ItemID=a.ID64
    JOIN ItemChest.Entry e ON e.ReceivedItemID=i.ItemID
    WHERE e.ID=@first AND i.Slot=14 AND i.CharID=303 AND a.Data=3 AND a.RefItemID=44110)
    THROW 51402,'Single take or replay failed',1;
SET @k=NEWID();
EXEC ItemChest.Deposit 33,303,@k,0,0,0,0,'<items><item ref="44110" qty="4"/><item ref="44111" qty="1"/></items>';
SET @last=(SELECT MAX(ID)-1 FROM ItemChest.Entry WHERE UserJID=33);
EXEC ItemChest.RequestClaim 33,303,@last;
GO
CREATE TRIGGER dbo.FailSecondChestSlot ON dbo._Inventory AFTER UPDATE AS
BEGIN
 IF EXISTS(SELECT 1 FROM inserted WHERE CharID=303 AND Slot=15) THROW 51404,'Simulated second slot failure',1;
END;
GO
DECLARE @last int=(SELECT MAX(ID)-1 FROM ItemChest.Entry WHERE UserJID=33),@free varchar(255)=REPLICATE('1',255);
BEGIN TRY
    EXEC ItemChest.TakeLive 33,303,@last,1,@free;
    THROW 51405,'Failure was not triggered',1;
END TRY
BEGIN CATCH
    IF ERROR_NUMBER()<>51404 THROW;
END CATCH;
DROP TRIGGER dbo.FailSecondChestSlot;
IF (SELECT COUNT(*) FROM dbo._Inventory WHERE CharID=303 AND ItemID<>0)<>1 OR
   (SELECT COUNT(*) FROM ItemChest.Entry WHERE UserJID=33 AND ReceivedAt IS NOT NULL)<>1
    THROW 51406,'Partial batch committed',1;
EXEC ItemChest.TakeLive 33,303,@last,1,@free;
EXEC ItemChest.TakeLive 33,303,@last,1,@free;
IF (SELECT COUNT(DISTINCT e.ReceivedItemID) FROM ItemChest.Entry e JOIN dbo._Inventory i
     ON i.CharID=e.ReceivedCharID AND i.ItemID=e.ReceivedItemID WHERE e.UserJID=33 AND i.Slot BETWEEN 13 AND 15)<>3
   OR EXISTS(SELECT 1 FROM ItemChest.Entry WHERE UserJID=33 AND (PendingCharID IS NOT NULL OR (ID>@last AND ReceivedAt IS NOT NULL)))
    THROW 51407,'Batch mismatch',1;
SELECT 'PASS: live single, replay, ownership, free slots, atomic rollback, pending, batch boundary';
GO

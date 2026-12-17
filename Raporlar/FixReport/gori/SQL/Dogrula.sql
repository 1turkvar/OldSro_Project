-- Read-only snapshot check for the 2026-12-13 run. Player inventory can change later.
SET NOCOUNT ON;
DECLARE @Char int=(SELECT CharID FROM dbo._Char WHERE CharName16='1TurkVar' AND Deleted=0);
IF @Char IS NULL THROW 51201,'Missing character',1;
DECLARE @Initial TABLE(Coupon int PRIMARY KEY,SrcSlot tinyint,SrcItem bigint,Qty int);
INSERT @Initial VALUES (5889,19,15,3),(5890,20,17,3),(5891,21,16,3),(5892,22,11,3);
DECLARE @P TABLE(PaymentID bigint,SourceID int,TargetID int,ItemID bigint,Slot int,Gold bigint,StepNo int,Valid int);
INSERT @P
SELECT p.PaymentID,p.SourceID,p.TargetID,p.ItemID,p.Slot,p.Gold,
 ROW_NUMBER() OVER(PARTITION BY p.SourceID ORDER BY p.PaymentID),
 CASE WHEN g.RewardID IS NOT NULL AND p.Slot=b.SrcSlot AND p.ItemID=b.SrcItem AND p.Coupon=1 AND p.Gold=0 THEN 1 ELSE 0 END
FROM dbo._GoriPayment p JOIN @Initial b ON b.Coupon=p.SourceID
LEFT JOIN dbo._GoriChoices g ON g.CouponID=p.SourceID AND g.RewardID=p.TargetID
WHERE p.CharID=@Char AND p.PaymentID BETWEEN 16 AND 27;
SELECT p.PaymentID,p.SourceID,p.Slot,p.ItemID,p.TargetID,p.Gold,p.Valid,b.Qty-p.StepNo AS InferredRemaining
FROM @P p JOIN @Initial b ON b.Coupon=p.SourceID ORDER BY p.PaymentID;
DECLARE @I TABLE(Slot int,ItemID bigint,RefID int,Serial64 bigint,Data int);
INSERT @I SELECT v.Slot,i.ID64,i.RefItemID,i.Serial64,i.Data FROM dbo._Inventory v
JOIN dbo._Items i ON i.ID64=v.ItemID WHERE v.CharID=@Char AND v.ItemID<>0;
SELECT x.TargetID,x.Expected,COUNT(i.ItemID) Actual FROM
 (SELECT TargetID,COUNT(*) Expected FROM @P GROUP BY TargetID) x
 LEFT JOIN @I i ON i.RefID=x.TargetID GROUP BY x.TargetID,x.Expected ORDER BY x.TargetID;
SELECT c.RemainGold,(SELECT COUNT(*) FROM @I WHERE RefID BETWEEN 5889 AND 5892) CouponStacks
FROM dbo._Char c WHERE c.CharID=@Char;
IF (SELECT COUNT(*) FROM @P WHERE Valid=1)<>12 OR EXISTS
 (SELECT 1 FROM @Initial b WHERE b.Qty<>(SELECT COUNT(*) FROM @P p WHERE p.SourceID=b.Coupon))
 OR EXISTS(SELECT 1 FROM @I WHERE RefID BETWEEN 5889 AND 5892)
 OR EXISTS(SELECT 1 FROM @P p WHERE p.StepNo=3 AND NOT EXISTS
 (SELECT 1 FROM @I i WHERE i.Slot=p.Slot AND i.ItemID=p.ItemID AND i.RefID=p.TargetID))
 OR EXISTS(SELECT TargetID,COUNT(*) FROM @P GROUP BY TargetID EXCEPT SELECT RefID,COUNT(*) FROM @I GROUP BY RefID)
 OR (SELECT COUNT(DISTINCT Serial64) FROM @I WHERE RefID IN (SELECT TargetID FROM @P))<>12
 OR (SELECT COUNT(DISTINCT ItemID) FROM @I WHERE RefID IN (SELECT TargetID FROM @P))<>12
 OR (SELECT RemainGold FROM dbo._Char WHERE CharID=@Char)<>23387101
 THROW 51202,'Snapshot differs. Check later transfers, mapping changes and gold movement.',1;
PRINT 'PASS 12 payments, 4 stacks consumed, 12 distinct rewards, gold unchanged';

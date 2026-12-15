-- Run only through Install.ps1 on the disposable schema.
DECLARE @shop varchar(129),@item varchar(129),@service int,@base real,@lb real,@ub real,
        @amount int,@step int,@checked int=0;
SELECT * INTO $(Test).OriginalQuotation FROM $(Test)._ItemQuotation;
DECLARE prices CURSOR LOCAL FAST_FORWARD FOR
SELECT s.CodeName128,i.CodeName128,q.Service,q.BaseQuot,q.Quot_LB,q.Quot_UB,q.BaseStockAmount,q.FluctuateAmount
FROM $(Test)._ItemQuotation q
JOIN $(Test)._RefObjCommon n ON n.ID=q.AssocNPC
JOIN $(Test)._RefShopGroup g ON g.RefNPCCodeName=n.CodeName128
JOIN $(Test)._RefMappingShopGroup m ON m.Country=g.Country AND m.RefShopGroupCodeName=g.CodeName128
JOIN $(Test)._RefShop s ON s.Country=m.Country AND s.CodeName128=m.RefShopCodeName
JOIN $(Test)._RefObjCommon i ON i.ID=q.RefItemID;
OPEN prices;
FETCH NEXT FROM prices INTO @shop,@item,@service,@base,@lb,@ub,@amount,@step;
WHILE @@FETCH_STATUS=0
BEGIN
    EXEC $(Test)._InsertQuotation @service,@shop,@item,@base,@amount,0,0,@lb,@ub,@step,0;
    SET @checked+=1;
    FETCH NEXT FROM prices INTO @shop,@item,@service,@base,@lb,@ub,@amount,@step;
END;
CLOSE prices;
DEALLOCATE prices;
IF @checked=0 OR @checked<>(SELECT COUNT(*) FROM $(Test).OriginalQuotation)
 OR EXISTS(SELECT * FROM $(Test).OriginalQuotation EXCEPT SELECT * FROM $(Test)._ItemQuotation)
 OR EXISTS(SELECT * FROM $(Test)._ItemQuotation EXCEPT SELECT * FROM $(Test).OriginalQuotation)
    THROW 51301,'Existing quotation mismatch',1;

DELETE $(Test)._ItemQuotation WHERE AssocNPC=2010 AND RefItemID=2151;
IF @@ROWCOUNT<>1 THROW 51302,'Expected local reference pair',1;
SET @shop='STORE_CH_SPECIAL';
SET @item='ITEM_ETC_TRADE_WC_01';
EXEC $(Test)._InsertQuotation 1,@shop,@item,1.88,50000,0,0,1.58,2.18,250,0;
IF NOT EXISTS(SELECT 1 FROM $(Test)._ItemQuotation WHERE AssocNPC=2010 AND RefItemID=2151
    AND BaseStockAmount=50000 AND FluctuateAmount=250 AND CurStockAmount=50000)
    THROW 51303,'Insert mismatch',1;
UPDATE $(Test)._ItemQuotation SET CurStockAmount=49000 WHERE AssocNPC=2010 AND RefItemID=2151;
EXEC $(Test)._InsertQuotation 0,@shop,@item,2,51000,0,0,1.5,2.5,200,0;
EXEC $(Test)._InsertQuotation 0,@shop,@item,2,51000,0,0,1.5,2.5,200,0;
IF (SELECT COUNT(*) FROM $(Test)._ItemQuotation WHERE AssocNPC=2010 AND RefItemID=2151)<>1
 OR NOT EXISTS(SELECT 1 FROM $(Test)._ItemQuotation WHERE AssocNPC=2010 AND RefItemID=2151
    AND CurStockAmount=49000 AND Service=0 AND BaseQuot=2 AND BaseStockAmount=51000 AND FluctuateAmount=200)
    THROW 51304,'Update or repeat mismatch',1;

SELECT * INTO $(Test).BeforeErrors FROM $(Test)._ItemQuotation;
DECLARE @case int=1,@expected int,@caught int,@depth int=@@TRANCOUNT;
WHILE @case<=8
BEGIN
    SET @caught=0;
    SET @expected=CASE @case WHEN 1 THEN 51203 WHEN 2 THEN 51203 WHEN 3 THEN 51204
        WHEN 4 THEN 51201 WHEN 5 THEN 51201 WHEN 6 THEN 51206 WHEN 7 THEN 51202 WHEN 8 THEN 51204 END;
    BEGIN TRY
        IF @case=1 EXEC $(Test)._InsertQuotation 1,'missing',@item,2,50000,0,0,1,3,200,0;
        IF @case=2 EXEC $(Test)._InsertQuotation 1,'STORE_KT_ARMOR',@item,2,50000,0,0,1,3,200,0;
        IF @case=3 EXEC $(Test)._InsertQuotation 1,@shop,'NPC_CH_SPECIAL',2,50000,0,0,1,3,200,0;
        IF @case=4 EXEC $(Test)._InsertQuotation 1,@shop,@item,2,50000,0,0,1,3,0,0;
        IF @case=5 EXEC $(Test)._InsertQuotation 1,@shop,@item,2,50000,0,0,3,1,200,0;
        IF @case=6 EXEC $(Test)._InsertQuotation 1,@shop,@item,2,90000,0,0,1,3,200,0;
        IF @case=7 EXEC $(Test)._InsertQuotation 1,@shop,@item,2,1,0,0,1,3,200,0;
        IF @case=8 EXEC $(Test)._InsertQuotation 1,@shop,'missing',2,50000,0,0,1,3,200,0;
    END TRY
    BEGIN CATCH
        IF ERROR_NUMBER()<>@expected THROW;
        SET @caught=1;
    END CATCH;
    IF @caught<>1 OR XACT_STATE()<>1 OR @@TRANCOUNT<>@depth THROW 51305,'Error path mismatch',1;
    SET @case+=1;
END;
IF EXISTS(SELECT * FROM $(Test).BeforeErrors EXCEPT SELECT * FROM $(Test)._ItemQuotation)
 OR EXISTS(SELECT * FROM $(Test)._ItemQuotation EXCEPT SELECT * FROM $(Test).BeforeErrors)
    THROW 51306,'Unexpected write',1;
INSERT $(Test)._ItemQuotation(Service,AssocNPC,RefItemID,BaseQuot,Quot_LB,Quot_UB,BaseStockAmount,FluctuateAmount,CurStockAmount)
VALUES(1,2010,2151,2,1,3,50000,200,49000);
BEGIN TRY
    EXEC $(Test)._InsertQuotation 1,@shop,@item,2,50000,0,0,1,3,200,0;
    THROW 51307,'Duplicate accepted',1;
END TRY
BEGIN CATCH
    IF ERROR_NUMBER()<>51205 THROW;
END CATCH;
SELECT @checked;

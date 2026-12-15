ALTER PROCEDURE dbo._InsertQuotation
    @Service int, @ShopName varchar(129), @RefItemName varchar(129),
    @BaseQuot real, @OptimumStock int, @SADR real, @Quot_Rate real,
    @Quot_LB real, @Quot_UB real, @ConsumeAmount int, @ProfitFactor real
AS
BEGIN
    SET NOCOUNT ON;
    -- SADR, Quot_Rate and ProfitFactor remain positional inputs only.
    -- GameServer uses the same stock step for consumption and price changes.
    IF @Service IS NULL OR @Service NOT IN (0,1) OR ISNULL(@OptimumStock,0)<=0
       OR ISNULL(@ConsumeAmount,0)<=0 OR ISNULL(@Quot_LB,0)<=0
       OR @BaseQuot IS NULL OR @Quot_UB IS NULL OR @BaseQuot<@Quot_LB OR @BaseQuot>@Quot_UB
       OR NULLIF(LTRIM(RTRIM(@ShopName)),'') IS NULL OR NULLIF(LTRIM(RTRIM(@RefItemName)),'') IS NULL
        THROW 51201,'Invalid quotation parameters',1;

    -- Mirror GObjNPCNPC stock thresholds, including its lower-bound tolerance.
    DECLARE @low float=CONVERT(float,@OptimumStock)-CONVERT(float,CONVERT(real,(@Quot_UB-@BaseQuot)*CONVERT(real,@ConsumeAmount)))*100.0,
            @high float=CONVERT(float,@OptimumStock)+CONVERT(float,CONVERT(real,(@BaseQuot-@Quot_LB)*CONVERT(real,@ConsumeAmount)))*100.0;
    IF @low<1 OR @high>2147483647 THROW 51202,'Stock range exceeds GameServer limits',1;

    DECLARE @outerDepth int=@@TRANCOUNT,@npc int,@item int,@id int,@stock int,@price int;
    IF @outerDepth=0 BEGIN TRANSACTION;
    ELSE SAVE TRANSACTION WriteQuotation;
    BEGIN TRY
        SELECT @npc=MIN(n.ID)
        FROM dbo._RefShop s WITH(HOLDLOCK)
        JOIN dbo._RefMappingShopGroup m WITH(HOLDLOCK)
          ON m.Country=s.Country AND m.RefShopCodeName=s.CodeName128
        JOIN dbo._RefShopGroup g WITH(HOLDLOCK)
          ON g.Country=m.Country AND g.CodeName128=m.RefShopGroupCodeName
        JOIN dbo._RefObjCommon n WITH(HOLDLOCK) ON n.CodeName128=g.RefNPCCodeName
        WHERE s.CodeName128=@ShopName AND s.Service<>0 AND m.Service<>0 AND g.Service<>0
          AND n.Service<>0 AND n.TypeID1=1 AND n.TypeID2=2 AND n.TypeID3=2 AND n.ID>0
        HAVING COUNT(DISTINCT n.ID)=1 AND COUNT(DISTINCT s.ID)=1;
        IF @npc IS NULL THROW 51203,'Missing or ambiguous active shop NPC',1;

        SELECT @item=MIN(ID),@price=MIN(Price)
        FROM dbo._RefObjCommon WITH(HOLDLOCK)
        WHERE CodeName128=@RefItemName AND Service<>0 AND ID>0
          AND TypeID1=3 AND TypeID2=3 AND TypeID3=8
        HAVING COUNT_BIG(*)=1;
        IF @item IS NULL OR ISNULL(@price,0)<=0 THROW 51204,'Invalid trade item',1;

        SELECT @id=ID,@stock=CurStockAmount FROM dbo._ItemQuotation WITH(UPDLOCK,HOLDLOCK)
        WHERE AssocNPC=@npc AND RefItemID=@item;
        IF @@ROWCOUNT>1 THROW 51205,'Duplicate quotation',1;
        IF @id IS NULL
            INSERT dbo._ItemQuotation
                (Service,AssocNPC,RefItemID,BaseQuot,Quot_LB,Quot_UB,BaseStockAmount,FluctuateAmount,CurStockAmount)
            VALUES (@Service,@npc,@item,@BaseQuot,@Quot_LB,@Quot_UB,@OptimumStock,@ConsumeAmount,@OptimumStock);
        ELSE
        BEGIN
            IF @stock<CONVERT(int,@low)-1 OR @stock>CONVERT(int,@high)
                THROW 51206,'Existing stock outside new bounds',1;
            IF @price<=((@stock-@OptimumStock)/@ConsumeAmount)*0.01
                THROW 51207,'Nonpositive computed price',1;
            UPDATE dbo._ItemQuotation SET Service=@Service,BaseQuot=@BaseQuot,
                Quot_LB=@Quot_LB,Quot_UB=@Quot_UB,BaseStockAmount=@OptimumStock,
                FluctuateAmount=@ConsumeAmount
            WHERE ID=@id;
        END;
        IF @outerDepth=0 COMMIT TRANSACTION;
        RETURN 0;
    END TRY
    BEGIN CATCH
        IF @outerDepth=0 AND XACT_STATE()<>0 ROLLBACK TRANSACTION;
        ELSE IF @outerDepth>0 AND XACT_STATE()=1 ROLLBACK TRANSACTION WriteQuotation;
        THROW;
    END CATCH;
END;

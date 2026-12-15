-- Run only through Install.ps1. Replay every active group and tab group association.
DECLARE @shop varchar(129),@npc varchar(129),@tab varchar(129),@calls int=0,@rc int;
DECLARE mappings CURSOR LOCAL FAST_FORWARD FOR
SELECT m.RefShopCodeName,g.RefNPCCodeName,MIN(t.CodeName128)
FROM dbo._RefMappingShopGroup m
JOIN dbo._RefShopGroup g ON g.Country=m.Country AND g.CodeName128=m.RefShopGroupCodeName
JOIN dbo._RefMappingShopWithTab b ON b.Country=m.Country AND b.RefShopCodeName=m.RefShopCodeName
JOIN dbo._RefShopTab t ON t.Country=b.Country AND t.RefTabGroupCodeName=b.RefTabGroupCodeName
WHERE m.Service=1 AND b.Service=1 AND t.Service=1
GROUP BY m.RefShopCodeName,g.RefNPCCodeName,b.RefTabGroupCodeName;
OPEN mappings;
FETCH NEXT FROM mappings INTO @shop,@npc,@tab;
WHILE @@FETCH_STATUS=0
BEGIN
    EXEC @rc=$(Fixture)._InsertRefShop 1,@shop,'xxx',0,@npc,@tab,'xxx','xxx','xxx','xxx','xxx','xxx','xxx','xxx','xxx','xxx','xxx';
    IF @rc<>0 THROW 52401,'Replay failed',1;
    SET @calls+=1;
    FETCH NEXT FROM mappings INTO @shop,@npc,@tab;
END;
CLOSE mappings;
DEALLOCATE mappings;
IF @calls=0 THROW 52402,'Empty replay',1;
IF EXISTS(SELECT * FROM dbo._RefShop EXCEPT SELECT * FROM $(Fixture)._RefShop)
 OR EXISTS(SELECT * FROM $(Fixture)._RefShop EXCEPT SELECT * FROM dbo._RefShop)
 OR (SELECT COUNT(*) FROM $(Fixture)._RefShop)<>(SELECT COUNT(*) FROM dbo._RefShop)
    THROW 52403,'_RefShop replay changed data',1;
IF EXISTS(SELECT * FROM dbo._RefShopGroup EXCEPT SELECT * FROM $(Fixture)._RefShopGroup)
 OR EXISTS(SELECT * FROM $(Fixture)._RefShopGroup EXCEPT SELECT * FROM dbo._RefShopGroup)
 OR (SELECT COUNT(*) FROM $(Fixture)._RefShopGroup)<>(SELECT COUNT(*) FROM dbo._RefShopGroup)
    THROW 52403,'_RefShopGroup replay changed data',1;
IF EXISTS(SELECT * FROM dbo._RefMappingShopGroup EXCEPT SELECT * FROM $(Fixture)._RefMappingShopGroup)
 OR EXISTS(SELECT * FROM $(Fixture)._RefMappingShopGroup EXCEPT SELECT * FROM dbo._RefMappingShopGroup)
 OR (SELECT COUNT(*) FROM $(Fixture)._RefMappingShopGroup)<>(SELECT COUNT(*) FROM dbo._RefMappingShopGroup)
    THROW 52403,'_RefMappingShopGroup replay changed data',1;
IF EXISTS(SELECT * FROM dbo._RefMappingShopWithTab EXCEPT SELECT * FROM $(Fixture)._RefMappingShopWithTab)
 OR EXISTS(SELECT * FROM $(Fixture)._RefMappingShopWithTab EXCEPT SELECT * FROM dbo._RefMappingShopWithTab)
 OR (SELECT COUNT(*) FROM $(Fixture)._RefMappingShopWithTab)<>(SELECT COUNT(*) FROM dbo._RefMappingShopWithTab)
    THROW 52403,'_RefMappingShopWithTab replay changed data',1;

EXEC $(Fixture)._InsertRefShop 1,'MALL_CONSUME','xxx',0,'SILKMALL_1','MALL_CONSUME_SPECIAL',NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL,'xxx','xxx';
IF (SELECT COUNT(*) FROM $(Fixture)._RefMappingShopGroup WHERE RefShopCodeName='MALL_CONSUME' AND RefShopGroupCodeName='GROUP_MALL')<>1
    THROW 52404,'Mall mapping',1;
DECLARE @i int=1,@id int;
WHILE @i<=2
BEGIN
    EXEC $(Fixture)._InsertRefShop 1,'TEST_SHOP','xxx',0,'NPC_CH_FERRY',
        'STORE_CH_SMITH_TAB1','STORE_CH_SMITH_TAB2','STORE_CH_SMITH_TAB1',NULL,NULL,NULL,NULL,NULL,NULL,NULL,'xxx','xxx';
    IF @i=1
    BEGIN
        SELECT @id=ID FROM $(Fixture)._RefShop WHERE CodeName128='TEST_SHOP';
        UPDATE $(Fixture)._RefShop SET Param1=42,Param1_Desc128='keep' WHERE ID=@id;
    END;
    SET @i+=1;
END;
IF @id IS NULL OR (SELECT COUNT(*) FROM $(Fixture)._RefShop WHERE CodeName128='TEST_SHOP')<>1
 OR NOT EXISTS(SELECT 1 FROM $(Fixture)._RefShop WHERE ID=@id AND Service=1 AND Country=15 AND Param1=42 AND Param1_Desc128='keep')
 OR (SELECT COUNT(*) FROM $(Fixture)._RefMappingShopWithTab WHERE RefShopCodeName='TEST_SHOP')<>1
 OR NOT EXISTS(SELECT 1 FROM $(Fixture)._RefMappingShopGroup m JOIN $(Fixture)._RefShopGroup g
    ON g.CodeName128=m.RefShopGroupCodeName AND g.Country=m.Country
    WHERE m.RefShopCodeName='TEST_SHOP' AND g.RefNPCCodeName='NPC_CH_FERRY')
    THROW 52405,'New shop, identity or repeated mapping',1;
EXEC $(Fixture)._InsertRefShop 0,'TEST_SHOP','xxx',0,'NPC_CH_FERRY',NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL,'xxx','xxx';
IF EXISTS(SELECT 1 FROM $(Fixture)._RefShop WHERE ID=@id AND Service<>0)
 OR EXISTS(SELECT 1 FROM $(Fixture)._RefMappingShopWithTab WHERE RefShopCodeName='TEST_SHOP' AND Service<>0)
 OR EXISTS(SELECT 1 FROM $(Fixture)._RefMappingShopGroup WHERE RefShopCodeName='TEST_SHOP' AND Service<>0)
    THROW 52406,'Disable failed',1;
EXEC $(Fixture)._InsertRefShop 1,'TEST_SHOP','xxx',0,'NPC_CH_FERRY','STORE_CH_SMITH_TAB1',NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL,'xxx','xxx';
IF NOT EXISTS(SELECT 1 FROM $(Fixture)._RefShop s JOIN $(Fixture)._RefMappingShopGroup m ON m.RefShopCodeName=s.CodeName128
 JOIN $(Fixture)._RefMappingShopWithTab b ON b.RefShopCodeName=s.CodeName128
 WHERE s.ID=@id AND s.Service=1 AND m.Service=1 AND b.Service=1) THROW 52407,'Reactivation',1;

ALTER TABLE $(Fixture)._RefMappingShopWithTab ADD CHECK (RefShopCodeName<>'FAIL_SHOP');
DECLARE @expected int,@caught int,@service int;
SET @i=1;
WHILE @i<=5
BEGIN
    SET @shop=CASE @i WHEN 3 THEN 'STORE_KT_ARMOR' WHEN 4 THEN 'FAIL_SHOP' WHEN 5 THEN 'TEST_SHOP' ELSE 'INVALID' END;
    SET @npc=CASE @i WHEN 1 THEN 'UNKNOWN' WHEN 3 THEN 'NPC_KT_ARMOR' WHEN 4 THEN 'NPC_CH_BOATMAN' ELSE 'NPC_CH_SMITH' END;
    SET @tab=CASE @i WHEN 2 THEN 'UNKNOWN' ELSE 'STORE_CH_SMITH_TAB1' END;
    SET @service=CASE WHEN @i=3 THEN 0 ELSE 1 END;
    SET @expected=CASE @i WHEN 1 THEN 52304 WHEN 2 THEN 52305 WHEN 3 THEN 52308 WHEN 4 THEN 547 ELSE 52307 END;
    SET @caught=0;
    BEGIN TRY
        EXEC $(Fixture)._InsertRefShop @service,@shop,'xxx',0,@npc,@tab,NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL,'xxx','xxx';
    END TRY
    BEGIN CATCH
        IF ERROR_NUMBER()<>@expected THROW;
        SET @caught=1;
    END CATCH;
    IF @caught<>1 OR @@TRANCOUNT<>1 OR XACT_STATE()<>1 THROW 52408,'Failure handling',1;
    SET @i+=1;
END;
IF EXISTS(SELECT 1 FROM $(Fixture)._RefShop WHERE CodeName128 IN ('INVALID','FAIL_SHOP'))
 OR EXISTS(SELECT 1 FROM $(Fixture)._RefShopGroup WHERE CodeName128='GROUP_FAIL_SHOP')
 OR EXISTS(SELECT 1 FROM $(Fixture)._RefMappingShopGroup WHERE RefShopCodeName='FAIL_SHOP')
 OR (SELECT COUNT(*) FROM $(Fixture)._RefMappingShopGroup WHERE Service=1 AND RefShopCodeName='STORE_KT_ARMOR')<>3
    THROW 52409,'Partial write or shared shop changed',1;
INSERT $(Fixture)._RefAccessPermissionOfShop(Service,Country,RefShopCodeName) VALUES(1,15,'TEST_SHOP');
BEGIN TRY
    EXEC $(Fixture)._InsertRefShop 0,'TEST_SHOP','xxx',0,'NPC_CH_FERRY',NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL,'xxx','xxx';
    THROW 52410,'Active access rule ignored',1;
END TRY
BEGIN CATCH
    IF ERROR_NUMBER()<>52310 THROW;
END CATCH;
IF @@TRANCOUNT<>1 OR XACT_STATE()<>1 OR NOT EXISTS(SELECT 1 FROM $(Fixture)._RefShop WHERE ID=@id AND Service=1)
    THROW 52411,'Access rule rollback',1;
SELECT @calls;

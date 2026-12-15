-- Install.ps1 substitutes the private schema name before running this test.
DECLARE @monster varchar(128),@item varchar(128),@opt tinyint,@lo tinyint,@hi tinyint,@ratio real,
        @rc int,@count int=0,@v1 int,@v2 int,@v3 int,@v4 int,@v5 int,@v6 int,@v7 int,@v8 int,@v9 int;
DECLARE drops CURSOR LOCAL FAST_FORWARD FOR
    SELECT m.CodeName128,i.CodeName128,d.OptLevel,d.DropAmountMin,d.DropAmountMax,d.DropRatio,
        d.CustomValue1,d.CustomValue2,d.CustomValue3,d.CustomValue4,d.CustomValue5,d.CustomValue6,d.CustomValue7,d.CustomValue8,d.CustomValue9
    FROM dbo._RefMonster_AssignedItemDrop d
    JOIN $(Fixture)._RefObjCommon m ON m.ID=d.RefMonsterID
    JOIN $(Fixture)._RefObjCommon i ON i.ID=d.RefItemID
    WHERE d.RentCodeName='xxx' AND d.DropGroupType=0 AND
        ISNULL(d.RefMagicOptionID1,0)=0 AND
        ISNULL(d.RefMagicOptionID2,0)=0 AND
        ISNULL(d.RefMagicOptionID3,0)=0 AND
        ISNULL(d.RefMagicOptionID4,0)=0 AND
        ISNULL(d.RefMagicOptionID5,0)=0 AND
        ISNULL(d.RefMagicOptionID6,0)=0 AND
        ISNULL(d.RefMagicOptionID7,0)=0 AND
        ISNULL(d.RefMagicOptionID8,0)=0 AND
        ISNULL(d.RefMagicOptionID9,0)=0;
OPEN drops;
FETCH NEXT FROM drops INTO @monster,@item,@opt,@lo,@hi,@ratio,@v1,@v2,@v3,@v4,@v5,@v6,@v7,@v8,@v9;
WHILE @@FETCH_STATUS=0
BEGIN
    EXEC @rc=$(Fixture)._InsertRefMonster_AssignedItemDrop 1,@monster,@item,11,@opt,@lo,@hi,@ratio,
        'xxx',0,@v1,'xxx',0,@v2,'xxx',0,@v3,'xxx',0,@v4,'xxx',0,@v5,'xxx',0,@v6,'xxx',0,@v7,'xxx',0,@v8,'xxx',0,@v9;
    IF @rc<>0 THROW 51902,'Legacy insert failed',1;
    SET @count+=1;
    FETCH NEXT FROM drops INTO @monster,@item,@opt,@lo,@hi,@ratio,@v1,@v2,@v3,@v4,@v5,@v6,@v7,@v8,@v9;
END;
CLOSE drops;
DEALLOCATE drops;
IF @count=0 OR @count<>(SELECT COUNT(*) FROM $(Fixture)._RefMonster_AssignedItemDrop)
 OR EXISTS(SELECT * FROM $(Fixture)._RefMonster_AssignedItemDrop EXCEPT SELECT * FROM dbo._RefMonster_AssignedItemDrop)
    THROW 51903,'Legacy row mismatch',1;
DELETE $(Fixture)._RefMonster_AssignedItemDrop;
DECLARE @test int=1,@expected int,@service tinyint,@testMob varchar(128),@testItem varchar(128),
        @code varchar(129),@prob real;
WHILE @test<=8
BEGIN
    SET @service=CASE WHEN @test=1 THEN 0 ELSE 1 END;
    SET @testMob=CASE WHEN @test=2 THEN 'no-mob' ELSE @monster END;
    SET @testItem=CASE WHEN @test=3 THEN 'no-item' ELSE @item END;
    SET @code=CASE WHEN @test=4 THEN 'no-opt' ELSE 'test9' END;
    SET @prob=CASE WHEN @test=5 THEN NULL WHEN @test=6 THEN 0.25 ELSE 0.5 END;
    SET @expected=CASE @test WHEN 2 THEN -1 WHEN 3 THEN -2 WHEN 4 THEN -3 WHEN 5 THEN -4 ELSE 0 END;
    EXEC @rc=$(Fixture)._InsertRefMonster_AssignedItemDrop @service,@testMob,@testItem,11,2,1,3,@prob,
        'test1',1,100,'test2',2,200,'test3',3,300,'test4',4,400,'test5',5,500,'test6',6,600,'test7',7,700,'test8',8,800,@code,9,900;
    IF @rc<>@expected OR XACT_STATE()<>1 OR @@TRANCOUNT<>1 THROW 51904,'Status or transaction mismatch',1;
    IF @test<6 AND EXISTS(SELECT 1 FROM $(Fixture)._RefMonster_AssignedItemDrop) THROW 51905,'Unexpected write',1;
    IF @test=6
    BEGIN
        IF NOT EXISTS(SELECT 1 FROM $(Fixture)._RefMonster_AssignedItemDrop WHERE RentCodeName='xxx' AND DropRatio=0.25)
            THROW 51906,'Rental default',1;
        UPDATE $(Fixture)._RefMonster_AssignedItemDrop SET RentCodeName='fixture-rent';
    END;
    SET @test+=1;
END;
IF (SELECT COUNT(*) FROM $(Fixture)._RefMonster_AssignedItemDrop)<>1
 OR NOT EXISTS(SELECT 1 FROM $(Fixture)._RefMonster_AssignedItemDrop WHERE DropRatio=0.5
    AND RentCodeName='fixture-rent' AND DropGroupType=0 AND OptLevel=2 AND DropAmountMin=1 AND DropAmountMax=3
    AND RefMagicOptionID1=1 AND CustomValue1=100
    AND RefMagicOptionID2=2 AND CustomValue2=200
    AND RefMagicOptionID3=3 AND CustomValue3=300
    AND RefMagicOptionID4=4 AND CustomValue4=400
    AND RefMagicOptionID5=5 AND CustomValue5=500
    AND RefMagicOptionID6=6 AND CustomValue6=600
    AND RefMagicOptionID7=7 AND CustomValue7=700
    AND RefMagicOptionID8=8 AND CustomValue8=800
    AND RefMagicOptionID9=9 AND CustomValue9=900)
    THROW 51907,'Repeated update or option order mismatch',1;
INSERT $(Fixture)._RefMonster_AssignedItemDrop
    SELECT * FROM $(Fixture)._RefMonster_AssignedItemDrop;
EXEC @rc=$(Fixture)._InsertRefMonster_AssignedItemDrop 1,@monster,@item,11,0,1,1,0.1,
    'xxx',0,0,'xxx',0,0,'xxx',0,0,'xxx',0,0,'xxx',0,0,'xxx',0,0,'xxx',0,0,'xxx',0,0,'xxx',0,0;
IF @rc<>-4 OR (SELECT COUNT(*) FROM $(Fixture)._RefMonster_AssignedItemDrop WHERE DropRatio=0.5)<>2
   OR XACT_STATE()<>1 OR @@TRANCOUNT<>1 THROW 51908,'Ambiguous update',1;
SELECT @count;

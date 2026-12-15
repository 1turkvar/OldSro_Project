-- Replay the source rows in an empty private table with real column types and identity.
DECLARE @s int,@code varchar(129),@world varchar(129),@obj varchar(129),@zone varchar(129),
        @region int,@x smallint,@y smallint,@z smallint,@radius smallint,
        @res tinyint,@go tinyint,@mask tinyint,@fixed tinyint,@count int=0;
DECLARE gates CURSOR LOCAL FAST_FORWARD FOR
SELECT t.Service,t.CodeName128,w.WorldCodeName128,t.AssocRefObjCodeName128,t.ZoneName128,
       t.GenRegionID,t.GenPos_X,t.GenPos_Y,t.GenPos_Z,t.GenAreaRadius,t.CanBeResurrectPos,
       t.CanGotoResurrectPos,t.BindInteractionMask,t.FixedService
FROM dbo._RefTeleport t JOIN $(Fixture)._RefGame_World w ON w.ID=t.GenWorldID ORDER BY t.ID;
OPEN gates;
FETCH NEXT FROM gates INTO @s,@code,@world,@obj,@zone,@region,@x,@y,@z,@radius,@res,@go,@mask,@fixed;
WHILE @@FETCH_STATUS=0
BEGIN
    IF @region<0 SET @region+=65536;
    EXEC $(Fixture)._InsertRefTeleport @s,@code,@world,@obj,@zone,@region,@x,@y,@z,@radius,@res,@go,@mask,@fixed;
    EXEC $(Fixture)._InsertRefTeleport @s,@code,@world,@obj,@zone,@region,@x,@y,@z,@radius,@res,@go,@mask;
    SET @count+=1;
    FETCH NEXT FROM gates INTO @s,@code,@world,@obj,@zone,@region,@x,@y,@z,@radius,@res,@go,@mask,@fixed;
END;
CLOSE gates;
DEALLOCATE gates;
IF @count=0 OR @count<>(SELECT COUNT(*) FROM dbo._RefTeleport)
 OR @count<>(SELECT COUNT(*) FROM $(Fixture)._RefTeleport)
 OR EXISTS(SELECT Service,CodeName128,AssocRefObjCodeName128,AssocRefObjID,ZoneName128,
    GenRegionID,GenPos_X,GenPos_Y,GenPos_Z,GenAreaRadius,CanBeResurrectPos,
    CanGotoResurrectPos,GenWorldID,BindInteractionMask,FixedService FROM dbo._RefTeleport
    EXCEPT SELECT Service,CodeName128,AssocRefObjCodeName128,AssocRefObjID,ZoneName128,
    GenRegionID,GenPos_X,GenPos_Y,GenPos_Z,GenAreaRadius,CanBeResurrectPos,
    CanGotoResurrectPos,GenWorldID,BindInteractionMask,FixedService FROM $(Fixture)._RefTeleport)
    THROW 52101,'Replay mismatch',1;

DELETE FROM $(Fixture)._RefTeleport;
EXEC $(Fixture)._InsertRefTeleport 1,'TEST','INS_DEFAULT','STORE_CH_GATE','ZONE',32769,1,2,3,5,0,0,0;
DECLARE @id int;
SELECT @id=ID FROM $(Fixture)._RefTeleport WHERE CodeName128='TEST' AND FixedService=0
    AND GenRegionID=-32767 AND AssocRefObjID=2094 AND AssocRefObjCodeName128='STORE_CH_GATE';
IF @id IS NULL THROW 52102,'Legacy insert',1;
EXEC $(Fixture)._InsertRefTeleport 1,'TEST','INS_DEFAULT','STORE_WC_GATE','ZONE',-32767,4,5,6,7,1,0,1,1;
EXEC $(Fixture)._InsertRefTeleport 1,'TEST','INS_DEFAULT','STORE_WC_GATE','ZONE',-32767,4,5,6,7,1,0,1;
IF NOT EXISTS(SELECT 1 FROM $(Fixture)._RefTeleport WHERE ID=@id AND GenRegionID=-32767
    AND GenPos_X=4 AND FixedService=1 AND AssocRefObjID=2095 AND AssocRefObjCodeName128='STORE_WC_GATE')
    THROW 52103,'Rebind or preserve failure',1;
DECLARE @i int=1,@expected int,@caught int,@depth int=@@TRANCOUNT;
WHILE @i<=6
BEGIN
    SET @caught=0;
    SET @expected=CASE @i WHEN 1 THEN 52003 WHEN 2 THEN 52004 WHEN 3 THEN 52006
        WHEN 4 THEN 52002 WHEN 5 THEN 52002 WHEN 6 THEN 515 END;
    BEGIN TRY
        IF @i=1 EXEC $(Fixture)._InsertRefTeleport 1,'TEST','missing','xxx','ZONE',1,1,1,1,1,1,1,1;
        IF @i=2 EXEC $(Fixture)._InsertRefTeleport 1,'TEST','INS_DEFAULT','missing','ZONE',1,1,1,1,1,1,1,1;
        IF @i=3 EXEC $(Fixture)._InsertRefTeleport 1,'OTHER','INS_DEFAULT','STORE_WC_GATE','ZONE',1,1,1,1,1,1,1,1;
        IF @i=4 EXEC $(Fixture)._InsertRefTeleport 1,'TEST','INS_DEFAULT','xxx','ZONE',65536,1,1,1,1,1,1,1;
        IF @i=5 EXEC $(Fixture)._InsertRefTeleport 1,'TEST','INS_DEFAULT','xxx','ZONE',-32769,1,1,1,1,1,1,1;
        IF @i=6 EXEC $(Fixture)._InsertRefTeleport 1,'TEST','INS_DEFAULT','xxx',NULL,1,1,1,1,1,1,1,1;
    END TRY
    BEGIN CATCH
        IF ERROR_NUMBER()<>@expected THROW;
        SET @caught=1;
    END CATCH;
    IF @caught<>1 OR @@TRANCOUNT<>@depth OR XACT_STATE()<>1
        THROW 52104,'Error handling mismatch',1;
    SET @i+=1;
END;
IF (SELECT COUNT(*) FROM $(Fixture)._RefTeleport)<>1 OR NOT EXISTS(
    SELECT 1 FROM $(Fixture)._RefTeleport WHERE ID=@id AND AssocRefObjID=2095 AND FixedService=1)
    THROW 52105,'Failed write changed data',1;
EXEC $(Fixture)._InsertRefTeleport 1,'TEST','INS_DEFAULT','xxx','ZONE',65535,1,1,1,1,1,1,1,0;
IF NOT EXISTS(SELECT 1 FROM $(Fixture)._RefTeleport WHERE ID=@id AND AssocRefObjID=0
    AND AssocRefObjCodeName128='xxx' AND FixedService=0 AND GenRegionID=-1)
    THROW 52106,'Detach failure',1;
SELECT @count;

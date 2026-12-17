-- SRO_VT_SHARD. Default action is apply. For the inverse set @undo=1.
SET NOCOUNT ON;
IF DB_NAME() <> N'SRO_VT_SHARD' OR @@TRANCOUNT <> 0 OR (@@OPTIONS & 2) <> 0
BEGIN
    RAISERROR('Expected SRO_VT_SHARD with no ambient or implicit transaction.',16,1);
    RETURN;
END;
DECLARE @undo bit = 0;
DECLARE @old int, @china int, @target int, @changed int = 0;
BEGIN TRY
    BEGIN TRANSACTION;
    IF (SELECT COUNT(*) FROM dbo._RefRegionBindAssocServer WITH (UPDLOCK,HOLDLOCK)
        WHERE AreaName='FORT_BJ_AREA') <> 1
        RAISERROR('Expected exactly one Bijeokdan area.',16,1);
    SELECT @old=AssocServer FROM dbo._RefRegionBindAssocServer WHERE AreaName='FORT_BJ_AREA';
    IF @old IS NULL OR @old NOT IN (0,1)
        RAISERROR('Unexpected Bijeokdan server. Refusing to overwrite.',16,1);
    IF EXISTS (SELECT 1 FROM sys.triggers WHERE parent_id=OBJECT_ID('dbo._RefRegionBindAssocServer') AND is_disabled=0)
        RAISERROR('Review active region binding triggers first.',16,1);
    IF @undo=0
    BEGIN
        IF (SELECT COUNT(*) FROM dbo._RefRegionBindAssocServer WITH (HOLDLOCK) WHERE AreaName='CHINA')<>1
            RAISERROR('Expected one CHINA area.',16,1);
        SELECT @china=AssocServer FROM dbo._RefRegionBindAssocServer WHERE AreaName='CHINA';
        IF ISNULL(@china,0)<>1
            RAISERROR('CHINA assignment differs from reviewed configuration.',16,1);
        IF NOT EXISTS (SELECT 1 FROM dbo._RefSiegeFortress WITH (HOLDLOCK)
            WHERE FortressID=6 AND CodeName128='FORTRESS_BIJEOKDAN' AND Service=1)
            OR NOT EXISTS (SELECT 1 FROM dbo._SiegeFortress WITH (HOLDLOCK) WHERE FortressID=6)
            OR NOT EXISTS (SELECT 1 FROM dbo._RefGame_World WITH (HOLDLOCK)
                WHERE ID=7 AND WorldCodeName128='INS_FORT_BJ' AND ConfigGroupCodeName128='GROUP_FORTRESS_BIJEOKDAN')
            RAISERROR('Fortress or world configuration changed.',16,1);
        IF (SELECT COUNT(*) FROM dbo._RefGame_World_Config WITH (HOLDLOCK)
            WHERE Service=1 AND GroupCodeName128='GROUP_FORTRESS_BIJEOKDAN'
              AND ValueCodeName128 IN ('REF_SIEGE_FORTRESS','REF_REGION_BIND_ASSOC_SERVER'))<>2
            OR NOT EXISTS (SELECT 1 FROM dbo._RefGame_World_Config WHERE Service=1
                AND GroupCodeName128='GROUP_FORTRESS_BIJEOKDAN' AND ValueCodeName128='REF_SIEGE_FORTRESS'
                AND Value='FORTRESS_BIJEOKDAN')
            OR NOT EXISTS (SELECT 1 FROM dbo._RefGame_World_Config WHERE Service=1
                AND GroupCodeName128='GROUP_FORTRESS_BIJEOKDAN' AND ValueCodeName128='REF_REGION_BIND_ASSOC_SERVER'
                AND Value='FORT_BJ_AREA')
            RAISERROR('Missing or ambiguous active world settings.',16,1);
        IF (SELECT COUNT(*) FROM dbo._RefRegion WITH (HOLDLOCK) WHERE ContinentName='FORT_BJ_AREA')<>16
            OR (SELECT COUNT(*) FROM dbo._RefTeleport t WITH (HOLDLOCK)
                JOIN dbo._RefRegion r ON r.wRegionID=t.GenRegionID
                WHERE t.Service=1 AND t.GenWorldID=7 AND r.ContinentName='FORT_BJ_AREA')<>6
            RAISERROR('Region or gate inventory changed.',16,1);
    END;
    SET @target=CASE WHEN @undo=1 THEN 0 ELSE @china END;
    IF @old<>@target
    BEGIN
        UPDATE dbo._RefRegionBindAssocServer SET AssocServer=@target
        WHERE AreaName='FORT_BJ_AREA' AND AssocServer=@old;
        SET @changed=@@ROWCOUNT;
        IF @changed<>1 RAISERROR('Unexpected update count.',16,1);
    END;
    IF NOT EXISTS (SELECT 1 FROM dbo._RefRegionBindAssocServer WHERE AreaName='FORT_BJ_AREA' AND AssocServer=@target)
        RAISERROR('Postcondition failed.',16,1);
    COMMIT TRANSACTION;
    SELECT @old AS PreviousServer,@target AS CurrentServer,@changed AS ChangedRows;
END TRY
BEGIN CATCH
    IF XACT_STATE()<>0 ROLLBACK TRANSACTION;
    DECLARE @message nvarchar(2048)=ERROR_MESSAGE();
    RAISERROR('%s',16,1,@message);
END CATCH;

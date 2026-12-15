ALTER PROCEDURE dbo.SP_InsertRefHive
    @btKeepMonsterCountType tinyint,
    @dwOverwriteMaxTotalCount int,
    @fMonsterCountPerPC real,
    @dwSpawnSpeedIncreaseRate int,
    @dwMaxIncreaseRate int,
    @btFlag tinyint,
    @szDescString varchar(129),
    @GameWorldID smallint=1,
    @HatchObjType smallint=1
AS
BEGIN
    SET NOCOUNT ON;
    IF DATALENGTH(@szDescString)>128 OR ISNULL(@HatchObjType,0) NOT IN (1,2)
    BEGIN
        SELECT -1 AS dwHiveID;
        RETURN;
    END;
    BEGIN TRY
        INSERT dbo.Tab_RefHive
            (btKeepMonsterCountType,dwOverwriteMaxTotalCount,fMonsterCountPerPC,
             dwSpawnSpeedIncreaseRate,dwMaxIncreaseRate,btFlag,GameWorldID,HatchObjType,szDescString128)
        SELECT @btKeepMonsterCountType,@dwOverwriteMaxTotalCount,@fMonsterCountPerPC,
               @dwSpawnSpeedIncreaseRate,@dwMaxIncreaseRate,@btFlag,@GameWorldID,@HatchObjType,@szDescString
        WHERE EXISTS(SELECT 1 FROM dbo._RefGame_World WITH(HOLDLOCK) WHERE ID=@GameWorldID);
        IF @@ROWCOUNT=0 SELECT -1 AS dwHiveID;
        ELSE SELECT CONVERT(int,SCOPE_IDENTITY()) AS dwHiveID;
    END TRY
    BEGIN CATCH
        IF XACT_STATE()=-1 THROW;
        SELECT -1 AS dwHiveID;
    END CATCH;
END;
GO
ALTER PROCEDURE dbo.SP_InsertRefNest
    @dwHiveID int,
    @dwTacticsID int,
    @nRegionID int,
    @PosX real,
    @PosY real,
    @PosZ real,
    @wInitDir smallint,
    @nRadius int,
    @nGenerateRadius int,
    @nChampion int,
    @dwDelayMin int,
    @dwDelayMax int,
    @dwMaxCount int,
    @btFlag tinyint,
    @btRespawn tinyint=1,
    @btType tinyint=0
AS
BEGIN
    SET NOCOUNT ON;
    -- Validate and insert in one statement. Only inspect failed references for the legacy status.
    BEGIN TRY
        INSERT dbo.Tab_RefNest
            (dwHiveID,dwTacticsID,nRegionDBID,fLocalPosX,fLocalPosY,fLocalPosZ,wInitialDir,
             nRadius,nGenerateRadius,nChampionGenPercentage,dwDelayTimeMin,dwDelayTimeMax,
             dwMaxTotalCount,btFlag,btRespawn,btType)
        SELECT @dwHiveID,@dwTacticsID,@nRegionID,@PosX,@PosY,@PosZ,@wInitDir,
               @nRadius,@nGenerateRadius,@nChampion,@dwDelayMin,@dwDelayMax,
               @dwMaxCount,@btFlag,@btRespawn,@btType
        WHERE @nRegionID<>0
          AND EXISTS(SELECT 1 FROM dbo._RefRegion WITH(HOLDLOCK) WHERE wRegionID=@nRegionID)
          AND EXISTS(SELECT 1 FROM dbo.Tab_RefHive WITH(HOLDLOCK) WHERE dwHiveID=@dwHiveID)
          AND EXISTS(SELECT 1 FROM dbo.Tab_RefTactics WITH(HOLDLOCK) WHERE dwTacticsID=@dwTacticsID);
        IF @@ROWCOUNT=1 SELECT CONVERT(int,SCOPE_IDENTITY()) AS dwNestID;
        ELSE SELECT CASE
            WHEN NOT EXISTS(SELECT 1 FROM dbo.Tab_RefHive WHERE dwHiveID=@dwHiveID) THEN -2
            WHEN @nRegionID=0 THEN -3
            WHEN NOT EXISTS(SELECT 1 FROM dbo._RefRegion WHERE wRegionID=@nRegionID) THEN -4
            WHEN NOT EXISTS(SELECT 1 FROM dbo.Tab_RefTactics WHERE dwTacticsID=@dwTacticsID) THEN -5
            ELSE -1 END AS dwNestID;
    END TRY
    BEGIN CATCH
        IF XACT_STATE()=-1 THROW;
        SELECT -1 AS dwNestID;
    END CATCH;
END;

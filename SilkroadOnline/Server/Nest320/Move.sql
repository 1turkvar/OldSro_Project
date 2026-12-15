-- Run through Install.ps1. Requires @apply bit and @undo bit.
SET NOCOUNT ON;
SET LOCK_TIMEOUT 5000;
SET XACT_ABORT ON;
IF DB_NAME()<>'SRO_VT_SHARD' OR @@TRANCOUNT<>0 THROW 51700,'Wrong database or open transaction',1;
BEGIN TRY
    BEGIN TRANSACTION;
    IF NOT EXISTS(SELECT 1 FROM dbo._RefRegion WITH(HOLDLOCK)
        WHERE wRegionID=26225 AND X=113 AND Z=102 AND ContinentName='Ca')
        OR EXISTS(SELECT 1 FROM dbo._RefRegion WITH(HOLDLOCK) WHERE wRegionID=25969)
        OR NOT EXISTS(SELECT 1 FROM dbo.Tab_RefHive WITH(HOLDLOCK)
            WHERE dwHiveID=320 AND GameWorldID=1 AND HatchObjType=1)
        THROW 51701,'World or region mismatch',1;
    DECLARE @moves TABLE (id int PRIMARY KEY,tactics int,mob varchar(64),x real,oldY real,oldZ real,newY real,newZ real);
    INSERT @moves VALUES
        (19109,28200,'MOB_CA_HUNLANCER',1138.43,193.76,1865.11,244.823401,405.11),
        (19142,28000,'MOB_CA_HUNARCHER',1152.92,197.24,1895.11,249.437515,435.11);
    DECLARE @source int=0,@target int=0;
    SELECT @source=SUM(CASE WHEN n.nRegionDBID=25969 AND n.fLocalPosY=m.oldY AND n.fLocalPosZ=m.oldZ THEN 1 ELSE 0 END),
           @target=SUM(CASE WHEN n.nRegionDBID=26225 AND n.fLocalPosY=m.newY AND n.fLocalPosZ=m.newZ THEN 1 ELSE 0 END)
    FROM @moves m JOIN dbo.Tab_RefNest n WITH(UPDLOCK,HOLDLOCK) ON n.dwNestID=m.id
    JOIN dbo.Tab_RefTactics t WITH(HOLDLOCK) ON t.dwTacticsID=n.dwTacticsID
    JOIN dbo._RefObjCommon c WITH(HOLDLOCK) ON c.ID=t.dwObjID AND c.CodeName128=m.mob
    WHERE n.dwHiveID=320 AND n.dwTacticsID=m.tactics AND n.fLocalPosX=m.x
      AND n.nGenerateRadius=300 AND n.nRadius=400 AND n.dwMaxTotalCount=3
      AND n.btFlag=0 AND n.btRespawn=1 AND n.btType=0;
    IF ISNULL(@source,0)<>2 AND ISNULL(@target,0)<>2 THROW 51702,'Unexpected or mixed Nest state',1;
    IF (@source=2 AND @undo=0) OR (@target=2 AND @undo=1)
    BEGIN
        UPDATE n SET nRegionDBID=CASE WHEN @undo=1 THEN 25969 ELSE 26225 END,
            fLocalPosY=CASE WHEN @undo=1 THEN m.oldY ELSE m.newY END,
            fLocalPosZ=CASE WHEN @undo=1 THEN m.oldZ ELSE m.newZ END
        FROM dbo.Tab_RefNest n JOIN @moves m ON n.dwNestID=m.id;
        IF @@ROWCOUNT<>2 THROW 51703,'Write mismatch',1;
    END;
    IF (SELECT COUNT(*) FROM dbo.Tab_RefNest n JOIN @moves m ON m.id=n.dwNestID
        WHERE n.nRegionDBID=CASE WHEN @undo=1 THEN 25969 ELSE 26225 END
          AND n.fLocalPosY=CASE WHEN @undo=1 THEN m.oldY ELSE m.newY END
          AND n.fLocalPosZ=CASE WHEN @undo=1 THEN m.oldZ ELSE m.newZ END
          AND n.fLocalPosX=m.x AND n.dwTacticsID=m.tactics AND n.dwHiveID=320)<>2
        THROW 51704,'Final positions mismatch',1;
    IF @apply=1 COMMIT TRANSACTION;
    ELSE ROLLBACK TRANSACTION;
    SELECT CASE WHEN @undo=1 THEN @target ELSE @source END;
END TRY
BEGIN CATCH
    IF XACT_STATE()<>0 ROLLBACK TRANSACTION;
    THROW;
END CATCH;

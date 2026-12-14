-- Run in the shard database as one batch. Slot 0 is M; the player slots are 1..120.
SET NOCOUNT ON;
SET XACT_ABORT ON;
SET LOCK_TIMEOUT 10000;
IF @@TRANCOUNT<>0 THROW 51800,'Run the migration outside another transaction',1;
BEGIN TRY
    BEGIN TRANSACTION;
    IF OBJECT_ID('dbo._AddNewClientConfig','P') IS NULL OR
       ISNULL(CHARINDEX('_AddNewClientConfig',OBJECT_DEFINITION(OBJECT_ID('dbo._AddNewChar'))),0)=0
        THROW 51801,'Unexpected character creation path',1;

    SELECT CharID INTO #Players FROM dbo._Char WITH (HOLDLOCK)
    WHERE CharID>0 AND Deleted=0;
    CREATE UNIQUE CLUSTERED INDEX IX_Players ON #Players(CharID);

    SELECT DISTINCT CONVERT(tinyint,CNT) AS SlotSeq INTO #Seq
    FROM dbo._RefDummySlot WITH (HOLDLOCK) WHERE CNT BETWEEN 0 AND 120;
    IF (SELECT COUNT(*) FROM #Seq)<>121 THROW 51802,'Incomplete slot reference',1;

    -- Hold a consistent before-image through validation. No character data leaves this session.
    SELECT CharID,ConfigType,SlotSeq,SlotType,Data INTO #Before
    FROM dbo._ClientConfig WITH (TABLOCKX,HOLDLOCK);
    IF EXISTS(SELECT 1 FROM #Before b JOIN #Players p ON p.CharID=b.CharID
              WHERE b.ConfigType=1 GROUP BY b.CharID,b.SlotSeq HAVING COUNT(*)>1 OR b.SlotSeq>120)
        THROW 51803,'Ambiguous quick slot data. Existing rows were not changed',1;

    DECLARE @definition nvarchar(max)=N'ALTER PROCEDURE dbo._AddNewClientConfig
    @CharID int
AS
BEGIN
    SET NOCOUNT ON;
    SET XACT_ABORT ON;
    DECLARE @owned bit=CASE WHEN @@TRANCOUNT=0 THEN 1 ELSE 0 END;
    BEGIN TRY
        IF @owned=1 BEGIN TRANSACTION;
        IF ISNULL(@CharID,0)<=0 OR NOT EXISTS
            (SELECT 1 FROM dbo._Char WITH(UPDLOCK,HOLDLOCK) WHERE CharID=@CharID AND Deleted=0)
            THROW 51804,''Invalid character for client configuration'',1;

        -- Serialize retries on this character and leave existing slot contents untouched.
        INSERT dbo._ClientConfig(CharID,ConfigType,SlotSeq,SlotType,Data)
        SELECT @CharID,v.ConfigType,v.SlotSeq,0,0
        FROM (
            SELECT 1 AS ConfigType,CNT AS SlotSeq FROM dbo._RefDummySlot WITH(HOLDLOCK)
            WHERE CNT BETWEEN 0 AND 120 GROUP BY CNT
            UNION ALL
            SELECT t.ConfigType,0 FROM (VALUES(0),(11),(12),(13),(14)) t(ConfigType)
        ) v
        WHERE NOT EXISTS(SELECT 1 FROM dbo._ClientConfig c WITH(UPDLOCK,HOLDLOCK)
            WHERE c.CharID=@CharID AND c.ConfigType=v.ConfigType AND c.SlotSeq=v.SlotSeq);

        IF NOT EXISTS(SELECT 1 FROM dbo._ClientConfig WHERE CharID=@CharID AND ConfigType=1
            HAVING COUNT(*)=121 AND COUNT(DISTINCT SlotSeq)=121 AND MAX(SlotSeq)=120)
            THROW 51805,''Invalid quick slot range'',1;
        IF @owned=1 COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @owned=1 AND XACT_STATE()<>0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END';
    IF ISNULL(OBJECT_DEFINITION(OBJECT_ID('dbo._AddNewClientConfig')),N'')<>@definition
        EXEC sys.sp_executesql @definition;

    DECLARE @added bigint;
    INSERT dbo._ClientConfig(CharID,ConfigType,SlotSeq,SlotType,Data)
    SELECT p.CharID,1,s.SlotSeq,0,0 FROM #Players p CROSS JOIN #Seq s
    WHERE NOT EXISTS(SELECT 1 FROM dbo._ClientConfig c
        WHERE c.CharID=p.CharID AND c.ConfigType=1 AND c.SlotSeq=s.SlotSeq);
    SET @added=ROWCOUNT_BIG();

    IF EXISTS(SELECT 1 FROM #Players p LEFT JOIN dbo._ClientConfig c
              ON c.CharID=p.CharID AND c.ConfigType=1 GROUP BY p.CharID
              HAVING COUNT(c.SlotSeq)<>121 OR COUNT(DISTINCT c.SlotSeq)<>121 OR MAX(c.SlotSeq)<>120)
        THROW 51806,'Quick slot range verification failed',1;
    IF EXISTS(SELECT CharID,ConfigType,SlotSeq,SlotType,Data,COUNT_BIG(*) FROM #Before
              GROUP BY CharID,ConfigType,SlotSeq,SlotType,Data
              EXCEPT
              SELECT CharID,ConfigType,SlotSeq,SlotType,Data,COUNT_BIG(*) FROM dbo._ClientConfig
              GROUP BY CharID,ConfigType,SlotSeq,SlotType,Data)
        THROW 51807,'Original client configuration changed',1;
    DECLARE @players bigint=(SELECT COUNT_BIG(*) FROM #Players),
            @preserved bigint=(SELECT COUNT_BIG(*) FROM #Before);
    DROP TABLE #Before;
    DROP TABLE #Seq;
    DROP TABLE #Players;
    COMMIT TRANSACTION;
    SELECT @players AS Characters,@preserved AS PreservedRows,@added AS AddedRows;
END TRY
BEGIN CATCH
    IF XACT_STATE()<>0 ROLLBACK TRANSACTION;
    THROW;
END CATCH;

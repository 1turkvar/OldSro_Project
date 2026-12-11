USE [SRO_VT_SHARD];
SET XACT_ABORT ON;
SET NOCOUNT ON;
BEGIN TRANSACTION;

IF (SELECT COUNT(*) FROM dbo._RefDummySlot WHERE CNT BETWEEN 0 AND 120) <> 121
   OR (SELECT COUNT(DISTINCT CNT) FROM dbo._RefDummySlot WHERE CNT BETWEEN 0 AND 120) <> 121
    THROW 51000, 'Expected dummy slots 0..120.', 1;

DECLARE @proc nvarchar(max) = OBJECT_DEFINITION(OBJECT_ID(N'dbo._AddNewClientConfig'));
IF @proc IS NULL OR CHARINDEX(N'CREATE PROC', @proc) = 0
   OR CHARINDEX(N'WHERE CNT < @nMaxSlotCount', @proc) = 0
    THROW 51001, 'Check _AddNewClientConfig definition.', 1;
IF CHARINDEX(N'SET @nMaxSlotCount = 51', @proc) > 0
BEGIN
    SET @proc = REPLACE(@proc, N'SET @nMaxSlotCount = 51', N'SET @nMaxSlotCount = 121');
    SET @proc = STUFF(@proc, CHARINDEX(N'CREATE PROC', @proc), 6, N'ALTER');
    EXEC sys.sp_executesql @proc;
END;
IF CHARINDEX(N'SET @nMaxSlotCount = 121', OBJECT_DEFINITION(OBJECT_ID(N'dbo._AddNewClientConfig'))) = 0
    THROW 51002, 'New character slot count not updated.', 1;

SELECT CharID, ConfigType, SlotSeq, SlotType, Data INTO #before
FROM dbo._ClientConfig WITH (UPDLOCK, HOLDLOCK);
INSERT dbo._ClientConfig (CharID, ConfigType, SlotSeq, SlotType, Data)
SELECT c.CharID, 1, d.CNT, 0, 0
FROM (SELECT DISTINCT CharID FROM #before WHERE ConfigType = 1) c
CROSS JOIN dbo._RefDummySlot d
WHERE d.CNT BETWEEN 51 AND 120 AND NOT EXISTS
    (SELECT 1 FROM #before b WHERE b.CharID=c.CharID AND b.ConfigType=1 AND b.SlotSeq=d.CNT);
SELECT @@ROWCOUNT AS AddedSlots;
IF EXISTS (SELECT * FROM #before EXCEPT SELECT CharID, ConfigType, SlotSeq, SlotType, Data FROM dbo._ClientConfig)
    THROW 51003, 'Existing data changed.', 1;
IF EXISTS (SELECT CharID FROM dbo._ClientConfig WHERE ConfigType=1 AND SlotSeq BETWEEN 0 AND 120
           GROUP BY CharID HAVING COUNT(*)<>121 OR COUNT(DISTINCT SlotSeq)<>121)
    THROW 51004, 'Missing or duplicate shortcut slots.', 1;
DROP TABLE #before;
COMMIT;

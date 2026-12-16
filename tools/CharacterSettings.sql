USE SRO_VT_SHARD
GO
SET XACT_ABORT ON
GO
IF OBJECT_ID('dbo._OldSroSettings','U') IS NULL
CREATE TABLE dbo._OldSroSettings(
    CharID int NOT NULL REFERENCES dbo._Char(CharID) ON DELETE CASCADE,
    SettingID tinyint NOT NULL,
    Payload varbinary(916) NOT NULL,
    UpdatedAt datetime2(3) NOT NULL DEFAULT SYSUTCDATETIME(),
    ShowSelf AS CASE WHEN SettingID=1 THEN CONVERT(int,Payload)&1 END,
    ShowOthers AS CASE WHEN SettingID=1 THEN (CONVERT(int,Payload)&2)/2 END,
    PRIMARY KEY(CharID,SettingID),
    CHECK ((SettingID=0 AND DATALENGTH(Payload)=313 AND SUBSTRING(Payload,313,1) IN (0x00,0x01))
        OR (SettingID=1 AND DATALENGTH(Payload)=1 AND Payload<=0x03)
        OR (SettingID=2 AND DATALENGTH(Payload)=876)
        OR (SettingID=3 AND DATALENGTH(Payload)=40)
        OR (SettingID BETWEEN 4 AND 35 AND DATALENGTH(Payload) IN (0,916)))
)
GO
-- Mode 0 seeds missing rows only. Mode 1 updates one setting.
-- An empty named area is a tombstone preventing stale INI imports.
CREATE OR ALTER PROCEDURE dbo._OldSroSettingsApply
    @CharID int, @SettingID tinyint, @Mode tinyint, @Payload varbinary(max), @Map varbinary(max)=NULL
AS
BEGIN
    SET NOCOUNT ON
    SET XACT_ABORT ON
    IF @Mode IS NULL OR @Mode NOT IN (0,1) OR DATALENGTH(@Payload)>916
        THROW 51001,'Invalid settings request',1;
    DECLARE @out TABLE (SettingID tinyint PRIMARY KEY, Payload varbinary(916))
    BEGIN TRAN
    IF NOT EXISTS (SELECT 1 FROM dbo._OldSroSettings WITH(UPDLOCK,HOLDLOCK)
                   WHERE CharID=@CharID AND SettingID=@SettingID)
        INSERT dbo._OldSroSettings(CharID,SettingID,Payload) VALUES(@CharID,@SettingID,@Payload)
    ELSE IF @Mode=1
        UPDATE dbo._OldSroSettings SET Payload=@Payload,UpdatedAt=SYSUTCDATETIME()
        WHERE CharID=@CharID AND SettingID=@SettingID
    IF @Map IS NOT NULL
    BEGIN
        IF @SettingID<>0 OR @Mode<>1 OR DATALENGTH(@Map)<>876
            THROW 51002,'Invalid hunt settings',1;
        UPDATE dbo._OldSroSettings WITH(UPDLOCK,HOLDLOCK) SET Payload=@Map,UpdatedAt=SYSUTCDATETIME()
        WHERE CharID=@CharID AND SettingID=2
        IF @@ROWCOUNT=0 INSERT dbo._OldSroSettings(CharID,SettingID,Payload) VALUES(@CharID,2,@Map)
    END
    INSERT @out SELECT SettingID,Payload FROM dbo._OldSroSettings
        WHERE CharID=@CharID AND (SettingID=@SettingID OR (@SettingID=0 AND @Mode=0 AND SettingID>=2))
    COMMIT
    SELECT SettingID,Payload FROM @out ORDER BY SettingID
END
GO

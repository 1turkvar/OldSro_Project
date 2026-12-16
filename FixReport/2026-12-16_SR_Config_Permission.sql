-- SRO_VT_ACCOUNT. No change without an explicit sqlcmd Mode and GroupID.
-- sqlcmd -S . -E -d SRO_VT_ACCOUNT -b -i FixReport/2026-12-16_SR_Config_Permission.sql -v Mode=Install GroupID=1
-- sqlcmd -S . -E -d SRO_VT_ACCOUNT -b -i FixReport/2026-12-16_SR_Config_Permission.sql -v Mode=Restore GroupID=1
SET XACT_ABORT ON;
SET NOCOUNT ON;
DECLARE @mode varchar(20)='$(Mode)', @group int=CASE WHEN '$(GroupID)'='1' THEN 1 ELSE NULL END;
IF DB_NAME()<>'SRO_VT_ACCOUNT' OR @mode NOT IN ('Install','Restore') OR @group IS NULL OR @group<>1
    THROW 51001,'Wrong database, mode or group.',1;
DECLARE @name varchar(64)='SMC_Plugin_SR_Config', @id int,
        @desc varchar(256)='OldSro SR_Config local settings [2026-12-16]';
BEGIN TRY
    BEGIN TRANSACTION;
    IF NOT EXISTS (SELECT 1 FROM dbo._SecurityDescriptionGroup WITH (UPDLOCK,HOLDLOCK)
                   WHERE nID=@group AND szName='server developer')
        THROW 51002,'Group identity mismatch.',1;
    IF (SELECT COUNT(*) FROM dbo._SecurityDescription WITH (UPDLOCK,HOLDLOCK) WHERE szName=@name)>1
        THROW 51003,'Duplicate security description.',1;
    SELECT @id=nID FROM dbo._SecurityDescription WHERE szName=@name AND szDesc=@desc;
    IF @id IS NULL AND EXISTS(SELECT 1 FROM dbo._SecurityDescription WHERE szName=@name)
        THROW 51004,'Existing third-party permission left untouched.',1;
    IF @mode='Install'
    BEGIN
        IF @id IS NULL
        BEGIN
            INSERT dbo._SecurityDescription(szName,szDesc) VALUES(@name,@desc);
            SET @id=CONVERT(int,SCOPE_IDENTITY());
        END;
        IF NOT EXISTS(SELECT 1 FROM dbo._SecurityDescriptionGroupAssign WITH (UPDLOCK,HOLDLOCK)
                      WHERE nDescriptionID=@id AND nGroupID=@group)
            INSERT dbo._SecurityDescriptionGroupAssign(nGroupID,nDescriptionID) VALUES(@group,@id);
        IF (SELECT COUNT(*) FROM dbo._SecurityDescriptionGroupAssign WITH (UPDLOCK,HOLDLOCK)
            WHERE nDescriptionID=@id)<>1
            THROW 51006,'Expected only the server developer assignment.',1;
    END
    ELSE IF @id IS NOT NULL
    BEGIN
        IF EXISTS(SELECT 1 FROM dbo._SecurityDescriptionGroupAssign WITH (UPDLOCK,HOLDLOCK)
                  WHERE nDescriptionID=@id AND nGroupID<>@group)
            THROW 51005,'Additional assignments found. Restore cancelled.',1;
        DELETE dbo._SecurityDescriptionGroupAssign WHERE nDescriptionID=@id AND nGroupID=@group;
        DELETE dbo._SecurityDescription WHERE nID=@id AND szName=@name AND szDesc=@desc;
    END;
    COMMIT;
END TRY
BEGIN CATCH
    IF XACT_STATE()<>0 ROLLBACK;
    THROW;
END CATCH;

USE SRO_VT_SHARD
GO
SET NOCOUNT ON
SET XACT_ABORT ON
BEGIN TRAN
DECLARE @a int=(SELECT MIN(CharID) FROM dbo._Char WHERE CharID>0)
DECLARE @b int=(SELECT MAX(CharID) FROM dbo._Char WHERE CharID>0)
IF @a IS NULL OR @a=@b THROW 51010,'Need two character fixtures',1;
DECLARE @profile binary(313)=0x01,@map binary(876)=0x01,@area binary(916)=0x01,@filter binary(40)=0x01
DECLARE @r TABLE(k tinyint,v varbinary(916))
DELETE FROM dbo._OldSroSettings WHERE CharID IN (@a,@b)
INSERT @r EXEC dbo._OldSroSettingsApply @a,1,0,0x01
INSERT @r EXEC dbo._OldSroSettingsApply @a,1,0,0x03
INSERT @r EXEC dbo._OldSroSettingsApply @b,1,1,0x02
IF NOT EXISTS(SELECT 1 FROM dbo._OldSroSettings WHERE CharID=@a AND ShowSelf=1 AND ShowOthers=0)
 OR NOT EXISTS(SELECT 1 FROM dbo._OldSroSettings WHERE CharID=@b AND ShowSelf=0 AND ShowOthers=1)
 THROW 51011,'Visibility or seed isolation',1;
INSERT @r EXEC dbo._OldSroSettingsApply @a,0,1,@profile,@map
INSERT @r EXEC dbo._OldSroSettingsApply @a,3,0,@filter
INSERT @r EXEC dbo._OldSroSettingsApply @a,4,1,@area
INSERT @r EXEC dbo._OldSroSettingsApply @a,35,1,@area
INSERT @r EXEC dbo._OldSroSettingsApply @a,35,1,0x
INSERT @r EXEC dbo._OldSroSettingsApply @a,35,0,@area
DELETE FROM @r
INSERT @r EXEC dbo._OldSroSettingsApply @a,0,0,@profile
IF (SELECT COUNT(*) FROM @r)<>5 OR NOT EXISTS(SELECT 1 FROM @r WHERE k=35 AND DATALENGTH(v)=0)
 OR NOT EXISTS(SELECT 1 FROM @r WHERE k=2 AND v=@map)
 OR NOT EXISTS(SELECT 1 FROM @r WHERE k=4 AND v=@area)
 THROW 51012,'Profile sync or area delete failed',1;
ROLLBACK
PRINT 'PASS character isolation, visibility, seed, profile+map, filter, areas, deletion, rollback'
GO
BEGIN TRY
    BEGIN TRAN
    DECLARE @id int=(SELECT MIN(CharID) FROM dbo._Char WHERE CharID>0)
    EXEC dbo._OldSroSettingsApply @id,1,1,0x04;
    THROW 51013,'Invalid flags accepted',1;
END TRY
BEGIN CATCH
    IF @@TRANCOUNT>0 ROLLBACK
    IF ERROR_NUMBER()<>547 THROW;
END CATCH
PRINT 'PASS invalid flags rejected'
GO

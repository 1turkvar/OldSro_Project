USE [SRO_VT_SHARD];
SET NOCOUNT ON;
DECLARE @suite bit=0,@server nvarchar(128)=CONVERT(nvarchar(128),SERVERPROPERTY('ServerName'));
IF @@TRANCOUNT=1 AND XACT_STATE()=1 AND OBJECT_ID('tempdb..#OldSroSuite') IS NOT NULL
 AND CONVERT(nvarchar(512),SESSION_CONTEXT(N'OldSroSuiteStep')) COLLATE Latin1_General_100_BIN2=N'STEP:3:'+@server
BEGIN
 SET @suite=1;
 EXEC sys.sp_set_session_context @key=N'OldSroSuiteStep',@value=NULL;
END;
IF (@@TRANCOUNT<>0 AND @suite=0) OR (@@OPTIONS & 2)<>0
BEGIN
 RAISERROR('Use a dedicated session or the CleanDB suite.',16,1);
 RETURN;
END;
DECLARE @approval nvarchar(4000)=CONVERT(nvarchar(4000),SESSION_CONTEXT(N'OldSroReset'));
IF @suite=0
BEGIN
 IF @approval IS NULL
 BEGIN
  SELECT @server AS serverName,DB_NAME() AS previewDatabase,N'RESET_FORTRESS' AS operation;
  RETURN;
 END;
 EXEC sys.sp_set_session_context @key=N'OldSroReset',@value=NULL;
 IF @server IS NULL OR @approval COLLATE Latin1_General_100_BIN2<>N'RESET_FORTRESS:'+@server
  THROW 55101,'Wrong server or operation.',1;
END;
DECLARE @previousAbort int=@@OPTIONS & 16384;
BEGIN TRY
 SET XACT_ABORT ON;
 IF @suite=0
 BEGIN
DECLARE @folder nvarchar(2048)=CONVERT(nvarchar(2048),SERVERPROPERTY('InstanceDefaultBackupPath'));
IF NULLIF(@folder,N'') IS NULL THROW 56406,'No SQL backup path.',1;
DECLARE @backup nvarchar(2200)=@folder+CASE WHEN RIGHT(@folder,1)=N'\' THEN N'' ELSE N'\' END
 +N'OldSro_SRO_VT_SHARD_'+CONVERT(nvarchar(36),NEWID())+N'.bak';
PRINT @backup;
BACKUP DATABASE [SRO_VT_SHARD] TO DISK=@backup WITH COPY_ONLY,CHECKSUM,NOINIT,STOP_ON_ERROR;
RESTORE VERIFYONLY FROM DISK=@backup WITH CHECKSUM,STOP_ON_ERROR;
 END;
 BEGIN TRAN;
DELETE s FROM dbo._SiegeFortressStruct s
JOIN dbo._RefObjCommon r ON r.ID=s.RefObjID
WHERE r.TypeID1=1 AND r.TypeID2=2 AND r.TypeID3=5 AND r.TypeID4=6;
UPDATE dbo._SiegeFortressStruct SET OwnerGuildID=0;
UPDATE dbo._SiegeFortress SET GuildID=0, TaxRatio=0, Tax=0, NPCHired=0,
 TempGuildID=0, Introduction=NULL, CreatedDungeonTime=NULL,
 CreatedDungeonCount=NULL, IntroductionModificationPermission=1;
 COMMIT TRAN;
 IF @previousAbort=0 SET XACT_ABORT OFF;
END TRY
BEGIN CATCH
 IF XACT_STATE()<>0 ROLLBACK TRAN;
 IF @previousAbort=0 SET XACT_ABORT OFF;
 THROW;
END CATCH;

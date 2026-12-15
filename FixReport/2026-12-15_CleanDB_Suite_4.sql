USE [SRO_VT_ACCOUNT];
SET NOCOUNT ON;
DECLARE @suite bit=0,@server nvarchar(128)=CONVERT(nvarchar(128),SERVERPROPERTY('ServerName'));
IF @@TRANCOUNT=1 AND XACT_STATE()=1 AND OBJECT_ID('tempdb..#OldSroSuite') IS NOT NULL
 AND CONVERT(nvarchar(512),SESSION_CONTEXT(N'OldSroSuiteStep')) COLLATE Latin1_General_100_BIN2=N'STEP:4:'+@server
BEGIN
 SET @suite=1;
 EXEC sys.sp_set_session_context @key=N'OldSroSuiteStep',@value=NULL;
END;
IF (@@TRANCOUNT<>0 AND @suite=0) OR (@@OPTIONS & 2)<>0
BEGIN
 RAISERROR('Use a dedicated session or the CleanDB suite.',16,1);
 RETURN;
END;
DECLARE @approval nvarchar(4000)=CONVERT(nvarchar(4000),SESSION_CONTEXT(N'OldSroReset')),
 @expected nvarchar(512)=N'RESET:SRO_VT_ACCOUNT:'+CONVERT(nvarchar(128),SERVERPROPERTY('ServerName'));
IF @suite=1 SET @approval=@expected;
IF @approval IS NOT NULL
BEGIN
 EXEC sys.sp_set_session_context @key=N'OldSroReset',@value=NULL;
 IF @expected IS NULL OR @approval COLLATE Latin1_General_100_BIN2<>@expected COLLATE Latin1_General_100_BIN2
  THROW 56401,'Wrong database or server approval. No changes.',1;
END;
DECLARE @targets TABLE(seq int PRIMARY KEY, tab sysname UNIQUE, affected bigint NULL);
INSERT @targets(seq,tab) VALUES
 (1,N'SK_CharRenameLog'),
 (2,N'_Punishment'),
 (3,N'_ServiceManagerLog'),
 (4,N'_BlockedUser'),
 (5,N'_CasGMChatLog'),
 (6,N'_SMCLog'),
 (7,N'QuaySoEpoint'),
 (8,N'SK_ITEM_GuardLog'),
 (9,N'SK_ItemSaleLog'),
 (10,N'SK_PackageItemSaleLog'),
 (11,N'SK_PK_UpdateLog'),
 (12,N'SK_ResetSkillLog'),
 (13,N'SK_Silk'),
 (14,N'SK_SilkBuyList'),
 (15,N'SK_SubtractSilk_VAS'),
 (16,N'SR_ShardCharNames'),
 (17,N'TB_Net2e'),
 (18,N'tb_paygate_trans'),
 (19,N'TB_User');
-- CATALOG BEGIN
IF EXISTS(SELECT 1 FROM @targets a LEFT JOIN sys.tables t ON t.schema_id=SCHEMA_ID('dbo') AND t.name=a.tab
 WHERE t.object_id IS NULL OR t.is_ms_shipped=1 OR t.is_replicated=1 OR t.temporal_type<>0)
 THROW 56402,'Missing or unsupported target. Nothing cleared.',1;
IF EXISTS(SELECT 1 FROM sys.foreign_keys f JOIN @targets a ON f.referenced_object_id=OBJECT_ID(N'dbo.'+QUOTENAME(a.tab)))
 OR EXISTS(SELECT 1 FROM sys.triggers r JOIN @targets a ON r.parent_id=OBJECT_ID(N'dbo.'+QUOTENAME(a.tab))
   WHERE r.is_disabled=0 AND OBJECTPROPERTY(r.object_id,'ExecIsDeleteTrigger')=1)
 THROW 56403,'Review incoming keys or delete triggers before resetting.',1;
IF @approval IS NULL
BEGIN
 SELECT DB_NAME() AS previewDatabase,SERVERPROPERTY('ServerName') AS serverName,a.tab,
  (SELECT SUM(p.rows) FROM sys.partitions p WHERE p.object_id=OBJECT_ID(N'dbo.'+QUOTENAME(a.tab)) AND p.index_id<2) AS estimatedRows
 FROM @targets a ORDER BY a.seq;
 RETURN;
END;
-- CATALOG END
IF @approval IS NULL OR @expected IS NULL OR @approval COLLATE Latin1_General_100_BIN2<>@expected COLLATE Latin1_General_100_BIN2
 THROW 56404,'Approval required.',1;
-- SHARD BEGIN
DECLARE @check nvarchar(max)=N'IF EXISTS(SELECT 1 FROM SRO_VT_SHARD.dbo._User WITH(UPDLOCK,HOLDLOCK) WHERE UserJID>0)
    OR EXISTS(SELECT 1 FROM SRO_VT_SHARD.dbo._AccountJID WITH(UPDLOCK,HOLDLOCK) WHERE JID>0)
    OR EXISTS(SELECT 1 FROM SRO_VT_SHARD.dbo._Chest WITH(UPDLOCK,HOLDLOCK) WHERE UserJID>0)
    OR EXISTS(SELECT 1 FROM SRO_VT_SHARD.dbo._ChestInfo WITH(UPDLOCK,HOLDLOCK) WHERE JID>0)
    OR EXISTS(SELECT 1 FROM SRO_VT_SHARD.dbo._OpenMarket WITH(UPDLOCK,HOLDLOCK) WHERE JID>0)
    OR EXISTS(SELECT 1 FROM SRO_VT_SHARD.dbo._TimedJob WITH(UPDLOCK,HOLDLOCK) WHERE JID>0)
    OR EXISTS(SELECT 1 FROM SRO_VT_SHARD.dbo._TimedJobForPet WITH(UPDLOCK,HOLDLOCK) WHERE JID>0)
    OR EXISTS(SELECT 1 FROM SRO_VT_SHARD.dbo._FlagWorld_EventParticipants WITH(UPDLOCK,HOLDLOCK) WHERE JID>0)
    OR EXISTS(SELECT 1 FROM SRO_VT_SHARD.dbo._UserBalance_Nhat WITH(UPDLOCK,HOLDLOCK) WHERE JID>0)
    OR EXISTS(SELECT 1 FROM SRO_VT_SHARD.ItemChest.Attendance WITH(UPDLOCK,HOLDLOCK) WHERE JID>0)
    OR EXISTS(SELECT 1 FROM SRO_VT_SHARD.ItemChest.Entry WITH(UPDLOCK,HOLDLOCK) WHERE UserJID>0)
    OR EXISTS(SELECT 1 FROM SRO_VT_SHARD.ItemChest.Purchase WITH(UPDLOCK,HOLDLOCK) WHERE UserJID>0)
    OR EXISTS(SELECT 1 FROM SRO_VT_SHARD.ItemChest.RollClaim WITH(UPDLOCK,HOLDLOCK) WHERE JID>0)
    OR EXISTS(SELECT 1 FROM dbo.SR_CharNames WITH(UPDLOCK,HOLDLOCK) WHERE UserJID>0)
    OR EXISTS(SELECT 1 FROM dbo._OldBlockedUser WITH(UPDLOCK,HOLDLOCK) WHERE UserJID>0)
    THROW 56405,''Account references still exist. No changes.'',1;';
EXEC sys.sp_executesql @check;
-- SHARD END
BEGIN TRY
DECLARE @previousAbort int=@@OPTIONS & 16384;
SET XACT_ABORT ON;
IF @suite=0
BEGIN
DECLARE @folder nvarchar(2048)=CONVERT(nvarchar(2048),SERVERPROPERTY('InstanceDefaultBackupPath'));
IF NULLIF(@folder,N'') IS NULL THROW 56406,'No SQL backup path.',1;
DECLARE @backup nvarchar(2200)=@folder+CASE WHEN RIGHT(@folder,1)=N'\' THEN N'' ELSE N'\' END
 +N'OldSro_SRO_VT_ACCOUNT_'+CONVERT(nvarchar(36),NEWID())+N'.bak';
PRINT @backup;
BACKUP DATABASE [SRO_VT_ACCOUNT] TO DISK=@backup WITH COPY_ONLY,CHECKSUM,NOINIT,STOP_ON_ERROR;
RESTORE VERIFYONLY FROM DISK=@backup WITH CHECKSUM,STOP_ON_ERROR;
END;
DECLARE @seq int=1,@tab sysname,@sql nvarchar(max),@affected bigint;
 BEGIN TRAN;
 EXEC sys.sp_executesql @check;
 WHILE @seq<=19
 BEGIN
  SELECT @tab=tab FROM @targets WHERE seq=@seq;
  SET @sql=N'DELETE FROM dbo.'+QUOTENAME(@tab)+N' WITH (TABLOCKX); SET @n=ROWCOUNT_BIG();';
  EXEC sys.sp_executesql @sql,N'@n bigint OUTPUT',@n=@affected OUTPUT;
  UPDATE @targets SET affected=@affected WHERE seq=@seq;
  SET @seq+=1;
 END;
 SET @seq=1;
 WHILE @seq<=19
 BEGIN
  SELECT @tab=tab FROM @targets WHERE seq=@seq;
  SET @sql=N'IF EXISTS(SELECT 1 FROM dbo.'+QUOTENAME(@tab)+N') THROW 56407,''Unexpected remaining rows.'',1;';
  EXEC sys.sp_executesql @sql;
  SET @seq+=1;
 END;
 COMMIT TRAN;
 IF @previousAbort=0 SET XACT_ABORT OFF;
 IF @suite=0 SELECT tab,affected FROM @targets ORDER BY seq;
END TRY
BEGIN CATCH
 IF XACT_STATE()<>0 ROLLBACK TRAN;
 IF @previousAbort=0 SET XACT_ABORT OFF;
 THROW;
END CATCH;

-- SQL Server 2022. sqlcmd -b -v Mode=Check, Apply, Probe or Restore
USE SRO_VT_SHARD;
SET XACT_ABORT ON;
SET NOCOUNT ON;
SET LOCK_TIMEOUT 4000;
SET QUOTED_IDENTIFIER ON;
SET ANSI_NULLS ON;
DECLARE @mode int=CASE '$(Mode)' WHEN 'Check' THEN 0 WHEN 'Apply' THEN 1 WHEN 'Restore' THEN 2 WHEN 'Probe' THEN 3 END;
IF @mode IS NULL OR @@TRANCOUNT<>0 THROW 54010,'Invalid mode or transaction',1;
DECLARE @fk TABLE(id int PRIMARY KEY,tab sysname,cn sysname,col sysname,pt sysname,pc sysname);
INSERT @fk VALUES
(153767605,'_GuildChest','FK__GuildChest_Guild','GuildID','_Guild','ID'),
(1400444113,'_CharTrijob','FK__CharTrijob__Char','CharID','_Char','CharID'),
(1771465685,'_SiegeFortressRequest','FK__SiegeFortressRequest__Guild','GuildID','_Guild','ID'),
(1923746156,'_TrainingCampMember','FK__TrainingCampMember__TrainingCamp','CampID','_TrainingCamp','ID'),
(1939746213,'_TrainingCampMember','FK__TrainingCampMember__Char','CharID','_Char','CharID'),
(1987746384,'_TrainingCampSubMentorHonorPoint','FK__TrainingCampSubMentorHonorPoint__Char','CharID','_Char','CharID');
DECLARE @done bit=0;
DECLARE @ix sysname='IX__RefRewardPolicyToSellPackageItem',@t int=OBJECT_ID('dbo._RefRewardPolicyToSellPackageItem','U'),
 @pk sysname='PK__RefRewardPolicyToSellPackageItem',@phase int=CASE WHEN @mode<2 THEN 0 ELSE 1 END,
 @tab sysname,@cn sysname,@cmd nvarchar(max),@iid int;
IF @t IS NULL OR IS_SRVROLEMEMBER('sysadmin')<>1 THROW 54011,'Review access',1;
IF EXISTS(SELECT 1 FROM sys.databases WHERE state<>0 OR HAS_DBACCESS(name)<>1) THROW 54012,'Incomplete catalog access',1;
DECLARE @scan nvarchar(max)=N'';
SELECT @scan=@scan+N'USE '+QUOTENAME(name)+N';
IF EXISTS(SELECT 1 FROM sys.sql_modules WHERE definition IS NULL OR CHARINDEX(N''IX__RefRewardPolicyToSellPackageItem'',definition COLLATE Latin1_General_CI_AS)>0)
 OR EXISTS(SELECT 1 FROM sys.sql_expression_dependencies WHERE referenced_entity_name COLLATE Latin1_General_CI_AS=N''IX__RefRewardPolicyToSellPackageItem'')
 THROW 54013,''Dependency or unreadable definition'',1;
' FROM sys.databases WHERE database_id<>2;
EXEC sys.sp_executesql @scan;
IF EXISTS(SELECT 1 FROM msdb.dbo.sysjobsteps WHERE CHARINDEX(@ix,command COLLATE DATABASE_DEFAULT)>0)
 OR EXISTS(SELECT 1 FROM sys.plan_guides) OR EXISTS(SELECT 1 FROM sys.query_store_plan WHERE is_forced_plan=1)
 THROW 54014,'Review SQL Agent and plans',1;
BEGIN TRY
 BEGIN TRAN;
 WHILE 1=1
 BEGIN
  IF (SELECT COUNT(*) FROM @fk x JOIN sys.foreign_keys f ON f.object_id=x.id AND f.name=x.cn
   JOIN sys.foreign_key_columns c ON c.constraint_object_id=f.object_id
   WHERE f.parent_object_id=OBJECT_ID('dbo.'+x.tab) AND f.referenced_object_id=OBJECT_ID('dbo.'+x.pt)
   AND COL_NAME(f.parent_object_id,c.parent_column_id)=x.col AND COL_NAME(f.referenced_object_id,c.referenced_column_id)=x.pc
   AND f.is_disabled=0 AND f.is_not_trusted=1-@phase AND f.delete_referential_action=0 AND f.update_referential_action=0
   AND f.is_not_for_replication=0 AND NOT EXISTS(SELECT 1 FROM sys.foreign_key_columns v WHERE v.constraint_object_id=x.id AND v.constraint_column_id>1))<>6
    THROW 54015,'Unexpected foreign key state',1;
  SET @iid=NULL;
  SELECT @iid=i.index_id FROM sys.indexes i JOIN sys.stats s ON s.object_id=@t AND s.stats_id=i.index_id
   WHERE i.object_id=@t AND i.name=@ix AND i.type=2 AND i.is_unique_constraint=1-@phase AND i.is_unique=1-@phase
   AND i.is_disabled=0 AND i.is_hypothetical=0 AND i.has_filter=0 AND i.data_space_id=1 AND i.fill_factor=90
   AND i.is_padded=0 AND i.ignore_dup_key=0 AND i.allow_row_locks=1 AND i.allow_page_locks=1 AND s.no_recompute=0
   AND i.optimize_for_sequential_key=0 AND i.suppress_dup_key_messages=0
   AND NOT EXISTS(SELECT 1 FROM sys.partitions WHERE object_id=@t AND index_id=i.index_id AND data_compression<>0);
  IF @iid IS NULL OR NOT EXISTS(SELECT 1 FROM sys.indexes WHERE object_id=@t AND index_id=1 AND is_primary_key=1 AND name=@pk AND is_disabled=0)
   OR (SELECT COUNT(*) FROM sys.index_columns WHERE object_id=@t AND index_id IN (1,@iid))<>6
   OR (SELECT COUNT(*) FROM sys.index_columns WHERE object_id=@t AND index_id IN (1,@iid) AND is_descending_key=0 AND key_ordinal BETWEEN 1 AND 3 AND
     COL_NAME(@t,column_id)=CASE (key_ordinal+CASE WHEN index_id=1 THEN 0 ELSE 2 END)%3 WHEN 1 THEN 'RefPackageItemCodeName' WHEN 2 THEN 'FourCC' ELSE 'Country' END)<>6
   OR EXISTS(SELECT 1 FROM sys.foreign_keys WHERE referenced_object_id=@t AND key_index_id=@iid)
   OR EXISTS(SELECT 1 FROM sys.fulltext_indexes WHERE object_id=@t AND unique_index_id=@iid)
   OR EXISTS(SELECT 1 FROM sys.extended_properties WHERE major_id IN (@t,OBJECT_ID('dbo.'+@ix)))
   OR EXISTS(SELECT 1 FROM sys.tables WHERE object_id=@t AND (is_replicated=1 OR is_merge_published=1))
    THROW 54016,'Unexpected key definition or dependency',1;
  IF (@mode IN (0,2,3) AND @phase=0 AND @done=1) OR (@mode=1 AND @phase=1) BREAK;
  IF @phase=0
  BEGIN
   ALTER TABLE dbo._RefRewardPolicyToSellPackageItem DROP CONSTRAINT IX__RefRewardPolicyToSellPackageItem;
   CREATE NONCLUSTERED INDEX IX__RefRewardPolicyToSellPackageItem ON dbo._RefRewardPolicyToSellPackageItem
    (Country ASC,RefPackageItemCodeName ASC,FourCC ASC) WITH (FILLFACTOR=90,PAD_INDEX=OFF,STATISTICS_NORECOMPUTE=OFF,ALLOW_ROW_LOCKS=ON,ALLOW_PAGE_LOCKS=ON,DATA_COMPRESSION=NONE) ON [PRIMARY];
  END
  ELSE
  BEGIN
   DROP INDEX IX__RefRewardPolicyToSellPackageItem ON dbo._RefRewardPolicyToSellPackageItem;
   ALTER TABLE dbo._RefRewardPolicyToSellPackageItem ADD CONSTRAINT IX__RefRewardPolicyToSellPackageItem UNIQUE NONCLUSTERED
    (Country ASC,RefPackageItemCodeName ASC,FourCC ASC) WITH (FILLFACTOR=90,PAD_INDEX=OFF,IGNORE_DUP_KEY=OFF,STATISTICS_NORECOMPUTE=OFF,ALLOW_ROW_LOCKS=ON,ALLOW_PAGE_LOCKS=ON,DATA_COMPRESSION=NONE) ON [PRIMARY];
  END;
  DECLARE targets CURSOR LOCAL FAST_FORWARD FOR SELECT tab,cn FROM @fk ORDER BY id;
  OPEN targets;
  FETCH NEXT FROM targets INTO @tab,@cn;
  WHILE @@FETCH_STATUS=0
  BEGIN
   SET @cmd=N'ALTER TABLE dbo.'+QUOTENAME(@tab);
   IF @phase=0 SET @cmd=@cmd+N' WITH CHECK CHECK CONSTRAINT '+QUOTENAME(@cn);
   ELSE SET @cmd=@cmd+N' NOCHECK CONSTRAINT '+QUOTENAME(@cn)+N'; ALTER TABLE dbo.'+QUOTENAME(@tab)+N' WITH NOCHECK CHECK CONSTRAINT '+QUOTENAME(@cn);
   EXEC sys.sp_executesql @cmd;
   FETCH NEXT FROM targets INTO @tab,@cn;
  END;
  CLOSE targets;
  DEALLOCATE targets;
  SET @phase=1-@phase;
  SET @done=1;
 END;
 IF @mode IN (0,3) ROLLBACK TRAN;
 ELSE COMMIT TRAN;
 PRINT '$(Mode) OK';
END TRY
BEGIN CATCH
 IF XACT_STATE()<>0 ROLLBACK TRAN;
 THROW;
END CATCH;

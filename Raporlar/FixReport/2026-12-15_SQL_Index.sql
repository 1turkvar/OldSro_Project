-- Run from repository root using sqlcmd -b -v Mode=Check | Apply | Restore
USE master;
SET NOCOUNT ON;
SET XACT_ABORT ON;
SET QUOTED_IDENTIFIER ON;
SET ANSI_NULLS ON;
SET LOCK_TIMEOUT 3000;
DECLARE @mode int=CASE '$(Mode)' WHEN 'Check' THEN 0 WHEN 'Apply' THEN 1 WHEN 'Restore' THEN 2 END;
IF @mode IS NULL OR @@TRANCOUNT<>0 THROW 52002,'Invalid mode or transaction',1;
IF @mode<>2
BEGIN
 IF IS_SRVROLEMEMBER('sysadmin')<>1 OR EXISTS(SELECT 1 FROM sys.databases WHERE state<>0 OR HAS_DBACCESS(name)<>1) THROW 52003,'Incomplete visibility',1;
:r FixReport/2026-12-15_SQL_Index_Bagimlilik.sql
END;
DECLARE @targets TABLE (n int PRIMARY KEY,db sysname,tbl sysname,oid int,idx sysname,col sysname,keeper sysname,secondKey sysname NULL);
INSERT @targets VALUES
 (1,'SRO_VT_ACCOUNT','_OldBlockedUser',2089058478,'IX__BlockedUser','UserJID','PK__BlockedUser',NULL),
 (2,'SRO_VT_SHARD','_AssociationReputation',993959163,'IX__AssociationReputation_AssociationCodeName','AssociationCodeName','PK__AssociationReputation','AssociationTypeName'),
 (3,'SRO_VT_SHARD','_OpenMarket',1014151254,'IX__OpenMarket_RefItemID','JID','IX__OpenMarket_JID_STATUS','Status');
DECLARE @n int=1,@db sysname,@tbl sysname,@oid int,@idx sysname,@col sysname,@keep sysname,@second sysname,@sql nvarchar(max);
BEGIN TRY
 BEGIN TRAN;
 WHILE @n<=3
 BEGIN
  SELECT @db=db,@tbl=tbl,@oid=oid,@idx=idx,@col=col,@keep=keeper,@second=secondKey FROM @targets WHERE n=@n;
  SET @sql=N'USE '+QUOTENAME(@db)+N';
  DECLARE @table nvarchar(300)=N''dbo.''+QUOTENAME(@tbl),@id int,@ddl nvarchar(max);
  IF ISNULL(OBJECT_ID(@table,N''U''),-1)<>@oid THROW 52004,''Table changed'',1;
  IF @mode<>2
  BEGIN
   IF NOT EXISTS(SELECT 1 FROM sys.indexes k WHERE k.object_id=@oid AND k.name=@keep AND k.is_disabled=0 AND k.is_hypothetical=0
     AND k.type IN (1,2) AND k.has_filter=0 AND INDEX_COL(@table,k.index_id,1)=@col
     AND (@second IS NULL OR INDEX_COL(@table,k.index_id,2)=@second)
     AND NOT EXISTS(SELECT 1 FROM sys.index_columns c WHERE c.object_id=@oid AND c.index_id=k.index_id AND c.is_descending_key=1))
    THROW 52005,''Covering index missing'',1;
   IF EXISTS(SELECT 1 FROM sys.plan_guides) OR EXISTS(SELECT 1 FROM sys.query_store_plan WHERE is_forced_plan=1)
    THROW 52006,''Review forced plans'',1;
  END;
  IF @mode=2 AND EXISTS(SELECT 1 FROM sys.indexes WHERE object_id=@oid AND name=@idx)
    THROW 52007,''Name already in use'',1;
  DECLARE @pass int=CASE WHEN @mode=2 THEN 1 ELSE 0 END;
  WHILE @pass<=1
  BEGIN
   IF @pass=1
   BEGIN
    SET @ddl=N''CREATE NONCLUSTERED INDEX ''+QUOTENAME(@idx)+N'' ON ''+@table+N'' (''+QUOTENAME(@col)+N'' ASC)
      WITH (FILLFACTOR=90,PAD_INDEX=OFF,STATISTICS_NORECOMPUTE=OFF,ALLOW_ROW_LOCKS=ON,ALLOW_PAGE_LOCKS=ON,DATA_COMPRESSION=NONE) ON [PRIMARY]'';
    EXEC sys.sp_executesql @ddl;
   END;
   SET @id=NULL;
   SELECT @id=i.index_id FROM sys.indexes i JOIN sys.stats s ON s.object_id=i.object_id AND s.stats_id=i.index_id
   WHERE i.object_id=@oid AND i.name=@idx AND i.type=2 AND i.is_unique=0 AND i.is_primary_key=0 AND i.is_unique_constraint=0
    AND i.is_disabled=0 AND i.is_hypothetical=0 AND i.has_filter=0 AND i.fill_factor=90 AND i.is_padded=0 AND i.allow_page_locks=1
    AND i.allow_row_locks=1 AND s.no_recompute=0 AND i.data_space_id=1 AND i.optimize_for_sequential_key=0 AND i.auto_created=0
    AND (SELECT COUNT(*) FROM sys.index_columns WHERE object_id=@oid AND index_id=i.index_id)=1
    AND EXISTS(SELECT 1 FROM sys.index_columns WHERE object_id=@oid AND index_id=i.index_id AND key_ordinal=1 AND is_descending_key=0 AND COL_NAME(@oid,column_id)=@col)
    AND NOT EXISTS(SELECT 1 FROM sys.partitions WHERE object_id=@oid AND index_id=i.index_id AND data_compression<>0);
   IF @id IS NULL THROW 52008,''Index definition mismatch'',1;
   IF @pass=0
   BEGIN
    IF @id<>2 OR EXISTS(SELECT 1 FROM sys.foreign_keys WHERE referenced_object_id=@oid AND key_index_id=@id)
     OR EXISTS(SELECT 1 FROM sys.extended_properties WHERE class=7 AND major_id=@oid AND minor_id=@id)
     OR EXISTS(SELECT 1 FROM sys.fulltext_indexes WHERE object_id=@oid AND unique_index_id=@id)
     OR EXISTS(SELECT 1 FROM sys.dm_db_index_usage_stats WHERE database_id=DB_ID() AND object_id=@oid AND index_id=@id AND user_seeks+user_scans+user_lookups>0)
     THROW 52009,''Dependency or usage changed'',1;
    SET @ddl=N''DROP INDEX ''+QUOTENAME(@idx)+N'' ON ''+@table;
    EXEC sys.sp_executesql @ddl;
    IF EXISTS(SELECT 1 FROM sys.indexes WHERE object_id=@oid AND name=@idx) THROW 52010,''Drop failed'',1;
    IF @mode=1 BREAK;
   END;
   SET @pass+=1;
  END;';
  PRINT @db+'.dbo.'+@tbl+' '+@idx;
  DECLARE @runner nvarchar(300)=QUOTENAME(@db)+N'.sys.sp_executesql';
  EXEC @runner @sql,N'@mode int,@oid int,@tbl sysname,@idx sysname,@col sysname,@keep sysname,@second sysname',@mode,@oid,@tbl,@idx,@col,@keep,@second;
  SET @n+=1;
 END;
 IF @mode=0 ROLLBACK TRAN;
 ELSE COMMIT TRAN;
 PRINT '$(Mode) OK';
END TRY
BEGIN CATCH
 IF XACT_STATE()<>0 ROLLBACK TRAN;
 THROW;
END CATCH;

SET NOCOUNT ON;
SET QUOTED_IDENTIFIER ON;
SET ANSI_NULLS ON;
SET LOCK_TIMEOUT 5000;
CREATE TABLE #audit(db sysname,oid int,tab nvarchar(520),obj sysname,kind varchar(3),cols nvarchar(max),target nvarchar(520),dest nvarchar(max),del varchar(60),upd varchar(60),nfr bit,expr nvarchar(max),disabled bit,untrusted bit,refIndex sysname NULL,inbound int,cmd nvarchar(max),violations bigint);
DECLARE @audit nvarchar(max)=N'INSERT #audit
SELECT DB_NAME(),o.object_id,QUOTENAME(SCHEMA_NAME(t.schema_id))+''.''+QUOTENAME(t.name),o.name,RTRIM(o.type),
 CASE WHEN f.object_id IS NOT NULL THEN fk.src WHEN k.object_id IS NOT NULL THEN ik.cols WHEN d.object_id IS NOT NULL THEN QUOTENAME(COL_NAME(t.object_id,d.parent_column_id)) END,
 QUOTENAME(OBJECT_SCHEMA_NAME(f.referenced_object_id))+''.''+QUOTENAME(OBJECT_NAME(f.referenced_object_id)),fk.dst,
 f.delete_referential_action_desc,f.update_referential_action_desc,COALESCE(f.is_not_for_replication,c.is_not_for_replication),
 COALESCE(c.definition,d.definition),COALESCE(f.is_disabled,c.is_disabled,i.is_disabled),COALESCE(f.is_not_trusted,c.is_not_trusted),
 CASE WHEN f.object_id IS NOT NULL THEN (SELECT name FROM sys.indexes ri WHERE ri.object_id=f.referenced_object_id AND ri.index_id=f.key_index_id) END,
 CASE WHEN k.object_id IS NOT NULL THEN (SELECT COUNT(*) FROM sys.foreign_keys r WHERE r.referenced_object_id=t.object_id AND r.key_index_id=i.index_id) END,
 CASE WHEN f.object_id IS NOT NULL THEN N''SELECT @v=COUNT_BIG(*) FROM ''+src.tab+'' s WHERE ''+fk.nn+'' AND NOT EXISTS(SELECT 1 FROM ''+QUOTENAME(OBJECT_SCHEMA_NAME(f.referenced_object_id))+''.''+QUOTENAME(OBJECT_NAME(f.referenced_object_id))+'' p WHERE ''+fk.eqn+'')''
 WHEN k.object_id IS NOT NULL THEN N''SELECT @v=COUNT_BIG(*) FROM (SELECT ''+ik.cols+'' FROM ''+src.tab+'' GROUP BY ''+ik.cols+'' HAVING COUNT_BIG(*)>1) g''
 WHEN c.object_id IS NOT NULL THEN N''SELECT @v=COUNT_BIG(*) FROM ''+src.tab+'' WHERE NOT (''+c.definition+'')''
 ELSE NULL END,NULL
FROM sys.objects o JOIN sys.tables t ON t.object_id=o.parent_object_id
CROSS APPLY (SELECT QUOTENAME(SCHEMA_NAME(t.schema_id))+''.''+QUOTENAME(t.name) tab) src
LEFT JOIN sys.foreign_keys f ON f.object_id=o.object_id
LEFT JOIN sys.check_constraints c ON c.object_id=o.object_id
LEFT JOIN sys.default_constraints d ON d.object_id=o.object_id
LEFT JOIN sys.key_constraints k ON k.object_id=o.object_id
LEFT JOIN sys.indexes i ON i.object_id=t.object_id AND i.index_id=k.unique_index_id
OUTER APPLY (SELECT STUFF((SELECT '',''+QUOTENAME(COL_NAME(ic.object_id,ic.column_id)) FROM sys.index_columns ic
 WHERE ic.object_id=i.object_id AND ic.index_id=i.index_id AND ic.key_ordinal>0 ORDER BY ic.key_ordinal FOR XML PATH(''''),TYPE).value(''.'',''nvarchar(max)''),1,1,'''') cols) ik
OUTER APPLY (SELECT
 STUFF((SELECT '',''+a FROM sys.foreign_key_columns z CROSS APPLY (SELECT QUOTENAME(COL_NAME(z.parent_object_id,z.parent_column_id)) a,QUOTENAME(COL_NAME(z.referenced_object_id,z.referenced_column_id)) b) names WHERE z.constraint_object_id=f.object_id ORDER BY z.constraint_column_id FOR XML PATH(''''),TYPE).value(''.'',''nvarchar(max)''),1,1,'''') src,
 STUFF((SELECT '',''+b FROM sys.foreign_key_columns z CROSS APPLY (SELECT QUOTENAME(COL_NAME(z.parent_object_id,z.parent_column_id)) a,QUOTENAME(COL_NAME(z.referenced_object_id,z.referenced_column_id)) b) names WHERE z.constraint_object_id=f.object_id ORDER BY z.constraint_column_id FOR XML PATH(''''),TYPE).value(''.'',''nvarchar(max)''),1,1,'''') dst,
 STUFF((SELECT '' AND ''+''s.''+a+'' IS NOT NULL'' FROM sys.foreign_key_columns z CROSS APPLY (SELECT QUOTENAME(COL_NAME(z.parent_object_id,z.parent_column_id)) a,QUOTENAME(COL_NAME(z.referenced_object_id,z.referenced_column_id)) b) names WHERE z.constraint_object_id=f.object_id ORDER BY z.constraint_column_id FOR XML PATH(''''),TYPE).value(''.'',''nvarchar(max)''),1,5,'''') nn,
 STUFF((SELECT '' AND ''+''p.''+b+''=s.''+a FROM sys.foreign_key_columns z CROSS APPLY (SELECT QUOTENAME(COL_NAME(z.parent_object_id,z.parent_column_id)) a,QUOTENAME(COL_NAME(z.referenced_object_id,z.referenced_column_id)) b) names WHERE z.constraint_object_id=f.object_id ORDER BY z.constraint_column_id FOR XML PATH(''''),TYPE).value(''.'',''nvarchar(max)''),1,5,'''') eqn
) fk
WHERE o.is_ms_shipped=0 AND o.type IN (''F'',''C'',''PK'',''UQ'',''D'');
INSERT #audit
SELECT DB_NAME(),-i.index_id,QUOTENAME(SCHEMA_NAME(t.schema_id))+''.''+QUOTENAME(t.name),i.name,''UX'',x.cols,NULL,NULL,NULL,NULL,NULL,i.filter_definition,i.is_disabled,NULL,NULL,NULL,
 N''SELECT @v=COUNT_BIG(*) FROM (SELECT ''+x.cols+'' FROM ''+QUOTENAME(SCHEMA_NAME(t.schema_id))+''.''+QUOTENAME(t.name)+ISNULL('' WHERE ''+i.filter_definition,'''')+'' GROUP BY ''+x.cols+'' HAVING COUNT_BIG(*)>1) g'',NULL
FROM sys.indexes i JOIN sys.tables t ON t.object_id=i.object_id
CROSS APPLY (SELECT STUFF((SELECT '',''+QUOTENAME(COL_NAME(ic.object_id,ic.column_id)) FROM sys.index_columns ic WHERE ic.object_id=i.object_id AND ic.index_id=i.index_id AND ic.key_ordinal>0 ORDER BY ic.key_ordinal FOR XML PATH(''''),TYPE).value(''.'',''nvarchar(max)''),1,1,'''') cols)x
WHERE t.is_ms_shipped=0 AND i.is_unique=1 AND i.is_primary_key=0 AND i.is_unique_constraint=0 AND i.is_hypothetical=0;
DECLARE @cmd nvarchar(max),@v bigint,@id int,@tab nvarchar(520);
DECLARE tests CURSOR LOCAL FAST_FORWARD FOR SELECT oid,tab,cmd FROM #audit WHERE db COLLATE DATABASE_DEFAULT=DB_NAME() AND kind<>''D'';
OPEN tests;
FETCH NEXT FROM tests INTO @id,@tab,@cmd;
WHILE @@FETCH_STATUS=0
BEGIN
 SET @v=NULL;
 EXEC sys.sp_executesql @cmd,N''@v bigint OUTPUT'',@v OUTPUT;
 IF @v IS NULL THROW 54001,''Incomplete constraint test'',1;
 UPDATE #audit SET violations=@v WHERE db COLLATE DATABASE_DEFAULT=DB_NAME() AND oid=@id AND tab COLLATE DATABASE_DEFAULT=@tab;
 FETCH NEXT FROM tests INTO @id,@tab,@cmd;
END;
CLOSE tests;
DEALLOCATE tests;';
EXEC SRO_VT_SHARD.sys.sp_executesql @audit;
EXEC SRO_VT_ACCOUNT.sys.sp_executesql @audit;
EXEC SRO_VT_LOG.sys.sp_executesql @audit;
SELECT db,oid,tab,obj,kind,cols,target,dest,del,upd,nfr,expr,disabled,untrusted,refIndex,inbound,violations FROM #audit ORDER BY db,tab,kind,obj;

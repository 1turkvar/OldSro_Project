SET NOCOUNT ON; SET QUOTED_IDENTIFIER ON;
use SRO_VT_SHARD;
SELECT DB_NAME() db,SCHEMA_NAME(t.schema_id) sch,t.name tbl,i.object_id oid,i.index_id ix,i.name idx,i.type_desc kind,i.is_primary_key pk,i.is_unique_constraint uq,i.is_unique uniq,i.is_disabled disabled,i.is_hypothetical hyp,i.filter_definition predicate,
 STUFF((SELECT ','+QUOTENAME(COL_NAME(c.object_id,c.column_id))+CASE WHEN c.is_descending_key=1 THEN ' DESC' ELSE ' ASC' END FROM sys.index_columns c WHERE c.object_id=i.object_id AND c.index_id=i.index_id AND c.key_ordinal>0 ORDER BY c.key_ordinal FOR XML PATH(''),TYPE).value('.','nvarchar(max)'),1,1,'') keyspec,
 STUFF((SELECT ','+QUOTENAME(COL_NAME(c.object_id,c.column_id)) FROM sys.index_columns c WHERE c.object_id=i.object_id AND c.index_id=i.index_id AND c.is_included_column=1 ORDER BY c.column_id FOR XML PATH(''),TYPE).value('.','nvarchar(max)'),1,1,'') inc,
 (SELECT COUNT(*) FROM sys.foreign_keys WHERE referenced_object_id=i.object_id AND key_index_id=i.index_id) fk,
 (SELECT COUNT(*) FROM sys.foreign_key_columns f JOIN sys.index_columns c ON c.object_id=f.parent_object_id AND c.column_id=f.parent_column_id WHERE c.object_id=i.object_id AND c.index_id=i.index_id AND c.key_ordinal=1) childFK,
 d.name spaceName,i.fill_factor ff,i.is_padded pad,i.ignore_dup_key ign,i.allow_row_locks rl,i.allow_page_locks pl,s.no_recompute nr,p.compression,p.rows,p.kb,u.user_seeks seeks,u.user_scans scans,u.user_lookups lookups,u.user_updates writes,u.system_seeks+u.system_scans+u.system_lookups sysreads
 FROM sys.tables t JOIN sys.indexes i ON t.object_id=i.object_id JOIN sys.stats s ON s.object_id=i.object_id AND s.stats_id=i.index_id
 LEFT JOIN sys.data_spaces d ON d.data_space_id=i.data_space_id
 OUTER APPLY (SELECT SUM(z.row_count) [rows],SUM(z.reserved_page_count)*8 kb,MAX(y.data_compression_desc) compression FROM sys.dm_db_partition_stats z JOIN sys.partitions y ON z.partition_id=y.partition_id WHERE z.object_id=i.object_id AND z.index_id=i.index_id) p
 LEFT JOIN sys.dm_db_index_usage_stats u ON u.database_id=DB_ID() AND u.object_id=i.object_id AND u.index_id=i.index_id
 WHERE t.is_ms_shipped=0 AND i.index_id>0 ORDER BY sch,tbl,ix;
; use SRO_VT_LOG;
SELECT DB_NAME() db,SCHEMA_NAME(t.schema_id) sch,t.name tbl,i.object_id oid,i.index_id ix,i.name idx,i.type_desc kind,i.is_primary_key pk,i.is_unique_constraint uq,i.is_unique uniq,i.is_disabled disabled,i.is_hypothetical hyp,i.filter_definition predicate,
 STUFF((SELECT ','+QUOTENAME(COL_NAME(c.object_id,c.column_id))+CASE WHEN c.is_descending_key=1 THEN ' DESC' ELSE ' ASC' END FROM sys.index_columns c WHERE c.object_id=i.object_id AND c.index_id=i.index_id AND c.key_ordinal>0 ORDER BY c.key_ordinal FOR XML PATH(''),TYPE).value('.','nvarchar(max)'),1,1,'') keyspec,
 STUFF((SELECT ','+QUOTENAME(COL_NAME(c.object_id,c.column_id)) FROM sys.index_columns c WHERE c.object_id=i.object_id AND c.index_id=i.index_id AND c.is_included_column=1 ORDER BY c.column_id FOR XML PATH(''),TYPE).value('.','nvarchar(max)'),1,1,'') inc,
 (SELECT COUNT(*) FROM sys.foreign_keys WHERE referenced_object_id=i.object_id AND key_index_id=i.index_id) fk,
 (SELECT COUNT(*) FROM sys.foreign_key_columns f JOIN sys.index_columns c ON c.object_id=f.parent_object_id AND c.column_id=f.parent_column_id WHERE c.object_id=i.object_id AND c.index_id=i.index_id AND c.key_ordinal=1) childFK,
 d.name spaceName,i.fill_factor ff,i.is_padded pad,i.ignore_dup_key ign,i.allow_row_locks rl,i.allow_page_locks pl,s.no_recompute nr,p.compression,p.rows,p.kb,u.user_seeks seeks,u.user_scans scans,u.user_lookups lookups,u.user_updates writes,u.system_seeks+u.system_scans+u.system_lookups sysreads
 FROM sys.tables t JOIN sys.indexes i ON t.object_id=i.object_id JOIN sys.stats s ON s.object_id=i.object_id AND s.stats_id=i.index_id
 LEFT JOIN sys.data_spaces d ON d.data_space_id=i.data_space_id
 OUTER APPLY (SELECT SUM(z.row_count) [rows],SUM(z.reserved_page_count)*8 kb,MAX(y.data_compression_desc) compression FROM sys.dm_db_partition_stats z JOIN sys.partitions y ON z.partition_id=y.partition_id WHERE z.object_id=i.object_id AND z.index_id=i.index_id) p
 LEFT JOIN sys.dm_db_index_usage_stats u ON u.database_id=DB_ID() AND u.object_id=i.object_id AND u.index_id=i.index_id
 WHERE t.is_ms_shipped=0 AND i.index_id>0 ORDER BY sch,tbl,ix;
; use SRO_VT_ACCOUNT;
SELECT DB_NAME() db,SCHEMA_NAME(t.schema_id) sch,t.name tbl,i.object_id oid,i.index_id ix,i.name idx,i.type_desc kind,i.is_primary_key pk,i.is_unique_constraint uq,i.is_unique uniq,i.is_disabled disabled,i.is_hypothetical hyp,i.filter_definition predicate,
 STUFF((SELECT ','+QUOTENAME(COL_NAME(c.object_id,c.column_id))+CASE WHEN c.is_descending_key=1 THEN ' DESC' ELSE ' ASC' END FROM sys.index_columns c WHERE c.object_id=i.object_id AND c.index_id=i.index_id AND c.key_ordinal>0 ORDER BY c.key_ordinal FOR XML PATH(''),TYPE).value('.','nvarchar(max)'),1,1,'') keyspec,
 STUFF((SELECT ','+QUOTENAME(COL_NAME(c.object_id,c.column_id)) FROM sys.index_columns c WHERE c.object_id=i.object_id AND c.index_id=i.index_id AND c.is_included_column=1 ORDER BY c.column_id FOR XML PATH(''),TYPE).value('.','nvarchar(max)'),1,1,'') inc,
 (SELECT COUNT(*) FROM sys.foreign_keys WHERE referenced_object_id=i.object_id AND key_index_id=i.index_id) fk,
 (SELECT COUNT(*) FROM sys.foreign_key_columns f JOIN sys.index_columns c ON c.object_id=f.parent_object_id AND c.column_id=f.parent_column_id WHERE c.object_id=i.object_id AND c.index_id=i.index_id AND c.key_ordinal=1) childFK,
 d.name spaceName,i.fill_factor ff,i.is_padded pad,i.ignore_dup_key ign,i.allow_row_locks rl,i.allow_page_locks pl,s.no_recompute nr,p.compression,p.rows,p.kb,u.user_seeks seeks,u.user_scans scans,u.user_lookups lookups,u.user_updates writes,u.system_seeks+u.system_scans+u.system_lookups sysreads
 FROM sys.tables t JOIN sys.indexes i ON t.object_id=i.object_id JOIN sys.stats s ON s.object_id=i.object_id AND s.stats_id=i.index_id
 LEFT JOIN sys.data_spaces d ON d.data_space_id=i.data_space_id
 OUTER APPLY (SELECT SUM(z.row_count) [rows],SUM(z.reserved_page_count)*8 kb,MAX(y.data_compression_desc) compression FROM sys.dm_db_partition_stats z JOIN sys.partitions y ON z.partition_id=y.partition_id WHERE z.object_id=i.object_id AND z.index_id=i.index_id) p
 LEFT JOIN sys.dm_db_index_usage_stats u ON u.database_id=DB_ID() AND u.object_id=i.object_id AND u.index_id=i.index_id
 WHERE t.is_ms_shipped=0 AND i.index_id>0 ORDER BY sch,tbl,ix;

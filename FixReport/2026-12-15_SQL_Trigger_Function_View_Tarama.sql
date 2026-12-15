SET NOCOUNT ON;
SET QUOTED_IDENTIFIER ON;
use SRO_VT_SHARD;
SELECT DB_NAME() db,o.object_id,o.type,SCHEMA_NAME(o.schema_id) sch,o.name,CONVERT(varchar(64),HASHBYTES('SHA2_256',m.definition),2) digest,m.uses_ansi_nulls,m.uses_quoted_identifier,ISNULL(r.is_disabled,0) disabled
FROM sys.objects o LEFT JOIN sys.sql_modules m ON m.object_id=o.object_id LEFT JOIN sys.triggers r ON r.object_id=o.object_id
WHERE o.is_ms_shipped=0 AND o.type IN ('V','FN','IF','TF','FS','FT','AF','TR','TA') ORDER BY o.object_id;
SELECT DB_NAME(),name,is_disabled FROM sys.triggers WHERE parent_class=0 AND is_ms_shipped=0;
use SRO_VT_LOG;
SELECT DB_NAME() db,o.object_id,o.type,SCHEMA_NAME(o.schema_id) sch,o.name,CONVERT(varchar(64),HASHBYTES('SHA2_256',m.definition),2) digest,m.uses_ansi_nulls,m.uses_quoted_identifier,ISNULL(r.is_disabled,0) disabled
FROM sys.objects o LEFT JOIN sys.sql_modules m ON m.object_id=o.object_id LEFT JOIN sys.triggers r ON r.object_id=o.object_id
WHERE o.is_ms_shipped=0 AND o.type IN ('V','FN','IF','TF','FS','FT','AF','TR','TA') ORDER BY o.object_id;
SELECT DB_NAME(),name,is_disabled FROM sys.triggers WHERE parent_class=0 AND is_ms_shipped=0;
use SRO_VT_ACCOUNT;
SELECT DB_NAME() db,o.object_id,o.type,SCHEMA_NAME(o.schema_id) sch,o.name,CONVERT(varchar(64),HASHBYTES('SHA2_256',m.definition),2) digest,m.uses_ansi_nulls,m.uses_quoted_identifier,ISNULL(r.is_disabled,0) disabled
FROM sys.objects o LEFT JOIN sys.sql_modules m ON m.object_id=o.object_id LEFT JOIN sys.triggers r ON r.object_id=o.object_id
WHERE o.is_ms_shipped=0 AND o.type IN ('V','FN','IF','TF','FS','FT','AF','TR','TA') ORDER BY o.object_id;
SELECT DB_NAME(),name,is_disabled FROM sys.triggers WHERE parent_class=0 AND is_ms_shipped=0;

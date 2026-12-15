SET NOCOUNT ON;
CREATE TABLE #src (db sysname,src nvarchar(512),body nvarchar(max));
DECLARE @q nvarchar(max)=N'';
SELECT @q=@q+N'USE '+QUOTENAME(name)+N';
INSERT #src SELECT DB_NAME(),OBJECT_NAME(object_id),definition FROM sys.sql_modules
UNION ALL SELECT DB_NAME(),name,query_text+ISNULL(hints,N'''') FROM sys.plan_guides;
' FROM sys.databases WHERE database_id<>2 AND state=0 AND HAS_DBACCESS(name)=1;
EXEC sys.sp_executesql @q;
INSERT #src SELECT 'msdb',step_name,command FROM msdb.dbo.sysjobsteps
UNION ALL SELECT 'server','trigger',definition FROM sys.server_sql_modules;
SELECT COUNT(*) catalogSources,COUNT(body) readable FROM #src;
INSERT #src SELECT 'cache','statement',t.text FROM sys.dm_exec_query_stats q CROSS APPLY sys.dm_exec_sql_text(q.sql_handle)t WHERE t.text NOT LIKE '%#src%';
UPDATE #src SET body=LOWER(REPLACE(REPLACE(REPLACE(REPLACE(REPLACE(REPLACE(REPLACE(body COLLATE Latin1_General_CI_AS,' ',''),CHAR(9),''),CHAR(10),''),CHAR(13),''),'[',''),']',''),'=',''));
SELECT DISTINCT db,src INTO #hits FROM #src WHERE CHARINDEX('ix__associationreputation_associationcodename',body COLLATE Latin1_General_CI_AS)>0
 OR CHARINDEX('ix__openmarket_refitemid',body COLLATE Latin1_General_CI_AS)>0 OR CHARINDEX('ix__blockeduser',body COLLATE Latin1_General_CI_AS)>0
 OR ((CHARINDEX('_openmarket',body COLLATE Latin1_General_CI_AS)>0 OR CHARINDEX('_associationreputation',body COLLATE Latin1_General_CI_AS)>0 OR CHARINDEX('_oldblockeduser',body COLLATE Latin1_General_CI_AS)>0)
 AND (CHARINDEX('index(',body)>0 OR CHARINDEX('index2',body)>0 OR CHARINDEX('forceseek',body)>0 OR CHARINDEX('forcESCAN',body)>0));
SELECT * FROM #hits;
IF EXISTS(SELECT 1 FROM #hits) OR EXISTS(SELECT 1 FROM #src WHERE body IS NULL AND db<>'cache')
 THROW 52001,'Unresolved index references or unreadable modules',1;
DROP TABLE #hits;
DROP TABLE #src;

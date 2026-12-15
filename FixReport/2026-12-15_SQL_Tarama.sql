SET NOCOUNT ON;
CREATE TABLE #a (db sysname, sch sysname, n sysname, r bigint, links int, fk int, tr int, ix int, perm int, uses bigint);
use SRO_VT_SHARD;
insert #a select db_name(),schema_name(t.schema_id),t.name,
 (select sum(rows) from sys.partitions where object_id=t.object_id and index_id<2),0,
 (select count(*) from sys.foreign_keys where t.object_id in (parent_object_id,referenced_object_id)),
 (select count(*) from sys.triggers where parent_id=t.object_id),
 (select count(*) from sys.indexes where object_id=t.object_id and index_id>0),
 (select count(*) from sys.database_permissions where class=1 and major_id=t.object_id),isnull((select sum(user_seeks+user_scans+user_lookups+user_updates) from sys.dm_db_index_usage_stats where database_id=db_id() and object_id=t.object_id),0) from sys.tables t where is_ms_shipped=0;
use SRO_VT_LOG;
insert #a select db_name(),schema_name(t.schema_id),t.name,
 (select sum(rows) from sys.partitions where object_id=t.object_id and index_id<2),0,
 (select count(*) from sys.foreign_keys where t.object_id in (parent_object_id,referenced_object_id)),
 (select count(*) from sys.triggers where parent_id=t.object_id),
 (select count(*) from sys.indexes where object_id=t.object_id and index_id>0),
 (select count(*) from sys.database_permissions where class=1 and major_id=t.object_id),isnull((select sum(user_seeks+user_scans+user_lookups+user_updates) from sys.dm_db_index_usage_stats where database_id=db_id() and object_id=t.object_id),0) from sys.tables t where is_ms_shipped=0;
use SRO_VT_ACCOUNT;
insert #a select db_name(),schema_name(t.schema_id),t.name,
 (select sum(rows) from sys.partitions where object_id=t.object_id and index_id<2),0,
 (select count(*) from sys.foreign_keys where t.object_id in (parent_object_id,referenced_object_id)),
 (select count(*) from sys.triggers where parent_id=t.object_id),
 (select count(*) from sys.indexes where object_id=t.object_id and index_id>0),
 (select count(*) from sys.database_permissions where class=1 and major_id=t.object_id),isnull((select sum(user_seeks+user_scans+user_lookups+user_updates) from sys.dm_db_index_usage_stats where database_id=db_id() and object_id=t.object_id),0) from sys.tables t where is_ms_shipped=0;
declare @s nvarchar(max)='';
select @s=@s+N'USE '+quotename(name)+N';
update a set links=links+(select count(*) from sys.sql_expression_dependencies d where isnull(d.referenced_database_name,db_name()) collate database_default=a.db collate database_default and d.referenced_entity_name collate database_default=a.n collate database_default) from #a a;
insert #m select db_name(),object_schema_name(object_id),object_name(object_id),definition from sys.sql_modules;
insert #m select db_name(),object_schema_name(object_id),name,base_object_name from sys.synonyms;
' from sys.databases where state=0 and database_id<>2 and has_dbaccess(name)=1;
create table #m (db sysname,sch sysname,n sysname,def nvarchar(max));
exec(@s);
insert #m select 'msdb','agent',job_name.name,step.command from msdb.dbo.sysjobsteps step join msdb.dbo.sysjobs job_name on job_name.job_id=step.job_id;
select db,count(*),sum(case when r=0 then 1 else 0 end) from #a group by db;
select count(*),count(def) from #m;
select * from #a where n in ('_UserBalance_Nhat','_UserOld','test_item_TNET','_TempWithdraw','__StatisticsGoldIncrementData__','_BlockedUser_bak','_OldBlockedUser','BOOKS','QuaySoEpoint','Test_HN','tmp','_Skill_BaoHiem_TNET','Item_Quay_TNET') or r=0 and links=0 and fk=0 and tr=0 order by db,n;
select distinct a.n,m.db,m.sch,m.n from #a a join #m m on patindex('%[^a-z0-9_]'+replace(a.n,'_','[_]')+'[^a-z0-9_]%',isnull(' '+m.def+' ',''))>0 where a.n in ('_UserBalance_Nhat','_UserOld','test_item_TNET','_TempWithdraw','__StatisticsGoldIncrementData__','_BlockedUser_bak','_OldBlockedUser','BOOKS','QuaySoEpoint','Test_HN','tmp','_Skill_BaoHiem_TNET','Item_Quay_TNET') order by a.n;

param(
 [string]$Server='.',
 [string]$Approval='',
 [string]$LocalTestBackup=''
)
$ErrorActionPreference='Stop'
$order=2,3,6,1,4,5
$root=Split-Path $PSScriptRoot -Parent
$files=@{}
foreach($n in $order){
 $file=Join-Path $PSScriptRoot "2026-12-15_CleanDB_Suite_$n.sql"
 $bin=@(Get-ChildItem -LiteralPath (Join-Path $root 'BinOut/Clean DB') -File -Filter "$n- *.sql")
 if($bin.Count -ne 1){throw "Missing or ambiguous step $n"}
 $sql=[IO.File]::ReadAllText($bin[0].FullName)
 if($sql.Replace([string][char]13,'').TrimEnd() -cne [IO.File]::ReadAllText($file).Replace([string][char]13,'').TrimEnd()){throw "Unexpected installed step $n"}
 $files[$n]=$sql
}
$cs=New-Object System.Data.SqlClient.SqlConnectionStringBuilder
$cs['Data Source']=$Server
$cs['Initial Catalog']='master'
$cs['Integrated Security']=$true
$cs['Pooling']=$false
$cs['TrustServerCertificate']=$true
$cs['Application Name']='OldSro Clean DB'
$c=New-Object System.Data.SqlClient.SqlConnection $cs.ConnectionString
$tx=$null
function Invoke-CleanCommand([string]$Sql,[string]$Value='',[switch]$Batch){
 $cmd=$c.CreateCommand()
 try {
  $cmd.CommandTimeout=600
  $cmd.Transaction=$tx
  $cmd.CommandText=$Sql
  if($Value){$cmd.Parameters.Add('@arg',[System.Data.SqlDbType]::NVarChar,2048).Value=$Value}
  if($Batch){[void]$cmd.ExecuteNonQuery();return}
  $cmd.ExecuteScalar()
 } finally {$cmd.Dispose()}
}
try {
 $c.Open()
 $hostName=Invoke-CleanCommand "SELECT CONVERT(nvarchar(128),SERVERPROPERTY('ServerName'))"
 if(!$hostName){throw 'No server identity'}
 if((Invoke-CleanCommand "SELECT COUNT(*) FROM sys.databases WHERE name IN ('SRO_VT_SHARD','SRO_VT_ACCOUNT','SRO_VT_LOG') AND state=0 AND is_read_only=0 AND HAS_DBACCESS(name)=1") -ne 3){throw 'Expected three writable databases'}
 if(!$Approval){
  Write-Output "Preview only. Server $hostName. Full reset order: 2 3 6 1 4 5"
  foreach($table in 'SRO_VT_SHARD.dbo._Char','SRO_VT_SHARD.dbo._SiegeFortress','SRO_VT_SHARD.ItemChest.Entry','SRO_VT_ACCOUNT.dbo.TB_User','SRO_VT_ACCOUNT.dbo.SK_Silk','SRO_VT_LOG.dbo._LogEventItem'){
   $count=Invoke-CleanCommand "SELECT COUNT_BIG(*) FROM $table"
   Write-Output "$table rows before reset = $count"
  }
  return
 }
 if($Approval -cne ('RESET_ALL:'+$hostName)){throw 'Full reset approval mismatch'}
 if($LocalTestBackup -and ((Invoke-CleanCommand "SELECT ISNULL(CONVERT(int,SERVERPROPERTY('IsLocalDB')),0)") -ne 1 -or $Server -notmatch '^\(localdb\)\\OldSroSuite_[0-9a-f]{32}$')){throw 'Private test backup path only'}
 [void](Invoke-CleanCommand "DECLARE @rc int; EXEC @rc=sys.sp_getapplock @Resource='OldSroSuite',@LockMode='Exclusive',@LockOwner='Session',@LockTimeout=0; IF @rc<0 THROW 56700,'Another reset is running',1;")
 $idle="IF ISNULL(IS_SRVROLEMEMBER('sysadmin'),0)<>1 AND HAS_PERMS_BY_NAME(NULL,NULL,'VIEW SERVER STATE')<>1 THROW 56702,'Session visibility required',1;
 IF EXISTS(SELECT 1 FROM sys.dm_exec_sessions WHERE is_user_process=1 AND session_id<>@@SPID AND database_id IN (DB_ID('SRO_VT_SHARD'),DB_ID('SRO_VT_ACCOUNT'),DB_ID('SRO_VT_LOG'))) THROW 56703,'Other game database sessions are open',1;"
 [void](Invoke-CleanCommand $idle)
 $dir=if($LocalTestBackup){$LocalTestBackup}else{Invoke-CleanCommand "SELECT CONVERT(nvarchar(2048),SERVERPROPERTY('InstanceDefaultBackupPath'))"}
 if(!$dir -or $dir -is [DBNull]){throw 'Missing SQL backup folder'}
 $setId=[Guid]::NewGuid().ToString('N')
 foreach($db in 'SRO_VT_SHARD','SRO_VT_ACCOUNT','SRO_VT_LOG'){
  $path=[IO.Path]::Combine($dir,"OldSroSuite_"+$setId+"_"+$db+".bak")
  if($path.Length -gt 250){throw 'Backup path too long'}
  Write-Output "Backup $path"
  Invoke-CleanCommand "BACKUP DATABASE [$db] TO DISK=@arg WITH COPY_ONLY,CHECKSUM,NOINIT,STOP_ON_ERROR; RESTORE VERIFYONLY FROM DISK=@arg WITH CHECKSUM,STOP_ON_ERROR;" $path -Batch
 }
 [void](Invoke-CleanCommand $idle)
 [void](Invoke-CleanCommand 'SET XACT_ABORT ON; SET LOCK_TIMEOUT 10000; CREATE TABLE #OldSroSuite(step int NOT NULL);')
 $tx=$c.BeginTransaction([System.Data.IsolationLevel]::Serializable)
 foreach($n in $order){
  Write-Output "Running $n"
  [void](Invoke-CleanCommand "EXEC sys.sp_set_session_context @key=N'OldSroSuiteStep',@value=@arg;" ("STEP:"+$n+":"+$hostName))
  Invoke-CleanCommand $files[$n] -Batch
  if((Invoke-CleanCommand "SELECT CASE WHEN SESSION_CONTEXT(N'OldSroSuiteStep') IS NULL AND @@TRANCOUNT=1 AND XACT_STATE()=1 THEN 1 ELSE 0 END") -ne 1){throw "Step $n was not completed"}
 }
 [void](Invoke-CleanCommand "IF (SELECT COUNT_BIG(*) FROM SRO_VT_SHARD.dbo._TrainingCampHonorRank)<>50 OR EXISTS(SELECT 1 FROM SRO_VT_SHARD.dbo._TrainingCampHonorRank WHERE CampID IS NOT NULL OR [Rank] IS NOT NULL) OR EXISTS(SELECT 1 FROM SRO_VT_SHARD.dbo._SiegeFortress WHERE GuildID<>0 OR TempGuildID<>0) OR EXISTS(SELECT 1 FROM SRO_VT_ACCOUNT.dbo.TB_User) THROW 56701,'Final verification failed',1;")
 $tx.Commit()
 Write-Output "Committed $setId"
} catch {
 if($null -ne $tx -and $null -ne $tx.Connection){$tx.Rollback()}
 throw
} finally {
 if($null -ne $tx){$tx.Dispose()}
 $c.Dispose()
}

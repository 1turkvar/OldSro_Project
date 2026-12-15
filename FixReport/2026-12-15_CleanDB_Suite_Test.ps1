$ErrorActionPreference='Stop'
$instance='OldSroSuite_'+[guid]::NewGuid().ToString('N')
$created=$false
$owned=$false
$c=$null
$folder=Join-Path ([IO.Path]::GetTempPath()) $instance
function Invoke-CleanFixture([string]$sql,[int]$expected=0) {
 $q=$c.CreateCommand()
 try {
  $q.CommandText=$sql
  $q.CommandTimeout=60
  [void]$q.ExecuteNonQuery()
  if($expected){throw "Missing expected error $expected"}
 } catch {
  if(!$expected -or $_.Exception.GetBaseException().Number -ne $expected){throw}
 } finally {$q.Dispose()}
}
function Set-CleanFixtureToken([string]$v){
 Invoke-CleanFixture "EXEC sys.sp_set_session_context @key=N'OldSroReset',@value=N'$v';"
}
try {
 if($instance -in @(SqlLocalDB info)){throw 'Name collision'}
 [void](New-Item -ItemType Directory -Path $folder)
 SqlLocalDB create $instance -s
 if($LASTEXITCODE){throw 'Private instance creation failed'}
 $created=$true
 $c=New-Object System.Data.SqlClient.SqlConnection "Server=(localdb)\$instance;Database=master;Integrated Security=True;TrustServerCertificate=True;Pooling=False;Connect Timeout=40"
 $c.Open()
 Invoke-CleanFixture "IF ISNULL(CONVERT(int,SERVERPROPERTY('IsLocalDB')),0)<>1 OR EXISTS(SELECT 1 FROM sys.databases WHERE database_id>4) THROW 55980,'Expected empty LocalDB',1;"
 $owned=$true
 foreach($d in 'SHARD','ACCOUNT','LOG'){
  Invoke-CleanFixture "CREATE DATABASE [SRO_VT_$d] ON (NAME=N'$d',FILENAME=N'$folder\$d.mdf') LOG ON (NAME=N'$d-log',FILENAME=N'$folder\$d.ldf')"
 }

 $server="(localdb)\$instance"
 $q=$c.CreateCommand()
 $q.CommandText="SELECT CONVERT(nvarchar(128),SERVERPROPERTY('ServerName'))"
 $token='RESET_ALL:'+$q.ExecuteScalar()
 $q.Dispose()
 $run=Join-Path $PSScriptRoot '2026-12-15_CleanDB_Suite_Run.ps1'
 $sql=@{}
 foreach($n in 1..6){$sql[$n]=Get-Content "$PSScriptRoot/2026-12-15_CleanDB_Suite_$n.sql" -Raw}
 Invoke-CleanFixture (Get-Content "$PSScriptRoot/2026-12-15_CleanDB_Suite_Fixture.sql" -Raw)
 $c.ChangeDatabase('SRO_VT_SHARD')
 Invoke-CleanFixture 'CREATE PROCEDURE dbo._TRAINING_CAMP_UPDATEHONORRANK AS THROW 55988,''Unexpected refresh'',1;'
 & $run -Server $server
 try {& $run -Server $server -Approval 'wrong';throw 'Approval wrongly accepted'}catch{if($_.Exception.Message -notmatch 'approval mismatch'){throw}}
 foreach($n in 3,4,5,6){
  Invoke-CleanFixture $sql[$n]
  Set-CleanFixtureToken 'wrong'
  $code=if($n -in 3,6){55101}else{56401}
  Invoke-CleanFixture $sql[$n] $code
 }
 Set-CleanFixtureToken ($token.Replace('RESET_ALL:', 'RESET:SRO_VT_ACCOUNT:'))
 Invoke-CleanFixture $sql[4] 56405
 $c.ChangeDatabase('SRO_VT_SHARD')
 Invoke-CleanFixture $sql[2]
 Invoke-CleanFixture "UPDATE dbo._SiegeFortress SET GuildID=1,TempGuildID=1,Tax=33 WHERE FortressID=1;UPDATE dbo._SiegeFortressStruct SET OwnerGuildID=1 WHERE FortressID=1;INSERT dbo._SiegeFortressStruct VALUES(1,1,99999,19550,1,GETDATE(),0)"
 Invoke-CleanFixture $sql[2]
 $intact=@'
USE SRO_VT_SHARD;
IF (SELECT COUNT(*) FROM dbo._SiegeFortressStruct)<>94 OR NOT EXISTS(SELECT 1 FROM dbo._SiegeFortress WHERE GuildID=1 AND Tax=33)
 OR (SELECT COUNT(*) FROM dbo._TrainingCampHonorRank)<>2 OR NOT EXISTS(SELECT 1 FROM dbo._User)
 OR NOT EXISTS(SELECT 1 FROM ItemChest.Entry) OR NOT EXISTS(SELECT 1 FROM CT.Payout)
 OR NOT EXISTS(SELECT 1 FROM SRO_VT_ACCOUNT.dbo.TB_User)
 OR NOT EXISTS(SELECT 1 FROM SRO_VT_LOG.dbo._LogCashItem) THROW 55981,'Cross-database rollback failed',1;
'@
 Invoke-CleanFixture $intact
 $c.ChangeDatabase('SRO_VT_SHARD')
 try {& $run -Server $server -Approval $token -LocalTestBackup $folder;throw 'Active session not detected'}catch{if($_.Exception.GetBaseException().Number -ne 56703){throw}}
 $c.ChangeDatabase('master')
 if(Get-ChildItem -LiteralPath $folder -Filter '*.bak'){throw 'Backup started before idle check'}
 Write-Output 'PASS concurrent connection blocked before backup'
 Write-Output 'PASS previews, tokens, wrong order, existing owner preservation'
 Invoke-CleanFixture "USE SRO_VT_LOG; EXEC sp_rename 'dbo._LogServerEvent','MissingLog'"
 $c.ChangeDatabase('master')
 try {& $run -Server $server -Approval $token -LocalTestBackup $folder;throw 'Expected final step failure'} catch {if($_.Exception.GetBaseException().Number -ne 56402){throw}}
 Invoke-CleanFixture $intact
 Write-Output 'PASS step 5 error rolls back SHARD, ACCOUNT and LOG'
 Invoke-CleanFixture "USE SRO_VT_LOG; EXEC sp_rename 'dbo.MissingLog','_LogServerEvent'"
 $c.ChangeDatabase('master')
 $before=@(Get-ChildItem -LiteralPath $folder -Filter '*.bak'|Select-Object -ExpandProperty Name)
 $complete=@'
USE SRO_VT_SHARD;
IF (SELECT COUNT(*) FROM sys.foreign_keys WHERE is_disabled=0 AND is_not_trusted=0)<>50
 OR (SELECT COUNT(*) FROM dbo._TrainingCampHonorRank WHERE Ranking BETWEEN 1 AND 50 AND CampID IS NULL AND [Rank] IS NULL)<>50
 OR (SELECT COUNT(*) FROM dbo._SiegeFortressStruct)<>93 OR (SELECT COUNT(*) FROM dbo._RefSiegeFortressRewards)<>6
 OR (SELECT COUNT(*) FROM dbo._SiegeFortress WHERE GuildID=0 AND TempGuildID=0 AND Tax=0)<>3
 OR EXISTS(SELECT 1 FROM dbo._SiegeFortressStruct WHERE OwnerGuildID<>0)
 OR (SELECT COUNT(*) FROM dbo._Char WHERE CharID=0)<>1 OR EXISTS(SELECT 1 FROM dbo._Char WHERE CharID>0)
 OR NOT EXISTS(SELECT 1 FROM dbo._Guild WHERE ID=0) OR NOT EXISTS(SELECT 1 FROM dbo._Items WHERE ID64=0)
 OR EXISTS(SELECT 1 FROM dbo._User) OR EXISTS(SELECT 1 FROM ItemChest.Entry) OR EXISTS(SELECT 1 FROM CT.Payout)
 OR NOT EXISTS(SELECT 1 FROM ItemChest.RollReward) OR NOT EXISTS(SELECT 1 FROM CT.Settings)
 OR NOT EXISTS(SELECT 1 FROM dbo._SilkPurchaseReceipt) OR NOT EXISTS(SELECT 1 FROM SRO_VT_ACCOUNT.dbo.SK_SilkGoods)
 OR EXISTS(SELECT 1 FROM SRO_VT_ACCOUNT.dbo.TB_User) OR EXISTS(SELECT 1 FROM SRO_VT_LOG.dbo._LogEventItem)
 THROW 55982,'Unexpected final state',1;
'@
 & $run -Server $server -Approval $token -LocalTestBackup $folder
 Invoke-CleanFixture $complete
 $fresh=@(Get-ChildItem -LiteralPath $folder -Filter '*.bak'|Where-Object {$_.Name -notin $before})
 if($fresh.Count -ne 3){throw 'Backup count'}
 foreach($bak in $fresh){
  $d=($bak.BaseName -split '_')[-1]
  if($d -notin 'ACCOUNT','SHARD','LOG'){throw 'Unexpected backup name'}
  $c.ChangeDatabase('master')
  Invoke-CleanFixture "RESTORE DATABASE [Recovered$d] FROM DISK=N'$($bak.FullName)' WITH CHECKSUM,MOVE N'$d' TO N'$folder\Recovered$d.mdf',MOVE N'$d-log' TO N'$folder\Recovered$d.ldf'"
 }
 Invoke-CleanFixture ($intact.Replace('SRO_VT_','Recovered'))
 $c.ChangeDatabase('master')
 foreach($d in 'SHARD','ACCOUNT','LOG'){Invoke-CleanFixture "DROP DATABASE [Recovered$d]"}
 Write-Output 'PASS three backups restored and checked'
 & $run -Server $server -Approval $token -LocalTestBackup $folder
 Invoke-CleanFixture $complete
 Write-Output 'PASS repeat, zero-ID records, 50 FKs, Honor, fortress, reference and receipt retention'
} finally {
 if($null -ne $c){$c.Dispose()}
 if($created){
  SqlLocalDB stop $instance
  SqlLocalDB delete $instance
 }
 if($owned -and (Split-Path $folder -Leaf) -eq $instance -and $instance -match '^OldSroSuite_[a-f0-9]{32}$'){
  foreach($f in Get-ChildItem -LiteralPath $folder -File){
   if($f.Name -match '^(SHARD|ACCOUNT|LOG)\.(mdf|ldf)$|^OldSroSuite_[a-f0-9]{32}_SRO_VT_(ACCOUNT|LOG|SHARD)\.bak$'){Remove-Item -LiteralPath $f.FullName}
  }
  if(!(Get-ChildItem -LiteralPath $folder -Force)){Remove-Item -LiteralPath $folder}
 }
}

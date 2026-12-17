$ErrorActionPreference='Stop'
$instance='OldSroTest_'+[guid]::NewGuid().ToString('N')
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
 $c.ChangeDatabase('SRO_VT_SHARD')
 Invoke-CleanFixture 'CREATE SCHEMA ItemChest'
 Invoke-CleanFixture 'CREATE TABLE dbo._TrainingCampHonorRank(Ranking int PRIMARY KEY,CampID int NULL,[Rank] tinyint NULL);INSERT dbo._TrainingCampHonorRank VALUES(2,88,3),(40,444,4)'
 Invoke-CleanFixture 'CREATE PROCEDURE dbo._TRAINING_CAMP_UPDATEHONORRANK AS BEGIN UPDATE dbo._TrainingCampHonorRank SET CampID=100 WHERE Ranking=2; RETURN 1; END'
 $honor=Get-Content -LiteralPath "$PSScriptRoot/2026-12-15_CleanDB_1.sql" -Raw
 Invoke-CleanFixture $honor
 Invoke-CleanFixture $honor
 Invoke-CleanFixture "IF (SELECT COUNT(*) FROM dbo._TrainingCampHonorRank)<>50 OR NOT EXISTS(SELECT 1 FROM dbo._TrainingCampHonorRank WHERE Ranking=2 AND CampID=88 AND [Rank]=3) THROW 55990,'Honor data changed',1;"
 Invoke-CleanFixture 'INSERT dbo._TrainingCampHonorRank VALUES(51,123,4)'
 Invoke-CleanFixture $honor 56102
 Invoke-CleanFixture 'DELETE FROM dbo._TrainingCampHonorRank WHERE Ranking IN (50,51)'
 Set-CleanFixtureToken 'REFRESH_HONOR'
 Invoke-CleanFixture $honor
 Invoke-CleanFixture "IF NOT EXISTS(SELECT 1 FROM dbo._TrainingCampHonorRank WHERE Ranking=2 AND CampID=100) THROW 55991,'Refresh skipped',1;"
 Invoke-CleanFixture 'ALTER PROCEDURE dbo._TRAINING_CAMP_UPDATEHONORRANK AS BEGIN UPDATE dbo._TrainingCampHonorRank SET CampID=0; RETURN -2; END'
 Invoke-CleanFixture 'DELETE FROM dbo._TrainingCampHonorRank WHERE Ranking=50'
 Set-CleanFixtureToken 'REFRESH_HONOR'
 Invoke-CleanFixture $honor 56103
 Invoke-CleanFixture "IF (SELECT COUNT(*) FROM dbo._TrainingCampHonorRank)<>49 OR NOT EXISTS(SELECT 1 FROM dbo._TrainingCampHonorRank WHERE CampID=100) THROW 55992,'Honor rollback failed',1;"
 Write-Output 'PASS 1: repair, repeat, invalid slot, explicit refresh, failed refresh rollback'
 $tables=@{
  4='SK_CharRenameLog _Punishment _ServiceManagerLog _BlockedUser _CasGMChatLog _SMCLog QuaySoEpoint SK_ITEM_GuardLog SK_ItemSaleLog SK_PackageItemSaleLog SK_PK_UpdateLog SK_ResetSkillLog SK_Silk SK_SilkBuyList SK_SubtractSilk_VAS SR_ShardCharNames TB_Net2e tb_paygate_trans TB_User'.Split(' ')
  5='_LogCashItem _LogEventChar _LogEventItem _LogEventSiegeFortress _LogSchedule _LogServerEvent'.Split(' ')
 }
 foreach($ref in '_User.UserJID _AccountJID.JID _Chest.UserJID _ChestInfo.JID _OpenMarket.JID _TimedJob.JID _TimedJobForPet.JID _FlagWorld_EventParticipants.JID _UserBalance_Nhat.JID ItemChest.Attendance.JID ItemChest.Entry.UserJID ItemChest.Purchase.UserJID ItemChest.RollClaim.JID'.Split(' ')){
  if($ref.StartsWith('ItemChest.')){$schema,$tab,$col=$ref.Split('.')}else{$schema='dbo';$tab,$col=$ref.Split('.')}
  Invoke-CleanFixture "CREATE TABLE $schema.[$tab] ([$col] int)"
 }
 foreach($i in 4,5){
  $db=if($i -eq 4){'SRO_VT_ACCOUNT'}else{'SRO_VT_LOG'}
  $c.ChangeDatabase($db)
  $body=Get-Content -LiteralPath "$PSScriptRoot/2026-12-15_CleanDB_$i.sql" -Raw
  $body=$body.Replace("SERVERPROPERTY('InstanceDefaultBackupPath')","N'$folder'")
  if(!$body.Contains("N'$folder'")){throw 'Backup path substitution failed'}
  $q=$c.CreateCommand()
  $q.CommandText="SELECT CONVERT(nvarchar(128),SERVERPROPERTY('ServerName'))"
  $token="RESET:$db"+':'+$q.ExecuteScalar()
  $q.Dispose()
  if($i -eq 4){
   Invoke-CleanFixture 'CREATE TABLE dbo.SR_CharNames(UserJID int);CREATE TABLE dbo._OldBlockedUser(UserJID int);CREATE TABLE dbo._Notice(id int);INSERT dbo._Notice VALUES(1);CREATE TABLE dbo.SK_SilkGoods(id int);INSERT dbo.SK_SilkGoods VALUES(1)'
  }
  foreach($tab in $tables[$i]){
   Invoke-CleanFixture "CREATE TABLE dbo.[$tab](ID int IDENTITY(1,1) PRIMARY KEY,Val int);INSERT dbo.[$tab](Val) VALUES(123)"
  }
  $assert=($tables[$i] | ForEach-Object {"IF (SELECT COUNT_BIG(*) FROM dbo.[$_])<>1 THROW 55993,'Lost data',1;"}) -join ' '
  Invoke-CleanFixture $body
  Set-CleanFixtureToken 'wrong'
  Invoke-CleanFixture $body 56401
  Invoke-CleanFixture 'SET XACT_ABORT ON; BEGIN TRAN'
  Invoke-CleanFixture $body 50000
  Invoke-CleanFixture "IF @@TRANCOUNT<>1 OR XACT_STATE()<>1 THROW 55989,'Caller transaction was changed',1; ROLLBACK TRAN; SET XACT_ABORT OFF"
  $last=$tables[$i][-1]
  Invoke-CleanFixture "EXEC sp_rename 'dbo.$last','fixtureMissing'"
  Set-CleanFixtureToken $token
  Invoke-CleanFixture $body 56402
  Invoke-CleanFixture "EXEC sp_rename 'dbo.fixtureMissing','$last'"
  if($i -eq 4){
   Invoke-CleanFixture "INSERT SRO_VT_SHARD.dbo._User VALUES(5)"
   Set-CleanFixtureToken $token
   Invoke-CleanFixture $body 56405
   Invoke-CleanFixture "DELETE FROM SRO_VT_SHARD.dbo._User"
  }
  Invoke-CleanFixture $assert
  $broken=$body.Replace('RESTORE VERIFYONLY FROM DISK=@backup WITH CHECKSUM,STOP_ON_ERROR;', "THROW 55994,'Injected verification failure',1;")
  if($broken -eq $body){throw 'Fault injection failed'}
  Set-CleanFixtureToken $token
  Invoke-CleanFixture $broken 55994
  Invoke-CleanFixture $assert
  $fail=$body.Replace('SET @seq+=1;', "IF @seq=2 THROW 55995,'Injected reset failure',1; SET @seq+=1;")
  if($fail -eq $body){throw 'Fault injection failed'}
  Set-CleanFixtureToken $token
  Invoke-CleanFixture $fail 55995
  Invoke-CleanFixture $assert
  $before=@(Get-ChildItem -LiteralPath $folder -Filter '*.bak' -File | Select-Object -ExpandProperty Name)
  Set-CleanFixtureToken $token
  Invoke-CleanFixture $body
  foreach($tab in $tables[$i]){
   Invoke-CleanFixture "IF EXISTS(SELECT 1 FROM dbo.[$tab]) THROW 55996,'Reset missed table',1;"
  }
  if($i -eq 4){Invoke-CleanFixture "IF NOT EXISTS(SELECT 1 FROM dbo._Notice) OR NOT EXISTS(SELECT 1 FROM dbo.SK_SilkGoods) THROW 55997,'Reference loss',1;"}
  Invoke-CleanFixture "INSERT dbo.[$last](Val) VALUES(9)"
  Invoke-CleanFixture $body
  Invoke-CleanFixture "IF NOT EXISTS(SELECT 1 FROM dbo.[$last] WHERE ID=2) OR SESSION_CONTEXT(N'OldSroReset') IS NOT NULL THROW 55998,'Replay or reseed',1;"
  $fresh=@(Get-ChildItem -LiteralPath $folder -Filter '*.bak' -File | Where-Object {$_.Name -notin $before})
  if($fresh.Count -ne 1){throw 'No unique backup from successful reset'}
  $bak=$fresh[0].FullName
  $logical=$db.Substring(7)
  $c.ChangeDatabase('master')
  Invoke-CleanFixture "RESTORE DATABASE [Recovered$i] FROM DISK=N'$bak' WITH CHECKSUM,MOVE N'$logical' TO N'$folder\Recovered$i.mdf',MOVE N'$logical-log' TO N'$folder\Recovered$i.ldf'"
  $c.ChangeDatabase("Recovered$i")
  Invoke-CleanFixture $assert
  $c.ChangeDatabase('master')
  Invoke-CleanFixture "DROP DATABASE [Recovered$i]"
  Write-Output "PASS $i preview, wrong approval, ambient transaction, missing table, backup fault, mid-reset rollback, verified backup, approved reset, replay, identity, restore"
 }
} finally {
 if($null -ne $c){$c.Dispose()}
 if($created){
  SqlLocalDB stop $instance
  SqlLocalDB delete $instance
 }
 if($owned -and (Split-Path $folder -Leaf) -eq $instance -and $instance -match '^OldSroTest_[a-f0-9]{32}$'){
  foreach($f in Get-ChildItem -LiteralPath $folder -File){
   if($f.Name -match '^(SHARD|ACCOUNT|LOG)\.(mdf|ldf)$|^OldSro_SRO_VT_(ACCOUNT|LOG)_[a-f0-9-]{36}\.bak$'){Remove-Item -LiteralPath $f.FullName}
  }
  if(!(Get-ChildItem -LiteralPath $folder -Force)){Remove-Item -LiteralPath $folder}
 }
}

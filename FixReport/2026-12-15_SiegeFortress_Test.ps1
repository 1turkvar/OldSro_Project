$ErrorActionPreference='Stop'
$source=Get-Content (Join-Path $PSScriptRoot '2026-12-15_SiegeFortress.sql') -Raw
if($source -match '(?im)^\s*(DROP|DELETE|UPDATE|TRUNCATE|ALTER|MERGE)\b'){throw 'Unexpected DDL or DML'}
$test=$source.Replace("OBJECT_ID('dbo._SiegeFortress','U')","OBJECT_ID('tempdb..#_SiegeFortress','U')").Replace('dbo._','#_')
if($test -match 'dbo\.'){throw 'Unmapped object'}
$c=New-Object System.Data.SqlClient.SqlConnection 'Server=.;Database=SRO_VT_SHARD;Integrated Security=True;TrustServerCertificate=True;Pooling=False'
function Invoke-FortressTest([string]$sql) {
 $q=$c.CreateCommand()
 try {$q.CommandText=$sql; $q.CommandTimeout=30;[void]$q.ExecuteNonQuery()} finally {$q.Dispose()}
}
$c.Open()
try {
 Invoke-FortressTest @'
SELECT TOP(0) * INTO #_SiegeFortress FROM dbo._SiegeFortress;
SELECT TOP(0) * INTO #_SiegeFortressStruct FROM dbo._SiegeFortressStruct;
SELECT TOP(0) * INTO #_RefSiegeFortressRewards FROM dbo._RefSiegeFortressRewards;
SELECT FortressID,Service INTO #_RefSiegeFortress FROM dbo._RefSiegeFortress;
SELECT ID,TypeID1,TypeID2,TypeID3,TypeID4 INTO #_RefObjCommon FROM dbo._RefObjCommon;
UPDATE #_RefSiegeFortress SET Service=CASE WHEN FortressID IN(1,3,6) THEN 1 ELSE 0 END;
'@
 Invoke-FortressTest $test
 Invoke-FortressTest @'
IF (SELECT COUNT(*) FROM #_SiegeFortress)<>3 OR (SELECT COUNT(*) FROM #_RefSiegeFortressRewards)<>6
 OR (SELECT COUNT(*) FROM #_SiegeFortressStruct)<>93 THROW 55201,'Seed mismatch',1;
UPDATE #_SiegeFortress SET GuildID=77,Tax=12345,Introduction='preserve',CreatedDungeonCount=8 WHERE FortressID=1;
UPDATE #_SiegeFortressStruct SET OwnerGuildID=77,HP=555 WHERE FortressID=1;
UPDATE #_RefSiegeFortressRewards SET RewardValue=7 WHERE FortressID=1;
UPDATE #_RefSiegeFortress SET Service=0 WHERE FortressID=3;
'@
 Invoke-FortressTest $test
 Invoke-FortressTest @'
IF (SELECT COUNT(*) FROM #_SiegeFortress)<>3 OR (SELECT COUNT(*) FROM #_RefSiegeFortressRewards)<>6
 OR (SELECT COUNT(*) FROM #_SiegeFortressStruct)<>93
 OR NOT EXISTS(SELECT 1 FROM #_SiegeFortress WHERE FortressID=1 AND GuildID=77 AND Tax=12345 AND Introduction='preserve' AND CreatedDungeonCount=8)
 OR EXISTS(SELECT 1 FROM #_SiegeFortressStruct WHERE FortressID=1 AND (OwnerGuildID<>77 OR HP<>555))
 OR EXISTS(SELECT 1 FROM #_RefSiegeFortressRewards WHERE FortressID=1 AND RewardValue<>7)
 OR EXISTS(SELECT 1 FROM #_RefSiegeFortress WHERE FortressID=3 AND Service<>0)
 THROW 55202,'Existing data changed',1;
DELETE FROM #_SiegeFortress WHERE FortressID IN(3,6);
'@
 try {Invoke-FortressTest $test;throw 'Missing owner not detected'} catch {if($_.Exception.GetBaseException().Number -ne 55002){throw}}
 Invoke-FortressTest @'
DELETE FROM #_SiegeFortressStruct WHERE FortressID=6;
ALTER TABLE #_SiegeFortressStruct WITH NOCHECK ADD CHECK(FortressID<>6);
'@
 try {Invoke-FortressTest $test;throw 'Expected CHECK failure'} catch {if($_.Exception.GetBaseException().Number -ne 547){throw}}
 Invoke-FortressTest @'
IF @@TRANCOUNT<>0 OR EXISTS(SELECT 1 FROM #_SiegeFortress WHERE FortressID IN(3,6)) THROW 55203,'Rollback mismatch',1;
'@
 Write-Output 'PASS: bootstrap, repeat, owner/tax/HP/rewards, inactive service, partial state, CHECK failure rollback'
 $base=Join-Path (Split-Path $PSScriptRoot -Parent) 'BinOut/Clean DB'
 foreach($name in @('3- Fortress Fix.sql','6- SRO_VT_SHARD.sql')){
  $file=Get-Content -LiteralPath (Join-Path $base $name) -Raw
  $head=($file -split 'SET XACT_ABORT ON;',2)[0]
  if($head -notmatch 'THROW 55101' -or $head -match '(?im)\b(UPDATE|DELETE|INSERT|DROP|TRUNCATE|ALTER|MERGE)\b'){throw 'Unexpected reset header'}
  $token=if($name.StartsWith('3-')){'RESET_FORTRESS'}else{'RESET_ENTIRE_SHARD'}
  foreach($bad in @('NULL',"N'wrong'")){
   Invoke-FortressTest "EXEC sys.sp_set_session_context @key=N'OldSroReset',@value=$bad;"
   try {Invoke-FortressTest $head;throw 'Reset should be blocked'} catch {if($_.Exception.GetBaseException().Number -ne 55101){throw}}
  }
  Invoke-FortressTest "EXEC sys.sp_set_session_context @key=N'OldSroReset',@value=N'$token';"
  Invoke-FortressTest $head
  Invoke-FortressTest "IF SESSION_CONTEXT(N'OldSroReset') IS NOT NULL THROW 55204,'Token was not consumed',1;"
  Write-Output "PASS: missing, wrong, one-time token, header only - $name"
 }
} finally {$c.Dispose()}

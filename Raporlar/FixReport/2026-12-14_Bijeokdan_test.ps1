# Use only session-local copies. Never run the original UPDATE on shard tables here.
$ErrorActionPreference='Stop'
$sql=Get-Content -LiteralPath (Join-Path $PSScriptRoot '2026-12-14_Bijeokdan.sql') -Raw
$setup=@'
SET NOCOUNT ON;
SELECT AreaName,AssocServer INTO #_RefRegionBindAssocServer FROM dbo._RefRegionBindAssocServer;
SELECT FortressID,CodeName128,Service INTO #_RefSiegeFortress FROM dbo._RefSiegeFortress;
SELECT FortressID INTO #_SiegeFortress FROM dbo._SiegeFortress;
SELECT ID,WorldCodeName128,ConfigGroupCodeName128 INTO #_RefGame_World FROM dbo._RefGame_World;
SELECT Service,GroupCodeName128,ValueCodeName128,Value INTO #_RefGame_World_Config FROM dbo._RefGame_World_Config;
SELECT wRegionID,ContinentName INTO #_RefRegion FROM dbo._RefRegion;
SELECT Service,GenWorldID,GenRegionID INTO #_RefTeleport FROM dbo._RefTeleport;
UPDATE #_RefRegionBindAssocServer SET AssocServer=0 WHERE AreaName='FORT_BJ_AREA';
SELECT * INTO #before FROM #_RefRegionBindAssocServer;
GO
'@
$sql=$sql.Replace('dbo._','#_')
if ($sql.Contains('dbo.') -or !$sql.Contains('UPDATE #_RefRegionBindAssocServer')) {throw 'Unexpected target'}
$undo=$sql.Replace('DECLARE @undo bit = 0;', 'DECLARE @undo bit = 1;')
$check=@'
IF @@TRANCOUNT<>0 OR XACT_STATE()<>0 RAISERROR('Open transaction',16,1);
IF EXISTS(SELECT * FROM #before EXCEPT SELECT * FROM #_RefRegionBindAssocServer)
OR EXISTS(SELECT * FROM #_RefRegionBindAssocServer EXCEPT SELECT * FROM #before)
RAISERROR('Unexpected change',16,1);
'@
$ok='IF NOT EXISTS(SELECT 1 FROM #_RefRegionBindAssocServer WHERE AreaName=''FORT_BJ_AREA'' AND AssocServer=1) RAISERROR(''Expected server 1'',16,1);'
$parts=@($setup,$sql,$ok,'GO',$sql,$ok,'GO',$undo,$check,'GO')
foreach ($case in @('mid_update','china_off','duplicate','disabled','missing_gate','different_server')) {
    $trial=$sql
    switch ($case) {
        'mid_update' { $trial=$trial.Replace('SET @changed=@@ROWCOUNT;', "RAISERROR('Injected',16,1);") }
        'china_off' { $trial=$trial.Replace('BEGIN TRANSACTION;', "BEGIN TRANSACTION; UPDATE #_RefRegionBindAssocServer SET AssocServer=0 WHERE AreaName='CHINA';") }
        'duplicate' { $trial=$trial.Replace('BEGIN TRANSACTION;', "BEGIN TRANSACTION; INSERT #_RefRegionBindAssocServer VALUES('FORT_BJ_AREA',0);") }
        'disabled' { $trial=$trial.Replace('BEGIN TRANSACTION;', "BEGIN TRANSACTION; UPDATE #_RefSiegeFortress SET Service=0 WHERE FortressID=6;") }
        'missing_gate' { $trial=$trial.Replace('BEGIN TRANSACTION;', 'BEGIN TRANSACTION; UPDATE #_RefTeleport SET Service=0 WHERE GenWorldID=7;') }
        'different_server' { $trial=$trial.Replace('BEGIN TRANSACTION;', "BEGIN TRANSACTION; UPDATE #_RefRegionBindAssocServer SET AssocServer=2 WHERE AreaName='FORT_BJ_AREA';") }
    }
    $trial=$trial.Replace("RAISERROR('%s',16,1,@message);","SELECT '$case',@message;")
    $parts+=@($trial,$check,'GO')
}
$result=($parts -join "`n") | sqlcmd -S . -E -d SRO_VT_SHARD -b -l 5 -t 30 -W -s '|' -h -1
$result
if ($LASTEXITCODE -or $result.Count -ne 9 -or $result[0] -ne '0|1|1' -or $result[1] -ne '1|1|0' -or $result[2] -ne '1|0|1') {throw 'Unexpected SQL results'}
foreach ($case in @('mid_update','china_off','duplicate','disabled','missing_gate','different_server')) {
    if (!($result -match "^$case[|]")) {throw "Missing rejection $case"}
}

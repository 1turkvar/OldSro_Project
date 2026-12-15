param([switch]$Apply)
$ErrorActionPreference='Stop'
$db=New-Object System.Data.SqlClient.SqlConnection 'Server=.;Database=SRO_VT_SHARD;Integrated Security=True;TrustServerCertificate=True;Pooling=False'
$source=(Get-Content "$PSScriptRoot/Insert.sql" -Raw -Encoding UTF8) -split '(?im)^[ \t]*GO[ \t]*\r?$'
$verify=Get-Content "$PSScriptRoot/Verify.sql" -Raw -Encoding UTF8
$names='SP_InsertRefHive','SP_InsertRefNest'
$hashes='E2F2ADE86148521D41478D9DDCA612CB46D5FCBFDE334B91DCE7F577A8A7F854','E8114C543D1F4DB9C1ED745AA5F29BBEEA58225D4C8F4CCF1A05F0B2A3BC2242'
function Invoke-SpawnSql([string]$query){
    $cmd=$db.CreateCommand()
    try {
        $cmd.Transaction=$tx
        $cmd.CommandText=$query
        $cmd.ExecuteScalar()
    } finally { $cmd.Dispose() }
}
try {
    $db.Open()
    $tx=$db.BeginTransaction()
    Invoke-SpawnSql "SET LOCK_TIMEOUT 5000; SET XACT_ABORT OFF; IF DB_NAME()<>'SRO_VT_SHARD' THROW 51612,'Wrong database',1;"
    $schema='SpawnTest'+[guid]::NewGuid().ToString('N')
    Invoke-SpawnSql "CREATE SCHEMA $schema"
    Invoke-SpawnSql "SELECT TOP(0) * INTO $schema.Tab_RefHive FROM dbo.Tab_RefHive;
        SELECT TOP(0) * INTO $schema.Tab_RefNest FROM dbo.Tab_RefNest;
        CREATE TABLE $schema._RefGame_World(ID int PRIMARY KEY);
        CREATE TABLE $schema._RefRegion(wRegionID smallint PRIMARY KEY);
        CREATE TABLE $schema.Tab_RefTactics(dwTacticsID int PRIMARY KEY);
        INSERT $schema._RefGame_World VALUES(1),(90);
        INSERT $schema._RefRegion VALUES(-32767),(100);
        INSERT $schema.Tab_RefTactics VALUES(1);"
    foreach($body in $source){
        Invoke-SpawnSql ($body.Replace('ALTER PROCEDURE','CREATE PROCEDURE').Replace('dbo.',"$schema."))
    }
    foreach($batch in ($verify.Replace('$(Test).',"$schema.") -split '(?im)^[ \t]*GO[ \t]*\r?$')){
        if($batch.Trim()){Invoke-SpawnSql $batch}
    }
    $tx.Rollback()
    Write-Output 'PASS legacy and extended Hive/Nest, identity triggers, eight error cases. Fixture rolled back.'
    $tx=$db.BeginTransaction()
    Invoke-SpawnSql 'SET XACT_ABORT ON; SET ANSI_NULLS ON; SET QUOTED_IDENTIFIER ON;'
    $dir=$null
    for($i=0;$i -lt 2;$i++){
        $name=$names[$i]
        $original=Invoke-SpawnSql "SELECT OBJECT_DEFINITION(OBJECT_ID('dbo.$name','P'))"
        $installed=$original.Trim().Replace("`r","") -creplace '^CREATE PROCEDURE','ALTER PROCEDURE'
        $legacyCount=@(7,14)[$i]
        $sig="SELECT CONVERT(nvarchar(max),(SELECT parameter_id,name,user_type_id,max_length,precision,scale,is_output FROM sys.parameters WHERE object_id=OBJECT_ID('dbo.$name') AND parameter_id<=$legacyCount ORDER BY parameter_id FOR XML RAW,TYPE))"
        $before=Invoke-SpawnSql $sig
        if($installed -cne $source[$i].Trim().Replace("`r","")){
            Invoke-SpawnSql "IF ISNULL(CONVERT(varchar(64),HASHBYTES('SHA2_256',OBJECT_DEFINITION(OBJECT_ID('dbo.$name','P'))),2),'')<>'$($hashes[$i])' THROW 51613,'Unexpected source version',1;"
            if($Apply){
                if(!$dir){
                    $dir=New-Item -ItemType Directory -Path "$PSScriptRoot/../../../build/HiveNest-$([guid]::NewGuid().ToString('N'))"
                    Write-Output $dir.FullName
                }
                [IO.File]::WriteAllText("$($dir.FullName)/$name.sql",$original)
            }
            Invoke-SpawnSql $source[$i]
        }
        if($before -cne (Invoke-SpawnSql $sig)){throw "Legacy signature mismatch $name"}
        $expected=@(2,4)[$i]
        Invoke-SpawnSql "IF (SELECT COUNT(*) FROM sys.parameters WHERE object_id=OBJECT_ID('dbo.$name'))<>$legacyCount+2 THROW 51614,'Parameter count',1;
            IF (SELECT COUNT(DISTINCT referenced_id) FROM sys.dm_sql_referenced_entities('dbo.$name','OBJECT') WHERE referenced_minor_name IS NOT NULL)<>$expected THROW 51615,'Binding mismatch',1;"
        Write-Output "$name PASS"
    }
    if($Apply){$tx.Commit(); Write-Output 'COMMIT'}else{$tx.Rollback(); Write-Output 'ROLLBACK'}
} finally {
    if($tx -and $tx.Connection){$tx.Rollback()}
    $db.Dispose()
}

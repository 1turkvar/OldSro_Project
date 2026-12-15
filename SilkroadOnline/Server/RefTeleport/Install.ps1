param([switch]$Apply)
$ErrorActionPreference='Stop'
$definition=Get-Content "$PSScriptRoot/Insert.sql" -Raw -Encoding UTF8
$verify=Get-Content "$PSScriptRoot/Verify.sql" -Raw -Encoding UTF8
$db=New-Object System.Data.SqlClient.SqlConnection 'Server=.;Database=SRO_VT_SHARD;Integrated Security=True;TrustServerCertificate=True;Pooling=False'
function Invoke-RefTeleportSql([string]$query){
    $cmd=$db.CreateCommand()
    try {
        $cmd.Transaction=$tx
        $cmd.CommandText=$query
        $cmd.CommandTimeout=90
        $cmd.ExecuteScalar()
    } finally { $cmd.Dispose() }
}
try {
    $db.Open()
    $tx=$db.BeginTransaction()
    Invoke-RefTeleportSql "SET LOCK_TIMEOUT 5000; SET XACT_ABORT OFF; IF DB_NAME()<>'SRO_VT_SHARD' THROW 51310,'Database mismatch',1;"
    $schema='TeleportTest'+[guid]::NewGuid().ToString('N')
    Invoke-RefTeleportSql "CREATE SCHEMA $schema"
    Invoke-RefTeleportSql "SELECT TOP(0) * INTO $schema._RefTeleport FROM dbo._RefTeleport;
        SELECT ID,CodeName128 INTO $schema._RefObjCommon FROM dbo._RefObjCommon;
        CREATE INDEX ix_code ON $schema._RefObjCommon(CodeName128);
        SELECT ID,WorldCodeName128 INTO $schema._RefGame_World FROM dbo._RefGame_World;"
    $copy=$definition.Replace('ALTER PROCEDURE','CREATE PROCEDURE').Replace('dbo.',"$schema.")
    Invoke-RefTeleportSql $copy
    $count=Invoke-RefTeleportSql ($verify.Replace('$(Fixture).',"$schema."))
    $tx.Rollback()
    Write-Output "PASS replayed=$count, legacy updates, rebind, detach, six error paths. Fixture rolled back."
    $tx=$db.BeginTransaction()
    Invoke-RefTeleportSql "SET LOCK_TIMEOUT 5000; SET XACT_ABORT ON; SET ANSI_NULLS ON; SET QUOTED_IDENTIFIER ON;"
    $original=Invoke-RefTeleportSql "SELECT OBJECT_DEFINITION(OBJECT_ID('dbo._InsertRefTeleport','P'))"
    $signature="SELECT parameter_id,name,user_type_id,max_length,precision,scale,is_output FROM sys.parameters WHERE object_id=OBJECT_ID('dbo._InsertRefTeleport') AND parameter_id<=13 ORDER BY parameter_id FOR XML RAW,TYPE"
    $before=Invoke-RefTeleportSql "SELECT CONVERT(nvarchar(max),($signature))"
    # SQL Server stores an ALTERed procedure with a CREATE header.
    $installed=$original.Trim().Replace("`r","") -creplace '^CREATE PROCEDURE dbo\._InsertRefTeleport\b','ALTER PROCEDURE dbo._InsertRefTeleport'
    if ($installed -cne $definition.Trim().Replace("`r","")) {
        Invoke-RefTeleportSql "IF ISNULL(CONVERT(varchar(64),HASHBYTES('SHA2_256',OBJECT_DEFINITION(OBJECT_ID('dbo._InsertRefTeleport','P'))),2),'')<>'B1FCB98DD639C6E5636E5EA249E0FB08812CF4EAE2578D680F6F092FD2B275FA' THROW 51811,'Unexpected source version',1;"
        if($Apply){
            $dir=New-Item -ItemType Directory -Path "$PSScriptRoot/../../../build/RefTeleport-$([guid]::NewGuid().ToString('N'))"
            [IO.File]::WriteAllText("$($dir.FullName)/_InsertRefTeleport.sql",$original)
            Write-Output $dir.FullName
        }
        Invoke-RefTeleportSql $definition
    }
    $after=Invoke-RefTeleportSql "SELECT CONVERT(nvarchar(max),($signature))"
    if($before -cne $after){throw 'Legacy parameter mismatch'}
    Invoke-RefTeleportSql "IF (SELECT COUNT(*) FROM sys.parameters WHERE object_id=OBJECT_ID('dbo._InsertRefTeleport'))<>14 THROW 51814,'Parameter count mismatch',1;
        IF (SELECT COUNT(DISTINCT referenced_minor_name) FROM sys.dm_sql_referenced_entities('dbo._InsertRefTeleport','OBJECT') WHERE referenced_id=OBJECT_ID('dbo._RefTeleport'))<>16 THROW 51812,'Binding mismatch',1;"
    if($Apply){$tx.Commit(); Write-Output 'COMMIT'}else{$tx.Rollback(); Write-Output 'ROLLBACK'}
} finally {
    if ($tx -and $tx.Connection){$tx.Rollback()}
    $db.Dispose()
}

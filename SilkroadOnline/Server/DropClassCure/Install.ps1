param([switch]$Apply)
$ErrorActionPreference='Stop'
$definition=Get-Content "$PSScriptRoot/Insert.sql" -Raw -Encoding UTF8
$verify=Get-Content "$PSScriptRoot/Verify.sql" -Raw -Encoding UTF8
$db=New-Object System.Data.SqlClient.SqlConnection 'Server=.;Database=SRO_VT_SHARD;Integrated Security=True;TrustServerCertificate=True;Pooling=False'
function Invoke-DropClassCureSql([string]$query){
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
    Invoke-DropClassCureSql "SET LOCK_TIMEOUT 5000; SET XACT_ABORT OFF; IF DB_NAME()<>'SRO_VT_SHARD' THROW 51310,'Database mismatch',1;"
    $schema='CureTest'+[guid]::NewGuid().ToString('N')
    Invoke-DropClassCureSql "CREATE SCHEMA $schema"
    Invoke-DropClassCureSql "SELECT TOP(0) * INTO $schema._RefDropClassSel_Cure FROM dbo._RefDropClassSel_Cure;"
    $copy=$definition.Replace('ALTER PROCEDURE','CREATE PROCEDURE').Replace('dbo.',"$schema.")
    Invoke-DropClassCureSql $copy
    $count=Invoke-DropClassCureSql ($verify.Replace('$(Fixture).',"$schema."))
    $tx.Rollback()
    Write-Output "PASS legacy levels=$count, 14 groups, named group, duplicate, NULL. Fixture rolled back."
    $tx=$db.BeginTransaction()
    Invoke-DropClassCureSql "SET LOCK_TIMEOUT 5000; SET XACT_ABORT ON; SET ANSI_NULLS ON; SET QUOTED_IDENTIFIER ON;"
    $original=Invoke-DropClassCureSql "SELECT OBJECT_DEFINITION(OBJECT_ID('dbo._InsertRefDropClassSel_Cure','P'))"
    $signature="SELECT parameter_id,name,user_type_id,max_length,precision,scale,is_output FROM sys.parameters WHERE object_id=OBJECT_ID('dbo._InsertRefDropClassSel_Cure') AND parameter_id<=7 ORDER BY parameter_id FOR XML RAW,TYPE"
    $before=Invoke-DropClassCureSql "SELECT CONVERT(nvarchar(max),($signature))"
    # SQL Server stores an ALTERed procedure with a CREATE header.
    $installed=$original.Trim().Replace("`r","") -creplace '^CREATE PROCEDURE dbo\._InsertRefDropClassSel_Cure\b','ALTER PROCEDURE dbo._InsertRefDropClassSel_Cure'
    if ($installed -cne $definition.Trim().Replace("`r","")) {
        Invoke-DropClassCureSql "IF ISNULL(CONVERT(varchar(64),HASHBYTES('SHA2_256',OBJECT_DEFINITION(OBJECT_ID('dbo._InsertRefDropClassSel_Cure','P'))),2),'')<>'288186E1A18690F0B4BE568733ABCC258629988DBEAC0B2EF8430ABCE9672CF1' THROW 51811,'Unexpected source version',1;"
        if($Apply){
            $dir=New-Item -ItemType Directory -Path "$PSScriptRoot/../../../build/DropClassCure-$([guid]::NewGuid().ToString('N'))"
            [IO.File]::WriteAllText("$($dir.FullName)/_InsertRefDropClassSel_Cure.sql",$original)
            Write-Output $dir.FullName
        }
        Invoke-DropClassCureSql $definition
    }
    $after=Invoke-DropClassCureSql "SELECT CONVERT(nvarchar(max),($signature))"
    if($before -cne $after){throw 'Legacy parameter mismatch'}
    Invoke-DropClassCureSql "IF (SELECT COUNT(*) FROM sys.parameters WHERE object_id=OBJECT_ID('dbo._InsertRefDropClassSel_Cure'))<>15 THROW 51814,'Parameter count mismatch',1;
        IF (SELECT COUNT(DISTINCT referenced_minor_name) FROM sys.dm_sql_referenced_entities('dbo._InsertRefDropClassSel_Cure','OBJECT') WHERE referenced_id=OBJECT_ID('dbo._RefDropClassSel_Cure'))<>15 THROW 51812,'Binding mismatch',1;"
    if($Apply){$tx.Commit(); Write-Output 'COMMIT'}else{$tx.Rollback(); Write-Output 'ROLLBACK'}
} finally {
    if ($tx -and $tx.Connection){$tx.Rollback()}
    $db.Dispose()
}

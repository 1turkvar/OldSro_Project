param([switch]$Apply)
$ErrorActionPreference='Stop'
$definition=Get-Content "$PSScriptRoot/InsertRefItem.sql" -Raw -Encoding UTF8
$verify=Get-Content "$PSScriptRoot/Verify.sql" -Raw -Encoding UTF8
$db=New-Object System.Data.SqlClient.SqlConnection 'Server=.;Database=SRO_VT_SHARD;Integrated Security=True;TrustServerCertificate=True;Pooling=False'
function Invoke-RefItemSql([string]$query){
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
    Invoke-RefItemSql "SET LOCK_TIMEOUT 5000; SET XACT_ABORT OFF; IF DB_NAME()<>'SRO_VT_SHARD' THROW 51310,'Database mismatch',1;"
    $schema='ItemTest'+[guid]::NewGuid().ToString('N')
    Invoke-RefItemSql "CREATE SCHEMA $schema"
    Invoke-RefItemSql "SELECT TOP(0) * INTO $schema._RefObjItem FROM dbo._RefObjItem;
        SELECT TOP(0) * INTO $schema._RefObjCommon FROM dbo._RefObjCommon;
        SELECT * INTO $schema._RefSetItemGroup FROM dbo._RefSetItemGroup;
        IF COLUMNPROPERTY(OBJECT_ID('$schema._RefObjItem'),'ID','IsIdentity')<>1 THROW 51313,'Missing identity',1;"
    foreach($name in '_FindRefObjCommonID','_InsertRefObjCommon'){
        $src=Invoke-RefItemSql "SELECT OBJECT_DEFINITION(OBJECT_ID('dbo.$name','P'))"
        $body=$src -replace '(?i)(?<![\w.])(_FindRefObjCommonID|_InsertRefObjCommon|_RefObjCommon)\b',"$schema.`$1"
        if($body -notmatch "CREATE\s+PROCEDURE\s+$schema\." -or $body -match '(?i)dbo\.|(?<![\w.])_RefObjCommon\b'){throw 'Fixture qualification failed'}
        Invoke-RefItemSql $body
    }
    Invoke-RefItemSql ($definition.Replace('ALTER PROCEDURE','CREATE PROCEDURE').Replace('dbo.',"$schema."))
    foreach($batch in ($verify.Replace('$(Test).',"$schema.") -split '(?im)^[ \t]*GO[ \t]*\r?$')){
        if($batch.Trim()){Invoke-RefItemSql $batch}
    }
    $tx.Rollback()
    Write-Output "PASS legacy insert, extended insert, update, repeat, six rejections, SQL 547 and helper failure rollback."
    $tx=$db.BeginTransaction()
    Invoke-RefItemSql "SET LOCK_TIMEOUT 5000; SET XACT_ABORT ON; SET ANSI_NULLS ON; SET QUOTED_IDENTIFIER ON;"
    $original=Invoke-RefItemSql "SELECT OBJECT_DEFINITION(OBJECT_ID('dbo._InsertRefItem','P'))"
    $signature="SELECT parameter_id,name,user_type_id,max_length,precision,scale,is_output FROM sys.parameters WHERE object_id=OBJECT_ID('dbo._InsertRefItem') AND parameter_id<=129 ORDER BY parameter_id FOR XML RAW,TYPE"
    $before=Invoke-RefItemSql "SELECT CONVERT(nvarchar(max),($signature))"
    # SQL Server stores an ALTERed procedure with a CREATE header.
    $installed=$original.Trim().Replace("`r","") -creplace '^CREATE PROCEDURE dbo\._InsertRefItem\b','ALTER PROCEDURE dbo._InsertRefItem'
    if ($installed -cne $definition.Trim().Replace("`r","")) {
        Invoke-RefItemSql "IF ISNULL(CONVERT(varchar(64),HASHBYTES('SHA2_256',OBJECT_DEFINITION(OBJECT_ID('dbo._InsertRefItem','P'))),2),'')<>'A4F92C650A4D3E05F0BECE8CF9BD8E867167B9E5E924DEF35F1F655E58307598' THROW 51311,'Unexpected source version',1;"
        if($Apply){
            $dir=New-Item -ItemType Directory -Path "$PSScriptRoot/../../../build/RefItem-$([guid]::NewGuid().ToString('N'))"
            [IO.File]::WriteAllText("$($dir.FullName)/_InsertRefItem.sql",$original)
            Write-Output $dir.FullName
        }
        Invoke-RefItemSql $definition
    }
    $after=Invoke-RefItemSql "SELECT CONVERT(nvarchar(max),($signature))"
    if($before -cne $after){throw 'Legacy parameter mismatch'}
    Invoke-RefItemSql "IF (SELECT COUNT(*) FROM sys.parameters WHERE object_id=OBJECT_ID('dbo._InsertRefItem'))<>159 THROW 51314,'Parameter count mismatch',1;
        IF (SELECT COUNT(DISTINCT referenced_id) FROM sys.dm_sql_referenced_entities('dbo._InsertRefItem','OBJECT'))<>4 THROW 51312,'Binding mismatch',1;"
    if($Apply){$tx.Commit(); Write-Output 'COMMIT'}else{$tx.Rollback(); Write-Output 'ROLLBACK'}
} finally {
    if ($tx -and $tx.Connection){$tx.Rollback()}
    $db.Dispose()
}

param([switch]$Apply)
$ErrorActionPreference='Stop'
$definition=Get-Content "$PSScriptRoot/InsertQuotation.sql" -Raw -Encoding UTF8
$verify=Get-Content "$PSScriptRoot/Verify.sql" -Raw -Encoding UTF8
$db=New-Object System.Data.SqlClient.SqlConnection 'Server=.;Database=SRO_VT_SHARD;Integrated Security=True;TrustServerCertificate=True;Pooling=False'
function Invoke-QuotationSql([string]$query){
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
    Invoke-QuotationSql "SET LOCK_TIMEOUT 5000; SET XACT_ABORT OFF; IF DB_NAME()<>'SRO_VT_SHARD' THROW 51310,'Database mismatch',1;"
    $schema='QuotTest'+[guid]::NewGuid().ToString('N')
    Invoke-QuotationSql "CREATE SCHEMA $schema"
    Invoke-QuotationSql "SELECT * INTO $schema._ItemQuotation FROM dbo._ItemQuotation;
        SELECT ID,Service,Country,CodeName128 INTO $schema._RefShop FROM dbo._RefShop;
        SELECT Service,Country,RefShopGroupCodeName,RefShopCodeName INTO $schema._RefMappingShopGroup FROM dbo._RefMappingShopGroup;
        SELECT Service,Country,CodeName128,RefNPCCodeName INTO $schema._RefShopGroup FROM dbo._RefShopGroup;
        SELECT ID,Service,TypeID1,TypeID2,TypeID3,CodeName128,Price INTO $schema._RefObjCommon FROM dbo._RefObjCommon;
        CREATE INDEX IX_Code ON $schema._RefObjCommon(CodeName128);
        CREATE UNIQUE INDEX IX_ID ON $schema._RefObjCommon(ID);"
    Invoke-QuotationSql ($definition.Replace('ALTER PROCEDURE','CREATE PROCEDURE').Replace('dbo.',"$schema."))
    $count=Invoke-QuotationSql ($verify.Replace('$(Test).',"$schema."))
    $tx.Rollback()
    Write-Output "PASS $count rows, insert, update, repeat, nine error cases. Fixture rolled back."
    $tx=$db.BeginTransaction()
    Invoke-QuotationSql "SET LOCK_TIMEOUT 5000; SET XACT_ABORT ON; SET ANSI_NULLS ON; SET QUOTED_IDENTIFIER ON;"
    $original=Invoke-QuotationSql "SELECT OBJECT_DEFINITION(OBJECT_ID('dbo._InsertQuotation','P'))"
    if ($original.Trim().Replace("`r","") -cne $definition.Trim().Replace("`r","")) {
        Invoke-QuotationSql "IF ISNULL(CONVERT(varchar(64),HASHBYTES('SHA2_256',OBJECT_DEFINITION(OBJECT_ID('dbo._InsertQuotation','P'))),2),'')<>'460066AC28C8135D7AD6DE6949431F8E0995C7A62CF10375D8FC0E04ABFBE9BF' THROW 51311,'Unexpected source version',1;"
        if($Apply){
            $dir=New-Item -ItemType Directory -Path "$PSScriptRoot/../../../build/Quotation-$([guid]::NewGuid().ToString('N'))"
            [IO.File]::WriteAllText("$($dir.FullName)/_InsertQuotation.sql",$original)
            Write-Output $dir.FullName
        }
        Invoke-QuotationSql $definition
    }
    Invoke-QuotationSql "IF (SELECT COUNT(DISTINCT referenced_id) FROM sys.dm_sql_referenced_entities('dbo._InsertQuotation','OBJECT'))<>5 THROW 51312,'Binding mismatch',1;"
    if($Apply){$tx.Commit(); Write-Output 'COMMIT'}else{$tx.Rollback(); Write-Output 'ROLLBACK'}
} finally {
    if ($tx -and $tx.Connection){$tx.Rollback()}
    $db.Dispose()
}

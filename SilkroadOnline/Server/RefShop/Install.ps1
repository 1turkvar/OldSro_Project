param([switch]$Apply)
$ErrorActionPreference='Stop'
$definition=Get-Content "$PSScriptRoot/Insert.sql" -Raw -Encoding UTF8
$verify=Get-Content "$PSScriptRoot/Verify.sql" -Raw -Encoding UTF8
$db=New-Object System.Data.SqlClient.SqlConnection 'Server=.;Database=SRO_VT_SHARD;Integrated Security=True;TrustServerCertificate=True;Pooling=False'
function Invoke-RefShopSql([string]$query){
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
    Invoke-RefShopSql "SET LOCK_TIMEOUT 5000; SET XACT_ABORT OFF; IF DB_NAME()<>'SRO_VT_SHARD' THROW 51310,'Database mismatch',1;"
    $schema='ShopTest'+[guid]::NewGuid().ToString('N')
    Invoke-RefShopSql "CREATE SCHEMA $schema"
    Invoke-RefShopSql "SELECT * INTO $schema._RefShop FROM dbo._RefShop;
        SELECT * INTO $schema._RefShopGroup FROM dbo._RefShopGroup;
        SELECT * INTO $schema._RefMappingShopGroup FROM dbo._RefMappingShopGroup;
        SELECT * INTO $schema._RefMappingShopWithTab FROM dbo._RefMappingShopWithTab;
        SELECT * INTO $schema._RefShopTab FROM dbo._RefShopTab;
        SELECT * INTO $schema._RefShopTabGroup FROM dbo._RefShopTabGroup;
        SELECT Service,Country,RefShopCodeName INTO $schema._RefAccessPermissionOfShop FROM dbo._RefAccessPermissionOfShop;
        SELECT Service,Country,RefShopCodeName INTO $schema._RefTreatItemOfShop FROM dbo._RefTreatItemOfShop;
        SELECT ID,Service,CodeName128,TypeID1,TypeID2,TypeID3 INTO $schema._RefObjCommon FROM dbo._RefObjCommon;
        CREATE INDEX ix_code ON $schema._RefObjCommon(CodeName128);
        CREATE UNIQUE INDEX ix_group ON $schema._RefMappingShopGroup(Country,RefShopGroupCodeName,RefShopCodeName);
        CREATE UNIQUE INDEX ix_tabs ON $schema._RefMappingShopWithTab(Country,RefShopCodeName,RefTabGroupCodeName);"
    $copy=$definition.Replace('ALTER PROCEDURE','CREATE PROCEDURE').Replace('dbo.',"$schema.")
    Invoke-RefShopSql $copy
    $count=Invoke-RefShopSql ($verify.Replace('$(Fixture).',"$schema."))
    $tx.Rollback()
    Write-Output "PASS mapping calls=$count, new shop, repeat, mall, disable and reactivate, six failures. Fixture rolled back."
    $tx=$db.BeginTransaction()
    Invoke-RefShopSql "SET LOCK_TIMEOUT 5000; SET XACT_ABORT ON; SET ANSI_NULLS ON; SET QUOTED_IDENTIFIER ON;"
    $original=Invoke-RefShopSql "SELECT OBJECT_DEFINITION(OBJECT_ID('dbo._InsertRefShop','P'))"
    $signature="SELECT parameter_id,name,user_type_id,max_length,precision,scale,is_output FROM sys.parameters WHERE object_id=OBJECT_ID('dbo._InsertRefShop') AND parameter_id<=17 ORDER BY parameter_id FOR XML RAW,TYPE"
    $before=Invoke-RefShopSql "SELECT CONVERT(nvarchar(max),($signature))"
    # SQL Server stores an ALTERed procedure with a CREATE header.
    $installed=$original.Trim().Replace("`r","") -creplace '^CREATE PROCEDURE dbo\._InsertRefShop\b','ALTER PROCEDURE dbo._InsertRefShop'
    if ($installed -cne $definition.Trim().Replace("`r","")) {
        Invoke-RefShopSql "IF ISNULL(CONVERT(varchar(64),HASHBYTES('SHA2_256',OBJECT_DEFINITION(OBJECT_ID('dbo._InsertRefShop','P'))),2),'')<>'FDF7FAF21C1674EA18A98716492CEF69DF8080CAC2C2AAFBB71EFCF120FF3DA6' THROW 51811,'Unexpected source version',1;"
        if($Apply){
            $dir=New-Item -ItemType Directory -Path "$PSScriptRoot/../../../build/RefShop-$([guid]::NewGuid().ToString('N'))"
            [IO.File]::WriteAllText("$($dir.FullName)/_InsertRefShop.sql",$original)
            Write-Output $dir.FullName
        }
        Invoke-RefShopSql $definition
    }
    $after=Invoke-RefShopSql "SELECT CONVERT(nvarchar(max),($signature))"
    if($before -cne $after){throw 'Legacy parameter mismatch'}
    Invoke-RefShopSql "IF (SELECT COUNT(*) FROM sys.parameters WHERE object_id=OBJECT_ID('dbo._InsertRefShop'))<>17 THROW 51814,'Parameter count mismatch',1;
        IF (SELECT COUNT(DISTINCT referenced_id) FROM sys.dm_sql_referenced_entities('dbo._InsertRefShop','OBJECT') WHERE referenced_minor_name IS NOT NULL)<>9 THROW 51812,'Binding mismatch',1;"
    if($Apply){$tx.Commit(); Write-Output 'COMMIT'}else{$tx.Rollback(); Write-Output 'ROLLBACK'}
} finally {
    if ($tx -and $tx.Connection){$tx.Rollback()}
    $db.Dispose()
}

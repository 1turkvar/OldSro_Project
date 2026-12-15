param([switch]$Apply)
$ErrorActionPreference='Stop'
$definition=Get-Content "$PSScriptRoot/FindRefShopTab.sql" -Raw -Encoding UTF8
$verify=Get-Content "$PSScriptRoot/Verify.sql" -Raw -Encoding UTF8
$db=New-Object System.Data.SqlClient.SqlConnection 'Server=.;Database=SRO_VT_SHARD;Integrated Security=True;TrustServerCertificate=True;Pooling=False'
function Invoke-TabSql([string]$Query){
    $cmd=$db.CreateCommand()
    try {
        $cmd.Transaction=$tx
        $cmd.CommandText=$Query
        $cmd.ExecuteScalar()
    } finally { $cmd.Dispose() }
}
try {
    $db.Open()
    $tx=$db.BeginTransaction()
    Invoke-TabSql "SET LOCK_TIMEOUT 5000; SET XACT_ABORT ON; SET QUOTED_IDENTIFIER ON; IF DB_NAME()<>'SRO_VT_SHARD' THROW 51105,'Wrong database',1;"
    $schema='TabTest'+[guid]::NewGuid().ToString('N')
    Invoke-TabSql "SAVE TRANSACTION TabFixture;"
    Invoke-TabSql "CREATE SCHEMA $schema"
    Invoke-TabSql "CREATE TABLE $schema._RefShopTab(ID int,CodeName128 varchar(129),Country int);
      INSERT $schema._RefShopTab VALUES(1,'same',15),(2,'same',16),(0,'zero',15),(-1,'negative',15),(3,REPLICATE('X',129),15);"
    Invoke-TabSql ($definition.Replace('ALTER PROCEDURE','CREATE PROCEDURE').Replace('dbo.',"$schema."))
    Invoke-TabSql "DECLARE @id int,@long varchar(129)=REPLICATE('X',129);
      EXEC @id=$schema._FindRefShopTab 'same'; IF @id<>0 THROW 51106,'Ambiguous',1;
      EXEC @id=$schema._FindRefShopTab 'zero'; IF @id<>0 THROW 51107,'Zero ID',1;
      EXEC @id=$schema._FindRefShopTab 'negative'; IF @id<>0 THROW 51108,'Negative ID',1;
      EXEC @id=$schema._FindRefShopTab @long; IF @id<>3 THROW 51109,'Max length',1;
      ROLLBACK TRANSACTION TabFixture;"
    $original=Invoke-TabSql "SELECT OBJECT_DEFINITION(OBJECT_ID('dbo._FindRefShopTab','P'))"
    if ($original.Trim().Replace("`r","") -cne $definition.Trim().Replace("`r","")) {
        Invoke-TabSql "IF ISNULL(CONVERT(varchar(64),HASHBYTES('SHA2_256',OBJECT_DEFINITION(OBJECT_ID('dbo._FindRefShopTab','P'))),2),'')<>'AFB7CE25DDC050B590D4255BCB83DD2CCD2AC5F062D5DB02BDCD01AB5617DC6F' THROW 51110,'Unexpected source version',1;"
        if($Apply){
            $dir=New-Item -ItemType Directory -Path "$PSScriptRoot/../../../build/ShopTab-$([guid]::NewGuid().ToString('N'))"
            [IO.File]::WriteAllText("$($dir.FullName)/_FindRefShopTab.sql",$original)
            Write-Output $dir.FullName
        }
        Invoke-TabSql $definition
    }
    $count=Invoke-TabSql $verify
    Write-Output "PASS $count tabs, NULL, blank, missing, duplicate, nonpositive IDs, max length"
    if ($Apply){$tx.Commit(); Write-Output 'COMMIT'}else{$tx.Rollback(); Write-Output 'ROLLBACK'}
} finally {
    if ($tx -and $tx.Connection){$tx.Rollback()}
    $db.Dispose()
}

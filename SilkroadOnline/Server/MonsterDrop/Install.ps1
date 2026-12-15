param([switch]$Apply)
$ErrorActionPreference='Stop'
$definition=Get-Content "$PSScriptRoot/Insert.sql" -Raw -Encoding UTF8
$verify=Get-Content "$PSScriptRoot/Verify.sql" -Raw -Encoding UTF8
$db=New-Object System.Data.SqlClient.SqlConnection 'Server=.;Database=SRO_VT_SHARD;Integrated Security=True;TrustServerCertificate=True;Pooling=False'
function Invoke-MonsterDropSql([string]$query){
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
    Invoke-MonsterDropSql "SET LOCK_TIMEOUT 5000; SET XACT_ABORT OFF; IF DB_NAME()<>'SRO_VT_SHARD' THROW 51310,'Database mismatch',1;"
    $schema='DropTest'+[guid]::NewGuid().ToString('N')
    Invoke-MonsterDropSql "CREATE SCHEMA $schema"
    Invoke-MonsterDropSql "SELECT TOP(0) * INTO $schema._RefMonster_AssignedItemDrop FROM dbo._RefMonster_AssignedItemDrop;
        SELECT ID,Service,CodeName128,TypeID1,TypeID2,TypeID3 INTO $schema._RefObjCommon FROM dbo._RefObjCommon;
        CREATE INDEX ix_code ON $schema._RefObjCommon(CodeName128);
        CREATE UNIQUE INDEX ix_id ON $schema._RefObjCommon(ID);
        CREATE TABLE $schema._RefMagicOpt(ID smallint,MOptName128 varchar(129),MLevel int);
        INSERT $schema._RefMagicOpt VALUES (1,'test1',1),(2,'test2',2),(3,'test3',3),(4,'test4',4),(5,'test5',5),(6,'test6',6),(7,'test7',7),(8,'test8',8),(9,'test9',9);"
    $copy=$definition.Replace('ALTER PROCEDURE','CREATE PROCEDURE').Replace('dbo.',"$schema.")
    Invoke-MonsterDropSql $copy
    $count=Invoke-MonsterDropSql ($verify.Replace('$(Fixture).',"$schema."))
    $tx.Rollback()
    Write-Output "PASS legacy rows=$count, update, repeat, rental, nine options and failure cases. Fixture rolled back."
    $tx=$db.BeginTransaction()
    Invoke-MonsterDropSql "SET LOCK_TIMEOUT 5000; SET XACT_ABORT ON; SET ANSI_NULLS ON; SET QUOTED_IDENTIFIER ON;"
    $original=Invoke-MonsterDropSql "SELECT OBJECT_DEFINITION(OBJECT_ID('dbo._InsertRefMonster_AssignedItemDrop','P'))"
    $signature="SELECT parameter_id,name,user_type_id,max_length,precision,scale,is_output FROM sys.parameters WHERE object_id=OBJECT_ID('dbo._InsertRefMonster_AssignedItemDrop') AND parameter_id<=35 ORDER BY parameter_id FOR XML RAW,TYPE"
    $before=Invoke-MonsterDropSql "SELECT CONVERT(nvarchar(max),($signature))"
    # SQL Server stores an ALTERed procedure with a CREATE header.
    $installed=$original.Trim().Replace("`r","") -creplace '^CREATE PROCEDURE dbo\._InsertRefMonster_AssignedItemDrop\b','ALTER PROCEDURE dbo._InsertRefMonster_AssignedItemDrop'
    if ($installed -cne $definition.Trim().Replace("`r","")) {
        Invoke-MonsterDropSql "IF ISNULL(CONVERT(varchar(64),HASHBYTES('SHA2_256',OBJECT_DEFINITION(OBJECT_ID('dbo._InsertRefMonster_AssignedItemDrop','P'))),2),'')<>'79FA5F5A8C6C30BFF06E4AB8243AF035FDF61A20406CABADAE451FD9A3108CCA' THROW 51811,'Unexpected source version',1;"
        if($Apply){
            $dir=New-Item -ItemType Directory -Path "$PSScriptRoot/../../../build/MonsterDrop-$([guid]::NewGuid().ToString('N'))"
            [IO.File]::WriteAllText("$($dir.FullName)/_InsertRefMonster_AssignedItemDrop.sql",$original)
            Write-Output $dir.FullName
        }
        Invoke-MonsterDropSql $definition
    }
    $after=Invoke-MonsterDropSql "SELECT CONVERT(nvarchar(max),($signature))"
    if($before -cne $after){throw 'Legacy parameter mismatch'}
    Invoke-MonsterDropSql "IF (SELECT COUNT(*) FROM sys.parameters WHERE object_id=OBJECT_ID('dbo._InsertRefMonster_AssignedItemDrop'))<>35 THROW 51814,'Parameter count mismatch',1;
        IF (SELECT COUNT(DISTINCT referenced_minor_name) FROM sys.dm_sql_referenced_entities('dbo._InsertRefMonster_AssignedItemDrop','OBJECT') WHERE referenced_id=OBJECT_ID('dbo._RefMonster_AssignedItemDrop'))<>26 THROW 51812,'Binding mismatch',1;"
    if($Apply){$tx.Commit(); Write-Output 'COMMIT'}else{$tx.Rollback(); Write-Output 'ROLLBACK'}
} finally {
    if ($tx -and $tx.Connection){$tx.Rollback()}
    $db.Dispose()
}

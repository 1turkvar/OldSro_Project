param([switch]$Apply,[switch]$TestOnly)
$ErrorActionPreference='Stop'
if($TestOnly -and $Apply){throw 'Choose one mode'}
$c=New-Object System.Data.SqlClient.SqlConnection 'Server=.;Database=SRO_VT_SHARD;Integrated Security=True;TrustServerCertificate=True;Pooling=False'
$c.Open()
function Invoke-PetSQL([string]$sql) {
    $cmd=$c.CreateCommand()
    try {
        $cmd.Transaction=$tx
        $cmd.CommandText=$sql
        $cmd.ExecuteScalar()
    } finally { $cmd.Dispose() }
}
function Invoke-PetBatches([string]$sql) {
    foreach($b in ($sql -split '(?im)^[ \t]*GO[ \t]*\r?$')) {
        if($b.Trim()){Invoke-PetSQL $b}
    }
}
$lookup=Get-Content "$PSScriptRoot/Lookup.sql" -Raw -Encoding UTF8
$fixture=Get-Content "$PSScriptRoot/Verify.sql" -Raw -Encoding UTF8
$schema='testPet'+[guid]::NewGuid().ToString('N')
$tx=$c.BeginTransaction()
try {
    Invoke-PetSQL "CREATE SCHEMA $schema"
    Invoke-PetBatches ($fixture.Replace('$(Fixture).',"$schema.").Replace('-- LOOKUP',$lookup.Replace('dbo.',"$schema.")))
} finally { if($tx.Connection){$tx.Rollback()} }
Write-Output 'Fixture PASS, rolled back'
if($TestOnly){$c.Dispose(); return}
$tx=$c.BeginTransaction()
try {
    Invoke-PetSQL "SET LOCK_TIMEOUT 5000; SET XACT_ABORT ON; IF DB_NAME()<>'SRO_VT_SHARD' THROW 51000,'database',1;"
    $hashes=@{
        _ClearAllStaleCharacters='FF02113C69405E657C71EFAC2DC53B92D0C294C331E2DD3EC534C5D4FE35169A'
        _DeleteCharData_NoTX='D49D37356736591E743EB0CF9B26F640131E11D6EA09F2F977BFD714D20306D6'
        _GetEngagedCOSID='F1E498CD7E63C3FA4AD890CCC83D834CADD266FD9CD1A03FDDFBA370361B63DE'
    }
    $defs=@{}
    foreach($name in $hashes.Keys) {
        $src=Invoke-PetSQL "SELECT OBJECT_DEFINITION(OBJECT_ID('dbo.$name'))"
        $hash=[BitConverter]::ToString([Security.Cryptography.SHA256]::Create().ComputeHash([Text.Encoding]::UTF8.GetBytes($src))).Replace('-','')
        if($hash -ne $hashes[$name]){throw "Unexpected or already migrated dbo.$name"}
        $defs[$name]=$src
    }
    Invoke-PetSQL "IF OBJECT_ID('dbo._CharacterCOS') IS NOT NULL OR OBJECT_ID('dbo._DeleteOwnedCOS_NoTX') IS NOT NULL THROW 51000,'name collision',1;"
    Invoke-PetBatches $lookup
    $stale=$defs['_ClearAllStaleCharacters'] -replace 'CREATE PROCEDURE _ClearAllStaleCharacters','ALTER PROCEDURE dbo._ClearAllStaleCharacters'
    $stale=$stale.Replace('BEGIN TRANSACTION', "SET XACT_ABORT ON; BEGIN TRANSACTION; SET @DelState=NULL;").Replace('from _char with(nolock)','from _char with(UPDLOCK,HOLDLOCK)').Replace('if (@DelState <> 0)','if (@DelState <> 0 AND @CharIDToDel>0 AND EXISTS(SELECT 1 FROM dbo._DeletedChar WITH(UPDLOCK,HOLDLOCK) WHERE CharID=@CharIDToDel AND UserJID=@UserJID))').Replace('from _User with (nolock) where UserJID = @UserJID and CharID','from _User with (UPDLOCK,HOLDLOCK) where CharID')
    $stale=$stale -replace '(?is)declare @engaged_cos int.*?(?=delete _CharSkill where)',@'
DECLARE @Return_Del_COS int;
                EXEC @Return_Del_COS=dbo._DeleteOwnedCOS_NoTX @CharIDToDel;
                IF ISNULL(@Return_Del_COS,0)<>1
                BEGIN
                    CLOSE char_cursor;
                    DEALLOCATE char_cursor;
                    ROLLBACK TRANSACTION;
                    RETURN -3;
                END;

'@
    $data=$defs['_DeleteCharData_NoTX'] -replace 'CREATE  PROCEDURE _DeleteCharData_NoTX','ALTER PROCEDURE dbo._DeleteCharData_NoTX'
    $data=$data.Replace('@charid','@CharID') -replace '(?im)^as\s*\r?\n',"AS
    IF ISNULL(@CharID,0)<=0 OR XACT_STATE()<>1 RETURN -5;
"
    $data=$data -replace '(?is)declare @COSID\s+int.*?(?=delete _CharSkill where)',"DECLARE @Return_Del_COS int;
    EXEC @Return_Del_COS=dbo._DeleteOwnedCOS_NoTX @CharID;
    IF ISNULL(@Return_Del_COS,0)<>1 RETURN -5;
    "
    if(!$data.Contains('XACT_STATE()') -or !$stale.Contains('SET @DelState=NULL')){throw 'guard'}
    foreach($body in @($data,$stale)){
        if(!$body.Contains('dbo._DeleteOwnedCOS_NoTX') -or $body.Contains('EngagedCOS')){throw 'COS replacement'}
        Invoke-PetSQL $body
    }
    # The stale-character procedure creates its log table on first use. Bind it only for validation.
    Invoke-PetSQL "SAVE TRANSACTION PetBinding; IF OBJECT_ID('dbo._TempRemovedStaleChar') IS NULL CREATE TABLE dbo._TempRemovedStaleChar(CharID int,UserJID int,CharName varchar(17),DeletedDate datetime,strDesc varchar(256));"
    foreach($name in $hashes.Keys){
        $count=Invoke-PetSQL "SELECT COUNT(*) FROM sys.dm_sql_referenced_entities('dbo.$name','OBJECT')"
        Write-Output "$name references $count"
    }
    Invoke-PetSQL "ROLLBACK TRANSACTION PetBinding; DECLARE @r int; EXEC @r=dbo._GetEngagedCOSID '__PetTestMissingNameOver16'; IF @r<>-1 THROW 51000,'unknown name',1;"
    if($Apply){$tx.Commit(); Write-Output 'SRO_VT_SHARD COMMIT'}else{Write-Output 'Dry run PASS, rolling back'}
} finally {if($tx.Connection){$tx.Rollback()}; $c.Dispose()}

$ErrorActionPreference='Stop'
$targets=@(
    @{DB='SRO_VT_ACCOUNT';Trigger='trgPaygate_Trans_Log';File='Account.sql';Original='8344E122C254EDE946D14732799A8244E93BEFBE21B409BBF30440000AD64323'},
    @{DB='SILKROAD_R_SHARD';Trigger='_SK_SILK_TR_U';File='SilkAudit.sql';Original='27C17495906F4886A0537A2333E5B5477E5BF574BF26F55823B27686DDB35E09'}
)
$cn=[System.Data.SqlClient.SqlConnection]::new('Server=.;Database=master;Integrated Security=True;TrustServerCertificate=True;Pooling=False')
$cn.Open()
$tx=$cn.BeginTransaction()
function Invoke-TriggerBatch([string]$statement){
    $cmd=$cn.CreateCommand()
    $cmd.Transaction=$tx
    $cmd.CommandText=$statement
    $cmd.ExecuteScalar()
}
function Get-CanonicalDefinition([string]$text){
    return ($text.Trim().Replace([string][char]13,'') -replace '^(ALTER|CREATE)\s+TRIGGER\s+','TRIGGER ')
}
function Get-TriggerTextHash([string]$text){
    $sha=[Security.Cryptography.SHA256]::Create()
    try {return [BitConverter]::ToString($sha.ComputeHash([Text.Encoding]::UTF8.GetBytes($text))).Replace('-','')}
    finally {$sha.Dispose()}
}
try {
    Invoke-TriggerBatch 'SET LOCK_TIMEOUT 5000; SET XACT_ABORT ON;'
    foreach($t in $targets){
        $db=$t.DB
        $name=$t.Trigger
        Invoke-TriggerBatch "USE [$db]"
        if((Invoke-TriggerBatch 'SELECT DB_NAME()') -ne $db){throw 'Database mismatch'}
        $batches=(Get-Content -LiteralPath (Join-Path $PSScriptRoot $t.File) -Raw) -split '(?im)^\s*GO\s*$'
        $definition=($batches | Where-Object {$_.Trim().StartsWith('ALTER TRIGGER')}).Trim()
        $getText="SELECT OBJECT_DEFINITION(OBJECT_ID('dbo.$name','TR'))"
        $old=Invoke-TriggerBatch $getText
        if(!$old -or $old -is [DBNull]){throw "Missing trigger $name"}
        if((Get-TriggerTextHash $old) -ne $t.Original -and (Get-CanonicalDefinition $old) -cne (Get-CanonicalDefinition $definition)){
            throw "Review changed trigger $name before install"
        }
        foreach($batch in $batches){
            if($batch.Trim()){Invoke-TriggerBatch $batch}
        }
        if((Get-CanonicalDefinition (Invoke-TriggerBatch $getText)) -cne (Get-CanonicalDefinition $definition)){throw "Definition mismatch $name"}
        if((Invoke-TriggerBatch "SELECT COUNT(*) FROM sys.dm_sql_referenced_entities('dbo.$name','OBJECT') WHERE is_incomplete=1") -ne 0){
            throw "Unresolved reference in $name"
        }
        "$db.dbo.$name verified"
    }
    $tx.Commit()
    'COMMITTED'
} catch {
    if($tx.Connection){$tx.Rollback()}
    throw
} finally {$cn.Dispose()}

$ErrorActionPreference='Stop'
$table='##GreenbookTest_'+[guid]::NewGuid().ToString('N')
$query=(Get-Content build/greenbook-check/claim.sql -Raw).Replace('dbo._WriteOutResetPlayTime',$table)
if($query.Contains('_WriteOutResetPlayTime') -or !$query.Contains($table) -or $query -notmatch '@now=(\d+),@day=(\d+)'){throw 'unexpected SQL'}
$stamp=[int]$Matches[1]
$day=[int]$Matches[2]
$cs='Server=.;Database=SRO_VT_ACCOUNT;Integrated Security=true;Pooling=false'
$a=New-Object System.Data.SqlClient.SqlConnection $cs
$b=New-Object System.Data.SqlClient.SqlConnection $cs
$lock=New-Object System.Data.SqlClient.SqlConnection $cs
function Invoke-ClaimTestSql($db,$text){
    $c=$db.CreateCommand()
    $c.CommandText=$text
    try { $c.ExecuteScalar() } finally { $c.Dispose() }
}
try {
    $a.Open();$b.Open();$lock.Open()
    Invoke-ClaimTestSql $lock "CREATE TABLE $table(LatestResetTime int NOT NULL);"
    $one=$a.CreateCommand();$one.CommandText=$query
    $two=$b.CreateCommand();$two.CommandText=$query
    Invoke-ClaimTestSql $lock "BEGIN TRAN; SELECT COUNT(*) FROM $table WITH(TABLOCKX,HOLDLOCK)" | Out-Null
    $x=$one.ExecuteReaderAsync()
    $y=$two.ExecuteReaderAsync()
    Start-Sleep -Milliseconds 250
    Invoke-ClaimTestSql $lock 'COMMIT'
    $r=$x.GetAwaiter().GetResult();[void]$r.Read();$v=$r.GetInt32(0);$r.Dispose()
    $r=$y.GetAwaiter().GetResult();[void]$r.Read();$w=$r.GetInt32(0);$r.Dispose()
    if($v+$w -ne 0 -or [Math]::Abs($v) -ne $stamp){throw 'race'}
    if((Invoke-ClaimTestSql $a "SELECT COUNT(*) FROM $table") -ne 1){throw 'duplicate row'}
    if((Invoke-ClaimTestSql $b $query) -ne -$stamp){throw 'duplicate reset'}
    $tomorrow=$query.Replace("@now=$stamp,@day=$day","@now=$($stamp+86400),@day=$($day+86400)")
    Invoke-ClaimTestSql $a "ALTER TABLE $table ADD CHECK(LatestResetTime <= $stamp)"
    $failed=$false
    try {Invoke-ClaimTestSql $b $tomorrow} catch {if($_.Exception.GetBaseException().Number -ne 547){throw};$failed=$true}
    if(!$failed -or (Invoke-ClaimTestSql $b 'SELECT @@TRANCOUNT') -ne 0 -or (Invoke-ClaimTestSql $a "SELECT MAX(LatestResetTime) FROM $table") -ne $stamp){throw 'rollback'}
    Invoke-ClaimTestSql $a "ALTER TABLE $table NOCHECK CONSTRAINT ALL"
    if((Invoke-ClaimTestSql $b $tomorrow) -ne ($stamp+86400)){throw 'retry'}
    if((Invoke-ClaimTestSql $a $query) -ne -($stamp+86400)){throw 'older request'}
    Write-Output 'PASS SQL concurrent claims, same day, error 547, rollback, retry, stale request'
} finally {
    $lock.Dispose();$b.Dispose();$a.Dispose()
}

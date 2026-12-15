param([switch]$Apply,[switch]$Undo)
$ErrorActionPreference='Stop'
& "$PSScriptRoot/Terrain.ps1"
$db=New-Object System.Data.SqlClient.SqlConnection 'Server=.;Database=SRO_VT_SHARD;Integrated Security=True;TrustServerCertificate=True;Pooling=False'
$cmd=$db.CreateCommand()
try{
    $db.Open()
    $cmd.CommandText=Get-Content "$PSScriptRoot/Move.sql" -Raw -Encoding UTF8
    $cmd.Parameters.Add('@apply',[System.Data.SqlDbType]::Bit).Value=[bool]$Apply
    $cmd.Parameters.Add('@undo',[System.Data.SqlDbType]::Bit).Value=[bool]$Undo
    $count=$cmd.ExecuteScalar()
    Write-Output "Changed=$count Commit=$([bool]$Apply) Undo=$([bool]$Undo)"
}finally{$cmd.Dispose();$db.Dispose()}

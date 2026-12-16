param([string]$Path)

$ErrorActionPreference = 'Stop'
if (!$Path) {
    $latest = Get-ChildItem (Join-Path $PSScriptRoot '..\BinOut\Client_Bin\Log') -Filter 'sro_client_*.log' |
        Sort-Object LastWriteTime -Descending | Select-Object -First 1
    if (!$latest) { throw 'Istemci gunlugu bulunamadi.' }
    $Path = $latest.FullName
}

# Only complete windows. Summaries would count the A/B frames twice.
function Read-PerformanceWindows([string]$File) {
    foreach ($line in [IO.File]::ReadLines((Resolve-Path -LiteralPath $File).Path)) {
        if ($line -notmatch '^\[(\d+:\d+:\d+\.\d+)\] \[T:[0-9A-F]+\] \[RENDER\] \[PERF\] kind=window (.+)$') { continue }
        $row = @{ time = $Matches[1] }
        foreach ($item in ($Matches[2] -split ' ')) {
            $key, $value = $item -split '=',2
            $row[$key] = $value
        }
        if (!$row.limit -or $row.mode -notin 'live','disabled','on','off') { continue }
        $n = [int]$row.frames
        $crowd = [int]$row.crowd_frames
        if ($n -le 0 -or ($crowd -ne 0 -and $crowd -ne $n)) { continue }
        $row.scene = if ($crowd) { 'crowd' } else { 'normal' }
        [pscustomobject]$row
    }
}

function Get-WeightedMean($Rows, $Name, $Weight = 'frames') {
    $sum = 0.0
    $count = 0
    foreach ($r in $Rows) {
        if ($r.$Name -eq 'NA') { continue }
        $sum += [double]($r.$Name.Replace(',','.')) * [int]$r.$Weight
        $count += [int]$r.$Weight
    }
    if ($count) { [math]::Round($sum / $count,3) } else { 'NA' }
}

$windows = @(Read-PerformanceWindows $Path)
if (!$windows.Count) { Write-Warning "Tam PERF araligi yok. Ctrl+F11 ile kayit acin. $Path"; return }
foreach ($group in ($windows | Group-Object scene,mode,interval,buffers)) {
    $rows = $group.Group
    $slow = $rows | Sort-Object { [double]($_.fps.Replace(',','.')) } | Select-Object -First 1
    $ms = ($rows | ForEach-Object { [double]($_.ms.Replace(',','.')) } | Measure-Object -Sum).Sum
    $frames = ($rows | Measure-Object frames -Sum).Sum
    [pscustomobject]@{
        Group = $group.Name
        Seconds = [math]::Round($ms / 1000,2)
        FPS = [math]::Round(1000 * $frames / $ms,2)
        Players = Get-WeightedMean $rows players
        CPU_ms = Get-WeightedMean $rows cpu_ms cpu_n
        GPU_ms = Get-WeightedMean $rows gpu_ms gpu_n
        Present_ms = Get-WeightedMean $rows present_ms
        Draw = Get-WeightedMean $rows draw
        Windows = ($rows | Group-Object limit | ForEach-Object { "$($_.Name)=$($_.Count)" }) -join ' '
        Slowest = "$($slow.time) FPS=$($slow.fps) CPU=$($slow.cpu_ms) GPU=$($slow.gpu_ms) Present=$($slow.present_ms) Draw=$($slow.draw) Limit=$($slow.limit)"
    }
}

param([string]$Path, [switch]$Details)

$ErrorActionPreference = 'Stop'
if (!$Path) {
    $latest = Get-ChildItem (Join-Path $PSScriptRoot '..\BinOut\Client_Bin\Log') -Filter 'sro_client_*.log' |
        Sort-Object LastWriteTime -Descending | Select-Object -First 1
    if (!$latest) { throw 'Istemci gunlugu bulunamadi.' }
    $Path = $latest.FullName
}

# Only complete windows. Summaries would count the A/B frames twice.
function Read-PerformanceWindows([string]$File) {
    $stream = [IO.File]::Open((Resolve-Path -LiteralPath $File).Path,'Open','Read','ReadWrite')
    $reader = [IO.StreamReader]::new($stream)
    $active = 'unknown'
    $pending = $null
    try {
      while ($null -ne ($line = $reader.ReadLine())) {
        # A detail row follows PERF_STATE on the same render thread. Never
        # attach an orphan to the next sample, even at a file boundary.
        if ($pending -and $line -match '^\[[^\]]+\] \[T:([0-9A-F]+)\] \[RENDER\] \[PERF_DETAIL\] kind=window (.+)$') {
            $thread = $Matches[1]
            $extra = @{}
            foreach ($field in ($Matches[2] -split ' ')) {
                $key, $value = $field -split '=',2
                $extra[$key] = $value
            }
            # Old test fixtures use unspecified for the primary record and live for details.
            if ($pending.test -eq 'unspecified' -and $extra.test -eq 'live') { $extra.test = 'unspecified' }
            if ($thread -eq $pending.thread -and $extra.mode -eq $pending.mode -and
                $extra.frames -eq $pending.frames -and $extra.run -eq $pending.run -and
                $extra.renderer -eq $pending.renderer -and $extra.test -eq $pending.test -and
                $extra.instancing -eq $pending.instancing -and $extra.samples -eq $pending.cpu_groups_n -and
                $extra.palette -in 'legacy','packed' -and $extra.ContainsKey('gear_no_queue')) {
                foreach ($key in $extra.Keys) {
                    if ($key -eq 'palette' -or !$pending.ContainsKey($key)) { $pending[$key]=$extra[$key] }
                }
                [pscustomobject]$pending
                $pending = $null
            }
            continue
        }
        if ($pending -and $line -match '\[RENDER\] \[PERF\]') {
            [pscustomobject]$pending
            $pending = $null
        }
        if ($line -match '\[Renderer\] requested=\S+ active=(\S+)') { $active = $Matches[1]; continue }
        if ($line -notmatch '^\[(\d+:\d+:\d+\.\d+)\] \[T:([0-9A-F]+)\] \[RENDER\] \[PERF\] kind=window (.+)$') { continue }
        $row = @{ time = $Matches[1]; thread = $Matches[2]; palette = 'unknown'; renderer = $active; size = 'unknown'; water_size = 'unknown' }
        foreach ($item in ($Matches[3] -split ' ')) {
            $key, $value = $item -split '=',2
            $row[$key] = $value
        }
        if (!$row.limit -or $row.mode -notin 'live','disabled','on','off') { continue }
        $n = [int]$row.frames
        $crowd = [int]$row.crowd_frames
        if ($n -le 0 -or ($crowd -ne 0 -and $crowd -ne $n)) { continue }
        $row.scene = if ($crowd) { 'crowd' } else { 'normal' }
        $pending = $row
      }
      if ($pending) { [pscustomobject]$pending }
    } finally {
        $reader.Dispose()
    }
}

function Get-WeightedMean($Rows, $Name, $Weight = 'frames') {
    $sum = 0.0
    $count = 0
    foreach ($r in $Rows) {
        if (!$r.$Name -or $r.$Name -eq 'NA') { continue }
        $sum += [double]($r.$Name.Replace(',','.')) * [int]$r.$Weight
        $count += [int]$r.$Weight
    }
    if ($count) { [math]::Round($sum / $count,3) } else { 'NA' }
}

$windows = @(Read-PerformanceWindows $Path)
if (!$windows.Count) { Write-Warning "Tam PERF araligi yok. Ctrl+F11 ile kayit acin. $Path"; return }
foreach ($group in ($windows | Group-Object scene,mode,interval,buffers,renderer,size,water_size,palette,test,instancing,occlusion,pose_mode)) {
    $rows = $group.Group
    $slow = $rows | Sort-Object { [double]($_.fps.Replace(',','.')) } | Select-Object -First 1
    $ms = ($rows | ForEach-Object { [double]($_.ms.Replace(',','.')) } | Measure-Object -Sum).Sum
    $frames = ($rows | Measure-Object frames -Sum).Sum
    $summary = [ordered]@{
        Group = $group.Name
        Palette = $rows[0].palette
        PoseMode = $rows[0].pose_mode
        Seconds = [math]::Round($ms / 1000,2)
        FPS = [math]::Round(1000 * $frames / $ms,2)
        Players = if ($rows[0].characters) { Get-WeightedMean $rows players } else { 'NA' }
        Characters = Get-WeightedMean $rows characters
        Reflections = if ($rows[0].reflections) { ($rows | Measure-Object reflections -Sum).Sum } else { 'NA' }
        Reused = if ($rows[0].reused) { ($rows | Measure-Object reused -Sum).Sum } else { 'NA' }
        CPU_ms = Get-WeightedMean $rows cpu_ms cpu_n
        GPU_ms = Get-WeightedMean $rows gpu_ms gpu_n
        Present_ms = Get-WeightedMean $rows present_ms
        Draw = Get-WeightedMean $rows draw
        Windows = ($rows | Group-Object limit | ForEach-Object { "$($_.Name)=$($_.Count)" }) -join ' '
        Slowest = "$($slow.time) FPS=$($slow.fps) CPU=$($slow.cpu_ms) GPU=$($slow.gpu_ms) Present=$($slow.present_ms) Draw=$($slow.draw) Limit=$($slow.limit)"
    }
    if ($Details) {
        $summary['Frames'] = $frames
        $summary['ValidFrames'] = ($rows | ForEach-Object { [int]$_.cpu_groups_n } | Measure-Object -Sum).Sum
        foreach ($metric in 'cpu_model_ms','model_bones_ms','model_rest_ms','cpu_names_ms',
            'scan_ms','scan_n','match_ms','match_n','transform_ms','transform_n','restore_ms','restore_n',
            'callback_ms','callback_n','name_prepare_ms','name_prepare_n','name_atlas_ms','name_atlas_n',
            'name_submit_ms','name_submit_n','gear_unsubmitted','gear_hidden','gear_special','gear_no_queue',
            'slot_batches','slot_instances','mixed_instances','pose_const_draw','pose_tex_draw',
            'pose_bytes','pose_const_bytes','pose_lock_ms','pose_rows_reused','pose_pack_hits','pose_fallback','cycle_items','cycle_rejected','cycle_error','cycle_cache','cycle_cpu_skipped','cycle_clip_hits') {
            $summary[$metric] = Get-WeightedMean $rows $metric cpu_groups_n
        }
        $summary['model_unclassified_ms'] = 'NA'
        if ($summary.Palette -ne 'unknown' -and $summary.ValidFrames -gt 0) {
            $remaining = $summary.model_rest_ms
            foreach ($part in 'scan_ms','match_ms','transform_ms','restore_ms','callback_ms') {
                if ($summary[$part] -eq 'NA') { $remaining = 'NA'; break }
                $remaining -= $summary[$part]
            }
            if ($remaining -ne 'NA') {
                $summary['model_unclassified_ms'] = [math]::Round([math]::Max(0.0,$remaining),3)
            }
        }
    }
    [pscustomobject]$summary
}

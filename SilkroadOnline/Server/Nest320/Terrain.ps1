$ErrorActionPreference='Stop'
$nav=(Resolve-Path "$PSScriptRoot/../../../BinOut/Server_Bin/Data/navmesh").Path
function Read-TerrainPoint([byte[]]$data,[double]$x,[double]$z) {
    $ix=[int][math]::Floor($x/20); $iz=[int][math]::Floor($z/20)
    $u=$x/20-$ix; $v=$z/20-$iz
    $start=$data.Length-180-97*97*4
    $h=$start+4*($ix+97*$iz)
    $t=$start-96*96*8+8*($ix+96*$iz)
    $a=[bitconverter]::ToSingle($data,$h);$b=[bitconverter]::ToSingle($data,$h+4)
    $c=[bitconverter]::ToSingle($data,$h+388);$d=[bitconverter]::ToSingle($data,$h+392)
    if($ix%2 -eq $iz%2){
        if($v -lt $u){$y=(1-$u)*($a-$b)+$v*($d-$b)+$b}
        else{$y=$v*($c-$a)+$a+$u*($d-$c)}
    }elseif(1-$v -lt $u){$y=(1-$u)*($c-$d)+$b+$v*($d-$b)}
    else{$y=(1-$u)*($a-$b)+$v*($c-$a)+$b}
    $block=[int][math]::Floor($ix/16)+6*[int][math]::Floor($iz/16)
    if($data[$data.Length-180+$block] -band 2){$y=[math]::Max([double]$y,[double][bitconverter]::ToSingle($data,$data.Length-144+4*$block))}
    [pscustomobject]@{Y=[math]::Round($y,6);Blocked=($data[$t+4] -band 1);Cell=[bitconverter]::ToUInt16($data,$t)}
}
$old=[IO.File]::ReadAllBytes("$nav/nv_6571.nvm")
$data=[IO.File]::ReadAllBytes("$nav/nv_6671.nvm")
if((Get-FileHash "$nav/nv_6671.nvm").Hash -ne '5D530C08BFF1BF2F60242FA0185F5A10C2EAE65BE67F492E93BDE3480D5A7FE4' -or
   (Get-FileHash "$nav/nv_6571.nvm").Hash -ne 'F799A23375CB9C31F6B9A6A5695D0674362969A5BA885AC93338FBB3198D6D1E'){throw 'Recheck terrain version'}
function Test-SpawnCircle([double]$x,[double]$z){
    $start=$data.Length-180-97*97*4-96*96*8
    $count=0
    for($row=[int][math]::Floor(($z-300)/20);$row -le [math]::Floor(($z+300)/20);$row++){
        for($col=[int][math]::Floor(($x-300)/20);$col -le [math]::Floor(($x+300)/20);$col++){
            $dx=[math]::Max(0.0,[math]::Abs($x-20*$col-10)-10)
            $dz=[math]::Max(0.0,[math]::Abs($z-20*$row-10)-10)
            if($dx*$dx+$dz*$dz -gt 90000){continue}
            if($row -lt 0 -or $row -ge 96 -or $col -lt 0 -or $col -ge 96){return 0}
            if($data[$start+8*($col+96*$row)+4] -band 1){return 0}
            $count++
        }
    }
    return $count
}
foreach($p in @(@(966.37,498.37,236.81),@(1621.19,396.56,266.59))){
    if([math]::Abs((Read-TerrainPoint $data $p[0] $p[1]).Y-$p[2]) -gt 0.01){throw 'Neighbor mismatch'}
}
$points=@(@(19109,1138.43,1865.11,405.11,244.823401),@(19142,1152.92,1895.11,435.11,249.437515))
for($shift=0;$shift -le 460;$shift+=20){
    if((Test-SpawnCircle 1138.43 (1865.11-1920+$shift)) -and (Test-SpawnCircle 1152.92 (1895.11-1920+$shift))){break}
}
if($shift -ne 460){throw 'Unexpected first clear Z translation'}
foreach($p in $points){
    $x=[single]$p[1]; $z=[single]$p[3]
    $from=Read-TerrainPoint $old $x ([single]$p[2])
    $to=Read-TerrainPoint $data $x $z
    $tiles=Test-SpawnCircle $x $z
    if(!$from.Blocked -or $to.Blocked -or !$tiles -or [math]::Abs($to.Y-$p[4]) -gt 0.001){throw "Invalid terrain $($p[0])"}
    Write-Output "$($p[0]) old blocked y=$($from.Y), target y=$($to.Y), cell=$($to.Cell), clear tiles=$tiles"
}

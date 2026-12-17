param([string]$LayoutDirectory, [string]$Client)
$ErrorActionPreference='Stop'
Push-Location (Join-Path $PSScriptRoot '..\..')
try {
    if (!$LayoutDirectory) { $LayoutDirectory='BinOut\Tools\Pk2 Tools\Media_Orj\resinfo' }
    $out='build\guild-check-'+[guid]::NewGuid().ToString('N')
    New-Item -ItemType Directory -Path $out | Out-Null
    cmd /c "call toolchain\env.cmd && cl /nologo /MT /EHsc /Fo$out\guild.obj /Fe$out\guild.exe tools\tests\OldGuild.cpp && $out\guild.exe"
    if ($LASTEXITCODE) {throw 'OldGuild logic failed'}
    $slots=@{
        allianceguildslot=@('9,4,16,16','30,7,97,14','142,7,32,14')
        hostileguildslot=@('9,4,16,16','30,7,97,14','142,7,32,14')
        friendslot=@('20,6,0,0','73,4,16,16','95,7,89,16')
        whisperblockingslot=@('20,6,0,0','73,4,16,16','95,7,89,16')
        letterslot=@('22,4,16,16','43,7,92,14','162,7,140,15')
    }
    $pages=Get-Content SilkroadOnline/Client/client/Windows/OldGuildPages.inl -Raw
    if ($Client) { $image=[Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes((Resolve-Path $Client).Path)) }
    foreach($name in $slots.Keys) {
        $file="if$name.txt"
        $layout=Get-Content -LiteralPath (Join-Path $LayoutDirectory $file) -Raw
        if (!$pages.Contains($file) -or ($Client -and !$image.Contains($file))) {throw "Missing binding $file"}
        $id=if($name -eq 'letterslot'){9}else{10}
        foreach($rect in $slots[$name]) {
            if ($layout -notmatch (':CIFStatic\s*\{[^}]*\bID=INTEGER,"'+$id+'"\s+Rect=RECT,"'+$rect+'"')) {
                throw "$file control $id changed"
            }
            ++$id
        }
    }
    foreach($name in 'guildrelations','warstate') {
        $layout=Get-Content (Join-Path $LayoutDirectory "if$name.txt") -Raw
        if (!$layout.Contains('12,12,427,22') -or !$layout.Contains('com_bg_tile_d.ddj')) {throw "Header mismatch $name"}
    }
    $war=Get-Content (Join-Path $LayoutDirectory 'ifguildwar.txt') -Raw
    foreach($rect in '11,182','186,182','240,182','11,204,403,24','11,250,403,24') {
        if (!$war.Contains('Rect=RECT,"'+$rect+',' ) -and !$war.Contains('Rect=RECT,"'+$rect+'"')) {throw "War column $rect"}
    }
    'PASS 5 slot files, 15 static controls, 2 headers and war columns'
} finally { Pop-Location }

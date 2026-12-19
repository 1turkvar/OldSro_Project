param([string]$LayoutDirectory='BinOut\Tools\Pk2 Tools\Media_Orj\resinfo',
      [string]$Client='build\fast\bin\sro_client.exe')
$ErrorActionPreference='Stop'
Push-Location (Join-Path $PSScriptRoot '..\..')
try {
    & .\tools\tests\OldGuildPages.ps1 -LayoutDirectory $LayoutDirectory -Client $Client
    $image=[Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes((Resolve-Path $Client).Path))
    $contracts=@{
        guildpointup=@{604='Button';605='Button';608='Static';609='Edit';611='Static'}
        guildpositiongrant=@{704='Button';705='Button'}
        guildgrantpower=@{4='Button';5='Button';6='ScrollManager';8='DecoratedStatic';11='Button'}
        guildgrantpowerslot=@{9='Static';10='Static'}
        letterread=@{11='Button';12='Button';13='Button';20='Static';21='Edit'}
        letterwrite=@{11='Button';12='Button';20='Edit';21='Edit'}
        checkbox=@{0='Static'}
    }
    foreach($id in 706..711){$contracts.guildpositiongrant[$id]='CheckBox'}
    foreach($id in 712..717){$contracts.guildpositiongrant[$id]='Static'}
    foreach($id in 11..15){$contracts.guildgrantpowerslot[$id]='CheckBox'}
    $count=0
    foreach($name in $contracts.Keys) {
        $file="if$name.txt"
        $layout=Get-Content -LiteralPath (Join-Path $LayoutDirectory $file) -Raw
        if (!$image.Contains($file) -or !$layout.Contains('Section = Create,')){throw "Missing $file"}
        foreach($id in $contracts[$name].Keys) {
            $pattern=':CIF'+$contracts[$name][$id]+'\s*\{[^}]*\bID=INTEGER,"\s*'+$id+'\s*"'
            if ([regex]::Matches($layout,$pattern).Count -ne 1){throw "$file control $id"}
            ++$count
        }
    }
    $windows='SilkroadOnline\Client\client\Windows'
    $source=Get-Content "$windows\OldGuildDialogs.inl" -Raw
    foreach($call in 'SendLetterRead','OnSendClicked','ApplyClassic','OnDeleteClicked') {
        if ([regex]::Matches($source,"\b$call\(").Count -ne 1){throw "Dispatch $call"}
    }
    if ($source -match 'SendMultiLetter\(|SendLetter\(|SendNetMessage\('){throw 'Duplicate send path'}
    if ((Get-Content "$windows\CIFCommunity.cpp" -Raw).Contains('OpenFromClassic(0)')){throw 'Modern handoff'}
    "PASS $count controls, 7 dialog files and action bindings"
} finally {Pop-Location}

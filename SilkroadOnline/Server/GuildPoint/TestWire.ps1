$ErrorActionPreference='Stop'
Push-Location (Resolve-Path (Join-Path $PSScriptRoot '../../..'))
try {
    $gs='SilkroadOnline/Server/SR_GameServer'
    function Get-DonationFunction([string]$source,[string]$signature){
        $body=Get-Content $source -Raw
        $at=$body.IndexOf($signature)
        if($at -lt 0){throw "Missing $signature"}
        $end=$body.IndexOf("`n}",$at)
        if($end -lt 0){throw "Unclosed $signature"}
        return $body.Substring($at,($end-$at+2))
    }
    @(
        Get-DonationFunction "$gs/Transaction.cpp" 'CGObjPC* trs_sm_guildjob::DonationOwner() const'
        Get-DonationFunction "$gs/OverlappedJobMgr.cpp" 'BOOL COverlappedJobMgr::OnJobResult('
        Get-DonationFunction 'SilkroadOnline/Server/SR_ShardManager/Guild.cpp' 'void CGuildManager::OnDonateSP42('
    ) |Set-Content build/gp-wire.inc -Encoding ascii
    cmd /c "call toolchain\env.cmd && cl /nologo /W4 /EHsc /MT /Ibuild /Fobuild\gp-wire.obj /Febuild\gp-wire.exe SilkroadOnline\Server\GuildPoint\TestWire.cpp && build\gp-wire.exe"
    if($LASTEXITCODE){throw 'Donation message test failed'}
} finally {Pop-Location}

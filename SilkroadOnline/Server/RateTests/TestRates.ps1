$ErrorActionPreference='Stop'
Push-Location (Resolve-Path (Join-Path $PSScriptRoot '../../..'))
try {
    $file='SilkroadOnline/Server/SR_GameServer/GameTime.cpp'
    $code=Get-Content $file -Raw
    function Read-RateSection([string]$first,[string]$after) {
        $a=$code.IndexOf($first)
        $b=$code.IndexOf($after,$a)
        if ($a -lt 0 -or $b -le $a){throw "Missing rate block $first"}
        $code.Substring($a,$b-$a)
    }
    @(
        Read-RateSection 'int LoadRewardPercent(' '// The rates that are only clamped'
        Read-RateSection 'namespace GameRates' 'float   g_fExpRatio ='
        'static void Load() {'
        Read-RateSection 'GameRates::experience.solo=' 'LoadClampedRate("HwanGainFactor"'
        '}'
    ) |Set-Content build/test-rate-load.inc -Encoding ascii
    $code=Get-Content 'SilkroadOnline/Server/SR_GameServer/GObjPC.cpp' -Raw
    Read-RateSection '        nExp = GameRates::Exp(fExp * fRate);' '        // A trainee of a training camp:' |Set-Content build/test-kill.inc -Encoding ascii
    $code=Get-Content 'SilkroadOnline/Server/SR_GameServer/GObjPC_COSManager.cpp' -Raw
    Read-RateSection '    const bool grouped=m_pOwner' '    pData->m_pCOS->OffsetExpPoint(pTarget->m_dwGameID' |Set-Content build/test-goldpet.inc -Encoding ascii
    $code=Get-Content 'SilkroadOnline/Server/ServerCommon/RefItemDrop.cpp' -Raw
    Read-RateSection '    float fDiff = (float)(fRate - 1.0);' '    RefDropClassSel::const_iterator it =' |Set-Content build/test-item.inc -Encoding ascii
    cmd /c "call toolchain\env.cmd && cl /nologo /W4 /EHsc /MT /Ibuild /ISilkroadOnline\Server\SR_GameServer /Fobuild\test-rates.obj /Febuild\test-rates.exe SilkroadOnline\Server\RateTests\TestRates.cpp && build\test-rates.exe"
    if($LASTEXITCODE){throw 'Rate tests failed'}
} finally {Pop-Location}

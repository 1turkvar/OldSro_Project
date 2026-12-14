$ErrorActionPreference='Stop'
Push-Location (Resolve-Path (Join-Path $PSScriptRoot '../../..'))
try {
    $file='SilkroadOnline/Server/SR_GameServer/ConsignmentMgr.cpp'
    $d=Get-Content $file -Raw
    $s=$d.IndexOf('static unsigned char MemberRole')
    $e=$d.IndexOf('static void Reconcile')
    if($s -lt 0 -or $e -le $s){throw 'Missing group code'}
    $d.Substring($s,$e-$s)|Set-Content build/ct-group-test.inc -Encoding ASCII
    cmd /c "call toolchain\env.cmd && cl /nologo /EHsc /MT /Ibuild /ISilkroadOnline /ISilkroadOnline\Server\SR_GameServer /Fobuild\ct-group-test.obj /Febuild\ct-group-test.exe SilkroadOnline\Server\ConsignmentTrade\TestFormation.cpp && build\ct-group-test.exe"
    if($LASTEXITCODE -ne 0){throw 'Group test failed'}
} finally {Pop-Location}

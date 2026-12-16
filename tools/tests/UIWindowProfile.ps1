$ErrorActionPreference='Stop'
Push-Location (Join-Path $PSScriptRoot '..\..')
try {
    $out="build\ui-tests-$([guid]::NewGuid().ToString('N'))"
    New-Item -ItemType Directory -Path $out | Out-Null
    $cl="cl /nologo /MT /EHsc /D_WIN32_WINNT=0x0501 /I. /ISilkroadOnline\Client\client\Core /Fo$out\\"
    cmd /c "call toolchain\env.cmd && $cl /Fe$out\ui.exe tools\tests\UIWindowProfile.cpp SilkroadOnline\Client\client\Windows\CUIWindowSwitch.cpp && $out\ui.exe && $out\ui.exe restart"
    if($LASTEXITCODE){throw 'UI profile regression failed'}
    cmd /c "call toolchain\env.cmd && $cl /Fe$out\tip.exe tools\tests\LiveTooltip.cpp && $out\tip.exe"
    if($LASTEXITCODE){throw 'OldTooltip regression failed'}
    New-Item -ItemType Directory -Path "$out\wire" | Out-Null
    cmd /c "call toolchain\env.cmd && $cl /Fe$out\guild.exe tools\tests\OldGuild.cpp && $out\guild.exe"
    if($LASTEXITCODE){throw 'Guild test failed'}
    $client=Get-Content SilkroadOnline/Client/client/Network/CNetProcessIn.cpp -Raw
    $server=Get-Content SilkroadOnline/Server/SR_GameServer/Game.cpp -Raw
    $a=$client.IndexOf('void CNetProcessIn::OnLiveTooltip(')
    $b=$client.IndexOf('void CNetProcessIn::OnLeaveGame(',$a)
    $client.Substring($a,$b-$a) | Set-Content "$out\ClientReceiver.inc" -Encoding ascii
    $a=$server.IndexOf('UIProfile::WindowStore::Profile s_windows;')
    $b=$server.IndexOf('void CGame::OnTimer_1s(',$a)
    ('namespace {'+$server.Substring($a,$b-$a)) | Set-Content "$out\ServerSender.inc" -Encoding ascii
    cmd /c "call toolchain\env.cmd && $cl /I$out /Fe$out\wire\wire.exe tools\tests\UIWindowWire.cpp && $out\wire\wire.exe"
    if($LASTEXITCODE){throw 'Message test failed'}
    New-Item -ItemType Directory -Path "$out\Server_Bin","$out\SMC_Bin" | Out-Null
    $h=Get-Content JMX_CommonServers/Tools/ServiceManager/Framework/ISMServerArchitecture.h -Raw
    $decl=[regex]::Matches(($h -replace '//[^\r\n]*',''),'virtual\s+([^;{}]+?)\s*=\s*0;')
    if($decl.Count -ne 35){throw 'Interface changed'}
    $decl | ForEach-Object {
        $sig=$_.Groups[1].Value
        $body=if($sig -match 'HasPermission'){'return allowed && !strcmp(pszSecurityDesc,"SMC_Plugin_SR_Config");'}elseif($sig -match '^void '){''}else{'return 0;'}
        "$sig { $body }"
    } | Set-Content "$out/SRConfigMock.inc" -Encoding ascii

    $dll=(Resolve-Path build/fast/bin/SMPlugins/SR_Config.dll).Path
    cmd /c "call toolchain\env.cmd && $cl /DWIN32 /D_WINDOWS /DWIN32_LEAN_AND_MEAN /D_SECURE_SCL_THROWS=1 /DSR_CONFIG_TEST /IJMX_Library /IJMX_ServerFramework /IJMX_CommonServers /I$out /Fe$out\plugin.exe tools\tests\UIWindowPlugin.cpp user32.lib odbc32.lib comctl32.lib"
    if($LASTEXITCODE){throw 'Plugin fixture compile failed'}
    & "$out\plugin.exe" (Resolve-Path $out).Path $dll
    if($LASTEXITCODE){throw 'Plugin test failed'}
} finally {Pop-Location}

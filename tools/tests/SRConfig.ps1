$ErrorActionPreference='Stop'
Set-Location (Join-Path $PSScriptRoot '../..')
$dir=(New-Item -ItemType Directory -Path ('build/srconfig/test-'+[guid]::NewGuid().ToString('N'))).FullName
New-Item -ItemType Directory -Path "$dir\Server_Bin","$dir\SMC_Bin" | Out-Null
$h=Get-Content JMX_CommonServers/Tools/ServiceManager/Framework/ISMServerArchitecture.h -Raw
$decl=[regex]::Matches(($h -replace '//[^\r\n]*',''),'virtual\s+([^;{}]+?)\s*=\s*0;')
if($decl.Count -ne 35){throw 'Interface changed'}
$decl | ForEach-Object {
    $sig=$_.Groups[1].Value
    $body=if($sig -match 'HasPermission'){'return allowed && !strcmp(pszSecurityDesc,"SMC_Plugin_SR_Config");'}elseif($sig -match '^void '){''}else{'return 0;'}
    "$sig { $body }"
} | Set-Content build/srconfig/SRConfigMock.inc -Encoding ascii
cmd.exe /d /c 'call toolchain\env.cmd && cl /nologo /MT /EHa /O2 /DWIN32 /D_WINDOWS /D_WIN32_WINNT=0x0500 /DWIN32_LEAN_AND_MEAN /D_SECURE_SCL_THROWS=1 /DSR_CONFIG_TEST /IJMX_Library /IJMX_ServerFramework /IJMX_CommonServers /I. /Ibuild\srconfig /Fobuild\srconfig\tests.obj /Febuild\srconfig\tests.exe tools\tests\SRConfig.cpp user32.lib odbc32.lib comctl32.lib'
if($LASTEXITCODE){throw 'Compile'}
$dll=(Resolve-Path build/srconfig/release/bin/SMPlugins/SR_Config.dll).Path
& build/srconfig/tests.exe $dir $dll
if($LASTEXITCODE){throw 'Tests'}
if(@(Get-ChildItem "$dir\Server_Bin\*.bak").Count -ne 1){throw 'Backup'}
Write-Output 'PASS one backup'

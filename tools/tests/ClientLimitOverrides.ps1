# Test a source change in an isolated copy. Do not touch the live profile.
$ErrorActionPreference='Stop'
Set-Location (Join-Path $PSScriptRoot '..\..')
$dir='build\override-'+[guid]::NewGuid().ToString('N')
New-Item -ItemType Directory -Path $dir | Out-Null
$src=Get-Content 'SilkroadOnline/Client/client/Core/CClientLevelLimits.h' -Raw
$src=$src.Replace('../../../Server/ServerCommon/','../../SilkroadOnline/Server/ServerCommon/').Replace('../Data/','../../SilkroadOnline/Client/client/Data/').Replace('"ClientLog.h"','"../../SilkroadOnline/Client/client/Core/ClientLog.h"')
$test=Get-Content 'tools/tests/ClientLevelLimits.cpp' -Raw
$test=$test.Replace('../../SilkroadOnline/Client/client/Core/CClientLevelLimits.h','CClientLevelLimits.h')
$test=$test.Replace('assert(Limits::MasteryLimit(119)==119 && Limits::LegacySkill());','assert(Limits::SkillLearnCap()==50 && !Limits::LegacySkill());')
$test=$test.Replace('assert(Limits::AllowsSkill(1,60) && !Limits::AllowsSkill(1,61));','assert(Limits::SkillLearnCap()==50 && Limits::AllowsSkill(1,50) && !Limits::AllowsSkill(1,51));')
$src=$src.Replace('LevelLimits::Skill, FromProfile','LevelLimits::Skill, 50')
Set-Content "$dir\CClientLevelLimits.h" $src -Encoding ascii
Set-Content "$dir\test.cpp" $test -Encoding ascii
cmd /c "call toolchain\env.cmd && cl /nologo /MT /EHsc /D_WIN32_WINNT=0x0501 /Fo$dir\ /Fe$dir\test.exe $dir\test.cpp SilkroadOnline\Client\client\Core\ClientLog.cpp && $dir\test.exe"
if($LASTEXITCODE){throw 'Source override test failed'}
$entries=Get-Content "$dir\Log\*.log" | Select-String 'SkillLearnCap=50 .*source override'
if($entries.Count -ne 2){throw 'Missing source override log'}
$entries

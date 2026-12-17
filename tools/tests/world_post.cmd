@echo off
setlocal
cd /d "%~dp0..\.."
call toolchain\env.cmd
if not exist build\tests mkdir build\tests
cl /nologo /MT /EHsc /Itoolchain\dxsdk\Include /ISilkroadOnline\Client\Landscape\MapEngine /ISilkroadOnline\Client\client\Engine_3D /Fobuild\tests\ /Febuild\tests\world_post.exe tools\tests\world_post.cpp SilkroadOnline\Client\client\Core\SDisplayConfig.cpp toolchain\dxsdk\Lib\x86\d3d9.lib user32.lib
if errorlevel 1 exit /b 1
build\tests\world_post.exe %1
exit /b %ERRORLEVEL%

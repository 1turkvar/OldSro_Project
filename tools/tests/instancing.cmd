@echo off
setlocal
cd /d "%~dp0..\.."
call toolchain\env.cmd
if not exist build\tests mkdir build\tests
cl /nologo /O2 /MT /EHsc /Itoolchain\dxsdk\Include /ISilkroadOnline\Client\client\Renderer /Fobuild\tests\instancing.obj /Febuild\tests\instancing.exe tools\tests\instancing.cpp toolchain\dxsdk\Lib\x86\d3d9.lib user32.lib
if errorlevel 1 exit /b 1
build\tests\instancing.exe
exit /b %ERRORLEVEL%

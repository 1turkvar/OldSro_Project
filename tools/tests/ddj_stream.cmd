@echo off
setlocal
cd /d "%~dp0..\.."
call toolchain\env.cmd
if not exist build\tests mkdir build\tests
set "src=SilkroadOnline\Client\client"
cl /nologo /MT /EHsc /DSRO_CLIENT /FIwinsock2.h /IJMX_Library /Itoolchain\dxsdk\Include /I%src%\Renderer /I%src%\Core /Fobuild\tests\ /Febuild\tests\ddj_stream.exe tools\tests\ddj_stream.cpp %src%\Renderer\DDJTexture.cpp %src%\Core\ClientLog.cpp toolchain\dxsdk\Lib\x86\d3d9.lib toolchain\dxsdk\Lib\x86\d3dx9.lib user32.lib || exit /b 1
build\tests\ddj_stream.exe
exit /b %ERRORLEVEL%

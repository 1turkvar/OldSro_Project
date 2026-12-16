@echo off
setlocal
cd /d "%~dp0"
call ..\..\toolchain\env.cmd
if not exist build mkdir build
..\..\toolchain\ninja\ninja.exe -f engine.ninja
if errorlevel 1 exit /b 1
if /i not "%~1"=="test" exit /b 0
start "" /wait build\SRO_Engine.exe --test
set "result=%errorlevel%"
if exist build\test.log type build\test.log
exit /b %result%

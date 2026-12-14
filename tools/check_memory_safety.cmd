@echo off
setlocal
cd /d "%~dp0.."
call toolchain\env.cmd
if errorlevel 1 exit /b 1
if exist "build\fast\python-embed-3.13.5\python.exe" set "PATH=%CD%\build\fast\python-embed-3.13.5;%PATH%"
python -I tools\check_memory_safety.py %*
exit /b %errorlevel%

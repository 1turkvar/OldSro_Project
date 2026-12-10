@echo off
setlocal
cd /d "%~dp0"

set "FAST_OPT=FAST=1"
set "BIN_SRC=build\fast\bin"
set "CLEAN_OPT="

:parse_args
if "%~1"=="" goto args_done
if /I "%~1"=="release" (
    set "FAST_OPT="
    set "BIN_SRC=build\bin"
) else if /I "%~1"=="clean" (
    set "CLEAN_OPT=clean"
)
shift
goto parse_args
:args_done

set "SERVER_OUT=%~dp0BinOut\Server_Bin"
set "CLIENT_OUT=%~dp0BinOut\Client_Bin"
set "SMC_OUT=%~dp0BinOut\SMC_Bin"

if not exist "toolchain\msvc8sp1\VC\bin\cl.exe" (
    echo [HATA] VC++ 2005 SP1 toolchain bulunamadi.
    echo Once su komutu calistirin:
    echo   powershell -ExecutionPolicy Bypass -File tools\setup.ps1
    exit /b 1
)

echo ============================================================================
echo Derleme baslatiliyor (%FAST_OPT% %CLEAN_OPT%)...
echo ============================================================================
cmd /c build.cmd %FAST_OPT% %CLEAN_OPT% AGENT_XTRAP_DETECTION_OFF=1 servers gameserver gfxfilemanager launcher client smc_all
if errorlevel 1 (
    echo [HATA] Derleme basarisiz oldu!
    exit /b 1
)

echo.
echo ============================================================================
echo CertificationServer derleniyor (Cargo)...
echo ============================================================================
set "CERT_BUILT=0"
where cargo >nul 2>nul
if not errorlevel 1 (
    if exist "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" (
        call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
    )
    cargo build --manifest-path tools\CertificationServer\Cargo.toml --release
    if errorlevel 1 (
        echo [HATA] CertificationServer derlemesi basarisiz oldu!
        exit /b 1
    )
    set "CERT_BUILT=1"
) else (
    echo [UYARI] cargo bulunamadi, CertificationServer atlandi.
)

if not exist "%SERVER_OUT%" mkdir "%SERVER_OUT%"
if not exist "%CLIENT_OUT%" mkdir "%CLIENT_OUT%"
if not exist "%SMC_OUT%\SMPlugins" mkdir "%SMC_OUT%\SMPlugins"

echo.
echo Server dosyalari kopyalaniyor: %SERVER_OUT%
for %%F in (GatewayServer.exe GatewayServer.pdb DownloadServer.exe DownloadServer.pdb MachineManager.exe MachineManager.pdb FarmManager.exe FarmManager.pdb AgentServer.exe AgentServer.pdb GlobalManager.exe GlobalManager.pdb SR_ShardManager.exe SR_ShardManager.pdb SR_GameServer.exe SR_GameServer.pdb) do (
    if exist "%BIN_SRC%\%%F" (
        copy /Y "%BIN_SRC%\%%F" "%SERVER_OUT%\%%F" >nul
        echo   [OK] %%F
    ) else (
        echo   [EKSIK] %BIN_SRC%\%%F
    )
)
if exist "tools\CertificationServer\target\release\CertificationServer.exe" (
    copy /Y "tools\CertificationServer\target\release\CertificationServer.exe" "%SERVER_OUT%\CertificationServer.exe" >nul
    echo   [OK] CertificationServer.exe
)

echo.
echo Client dosyalari kopyalaniyor: %CLIENT_OUT%
for %%F in (sro_client.exe sro_client.pdb Silkroad.exe Silkroad.pdb GFXFileManager.dll GFXFileManager.pdb) do (
    if exist "%BIN_SRC%\%%F" (
        copy /Y "%BIN_SRC%\%%F" "%CLIENT_OUT%\%%F" >nul
        echo   [OK] %%F
    ) else (
        echo   [EKSIK] %BIN_SRC%\%%F
    )
)

echo.
echo SMC dosyalari kopyalaniyor: %SMC_OUT%
for %%F in (smc.exe smc.pdb CommonGuiControl.dll CommonGuiControl.pdb) do (
    if exist "%BIN_SRC%\%%F" (
        copy /Y "%BIN_SRC%\%%F" "%SMC_OUT%\%%F" >nul
        echo   [OK] %%F
    ) else (
        echo   [EKSIK] %BIN_SRC%\%%F
    )
)
if exist "%BIN_SRC%\SMPlugins" (
    for %%F in ("%BIN_SRC%\SMPlugins\*.dll" "%BIN_SRC%\SMPlugins\*.pdb") do (
        copy /Y "%%~fF" "%SMC_OUT%\SMPlugins\%%~nxF" >nul
    )
    echo   [OK] SMPlugins\*.dll / *.pdb
)

echo.
echo Tamamlandi!
echo   Server: %SERVER_OUT%
echo   Client: %CLIENT_OUT%
echo   SMC:    %SMC_OUT%
exit /b 0

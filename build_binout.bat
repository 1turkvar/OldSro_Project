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
set "CERT_CPP_OUT=%SERVER_OUT%\CertificationCpp"
set "CERT_RUST_SRC=tools\CertificationServer\target"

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
    cargo build --manifest-path tools\CertificationServer\Cargo.toml --release --target-dir "%CERT_RUST_SRC%"
    if errorlevel 1 (
        echo [HATA] CertificationServer derlemesi basarisiz oldu!
        exit /b 1
    )
    set "CERT_BUILT=1"
) else (
    echo [UYARI] cargo bulunamadi, CertificationServer atlandi.
)

if not exist "%SERVER_OUT%\." mkdir "%SERVER_OUT%" || exit /b 1
if not exist "%CLIENT_OUT%\." mkdir "%CLIENT_OUT%" || exit /b 1
if not exist "%SMC_OUT%\SMPlugins\." mkdir "%SMC_OUT%\SMPlugins" || exit /b 1
if not exist "%CERT_CPP_OUT%\." mkdir "%CERT_CPP_OUT%" || exit /b 1

echo.
echo Server dosyalari kopyalaniyor: %SERVER_OUT%
for %%F in (GatewayServer.exe GatewayServer.pdb DownloadServer.exe DownloadServer.pdb MachineManager.exe MachineManager.pdb FarmManager.exe FarmManager.pdb AgentServer.exe AgentServer.pdb GlobalManager.exe GlobalManager.pdb SR_ShardManager.exe SR_ShardManager.pdb SR_GameServer.exe SR_GameServer.pdb) do (
    call :copy_required "%BIN_SRC%" "%SERVER_OUT%" "%%F" || exit /b 1
)
if "%CERT_BUILT%"=="1" (
    call :copy_required "%CERT_RUST_SRC%\release" "%SERVER_OUT%" "CertificationServer.exe" || exit /b 1
)

echo.
echo C++ CertificationServer dosyalari kopyalaniyor: %CERT_CPP_OUT%
for %%F in (CertificationServer.exe ServerFrameworkRes.dll) do (
    call :copy_required "%BIN_SRC%" "%CERT_CPP_OUT%" "%%F" || exit /b 1
)

echo.
echo Client dosyalari kopyalaniyor: %CLIENT_OUT%
for %%F in (sro_client.exe sro_client.pdb Silkroad.exe Silkroad.pdb GFXFileManager.dll GFXFileManager.pdb) do (
    call :copy_required "%BIN_SRC%" "%CLIENT_OUT%" "%%F" || exit /b 1
)

echo.
echo SMC dosyalari kopyalaniyor: %SMC_OUT%
for %%F in (smc.exe smc.pdb CommonGuiControl.dll CommonGuiControl.pdb) do (
    call :copy_required "%BIN_SRC%" "%SMC_OUT%" "%%F" || exit /b 1
)
for %%P in (CAS ConcurrentUserLog IPBlock ModulePatch Notice SR_Notice SR_Scheduler SR_Statistics SR_UserData SR_UserEdit SR_UserLog SR_UserPunishment Security ServerControl UserControl UserStatistics) do (
    if not exist "%BIN_SRC%\SMPlugins\%%P.dll" (
        echo   [EKSIK] "%BIN_SRC%\SMPlugins\%%P.dll"
        exit /b 1
    )
)
for %%F in ("%BIN_SRC%\SMPlugins\*.dll" "%BIN_SRC%\SMPlugins\*.pdb") do (
    if exist "%%~fF" (
        call :copy_required "%BIN_SRC%\SMPlugins" "%SMC_OUT%\SMPlugins" "%%~nxF" || exit /b 1
    )
)

echo.
echo Tamamlandi!
echo   Server: %SERVER_OUT%
echo   C++ CertificationServer: %CERT_CPP_OUT%
echo   Client: %CLIENT_OUT%
echo   SMC:    %SMC_OUT%
exit /b 0

:copy_required
if not exist "%~1\%~3" (
    echo   [EKSIK] "%~1\%~3"
    exit /b 1
)
set "COPY_DEST_ATTR="
for %%D in ("%~2\%~3") do set "COPY_DEST_ATTR=%%~aD"
if /I "%COPY_DEST_ATTR:~0,1%"=="d" (
    echo   [HATA] "%~2\%~3" bir dizin.
    exit /b 1
)
copy /Y "%~1\%~3" "%~2\%~3" >nul
if errorlevel 1 (
    echo   [HATA] "%~1\%~3" kopyalanamadi.
    exit /b 1
)
echo   [OK] %~3
exit /b 0

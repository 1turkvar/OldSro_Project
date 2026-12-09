@echo off
setlocal
cd /d "%~dp0"

set "FAST_OPT=FAST=1"
set "BUILD_DIR=build\fast"
set "BIN_SRC=build\fast\bin"
set "NINJA_FILE=build\fast\build.ninja"
set "DO_CLEAN=0"

:parse_args
if "%~1"=="" goto args_done
if /I "%~1"=="release" (
    set "FAST_OPT="
    set "BUILD_DIR=build"
    set "BIN_SRC=build\bin"
    set "NINJA_FILE=build\build.ninja"
) else if /I "%~1"=="clean" (
    set "DO_CLEAN=1"
)
shift
goto parse_args
:args_done

set "CLIENT_OUT=%~dp0BinOut\Client_Bin"

if not exist "toolchain\msvc8sp1\VC\bin\cl.exe" (
    echo [HATA] VC++ 2005 SP1 toolchain bulunamadi.
    echo Once su komutu calistirin:
    echo   powershell -ExecutionPolicy Bypass -File tools\setup.ps1
    exit /b 1
)

if not exist "toolchain\ninja\ninja.exe" (
    echo [HATA] Ninja bulunamadi ^(toolchain\ninja\ninja.exe^).
    exit /b 1
)

call "toolchain\env.cmd"
where python >nul 2>nul || (
    echo [HATA] Python PATH uzerinde bulunamadi.
    exit /b 1
)

if "%DO_CLEAN%"=="1" (
    if exist "%BUILD_DIR%" (
        echo [TEMIZLIK] %BUILD_DIR% siliniyor...
        rmdir /s /q "%BUILD_DIR%"
    )
)

echo ============================================================================
echo sro_client.exe derleniyor (%FAST_OPT%)...
echo ============================================================================
python -I tools\gen_ninja.py %FAST_OPT%
if errorlevel 1 (
    echo [HATA] Ninja dosyasi olusturulamadi!
    exit /b 1
)

toolchain\ninja\ninja.exe -f "%NINJA_FILE%" client
if errorlevel 1 (
    echo [HATA] sro_client.exe derlemesi basarisiz oldu!
    exit /b 1
)

if not exist "%CLIENT_OUT%" mkdir "%CLIENT_OUT%"

echo.
echo Client dosyalari kopyalaniyor: %CLIENT_OUT%
for %%F in (sro_client.exe sro_client.pdb) do (
    if exist "%BIN_SRC%\%%F" (
        copy /Y "%BIN_SRC%\%%F" "%CLIENT_OUT%\%%F" >nul
        if errorlevel 1 (
            echo   [HATA] %%F kopyalanamadi ^(dosya acik olabilir^).
            exit /b 1
        )
        echo   [OK] %%F
    ) else (
        echo   [EKSIK] %BIN_SRC%\%%F
        exit /b 1
    )
)

echo.
echo [TAMAM] sro_client.exe hazir: %CLIENT_OUT%\sro_client.exe
exit /b 0

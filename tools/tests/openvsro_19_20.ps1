$ErrorActionPreference = 'Stop'
Set-Location (Join-Path $PSScriptRoot '../..')
function Get-SourceSection($path, $begin, $end) {
    $source = [IO.File]::ReadAllText((Resolve-Path $path))
    $i = $source.IndexOf($begin)
    if ($i -lt 0) { throw $begin }
    $j = $source.IndexOf($end, $i)
    if ($j -lt 0) { throw $end }
    $source.Substring($i, $j - $i)
}
$c = 'SilkroadOnline/Client/client'
$table = Get-Content "$c/Effects/EffectEnumTables.cpp" -Raw
if ([regex]::Matches($table,'\{ NULL, 0xFFFFFFFF \}').Count -ne 16) { throw 'Effect table tails' }
foreach ($ext in 'cpp','h') {
    $pool = Get-Content "$c/Core/PMLTagPools.$ext" -Raw
    foreach ($tag in 1..5) {
        if (!$pool.Contains("0x504D4C30303${tag}0000ui64")) { throw "PML tag $tag in $ext" }
    }
}
if (Test-Path 'build/fast/build.ninja') {
    $lines = @(Get-Content build/fast/build.ninja | Where-Object { $_.Contains('CGame.obj') -and $_.Contains('SWorld.obj') })
    if (!$lines.Count) { throw 'No FAST link inputs' }
    foreach ($line in $lines) {
        if ($line.IndexOf('CGame.obj') -gt $line.IndexOf('SWorld.obj')) { throw 'Static object order' }
    }
    Write-Output 'PASS FAST CGame before SWorld'
}
Write-Output 'PASS 16 effect tables and five PML tags in both files'
$src = @'
#include <windows.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct SClientSettings { DWORD dwLanguage; BYTE by12C,byLoginOption12E,byLoginOption129; };
'@
$src += "`n" + (Get-SourceSection "$c/Core/CGame.cpp" '    struct SLanguageName' '    // The data tables of LoadGameData')
$src += @'
struct CIGIDObject {
    static CIGIDObject* live;
    static CIGIDObject* GetGidObject(DWORD){return live;}
    bool IsExactKindOf(int* kind){return this==expected;}
    static CIGIDObject* expected;
};
CIGIDObject *CIGIDObject::live, *CIGIDObject::expected;
int g_CICCosRuntimeClass;
struct CICCos : CIGIDObject {
    WORD m_wActiveStates;
    struct { struct { struct { WORD wRegionID; float x; } place; } serverPos; } m_movement;
};
int pickup(CIGIDObject* obj){
    CIGIDObject::live=obj;
    struct Info { DWORD dwCosId; WORD wLastRegionId; float afLastPos[3]; } info={1,8,{11,0,0}};
    Info* pCos=&info;
    do {
        WORD wRegion;
        const float* pSearchPos;
'@
$src += Get-SourceSection "$c/Objects/CDropItemManager.cpp" '        CIGIDObject* pLive =' '        DWORD dwGid = 0;'
$src += @'
        return wRegion*100+(int)*pSearchPos;
    } while(false);
    return -1;
}
unsigned __int64 sizeAfter(unsigned __int64 m_qwFileSize,unsigned __int64 m_qwIoPos){
'@
$src += Get-SourceSection 'JMX_Library/gfx/GFXFileManager/CPFileManager.cpp' '    if ((__int64)m_qwFileSize <=' '    return TRUE;'
$src += @'
    return m_qwFileSize;
}
int main(){
    SClientSettings init={0,1,1,1},s=init;
    ApplyDefaultLanguage(s,ReadStartupLanguage(s,"Turkey"));
    assert(s.dwLanguage==7 && !s.by12C && s.byLoginOption12E && !s.byLoginOption129);
    s=init;ApplyDefaultLanguage(s,ReadStartupLanguage(s,"Vietnam"));
    assert(!s.by12C && s.byLoginOption129 && s.byLoginOption12E && !s.dwLanguage);
    s=init;ApplyDefaultLanguage(s,ReadStartupLanguage(s,"Korean"));
    assert(!s.dwLanguage && s.by12C && s.byLoginOption129);
    for(int i=0;i<2;++i){
        s=init;ApplyDefaultLanguage(s,i && ReadStartupLanguage(s,"unknown"));
#ifdef CLIENT_DEFAULT_LANGUAGE
        assert(s.dwLanguage==CLIENT_DEFAULT_LANGUAGE && !s.by12C && !s.byLoginOption129);
#else
        assert(!s.dwLanguage && s.by12C && s.byLoginOption129);
#endif
    }
    CICCos pet;CIGIDObject other;CIGIDObject::expected=&pet;
    pet.m_movement.serverPos.place.wRegionID=4;pet.m_movement.serverPos.place.x=5;
    pet.m_wActiveStates=0;
    assert(pickup(&pet)==405 && pickup(NULL)==811 && pickup(&other)==-1);
    pet.m_wActiveStates=0x400;assert(pickup(&pet)==-1);
    assert(sizeAfter(11,20)==20 && sizeAfter(20,11)==20);
    assert(sizeAfter(12,0x8000000000000000ui64)==12);
    assert(sizeAfter(0xffffffffffffffffui64,11)==11);
    puts("PASS startup language, pet position/type, GFX signed size");
}
'@
New-Item -ItemType Directory -Force build/tests | Out-Null
Set-Content -LiteralPath build/tests/open1920.cpp -Value $src -Encoding ascii
foreach($option in '/DCLIENT_DEFAULT_LANGUAGE=4','/DCLIENT_DEFAULT_LANGUAGE=7','/UCLIENT_DEFAULT_LANGUAGE'){
    $out = 'build\tests\open1920_' + ($option -replace '[^a-zA-Z0-9]', '')
    cmd.exe /d /c "call toolchain\env.cmd && cl /nologo /MT /EHsc $option /Fo$out.obj /Fe$out.exe build\tests\open1920.cpp && $out.exe"
    if($LASTEXITCODE){throw "Failed $option"}
}

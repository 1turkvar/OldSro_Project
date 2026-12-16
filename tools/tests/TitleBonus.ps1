$ErrorActionPreference='Stop'
Push-Location "$PSScriptRoot/../.."
try {
    $src=Get-Content SilkroadOnline/Server/SR_GameServer/TitleAchievementManager.cpp -Raw
    $i=$src.IndexOf('static BYTE titleSource;')
    $j=$src.IndexOf('DWORD ActiveId(')
    if($i -lt 0 -or $j -le $i){throw 'Missing bonus routine'}
    New-Item -ItemType Directory -Force build/title-tests|Out-Null
    $prefix=@'
#include <windows.h>
#include <stdio.h>
#include <assert.h>
#include <set>
#include "SilkroadOnline/TitleData.h"
static std::set<WORD> g_mapParamDef;
static int skipped;
enum { GLOG_WARN=1 };
static void GameLog_Write(int,const char*,const char*,...){++skipped;}
class CGItem;
struct Keeper {
    void Update(){}
    int count; float sum;
    void RemoveFromAll(DWORD){count=0;sum=0;}
    void Set(WORD p,int kind,DWORD,float v){assert(p<512 && kind>=0 && kind<=2);++count;sum+=v;}
};
struct Skills {
    int count;
    void RemoveItemResists(CGItem*){count=0;}
    void AddItemResist(int i,DWORD,void*){assert(i>=0 && i<17);++count;}
};
struct CGObjPC {
    DWORD GetCharID(){return 1;}
    Keeper m_Param; Skills m_SkillBlock; int updates;
    void UpdateSpeed(){}
    void SendCharStats(){++updates;}
};
'@
    $suffix=@'
int main(){
    LOAD_DEFINITIONS
    CGObjPC p={0}; DWORD last=0;int n=0;
    for(int i=0;i<_countof(TitleData::titles);++i){
        const TitleData::Title& t=TitleData::titles[i];
        ChangeBonus(&p,last,t.id);
        assert((p.m_Param.count+p.m_SkillBlock.count>0)==(t.opt!=0 && t.opt!=544 && t.opt!=545));
        if(t.opt) ++n;
        if(t.opt==569 || t.opt==570 || t.opt==576 || t.opt==577) assert(p.m_Param.sum==t.value);
        int before=p.updates;
        ChangeBonus(&p,t.id,t.id);
        assert(before==p.updates);
        last=t.id;
    }
    ChangeBonus(&p,last,0);
    assert(!p.m_Param.count && !p.m_SkillBlock.count && n==115);
    assert(skipped==4);
    printf("PASS %d supported, %d skipped, 196 transitions, repeated equip and clear (mock keeper)\n",n-skipped,skipped);
}
'@
    $defs=Get-Content SilkroadOnline/Server/SR_GameServer/ParamKeeper.cpp | ForEach-Object {if($_ -match '^\s*\{\s*(\d+),'){"g_mapParamDef.insert($($Matches[1]));"}}
    $suffix=$suffix.Replace('LOAD_DEFINITIONS',($defs -join ' '))
    ($prefix+[Environment]::NewLine+$src.Substring($i,$j-$i)+$suffix)|Set-Content build/title-tests/bonus.cpp -Encoding ascii
    cmd /c 'call toolchain\env.cmd && cl /nologo /MT /I. build\title-tests\bonus.cpp /Fobuild\title-tests\bonus.obj /Febuild\title-tests\bonus.exe && build\title-tests\bonus.exe'
    if($LASTEXITCODE){throw 'Bonus test failed'}
} finally {Pop-Location}

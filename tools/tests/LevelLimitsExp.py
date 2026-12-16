"""Run the actual positive EXP loops against small reference tables, without game services."""
from pathlib import Path
import subprocess
root = Path(__file__).resolve().parents[2]
gs = root / "SilkroadOnline/Server/SR_GameServer"
def block(file, start, end):
    src = (gs / file).read_text(encoding="latin1")
    begin = src.index(start)
    return src[begin:src.index(end, begin)]
player = block("GObjPC.cpp", "__int64 nUnapplied = nExp;", "if (!nExp && !nSkillExp && nNewLevel")
pet = block("GObjCOS_Pet.cpp", "const int nLevelCap = nOwnerLevel", "\n    else\n    {\n        nExp = 0;")
test = r'''
#include "../SilkroadOnline/Server/ServerCommon/LevelLimits.h"
#include <assert.h>
#include <stdio.h>
#include <string>
typedef unsigned char BYTE;
struct CGameReferenceData {} data;
CGameReferenceData* g_pGameReferenceData=&data;
CGameReferenceData* GetSingleton_CGameReferenceData(){return &data;}
struct RefObjChar { int Lvl; std::string DescStrID128; } refs[122];
struct Record { RefObjChar* m_pRefObj; };
int missing=0,broken=0;
__int64 threshold=100;
BYTE levels[122];
const BYTE* GameReferenceData_GetLevelData(CGameReferenceData*,int level)
{ assert(level>=1 && level<=120); return level==missing?NULL:&levels[level]; }
__int64 LevelRow_GetExp(const BYTE*){return threshold;}
__int64 LevelData_GetExp(const BYTE*){return threshold;}
const RefObjChar* GameReferenceData_FindObjByCodeName(CGameReferenceData*,const std::string& name)
{ int id=(unsigned char)name[0]; return id==broken?NULL:&refs[id]; }
void player(int nNewLevel,__int64 nRemain,__int64 nExp,int expected,__int64 offset,__int64 applied)
{
    const BYTE* pRow=&levels[nNewLevel];
    PLAYER_LOOP
    assert(nNewLevel==expected && nRemain==offset && nExp==applied);
}
void pet(int byOldLevel,int nOwnerLevel,__int64 nOldOffset,__int64 nExp,int expected,__int64 offset,__int64 applied)
{
    Record record={&refs[byOldLevel]};
    Record* pRecord=&record;
    const BYTE* m_pLevelData=&levels[byOldLevel];
    PET_LOOP
    else nExp=0;
    assert(nLevel==expected && nNew==offset && nExp==applied);
}
int main()
{
    for(int i=1;i<=120;++i){refs[i].Lvl=i;refs[i].DescStrID128.assign(1,(char)(i+1));}
    player(109,0,99,109,99,99);
    player(109,0,100,110,0,100);
    player(108,50,400,110,99,249);
    player(110,99,100,110,99,0);
    missing=109;
    player(108,50,400,108,99,49);
    missing=0;
    threshold=4044607839i64;
    player(110,0,10000000000i64,110,4044607838i64,4044607838i64);
    threshold=100;
    LevelLimits::Current().value[LevelLimits::Player]=120;
    player(109,0,5000,120,99,1199);
    pet(109,120,0,300,110,99,199);
    pet(100,100,50,200,100,99,49);
    pet(101,100,50,200,101,50,0);
    broken=102;
    pet(100,110,50,200,101,99,149);
    puts("PASS 11 production EXP loop cases");
}
'''
(root / "build/LevelLimitsExp.cpp").write_text(test.replace("PLAYER_LOOP",player).replace("PET_LOOP",pet),encoding="ascii")
subprocess.run(["cmd","/c",r"call toolchain\env.cmd && cl /nologo /EHsc /MT /Fobuild\LevelLimitsExp.obj /Febuild\LevelLimitsExp.exe build\LevelLimitsExp.cpp && build\LevelLimitsExp.exe"],cwd=root,check=True)

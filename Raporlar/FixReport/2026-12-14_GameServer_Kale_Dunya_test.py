"""VC8 harness for the actual binding, audit and guild timer serialization code."""
from pathlib import Path
import tempfile,subprocess
root=Path(__file__).resolve().parents[1]
gs=root/'SilkroadOnline/Server/SR_GameServer'
event=(gs/'EventArg.cpp').read_text('latin1')
guild=(gs/'SiegeFortressCommon.cpp').read_text('latin1')
def cut(s,start,end):
    i=s.index(start)
    return s[i:s.index(end,i)]
src=r"""
#include <windows.h>
#include <map>
#include <string>
#include <vector>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include "FortressWorld.h"
void check(bool b,int line){if(!b){printf("FAIL %d\n",line);exit(1);}}
#define CHECK(x) check(!!(x),__LINE__)
struct Stream {
    std::vector<BYTE> bytes;
    template<class T> void Write(T x){
        const BYTE* a=(const BYTE*)&x;bytes.insert(bytes.end(),a,a+sizeof(T));
    }
};
class CSiegeFortress {
public:
    WORD m_w10;
    DWORD server;
    WORD GetWord10(){return m_w10;}
    void SetWorldAndServer(WORD id,DWORD n){m_w10=id;server=n;}
    void Emit(Stream* pStream);
};
class CGameWorld {
public:
    int a,b;
    virtual int Slot31(){return 0;}
    int Slot41(){return a;}
    int Slot42(){return 123;}
    int Slot44(){return b;}
    DWORD Slot45(){return 456;}
};
class CGameWorld_Siege:public CGameWorld {
public:
    CSiegeFortress* f;
    int resets;
    CGameWorld_Siege():f(NULL),resets(0){}
    int Slot31(){return 1;}
    CSiegeFortress* GetFortress(){return f;}
    void SetFortress(CSiegeFortress* p){f=p;}
    void ResetTimers(){++resets;}
};
class CGameWorldMgr {
public:
    typedef std::map<DWORD,CGameWorld*> WorldMap;
    WorldMap worlds;
    WorldMap& GetWorlds(){return worlds;}
} mgr;
CGameWorldMgr* g_pGameWorldMgr=&mgr;
struct CSiegeFortressMgr {
    typedef std::map<DWORD,CSiegeFortress*> FortressMap;
    FortressMap forts;
    FortressMap& GetFortresses(){return forts;}
    CSiegeFortress* FindFortress(DWORD id){return forts.count(id)?forts[id]:NULL;}
} siege;
CSiegeFortressMgr* g_pSiegeFortressMgr=&siege;
struct RefSiegeFortress { int FortressID;std::string CodeName128,Name;BYTE Service; };
struct CReferenceData {std::vector<RefSiegeFortress*> m_vecSiegeFortress;} data;
struct WorldRef {DWORD ID;std::string ConfigGroupCodeName128;};
int GLOG_WARN=1,g_wGameServerIndex=2;
std::vector<std::string> logs;
void GameLog_Write(int,const char* tag,const char* fmt,...){
    CHECK(!strcmp(tag,"FortressWorld"));
    char s[1536];va_list a;va_start(a,fmt);vsprintf_s(s,sizeof(s),fmt,a);va_end(a);
    logs.push_back(s);
}
@functions@
void Bind(CGameWorld* pWorld,WorldRef* pRef,DWORD dwFortressID,int nAssocServer,
          std::string strFortress,std::string strAssoc){
    const char* pszCodeName="INS_FORT_TEST";
@binding@
}
void CSiegeFortress::Emit(Stream* pStream){
@emit@
}
int main(){
    CSiegeFortress f={0,0},other={0,0};
    CGameWorld_Siege world;
    CGameWorld normal;
    siege.forts[42]=&f;
    RefSiegeFortress row={42,"FORT_TEST","Example",1};
    WorldRef ref={79,"GROUP_TEST"};
    data.m_vecSiegeFortress.push_back(&row);
    Bind(&world,&ref,42,0,"FORT_TEST","AREA");
    CHECK(!world.f && !world.resets && logs.size()==1);
    CHECK(logs[0].find("reason=area_not_bound FortressID=42 WorldID=79")!=std::string::npos);
    CHECK(logs[0].find("ConfigGroup=GROUP_TEST")!=std::string::npos);
    CHECK(logs[0].find("REF_REGION_BIND_ASSOC_SERVER=AREA")!=std::string::npos);
    AuditFortressWorlds(&mgr,&data);
    CHECK(logs.size()==2 && logs[1].find("FortressID=42 CodeName128=FORT_TEST Name=Example")!=std::string::npos);
    for(int i=0;i<3;++i){
        Stream s;f.Emit(&s);CHECK(s.bytes.size()==10);
        for(int j=0;j<10;++j)CHECK(s.bytes[j]==(j==0 || j==5 ? 1:0));
    }
    CHECK(logs.size()==2);
    CHECK(!strcmp(FortressBindingError(true,1,"",0,"",0,NULL),"missing_fortress_config"));
    CHECK(!strcmp(FortressBindingError(true,1,"x",0,"",0,NULL),"unknown_fortress_code"));
    CHECK(!strcmp(FortressBindingError(true,1,"x",42,"",0,NULL),"missing_area_config"));
    CHECK(!strcmp(FortressBindingError(true,1,"x",42,"a",1,NULL),"missing_fortress_instance"));
    CHECK(!strcmp(FortressBindingError(true,65535,"x",42,"a",1,&f),"invalid_world_id"));
    Bind(&normal,&ref,42,2,"FORT_TEST","AREA");
    CHECK(!f.m_w10 && logs.back().find("not_siege_world")!=std::string::npos);
    CHECK(!FortressWorldForGuild(NULL,79,&f));
    CHECK(!FortressWorldForGuild(&mgr,0xFFFF,&f));
    CHECK(!FortressWorldForGuild(&mgr,79,&f));
    mgr.worlds[79]=NULL;CHECK(!FortressWorldForGuild(&mgr,79,&f));
    mgr.worlds[79]=&normal;CHECK(!FortressWorldForGuild(&mgr,79,&f));
    mgr.worlds[79]=&world;
    Bind(&world,&ref,42,2,"FORT_TEST","AREA");
    CHECK(f.m_w10==79 && f.server==2 && world.f==&f && world.resets==1);
    CHECK(!FortressWorldForGuild(&mgr,79,&other));
    logs.clear();AuditFortressWorlds(&mgr,&data);CHECK(logs.empty());
    for(int mask=0;mask<4;++mask){
        world.a=mask&1;world.b=mask&2;
        Stream actual,expected;
        f.Emit(&actual);
        expected.Write<BYTE>(world.a?0:1);
        if(!world.a)expected.Write<DWORD>(123);
        expected.Write<BYTE>(world.b?0:1);
        if(!world.b)expected.Write<DWORD>(456);
        CHECK(actual.bytes==expected.bytes);
    }
    puts("PASS binding, diagnostics, 3 unbound logins, sparse ID, invalid links, 4 wire layouts");
}
"""
src=src.replace('@functions@',cut(event,'CGameWorld* FortressWorldForGuild(', '// sub_5F5B60'))
src=src.replace('@binding@',cut(event,'        const bool siegeWorld =','        pWorld->Init(pRef);'))
src=src.replace('@emit@',cut(guild,'    CGameWorld* world = FortressWorldForGuild(', '    if (!dwGuildID)'))
with tempfile.TemporaryDirectory(dir=root/'build') as tmp:
    Path(tmp,'test.cpp').write_text(src,encoding='latin1')
    for opts in (['/Od','/RTC1'],['/O2']):
        subprocess.run(['cl','/nologo','/W4','/EHa','/GS','/MT','/I'+str(gs),*opts,'test.cpp'],cwd=tmp,check=True)
        subprocess.run([str(Path(tmp,'test.exe'))],cwd=tmp,check=True,timeout=20)

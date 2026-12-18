$ErrorActionPreference='Stop'
Set-Location (Join-Path $PSScriptRoot '../..')
$gs='SilkroadOnline/Server/SR_GameServer'
$game=Get-Content "$gs/Game.cpp" -Raw
$job=Get-Content "$gs/GameSJ_TempleOfHaroerisGate.cpp" -Raw
$actor=Get-Content "$gs/TriggeredActor.cpp" -Raw
function Get-HaroerisPart($s,$a,$b) {
    $i=$s.IndexOf($a)
    if($i -lt 0){throw $a}
    $j=$s.IndexOf($b,$i+$a.Length)
    if($j -lt 0){throw $b}
    $s.Substring($i,$j-$i)
}
$src=@'
#include <windows.h>
#include <stdio.h>
#include <map>
#include <string>
#include <vector>
#define CHECK(x) do {if(!(x)){printf("failed line %d %s\n",__LINE__,#x);exit(1);}}while(0)
enum {MSG_TEMPLE_WORLD_NOTIFY=0x300C};
int pending,allocs,broadcasts,forwarded,failActor,teleports,spawn,commands;
bool failRead,missing,failAlloc;
struct CMsg {
    int op,len;BYTE data[16];
    int cursor;
    CMsg():op(0),len(0),cursor(0){}
    template<class T> void Read(T& v){CHECK(cursor+sizeof(v)<=len);memcpy(&v,data+cursor,sizeof(v));cursor+=sizeof(v);}
    void SetOpcode(int v){op=v;}
    int GetOpcode(){return op;}
    void SkipRemaining(){}
    void WriteBytes(void* p,int n){CHECK(len+n<=16);memcpy(data+len,p,n);len+=n;}
} last;
struct Net {
    CMsg* AllocMsg(BOOL){if(failAlloc)return NULL;++allocs;++pending;return new CMsg;}
    void ReleaseMsg(CMsg* p){CHECK(p && pending>0);--pending;delete p;}
} net,*g_pBSNet=&net;
struct TriggeredActorStep {
    std::map<std::string,__int64> m_mapValue;
    int FindValue(std::string k,__int64* v){if(!m_mapValue.count(k))return 0;*v=m_mapValue[k];return 1;}
    std::map<std::string,std::string> params;
    void SetParam(const char* value,const char* key){params[key]=value;}
    std::string* FindParam(const char* key){return params.count(key)?&params[key]:NULL;}
    int GetMsgPtr(__int64* v){return FindValue("MsgPtr",v);}
};
struct TriggeredActorCommand {TriggeredActorCommand(const char*,const char*){}};
unsigned __int64 TriggeredActor_HashName(std::string s){return s=="Temple_Of_Haroeris"?1:2;}
struct CTriggeredActor {TriggeredActorStep step;TriggeredActorStep* AddStep(){return &step;}};
struct CTriggeredActorMgr {
    std::map<unsigned __int64,CTriggeredActor*> m_mapActor;
    CTriggeredActor* CreateActor(DWORD,const char*,const char* n){
        int k=(int)TriggeredActor_HashName(n);if(failActor==k)return NULL;
        return m_mapActor[k]=new CTriggeredActor;
    }
    void PushCommand(TriggeredActorCommand* p){++commands;delete p;}
    void Clear(){while(!m_mapActor.empty()){delete m_mapActor.begin()->second;m_mapActor.erase(m_mapActor.begin());}}
};
struct CGameWorldLayer {CTriggeredActorMgr m_ActorMgr;} layerObj;
struct CGameWorld {
    void SendToInstance(WORD,CMsg* p){net.ReleaseMsg(p);}
    std::vector<int> layers;
    int GetRefRow(){return 1;}
    WORD GetID(){return 4;}
    std::vector<int>* GetLayers(){return &layers;}
    CGameWorldLayer* GetLayer(WORD id){return id==2?&layerObj:NULL;}
} worldObj;
struct CPublicInstance {CGameWorld* m_pWorld;} inst={&worldObj};
DWORD GameWorld_MakeKey(WORD w,WORD l){return MAKELONG(w,l);}
struct CPublicInstanceWorldMgr {
    void UnbindWorldLayer(WORD,WORD){CHECK(false);}
    typedef std::map<WORD,WORD> BoundLayerMap;
    BoundLayerMap m_mapBoundLayer;
    CPublicInstance* Find(DWORD* k){return missing?NULL:&inst;}
    CPublicInstance* BindWorldLayer(WORD w,WORD l){CHECK(!m_mapBoundLayer.count(w));m_mapBoundLayer[w]=l;return &inst;}
} mgr;
CPublicInstanceWorldMgr* g_pPublicInstanceWorldMgr=&mgr;
CPublicInstance* TempleGate_Bind(DWORD*){CHECK(false);return NULL;}
void BSAssertFail(){CHECK(false);}
CPublicInstanceWorldMgr* GetSingleton_CPublicInstanceWorldMgr(){return &mgr;}
int GetSingleton_CGameReferenceData(){return 0;}
const BYTE* GameReferenceData_FindWorldRef(int,DWORD w){return w==17?(const BYTE*)"INS_TEMPLE_HARO":NULL;}
const char* TempleWorldName(const BYTE* p){return (const char*)p;}
#define Util_StrCompareLocale strcmp
void LogPrintf(int,const char*,...){}
int GameSJ_ScheduleLogLevel(){return 0;}
struct Worlds {
    CGameWorld* FindByCodeName(const std::string&){return &worldObj;}
    void Broadcast(CMsg* p){last=*p;++broadcasts;net.ReleaseMsg(p);}
} worlds;
Worlds* GetSingleton_CGameWorldMgr(){return &worlds;}
struct GAME_POINT {};
struct GAME_GATE {struct Info {struct Kind {int nKind;} x;} info;};
void GamePoint_InitTarget(GAME_POINT*){}
int TempleGate_ReadGates(GAME_GATE* g,GAME_POINT*,const BYTE*,WORD,DWORD,WORD){
    CHECK(g[0].info.x.nKind==g[1].info.x.nKind);spawn=g[0].info.x.nKind;return failRead;
}
void TempleGate_AddTeleports(CPublicInstance*,GAME_GATE*,DWORD*,WORD,BOOL add){if(add)teleports+=2;}
struct CGameSJ_TempleOfHaroerisGate {
    DWORD m_dwGateWorld;WORD m_wGateLayer,m_wWorld,m_wLayer;BYTE m_by73,m_by71;
    void WriteGateStates(CMsg* p){BYTE states[8]={0};p->WriteBytes(states,8);}
    void OpenGates();int CloseGates();
};
struct CMainProcess {static void SendToShardManager(CMsg* p){last=*p;++forwarded;net.ReleaseMsg(p);}};
struct CGObjPC {static CGObjPC* FindPCByJID(DWORD){return NULL;} void SendMsgToPeer(CMsg*){}};
struct CGame:CGObjPC {};
struct CTriggerDataPrototype {int Load(){return 1;}};
void TriggerData_LoadDelay(void*,DWORD*){}
void TriggerData_LoadTrigger(void*,std::string*){}
struct CTriggeredMsgSender {
    struct CTriggerData : CTriggerDataPrototype {
        std::string m_strTarget,m_strTrigger;
        TriggeredActorStep* m_pStep;
        CMsg* m_pMsg;
        DWORD m_dwJID,m_dwDelay;
        CTriggerData(CTriggeredMsgSender*,TriggeredActorStep* s):m_pStep(s),m_pMsg(NULL),m_dwJID(0){}
        void GetParamDword(const char*,DWORD*){}
        int Load();
        BOOL Send();
    };
    int AddMsgData(TriggeredActorStep*);
    std::vector<CTriggerData*> m_queueData;
};
struct Process {struct Info {int bTeenage;} m_ShardInfo;} proc,*g_pMainProcess=&proc;
struct CAssociationReputationMgr {
    struct Points {int nHunter,nRobber;} m_Anubis,m_Haroeris;
    int m_nAnubisWinner,m_nHaroerisWinner;
    BOOL DecideTempleWinner(int);
    BOOL UpdateTemple(int){return TRUE;}
};
'@
$src+="`n"+"enum{`n"+(Get-HaroerisPart (Get-Content "$gs/GObj.h" -Raw) 'GOBJ_SPAWN_IN_SET       =' '};')+"};`n"
$sm='SilkroadOnline/Server/SR_ShardManager'
$src+="`n"+"enum{`n"+(Get-HaroerisPart (Get-Content "$sm/AssociationReputation.h" -Raw) 'ASSOC_TEMPLE_ANUBIS     =' '// The points of one temple.')
$src+=(Get-HaroerisPart (Get-Content "$sm/AssociationReputation.cpp" -Raw) 'BOOL CAssociationReputationMgr::DecideTempleWinner(' '// ----')
$src+="`n"+(Get-HaroerisPart $game 'int TempleGate_SpawnKind(' '// The wave spawner')
$src+=(Get-HaroerisPart $game 'BOOL TempleGate_StartHaroeris(' '}  // namespace')
$src+=(Get-HaroerisPart $game 'bool TempleGate_CloseHaroeris(' '// sub_419900')
$src+=(Get-HaroerisPart $game 'void GameMsg_3CDE_TempleGate(CMsg* pMsg)' '// sub_41A9C0')
$src+=(Get-HaroerisPart $job 'void CGameSJ_TempleOfHaroerisGate::OpenGates()' 'namespace')
$src+=(Get-HaroerisPart $job 'int CGameSJ_TempleOfHaroerisGate::CloseGates()' '// ----')
$src+=(Get-HaroerisPart $actor 'BOOL CTriggeredMsgSender::CTriggerData::Send()' '// ----')
$src+=(Get-HaroerisPart $actor 'int CTriggeredMsgSender::CTriggerData::Load()' '// CTriggeredPortalSpawner::')
$src+=(Get-HaroerisPart $actor 'int CTriggeredMsgSender::AddMsgData(' '// CTriggeredMsgSender::vf05')
$src+=@'
int main(){
    worldObj.layers.resize(3);
    CGameSJ_TempleOfHaroerisGate j={17,2,17,2,3,1};
    CTriggeredActorMgr& a=layerObj.m_ActorMgr;
    for(int n=0;n<1000;++n){
        missing=true;j.OpenGates();missing=false;j.CloseGates();
        failRead=true;j.OpenGates();failRead=false;
        failActor=1;j.OpenGates();failActor=2;j.OpenGates();failActor=0;
        CHECK(!pending && !broadcasts && mgr.m_mapBoundLayer.empty() && a.m_mapActor.empty());
    }
    CHECK(allocs==4000);
    failAlloc=true;j.OpenGates();failAlloc=false;
    CHECK(mgr.m_mapBoundLayer.empty());
    CHECK(!TempleGate_OpenHaroeris(99,2,3,4) && !TempleGate_OpenHaroeris(17,3,3,4));
    CHECK(!TempleGate_OpenHaroeris(17,2,4,4));
    for(int i=3;i>=0;--i){
        j.m_by73=(BYTE)i;int b=broadcasts,t=teleports,c=commands;
        j.OpenGates();j.OpenGates();
        CHECK(commands==c+1 && broadcasts==b+1 && !pending && mgr.m_mapBoundLayer[17]==2);
        CHECK(teleports==t+(i?2:0) && (!i || spawn==(i==3?GOBJ_SPAWN_NOT_IN_SET:i==2?GOBJ_SPAWN_HUNTER:GOBJ_SPAWN_TRADER_THIEF)));
        CHECK(last.op==0x300C && last.len==12 && last.data[0]==0x18 && last.data[1]==12 && last.data[2]==1 && last.data[3]==i);
        CHECK(!TempleGate_CloseHaroeris(17,1) && !TempleGate_CloseHaroeris(99,2) && mgr.m_mapBoundLayer.size()==1);
        if(i==3){
            CTriggeredMsgSender sender;
            CHECK(sender.AddMsgData(&a.m_mapActor[2]->step)==1);
            CTriggeredMsgSender::CTriggerData& d=*sender.m_queueData[0];
            failAlloc=true;CHECK(!d.Send());failAlloc=false;
            CHECK(d.Send() && !d.Send() && forwarded==1 && !pending);
            CHECK(last.op==0x7CE6 && last.len==5 && memcmp(last.data,"\x01\x11\x00\x02\x00",5)==0);
            CHECK(!sender.AddMsgData(&a.m_mapActor[2]->step));
            delete sender.m_queueData[0];
        }
        j.CloseGates();j.CloseGates();
        CHECK(broadcasts==b+2 && last.len==4 && last.data[0]==0x19 && last.data[1]==12 && !pending);
        CHECK(mgr.m_mapBoundLayer.empty());a.Clear();
    }
    CAssociationReputationMgr rep;
    int cases[][4]={{0,0,0,3},{0,20,20,3},{0,21,20,1},{0,20,21,2},{1,20,21,3}};
    for(int r=0;r<5;++r){
        proc.m_ShardInfo.bTeenage=cases[r][0];
        rep.m_Haroeris.nHunter=cases[r][1];rep.m_Haroeris.nRobber=cases[r][2];
        CHECK(rep.DecideTempleWinner(1) && rep.m_nHaroerisWinner==cases[r][3]);
        BYTE open[16]={2,17,0,0,0,2,0,(BYTE)rep.m_nHaroerisWinner,1,2,3,4,5,6,7,8};
        BYTE close[7]={3,17,0,2,0,1,0};
        CMsg in,out;in.WriteBytes(open,16);out.WriteBytes(close,7);
        int before=broadcasts;
        GameMsg_3CDE_TempleGate(&in);
        CHECK(last.len==12 && memcmp(last.data+3,open+7,9)==0);
        in.cursor=0;GameMsg_3CDE_TempleGate(&in);
        GameMsg_3CDE_TempleGate(&out);out.cursor=0;GameMsg_3CDE_TempleGate(&out);
        CHECK(last.len==4 && last.data[0]==0x19 && broadcasts==before+2);
        CHECK(mgr.m_mapBoundLayer.empty() && !pending);a.Clear();
    }
    puts("PASS ShardManager normal/draw/teenage and manual 0x3CDE open/close");
    {TempleNotice guard(net.AllocMsg(FALSE));}
    {TempleNotice guard(net.AllocMsg(FALSE));worlds.Broadcast(guard.Take());}
    CHECK(!pending);
    puts("PASS 4000 failed opens, winners 0-3, duplicate open/close, layer isolation, actor rollback, delayed send, packet bytes, zero outstanding messages");
}
'@
New-Item -ItemType Directory -Force build/tests|Out-Null
Set-Content -Encoding ascii build/tests/haroeris.cpp $src
cmd.exe /d /c "call toolchain\env.cmd && cl /nologo /O2 /MT /EHsc /Fobuild\tests\haroeris.obj /Febuild\tests\haroeris.exe build\tests\haroeris.cpp && build\tests\haroeris.exe"
if($LASTEXITCODE){throw 'Haroeris regression failed'}

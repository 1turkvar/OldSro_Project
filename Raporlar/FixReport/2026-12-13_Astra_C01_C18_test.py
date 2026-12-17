r"""Offline VC8 tests. Run from the repo after call toolchain\env.cmd."""
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
gs = root / "SilkroadOnline/Server/SR_GameServer"
sm = gs.parent / "SR_ShardManager"
cl = root / "SilkroadOnline/Client/client"
common = root / "JMX_CommonServers"
gm = common / "GlobalManager"
ui = common / "Tools/ServiceManager/Plugins/SR_UserData"


def src(path):
    return path.read_text(encoding="latin1")


def part(text, start, end):
    i = text.index(start)
    return text[i:text.index(end, i)] + "\n"


def func(text, name):
    return part(text, name, "\n}") + "}\n"


jobs = src(gm / "GlobalManagerJobs.cpp")
relay = src(root / "JMX_ServerFramework/ServerFramework/ServerProcess.cpp")
assert func(relay, "bool RelayMsgToBody_6008(").count("ReleaseMsg(pMsg)") == 4
cash = part(jobs, "// Relay owns", "\n    }")
assert "ReleaseMsg" not in cash
gateway = src(common / "GatewayServer/GatewayMainProcess.cpp")
box = src(gs / "BoxOffice.cpp")
assert src(gs / "EventArg.cpp").count("if (!CWicket::HasRequiredParty(param))") == 2
assert "PoolObject_FreePtr(pWicket)" in func(box, "BYTE CBoxOffice::CreateWicket")
arena = src(gs / "BattleArenaInfoFlag.cpp")
for mode in ["Point", "Flag"]:
    init = func(src(gs / ("BattleArenaInfo" + mode + ".cpp")), "void CBattleArenaInfo" + mode + "::Initialize")
    for var in ["pRefWorld", "pNPCs"]:
        assert "return;" in part(init, "if (!" + var + ")", "\n    }")
assert "delete pArena;" in func(arena, "void CBattleArenaManager::SetArenaLevel")
loader = src(cl / "Core/CGlobalDataManager.cpp")
assert loader.count("pszPath, dwRow + 1, valid)") == 14
lookups = []
for p in sorted((cl / "Data").glob("*.cpp")):
    text = src(p)
    if "const char* path, DWORD row, bool& valid" not in text:
        continue
    parse = func(text, "::Parse(")
    assert parse.index("valid = false") < parse.index("ClientLog_Write") < parse.index("valid = true")
    assert "missing=" in parse and not re.search(r"Find\w+\(strToken\)->", parse)
    lookups.append(p.name)
assert len(lookups) == 14
assert len(re.findall(r"if \(!valid\)\s*\{\s*delete \w+;\s*break;", loader)) == 13
inv = src(cl / "Windows/CIFInventory.cpp")
poll = src(gm / "GlobalManagerSlave.cpp")
shard = src(sm / "MainProcessServer.cpp")
action = src(gs / "GameTriggerAction.cpp")
assert "DeleteActionParams(m_mapParam)" in func(action, "void CGameTriggerAction::Clear")
buff = part(src(sm / "AQDBLoaders.cpp"), "if (!pBuffTable->SelectWhere", "\n    }")
assert "pBuffs, pBuffTable" in buff and "pMemberTable" not in buff
ref = src(ui / "RefDataMgr.cpp")
assert "CRefDataParser parser;" in func(ref, "bool LoadRefDataIndex(")
assert "~CRefDataMap() { DeleteAll();" in src(ui / "RefDataMgr.h")
event = src(sm / "AQServerEvent.cpp")
assert "m_strDesc.clear()" in func(event, "void AQ_ServerEventLog::ReleaseId")
pet = src(ui / "PetWindow.cpp")
assert '"%I64d", nExp' in pet
cas = src(cl / "Windows/CIFCASRequestHelp.cpp")

# Compile actual source sections against small in-memory stand-ins.
cpp = r"""
#include <windows.h>
#include <stdio.h>
#include <assert.h>
#include <map>
#include <set>
#include <string>
#include <vector>
using namespace std;
void LogPrintf(int,const char*,...) {}
int releases, errors;
struct Obj { WORD wShardID,wManagerID,w548,w557; BYTE byRatio; };
namespace cash {
struct CMsg {
    int m_nCapacity,m_wReadPos; BYTE m_pData[1];
    void SkipRemaining(){}
    int GetUnreadSize(){return 1;}
    WORD GetOpcode(){return 1;}
    void SetOpcode(int){}
    void WriteBytes(void*,int){}
} input,output;
enum {MSG_HEADER_SIZE=6,SERVER_MSG_RELAY_REQ=1};
int freedOutput,removed;
struct SERVER_CORD {DWORD dwSessionID;} cord={1};
SERVER_CORD* ServerBody_Find(WORD){return errors==1?NULL:&cord;}
struct BSNet {
    CMsg* AllocMsg(int){output.m_nCapacity=32;return &output;}
    void ReleaseMsg(CMsg* m){if(m==&input)++releases;else ++freedOutput;}
} net,*g_pBSNet=&net;
struct CTask {};
struct COverlapJob_RelayMsg {
    DWORD m_dwID;
    void Setup(CTask*,WORD,WORD,WORD,DWORD,DWORD){}
    static COverlapJob_RelayMsg* Alloc(){static COverlapJob_RelayMsg job;return errors==2?NULL:&job;}
};
struct COverlapJobManager {
    void Insert(COverlapJob_RelayMsg*){}
    void RemoveAndRelease(COverlapJob_RelayMsg*){++removed;}
};
struct CServerProcessBase {CTask* m_pOwner; COverlapJobManager m_OverlapJobManager;} process;
CServerProcessBase* OwnerProcess(int){return &process;}
bool ServerBody_SendMsg(WORD,CMsg*){return errors!=3;}
""" + func(relay, "bool RelayMsgToBody_6008(") + r"""
void cashTest() {
    Obj obj={0}, *pUser=&obj,*pShard=&obj; int m_pOwner=0; CMsg* pMsg=&input;
""" + cash + r"""
}
}
BYTE ratio(WORD cap,WORD users){
    Obj item={0}, *pShard=&item; item.w548=cap;item.w557=users;
""" + part(jobs, "const unsigned limit = pShard", "m_listShard.push_back") + r"""
    return item.byRatio;
}
typedef Obj CERT_SHARD;
map<WORD,CERT_SHARD*> g_mapCertShard;
struct CMsg {
    int pos; WORD values[10];
    template<class T> void operator>>(T& v){ v=(T)values[pos++]; }
    void Read(DWORD& v){v=1;}
    void SkipRemaining(){}
    void CopyPayloadFrom(CMsg*,int){}
};
struct CMassiveMsg {};
""" + func(gateway, "void CGatewayMainProcess::OnMsg_6105").replace("CGatewayMainProcess::","") + r"""
struct _Punishment_Info_Internal {
    int bActive,dwJID,byType; FILETIME ftBegin,ftEnd;
    void Release(){++releases;}
};
typedef multimap<DWORD,_Punishment_Info_Internal*> PunishmentMap;
PunishmentMap m_mapPunishment;
FILETIME Punishment_GetLocalFileTime(){ FILETIME t={100,0};return t; }
int starts,expiredCount;
void SendEnded(int,int){++expiredCount;}
void SendStarted(int,int,SYSTEMTIME*){++starts;}
""" + func(src(gm/"PunishmentMgr.cpp"),"void CPunishmentMgr::Tick").replace("CPunishmentMgr::","") + r"""
struct sGameWorldCreateParam { int m_b4,m_dw8; void CopyTo(sGameWorldCreateParam& d) const {d=*this;} };
struct Member {struct {DWORD m_dwID;} m_Info;} member;
typedef vector<Member*> PartyMemberList;
struct CParty { PartyMemberList m_listMember; } party;
vector<DWORD> m_listJID;
struct PartyMgr { CParty* FindParty(int id){return id==9?&party:NULL;} } parties;
PartyMgr* GetSingleton_CPartyManager(){return &parties;}
DWORD m_Key,m_dw0C;
sGameWorldCreateParam m_Param;
int entered;
""" + func(box, "bool CWicket::HasRequiredParty").replace("CWicket::","") + r"""
DWORD CollectMembers(){
    if (m_Param.m_b4!=4) return 0;
""" + part(box,"CParty* pParty = GetSingleton_CPartyManager()->FindParty(m_Param.m_dw8);","\n    }") + r"""
}
void EnterMembers(){++entered;}
""" + func(box,"bool CWicket::TryInit").replace("CWicket::","") + r"""
struct SItemRecord {bool scroll;};
struct CSOItem {
    DWORD m_dwRefItemId; int count; SItemRecord data;
    SItemRecord* GetRefObjData(){return &data;}
    int GetOverlapCount(){return count;}
    bool IsValid(){return count>0;}
} bag;
bool IsSingleUnitScroll(SItemRecord* r){return r->scroll;}
""" + part(inv,"int MovedQuantity(","\n    }") + r"""
}
struct CIFMessageBox { enum { STOREMSG_WITHDRAW,STOREMSG_WITHDRAW2,STOREMSG_DEPOSIT,STOREMSG_DEPOSIT2,
    LAYOUT_STORE,LAYOUT_STORE_CONFIRM }; int m_byLayout; DWORD m_dwItemRefId,quantity; DWORD GetParam(const char*){return quantity;} } dialog;
enum { WND_STORAGE, WND_GUILD_STORAGE, AREA_GUILD_STORAGE,AREA_STORAGE,AREA_INVENTORY,STORAGE_SLOTS_PER_PAGE=30 };
struct CIFStorageRoom {
    int m_nTabCount,m_nSlotCount; vector<CSOItem> m_vecItems;
    CSOItem* GetItem(int p,int s){return &m_vecItems.at(p*30+s);}
} rooms[2];
""" + part(inv,"const char* const s_szStorageSourceCount", "// The quantity a confirmed dialog moves") + r"""
CIFStorageRoom* InterfaceWindow(int n){return &rooms[n];}
CSOItem* GetItemAt(int){return &bag;}
struct CIFSlotWithHelp {static void ResetAllSlotAlpha(){}};
void DestroyItemDialog(){}
int countSent,sends,fromSlot,toSlot;
struct Interface {
    void SendItemMovePacket(int,int a,int,int b,int c,int){fromSlot=a;toSlot=b;countSent=c;++sends;}
} net;
int moveTest(int nMode,int nDraggedPage,int nDraggedIndex,int nResult){
    CIFMessageBox *pBox=&dialog,*m_pItemDialog=&dialog;
    Interface* pInterface=&net;
    int nStoragePage=1,nDroppedIndex=1,nQuantity=2;
""" + part(inv,"const bool withdraw = nMode", "switch ( pBox->m_byLayout )") + r"""
    return 0;
}
""" + part(poll,"struct SilkRetry","\n}") + r"""
struct Net {
    void SendMsg(DWORD,CMsg*){}
    void ReleaseMsg(CMsg*){++releases;}
} fakeNet,*g_pBSNet=&fakeNet;
CMsg out;
CMsg* AllocMsg(int){return errors?NULL:&out;}
""" + func(shard,"void SendAndRelease(") + func(shard,"void CMainProcess::OnMsg_B11C").replace("CMainProcess::","") + r"""
int live;
struct RefTriggerActionParam {string name;};
struct CGameTriggerParam {
    string m_strName;
    CGameTriggerParam(const RefTriggerActionParam& r):m_strName(r.name){++live;}
    ~CGameTriggerParam(){--live;}
};
typedef map<string,CGameTriggerParam*> GameTriggerParamMap;
GameTriggerParamMap m_mapParam;
struct CReferenceData {
    typedef multimap<string,RefTriggerActionParam*> RefTriggerActionParamMap;
    RefTriggerActionParamMap m_mmapTriggerActionParam;
} refs;
CReferenceData* GetSingleton_CGameReferenceData(){return &refs;}
void BSAssertFail(){}
""" + func(action,"static void DeleteActionParams") + func(action,"BOOL CGameTriggerAction::LoadParams").replace("CGameTriggerAction::","") + r"""
string m_strDesc; BYTE m_byLogType;
""" + func(event,"void AQ_ServerEventLog::BuildDescription").replace("AQ_ServerEventLog::","") + r"""
""" + part(src(ui/"RefDataMgr.h"),"template <class T>\nclass CRefDataMap","class CRefDataMgr") + r"""
struct RefMagicOption {BYTE m_byService; DWORD m_dwID; string m_strMOptName128;};
struct RefMagicOptAssign {BYTE m_byRace;string m_astrAvailMOpt[25];};
typedef map<BYTE,set<WORD> > MagicOptionGroupMap;
MagicOptionGroupMap m_mapMagicOptionGroup;
CRefDataMap<RefMagicOption> m_mapMagicOption;
CRefDataMap<RefMagicOptAssign> m_mapMagicOptAssign;
""" + func(ref,"void CRefDataMgr::MakeMagicOptionGroup").replace("CRefDataMgr::","") + r"""
string state(int byState){
""" + part(pet,"const char* szState = byState","int nItem =") + r"""
    return szState;
}
int confirms,warnings;
void ShowInputError(const wchar_t*){++warnings;}
void ShowRequestConfirmation(){++confirms;}
void form(wstring m_strContents,wstring m_strEmail,wstring m_strCharName){
    enum {CONTENTS_MAX=3,EMAIL_MAX=3,CHAR_NAME_MAX=3};
""" + part(cas,"if ( wcslen(m_strContents.c_str()) > CONTENTS_MAX","\n}") + r"""
}

struct CRefShopGroupData {
    int wGroupID,nID;
    CRefShopGroupData* GetData(){return this;}
} shop={2,7};
typedef CRefShopGroupData CRefPackageItemData;
typedef wstring LWString;
struct Global {
    CRefShopGroupData* FindShopGroupByName(const wstring& k){return k==L"g"?&shop:NULL;}
    CRefPackageItemData* FindPackageByName(const wstring& k){return k==L"p"?&shop:NULL;}
} g_GlobalDataManager;
struct STRING_SEPARATORS_W {};
struct CStringProcessW {
    wstring group,pkg; int reads;
    int ReadInt(void*,bool){return 4;}
    void ReadToken(wstring* out,STRING_SEPARATORS_W*,bool,bool){*out=reads++?pkg:group;}
};
int logs;
enum {CLOG_ERR};
void ClientLog_Write(int,const char*,const char*,...){++logs;}
struct Stock {int nID,wGroupID,nPackageID,wQuantity;} m_Data;
""" + func(src(cl/"Data/CShopItemStockQuantity.cpp"),"WORD CShopItemStockQuantity::Parse").replace("CShopItemStockQuantity::","") + r"""
struct CRefDataParser {
    static int active;
    CRefDataParser(){++active;}~CRefDataParser(){--active;}
    const char* ReadString(bool& found){found=errors!=2;return "part";}
    int n; bool Open(const char*){n=0;return errors!=1;}
    bool IsValid(){return n<3;}
};
int CRefDataParser::active;
struct Row {
    Row(){++live;} ~Row(){--live;}
    bool Parse(CRefDataParser& p){return ++p.n<3;}
    DWORD GetRefDataKey(){return 1;}
};
void SMLog(int,const char*,...){}
bool BSAssertDialog(int,int,const char*){return true;}
enum {SM_LOG_WARNING,SR_GAMEREFDATA_H,SM_LOG_FATAL};
template<class T>
""" + func(ref,"bool LoadRefData(") + "template<class T>\n" + func(ref,"bool LoadRefDataIndex(") + r"""
struct CGObjChar {};
struct CGame {static CGObjChar* FindObjectByID(DWORD id){static CGObjChar obj;return id?&obj:NULL;}};
int draw(vector<DWORD>& vecNear){
    int hits=0;
""" + part(src(gs/"DisplayWindow.cpp"),"for (std::vector<DWORD>::const_iterator itNear = vecNear.begin();","GOBJ_PLACE placeNear") + r"""
        hits+=*itNear;
    }
    return hits;
}
struct World { DWORD pad; string name; } world;
bool worldOk,npcsOk;
int initialized,destroyed;
struct CBattleArenaInfo {
    int type;
    int Get32(){return type;}
    DWORD GetGameWorldID(){return worldOk?(DWORD)&world:0;}
    void SetTeamAndInitialize(BYTE level){++initialized;}
    ~CBattleArenaInfo(){++destroyed;}
};
map<DWORD,CBattleArenaInfo*> m_hmArena;
CBattleArenaInfo* FindArena(DWORD key){return m_hmArena[key];}
bool GameReferenceData_FindAA4ByName(CReferenceData*,const string& name){
    assert(name=="arena");return npcsOk;
}
""" + func(arena,"void CBattleArenaManager::SetArenaLevel").replace("CBattleArenaManager::","") + r"""
struct Table {
    int returned;
    bool SelectWhere(int,int,int*,int){return false;}
} members,buffs;
void CDBObjectList_DetachAndClear(int* rows,Table* t){t->returned+=*rows;*rows=0;}
void buffTest(int n){
    int szClause=0,*pBuffs=&n;string strCharName;
    Table* pBuffTable=&buffs,*pMemberTable=&members;
""" + buff + r"""
    }
    assert(n==0);
}
namespace silk {
unsigned __int64 now,m_qwLastSilkPoll;
__int64 m_qwLastBuyNo=10;
int failAt,queries,relays;
bool m_pMainProcess=true,g_pSilkDBSession=true;
bool IsSilkHistoryDue(){return now-m_qwLastSilkPoll>300000;}
int GMSlave_GetPerfFrequency(){return 1;}
unsigned __int64 GMSlave_GetPerfCounterMs(int){return now;}
const char *s_szEncodedFirstQuery="F",*s_szEncodedPollQuery="P";
void DecodeText(char*){}
struct SILK_POLL_ROW {DWORD dwLastBuyNo,dwSilkReason0;};
struct CDBQuery {
    bool m_pSession; void* m_pTrigger; int m_nSession; BYTE* m_pBuffer; int m_nRowSize,m_nBufferSize;
    int ExecuteFormat(char* q,__int64 cursor,...){
        ++queries;
        SILK_POLL_ROW* row=(SILK_POLL_ROW*)m_pBuffer;
        if(q[0]=='F'){
            assert(cursor==10);row->dwSilkReason0=11;return failAt==1?-1:0;
        }
        assert(cursor==11 || cursor==12);
        row->dwLastBuyNo=12;return failAt==2?-1:0;
    }
};
struct CMsg { void SetOpcode(int){} void WriteBytes(void*,int){} } msg;
struct BSNet { CMsg* AllocMsg(int){return failAt==3?NULL:&msg;} } network,*g_pBSNet=&network;
struct Body {BYTE byDivisionID;WORD wParentID;} body,*g_pSelfBody=&body;
bool RelayMsgToBody_6008(bool,CMsg*,int,int,int,int){++relays;return failAt!=4;}
""" + func(poll,"void CGlobalManagerSlave::PollSilkHistory").replace("CGlobalManagerSlave::","") + r"""
void test(){
    now=400000;
    for(failAt=1;failAt<=4;failAt++){
        PollSilkHistory();
        int n=queries;
        assert(n==2*failAt-1 && m_qwLastBuyNo==10 && m_qwLastSilkPoll==0);
        now+=(5000<<(failAt-1))-1;
        PollSilkHistory();assert(queries==n);++now;
    }
    failAt=0;PollSilkHistory();
    assert(m_qwLastBuyNo==12 && m_qwLastSilkPoll==now && relays==2);
    PollSilkHistory();assert(relays==2);
    now+=300001;failAt=2;PollSilkHistory();
    int n=queries;now+=4999;PollSilkHistory();assert(queries==n);
    ++now;failAt=0;PollSilkHistory();assert(relays==3);
}
}
int main(){
    silk::test();
    buffTest(0);buffTest(3);assert(buffs.returned==3 && members.returned==0);
    world.name="arena";
    for(int type=1;type<=2;type++){
        for(int mode=0;mode<3;mode++){
            worldOk=mode>0;npcsOk=mode==2;
            CMsg level={0,{1,2,3}};
            DWORD key=MAKELONG(1,2);
            CBattleArenaInfo* obj=new CBattleArenaInfo;
            obj->type=type;m_hmArena[key]=obj;
            int before=initialized,prior=destroyed;
            SetArenaLevel(&level);
            if(mode==2){
                assert(initialized==before+1 && m_hmArena.size()==1);
                delete obj;m_hmArena.clear();
            }else assert(m_hmArena.empty() && before==initialized && destroyed==prior+1);
        }
    }
    for(errors=0;errors<4;++errors){cash::cashTest();assert(releases==errors+1);}
    assert(cash::freedOutput==2 && cash::removed==1);
    assert(releases==4);
    releases=0;
    _Punishment_Info_Internal rows[4]={0};
    for(int i=0;i<4;i++){
        rows[i].bActive=i!=3;rows[i].ftEnd.dwLowDateTime=i<2?90:200;
        m_mapPunishment.insert(make_pair(i,&rows[i]));
    }
    Tick();Tick();assert(starts==1 && expiredCount==2 && releases==2 && m_mapPunishment.size()==2);
    CMsg msg={0,{3,1,20,2,30,3,40}};
    Obj a={0},b={0};g_mapCertShard[1]=&a;g_mapCertShard[3]=&b;
    OnMsg_6105(&msg,0,0,NULL);
    assert(a.w557==20 && b.w557==40 && g_mapCertShard.size()==2);
    assert(ratio(0,20)==0 && ratio(100,50)==50 && ratio(100,100)==100 && ratio(1,3)==255);
    DWORD key=7;sGameWorldCreateParam p={4,1};
    assert(!TryInit(&key,1,&p) && entered==0);
    party.m_listMember.push_back(&member);
    p.m_dw8=9;assert(TryInit(&key,1,&p) && entered==1 && m_listJID.size()==1);
    CStringProcessW line;bool ok=true;
    for(int i=0;i<3;i++){
        line.group=i==0?L"x":L"g";line.pkg=i==1?L"x":L"p";line.reads=0;
        WORD result=Parse(&line,NULL,"stock",i+1,ok);
        assert(ok==(i==2) && result==(i==2?2:0));
    }
    assert(logs==2 && m_Data.nPackageID==7 && m_Data.wQuantity==4);
    bag.m_dwRefItemId=8;bag.count=12;bag.data.scroll=true;
    dialog.m_dwItemRefId=8;
    for(int j=0;j<2;j++){
        rooms[j].m_nTabCount=2;rooms[j].m_nSlotCount=32;
        rooms[j].m_vecItems.resize(32,bag);
        rooms[j].m_vecItems[31].count=7+j;
        rooms[j].m_vecItems[31].data.scroll=(j==0);
    }
    for(int layout=4;layout<=5;layout++){
        dialog.m_byLayout=layout;
        for(int m=0;m<4;m++){
            dialog.quantity=m==0?7:m==1?8:12;
            int before=sends;
            moveTest(m,1,1,1);
            assert(sends==before+1 && countSent==(m==0?7:m==1?2:12));
            assert((m<2?fromSlot:toSlot)==31);
            moveTest(m,1,1,0);
            dialog.m_dwItemRefId=9;moveTest(m,1,1,1);dialog.m_dwItemRefId=8;
            ++dialog.quantity;moveTest(m,1,1,1);--dialog.quantity;
            assert(sends==before+1);
        }
    }
    dialog.quantity=1;rooms[1].m_vecItems[31].count=1;moveTest(1,1,1,1);
    rooms[0].m_vecItems[31].count=0;
    moveTest(0,1,1,1); moveTest(1,1,2,1); moveTest(1,-1,1,1);
    assert(sends==8);
    SilkRetry retry={0,0};DWORD delays[]={5000,10000,20000,40000,60000,60000};
    for(int i=0;i<6;i++){
        unsigned __int64 now=retry.next;retry.Fail(now);
        assert(retry.next-now==delays[i]);
    }
    releases=0;
    for(errors=0;errors<2;errors++)OnMsg_B11C(&msg,0,0,NULL);
    assert(releases==1);
    RefTriggerActionParam row;row.name="a";
    refs.m_mmapTriggerActionParam.insert(make_pair(string("g"),&row));
    refs.m_mmapTriggerActionParam.insert(make_pair(string("g"),&row));
    for(int i=0;i<100;i++){
        assert(LoadParams("g") && live==1);
        DeleteActionParams(m_mapParam);assert(!live);
    }
    refs.m_mmapTriggerActionParam.insert(make_pair(string("g"),(RefTriggerActionParam*)0));
    assert(!LoadParams("g") && !live);
    for(errors=1;errors<=3;errors++){
        CRefDataMap<Row> stateMap;
        assert(!LoadRefDataIndex("test\\index",stateMap) && !CRefDataParser::active);
    }
    assert(!live); errors=0;
    CRefDataMap<Row> testMap;
    assert(!LoadRefData("test",testMap) && live==1 && testMap.size()==1);
    delete testMap[1];testMap.clear();assert(!live);
    m_byLogType=0;BuildDescription();m_byLogType=2;BuildDescription();
    assert(m_strDesc==" [ServerEvent] (Reward)");
    vector<DWORD> ids;assert(!draw(ids));
    ids.push_back(0);ids.push_back(2);ids.push_back(3);assert(draw(ids)==5);
    ids[0]=1;assert(draw(ids)==6);
    assert(state(0)=="dead" && state(2)=="summoned" && state(3)=="alive & summoned" && state(1)=="alive");
    char exp[32];sprintf_s(exp,sizeof(exp),"%I64d",4294967297i64);assert(string(exp)=="4294967297");
    RefMagicOptAssign assignments[2];RefMagicOption opts[3];
    for(int i=0;i<3;i++){
        opts[i].m_byService=i<2;opts[i].m_dwID=i+1;opts[i].m_strMOptName128=i==0?"A":"B";
        m_mapMagicOption[i]=&opts[i];
        if(i<2){
            assignments[i].m_byRace=(BYTE)i;assignments[i].m_astrAvailMOpt[0]="xxx";
            assignments[i].m_astrAvailMOpt[2]=opts[i].m_strMOptName128;
            m_mapMagicOptAssign[i]=&assignments[i];
        }
    }
    MakeMagicOptionGroup();MakeMagicOptionGroup();
    m_mapMagicOption.clear();m_mapMagicOptAssign.clear();
    for(int i=0;i<2;i++)assert(m_mapMagicOptionGroup[i].size()==1 && m_mapMagicOptionGroup[i].count(i+1));
    form(L"123",L"123",L"123");form(L"1234",L"",L"");form(L"",L"1234",L"");form(L"",L"",L"1234");
    assert(warnings==3 && confirms==1);
    puts("C01-C18: isolated C++ and source checks passed");
}
"""
with tempfile.TemporaryDirectory(dir=root / "build",prefix="astra-c-") as folder:
    Path(folder,"test.cpp").write_text(cpp,encoding="latin1")
    subprocess.run(["cl","/nologo","/EHsc","/O2","/W3","test.cpp"],cwd=folder,check=True)
    subprocess.run([str(Path(folder,"test.exe"))],cwd=folder,check=True,timeout=30)

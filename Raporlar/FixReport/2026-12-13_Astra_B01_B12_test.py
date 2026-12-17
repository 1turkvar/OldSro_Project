"""Run with VC8 SP1 env.cmd from the project root. No live client or server needed."""
from pathlib import Path
import subprocess
import tempfile

client = Path("SilkroadOnline/Client/client")
gs = Path("SilkroadOnline/Server/SR_GameServer")
common = Path("JMX_CommonServers")
framework = Path("JMX_ServerFramework/ServerFramework")


def read(path):
    return path.read_text("latin1")


def body(source, name):
    start = source.index(name)
    opening = source.index("{", start)
    indent = source[source.rfind("\n", 0, opening) + 1:opening]
    return source[start:source.index("\n" + indent + "}", opening) + len(indent) + 2] + "\n"


def section(source, start, end):
    i = source.index(start)
    return source[i:source.index(end, i)]


resource = read(client / "Resources/ResourceMgr.cpp")
equipment = read(client / "Entity/CCObjCharacter.cpp")
mastery = read(gs / "ZoeZoeRnd.cpp")
skill = read(gs / "AsyncQuery_SkillManager.cpp")
network = read(client / "Network/NetProcessInInterface.cpp")
agent = read(common / "AgentServer/AgentMainProcess.cpp")
streams = read(gs.parent / "ServerCommon/RefDataObj.cpp")
window = read(client / "Windows/CIFGori.cpp")
gori = read(gs / "AsyncQuery_MutatedItem.cpp")
smc = read(common / "Tools/ServiceManager/SMC/SMProcess.cpp")
nav = read(gs / "AINavDataManager.cpp")
manager = read(common / "GlobalManager/GlobalManager.cpp")
service = read(framework / "NTService.cpp")
perf = read(common / "MachineManager/PerfCounter.cpp")

code = r"""
#define _WIN32_WINNT 0x0501
#include <windows.h>
#include <pdh.h>
#include <cstdio>
#include <cassert>
#include <map>
#include <list>
#include <memory>
#include <string>
#include <vector>
#include <strsafe.h>
typedef std::string LString;
enum { CLOG_ERR, CLOG_WARN };
char output[1024];
void ClientLog_Write(int, const char*, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    StringCchVPrintfA(output, ARRAYSIZE(output), fmt, args);
    va_end(args);
}
void BSAssertFail() { assert(false); }
"""
code += body(resource, "void LogResourceFailure")
code += r"""
struct Skill {
    int applications;
    int replies;
    BOOL success;
    bool ApplyMasteryRaise(DWORD, DWORD, int cost)
    {
        assert(cost == 25);
        ++applications;
        return true;
    }
    void OnSkillManage(int, BOOL ok, DWORD, DWORD)
    {
        ++replies;
        success = ok;
    }
};
struct CGObjChar {
    Skill m_SkillBlock;
    bool IsPC() { return true; }
};
struct CMsg {
    int header, parts, opcode, cursor;
    DWORD m_dwSessionID;
    int GetUnreadSize() { return cursor ? 4 : 5; }
    template<class T> CMsg& operator>>(T& value)
    {
        value = (T)(cursor == 0 ? header : cursor == 1 ? parts : opcode);
        ++cursor;
        return *this;
    }
    void WriteBytes(void*, int) {}
};
struct CGObjPC : CGObjChar {
    int locks, deliveries, disconnects, errors;
    DWORD m_dwGameID;
    DWORD GetCharID() { return 7; }
    void SetAsyncQueryPending(int) { --locks; }
    void Disconnect(int) { ++disconnects; }
    void OnAsyncQueryResult(DWORD, BOOL ok) { assert(ok); ++deliveries; }
    void SendError(int, int) { ++errors; }
    CMsg* AllocMsgForPeer(int) { return NULL; }
    void SendMsgToPeer(CMsg*) {}
} player;
CGObjChar* GObj_Cast(CGObjChar* obj) { return obj; }
struct CGame {
    static CGObjChar* FindObjectByID(DWORD) { return &player; }
    static CGObjPC* FindPCByJID(DWORD) { return &player; }
};
struct AQ_SkillManager {
    DWORD m_dwOwnerID, m_nOp, m_dwSkillID, m_dwValue, m_adwC38[2];
};
"""
code += body(skill, "static bool FinishSkillJob")
code += r"""
struct SSkillListEntry { BYTE byLevel; };
struct Lists {
    SSkillListEntry* record;
    SSkillListEntry* FindMastery(DWORD) { return record; }
};
struct Interface {
    Lists m_skillLists;
    Interface* GetMainPopup() { return this; }
    Interface* GetSkillWnd() { return this; }
    int refreshed;
    void RefreshHudAfterAction() { ++refreshed; }
} gui, *g_pCGInterface = &gui;
"""
for i, name in enumerate(["OnMasteryLevelUp", "OnMasteryWithdrawn"]):
    block = body(network, "void CNetProcessIn::" + name)
    code += "void response%d(DWORD dwMasteryId, BYTE byLevel) {\n" % i
    code += section(block, "        SSkillListEntry*", "\n    }\n    else") + "\n}\n"

code += r"""
struct SERVER_CORD { DWORD dwSessionID; } route;
SERVER_CORD* ServerBody_Find(int) { return route.dwSessionID ? &route : NULL; }
struct User { DWORD dwJID; int wTargetBodyID; } user, *pUser = &user;
struct Packet {
    int writes, skipped;
    void WriteBytes(DWORD*, int) { ++writes; }
    void SkipRemaining() { ++skipped; }
};
struct Network {
    int sends;
    bool SendMsg(DWORD, Packet*) { ++sends; return false; }
} net, *g_pBSNet = &net;
void forwardPacket(Packet* pMsg)
{
""" + section(agent, "        SERVER_CORD* route = ServerBody_Find(pUser->wTargetBodyID);", "\n    }\n}") + "\n}\n"

code += r"""
void LogPrintf(int, const char*, ...) {}
int live;
struct sDataStream {
    int m_nTarget;
    std::string m_strName;
    enum { TARGET_A, TARGET_P };
    sDataStream() { ++live; }
    ~sDataStream() { --live; }
    bool Parse(const std::string& data, int* pos)
    {
        int end = (int)data.find(']', *pos);
        if (end < 0) return false;
        m_strName = data.substr(*pos, end - *pos);
        m_nTarget = TARGET_A;
        *pos = end + 1;
        return true;
    }
};
int Util_PackFourCC(const std::string& tag) { return tag == "UIU1"; }
sDataStream* RefObjItem_CreateDataStream(int tag) { return tag ? new sDataStream : NULL; }
unsigned int sDataStream_GetParsePos(const std::string&, unsigned int pos) { return pos; }
struct RefObjItemLinkTables {
    typedef std::map<std::string, sDataStream*> DataStreamMap;
    DataStreamMap mapAll, mapA, mapP;
    bool ParseDataStreams(const std::string&, DWORD);
    ~RefObjItemLinkTables();
};
"""
code += body(read(gs.parent / "ServerCommon/RefDataMisc.cpp"), "int sDataStream_ExtractToken(")
code += body(streams, "RefObjItemLinkTables::~RefObjItemLinkTables")
code += body(streams, "bool RefObjItemLinkTables::ParseDataStreams")
code += r"""
struct CIFGori {
    bool pending, visible;
    int resets;
    void Reset() { pending = false; ++resets; }
    void HidePreview() {}
    void SetVisible(int v) { visible = v != 0; }
    char CloseWindow();
    static void Answer();
} win;
CIFGori* FindGoriWindow() { return &win; }
"""
code += body(window, "char CIFGori::CloseWindow").replace("g_pCGInterface->OnWndToggled(this);", "")
code += body(window, "void CIFGori::Answer()")
code += r"""
namespace Gori {
    enum { CouponAck = 1 };
    int ReplyOpcode(int n) { return n; }
}
struct Reward { __int64 ID64; } reward;
struct AQ_MutatedItem {
    enum { Ready, Executing, Rejected, Confirmed, Finished };
    DWORD m_goriCharID, m_goriGameID, m_dwJID, m_dw28, m_dw54, m_choiceCount, m_choices[2];
    BYTE m_goriState, m_bySlot;
    Reward* m_pGachaReward;
    bool IsGoriList() { return false; }
    bool OnComplete();
    bool OnFail();
    void OnUnpost() { --player.locks; }
};
"""
code += body(gori, "bool AQ_MutatedItem::OnComplete")
code += body(gori, "bool AQ_MutatedItem::OnFail")

code += r"""
namespace ServerFramework { enum { MASSIVE_MODE_READ }; }
struct CMassiveMsg {
    DWORD m_dw36;
    WORD m_wOpcode, parts;
    static CMassiveMsg* Alloc(int) { ++live; return new CMassiveMsg; }
    void Free() { --live; delete this; }
    void SetRecvHeader(WORD op, WORD n) { m_wOpcode = op; parts = n; }
    bool AddRecvPart(CMsg*) { return --parts == 0; }
};
struct CSMProcess {
    typedef void (CSMProcess::*PFN_SM_MSG_HANDLER)(CMsg*, CMassiveMsg*);
    PFN_SM_MSG_HANDLER m_aHandler[0xFFFF];
    CMassiveMsg* m_pMassive;
    int dispatches;
    void OnMsg_600D(CMsg*, CMassiveMsg*);
    void OnUnhandledMsg(CMsg*, CMassiveMsg* msg) { ++dispatches; msg->Free(); }
    void OnMsg_B001(CMsg*, CMassiveMsg*) {}
    void OnMsg_B002(CMsg*, CMassiveMsg*) {}
    void OnMsg_B203(CMsg*, CMassiveMsg*) {}
} receiver;
"""
code += body(smc, "static void ReleaseAssembly(")
code += body(smc, "void CSMProcess::OnMsg_600D")
code += r"""
struct MAP_DATA_ENTRY {
    int wRegionID;
    MAP_DATA_ENTRY() : wRegionID(1) { ++live; }
    ~MAP_DATA_ENTRY() { --live; }
};
typedef std::map<int, MAP_DATA_ENTRY*> MapDataMap;
MapDataMap g_mapMapData;
"""
code += body(nav, "bool MapData_Insert(")
code += section(manager, "    template <class List>\n    class PendingCertRows", "\n}\n")
code += r"""
bool failDelete;
int closed;
struct Globals { const char* szServiceName; } g_ServerGlobals;
int ServiceMessage(const char*) { return -1; }
#define OpenSCManagerA(a,b,c) ((SC_HANDLE)1)
#define OpenServiceA(a,b,c) ((SC_HANDLE)2)
#define ControlService(a,b,c) TRUE
#define DeleteService(a) (!failDelete)
#define CloseServiceHandle(a) (++closed)
#define MessageBoxA(a,b,c,d) ((void)0)
"""
code += body(service, "static int UninstallService()")
code += r"""
struct PERF_COUNTER { PDH_HCOUNTER hCounter; };
const char* g_apszPerfCounterPath[2] = {"one", "two"};
std::map<int, PERF_COUNTER*> g_mapPerfCounter;
PDH_HQUERY g_hPerfQuery;
int adds;
PDH_STATUS AddCounter(PDH_HQUERY, const char*, DWORD_PTR, PDH_HCOUNTER*)
{
    return ++adds == 1 ? ERROR_INVALID_DATA : ERROR_SUCCESS;
}
#define PdhAddCounterA AddCounter
"""
for name in ["bool PerfCounter_OpenQuery", "void PerfCounter_CloseAll", "bool PerfCounter_Add"]:
    code += body(perf, name)
code += r"""
namespace mastery_test {
struct InstanceSkillMasteryData { BYTE Level; };
struct CInstanceSkillMastery : InstanceSkillMasteryData {
    DWORD MasteryID;
    void SetColumn(BYTE InstanceSkillMasteryData::*column, BYTE level) { this->*column = level; }
    void ClearAllDirty() {}
} record;
struct Ref { BYTE Country; } country;
struct CInstancePC { Ref* m_pRefObj; int RemainSkillPoint; } data;
struct CGObj {
    BYTE m_pLifeState[5];
    CInstancePC* m_pRecord;
    bool IsPC() { return true; }
    int GetLevel() { return 50; }
    int GetRemainSkillPoint() { return data.RemainSkillPoint; }
    void OffsetSkillPoint(DWORD diff, int) { data.RemainSkillPoint += (int)diff; }
    void BackupData(int, int) {}
};
struct CGObjPC : CGObj {
    int notified;
    void UpdateExpRates() {}
    void NotifyRelations(int) { ++notified; }
    void SetAsyncQueryPending(int value) { m_pLifeState[4] = (BYTE)value; }
} pc;
CGObj* GObj_Cast(CGObjPC* obj) { return obj; }
void SendMasteryError(CGObj*, int) {}
int GetSingleton_CGameReferenceData() { return 1; }
const BYTE* GameReferenceData_GetLevelData(int, int)
{
    static int fields[5] = {0,0,0,0,25};
    return (const BYTE*)fields;
}
struct Logger { void LogChar(char*, CGObjPC*, int, DWORD, BYTE) {} } logger;
Logger* GetSingleton_CLogBuilder() { return &logger; }
CInstanceSkillMastery* MasteryRecord(BYTE*) { return &record; }
struct AQ_SkillManager {
    DWORD m_adwC38[2];
    static AQ_SkillManager* Alloc() { static AQ_SkillManager job; return &job; }
    bool Init(CGObjPC*, int, DWORD, DWORD) { return true; }
    void ReturnToPool() {}
};
bool accept;
bool GameDBJob_Post(AQ_SkillManager*, int) { return accept; }
struct CGCharSkillBlock {
    CGObjPC* m_pOwner;
    BYTE* FindMastery(DWORD id) { return id == 20 ? (BYTE*)&record : NULL; }
    int SumMasteryLevels() { return record.Level; }
    int RaiseMastery(DWORD, BYTE);
    bool ApplyMasteryRaise(DWORD, DWORD, int);
};
"""
code += body(mastery, "int CGCharSkillBlock::RaiseMastery")
code += body(mastery, "bool CGCharSkillBlock::ApplyMasteryRaise")
code += r"""
void check()
{
    CGCharSkillBlock skills = {&pc};
    pc.m_pRecord = &data;
    data.m_pRefObj = &country;
    record.MasteryID = 20;
    record.Level = 2;
    data.RemainSkillPoint = 100;
    assert(!skills.RaiseMastery(20, 1));
    assert(record.Level == 2 && data.RemainSkillPoint == 100 && !pc.m_pLifeState[4]);
    accept = true;
    assert(!skills.RaiseMastery(20, 2));
    assert(skills.RaiseMastery(20, 1));
    assert(!skills.RaiseMastery(20, 1));
    assert(record.Level == 2 && data.RemainSkillPoint == 100);
    assert(!skills.ApplyMasteryRaise(20, 3, 101));
    assert(skills.ApplyMasteryRaise(20, 3, AQ_SkillManager::Alloc()->m_adwC38[1]));
    assert(!skills.ApplyMasteryRaise(20, 3, 25));
    assert(record.Level == 3 && data.RemainSkillPoint == 75 && pc.notified == 1);
}
}
struct ModelLoader {
    int requests;
    bool baseAvailable;
    void AcquireResourceObject(LString* key, int, void** output)
    {
        ++requests;
        *output = baseAvailable && *key == "harp_15.bsr" ? this : NULL;
    }
    bool GetResourceInfoFlags() { return true; }
};
struct Visual { int nResource2; void* pAnimation2; };
int detached;
void DetachResource(int) { ++detached; }
Visual tryModel(ModelLoader* pResourceManager)
{
    const LString path("harp_15.bsr");
    const LString* pstrVisual = &path;
    ModelLoader* m_pAnim = pResourceManager;
    void* pResource = NULL;
    Visual visual = {1,NULL};
    const int byKind = 14;
    {
        if (false) {}
"""
code += section(equipment, "            else if (byKind == 14 && m_pAnim->GetResourceInfoFlags())", "        const int nResource = AttachResource(pResource);")
code += r"""
    assert(pResource);
    return visual;
}
"""

code += r"""
int main()
{
    SetErrorMode(SEM_NOGPFAULTERRORBOX);
    mastery_test::check();
    ModelLoader loader = {0,true};
    assert(tryModel(&loader).nResource2 && loader.requests == 2);
    loader.baseAvailable = false;
    assert(!tryModel(&loader).nResource2 && loader.requests == 4 && detached == 1);
    LogResourceFailure("res\\item\\europe\\weapon\\harp_15_f.bsr", "open");
    assert(strstr(output, "file=harp_15_f.bsr directory=res\\item\\europe\\weapon path="));
    puts(output);
    LogResourceFailure("a/b.bsr", "header");
    assert(strstr(output, "file=b.bsr directory=a "));
    LogResourceFailure("solo.bsr", "open");
    assert(strstr(output, "directory=. "));
    AQ_SkillManager job = {33, 1, 20, 3, {7,25}};
    player.locks = 1;
    FinishSkillJob(&job, FALSE);
    assert(!player.locks && !player.m_SkillBlock.applications && !player.m_SkillBlock.success);
    job.m_dwOwnerID = 33;
    player.locks = 1;
    FinishSkillJob(&job, TRUE);
    FinishSkillJob(&job, TRUE);
    assert(!player.locks && player.m_SkillBlock.applications == 1 && player.m_SkillBlock.replies == 2);
    job.m_dwOwnerID = 33;
    job.m_adwC38[0] = 9;
    FinishSkillJob(&job, TRUE);
    assert(player.m_SkillBlock.replies == 2);
    response0(10, 2);
    response1(10, 1);
    assert(!gui.refreshed);
    SSkillListEntry entry = {0};
    gui.m_skillLists.record = &entry;
    response0(10, 2);
    assert(entry.byLevel == 2);
    response1(10, 1);
    assert(entry.byLevel == 1 && gui.refreshed == 2);
    Packet packet = {0};
    forwardPacket(&packet);
    assert(packet.skipped == 1 && net.sends == 0);
    route.dwSessionID = 42;
    forwardPacket(&packet);
    assert(packet.writes == 1 && net.sends == 1);
    {
        RefObjItemLinkTables links;
        assert(links.ParseDataStreams("[UIU1:alpha]", 1));
        assert(!links.ParseDataStreams("[NOPE:alpha]", 1));
        assert(!links.ParseDataStreams("[UIU1:alpha]", 1));
        assert(!links.ParseDataStreams("[UIU1:bad", 1));
        assert(links.mapAll.size() == 1 && live == 1);
    }
    assert(!live);
    win.pending = win.visible = true;
    win.CloseWindow();
    assert(win.pending && !win.visible);
    CIFGori::Answer();
    CIFGori::Answer();
    assert(!win.pending && win.resets == 1);
    player.m_dwGameID = 33;
    AQ_MutatedItem transfer = {0};
    transfer.m_goriCharID = 7;
    transfer.m_goriGameID = 33;
    transfer.m_pGachaReward = &reward;
    transfer.m_goriState = AQ_MutatedItem::Confirmed;
    transfer.OnComplete();
    transfer.OnComplete();
    transfer.OnFail();
    assert(player.deliveries == 1 && !player.errors);
    transfer.m_goriState = AQ_MutatedItem::Executing;
    transfer.OnFail();
    transfer.OnFail();
    assert(player.disconnects == 1 && !player.errors);
    transfer.m_goriState = AQ_MutatedItem::Rejected;
    player.locks = 1;
    transfer.OnFail();
    assert(!player.locks && player.errors == 1);
    receiver.m_aHandler[7] = &CSMProcess::OnUnhandledMsg;
    CMsg header = {1, 2, 7, 0, 42};
    CMsg part = {0, 0, 0, 0, 42};
    receiver.OnMsg_600D(&part, NULL);
    receiver.OnMsg_600D(&header, NULL);
    header.cursor = 0;
    receiver.OnMsg_600D(&header, NULL);
    assert(live == 1);
    part.cursor = 0;
    receiver.OnMsg_600D(&part, NULL);
    assert(live == 1 && !receiver.dispatches);
    part.cursor = 0;
    receiver.OnMsg_600D(&part, NULL);
    assert(!live && receiver.dispatches == 1 && !receiver.m_pMassive);
    for (int i=0; i<100; ++i)
    {
        std::auto_ptr<MAP_DATA_ENTRY> row(new MAP_DATA_ENTRY);
        if (MapData_Insert(row.get())) row.release();
    }
    assert(live == 1);
    delete g_mapMapData[1];
    g_mapMapData.clear();
    assert(!live);
    typedef std::list<int*> Rows;
    for (int i=0; i<100; ++i)
    {
        PendingCertRows<Rows> rows;
        rows.Get()->push_back((int*)operator new(sizeof(int)));
    }
    PendingCertRows<Rows> rows;
    Rows* taken = rows.Release();
    assert(!rows.Get());
    delete taken;
    failDelete = true;
    assert(UninstallService() == -1 && closed == 2);
    failDelete = false;
    assert(UninstallService() == 1 && closed == 4);
    assert(!PerfCounter_Add(0) && PerfCounter_OpenQuery());
    assert(!PerfCounter_Add(-1) && !PerfCounter_Add(2));
    assert(!PerfCounter_Add(0) && g_mapPerfCounter.empty());
    assert(PerfCounter_Add(0) && PerfCounter_Add(0) && adds == 2);
    PerfCounter_CloseAll();
    PerfCounter_CloseAll();
    assert(g_mapPerfCounter.empty() && !g_hPerfQuery);
    puts("B01-B12 isolated checks passed");
    return 0;
}
"""

raise_body = body(mastery, "int CGCharSkillBlock::RaiseMastery")
assert "GameDBJob_Post" in raise_body and "SetColumn(" not in raise_body
assert "OffsetSkillPoint" not in raise_body
assert "if (w->pending)" in body(window, "void CIFGori::Open(")
assert "m_goriState != Ready" in body(gori, "bool AQ_MutatedItem::Execute")
assert equipment.index('strFile += "_f.bsr"') < equipment.index("if (!pResource)", equipment.index('strFile += "_f.bsr"'))
assert "AssertLoadingFailed" not in resource
with tempfile.TemporaryDirectory(dir=Path.cwd() / "build/fast", prefix="astra-b-") as folder:
    Path(folder, "test.cpp").write_text(code, encoding="latin1")
    subprocess.run(["cl", "/nologo", "/EHsc", "/O2", "/W3", "test.cpp", "/link", "pdh.lib"],
                   check=True, cwd=folder)
    subprocess.run([str(Path(folder, "test.exe"))], cwd=folder, check=True, timeout=30)

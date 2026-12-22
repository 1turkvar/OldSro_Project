"""Run from repo root using python tools/tests/OpenVSRO_PR82_85.py."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
client = root / 'SilkroadOnline/Client/client'
def read(name):
    return (client/name).read_text(encoding='latin1')

def function(s, sig):
    start = s.index(sig)
    start = s.rfind('\n', 0, start) + 1
    indent = s[start:start+len(s[start:])-len(s[start:].lstrip())]
    return s[start:s.index('\n'+indent+'}', start)+len(indent)+2]+'\n'

title = read('Scenes/CPSTitle.cpp')
stat = read('AutoStat.cpp')
skill = read('AutoSkill.cpp')
extra = read('ServerListExtra.cpp')
net = read('Network/NetProcessInInterface.cpp')
text = read('Core/CTextStringManager.cpp').split('char CTextStringManager::LoadTextStrings(')[1]
assert text.index('reader.Attach(') < text.index('reader.m_bCommentAtStart = true;') < text.index('reader.NextNonEmptyLine()')
assert 'row.strDisplayName, row.wShardId' in title and 'it->wShardId != s_confirmedShard' in title
assert 's_mapServers[shard.wShardId]' in extra
for flag in ('true','false'):
    assert 'AutoStat::OnAnswer(byResult == 1, '+flag+');' in net
for src in [stat,skill]:
    assert 'L"Shard%d:"' in src
assert 'CClientLevelLimits::MasteryLimit' in skill and 'CClientLevelLimits::AllowsSkill' in skill
code = r'''
#include <windows.h>
#include <stdio.h>
#include <assert.h>
#include <set>
#include <vector>
#include <string>
#include "gfx/gfxmainframe/StringLineReaderW.h"
#define LWString std::wstring
typedef std::set<DWORD> MasterySet;
struct CPSTitle {enum{COLUMN_NAME=0};};
struct CIFOListCtrl {
    int m_nRowCount;
    DWORD ids[2];
    void GetCellData(int row,int col,DWORD* id){assert(!col);*id=ids[row];}
};
enum {COLOR_PING_UNKNOWN,COLOR_PING_GOOD,COLOR_PING_FAIR,COLOR_PING_SLOW,COLOR_PING_BAD};
enum {PAUSE_AFTER_OK_MS=400,PAUSE_AFTER_ERROR_MS=10000,ANSWER_TIMEOUT_MS=3000};
struct Frame { char m_szProgramDir[MAX_PATH]; } frame,*g_pMainFrame=&frame;
struct Player { int m_wStatPoints; } player,*g_pLocalPlayer=&player;
struct Sender {int last;void SendStatIncrease(int,int n,int,int){last=n;}} sender,*g_pCGInterface=&sender;
struct Check{int v;int IsChecked(){return v;}void SetChecked(int n){v=n;}};
'''
for src,sig in [(title,'static DWORD TitleShardAt('),(title,'static int TitleShardRow('),
                (extra,'LWString CutCountry('),(extra,'DWORD PingColor(')]:
    code += function(src,sig)
code += '''
namespace Stats {
enum {PLAYER_INFO_WINDOW=75,STAT_NONE=0,STAT_STR=1,STAT_INT=2};
int s_nStat=0,s_pendingStat=0;
bool s_bLoaded=true,s_bWaiting=false;
DWORD s_dwNextTick=0;
LWString s_strCharacter;
Check strBox,intBox,*s_pStrCheck=&strBox,*s_pIntCheck=&intBox;
'''
for sig in ('void SettingsPath(', 'void LoadSettings(', 'void SaveSettings(', 'void ReadControls(',
            'void RunNextRequest(', 'void OnAnswer('):
    code += function(stat,sig)
code += '''
}
namespace Skills {
DWORD s_pendingId=42,s_dwNextTick=0,s_rejectedId=0,s_retryAt=0;
bool s_bWaiting=true,s_pendingMastery=true,s_rejectedMastery=false;
'''
for sig in ('void ReadIdList(', 'void WriteIdList(', 'bool RecentlyRejected(', 'void OnAnswer('):
    code += function(skill,sig)
code += r'''
enum { COUNTRY_CHINESE=0,COUNTRY_EUROPEAN=1 };
struct Limits {
    static int MasteryLimit(int level){return level<50?level:50;}
    static int EuropeanLimit(int level){return level*2;}
    static int ChineseMasteryTotal(){return 90;}
    static int SkillLearnCap(){return 40;}
    static bool LegacySkill(){return false;}
    static bool AllowsSkill(int id,int level){return !id || level<=40;}
};
typedef Limits CClientLevelLimits;
struct Local {
    BYTE byCountry,m_byLevel;
    DWORD m_dwSkillPoints,m_wStrength,m_wIntellect;
    Local* GetEffectiveReferenceData(){return this;}
} local,*g_pLocalPlayer=&local;
struct SSkillListEntry{BYTE byLevel;};
struct SPlayerSkillLists {
    SSkillListEntry m[3];
    int GetTotalMasteryLevel(){return m[1].byLevel + m[2].byLevel;}
    SSkillListEntry* FindMastery(DWORD id){return id<3?&m[id]:NULL;}
    bool IsSkillOrHigherKnown(DWORD){return false;}
    DWORD FindSkillByGroup(DWORD){return 0;}
};
struct SSkillRecord {
    DWORD dwID,dwReqLearnSP,adwReqCommonMastery[2],abyReqCommonMasteryLevel[2];
    DWORD nReqCommonStr,nReqCommonInt,byBasicLevel;
};
struct CSkillData {
    SSkillRecord rec;
    typedef std::vector<CSkillData*> LevelList;
    LevelList prev;
    LevelList* GetPreviousLevels(){return &prev;}
    SSkillRecord* GetRecord(){return &rec;}
};
struct SMasterySkillSlot { DWORD dwGroupID; };
template<class T> struct TestList {typedef std::vector<T> Type;};
#define LList TestList
struct SMasterySlotTable {LList<SMasterySkillSlot>::Type listSlots;};
struct SLevelRecord {DWORD nExp_M;};
struct Manager {
    SLevelRecord level;
    SMasterySlotTable table;
    CSkillData skills[2];
    SMasterySlotTable* FindMasterySlotTable(DWORD){return &table;}
    SLevelRecord* GetLevelData(int){return &level;}
    SSkillRecord* GetSkillData(DWORD){return NULL;}
    CSkillData* FindSkillInGroupByLevel(DWORD i,BYTE){return &skills[i];}
} g_GlobalDataManager;
struct Choices {MasterySet setMastery,setSkill;} s_settings;
struct Net {
    DWORD mastery,skill;
    void SendSkillLearn(DWORD id){skill=id;}
    void SendMasteryLevelUp(DWORD id,int){mastery=id;}
} g_InterfaceNetSender;
'''
for sig in ('int MasteryLevelLimit(', 'bool TryRaiseMastery(', 'bool CanLearn(', 'bool TryLearnSkill('):
    code += function(skill,sig)
code += r'''
void checkGrowth(){
    SPlayerSkillLists lists={0};
    local.m_byLevel=60;local.m_dwSkillPoints=12;
    lists.m[1].byLevel=40;lists.m[2].byLevel=20;
    s_settings.setMastery.insert(1);s_settings.setMastery.insert(2);
    g_GlobalDataManager.level.nExp_M=13;
    assert(!TryRaiseMastery(lists));
    g_GlobalDataManager.level.nExp_M=12;
    assert(TryRaiseMastery(lists) && g_InterfaceNetSender.mastery==2);
    lists.m[2].byLevel=50;
    assert(!TryRaiseMastery(lists));
    local.byCountry=1;assert(TryRaiseMastery(lists) && g_InterfaceNetSender.mastery==1);
    lists.m[1].byLevel=50;assert(!TryRaiseMastery(lists));
    s_settings.setSkill.insert(1);
    for(int i=0;i<2;i++){
        SMasterySkillSlot slot={(DWORD)i};
        g_GlobalDataManager.table.listSlots.push_back(slot);
        SSkillRecord& r=g_GlobalDataManager.skills[i].rec;
        r.dwID=100+i;r.dwReqLearnSP=10-i;r.adwReqCommonMastery[0]=1;r.abyReqCommonMasteryLevel[0]=40;
    }
    assert(TryLearnSkill(lists) && g_InterfaceNetSender.skill==101);
    g_GlobalDataManager.skills[1].rec.abyReqCommonMasteryLevel[0]=41;
    assert(TryLearnSkill(lists) && g_InterfaceNetSender.skill==100);
    local.m_dwSkillPoints=9;assert(!TryLearnSkill(lists));
    puts("PASS mastery ordering, caps, SP, cheapest eligible skill");
}
}
int main(){
    assert(GetCurrentDirectoryA(MAX_PATH,frame.m_szProgramDir)<MAX_PATH);
    for(int mode=0;mode<=1;mode++){
        wchar_t buf[]=L" // note\r\n1\tTR\thttp://example.org\tEN\r\n2\tOK\r\n";
        CStringLineReaderW r(FALSE,TRUE);
        r.Attach(buf,(int)wcslen(buf));
        r.m_bCommentAtStart=mode!=0;
        CStringProcessW* s=r.NextNonEmptyLine();
        assert(s && *s->m_pszLine==L'1' && (wcsstr(s->m_pszLine,L"example.org")!=NULL)==(mode!=0));
        s=r.NextNonEmptyLine();assert(s && *s->m_pszLine==L'2');
    }
    LWString a=L"Atlas#TR",b=L"Atlas#EU";
    assert(CutCountry(L"Atlas#TR#$T",&a)==L"TR" && CutCountry(L"Atlas#EU",&b)==L"EU" && a==b);
    CIFOListCtrl list={2,{10,20}};
    assert(TitleShardRow(&list,20)==1 && TitleShardRow(&list,12)==-1);
    list.ids[0]=20;list.ids[1]=10;assert(TitleShardRow(&list,20)==0);
    assert(PingColor(-1)==COLOR_PING_UNKNOWN && PingColor(99)==COLOR_PING_GOOD);
    assert(PingColor(100)==COLOR_PING_FAIR && PingColor(200)==COLOR_PING_SLOW && PingColor(300)==COLOR_PING_BAD);
    using namespace Stats;
    s_strCharacter=L"Shard2:Test";LoadSettings(s_strCharacter);assert(s_nStat==0);
    strBox.v=1;ReadControls();assert(s_nStat==1);intBox.v=1;ReadControls();
    assert(!strBox.v && s_nStat==2);
    LoadSettings(L"Shard3:Test");assert(s_nStat==0);
    LoadSettings(s_strCharacter);assert(s_nStat==2);
    s_dwNextTick=GetTickCount();RunNextRequest();assert(sender.last==0);
    player.m_wStatPoints=3;RunNextRequest();assert(sender.last==2 && s_bWaiting);
    OnAnswer(true,false);assert(s_bWaiting);OnAnswer(true,true);assert(!s_bWaiting);
    wchar_t path[512];SettingsPath(path,512);MasterySet ids,restored;ids.insert(257);ids.insert(258);
    Skills::WriteIdList(s_strCharacter.c_str(),L"AutoMasteryIds",path,ids);
    Skills::ReadIdList(s_strCharacter.c_str(),L"AutoSkillIds",path,&restored);assert(restored.empty());
    Skills::ReadIdList(s_strCharacter.c_str(),L"AutoMasteryIds",path,&restored);assert(ids==restored);
    Skills::OnAnswer(true,false,42);Skills::OnAnswer(true,true,43);assert(Skills::s_bWaiting);
    Skills::OnAnswer(false,true,0);assert(!Skills::s_bWaiting && Skills::RecentlyRejected(42,true));
    assert(!Skills::RecentlyRejected(42,false));
    Skills::checkGrowth();
    puts("PASS text, shards, country, ping, stat toggles, INI isolation, pending replies, rejection");
}
'''
with tempfile.TemporaryDirectory(dir=root/'build') as folder:
    work = Path(folder)
    (work/'test.cpp').write_bytes(code.encode('latin1'))
    rel = work.relative_to(root)
    build = (r'call toolchain\env.cmd && cl /nologo /MT /EHa /O2 /Gy /DSRO_CLIENT /D_WIN32_WINNT=0x0500 '
             r'/D_SECURE_SCL_THROWS=1 /IJMX_Library '
             f'/Fo{rel}\\ /Fe{rel}\\test.exe {rel}\\test.cpp '
             r'JMX_Library\gfx\gfxmainframe\StringLineReaderW.cpp JMX_Library\gfx\gfxmainframe\StringProcessW.cpp /link /OPT:REF')
    subprocess.run(['cmd','/c',build],cwd=root,check=True)
    subprocess.run([str(work/'test.exe')],cwd=work,check=True)

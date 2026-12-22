"""Run from repository root with Python 3, VC8 and local SQL Server."""
from pathlib import Path
import subprocess
import re

root = Path(__file__).resolve().parents[2]
out = root / 'build/pr1222'
out.mkdir(parents=True, exist_ok=True)
gs = root / 'SilkroadOnline/Server/SR_GameServer'
sm = gs.parent / 'SR_ShardManager'
cl = root / 'SilkroadOnline/Client/client'


def src(path):
    return path.read_text(encoding='latin1')


def block(path, first, last):
    s = src(path)
    i = s.index(first)
    return s[i:s.index(last, i) + len(last)]


menu = src(gs/'Object/GObjPC_MsgHandler.cpp')
assert re.search(r'ClearTalkMenu\(\);[^{}]*m_adw2018\[4\] = 0;', menu)
assert '!pTarget || !pTarget->IsNPCNPC()' in menu
assert 'byState != PC_STATE_TALK && byState != PC_STATE_MENU' in menu
assert src(gs/'AsyncQuery_Storage.cpp').count('(__int64)0, m_Update.m_byOperation, dwCharID') == 2
assert 'SetItemLock(0)' not in block(gs/'TradeMgr.cpp', 'WORD CTradeMgr::RemoveTradeItem', '\n}')
assert 'm_aHandler[0xA309] = &CServiceManagerProcess::OnMsg_A308;' in src(
    root/'JMX_CommonServers/GlobalManager/ServiceManagerProcess.cpp')
assert 'team.m_dwLevelSum -= byLastMemberLevel;' in src(sm/'BattleArena.cpp')
assert '&ownerPlace.pos, &place.pos, &ownerPlace.wRegionID' in src(gs/'Positioner.cpp')
assert 'LoadAudioSettings();' in block(cl/'Windows/CNIFOption.cpp', 'CNIFOption::CloseWindow(', '\n}')
assert src(cl/'Windows/CNIFOption.cpp').count('|| !dwModeData') >= 2
assert 'ClearRegistrations();' in block(cl/'Gameplay/CPartyRegDataMgr.cpp', '::~CPartyRegDataMgr(', '\n}')
drop = src(cl/'Objects/CDropItemManager.cpp')
assert drop.index('!g_pLocalPlayer || !dwCosId') < drop.index('if (!pCos)', drop.index('!g_pLocalPlayer || !dwCosId')) < drop.index('pCos->dwField163B4 &= ~1;')
for event in ['NormalEvent', 'SummonScrollEvent']:
    assert 'return RegisterAtItemObj(pszCodeName);' in src(gs/('Quest/'+event+'.cpp'))
market = gs/'OpenMarketAgent.cpp'
assert 'reinterpret_cast<const RefObjItem*>(pRef)->Params[2].Param' in src(market)
board = src(cl/'Windows/CIFSkillBoard.cpp')
assert board.count('delete[] m_ppGroups;') == 2 and 'free(m_ppGroups)' not in board
assert 'pRecord->dwUISkillColumn >= (DWORD)pMastery->GetData()->nGroupNum' in board
print('PASS source contracts', flush=True)

# Compile production fragments with small fixtures for engine dependencies.
code = r'''
#include "JMX_CommonServers/MachineManager/PerfCounter.cpp"
#include <algorithm>
#include <vector>
#include <list>
#include <assert.h>
#include <stdio.h>
struct RefObjCommon { DWORD ID; } item = { 123 };
bool g_pGameReferenceData = true;
const RefObjCommon* FindRefObj(const char* s) { return strcmp(s,"test")==0 ? &item : NULL; }
std::map<DWORD,std::vector<DWORD>*> g_mapRefObjItemQuestIDs;
struct CQuestBase { DWORD m_dwID; int RegisterAtItemObj(const char*); };
''' + block(gs/'Quest/BasicQuest.cpp','int CQuestBase::RegisterAtItemObj','\n}') + '''
bool stopped(bool bSleepSkill, DWORD mask){
''' + block(gs/'ZoeZoeRnd.cpp','DWORD dwStopMask =',';') + '''
return (mask & dwStopMask)!=0;
}
LONG SecondsSinceEnd(LONG a,LONG b){return b-a;}
LONG CTimeSpan(int,int,int,LONG s){return s;}
struct Goods { int Status, UseCash; LONG RegDate,EndDate; };
void expire(Goods* pGoods, DWORD dwServiceRefID, LONG serviceSeconds){
''' + block(market,'const LONG OPEN_MARKET_SALE_SECONDS =',';') + '''
do {
''' + block(market,'if (pGoods->Status || dwServiceRefID','continue;') + '''
LONG& dtEnd=pGoods->EndDate;
''' + block(market,'const LONG listedSeconds =','serviceSeconds);') + '''
} while(false);
}
struct Target { bool npc; bool IsNPCNPC(){return npc;} };
struct Menu {
enum {PC_STATE_TALK=5,PC_STATE_MENU=6};
BYTE m_pLifeState[7];
DWORD m_adw2018[5];
void TerminateMenuReq(){m_adw2018[4]=0;}
void answer(Target* pTarget){
''' + block(gs/'Object/GObjPC_MsgHandler.cpp','BYTE byState = m_pLifeState[6];\n    if (!pTarget || !pTarget->IsNPCNPC()', 'return;\n    }') + '''
}
};
struct Offer { __int64 m_nDBID; };
struct TRADE_SIDE { typedef std::list<Offer*> ItemList; DWORD dwID; ItemList listItem; };
struct TRADE_INFO { TRADE_SIDE aSide[2]; BOOL HasItem(DWORD,__int64) const; };
''' + block(gs/'TradeMgr.cpp','BOOL TRADE_INFO::HasItem','\n}') + '''
int main(){
Menu m={0};
Target npc={true},other={false};
for(BYTE state=0;state<8;state++){
m.m_pLifeState[6]=state;m.m_adw2018[4]=7;m.answer(&npc);
assert(m.m_adw2018[4]==((state==5||state==6)?7:0));
m.m_adw2018[4]=7;m.answer(NULL);assert(!m.m_adw2018[4]);
m.m_adw2018[4]=7;m.answer(&other);assert(!m.m_adw2018[4]);
}
TRADE_INFO trade; trade.aSide[0].dwID=100;trade.aSide[1].dwID=200;
Offer x={456}; trade.aSide[0].listItem.push_back(&x);
assert(trade.HasItem(100,456) && !trade.HasItem(200,456));
trade.aSide[0].listItem.clear();assert(!trade.HasItem(100,456));
puts("PASS NPC menu, trade offer");

struct Input { WORD stBegin[6],stEnd[6]; } in={{2026,12,30,23,58,59},{2027,1,2,3,4,5}}, *pSrc=&in;
struct Output { SYSTEMTIME stBegin,stEnd; } dst={0}, *pDst=&dst;
''' + block(sm/'ShardSchedule.cpp','const WORD* pBegin =','pDst->stEnd.wSecond = pEnd[5];') + '''
assert(dst.stBegin.wYear==2026 && dst.stBegin.wMonth==12 && dst.stBegin.wDay==30 && dst.stBegin.wHour==23 && dst.stBegin.wMinute==58 && dst.stBegin.wSecond==59);
assert(dst.stEnd.wYear==2027 && dst.stEnd.wMonth==1 && dst.stEnd.wDay==2 && dst.stEnd.wHour==3 && dst.stEnd.wMinute==4 && dst.stEnd.wSecond==5);
CQuestBase q={17};
assert(!q.RegisterAtItemObj(NULL) && !q.RegisterAtItemObj("") && !q.RegisterAtItemObj("bad"));
assert(q.RegisterAtItemObj("test") && q.RegisterAtItemObj("test"));
assert(g_mapRefObjItemQuestIDs[123]->size()==1);
q.m_dwID=18;
assert(q.RegisterAtItemObj("test") && g_mapRefObjItemQuestIDs[123]->size()==2);
delete g_mapRefObjItemQuestIDs[123];
assert(!stopped(true,64) && stopped(false,64) && stopped(true,1) && stopped(true,0x4000));
for(int s=0;s<3;s++) for(int id=1;id<=2;id++){
Goods g={s,id,100,604900};
expire(&g,1,345600);
expire(&g,1,345600);
assert(g.EndDate==((!s && id==1)?259300:604900));
}
'''
for name in ['BattleArena','FlagWorld']:
    code += '''
{std::list<DWORD> m_listMember;
m_listMember.push_back(11);m_listMember.push_back(22);
''' + block(sm/(name+'.cpp'),'DWORD dwJID = m_listMember.back();','m_listMember.pop_back();') + '''
assert(dwJID==22 && m_listMember.size()==1 && m_listMember.front()==11);}
'''
code += '''
puts("PASS schedule, quest, sleep, market, arena, flag");
assert(PerfCounter_ToLong(3221225472i64)==LONG_MAX && PerfCounter_ToLong(-3221225472i64)==LONG_MIN && PerfCounter_ToLong(123)==123);
assert(PerfCounter_OpenQuery() && PerfCounter_Add(0) && PerfCounter_Add(1));
PerfCounter_CollectAll(); Sleep(1100); PerfCounter_CollectAll();
LONG v=0,a=0,b=0,c=0;
PerfCounter_GetValues(1,&v,&a,&b,&c);
printf("PDH committed bytes %ld min %ld max %ld mean %ld\\n",v,a,b,c);
assert(v>0);
PerfCounter_CloseAll(); PerfCounter_CloseAll();
puts("PASS PDH");
return 0;}
'''
(out/'regression.cpp').write_bytes(code.encode('latin1'))
subprocess.run(['cmd','/c',r'call toolchain\env.cmd && cl /nologo /MT /EHsc /I. /D_WIN32_WINNT=0x0501 build\pr1222\regression.cpp /Fobuild\pr1222\regression.obj /Febuild\pr1222\regression.exe pdh.lib && build\pr1222\regression.exe'],cwd=root,check=True)

sql = """
SET NOCOUNT ON;
IF (SELECT COUNT(*) FROM sys.procedures WHERE name IN
('_STRG_RESTORE_SOLDITEM_EQUIP_NORMAL','_STRG_RESTORE_SOLDITEM_ITEM_MAGIC')
AND CHARINDEX('0 < @OldItemID',OBJECT_DEFINITION(object_id))>0
AND CHARINDEX('WHERE nItemDBID = @OldItemID',OBJECT_DEFINITION(object_id))>0)<>2
THROW 51000, 'Restore contract changed',1;
IF ISNULL(CHARINDEX('delete from _BindingOptionWithItem where nItemDBID = @FreeItemID',
OBJECT_DEFINITION(OBJECT_ID('_STRG_ALLOC_ITEM_NoTX'))),0)=0
THROW 51001, 'Allocator contract changed',1;
IF NOT EXISTS (SELECT 1 FROM dbo._RefObjCommon c JOIN dbo._RefObjItem i ON c.Link=i.ID
WHERE c.CodeName128='ITEM_MALL_OPEN_MARKET_TICKET' AND i.Param2=30 AND i.Param3=345600)
THROW 51002, 'Ticket data changed',1;
CREATE TABLE #binding(nItemDBID bigint, value int);
DECLARE @scenario int=0, @OldItemID bigint, @NewItemID bigint;
WHILE @scenario<4
BEGIN
  DELETE FROM #binding;
  SET @OldItemID=CASE WHEN @scenario=0 THEN 10 ELSE 0 END;
  SET @NewItemID=CASE WHEN @scenario=1 THEN 10 ELSE 20 END;
  INSERT #binding VALUES(10,CASE WHEN @scenario=3 THEN 999 ELSE 42 END);
  DELETE FROM #binding WHERE nItemDBID=@NewItemID;
  IF (@OldItemID <> @NewItemID) AND (0 < @OldItemID)
    UPDATE #binding SET nItemDBID=@NewItemID WHERE nItemDBID=@OldItemID;
  INSERT #binding VALUES(@NewItemID,42);
  IF (SELECT COUNT(*) FROM #binding WHERE nItemDBID=@NewItemID) <> CASE WHEN @scenario=0 THEN 2 ELSE 1 END
    THROW 51003, 'Unexpected binding count',1;
  IF @scenario=3 AND NOT EXISTS(SELECT 1 FROM #binding WHERE nItemDBID=10 AND value=999)
    THROW 51004, 'Reused item changed',1;
  SET @scenario+=1;
END
PRINT 'PASS SQL contracts, original duplicate, same/new/reused IDs';
"""
subprocess.run(['sqlcmd','-S','.','-E','-d','SRO_VT_SHARD','-b','-Q',sql],check=True)

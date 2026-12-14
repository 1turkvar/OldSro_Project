r"""Run from the repository after call toolchain\env.cmd. No service or SQL required."""
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
gs = root / "SilkroadOnline/Server/SR_GameServer"


def function(file, signature):
    source = (gs / file).read_text(encoding="latin1")
    start = re.search(r"^" + re.escape(signature) + r"\([^;{}]*\)\s*\{", source, re.M).start()
    return source[start:source.index("\n}", start) + 2] + "\n"


def player(signature):
    return function("GObjPC_QuestManager.cpp", signature)


def manager(signature):
    return function("GameServer_2.cpp", "int Quest::CQuestManager::" + signature)


cpp = r"""
#include <windows.h>
#include <map>
#include <list>
#include <vector>
#include <algorithm>
#include <stdio.h>
#include <stdlib.h>
void verify(bool ok, int line, const char* expression)
{
    if (!ok) {
        printf("failed at %d: %s\n", line, expression);
        exit(1);
    }
}
#define CHECK(condition) verify(!!(condition), __LINE__, #condition)
typedef char X86Only[sizeof(void*) == sizeof(int) ? 1 : -1];
int asserts;
int BSAssertFail(){++asserts;return 17;}
namespace Quest {
struct CQuestManager {
    typedef std::map<DWORD,DWORD> ValueMap;
    ValueMap m_mapValue;
    int Sub580150(DWORD,DWORD);
    int Sub5801E0(DWORD);
};
}
struct sEventResult { BYTE m_byKind, m_byResult; };
int allocations, returnsToPool;
bool failAllocation;
void (*onAllocate)() = NULL;
sEventResult* EventResult_New(){
    if(failAllocation) return NULL;
    if(onAllocate) onAllocate();
    ++allocations;
    return new sEventResult;
}
void EventResult_Delete(sEventResult** pp){
    ++returnsToPool;
    delete *pp;
    *pp=NULL;
}
struct Owner {std::vector<DWORD> m_vec2200;};
struct CGObjPC_QuestManager {
    typedef std::map<DWORD,DWORD> InsDungeonMap;
    typedef std::map<DWORD,sEventResult*> EventResultMap;
    InsDungeonMap m_mapInsDungeon;
    EventResultMap m_mapEventResult;
    Owner* m_pOwner;
};
CGObjPC_QuestManager* duringInsert = NULL;
void registerFirst(){
    onAllocate = NULL;
    duringInsert->m_mapEventResult[7] = EventResult_New();
    duringInsert->m_mapEventResult[7]->m_byKind = 4;
    duringInsert->m_mapEventResult[7]->m_byResult = 5;
}
struct sSpot {DWORD id;};
struct CGObjPC_SpotManager {
    typedef std::list<sSpot*> SpotList;
    SpotList m_listSpot;
};
std::vector<DWORD> calls;
DWORD Spot_GetID(sSpot* p){return p->id;}
void SpotMgr_SendRemoved(CGObjPC_SpotManager*,sSpot* p){calls.push_back(p->id);}
void Spot_Delete(sSpot** pp){calls.push_back(100+(*pp)->id); delete *pp; *pp=NULL;}
""" + manager("Sub580150") + manager("Sub5801E0") + \
    player("inline int VectorEndEax") + player("int VectorPushBackEax") + \
    player("int QuestMgr_AddCompletedQuestID") + \
    player("BOOL QuestMgr_SetInsDungeonInfo") + player("int QuestMgr_GetInsDungeonInfo") + \
    player("BOOL QuestMgr_SetEventResultInfo") + player("BYTE QuestMgr_GetEventResultInfo") + \
    function("QuestGameServer.cpp", "BOOL SpotMgr_UnregisterSpot") + r"""
int main(){
    Quest::CQuestManager q;
    CHECK(q.Sub5801E0(1)==0);
    CHECK(q.Sub580150(1,0)==17 && q.Sub580150(1,(DWORD)-1)==17);
    CHECK(q.m_mapValue.empty() && asserts==2);
    const int first=q.Sub580150(1,3);
    CHECK(first && first==(int)(INT_PTR)&q.m_mapValue[1]);
    for(DWORD i=2;i<512;++i) CHECK(q.Sub580150(i,i)!=0);
    CHECK(q.Sub580150(1,5)==first && q.Sub5801E0(1)==8);
    CHECK(q.Sub580150(1,(DWORD)-8)==first && q.Sub5801E0(1)==0);
    puts("counter: insert, stable map node, add, subtract, invalid first values OK");

    std::vector<DWORD> values;
    int grows=0, spare=0;
    for(DWORD i=0;i<1024;++i){
        if(values.capacity()==values.size()) ++grows; else ++spare;
        const int end=VectorPushBackEax(values,i);
        CHECK(end==(int)(INT_PTR)(&values.front()+values.size()));
        CHECK(values.size()==i+1 && values.back()==i);
    }
    CHECK(grows>1 && spare>0);
    Owner owner;
    CGObjPC_QuestManager player;
    player.m_pOwner=&owner;
    CHECK(QuestMgr_AddCompletedQuestID(&player,9)!=0);
    CHECK(QuestMgr_AddCompletedQuestID(&player,9)==(int)(INT_PTR)&owner.m_vec2200);
    CHECK(owner.m_vec2200.size()==1);
    printf("vector: 1024 appends, growth=%d spare=%d, duplicate ignored OK\n",grows,spare);

    CHECK(QuestMgr_GetInsDungeonInfo(&player,5)==0);
    BOOL slot=QuestMgr_SetInsDungeonInfo(&player,5,0);
    CHECK(slot && slot==(BOOL)(INT_PTR)&player.m_mapInsDungeon[5]);
    CHECK(QuestMgr_SetInsDungeonInfo(&player,5,42)==slot);
    CHECK(QuestMgr_GetInsDungeonInfo(&player,5)==42 && player.m_mapInsDungeon.size()==1);
    puts("dungeon: missing, zero, overwrite, same slot OK");

    failAllocation=true;
    CHECK(!QuestMgr_SetEventResultInfo(&player,7,1,2) && player.m_mapEventResult.empty());
    failAllocation=false;
    BOOL saved=QuestMgr_SetEventResultInfo(&player,7,1,2);
    CHECK(saved && saved==(BOOL)(INT_PTR)player.m_mapEventResult[7]);
    CHECK(QuestMgr_GetEventResultInfo(&player,7,1)==2);
    CHECK(QuestMgr_GetEventResultInfo(&player,7,2)==0);
    CHECK(QuestMgr_SetEventResultInfo(&player,7,258,259)==saved);
    CHECK(QuestMgr_GetEventResultInfo(&player,7,2)==3 && allocations==1);
    EventResult_Delete(&player.m_mapEventResult[7]);
    player.m_mapEventResult.clear();
    CHECK(returnsToPool==allocations);
    duringInsert=&player;
    onAllocate=registerFirst;
    CHECK(QuestMgr_SetEventResultInfo(&player,7,1,2)!=0);
    CHECK(QuestMgr_GetEventResultInfo(&player,7,4)==5);
    CHECK(allocations==3 && returnsToPool==2);
    EventResult_Delete(&player.m_mapEventResult[7]);
    player.m_mapEventResult.clear();
    CHECK(returnsToPool==allocations);
    puts("event: pool failure, update, kind, BYTE conversion, duplicate cleanup OK");

    CGObjPC_SpotManager spots;
    BOOL head=(BOOL)(INT_PTR)spots.m_listSpot.end()._Mynode();
    CHECK(head && SpotMgr_UnregisterSpot(4,&spots)==head && calls.empty());
    for(DWORD id=1;id<=3;++id){
        sSpot* p=new sSpot;
        p->id=id;
        spots.m_listSpot.push_back(p);
    }
    CHECK(SpotMgr_UnregisterSpot(2,&spots)==TRUE);
    CHECK(spots.m_listSpot.size()==2 && spots.m_listSpot.front()->id==1 && spots.m_listSpot.back()->id==3);
    CHECK(SpotMgr_UnregisterSpot(2,&spots)==head && calls.size()==2);
    CHECK(SpotMgr_UnregisterSpot(1,&spots)==TRUE && SpotMgr_UnregisterSpot(3,&spots)==TRUE);
    CHECK(spots.m_listSpot.empty() && calls.size()==6);
    CHECK(calls[0]==2 && calls[1]==102 && calls[2]==1 && calls[3]==101 && calls[4]==3 && calls[5]==103);
    puts("spots: empty, middle, repeated, first, last, notification before release OK");
    return 0;
}
"""
with tempfile.TemporaryDirectory(dir=root / "build", prefix="quest-return-") as tmp:
    Path(tmp, "test.cpp").write_text(cpp, encoding="latin1")
    common = ["cl", "/nologo", "/MT", "/EHa", "/GS", "/W4", "/we4172", "/we4700",
              "/we4715", "/we4789", "/DNDEBUG", "/D_SECURE_SCL_THROWS=1"]
    for label, flags in [("strict", ["/Od", "/RTC1", "/DSRO_MEMORY_CHECKS=1",
                                      "/D_CRT_SECURE_CPP_OVERLOAD_STANDARD_NAMES=1"]),
                         ("optimized", ["/O2"])]:
        print(label, flush=True)
        subprocess.run(common + flags + ["test.cpp", "/Fe" + label + ".exe"], cwd=tmp, check=True)
        subprocess.run([str(Path(tmp, label + ".exe"))], cwd=tmp, check=True, timeout=30)

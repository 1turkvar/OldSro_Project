"""VC8 x86 offline tests. Run after toolchain/env.cmd."""
from pathlib import Path
import tempfile
import subprocess

root = Path(__file__).resolve().parents[1]
gs = root/'SilkroadOnline/Server/SR_GameServer'
lib = root/'JMX_Library/BSLib'


def part(path, start, stop):
    source = path.read_text(encoding='latin1')
    pos = source.index(start)
    return source[pos:source.index(stop, pos)]


def func(file, signature, scope):
    return part(gs/file, signature, '\n}').replace(scope+'::', '') + '\n}\n'


mgr = (gs/'AISquadManager.h').read_text('latin1')
if mgr.index('#include "SR_GameServer/AISquad.h"') > mgr.index('CChunkAllocatorST<CSquad>'):
    raise RuntimeError('Squad definition must precede allocator')
make = 'MakeStuff.cpp'
material = 'CMakeStuff_ResolveMaterial'
pieces = {
    'queue': part(lib/'Que.h', 'template <class T>', '\n};') + '\n};',
    'pool': part(lib/'ChunkAllocator.h', 'template <class T>', '// Same pool'),
    'counts': func(make, 'static BOOL ResolveMaterialCounts(', material),
    'room': func(make, 'BOOL CMakeStuff_ResolveMaterial::HasRoomForMaterials(', material),
    'plan': part(gs/'ResolveMaterialJob.inl', 'static bool Snapshot(', 'class AQ_ResolveMaterial'),
    'cost': func(make, 'BOOL CMakeStuff_ResolveMaterial::HasEnoughRondo(', material),
    'quest': func('QuestGameServer.cpp', 'int Quest::CGameServer::DelItemsMode2(', 'Quest::CGameServer'),
    'post': func('Enchant_Reinforce.cpp', 'void CEnchant_UpperReinforce::PostBindOption(', 'CEnchant_UpperReinforce'),
    'rate': part(gs/'ZoeZoeRnd.cpp', 'if (!SkillData_Ptr(pSkill, SKILLPTR_ck))\n        {\n            // Truncate', '// Apply this target'),
}
code = r"""
#include <windows.h>
#include "ResolveMaterialSQL.h"
#include <string>
#include <list>
#include <deque>
#include <vector>
#include <map>
#include <stdio.h>
#include <stdlib.h>
int checks,asserts;
void verify(bool ok,int line) {
    ++checks;
    if(!ok){printf("FAILED line %d\n",line); exit(1);}
}
#define CHECK(x) verify(!!(x),__LINE__)
void BSAssertFail(){++asserts;}
#define JMX_FRAMEWORK_2011
#define CHUNK_ALLOCATOR_LOG_FLAGS 0
void NetEngineLog(DWORD,const char*){exit(2);}
template<class T> struct BSAlloc {typedef std::allocator<T> Type;};
@queue@
@pool@
int made,gone;
struct Counted {
    std::map<int,int> members;
    Counted(){++made;}
    virtual ~Counted(){++gone;}
};
void poolTest(){
    for(int k=0;k<3;++k){
        made=gone=0;
        {
            CChunkAllocatorST<Counted> pool(NULL,0,4,"test");
            for(int i=0;i<k*3;++i){
                Counted*p=pool.Alloc(); CHECK(p!=NULL); p->members[i]=i;
            }
            CHECK(made==4*k && !gone);
        }
        CHECK(gone==made);
    }
    puts("W01 empty, single, multi-block destruction OK");
}
namespace inventory {
struct CGObj {};
struct RefObjItem {int MaxStack;} ref={10};
DWORD values[4]={10,10,10,10},m_dwCount=1;
int price=1000,stock=9;
const char* names[4]={"a","b","c","d"};
struct Rec {__int64 ID64;int RefItemID;} record={12,101};
struct CGItem:CGObj {
    Rec* GetRecord(){return &record;}
    __int64 GetSerial(){return 1234;}
    const char* GetCodeName(){return "a";}
    static const char* GetRefParamDesc(int i,CGObj*){return names[i];}
    DWORD GetRefObjID(){return 42;}
    int GetRefPrice(){return price;}
    int GetStockCount(){return stock;}
} item;
const RefObjItem* FindRefItem(const std::string& s){return s=="missing"?NULL:&ref;}
DWORD GetItemParam(CGItem*,int i){return values[i];}
struct Entry {DWORD dw8;};
typedef std::vector<Entry> MakeStuffStacks;
MakeStuffStacks stacks;
int freeCount;
BYTE merge=0xFF;
struct PC {
    struct Store {
        int m_nSize;
        CGItem* GetItem(int slot){return slot==merge?&item:NULL;}
    } m_Inventory;
    DWORD FindEmptySlotNum(int,DWORD){return freeCount;}
    BYTE FindStackSlotByCodeName(const char*,int){return merge;}
} pc,*m_pPC=&pc;
MakeStuffStacks& GetRondoStacks(PC*){return stacks;}
@counts@
@room@
typedef PC CGObjPC;
bool StrEqualNoCase(const char*a,const char*b){return !_stricmp(a,b);}
using MaterialSQL::Plan;
using MaterialSQL::Change;
@plan@
@cost@
void run(){
    freeCount=4;
    CHECK(HasRoomForMaterials(&item));
    freeCount=3;CHECK(!HasRoomForMaterials(&item));
    for(DWORD q=1;q<=2600;++q){
        values[0]=q;
        int required=3+(int)((q+9)/10);
        freeCount=required>255?255:required;
        CHECK((HasRoomForMaterials(&item)!=0)==(required<=255));
        --freeCount; CHECK(!HasRoomForMaterials(&item));
    }
    values[0]=20;freeCount=5;
    CHECK(HasRoomForMaterials(&item));
    pc.m_Inventory.m_nSize=15;
    Plan p;
    CHECK(PlanOutput(&pc,p,"a",101,10,10));
    CHECK(PlanOutput(&pc,p,"a",101,10,10));
    CHECK(p.size()==2 && p[0].slot==13 && p[1].slot==14);
    CHECK(!PlanOutput(&pc,p,"b",102,1,10));
    p.clear(); merge=13; stock=8;
    CHECK(PlanOutput(&pc,p,"a",101,1,10));
    CHECK(PlanOutput(&pc,p,"a",101,1,10));
    CHECK(p.size()==1 && p[0].id==12 && p[0].before==8 && p[0].after==10 && stock==8);
    CHECK(PlanOutput(&pc,p,"a",101,1,10) && p.size()==2 && p[1].id==0);
    merge=0xFF; stock=9;
    values[0]=21;CHECK(!HasRoomForMaterials(&item));
    merge=2;CHECK(HasRoomForMaterials(&item));
    values[1]=1; freeCount=4;CHECK(!HasRoomForMaterials(&item));
    stock=8;CHECK(HasRoomForMaterials(&item));
    merge=0xFF;values[1]=10;freeCount=6;
    ref.MaxStack=0;CHECK(!HasRoomForMaterials(&item));
    ref.MaxStack=-1;CHECK(!HasRoomForMaterials(&item));
    ref.MaxStack=65536;CHECK(!HasRoomForMaterials(&item));
    ref.MaxStack=40000;values[0]=32767;CHECK(HasRoomForMaterials(&item));
    values[0]=32768;CHECK(!HasRoomForMaterials(&item));
    ref.MaxStack=10;values[0]=0x80000001u;m_dwCount=2;CHECK(!HasRoomForMaterials(&item));
    values[0]=1;names[3]=NULL;CHECK(!HasRoomForMaterials(&item));
    names[3]="missing";CHECK(!HasRoomForMaterials(&item));
    DWORD need=0; Entry e={4};stacks.push_back(e);
    CHECK(HasEnoughRondo(&item,&need) && need==4);
    m_dwCount=0x80000001u;CHECK(!HasEnoughRondo(&item,&need));
    puts("W02 capacity, stack splits, merge, invalid references, costs, immutable slot plan OK");
}}
namespace quest {
struct IGObj {} player;
int stock[10],calls,deletes;
int InquireItem(IGObj*,DWORD id,int mode,int){++calls;CHECK(id<10);return mode?stock[id]:(int)id;}
int DelItem(IGObj*,int slot,int,DWORD*,int dry){if(!dry){stock[slot]=0;++deletes;}return 1;}
@quest@
void run(){
    DWORD ids[10];int a,b;
    for(int i=0;i<10;++i){stock[i]=2;ids[i]=i;}
    for(int dry=0;dry<2;++dry){
        CHECK(!DelItemsMode2(&player,ids,11,NULL,2,&a,&b,dry) && !a && !b);
        CHECK(!DelItemsMode2(&player,ids,-1,NULL,2,&a,&b,dry));
        CHECK(!DelItemsMode2(&player,NULL,1,NULL,2,&a,&b,dry));
        CHECK(DelItemsMode2(&player,NULL,0,NULL,2,&a,&b,dry) && !calls);
    }
    CHECK(DelItemsMode2(&player,ids,10,NULL,2,&a,&b,1) && !deletes);
    CHECK(DelItemsMode2(&player,ids,10,NULL,2,&a,&b,0) && deletes==10 && a==10 && b==1);
    CHECK(DelItemsMode2(&player,ids,10,NULL,2,&a,&b,0) && deletes==10 && !a && !b);
    puts("W03 negative, null, empty, 10/11, dry run and replay OK");
}}
namespace jobs {
int state,posts,returns,updates,m_pPC,m_pOption;
enum { BIND_OPTION_KIND_0=0 };
struct CGItemEquip {void UpdateStats(int){++updates;}} item;
CGItemEquip* GetTarget(){return &item;}
struct AQ_BindOptionWithItem {
    static AQ_BindOptionWithItem* Alloc();
    bool Init(int,int,int){return state!=1;}
    void ReturnToPool(){++returns;}
} job;
AQ_BindOptionWithItem* AQ_BindOptionWithItem::Alloc(){return state==0?NULL:&job;}
bool GameDBJob_Post(AQ_BindOptionWithItem*p,int){
    CHECK(!returns);++posts;if(state==2){p->ReturnToPool();return false;}return true;
}
@post@
void run(){
    for(state=0;state<=3;++state){
        returns=posts=updates=0;DWORD flags=1;
        PostBindOption(&flags);
        CHECK(updates==1 && flags==(state==3?1u:0x40u));
        CHECK(returns==int(state==1||state==2) && posts==int(state>=2));
    }
    DWORD flags=0x10;PostBindOption(&flags);CHECK(posts==1 && updates==1 && flags==0x10);
    puts("W04 allocation, failed init, failed post, success, skip OK");
}}
namespace combat {
struct Obj {float value;float GetParam(int){return value;}};
struct Formula {float bonus;float GetAttackTypeRate(BYTE,Obj*){return bonus;}} formula;
Formula* GetSingleton_CFormulae(){return &formula;}
enum { SKILLPTR_ck=1, SKILLPTR_att=2 };
BYTE* SkillData_Ptr(BYTE*p,int kind){return (*p&kind)?p:NULL;}
BYTE rate(float base,float extra,float reduction,BYTE flags){
    Obj target={base},caster={reduction},*pTarget=&target,*pTargetObj=&target,*pCasterObj=&caster;
    BYTE*pSkill=&flags;
    formula.bonus=extra;
    struct Hit{BYTE byBlockRate;} hit={0},*pHit=&hit;
    @rate@
    return hit.byBlockRate;
}
void run(){
    for(int a=0;a<=255;++a)
        for(int b=0;b<=255-a;++b){
            CHECK(rate((float)a,(float)b,0,2)==a+b);
            CHECK(rate((float)a,(float)b,100,2)==(a+b)/2);
        }
    CHECK(rate(15.9f,1.9f,0,2)==16);
    CHECK(rate(42,7,0,0)==42 && rate(42,7,0,3)==0);
    CHECK(rate(200,100,100,2)==150 && rate(200,100,0,2)==255);
    CHECK(!rate(5,0,-100,0) && !rate(-5,0,0,0));
    puts("W05 legacy range, truncation, scaling, saturation, invalid divisor OK");
}}
int main(){
    poolTest();inventory::run();quest::run();jobs::run();combat::run();
    printf("%d checks passed\n",checks);return 0;
}
"""
for key, block in pieces.items():
    marker = '@'+key+'@'
    if code.count(marker) != 1:
        raise RuntimeError(marker)
    code = code.replace(marker, block)
with tempfile.TemporaryDirectory(dir=root/'build') as tmp:
    Path(tmp, 'test.cpp').write_bytes(code.encode('latin1'))
    for label, flags in [('strict', ['/Od', '/RTC1']), ('optimized', ['/O2'])]:
        print(label, flush=True)
        subprocess.run(['cl', '/nologo', '/MT', '/EHa', '/GS', '/W4', '/we4150',
                        '/I'+str(gs), '/we4172', '/we4700', '/we4715', '/we4789', '/we4701',
                        '/DNDEBUG', '/D_SECURE_SCL_THROWS=1',
                        '/D_CRT_SECURE_CPP_OVERLOAD_STANDARD_NAMES=1',
                        *flags, 'test.cpp', '/Fe'+label+'.exe'], cwd=tmp, check=True)
        subprocess.run([str(Path(tmp, label+'.exe'))], cwd=tmp, check=True, timeout=20)

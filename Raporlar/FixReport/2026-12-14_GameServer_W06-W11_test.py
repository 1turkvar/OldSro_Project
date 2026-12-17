"""Build actual W06-W11 planning, selection and command code with small VC8 doubles."""
from pathlib import Path
import subprocess,tempfile
root=Path(__file__).resolve().parents[1]
gs=root/'SilkroadOnline/Server/SR_GameServer'
def part(file,start,end):
    s=(gs/file).read_text('latin1')
    i=s.index(start)
    return s[i:s.index(end,i)]
actor='GCharAutoCommandActor.cpp'
code=r"""
#include <stdio.h>
#include <stdlib.h>
#include "ResolveMaterialSQL.h"
using namespace MaterialSQL;
void Verify(bool ok,int line){if(!ok){printf("FAIL %d\n",line);exit(1);}}
#define CHECK(x) Verify(!!(x),__LINE__)
struct Rec {int ID64,RefItemID;};
struct CGItem {
    Rec r; int qty; const char* name;
    Rec* GetRecord(){return &r;}
    int GetSerial(){return r.ID64+100;}
    int GetStockCount(){return qty;}
    const char* GetCodeName(){return name;}
};
struct Inventory {int m_nSize;CGItem* slots[256];CGItem* GetItem(int i){CHECK(i>=13 && i<m_nSize);return slots[i];}};
struct CGObjPC {Inventory m_Inventory;} pc;
struct PC_MAKESTUFF_ENTRY {DWORD dwSlot,dw4,dw8;};
typedef std::vector<PC_MAKESTUFF_ENTRY*> MakeStuffItems;
MakeStuffItems items;
MakeStuffItems& GetItems(CGObjPC*){return items;}
bool StrEqualNoCase(const char*a,const char*b){return !_stricmp(a,b);}
struct ParamValue {DWORD Param;};
struct RefObjItem {int ID,TypeID,MaxStack;ParamValue Params[2];} ref;
bool InstanceItem_IsTypeID(int,int,int=0,int=0){return true;}
const RefObjItem* FindRefItem(const std::string&){return &ref;}
@plan@
@craft@
@pick@
enum {AUTO_CMD_SKILL=1,AUTO_CMD_STATE_INIT=2,AUTO_CMD_STATE_EXECUTE=3};
struct CSkillData {DWORD ID,Basic_Activity;} skill;
const CSkillData* SkillRow(const CSkillData* p){return p;}
struct sAutoCommand {int m_byType,state;const CSkillData* m_pSkill;};
void AutoCommand_SetState(sAutoCommand*p,int state){p->state=state;}
struct Actor {
    int fail,calls;
    typedef BOOL (Actor::*Handler)(sAutoCommand*,WORD*);
    Handler HandlerAt(int){return &Actor::Handle;}
    BOOL Handle(sAutoCommand* p,WORD* err){
        ++calls;if(fail==4){*err=7;return FALSE;}return p->state!=fail;
    }
    @instant@
    Actor* m_pOwner;
    Actor* SkillBlockOf(Actor*){return this;}
    const CSkillData* FindUsableSkill(DWORD){return fail?NULL:&skill;}
    BOOL lookup(sAutoCommand* pCmd,WORD* pwError){
        const CSkillData* pSkill;
        @lookup@
        return pSkill==&skill;
    }
} actor;
int main(){
    CGItem a={{1,5},2,"a"},b={{2,5},7,"a"};
    pc.m_Inventory.m_nSize=18;pc.m_Inventory.slots[13]=&a;pc.m_Inventory.slots[14]=&b;
    PC_MAKESTUFF_ENTRY x={13,(DWORD)&a,2},y={14,(DWORD)&b,7};
    items.push_back(NULL);items.push_back(&x);items.push_back(&y);items.push_back(&y);
    Plan p;Craft detail;
    CHECK(ReserveIngredient(&pc,p,"a",5) && p.size()==1 && p[0].slot==14 && p[0].after==2);
    CHECK(!ReserveIngredient(&pc,p,"a",3));
    CHECK(ReserveIngredient(&pc,p,"a",2) && p.size()==2 && p[1].slot==13);
    CHECK(ReserveIngredient(&pc,p,"a",2) && p[0].after==0);
    CHECK(!ReserveIngredient(&pc,p,"a",1) && a.qty==2 && b.qty==7);
    CHECK(!ReserveIngredient(&pc,p,"a",0));
    p.clear();items[1]=&y;items[2]=&x;
    CHECK(ReserveIngredient(&pc,p,"a",5) && p[0].slot==14);
    p.clear();ref.ID=6;ref.TypeID=12;ref.MaxStack=10;
    CHECK(!CraftElement(&pc,p,detail,0,0,1) && !CraftElement(&pc,p,detail,0,13,1));
    CHECK(!CraftElement(&pc,p,detail,4,1,1));
    CHECK(CraftElement(&pc,p,detail,0,1,15) && p.size()==2 && p[1].after==5);
    CHECK(CraftElement(&pc,p,detail,0,12,5) && p.size()==2 && p[1].after==10);
    CHECK(CraftOutput(&pc,p,detail,"option",1,73,true) && detail.options[17]==73);
    CHECK(!CraftOutput(&pc,p,detail,"option",1,73,true));
    p.clear();ref.MaxStack=0;CHECK(!CraftElement(&pc,p,detail,1,1,5));
    ref.MaxStack=1;pc.m_Inventory.m_nSize=255;
    CHECK(!CraftElement(&pc,p,detail,1,1,256) && p.size()==240);
    CHECK(!PickParamByte(NULL) && !PickParamByte(&ref));
    ref.Params[1].Param=0x170000;CHECK(PickParamByte(&ref)==23);
    ref.Params[1].Param=0x17000A;for(int i=0;i<50;++i){int v=PickParamByte(&ref);CHECK(v==23 || v==10);}
    sAutoCommand cmd={1,0,&skill};
    WORD err=0;actor.fail=1;CHECK(!actor.lookup(&cmd,&err) && err==0x4004);
    actor.fail=0;err=0;CHECK(actor.lookup(&cmd,&err) && !err);
    for(int i=0;i<4;++i){
        err=0;actor.calls=0;actor.fail=i;
        CHECK(actor.RunInstant(&cmd,&err));
        CHECK(err==(i>=2 ? 0x4004 : 0) && actor.calls==(i==2?1:2));
    }
    skill.Basic_Activity=2;actor.calls=0;CHECK(!actor.RunInstant(&cmd,&err) && !actor.calls);
    cmd.m_pSkill=NULL;CHECK(actor.RunInstant(&cmd,&err) && err==0x4002);
    puts("PASS reservations, quantities, options, degree, capacity, selection, skill lookup, instant errors");
}
"""
code=code.replace('@plan@',part('ResolveMaterialJob.inl','static bool Snapshot(','class AQ_ResolveMaterial'))
code=code.replace('@craft@',part('CraftPlan.inl','namespace','WORD CMakeStuff_ResolveEquip::Execute'))
code=code.replace('@pick@',part('MakeStuff.cpp','BYTE CMakeStuff::PickParamByte','// ------').replace('CMakeStuff::',''))
code=code.replace('@instant@',part(actor,'BOOL CGCharAutoCommandActor::RunInstant','WORD CGCharAutoCommandActor::Push').replace('CGCharAutoCommandActor::',''))
code=code.replace('@lookup@',part(actor,'pSkill = SkillBlockOf(m_pOwner)->FindUsableSkill(SkillRow(pCmd->m_pSkill)->ID);','\n        }'))
with tempfile.TemporaryDirectory(dir=root/'build') as tmp:
    Path(tmp,'test.cpp').write_text(code,encoding='latin1')
    for opts in [['/Od','/RTC1'],['/O2']]:
        subprocess.run(['cl','/nologo','/MT','/EHa','/GS','/W4','/I'+str(gs),*opts,'test.cpp'],check=True,cwd=tmp)
        subprocess.run([str(Path(tmp,'test.exe'))],cwd=tmp,check=True,timeout=20)

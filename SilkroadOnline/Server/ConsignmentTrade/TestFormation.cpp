// Compile with TestFormation.ps1. The included manager block is extracted from production.
#include <windows.h>
#include <set>
#include <assert.h>
#include <stdio.h>
#include "ConsignmentTrade.h"
#include "ConsignmentFormation.h"
struct GOBJ_PLACE { DWORD dw00,dw04;WORD wRegionID;float x,y,z; };
struct GOBJ_MOVE_INFO {int byType,wRegionID,x,y,z;};
enum {GOBJ_MOVE_BY_DEST=1};
struct CMsg {void WriteBytes(const void*,int){}};
CMsg* GameMsg_Alloc(int){static CMsg msg;return &msg;}
void MoveInfo_Write(GOBJ_MOVE_INFO*,CMsg*,int){}
void LogPrintf(int,const char*,...){}
struct CGObjChar {
    DWORD id,ref;unsigned char role;int state;bool ai;
    GOBJ_PLACE pos;
    GOBJ_MOVE_INFO m_Move;
    DWORD GetGameID(){return id;}
    DWORD GetRefObjID(){return ref;}
    bool IsMonster(){return true;}
    bool IsMoving(){return false;}
    bool IsCasting(){return false;}
    bool IsDeadOrGone(){return state!=1;}
    int GetLifeState(){return state;}
    void ActivateAI(int a){ai=a!=0;}
    void Despawn(){state=3;}
    GOBJ_PLACE& GetPlace(){return pos;}
    bool StartMove(GOBJ_MOVE_INFO* p){
        assert(p->wRegionID==24744);
        m_Move=*p;pos.x=(float)p->x;pos.z=(float)p->z;return true;
    }
};
struct CGObj {static void SendToRegion(CGObjChar*,CMsg*){}};
struct CGObjPC {
    struct Job {bool m_pTrijob;int GetJobType(){return 2;}} m_Trijob;
    int GetJobState(){return 2;}
    DWORD GetCharID(){return 7;}
};
static CGObjChar pool[128];
static DWORD used=0;
struct CGame { static CGObjChar* FindObjectByID(DWORD id){return id<=used ? &pool[id] : NULL;} };
namespace Consignment { unsigned char Marker(CGObjChar*); }
struct CGameWorldMgr {
    static void* SpawnMonsterAt(const char* name,GOBJ_PLACE* p,int,WORD*,float){
        assert(used<127 && p->wRegionID==24744);
        CGObjChar& o=pool[++used];
        o.id=used;o.pos=*p;o.ref=strstr(name,"THIEF") ? 2271 : 7634;
        o.state=1;o.ai=true;
        o.role=Consignment::Marker(&o);assert(o.role!=0);
        return &o;
    }
};
namespace Consignment {
int sent=0,action=0,credit=0;
bool Post(int op,int,int,CGObjPC*,int,__int64=0,int=0,const std::set<DWORD>* roster=NULL,DWORD killer=0)
{
    ++sent;action=op;credit=killer;
    if (killer) assert(roster && roster->count(killer));
    return true;
}
#include "ct-group-test.inc"
void Init(Convoy& c,int side){
    c.Clear(true);c.round=1;c.job=side;c.step=0;c.last=5;
    int zs[]={600,950,1300,1650,1895,45};
    for(int k=0;k<6;k++){
        GOBJ_PLACE& p=c.path[k];
        p.wRegionID=k==5 ? 25000 : 24744;
        p.x=side==2 ? 1010.0f : 960.0f;p.z=(float)zs[k];p.y=0;
    }
}
}
int main(){
    using namespace Consignment;
    for(int side=2;side<=3;side++){
        Convoy& c=carts[side-2];Init(c,side);c.Advance();
        for(int n=0;n<MemberCount;n++){
            CGObjChar* obj=c.Object(n);
            assert(obj && obj->ai==(n>=5));
            int role=n==0 ? LeaderMarker : (n<5 ? PackMarker : GuardMarker);
            assert(obj->role==role && Marker(obj)==role);
            assert(AnimalModel(role)==(n==0 ? LeaderModel : (n<5 ? Ox : 0)));
            for(int rarity=0;rarity<16;++rarity){
                unsigned char wire=(unsigned char)((role<<4)|rarity);
                assert((wire>>4)==role && (wire&15)==rarity);
            }
            for(int k=0;k<n;k++) assert(obj->pos.z!=c.Object(k)->pos.z);
        }
    }
    assert(used==14 && sent==0);
    assert(!MemberRole(-1) && !MemberRole(MemberCount) && !AnimalModel(0));
    assert(LeaderModel==Behemoth || LeaderModel==Rhino || LeaderModel==WhiteElephant);
    CGObjPC pc;pc.m_Trijob.m_pTrijob=true;
    Convoy& h=carts[1];
    assert(Hit(&pc,h.Object(0),true));
    Died(h.Object(5));
    h.Object(1)->state=3;h.Advance();
    assert(!h.busy && used==15 && h.members[0].lost && h.members[5].lost);
    h.Clear(false);h.Advance();assert(!h.Object(0) && !h.Object(5));
    for(int j=0;j<2;++j){
        Convoy& c=carts[j];
        for(int k=1;k<=5;k++){
            c.Advance();if(!c.busy)c.Advance();
            assert(c.busy && action==(k==5?Arrive:Waypoint));
            int previous=sent;c.Advance();assert(sent==previous);
            c.step=k;c.busy=false;
        }
        c.Clear(true);
    }
    assert(sent==10);
    Init(h,3);h.Advance();
    for(int n=0;n<5;n++)assert(Hit(&pc,h.Object(n),true));
    h.Advance();assert(action==Destroyed && sent==11 && credit==7);
    h.Clear(true);assert(!Marker(NULL));
    assert(!Gate(24744,25000,960,1300,960,45));
    puts("PASS: 14 members, roles, spacing, loss, restore, pause/resume, both gates, duplicate suppression, raid");
    return 0;
}

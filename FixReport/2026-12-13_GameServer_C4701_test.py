r"""Run from the repository after toolchain\env.cmd. Tests use actual C++03 source excerpts."""
from pathlib import Path
import tempfile
import subprocess

root = Path(__file__).resolve().parents[1]
gs = root / 'SilkroadOnline/Server/SR_GameServer'
nav = root / 'JMX_Library/NavMesh_new'


def section(path, start, end, after=''):
    src = path.read_text(encoding='latin1')
    i = src.index(start, src.index(after))
    return src[i:src.index(end, i)]


def function(path, name):
    return section(path, name, '\n}') + '\n}\n'


storage = gs / 'AsyncQuery_Storage.cpp'
dungeon = nav / 'RTNavMeshDungeon.cpp'
obj = nav / 'RTNavMeshObj.cpp'
parts = {
    'tele': section(gs/'AsyncJobMgr.cpp', 'WORD wRegion = 0;', 'pOwner->SetTeleportState', 'case AJ_STATE_TELEPORT:'),
    'result': section(storage, 'BOOL bResult', '\n', 'BOOL AQ_StorageUpdater::Init('),
    'batch': section(storage, 'STORAGE_UPDATE::SubVector& vecSub', '\n        }\n        break;', 'BOOL AQ_StorageUpdater::Init('),
    'ai': function(gs/'AITactics_ExtRoutine.cpp', 'bool AI::CTactics::IsInHomeRadius(').replace('AI::CTactics::', ''),
    'time': function(gs/'GObjPC_QuestManager.cpp', 'BOOL QuestMgr_UpdateTimeLimit('),
    'region': section(gs/'Quest/QuestScriptUtil.h', 'bool sameRegion = true;', 'if (!bDataFirst)'),
    'save': section(dungeon, 'const Vector3 vSaved =', 'DWORD dwResult ='),
    'gate': section(dungeon, 'if ((dwResult & 1) && (rm.m_dwFlags & 1))', '\n', 'const Vector3 vSaved ='),
    'dir': section(dungeon, 'Vector3 vDir;', 'Vector3 vUp;', 'const Vector3 vSaved ='),
    'math': function(nav.parent/'EngineCommon/EngineMath.cpp', 'int Line2D_Intersect('),
    'best': section(obj, 'SNavBuildRecord3C* pBest = NULL;', 'CRTNavCellTri* pCell0 = pBest', 'CRTNavMeshObj::FindEdgeCross('),
    'cross': section(obj, 'Line2D line;', 'pCtx->pHitEdge = pEdge;', 'CRTNavMeshObj::MoveAcrossCells('),
}

code = r"""
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <vector>
int checks;
void check(bool ok, int line) {
    ++checks;
    if (!ok) { printf("failed line %d\n",line); exit(1); }
}
#define CHECK(x) check(!!(x),__LINE__)
#define GObj_Cast(x) (x)
struct Vector3 {float x,y,z;};
Vector3 target = {2,3,4};
enum { AJ_TARGET_TOWN, AJ_TARGET_RECORD_48, AJ_TARGET_RETURN_A, AJ_TARGET_RETURN_B,
       AJ_TARGET_HOME, AJ_TARGET_POINT, AJ_TARGET_SLOT183, AJ_TARGET_RECORD_2C };
struct AJ_TELEPORT_POINT { WORD wRegionID; Vector3 vPos; DWORD dwWorldRegion; };
struct AJ_POINT_RECORD {
    void Get48(Vector3*v,WORD*r,WORD*w) const {*v=target; *r=7; *w=8;}
    void Get2C(Vector3*v,WORD*r,WORD*w) const {Get48(v,r,w);}
};
int eventCode;
void BSAssertFail(){eventCode=-1;}
struct Owner {
    struct {WORD m_wRegionID; Vector3 m_vPos;} m_WorldContext;
    bool valid;
    void ReturnToTown(int){eventCode=2;}
    void LeaveWorldReq(){eventCode=3;}
    bool GetReturnPointA(WORD*r,Vector3*v,WORD*w){if(valid) AJ_POINT_RECORD().Get48(v,r,w); return valid;}
    bool GetReturnPointB(WORD*r,Vector3*v,WORD*w){return GetReturnPointA(r,v,w);}
    void MoveTo(DWORD*w,WORD r,float x,float y,float z,int mode){
        CHECK(r==7 && x==2 && y==3 && z==4 && mode==2);
        eventCode=(int)*w;
    }
};
int tele(int m_nTarget, const void* m_pTarget, bool valid=true) {
    eventCode=0;
    Owner owner={{7,target},valid}; Owner*pOwner=&owner;
    DWORD dwWorldRegion=55;
    @tele@
    return 0;
}
struct STORAGE_UPDATE { typedef std::vector<int> SubVector; SubVector m_vecSub; int m_byOperation; };
struct Item {__int64 GetID64(){return 77;}};
int calls, direction;
BOOL BuildMoveBetweenStorages(int*v,int a,int b,__int64 id) {
    ++calls; direction=a-b; CHECK(id==77); return *v;
}
BOOL batch(STORAGE_UPDATE* pUpdate){
    calls=0;
    STORAGE_UPDATE& m_Update=*pUpdate;
    Item item; Item*pItem=&item;
    int pInventory=2,pLinked=1;
    @result@
    @batch@
    return bResult;
}
namespace ai {
struct GOBJ_PLACE {Vector3 pos; WORD wRegionID;};
struct Ref {int Radius,dw84; BYTE b80;} ref={5,1,0},*m_pRef=&ref;
struct Nest {GOBJ_PLACE m_Place; Ref*m_pRef;} nest={{{10,0,0},1},&ref},*m_pNest;
struct Mob {int kind; bool IsSiegeObjectType1(){return kind==1;} bool IsSiegeObjectType4(){return kind==4;}} mob,*m_pOwner=&mob;
float m_fHomeRadius=3;
GOBJ_PLACE m_HomePlace={{0,0,0},1};
namespace RegionID {
void GetOffsetXZ(Vector3*v,const Vector3*a,const Vector3*b,const WORD*,const WORD*){
    v->x=a->x-b->x; v->y=a->y-b->y; v->z=a->z-b->z;
}}
@ai@
void run(){
    GOBJ_PLACE p={{3,0,0},1};
    CHECK(!IsInHomeRadius(&p));
    ref.dw84=0; CHECK(IsInHomeRadius(&p));
    m_pNest=&nest; CHECK(!IsInHomeRadius(&p));
    ref.b80=1; CHECK(IsInHomeRadius(&p));
    ref.b80=0; p.pos.x=10; CHECK(IsInHomeRadius(&p));
    mob.kind=1; CHECK(!IsInHomeRadius(&p));
    mob.kind=4; CHECK(!IsInHomeRadius(&p));
    ref.b80=2; CHECK(IsInHomeRadius(&p));
}}
struct CGObjPC_QuestManager {};
struct sQuestManagerData {DWORD m_dwTimeLimit;} data;
int sends;
sQuestManagerData* QuestMgr_FindQuestData(CGObjPC_QuestManager*,DWORD id){return id?&data:NULL;}
bool IsActiveQuestStatus(CGObjPC_QuestManager*,DWORD id){return id==1;}
BOOL QuestStatusEax(sQuestManagerData*){return 9;}
BOOL SendQuestUpdate(CGObjPC_QuestManager*,sQuestManagerData*,int a,int b){CHECK(a==2 && b==4); ++sends;return 17;}
@time@
struct GOBJ_PLACE {DWORD dw00,dw04; WORD wRegionID,w0A;float x,y,z;};
struct GOBJ_POSITION {WORD wGameWorldID;};
struct Player {WORD world,region; GOBJ_POSITION* GetWorldID(GOBJ_POSITION*p){p->wGameWorldID=world;return p;}};
struct Quest {void GetObjPlace(Player*p,GOBJ_PLACE*out){++calls; out->wRegionID=p->region;}};
bool accept(bool bSameRegion, WORD region, WORD world){
    Player a={1,7},b={world,region},*pLeader=&a,*pMember=&b;
    Quest q,*pQuest=&q; calls=0;
    for(int i=0;i<1;++i){
        @region@
        return true;
    }
    return false;
}
bool move(DWORD initial,DWORD finalFlag,DWORD dwResult){
    struct Flags {DWORD m_dwFlags;} rm={initial};
    struct Pos {Vector3 pos;} dest={target},*pNew=&dest;
    Vector3 cur={1,1,1},*pCur=&cur;
    @save@
    dest.pos=cur; rm.m_dwFlags=finalFlag;
    @gate@
    {
        @dir@
        CHECK(vDir.x==1 && vDir.y==2 && vDir.z==3);
        return true;
    }
    return false;
}
struct Point2D {float x,z;};
struct Line2D {Point2D p0,p1;};
@math@
struct SNavBuildRecord3C {int byKind; Line2D line; Line2D*GetLine(){return &line;}};
struct SNavObjGridEdge {SNavBuildRecord3C* pEdge;};
struct Grid {int nWidth,nHeight; std::vector<std::vector<SNavObjGridEdge> > vecCell;} m_Grid;
Point2D hit,from={0,0},to={10,0};
SNavBuildRecord3C* best(){
    int nMinZ=0,nMinX=0,nMaxZ=0,nMaxX=0;
    Point2D *pFrom=&from,*pTo=&to;
    SNavBuildRecord3C* pCell=NULL;
    @best@
    hit=ptBest; return pBest;
}
struct Cell {
    SNavBuildRecord3C* sides[3];
    SNavBuildRecord3C* GetSideValue(int i){return sides[i];}
    Cell* cross(SNavBuildRecord3C*pSkip){
        Cell*pCell=this;
        Point2D *pFrom=&from,*pTo=&to;
        @cross@
        hit=ptCross; return NULL;
    }
};
int main(){
    AJ_POINT_RECORD rec;
    AJ_TELEPORT_POINT point={7,target,66};
    tele(AJ_TARGET_HOME,NULL); CHECK(eventCode==55);
    tele(AJ_TARGET_POINT,&point); CHECK(eventCode==66);
    point.wRegionID=0; tele(AJ_TARGET_POINT,&point); CHECK(!eventCode);
    tele(AJ_TARGET_SLOT183,NULL); CHECK(eventCode==3);
    tele(AJ_TARGET_TOWN,NULL); CHECK(eventCode==2);
    for(int k=AJ_TARGET_RECORD_48;k<=AJ_TARGET_RECORD_2C;++k){
        if(k==AJ_TARGET_HOME || k==AJ_TARGET_SLOT183 || k==AJ_TARGET_POINT) continue;
        tele(k,NULL,false); CHECK(!eventCode);
        tele(k,&rec); CHECK(eventCode==MAKELONG(8,1));
    }
    for(int op=39;op<=40;++op){
        STORAGE_UPDATE u; u.m_byOperation=op;
        CHECK(!batch(&u) && !calls);
        u.m_vecSub.assign(3,1);
        CHECK(batch(&u) && calls==3 && direction==(op==39?1:-1));
        u.m_vecSub[1]=0; CHECK(!batch(&u) && calls==2);
    }
    ai::run();
    CGObjPC_QuestManager mgr;
    CHECK(!QuestMgr_UpdateTimeLimit(0,2,&mgr,1,1));
    CHECK(QuestMgr_UpdateTimeLimit(2,2,&mgr,1,0)==9 && !data.m_dwTimeLimit);
    CHECK(QuestMgr_UpdateTimeLimit(2,2,&mgr,(DWORD)-1,1)==9 && data.m_dwTimeLimit==(DWORD)-1);
    for(int h=0;h<=768;++h){
        int bits=(h%24)<<15;
        CHECK(QuestMgr_UpdateTimeLimit(1,66,&mgr,h,1)==bits);
        CHECK(data.m_dwTimeLimit==DWORD((2<<20)|bits|(((h/24)&31)<<10)));
    }
    CHECK(!sends && QuestMgr_UpdateTimeLimit(1,0,&mgr,25,0)==17 && sends==1);
    CHECK(accept(false,9,1) && !calls);
    CHECK(!accept(false,7,2) && !calls);
    CHECK(accept(true,7,1) && calls==2);
    CHECK(accept(true,0x8007,1) && calls==2);
    CHECK(!accept(true,9,1) && calls==2);
    CHECK(!accept(true,7,2) && calls==2);
    CHECK(move(0,1,1) && move(1,1,1) && !move(1,0,1) && !move(1,1,0));
    SNavBuildRecord3C a={0,{{2,-1},{2,1}}},b={0,{{8,-1},{8,1}}},c=b;
    Cell cell={{&a,&b,&c}};
    m_Grid.nWidth=m_Grid.nHeight=1; m_Grid.vecCell.resize(1);
    CHECK(!best());
    for(int i=0;i<3;++i){
        SNavObjGridEdge edge={cell.sides[i]};
        m_Grid.vecCell[0].push_back(edge);
    }
    CHECK(best()==&b && fabs(hit.x-8)<0.00001 && hit.z==0);
    b.byKind=c.byKind=16;
    CHECK(best()==&a && fabs(hit.x-2)<0.00001);
    CHECK(!cell.cross(NULL) && fabs(hit.x-2)<0.00001);
    CHECK(!cell.cross(&a) && fabs(hit.x-8)<0.00001);
    to.x=1; CHECK(!best() && cell.cross(NULL)==&cell);
    printf("%d checks passed\n",checks);
    return 0;
}
"""
for name, snippet in parts.items():
    token = '@' + name + '@'
    assert code.count(token) == 1
    code = code.replace(token, snippet)
with tempfile.TemporaryDirectory(dir=root/'build') as tmp:
    Path(tmp, 'test.cpp').write_bytes(code.encode('latin1'))
    for label, flags in [('strict', ['/Od', '/RTC1']), ('optimized', ['/O2'])]:
        print(label, flush=True)
        subprocess.run(['cl', '/nologo', '/MT', '/EHa', '/GS', '/W4', '/we4701',
                        '/we4172', '/we4700', '/we4715', '/we4789', '/DNDEBUG',
                        '/D_SECURE_SCL_THROWS=1', '/D_CRT_SECURE_CPP_OVERLOAD_STANDARD_NAMES=1',
                        *flags, 'test.cpp', '/Fe'+label+'.exe'], cwd=tmp, check=True)
        subprocess.run([str(Path(tmp, label+'.exe'))], cwd=tmp, check=True, timeout=20)

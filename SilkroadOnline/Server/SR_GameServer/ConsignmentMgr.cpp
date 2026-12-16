#include "SR_GameServer/ConsignmentFormation.h"
#include "SR_GameServer/ConsignmentMgr.h"
#include "SR_GameServer/TitleAchievementManager.h"
#include "SR_GameServer/AsyncQuery_LogWriter.h"
#include "BSLib/DB/Database.h"
#include "BSNet/Msg.h"
#include "ServerCommon/InstanceRecords.h"
#include "ServerCommon/ShardDB.h"
#include "SR_GameServer/AsyncQuery_CharDataLoader.h"
#include "SR_GameServer/GameExtern.h"
#include "SR_GameServer/GameServerExtern.h"
#include "SR_GameServer/GObjChar.h"
#include "SR_GameServer/Game.h"
#include "SR_GameServer/GObjPC.h"
#include "SR_GameServer/GItem.h"
#include "SR_GameServer/InstanceItem.h"
#include "SR_GameServer/GObjRelationMgr.h"
#include "SR_GameServer/EventArg.h"
#include "ServerFramework/ServerDataExtern.h"
#include <list>
#include <set>
#include <vector>
#include <strsafe.h>

namespace Consignment {
struct Row { int n[8]; };
typedef std::vector<Row> Rows;
static int current=0;
static bool polling=false;
static bool controlling=false;
static DWORD pollTime=0;
static std::set<int> paying;

static void ReplyTo(CGObjPC* pc,BYTE code)
{
    if (!pc) return;
    CMsg* m=pc->AllocMsgForPeer(Reply);
    if (!m) return;
    m->WriteBytes(&code,1);
    pc->SendMsgToPeer(m);
}

class AQ_Consignment : public AQ_Base
{
    AQ_JOB_PARTS(AQ_Consignment)
public:
    int op,id,side,arg,qty;
    DWORD actor,game;
    __int64 item;
    bool attempted,done;
    Rows rows;
    std::string query;
    virtual void ReleaseId()
    {
        rows.clear();
        query.clear();
        COverlapJob::ReleaseId();
    }
    CGObjPC* Player()
    {
        CGObjPC* pc=game ? CGame::FindPCByCharID(actor) : NULL;
        return pc && pc->GetGameID()==game ? pc : NULL;
    }
    virtual void OnPost()
    {
        CGObjPC* pc=Player();
        if (pc && (op==Deposit || op==Reserve || op==Paid)) pc->SetAsyncQueryPending(1);
    }
    virtual void OnUnpost()
    {
        CGObjPC* pc=Player();
        if (pc && (op==Deposit || op==Reserve || op==Paid)) pc->SetAsyncQueryPending(0);
    }
    virtual bool Execute()
    {
        if (attempted || !g_pShardDB) return false;
        attempted=true;
        SQLHSTMT stmt=CDatabase::AllocStmt(g_pShardDB->GetSession(),0);
        if (!stmt) return false;
        SQLRETURN rc=SQLExecDirect(stmt,(SQLCHAR*)query.c_str(),SQL_NTS);
        while (SQL_SUCCEEDED(rc))
        {
            rc=SQLFetch(stmt);
            if (!SQL_SUCCEEDED(rc)) break;
            Row r;
            for (int i=0;i<8;++i)
            {
                SQLINTEGER len=0;
                rc=SQLGetData(stmt,i+1,SQL_C_SLONG,&r.n[i],sizeof(int),&len);
                if (!SQL_SUCCEEDED(rc) || len==SQL_NULL_DATA) { rc=SQL_ERROR; break; }
            }
            if (SQL_SUCCEEDED(rc)) rows.push_back(r);
        }
        bool ok=rc==SQL_NO_DATA && !rows.empty() && SQLMoreResults(stmt)==SQL_NO_DATA;
        SQLFreeHandle(SQL_HANDLE_STMT,stmt);
        return ok;
    }
    virtual bool OnComplete();
    virtual bool OnFail();
};
AQ_JOB_POOL(AQ_Consignment);

static bool Post(int op,int id,int side,CGObjPC* pc,int arg=0,__int64 item=0,int qty=0,
                 const std::set<DWORD>* roster=NULL,DWORD actor=0)
{
    AQ_Consignment* q=AQ_Consignment::Alloc();
    if (!q) return false;
    q->InitOwner();
    q->op=op; q->id=id; q->side=side; q->arg=arg; q->qty=qty; q->item=item;
    q->actor=pc ? pc->GetCharID() : actor;
    q->game=pc ? pc->GetGameID() : 0;
    q->attempted=q->done=false;
    char buf[256];
    StringCchPrintfA(buf,256,"EXEC CT.Run %d,%d,%d,%u,%d,%I64d,%d",op,id,side,q->actor,arg,item,qty);
    q->query=buf;
    if (roster)
    {
        q->query+=",'<r>";
        for (std::set<DWORD>::const_iterator it=roster->begin();it!=roster->end();++it)
        {
            StringCchPrintfA(buf,256,"<p id=\"%u\"/>",*it);
            q->query+=buf;
        }
        q->query+="</r>'";
    }
    if (op==Paid && pc)
    {
        // Save the authoritative PC fields and the delivery marker in the same SQL transaction.
        std::list<std::string> saves;
        pc->CGObjChar::BackupDB((int)&saves,0x80,pc->GetGameID());
        pc->m_Trijob.CollectUpdateQueries(&saves);
        std::string batch="SET XACT_ABORT ON; SET NOCOUNT ON; BEGIN TRY BEGIN TRAN; ";
        for (std::list<std::string>::iterator it=saves.begin();it!=saves.end();++it)
        {
            batch+=*it;
            batch+="\n;IF @@ROWCOUNT<>1 THROW 51020,'CT character update failed',1; ";
        }
        StringCchPrintfA(buf,256,"UPDATE CT.Payout SET Applied=GETUTCDATE() WHERE ID=%d AND CharID=%u AND Reserved IS NOT NULL AND Applied IS NULL; ",id,q->actor);
        batch+=buf;
        batch+="IF @@ROWCOUNT<>1 THROW 51021,'CT invalid reservation',1; COMMIT; END TRY BEGIN CATCH IF @@TRANCOUNT>0 ROLLBACK; THROW; END CATCH; ";
        StringCchPrintfA(buf,256,"SELECT 1,CASE WHEN Side=Job THEN 1 ELSE 0 END,0,0,0,0,0,0 FROM CT.Payout WHERE ID=%d AND CharID=%u;",id,q->actor);
        batch+=buf;
        q->query.swap(batch);
    }
    if (GameDBJob_Post(q,1)) return true;
    if (pc && (op==Deposit || op==Reserve || op==Paid)) pc->SetAsyncQueryPending(0);
    return false;
}

// During SpawnMonsterAt the engine can serialize a spawn before returning its UID.
// The game task runs creation synchronously. Capture only the expected job mob.
static unsigned char MemberRole(int index)
{
    if (index<0 || index>=MemberCount) return 0;
    return index==0 ? LeaderMarker : (index<PackCount ? PackMarker : GuardMarker);
}
static DWORD spawningRef=0;
static BYTE spawningRole=0;

struct Member
{
    DWORD uid;
    bool lost;
    Member() : uid(0),lost(false) {}
};

struct Convoy
{
    Member members[MemberCount];
    DWORD killer;
    int round,job,step,last;
    bool busy;
    GOBJ_PLACE path[32];
    std::set<DWORD> attackers;
    Convoy() : killer(0),round(0),job(0),step(0),last(0),busy(false) {}
    DWORD Ref() const { return job==2 ? 2271u : 7634u; }
    CGObjChar* Object(int n)
    {
        DWORD uid=members[n].uid;
        CGObjChar* obj=uid ? CGame::FindObjectByID(uid) : NULL;
        return obj && obj->IsMonster() && obj->GetRefObjID()==Ref() ? obj : NULL;
    }
    int Index(CGObjChar* obj)
    {
        if (obj && obj->GetGameID())
            for (int n=0;n<MemberCount;++n)
                if (members[n].uid==obj->GetGameID() && Object(n)==obj) return n;
        return -1;
    }
    void Clear(bool reset)
    {
        for (int n=0;n<MemberCount;++n)
        {
            CGObjChar* obj=Object(n);
            members[n].uid=0;
            if (obj && !obj->IsDeadOrGone()) obj->Despawn();
            if (reset) members[n].lost=false;
        }
        if (reset)
        {
            round=0;
            attackers.clear();
            busy=false;
            killer=0;
        }
    }
    bool Target(int n,int point,GOBJ_PLACE& to)
    {
        to=path[point];
        to.dw00=to.dw04=0;
        int a=point ? point-1 : 0,b=a+1;
        const GOBJ_PLACE& from=path[a];
        const GOBJ_PLACE& end=path[b];
        int rx=(end.wRegionID&255)-(from.wRegionID&255);
        int rz=(end.wRegionID>>8)-(from.wRegionID>>8);
        return Position(to.x,to.z,end.x-from.x+1920*rx,end.z-from.z+1920*rz,n,to.x,to.z);
    }
    CGObjChar* Spawn(int n)
    {
        GOBJ_PLACE start;
        if (!Target(n,step,start)) return NULL;
        WORD world[2]={1,1};
        spawningRef=Ref();
        spawningRole=MemberRole(n);
        CGObjChar* obj=(CGObjChar*)CGameWorldMgr::SpawnMonsterAt(job==2 ? "MOB_THIEF_NPC_0050" :
            "MOB_HUNTER_NPC_0050",&start,0,world,0.0f);
        spawningRef=0;
        spawningRole=0;
        if (!obj) return NULL;
        members[n].uid=obj->GetGameID();
        if (n<PackCount) obj->ActivateAI(0);
        LogPrintf(0x1000000,"CT spawn round=%d job=%d member=%d uid=%u",round,job,n,members[n].uid);
        return obj;
    }
    void Move(CGObjChar* obj,const GOBJ_PLACE& to)
    {
        if (obj->IsMoving() && obj->m_Move.byType==GOBJ_MOVE_BY_DEST &&
            obj->m_Move.wRegionID==to.wRegionID && obj->m_Move.x==(int)to.x &&
            obj->m_Move.z==(int)to.z) return;
        GOBJ_MOVE_INFO move;
        memset(&move,0,sizeof(move));
        move.byType=GOBJ_MOVE_BY_DEST;
        move.wRegionID=to.wRegionID;
        move.x=(int)to.x; move.y=(int)to.y; move.z=(int)to.z;
        if (!obj->StartMove(&move)) return;
        CMsg* msg=GameMsg_Alloc(0xB021);
        if (!msg) return;
        DWORD uid=obj->GetGameID();
        msg->WriteBytes(&uid,4);
        MoveInfo_Write(&obj->m_Move,msg,FALSE);
        BYTE source=0;
        msg->WriteBytes(&source,1);
        CGObj::SendToRegion(obj,msg);
    }
    void Advance()
    {
        if (busy || step>=last) return;
        bool gate=step+1==last && Gate(path[step].wRegionID,path[last].wRegionID,
            path[step].x,path[step].z,path[last].x,path[last].z);
        // Never order a monster into a non-battlefield. Require the actual formation
        // at the last exterior checkpoint before acknowledging the town.
        bool reached=true;
        int living=0;
        CGObjChar* group[MemberCount]={0};
        for (int n=0;n<MemberCount;++n)
        {
            Member& m=members[n];
            if (m.lost) continue;
            CGObjChar* obj=Object(n);
            if (obj && obj->GetLifeState()==2)
            {
                m.lost=true;
                m.uid=0;
                if (n<PackCount) killer=0;
                continue;
            }
            if (n<PackCount) ++living;
            if (!obj || obj->IsDeadOrGone())
            {
                // A removed entity (state 3) is not a combat kill.
                if (m.uid) LogPrintf(0x1000000,"CT restore round=%d side=%d member=%d step=%d",round,job,n,step);
                m.uid=0;
                obj=Spawn(n);
                if (!obj)
                {
                    LogPrintf(0x2000000,"CT spawn retry round=%d side=%d member=%d",round,job,n);
                    if (n<PackCount) return;
                }
            }
            group[n]=obj;
        }
        if (!living)
        {
            if (!killer) attackers.clear();
            busy=Post(Destroyed,round,job,NULL,0,0,0,&attackers,killer);
            return;
        }
        for (int n=0;n<MemberCount;++n)
        {
            CGObjChar* obj=group[n];
            if (!obj) continue;
            GOBJ_PLACE to;
            if (!Target(n,gate ? step : step+1,to)) return;
            const GOBJ_PLACE& at=obj->GetPlace();
            if (Near(at.wRegionID,at.x,at.z,to.wRegionID,to.x,to.z)) continue;
            if (n<PackCount) reached=false;
            if (n>=PackCount && obj->IsCasting()) continue;
            Move(obj,to);
        }
        if (reached)
        {
            if (step+1==last)
                LogPrintf(0x1000000,"CT arrival round=%d job=%d surviving=%d gate=%d",round,job,living,(int)gate);
            busy=Post(step+1==last ? Arrive : Waypoint,round,job,NULL,step+1);
        }
    }
};
static Convoy carts[2];

unsigned char Marker(CGObjChar* obj)
{
    if (!obj) return 0;
    for (int i=0;i<2;++i)
    {
        int n=carts[i].Index(obj);
        if (n>=0) return MemberRole(n);
    }
    return spawningRef && obj->GetRefObjID()==spawningRef ? spawningRole : 0;
}

bool IsConvoy(CGObjChar* obj)
{
    return Marker(obj)!=0;
}

// A combat death can precede the next database poll by several frames.
void Died(CGObjChar* obj)
{
    for (int i=0;i<2;++i)
    {
        Convoy& c=carts[i];
        int n=c.Index(obj);
        if (n<0) continue;
        c.members[n].lost=true;
        c.members[n].uid=0;
        if (n<PackCount) c.killer=0;
        return;
    }
}

bool Hit(CGObjPC* pc,CGObjChar* target,bool killed)
{
    for (int i=0;i<2;++i)
    {
        Convoy& c=carts[i];
        int n=c.Index(target);
        if (n<0) continue;
        bool rival=pc->GetJobState()==5-c.job && pc->m_Trijob.m_pTrijob &&
                   pc->m_Trijob.GetJobType()==5-c.job;
        if (rival && n<PackCount) c.attackers.insert(pc->GetCharID());
        if (killed)
        {
            c.members[n].lost=true;
            c.members[n].uid=0;
            if (n<PackCount) c.killer=rival ? pc->GetCharID() : 0;
        }
        return true;
    }
    return false;
}

static void Reconcile(const Rows& list)
{
    if (list[0].n[0]!=0) return;
    current=list[0].n[1];
    int phase=list[0].n[2];
    for (int i=0;i<2;++i)
    {
        Convoy& c=carts[i];
        if (c.round!=current) c.Clear(true);
        if (phase!=1) { c.Clear(phase!=2); continue; }
        int count=0;
        for (size_t k=1;k<list.size();++k)
        {
            const int* n=list[k].n;
            if (n[0]!=1 || n[1]!=i+2) continue;
            if (n[3]!=count || count>=32) { count=0; break; }
            c.round=current; c.job=i+2; c.step=n[2];
            GOBJ_PLACE& p=c.path[count++];
            p.dw00=p.dw04=0;
            p.wRegionID=(WORD)n[4]; p.x=(float)n[5]; p.y=(float)n[6]; p.z=(float)n[7];
        }
        if (count<2 || c.step<0 || c.step>=count-1) { c.Clear(true); continue; }
        c.last=count-1;
        c.Advance();
    }
    for (size_t k=1;k<list.size();++k)
    {
        const int* n=list[k].n;
        if (n[0]!=2 || paying.count(n[1])) continue;
        CGObjPC* pc=CGame::FindPCByCharID(n[2]);
        if (!pc || pc->m_nLockCount || pc->m_dwTradeID || pc->IsDeadOrGone() ||
            !pc->m_Trijob.m_pTrijob || pc->m_Trijob.GetJobType()!=n[3]) continue;
        if (Post(Reserve,n[1],n[3],pc)) paying.insert(n[1]);
    }
}

bool Control(CGObjPC* pc,BYTE action)
{
    if (controlling || action<Start || action>End) return false;
    controlling=Post(action,current,0,pc);
    return controlling;
}

void Tick()
{
    DWORD now=GetTickCount();
    if (polling || controlling || now-pollTime<1900 || !g_pShardDB) return;
    pollTime=now;
    polling=Post(0,0,0,NULL);
}

bool AQ_Consignment::OnComplete()
{
    if (done) return true;
    done=true;
    CGObjPC* pc=Player();
    int rc=rows[0].n[0];
    if (!op)
    {
        polling=false;
        if (!controlling) Reconcile(rows);
    }
    else if (op<=End)
    {
        controlling=false;
        pollTime=0;
        if (rc==1 && op!=Start)
            for (int i=0;i<2;++i) carts[i].Clear(op==End);
        ReplyTo(pc,(BYTE)(rc==1 ? op+3 : 8));
    }
    else if (op==Deposit)
    {
        OnUnpost();
        if (pc && rc==1)
        {
            CGItem* box=pc->m_Inventory.GetItem(arg);
            if (!box || !box->GetRecord() || box->GetRecord()->ID64!=item || box->GetStockCount()!=qty)
            {
                pc->Disconnect(4);
                return true;
            }
            pc->m_Inventory.RemoveItem((BYTE)arg);
            STORAGE_UPDATE u;
            u.m_byOperation=0x0F;
            u.m_bySrcSlot=(BYTE)arg;
            u.m_by08=0;
            u.m_dwOwnerID=game;
            pc->SendStorageUpdate(game,&u);
        }
        ReplyTo(pc,(BYTE)rc);
    }
    else if (op<=Destroyed)
    {
        Convoy& c=carts[side-2];
        if (c.round==id)
        {
            c.busy=false;
            if (rc==1 && op!=Waypoint) c.Clear(true);
        }
    }
    else if (op==Reserve)
    {
        OnUnpost();
        paying.erase(id);
        if (rc!=1) return true;
        if (!pc || !pc->m_Trijob.m_pTrijob || pc->m_Trijob.GetJobType()!=side)
        {
            Post(10,id,side,NULL,0,0,0,NULL,actor);
            LogPrintf(0x2000000,"CT pending reservation ID=%d actor=%u",id,actor);
            return true;
        }
        int gold=rows[0].n[1],xp=rows[0].n[2];
        if (gold) pc->OffsetGold((__int64)gold,0x19,1,0);
        if (xp && pc->m_Trijob.AddExp(xp))
        {
            CMsg* m=pc->AllocMsgForPeer(0x30E6);
            if (m)
            {
                BYTE job=(BYTE)side,level=TrijobBlock_GetLevel(&pc->m_Trijob);
                DWORD exp=TrijobBlock_GetExp(&pc->m_Trijob);
                m->WriteBytes(&job,1); m->WriteBytes(&level,1); m->WriteBytes(&exp,4);
                pc->SendMsgToPeer(m);
            }
        }
        if (!Post(Paid,id,side,pc))
            LogPrintf(0x2000000,"CT backup pending ID=%d actor=%u",id,actor);
    }
    else if (op==Paid)
    {
        OnUnpost();
        if (pc && rows[0].n[1]==1) Titles::Post(pc,TitleAchievementCommon::Investment);
        ReplyTo(pc,7);
    }
    return true;
}

bool AQ_Consignment::OnFail()
{
    if (done) return true;
    done=true;
    LogPrintf(0x2000000,"CT SQL failure op=%d id=%d actor=%u",op,id,actor);
    if (!op) polling=false;
    else if (op<=End) controlling=false;
    else if (op>=Waypoint && op<=Destroyed && carts[side-2].round==id) carts[side-2].busy=false;
    if (op==Reserve) paying.erase(id);
    OnUnpost();
    CGObjPC* pc=Player();
    if (pc && op==Deposit && attempted) pc->Disconnect(4);
    else ReplyTo(pc,0);
    return true;
}
}

void CGObjPC::OnConsignment(CMsg* msg)
{
    using namespace Consignment;
    if (msg->GetUnreadSize()!=7)
    {
        msg->SkipRemaining();
        ReplyTo(this,3);
        return;
    }
    DWORD npc=msg->ReadForwardOnly<DWORD>();
    BYTE slot=msg->ReadForwardOnly<BYTE>();
    WORD count=msg->ReadForwardOnly<WORD>();
    CGObjChar* obj=NULL;
    if (msg->GetOpcode()!=InvestRequest || !current || m_nLockCount || m_dwTradeID || m_pLifeState[4]==1 || m_pLifeState[6] ||
        IsDeadOrGone() || slot<13 || slot>=m_Inventory.m_nCapacity || slot>=112 ||
        !m_Trijob.m_pTrijob || FindTarget(npc,&obj,0x146)!=1 || !obj || !obj->IsNPCNPC())
    {
        ReplyTo(this,3);
        return;
    }
    int job=m_Trijob.GetJobType();
    CGItem* box=m_Inventory.GetItem(slot);
    if ((job!=2 && job!=3) || (obj->GetRefObjID()!=SpecialTrader &&
        !GObj_Cast(obj)->HasAvailableInteraction(job==2 ? 21 : 22)) ||
        !box || !box->GetRecord() || box->GetRefObjID()!=Box || box->m_dwItemLock ||
        box->GetRentType() || box->GetRentState()!=1 || !count || count>5 || box->GetStockCount()!=count)
    {
        ReplyTo(this,3);
        return;
    }
    if (!Post(Deposit,current,job,this,slot,box->GetRecord()->ID64,count)) ReplyTo(this,0);
}

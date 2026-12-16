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
#include "SR_GameServer/GameLog.h"
#include "SR_GameServer/GParamKeeper.h"
#include "SR_GameServer/GObjPC.h"
#include "SR_GameServer/GObjRelationMgr.h"
#include "ServerFramework/ServerDataExtern.h"
#include "SR_GameServer/TitleAchievementManager.h"
#include "SilkroadOnline/TitleData.h"
#include <map>
#include <set>
#include <strsafe.h>

#include "VipBuffManager.inl"

namespace Titles {
namespace T=TitleAchievementCommon;
struct Session
{
    DWORD gid,active,nextCheck,lastRequest;
    __int64 revision;
    std::map<int,__int64> owned,progress;
    BYTE status[93];
    bool synced;
    Session():gid(0),active(0),nextCheck(0),lastRequest(0),revision(0),synced(false){memset(status,0,sizeof(status));}
};
typedef std::map<DWORD,Session> Sessions;
static Sessions sessions;

// The address serves only as a modifier key, scoped to the player's own keeper.
static BYTE titleSource;
static void ChangeBonus(CGObjPC* pc, DWORD oldId, DWORD id)
{
    if(oldId==id) return;
    const DWORD key=(DWORD)&titleSource;
    pc->m_Param.RemoveFromAll(key);
    pc->m_SkillBlock.RemoveItemResists(reinterpret_cast<CGItem*>(&titleSource));
    bool speed=false;
    for(int i=0;i<_countof(TitleData::titles);++i)
    {
        const TitleData::Title& t=TitleData::titles[i];
        if(t.id==oldId && t.opt==568) speed=true;
        if(t.id!=id || !t.opt) continue;
        const float v=(float)t.value;
        // Rigid 004BD670 and the corresponding local CGItemEquip modifiers.
        struct Modifier { int opt,first,last,kind; };
        static const Modifier mods[]={
            {211,173,173,0},{252,128,131,0},{253,174,177,2},{254,188,188,0},
            {390,27,32,0},{544,261,261,0},{545,262,262,0},{568,23,24,2},
            {569,1,1,0},{570,2,2,0},{572,11,11,2},{573,56,56,0},{574,57,57,0},
            {575,9,9,2},{576,3,3,0},{577,4,4,0},{578,27,28,0},{579,29,29,0},
            {580,30,30,0},{581,31,31,0},{582,32,32,0},{583,12,12,0},
            {584,10,10,0},{586,25,26,1}
        };
        for(int j=0;j<_countof(mods);++j)
            if(mods[j].opt==t.opt)
                for(int p=mods[j].first;p<=mods[j].last;++p)
                {
                    if(!g_mapParamDef.count((WORD)p))
                    {
                        GameLog_Write(GLOG_WARN,"Title","char=%lu title=%lu opt=%d missing_param=%d skipped",pc->GetCharID(),id,t.opt,p);
                        continue;
                    }
                    pc->m_Param.Set((WORD)p,mods[j].kind,key,t.opt==253?-v:v);
                }
        static const int resist[][2]={{585,7},{587,15},{588,8},{589,0},{590,3}};
        for(int j=0;j<_countof(resist);++j)
            if(t.opt==resist[j][0] || (t.opt==390 && j!=0))
                pc->m_SkillBlock.AddItemResist(resist[j][1],t.value,&titleSource);
        if(t.opt==568) speed=true;
    }
    if(speed) pc->UpdateSpeed();
    pc->m_Param.Update();
    pc->SendCharStats();
}

DWORD ActiveId(CGObjPC* pc)
{
    Sessions::iterator it=sessions.find(pc->GetCharID());
    return it!=sessions.end() && it->second.gid==pc->GetGameID()?it->second.active:0;
}

class AQ_Title : public AQ_Base
{
    AQ_JOB_PARTS(AQ_Title)
public:
    DWORD actor,gid,active;
    int level,kind,target,result;
    __int64 amount,revision;
    bool attempted,done;
    typedef std::map<int,__int64> Values;
    Values owned,progress;
    std::set<int> completed,available;
    virtual void ReleaseId()
    {
        owned.clear(); progress.clear(); completed.clear(); available.clear();
        COverlapJob::ReleaseId();
    }
    // No borrowed player objects or player-side pending flag. Results are session checked.
    virtual void OnPost() {}
    virtual void OnUnpost() {}
    virtual bool Execute()
    {
        if(attempted || !g_pShardDB) return false;
        attempted=true;
        SQLHSTMT stmt=CDatabase::AllocStmt(g_pShardDB->GetSession(),0);
        if(!stmt) return false;
        char sql[192];
        StringCchPrintfA(sql,192,"EXEC TA.ApplyEvent %u,%d,%d,%d,%I64d",actor,level,kind,target,amount);
        SQLRETURN rc=SQLExecDirect(stmt,(SQLCHAR*)sql,SQL_NTS);
        while(SQL_SUCCEEDED(rc))
        {
            rc=SQLFetch(stmt);
            if(!SQL_SUCCEEDED(rc)) break;
            __int64 row[4]={0};
            for(int i=0;i<4;++i)
            {
                SQLINTEGER n=0;
                rc=SQLGetData(stmt,i+1,SQL_C_SBIGINT,&row[i],8,&n);
                if(!SQL_SUCCEEDED(rc)||n==SQL_NULL_DATA){rc=SQL_ERROR;break;}
            }
            if(!SQL_SUCCEEDED(rc)) break;
            int id=(int)row[1];
            switch(row[0])
            {
            case 0: active=id;revision=row[2];result=(int)row[3];break;
            case 1: owned[id]=row[2];break;
            case 2: progress[id]=row[2];break;
            case 3: completed.insert(id);break;
            case 4: available.insert(id);break;
            default: rc=SQL_ERROR;break;
            }
        }
        bool ok=rc==SQL_NO_DATA && revision>0 && owned.size()<=196 && SQLMoreResults(stmt)==SQL_NO_DATA;
        SQLFreeHandle(SQL_HANDLE_STMT,stmt);
        return ok;
    }
    CGObjPC* Player()
    {
        CGObjPC* pc=CGame::FindPCByCharID(actor);
        return pc && pc->GetGameID()==gid ? pc : NULL;
    }
    void Failure(CGObjPC* pc)
    {
        if(!pc) return;
        CMsg* m=pc->AllocMsgForPeer(T::Active);
        if(m){BYTE status=2,reason=0;m->WriteBytes(&status,1);m->WriteBytes(&reason,1);pc->SendMsgToPeer(m);}
    }
    virtual bool OnFail()
    {
        if(!done){done=true;LogPrintf(0x2000000,"Title SQL failed CharID=%u kind=%d",actor,kind);Failure(Player());}
        return true;
    }
    virtual bool OnComplete()
    {
        if(done) return true;
        done=true;
        CGObjPC* pc=Player();
        if(!pc) return true;
        Session& state=sessions[actor];
        if(state.gid!=gid || state.revision>=revision) return true;
        bool publish=state.active!=active || (active && kind==T::Sync);
        bool full=!state.synced || kind==T::Sync;
        bool trace=publish || kind==T::Equip || full;
        DWORD old=state.active;
        float before[4];
        if(trace) for(int n=0;n<4;n++) before[n]=pc->m_Param.GetValue((WORD)(n+1));
        ChangeBonus(pc,state.active,active);
        if(trace)
        {
            const TitleData::Title* t=active && active<=_countof(TitleData::titles)?&TitleData::titles[active-1]:NULL;
            GameLog_Write(GLOG_INFO,"Title","char=%lu gid=%lu rev=%I64d request=%d result=%d old=%lu active=%lu opt=%d value=%d STR=%.1f->%.1f INT=%.1f->%.1f MaxHP=%.1f->%.1f MaxMP=%.1f->%.1f",
                actor,gid,revision,target,result,old,active,t?t->opt:0,t?t->value:0,
                before[0],pc->m_Param.GetValue(1),before[1],pc->m_Param.GetValue(2),
                before[2],pc->m_Param.GetValue(3),before[3],pc->m_Param.GetValue(4));
        }
        state.revision=revision; state.active=active; state.nextCheck=0;
        bool sent=true;
        for(Values::iterator it=owned.begin();it!=owned.end();++it)
        {
            if(it->second<0) continue;
            DWORD delay=it->second>3600?3600000:((DWORD)it->second+1)*1000;
            if(!state.nextCheck || delay<state.nextCheck) state.nextCheck=delay;
        }
        if(state.nextCheck) state.nextCheck+=GetTickCount();
        if(!full)
        {
            for(Values::iterator it=state.owned.begin();it!=state.owned.end();++it)
            {
                if(owned.count(it->first)) continue;
                CMsg* del=pc->AllocMsgForPeer(T::Titles);
                if(!del){sent=false;continue;}
                BYTE op=2; DWORD id=it->first;
                del->WriteBytes(&op,1);del->WriteBytes(&id,4);pc->SendMsgToPeer(del);
            }
            for(Values::iterator it=owned.begin();it!=owned.end();++it)
            {
                Values::iterator prev=state.owned.find(it->first);
                if(prev!=state.owned.end() && prev->second>=it->second && (prev->second<0)==(it->second<0)) continue;
                CMsg* add=pc->AllocMsgForPeer(T::Titles);
                if(!add){sent=false;continue;}
                BYTE op=prev==state.owned.end()?1:3,timed=it->second>=0;
                DWORD id=it->first,seconds=(DWORD)it->second;
                add->WriteBytes(&op,1);add->WriteBytes(&id,4);add->WriteBytes(&timed,1);
                if(timed) add->WriteBytes(&seconds,4);
                pc->SendMsgToPeer(add);
            }
            for(Values::iterator it=progress.begin();it!=progress.end();++it)
            {
                if(state.progress[it->first]==it->second) continue;
                CMsg* delta=pc->AllocMsgForPeer(T::Progress);
                if(!delta){sent=false;continue;}
                BYTE op=1; DWORD key=it->first;
                delta->WriteBytes(&op,1);delta->WriteBytes(&key,4);delta->WriteBytes(&it->second,8);
                pc->SendMsgToPeer(delta);
            }
        }
        for(int a=0;a<_countof(TitleData::achievements);++a)
        {
            DWORD id=TitleData::achievements[a].id;
            BYTE status=completed.count(id)?2:available.count(id)?1:3;
            if(!full && status!=state.status[id])
            {
                CMsg* delta=pc->AllocMsgForPeer(T::Progress);
                if(delta)
                {
                    BYTE op=status+1;
                    delta->WriteBytes(&op,1);delta->WriteBytes(&id,4);pc->SendMsgToPeer(delta);
                }
                else sent=false;
            }
            state.status[id]=status;
        }
        CMsg* m=full?pc->AllocMsgForPeer(T::Titles):NULL;
        if(full && !m) sent=false;
        if(m)
        {
            BYTE op=4; DWORD count=(DWORD)owned.size();
            m->WriteBytes(&op,1);m->WriteBytes(&count,4);
            for(Values::iterator it=owned.begin();it!=owned.end();++it)
            {
                DWORD id=it->first,seconds=(DWORD)it->second;
                BYTE timed=it->second>=0;
                m->WriteBytes(&id,4);m->WriteBytes(&timed,1);
                if(timed)
                {
                    m->WriteBytes(&seconds,4);
                }
            }
            pc->SendMsgToPeer(m);
        }
        m=full?pc->AllocMsgForPeer(T::Progress):NULL;
        if(full && !m) sent=false;
        if(m)
        {
            BYTE op=0,n=(BYTE)_countof(TitleData::achievements);
            m->WriteBytes(&op,1);m->WriteBytes(&n,1);
            for(int a=0;a<n;++a)
            {
                int id=TitleData::achievements[a].id;
                BYTE status=completed.count(id)?2:available.count(id)?1:3;
                BYTE count=0;
                for(int j=0;j<_countof(TitleData::rules);++j)
                    if(TitleData::rules[j].achievement==id) ++count;
                m->WriteBytes(&id,4);m->WriteBytes(&status,1);m->WriteBytes(&count,1);
                for(int j=0;j<_countof(TitleData::rules);++j)
                {
                    const TitleData::Rule& r=TitleData::rules[j];
                    if(r.achievement!=id) continue;
                    int key=r.id;
                    m->WriteBytes(&key,4);m->WriteBytes(&progress[key],8);
                }
            }
            pc->SendMsgToPeer(m);
        }
        state.owned=owned;state.progress=progress;state.synced=sent;
        if(!sent) state.nextCheck=GetTickCount()+1000;
        if(result!=1) Failure(pc);
        if(publish || kind<0)
        {
            for(int i=0;i<(publish?2:1);++i)
            {
                CMsg* out=i?GameMsg_Alloc(T::Active):pc->AllocMsgForPeer(T::Active);
                if(!out) continue;
                BYTE ok=1;out->WriteBytes(&ok,1);out->WriteBytes(&gid,4);out->WriteBytes(&active,4);
                if(i) CGObj::SendToRegion(pc,out); else pc->SendMsgToPeer(out);
            }
        }
        return true;
    }
};
AQ_JOB_POOL(AQ_Title);

bool Post(CGObjPC* pc,int kind,int target,__int64 amount)
{
    if(!T::Enabled || !pc || !pc->GetCharID() || !pc->GetGameID() || amount<0) return false;
    Session& state=sessions[pc->GetCharID()];
    if(state.gid!=pc->GetGameID()){state=Session();state.gid=pc->GetGameID();}
    DWORD now=GetTickCount();
    if(kind==T::Sync && state.lastRequest && now-state.lastRequest<300) return true;
    if(kind==T::Sync) state.lastRequest=now;
    AQ_Title* q=AQ_Title::Alloc();
    if(!q) return false;
    q->InitOwner();q->actor=pc->GetCharID();q->gid=pc->GetGameID();q->level=pc->GetLevel();
    q->kind=kind;q->target=target;q->amount=amount;
    q->revision=0;q->active=0;q->result=0;q->attempted=q->done=false;
    return GameDBJob_Post(q,1)!=0;
}

void Tick()
{
    static DWORD last=0;
    DWORD now=GetTickCount();
    if(now-last<1000) return;
    last=now;
    for(Sessions::iterator i=sessions.begin();i!=sessions.end();)
    {
        CGObjPC* pc=CGame::FindPCByCharID(i->first);
        if(!pc || pc->GetGameID()!=i->second.gid){sessions.erase(i++);continue;}
        if(i->second.nextCheck && (int)(now-i->second.nextCheck)>=0)
        {
            i->second.nextCheck=now+5000;
            Post(pc,T::Sync);
        }
        ++i;
    }
}
}

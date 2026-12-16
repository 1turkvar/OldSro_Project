#include "SR_GameServer/VipBuffManager.h"

// Included once in the existing GameServer async job translation unit.
namespace VipBuff
{
    typedef std::map<DWORD,BYTE> Grades;
    struct Online
    {
        DWORD gid,jid;
        BYTE tier;
        Online():gid(0),jid(0),tier(0){}
    };
    typedef std::map<DWORD,Online> Players;
    static Players players;
    static Grades grades;
    static BYTE source;
    static DWORD checkedAt,startedAt;
    static bool pending=false,valid=false,attempted=false;
    static unsigned generation=0;

    BYTE Active(CGObjPC* pc)
    {
        if(!pc)return 0;
        Players::iterator it=players.find(pc->GetCharID());
        return it!=players.end() && it->second.gid==pc->GetGameID()?it->second.tier:0;
    }
    static void Send(CGObjPC* viewer,CGObjPC* subject,BYTE tier)
    {
        CMsg* m=viewer?viewer->AllocMsgForPeer(Status):GameMsg_Alloc(Status);
        if(!m)return;
        DWORD gid=subject->GetGameID();
        m->WriteBytes(&gid,4);m->WriteBytes(&tier,1);
        if(viewer)viewer->SendMsgToPeer(m);
        else CGObj::SendToRegion(subject,m);
    }
    void Notify(CGObjPC* viewer,CGObjPC* subject)
    {
        BYTE tier=Active(subject);
        if(viewer && tier && viewer!=subject)Send(viewer,subject,tier);
    }
    static void Apply(CGObjPC* pc,Online& state,bool entering)
    {
        Grades::iterator it=grades.find(state.jid);
        BYTE tier=valid && it!=grades.end()?it->second:0;
        if(!entering && tier==state.tier)return;
        if(tier!=state.tier || (entering && tier))
        {
            const DWORD key=(DWORD)&source;
            const Bonus b=Get(tier);
            pc->m_Param.RemoveFromAll(key);
            // Formulae::GetResistRate multiplies incoming damage by 174..177.
            if(b.absorb)for(WORD i=174;i<=177;++i)pc->m_Param.Set(i,2,key,-(float)b.absorb);
            if(b.attack)for(WORD i=128;i<=131;++i)pc->m_Param.Set(i,0,key,(float)b.attack);
            if(b.hpmp)for(WORD i=3;i<=4;++i)pc->m_Param.Set(i,2,key,(float)b.hpmp);
            if(b.hit)pc->m_Param.Set(11,2,key,(float)b.hit);
            if(b.parry)pc->m_Param.Set(9,2,key,(float)b.parry);
            if(b.speed)for(WORD i=23;i<=24;++i)pc->m_Param.Set(i,2,key,(float)b.speed);
            pc->m_Param.Update();
            if(b.speed || Get(state.tier).speed)pc->UpdateSpeed();
            if(pc->GetCurHP()>pc->GetMaxHP())pc->SetCurHP(pc->GetMaxHP());
            if(pc->GetCurMP()>pc->GetMaxMP())pc->SetCurMP(pc->GetMaxMP());
            pc->SendCharStats();
            pc->SendVitalChange();
            GameLog_Write(GLOG_INFO,"VIP","char=%lu tier=%u->%u hit=%d hpmp=%d attack=%d absorb=%d parry=%d speed=%d hwan=%d",
                pc->GetCharID(),(unsigned)state.tier,(unsigned)tier,b.hit,b.hpmp,b.attack,b.absorb,b.parry,b.speed,b.hwan);
            state.tier=tier;
            Send(NULL,pc,tier);
        }
        Send(pc,pc,tier);
    }
    void Enter(CGObjPC* pc)
    {
        if(!pc || !pc->m_pCmdSource || !pc->GetGameID() || !pc->GetCharID())return;
        Online& state=players[pc->GetCharID()];
        if(state.gid!=pc->GetGameID())state=Online();
        state.gid=pc->GetGameID();state.jid=pc->GetJID();
        Apply(pc,state,true);
    }

    class AQ_Vip : public AQ_Base
    {
        AQ_JOB_PARTS(AQ_Vip)
    public:
        Grades result;
        unsigned serial;
        bool ran,done;
        virtual void ReleaseId(){result.clear();COverlapJob::ReleaseId();}
        virtual void OnPost(){}
        virtual void OnUnpost(){}
        virtual bool Execute()
        {
            if(ran || !g_pShardDB)return false;
            ran=true;
            SQLHSTMT stmt=CDatabase::AllocStmt(g_pShardDB->GetSession(),0);
            if(!stmt)return false;
            // Shard.sql passes 0 to _ConsumeSilkByGameServer. Read only committed own Silk.
            const char sql[]=
                "DECLARE @start date=DATEADD(day,1-DAY(GETDATE()),CONVERT(date,GETDATE())); "
                "SELECT JID,SUM(CONVERT(bigint,Silk_Own)) AS spent "
                "FROM SRO_VT_ACCOUNT.dbo.SK_PackageItemSaleLog "
                "WHERE ShardID=0 AND JID>0 AND RegDate>=@start AND RegDate<DATEADD(month,1,@start) "
                "GROUP BY JID HAVING SUM(CONVERT(bigint,Silk_Own))>0 ORDER BY spent DESC,JID ASC";
            SQLSetStmtAttr(stmt,SQL_ATTR_QUERY_TIMEOUT,(SQLPOINTER)10,0);
            SQLRETURN rc=SQLExecDirect(stmt,(SQLCHAR*)sql,SQL_NTS);
            int rank=0;
            while(SQL_SUCCEEDED(rc))
            {
                rc=SQLFetch(stmt);
                if(!SQL_SUCCEEDED(rc))break;
                SQLINTEGER jid=0,len=0;
                __int64 spent=0;
                if(!SQL_SUCCEEDED(SQLGetData(stmt,1,SQL_C_SLONG,&jid,sizeof(jid),&len)) || len==SQL_NULL_DATA || jid<=0 ||
                   !SQL_SUCCEEDED(SQLGetData(stmt,2,SQL_C_SBIGINT,&spent,sizeof(spent),&len)) || len==SQL_NULL_DATA || spent<=0)
                {rc=SQL_ERROR;break;}
                result[jid]=Tier(spent,++rank);
            }
            bool ok=rc==SQL_NO_DATA && SQLMoreResults(stmt)==SQL_NO_DATA;
            SQLFreeHandle(SQL_HANDLE_STMT,stmt);
            return ok;
        }
        virtual bool OnComplete()
        {
            if(done || serial!=generation)return true;
            done=true;pending=false;valid=true;checkedAt=GetTickCount();
            grades.swap(result);
            return true;
        }
        virtual bool OnFail()
        {
            if(!done && serial==generation)
            {
                pending=false;done=true;
                GameLog_Write(GLOG_WARN,"VIP","Sales snapshot failed. Check SK_PackageItemSaleLog read access.");
            }
            return true;
        }
    };
    AQ_JOB_POOL(AQ_Vip);

    void Tick()
    {
        static DWORD last=0;
        DWORD now=GetTickCount();
        if(now-last<1000)return;
        last=now;
        if(valid && now-checkedAt>=120000){valid=false;grades.clear();}
        for(Players::iterator i=players.begin();i!=players.end();)
        {
            CGObjPC* pc=CGame::FindPCByCharID(i->first);
            if(!pc || pc->GetGameID()!=i->second.gid || !pc->m_pCmdSource || pc->GetJID()!=i->second.jid)
            {players.erase(i++);continue;}
            Apply(pc,i->second,false);
            ++i;
        }
        if(players.empty())
        {
            if(valid){grades.clear();valid=false;}
            if(!pending)attempted=false;
            return;
        }
        if((pending && now-startedAt<60000) || (attempted && now-startedAt<30000))return;
        AQ_Vip* q=AQ_Vip::Alloc();
        if(!q)return;
        startedAt=now;attempted=true;
        q->InitOwner();q->serial=++generation;q->result.clear();q->ran=q->done=false;
        pending=GameDBJob_Post(q,1)!=0;
    }
}

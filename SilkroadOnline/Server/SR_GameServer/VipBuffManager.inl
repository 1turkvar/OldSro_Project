#include "SR_GameServer/VipBuffManager.h"

// Included once in the existing GameServer async job translation unit.
namespace VipBuff
{
    struct Sale { __int64 spent; int rank; };
    typedef std::map<DWORD,Sale> Grades;
    struct Online
    {
        DWORD gid,jid,entered;
        BYTE tier;
        bool synced;
        Online():gid(0),jid(0),entered(0),tier(0),synced(false){}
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
        if(!m){GameLog_Write(GLOG_WARN,"VIP","packet allocation failed gid=%lu",subject->GetGameID());return;}
        DWORD gid=subject->GetGameID();
        m->WriteBytes(&gid,4);m->WriteBytes(&tier,1);
        if(viewer)viewer->SendMsgToPeer(m);
        else CGObj::SendToRegion(subject,m);
        if(!viewer || viewer==subject)
            GameLog_Write(GLOG_INFO,"VIP","route=%s gid=%lu opcode=%04X tier=%u buffIcon=%d",
                viewer?"self":"region+owner",gid,Status,(unsigned)tier,tier>=Iron && tier<=Top);
    }
    void Notify(CGObjPC* viewer,CGObjPC* subject)
    {
        BYTE tier=Active(subject);
        if(viewer && tier && viewer!=subject)Send(viewer,subject,tier);
    }
    static void Request(DWORD now);
    static void Apply(CGObjPC* pc,Online& state,bool entering)
    {
        if(!valid && !state.synced)return;
        Grades::iterator it=grades.find(state.jid);
        const Sale empty={0,0};
        const Sale& row=valid && it!=grades.end()?it->second:empty;
        BYTE tier=Tier(row.spent,row.rank);
        if(state.synced && !entering && tier==state.tier)return;
        GameLog_Write(GLOG_INFO,"VIP","lookup char=%lu gid=%lu jid=%lu source=%s spent=%I64d rank=%d tier=%u",
            pc->GetCharID(),state.gid,state.jid,!valid?"expired":it==grades.end()?"no-sales":"sales",row.spent,row.rank,(unsigned)tier);
        const bool publish=tier!=state.tier || (entering && tier);
        if(publish)
        {
            const DWORD key=(DWORD)&source;
            const Bonus b=Get(tier);
            const float hit=pc->m_Param.GetValue(11),atk=pc->m_Param.GetValue(128),res=pc->m_Param.GetValue(174);
            pc->m_Param.RemoveFromAll(key);
            // Formulae::GetResistRate multiplies incoming damage by 174..177.
            if(b.absorb)for(WORD i=174;i<=177;++i)pc->m_Param.Set(i,2,key,-(float)b.absorb);
            if(b.attack)for(WORD i=128;i<=131;++i)pc->m_Param.Set(i,0,key,(float)b.attack);
            if(b.hpmp)for(WORD i=3;i<=4;++i)pc->m_Param.Set(i,2,key,(float)b.hpmp);
            if(b.hit)pc->m_Param.Set(11,2,key,(float)b.hit);
            if(b.parry)pc->m_Param.Set(9,2,key,(float)b.parry);
            if(b.speed)for(WORD i=23;i<=24;++i)pc->m_Param.Set(i,2,key,(float)b.speed);
            pc->m_Param.Update();
            GameLog_Write(GLOG_INFO,"VIP","stats gid=%lu hit=%.2f->%.2f attack128=%.2f->%.2f resist174=%.2f->%.2f maxHP=%.2f maxMP=%.2f",
                state.gid,hit,pc->m_Param.GetValue(11),atk,pc->m_Param.GetValue(128),res,pc->m_Param.GetValue(174),pc->m_Param.GetValue(3),pc->m_Param.GetValue(4));
            if(b.speed || Get(state.tier).speed)pc->UpdateSpeed();
            if(pc->GetCurHP()>pc->GetMaxHP())pc->SetCurHP(pc->GetMaxHP());
            if(pc->GetCurMP()>pc->GetMaxMP())pc->SetCurMP(pc->GetMaxMP());
            pc->SendCharStats();
            pc->SendVitalChange();
            GameLog_Write(GLOG_INFO,"VIP","char=%lu tier=%u->%u hit=%d hpmp=%d attack=%d absorb=%d parry=%d speed=%d hwan=%d",
                pc->GetCharID(),(unsigned)state.tier,(unsigned)tier,b.hit,b.hpmp,b.attack,b.absorb,b.parry,b.speed,b.hwan);
            state.tier=tier;
        }
        state.synced=true;
        // SendToLayerPCs includes the owner. Without a region link only the peer is reachable.
        Send(publish && pc->m_pRegionLink ? NULL : pc,pc,tier);
    }
    void Enter(CGObjPC* pc)
    {
        if(!pc || !pc->m_pCmdSource || !pc->GetGameID() || !pc->GetCharID())return;
        Online& state=players[pc->GetCharID()];
        DWORD now=GetTickCount();
        if(state.gid!=pc->GetGameID() || state.jid!=pc->GetJID())state=Online();
        state.gid=pc->GetGameID();state.jid=pc->GetJID();state.entered=now;
        GameLog_Write(GLOG_INFO,"VIP","enter char=%lu gid=%lu jid=%lu valid=%d pending=%d ageMs=%lu",
            pc->GetCharID(),state.gid,state.jid,valid,pending,valid?now-checkedAt:0UL);
        if(valid && now-checkedAt<120000)Apply(pc,state,true);
        Request(now);
    }

    static void SyncPlayers(DWORD now)
    {
        for(Players::iterator i=players.begin();i!=players.end();)
        {
            Online& state=i->second;
            CGObjPC* pc=CGame::FindPCByCharID(i->first);
            if(!pc || pc->GetGameID()!=state.gid || !pc->m_pCmdSource || pc->GetJID()!=state.jid)
            {
                if(now-state.entered<10000){++i;continue;}
                GameLog_Write(GLOG_INFO,"VIP","detach char=%lu expectedGid=%lu currentGid=%lu jid=%lu currentJid=%lu",
                    i->first,state.gid,pc?pc->GetGameID():0UL,state.jid,pc && pc->m_pCmdSource?pc->GetJID():0UL);
                players.erase(i++);continue;
            }
            Apply(pc,state,false);
            ++i;
        }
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
            if(ran || !g_pShardDB){GameLog_Write(GLOG_WARN,"VIP","skip serial=%u ran=%d db=%d",serial,ran,g_pShardDB!=NULL);return false;}
            ran=true;
            SQLHSTMT stmt=CDatabase::AllocStmt(g_pShardDB->GetSession(),0);
            if(!stmt){GameLog_Write(GLOG_WARN,"VIP","AllocStmt failed serial=%u",serial);return false;}
            // Shard.sql passes 0 to _ConsumeSilkByGameServer. Read only committed own Silk.
            const char sql[]=
                "SELECT JID,SUM(CONVERT(bigint,Silk_Own)) AS spent "
                "FROM SRO_VT_ACCOUNT.dbo.SK_PackageItemSaleLog "
                "WHERE ShardID=0 AND JID>0 AND RegDate>=DATEADD(month,DATEDIFF(month,0,GETDATE()),0) "
                "AND RegDate<DATEADD(month,DATEDIFF(month,0,GETDATE())+1,0) "
                "GROUP BY JID HAVING SUM(CONVERT(bigint,Silk_Own))>0 ORDER BY spent DESC,JID ASC";
            SQLSetStmtAttr(stmt,SQL_ATTR_QUERY_TIMEOUT,(SQLPOINTER)10,0);
            const char* stage="exec";
            SQLRETURN rc=SQLExecDirect(stmt,(SQLCHAR*)sql,SQL_NTS);
            const bool executed=SQL_SUCCEEDED(rc);
            int rank=0;
            while(SQL_SUCCEEDED(rc))
            {
                stage="fetch";rc=SQLFetch(stmt);
                if(!SQL_SUCCEEDED(rc))break;
                stage="read";SQLINTEGER jid=0,len=0;
                __int64 spent=0;
                if(!SQL_SUCCEEDED(SQLGetData(stmt,1,SQL_C_SLONG,&jid,sizeof(jid),&len)) || len==SQL_NULL_DATA || jid<=0 ||
                   !SQL_SUCCEEDED(SQLGetData(stmt,2,SQL_C_SBIGINT,&spent,sizeof(spent),&len)) || len==SQL_NULL_DATA || spent<=0)
                {rc=SQL_ERROR;break;}
                Sale row={spent,++rank};
                result[jid]=row;
            }
            bool ok=false;
            if(executed && rc==SQL_NO_DATA)
            {
                stage="more";rc=SQLMoreResults(stmt);ok=rc==SQL_NO_DATA;
            }
            if(!ok)
            {
                SQLCHAR code[6]={0},msg[256]={0};SQLINTEGER native=0;SQLSMALLINT len=0;
                SQLGetDiagRecA(SQL_HANDLE_STMT,stmt,1,code,&native,msg,sizeof(msg),&len);
                GameLog_Write(GLOG_WARN,"VIP","sql serial=%u stage=%s rc=%d rows=%d state=%s native=%ld msg=%s",
                    serial,stage,(int)rc,rank,code,native,msg);
            }
            SQLFreeHandle(SQL_HANDLE_STMT,stmt);
            return ok;
        }
        virtual bool OnComplete()
        {
            if(done || serial!=generation)return true;
            done=true;pending=false;valid=true;checkedAt=GetTickCount();
            grades.swap(result);
            GameLog_Write(GLOG_INFO,"VIP","complete serial=%u rows=%u players=%u elapsedMs=%lu",serial,(unsigned)grades.size(),(unsigned)players.size(),checkedAt-startedAt);
            SyncPlayers(checkedAt);
            return true;
        }
        virtual bool OnFail()
        {
            if(!done && serial==generation)
            {
                pending=false;done=true;
                GameLog_Write(GLOG_WARN,"VIP","snapshot failed serial=%u executed=%d cached=%d",serial,ran,valid);
            }
            return true;
        }
    };
    AQ_JOB_POOL(AQ_Vip);

    static void Request(DWORD now)
    {
        if((pending && now-startedAt<60000) || (attempted && now-startedAt<30000))return;
        if(pending)GameLog_Write(GLOG_WARN,"VIP","timeout serial=%u",generation);
        AQ_Vip* q=AQ_Vip::Alloc();
        if(!q){GameLog_Write(GLOG_WARN,"VIP","job allocation failed");return;}
        startedAt=now;attempted=true;
        q->InitOwner();q->serial=++generation;q->result.clear();q->ran=q->done=false;
        pending=GameDBJob_Post(q,1)!=0;
        GameLog_Write(pending?GLOG_INFO:GLOG_WARN,"VIP","post serial=%u queued=%d players=%u",generation,pending,(unsigned)players.size());
    }

    void Tick()
    {
        static DWORD last=0;
        DWORD now=GetTickCount();
        if(now-last<1000)return;
        last=now;
        if(valid && now-checkedAt>=120000){valid=false;grades.clear();GameLog_Write(GLOG_WARN,"VIP","cache expired serial=%u",generation);}
        SyncPlayers(now);
        if(players.empty())
        {
            if(valid){grades.clear();valid=false;}
            if(!pending)attempted=false;
            return;
        }
        Request(now);
    }
}

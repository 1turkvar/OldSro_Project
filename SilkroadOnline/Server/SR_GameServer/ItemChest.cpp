#include "SR_GameServer/ItemChest.h"
#include "SR_GameServer/GameLog.h"
#include "SR_GameServer/AsyncQuery.h"
#include "SR_GameServer/Game.h"
#include "SR_GameServer/GameExtern.h"
#include "SR_GameServer/GameServerExtern.h"
#include "SR_GameServer/GObjPC.h"
#include "BSLib/DB/Database.h"
#include "BSNet/Msg.h"
#include "ServerCommon/ShardDB.h"
#include "ServerFramework/ServerDataExtern.h"
#include <strsafe.h>
#include <rpc.h>
#pragma comment(lib,"Rpcrt4.lib")

namespace ItemChest
{
namespace
{
    struct ChestRow
    {
        DWORD id, ref, amount;
        BYTE pending,source;
        char date[11],receiver[33];
    };

    void Reply(CGObjPC* player, BYTE op, BYTE result, const ChestRow* rows, BYTE count, DWORD arg)
    {
        CMsg* reply = player->AllocMsgForPeer(Answer);
        if (!reply) return;
        reply->WriteBytes(&op, 1);
        reply->WriteBytes(&result, 1);
        reply->WriteBytes(&count, 1);
        reply->WriteBytes(&arg,4);
        for (int i = 0; i < count; ++i)
        {
            reply->WriteBytes(&rows[i].id, 4);
            reply->WriteBytes(&rows[i].ref, 4);
            reply->WriteBytes(&rows[i].amount, 4);
            reply->WriteBytes(&rows[i].pending, 1);
            if (op==Box || op==Receipts)
            {
                reply->WriteBytes(&rows[i].source,1);
                reply->WriteBytes(rows[i].date,11);
                reply->WriteBytes(rows[i].receiver,33);
            }
        }
        player->SendMsgToPeer(reply);
    }

    bool ReadInt(SQLHSTMT statement, WORD column, DWORD& value)
    {
        SQLINTEGER size = 0;
        return SQL_SUCCEEDED(SQLGetData(statement,column,SQL_C_ULONG,&value,sizeof(value),&size)) &&
            size == sizeof(value);
    }

    class AQ_ItemChest : public AQ_Base
    {
        AQ_JOB_PARTS(AQ_ItemChest)
    public:
        DWORD jid, charID, gameID, arg;
        BYTE op, count;
        ChestRow rows[BoxRows];
        std::string purchaseSQL;
        DWORD balance[3];
        bool attempted, paymentRejected;
        char rewardCode[129];
        DWORD rewardQuantity;
        struct Delivery
        {
            DWORD entry,ref,qty,slot,item;
            __int64 serial;
        };
        Delivery delivered[BoxRows];
        char freeSlots[256];
        bool finished,uncertain,full,locked;
        bool IsClaim() const { return op==Claim || op==ClaimAll; }

        bool ReadDelivery(SQLHSTMT st)
        {
            SQLRETURN rc;
            while ((rc=SQLFetch(st))!=SQL_NO_DATA)
            {
                if (!SQL_SUCCEEDED(rc) || count>=BoxRows || full) return false;
                Delivery& row=delivered[count];
                if (!ReadInt(st,1,row.entry)) return false;
                if (!row.entry)
                {
                    if (count) return false;
                    full=true;
                    continue;
                }
                SQLINTEGER n=0;
                if (!ReadInt(st,2,row.ref) || !ReadInt(st,3,row.qty) || !ReadInt(st,4,row.slot) ||
                    !ReadInt(st,5,row.item) || !SQL_SUCCEEDED(SQLGetData(st,6,SQL_C_SBIGINT,
                    &row.serial,sizeof(row.serial),&n)) || n!=sizeof(row.serial) ||
                    row.slot>=255 || freeSlots[row.slot]!='1' || row.entry>arg ||
                    (op==Claim && (row.entry!=arg || count))) return false;
                freeSlots[row.slot]='0';
                ++count;
            }
            return true;
        }

        bool FinishClaim(bool success)
        {
            if (finished) return true;
            finished=true;
            CGObjPC* pc=FindPlayer();
            if (!pc) return true;
            bool reload=!success && uncertain;
            for (int i=0;success && i<count;++i)
            {
                const Delivery& d=delivered[i];
                if (!pc->AttachChestItem(d.slot,d.ref,d.qty,d.item,d.serial))
                {
                    reload=true;
                    break;
                }
                GameLog_Write(GLOG_INFO,"Chest","char=%lu entry=%lu slot=%lu item=%lu qty=%lu",
                              charID,d.entry,d.slot,d.item,d.qty);
            }
            OnUnpost();
            if (reload)
            {
                GameLog_Write(GLOG_ERR,"Chest","char=%lu request=%lu inventory reload required",charID,arg);
                pc->Disconnect(4);
                return true;
            }
            BYTE result=success && count ? 1 : (success && full ? 2 : 0);
            Reply(pc,op,result,NULL,0,arg);
            return true;
        }

        virtual void ReleaseId()
        {
            purchaseSQL.clear();
            COverlapJob::ReleaseId();
        }

        CGObjPC* FindPlayer()
        {
            CGObjPC* player = CGame::FindPCByJID(jid);
            return player && player->GetCharID() == charID && player->GetGameID() == gameID ? player : NULL;
        }

        virtual void OnPost()
        {
            locked=false;
            finished=false;
            if (!IsClaim() && op!=Purchase && op!=EventReward && op!=Gift && op!=GiftAll) return;
            CGObjPC* player = FindPlayer();
            if (player)
            {
                locked=true;
                player->SetAsyncQueryPending(1);
            }
        }

        virtual void OnUnpost()
        {
            if (!locked) return;
            locked=false;
            CGObjPC* player = FindPlayer();
            if (player) player->SetAsyncQueryPending(0);
        }

        virtual bool Execute()
        {
            if (!g_pShardDB || attempted) return false;
            attempted = true;
            char sql[1024];
            if (op==Box || op==Receipts)
            {
                if (FAILED(StringCchPrintfA(sql,ARRAYSIZE(sql),
                    "SET NOCOUNT ON; SELECT e.ID,e.RefItemID,e.Amount,CASE WHEN e.PendingCharID IS NULL OR e.PendingCharID=%lu THEN 0 ELSE 1 END,"
                    "CASE WHEN p.PackageID>0 THEN 1 WHEN a.EventID IS NOT NULL THEN 2 ELSE ISNULL(p.RewardSource,7) END,"
                    "CONVERT(char(10),ISNULL(e.ReceivedAt,p.CreatedAt),23),ISNULL(c.CharName16,'') "
                    "FROM ItemChest.Entry e JOIN ItemChest.Purchase p ON e.UserJID=p.UserJID AND e.RequestID=p.RequestID "
                    "LEFT JOIN ItemChest.RollClaim a ON a.JID=e.UserJID AND a.RequestID=e.RequestID "
                    "LEFT JOIN dbo._Char c ON c.CharID=e.ReceivedCharID WHERE e.UserJID=%lu AND e.ReceivedAt IS %sNULL "
                    "ORDER BY e.ID %s OFFSET %lu ROWS FETCH NEXT %u ROWS ONLY",
                    charID,jid,op==Box ? "" : "NOT ",op==Box ? "ASC" : "DESC",arg*BoxRows,BoxRows))) return false;
            }
            else if (IsClaim())
            {
                if (FAILED(StringCchPrintfA(sql,ARRAYSIZE(sql),
                    "EXEC ItemChest.TakeLive %lu,%lu,%lu,%u,'%s'",jid,charID,arg,op==ClaimAll ? 1 : 0,freeSlots)))
                    return false;
            }
            else if (op != Purchase && op!=Gift && op!=GiftAll && op!=EventReward)
            {
                if (FAILED(StringCchPrintfA(sql, ARRAYSIZE(sql),
                    "SET NOCOUNT ON; SELECT ID,RefItemID,Amount,CONVERT(int,CASE WHEN PendingCharID IS NULL THEN 0 ELSE 1 END) "
                    "FROM ItemChest.Entry WHERE UserJID=%lu AND ReceivedAt IS %sNULL "
                    "ORDER BY ID %s OFFSET %lu ROWS FETCH NEXT %u ROWS ONLY",jid,
                    op==History ? "NOT " : "", op==History ? "DESC" : "ASC",arg*MaxRows,MaxRows))) return false;
            }

            SQLHSTMT statement = CDatabase::AllocStmt(g_pShardDB->GetSession(),0);
            if (!statement) return false;
            const char* command = (op==Purchase || op==Gift || op==GiftAll || op==EventReward) ? purchaseSQL.c_str() : sql;
            if (IsClaim()) uncertain=true;
            SQLRETURN rc = SQLExecDirect(statement,(SQLCHAR*)command,SQL_NTS);
            bool ok = SQL_SUCCEEDED(rc);
            count = 0;
            if (ok && op == Purchase)
            {
                DWORD result = 0;
                ok = SQL_SUCCEEDED(SQLFetch(statement)) && ReadInt(statement,1,result) &&
                    (result == 1 || result == 2) && ReadInt(statement,2,balance[0]) &&
                    ReadInt(statement,3,balance[1]) && ReadInt(statement,4,balance[2]) &&
                    SQLFetch(statement) == SQL_NO_DATA;
            }
            else if (ok && (op==Gift || op==GiftAll || op==EventReward))
            {
                ok=SQL_SUCCEEDED(SQLFetch(statement)) && ReadInt(statement,1,arg) &&
                    SQLFetch(statement)==SQL_NO_DATA;
            }
            else if (ok && IsClaim())
                ok=ReadDelivery(statement);
            else if (ok)
            {
                while (SQL_SUCCEEDED(rc = SQLFetch(statement)))
                {
                    if (count == ((op==Box || op==Receipts) ? BoxRows : MaxRows))
                    {
                        ok = false;
                        break;
                    }
                    ChestRow& row = rows[count];
                    DWORD pending = 0;
                    ok = ReadInt(statement,1,row.id) && ReadInt(statement,2,row.ref) &&
                        ReadInt(statement,3,row.amount) && ReadInt(statement,4,pending) && pending <= 1;
                    if (!ok) break;
                    row.pending = (BYTE)pending;
                    if (op==Box || op==Receipts)
                    {
                        DWORD source=0;
                        SQLINTEGER size=0;
                        ZeroMemory(row.date,sizeof(row.date));
                        ZeroMemory(row.receiver,sizeof(row.receiver));
                        ok=ReadInt(statement,5,source) &&
                            SQL_SUCCEEDED(SQLGetData(statement,6,SQL_C_CHAR,row.date,sizeof(row.date),&size)) &&
                            SQL_SUCCEEDED(SQLGetData(statement,7,SQL_C_CHAR,row.receiver,sizeof(row.receiver),&size));
                        if (!ok) break;
                        row.source=(BYTE)source;
                    }
                    ++count;
                }
                ok = ok && rc == SQL_NO_DATA;
            }
            ok = ok && SQLMoreResults(statement) == SQL_NO_DATA;
            if (!ok && IsClaim())
            {
                SQLCHAR state[6],message[128];
                SQLINTEGER error=0;
                if (SQL_SUCCEEDED(SQLGetDiagRecA(SQL_HANDLE_STMT,statement,1,state,&error,message,sizeof(message),NULL)))
                {
                    if (error>=51300 && error<=51306) uncertain=false;
                    GameLog_Write(GLOG_ERR,"Chest","char=%lu SQLSTATE=%s native=%ld",charID,state,error);
                }
            }
            if (!ok && op == Purchase)
            {
                SQLCHAR state[6];
                SQLCHAR message[128];
                SQLINTEGER error = 0;
                if (SQL_SUCCEEDED(SQLGetDiagRecA(SQL_HANDLE_STMT,statement,1,state,&error,message,sizeof(message),NULL)))
                    paymentRejected = error >= 51000 && error <= 51007;
            }
            SQLFreeHandle(SQL_HANDLE_STMT,statement);
            return ok;
        }

        virtual bool OnComplete()
        {
            if (IsClaim()) return FinishClaim(true);
            if (finished) return true;
            finished=true;
            OnUnpost();
            CGObjPC* player = FindPlayer();
            if (player)
            {
                if (op==EventReward)
                {
                    if (arg==1) Handle(player,NULL);
                    else
                    {
                        DWORD result=0;
                        player->AddItem_EXT(0,rewardCode,rewardQuantity,&result,1,0,0,0,0,1,0,0);
                        if ((WORD)result!=1)
                            LogPrintf(0x2000000,"Chest event fallback failed JID=%lu item=%s result=%lu",jid,rewardCode,result);
                    }
                    return true;
                }
                if (op == Purchase) player->SetSilk(balance[0],balance[1],balance[2],1);
                GameLog_Write(GLOG_INFO,"Chest","char=%lu op=%u rows=%u",charID,op,count);
                Reply(player,op,1,rows,count,arg);
            }
            return true;
        }

        virtual bool OnFail()
        {
            if (IsClaim()) return FinishClaim(false);
            if (finished) return true;
            finished=true;
            OnUnpost();
            CGObjPC* player = FindPlayer();
            if (op==EventReward)
            {
                LogPrintf(0x2000000,"Chest event result unknown JID=%lu item=%s qty=%lu",jid,rewardCode,rewardQuantity);
                return true;
            }
            GameLog_Write(GLOG_ERR,"Chest","char=%lu op=%u query failed",charID,op);
            if (player) Reply(player,op,op == Purchase && !paymentRejected ? 2 : 0,NULL,0,arg);
            return true;
        }
    };
    AQ_JOB_POOL(AQ_ItemChest);

    class AQ_RollBook : public AQ_Base
    {
        AQ_JOB_PARTS(AQ_RollBook)
    public:
        DWORD jid,character,session,selected;
        BYTE action,eventID,month,count;
        WORD year;
        DWORD data[15],rewards[32][5];

        CGObjPC* Player()
        {
            CGObjPC* pc=CGame::FindPCByJID(jid);
            return pc && pc->GetCharID()==character && pc->GetGameID()==session ? pc : NULL;
        }
        // SQL serializes attendance and claims. No live inventory mutation or character lock.
        virtual void OnPost() {}
        virtual void OnUnpost() {}
        virtual bool Execute()
        {
            if (!g_pShardDB) return false;
            char sql[192];
            if (FAILED(StringCchPrintfA(sql,ARRAYSIZE(sql),
                "EXEC ItemChest.RollBook %lu,%lu,%u,%u,%u,%u,%lu",
                jid,character,action,year,month,eventID,selected))) return false;
            SQLHSTMT st=CDatabase::AllocStmt(g_pShardDB->GetSession(),0);
            if (!st) return false;
            bool ok=SQL_SUCCEEDED(SQLExecDirect(st,(SQLCHAR*)sql,SQL_NTS)) && SQL_SUCCEEDED(SQLFetch(st));
            for (int i=0;ok && i<15;++i) ok=ReadInt(st,i+1,data[i]);
            ok=ok && SQLFetch(st)==SQL_NO_DATA;
            count=0;
            if (ok && action==1)
            {
                ok=SQL_SUCCEEDED(SQLMoreResults(st));
                while (ok)
                {
                    SQLRETURN rc=SQLFetch(st);
                    if (rc==SQL_NO_DATA) break;
                    if (!SQL_SUCCEEDED(rc) || count>=ARRAYSIZE(rewards)) { ok=false; break; }
                    for (int j=0;ok && j<5;++j) ok=ReadInt(st,j+1,rewards[count][j]);
                    ++count;
                }
            }
            ok=ok && SQLMoreResults(st)==SQL_NO_DATA;
            SQLFreeHandle(SQL_HANDLE_STMT,st);
            return ok;
        }
        bool Respond(bool ok)
        {
            CGObjPC* pc=Player();
            if (!pc) return true;
            CMsg* m=pc->AllocMsgForPeer(0xB550);
            if (!m) return false;
            GameLog_Write(ok ? GLOG_INFO : GLOG_ERR,"RollBook","char=%lu action=%u result=%lu",character,action,ok ? data[0] : 0UL);
            BYTE type=ok ? action : 0;
            m->WriteBytes(&type,1);
            if (type==1)
            {
                const BYTE sizes[]={2,1,1,2,1,1,1,1,4,4,1,1,1};
                for (int i=0;i<13;++i) m->WriteBytes(&data[i+1],sizes[i]);
                m->WriteBytes(&count,1);
                for (int i=0;i<count;++i)
                {
                    const BYTE widths[]={1,1,1,4,2};
                    for (int j=0;j<5;++j) m->WriteBytes(&rewards[i][j],widths[j]);
                }
            }
            else if (type==2)
            {
                m->WriteBytes(&data[0],1);
                m->WriteBytes(&data[9],4);
                m->WriteBytes(&data[11],1);
                m->WriteBytes(&data[12],1);
            }
            else if (type==3)
            {
                m->WriteBytes(&data[0],1);
                m->WriteBytes(&eventID,1);
                m->WriteBytes(&data[10],4);
                m->WriteBytes(&selected,4);
                m->WriteBytes(&data[14],2);
            }
            pc->SendMsgToPeer(m);
            return true;
        }
        virtual bool OnComplete() { return Respond(true); }
        virtual bool OnFail() { return Respond(false); }
    };
    AQ_JOB_POOL(AQ_RollBook);
}

static void RollBookFailed(CGObjPC* player)
{
    CMsg* reply=player->AllocMsgForPeer(0xB550);
    if (!reply) return;
    BYTE failed=0;
    reply->WriteBytes(&failed,1);
    player->SendMsgToPeer(reply);
}

void RollBook(CGObjPC* player,CMsg* msg)
{
    if (!player) return;
    BYTE action=1,eventID=0,month=0;
    WORD year=0;
    DWORD selected=0;
    if (msg)
    {
        if (!msg->GetUnreadSize()) return;
        *msg >> action;
        if (action==1 && msg->GetUnreadSize()==3) *msg >> year >> month;
        else if (action==3 && msg->GetUnreadSize()==5) *msg >> eventID >> selected;
        else if ((action!=1 && action!=2) || msg->GetUnreadSize()) { msg->SkipRemaining(); return; }
        if ((year || month) && (year<2020 || year>2099 || !month || month>12)) return;
        if (action==3 && (!eventID || eventID>10 || !selected || selected>0x7FFFFFFF)) return;
    }
    AQ_RollBook* job=AQ_RollBook::Alloc();
    if (!job) { RollBookFailed(player); return; }
    job->InitOwner();
    job->jid=GObj_Cast(player)->GetJID();
    job->character=player->GetCharID();
    job->session=player->GetGameID();
    job->action=action;
    job->eventID=eventID;
    job->selected=selected;
    job->year=year;
    job->month=month;
    if (!GameDBJob_Post(job,1)) RollBookFailed(player);
}

static bool ValidCode(const char* code)
{
    if (!code || !*code || strlen(code)>128) return false;
    return strspn(code,"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_")==strlen(code);
}

static bool PostReward(CGObjPC* player,BYTE op,const char* code,DWORD qty,const std::string& query)
{
    AQ_ItemChest* job=AQ_ItemChest::Alloc();
    if (!job) return false;
    job->InitOwner();
    job->jid=GObj_Cast(player)->GetJID();
    job->charID=player->GetCharID();
    job->gameID=player->GetGameID();
    job->attempted=false;
    job->op=op;
    job->arg=job->count=0;
    job->rewardQuantity=qty;
    StringCchCopyA(job->rewardCode,ARRAYSIZE(job->rewardCode),code);
    job->purchaseSQL=query;
    int previousLocks=player->m_nLockCount;
    if (GameDBJob_Post(job,1)) return true;
    if (player->m_nLockCount>previousLocks) player->SetAsyncQueryPending(0);
    return false;
}

bool Event(CGObjPC* player,const char* code,DWORD qty,BYTE source)
{
    if (!player || !ValidCode(code) || !qty || qty>65535) return false;
    char sql[512];
    if (FAILED(StringCchPrintfA(sql,ARRAYSIZE(sql),
        "SET NOCOUNT ON; DECLARE @k uniqueidentifier=NEWID(),@r int; "
        "EXEC @r=ItemChest.GrantReward %lu,%lu,'%s',%lu,%u,@k; SELECT @r;",
        GObj_Cast(player)->GetJID(),player->GetCharID(),code,qty,source))) return false;
    return PostReward(player,EventReward,code,qty,sql);
}

static void Give(CGObjPC* player,CMsg* msg)
{
    if (!player->IsGM() || msg->GetUnreadSize()!=1+16+64+129+2) { msg->SkipRemaining(); return; }
    BYTE op;
    GUID key;
    char name[64],code[129];
    WORD qty;
    *msg >> op;
    msg->ReadBytes(&key,sizeof(key));
    msg->ReadBytes(name,sizeof(name));
    msg->ReadBytes(code,sizeof(code));
    *msg >> qty;
    const GUID empty={0};
    if ((op!=Gift && op!=GiftAll) || IsEqualGUID(key,empty) || !qty || code[128] || name[63] ||
        !ValidCode(code) || (op==Gift && !name[0]) || (op==GiftAll && name[0])) return;
    RPC_CSTR uuid=NULL;
    if (UuidToStringA(&key,&uuid)!=RPC_S_OK) return;
    char prefix[640],encoded[129]="0x";
    for (size_t i=0;i<strlen(name);++i)
        StringCchPrintfA(encoded+2+i*2,3,"%02X",(unsigned char)name[i]);
    HRESULT hr=StringCchPrintfA(prefix,ARRAYSIZE(prefix),
        "SET NOCOUNT ON; DECLARE @n varchar(64)=CONVERT(varchar(64),%s); EXEC ItemChest.Gift %lu,'%s','%s',%u,@n,'",
        encoded,GObj_Cast(player)->GetJID(),uuid,code,qty);
    RpcStringFreeA(&uuid);
    if (FAILED(hr)) return;
    std::string query=prefix;
    if (op==GiftAll)
    {
        CGame* game=GetSingleton_CGame();
        if (!game) return;
        GamePCMap& users=game->m_mapPCByJID;
        for (GamePCMap::iterator it=users.begin();it!=users.end();++it)
        {
            if (!it->second || !it->first || !it->second->GetCharID()) continue;
            char row[80];
            if (FAILED(StringCchPrintfA(row,ARRAYSIZE(row),"<u j=\"%lu\" c=\"%lu\"/>",it->first,it->second->GetCharID()))) return;
            query+=row;
        }
    }
    query+="'";
    if (!PostReward(player,op,code,qty,query)) Reply(player,op,0,NULL,0,0);
}

void Handle(CGObjPC* player, CMsg* msg)
{
    if (msg && msg->GetUnreadSize()==212) { Give(player,msg); return; }
    if (msg && msg->GetUnreadSize() != 5)
    {
        msg->SkipRemaining();
        return;
    }
    BYTE op=Box;
    DWORD arg=0;
    if (msg) *msg >> op >> arg;
    if ((op != List && op != History && op != Claim && op!=Box && op!=Receipts && op!=ClaimAll) ||
        (op==Box && arg!=0) || ((op == Claim || op==ClaimAll) ? arg == 0 || arg > 0x7FFFFFFF : arg > MaxHistoryPage)) return;
    AQ_ItemChest* job = AQ_ItemChest::Alloc();
    if (!job)
    {
        Reply(player,op,0,NULL,0,arg);
        return;
    }
    job->InitOwner();
    job->jid = GObj_Cast(player)->GetJID();
    job->charID = player->GetCharID();
    job->gameID = player->GetGameID();
    job->arg = arg;
    job->op = op;
    job->finished=job->uncertain=job->full=false;
    if (job->IsClaim() && !player->ChestFreeSlots(job->freeSlots))
    {
        job->ReturnToPool();
        Reply(player,op,0,NULL,0,arg);
        return;
    }
    job->count = 0;
    job->attempted = false;
    if (!GameDBJob_Post(job,1))
    {
        if ((op==Claim || op==ClaimAll) && player->m_nLockCount>0) player->SetAsyncQueryPending(0);
        Reply(player,op,0,NULL,0,arg);
    }
}

bool PurchaseToChest(CGObjPC* player, const GUID& key, DWORD package,
                     int own, int gift, int point, const std::string& items)
{
    char prefix[192];
    const DWORD jid=GObj_Cast(player)->GetJID();
    const GUID empty = {0};
    if (!jid || !player->GetCharID() || IsEqualGUID(key,empty) ||
        FAILED(StringCchPrintfA(prefix,ARRAYSIZE(prefix),
        "EXEC ItemChest.Deposit %lu,%lu,'%08lX-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X',%lu,%d,%d,%d,'",
        jid,player->GetCharID(),key.Data1,key.Data2,key.Data3,key.Data4[0],key.Data4[1],key.Data4[2],
        key.Data4[3],key.Data4[4],key.Data4[5],key.Data4[6],key.Data4[7],package,own,gift,point))) return false;
    AQ_ItemChest* job = AQ_ItemChest::Alloc();
    if (!job) return false;
    job->InitOwner();
    job->jid=jid;
    job->charID=player->GetCharID();
    job->gameID=player->GetGameID();
    job->op=Purchase;
    job->arg=0;
    job->count=0;
    job->attempted=false;
    job->paymentRejected=false;
    job->purchaseSQL=prefix;
    job->purchaseSQL+=items;
    job->purchaseSQL+='\'';
    int previousLocks=player->m_nLockCount;
    if (GameDBJob_Post(job,1)) return true;
    if (player->m_nLockCount>previousLocks) player->SetAsyncQueryPending(0);
    return false;
}

bool DeliverAtLogin(DWORD jid, DWORD charID)
{
    if (!g_pShardDB)
    {
        GameLog_Write(GLOG_ERR,"Chest","DeliverAtLogin char=%lu jid=%lu shardDB=NULL",charID,jid);
        return false;
    }
    char sql[192];
    if (FAILED(StringCchPrintfA(sql,ARRAYSIZE(sql),
        "SET NOCOUNT ON; IF OBJECT_ID('ItemChest.DeliverPending', 'P') IS NOT NULL EXEC ItemChest.DeliverPending %lu,%lu",
        jid,charID))) return false;
    SQLHSTMT statement = CDatabase::AllocStmt(g_pShardDB->GetSession(),0);
    if (!statement)
    {
        GameLog_Write(GLOG_ERR,"Chest","DeliverAtLogin char=%lu jid=%lu AllocStmt failed",charID,jid);
        return false;
    }
    const SQLRETURN rc = SQLExecDirect(statement,reinterpret_cast<SQLCHAR*>(sql),SQL_NTS);
    const bool execOk = SQL_SUCCEEDED(rc) || rc == SQL_NO_DATA;
    const SQLRETURN moreRc = execOk ? SQLMoreResults(statement) : SQL_ERROR;
    const bool ok = execOk && moreRc == SQL_NO_DATA;
    if (!ok)
    {
        SQLCHAR state[6];
        SQLCHAR message[256];
        SQLINTEGER error = 0;
        if (SQL_SUCCEEDED(SQLGetDiagRecA(SQL_HANDLE_STMT,statement,1,state,&error,message,sizeof(message),NULL)))
        {
            GameLog_Write(GLOG_ERR,"Chest","DeliverAtLogin char=%lu jid=%lu rc=%d moreRc=%d SQLSTATE=%s native=%ld msg=%s",
                          charID,jid,(int)rc,(int)moreRc,state,(long)error,message);
        }
        else
        {
            GameLog_Write(GLOG_ERR,"Chest","DeliverAtLogin char=%lu jid=%lu rc=%d moreRc=%d no diag",
                          charID,jid,(int)rc,(int)moreRc);
        }
    }
    SQLFreeHandle(SQL_HANDLE_STMT,statement);
    return ok;
}
}

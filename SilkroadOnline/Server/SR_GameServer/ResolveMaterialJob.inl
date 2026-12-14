// Included in MakeStuff.cpp. Only immutable scalar snapshots cross the task boundary.
namespace
{
using MaterialSQL::Change;
using MaterialSQL::Plan;

static bool Snapshot(CGObjPC* pc,int slot,int after,Change& c)
{
    CGItem* item=pc->m_Inventory.GetItem(slot);
    if (!item || !item->GetRecord() || item->GetRecord()->ID64<=0)
        return false;
    c.slot=slot;
    c.ref=item->GetRecord()->RefItemID;
    c.id=item->GetRecord()->ID64;
    c.serial=item->GetSerial();
    c.before=item->GetStockCount();
    c.after=after;
    return c.before>0;
}

static bool PlanOutput(CGObjPC* pc,Plan& plan,const std::string& code,int ref,int qty,int limit)
{
    // Simulate the first fitting stack, including outputs reserved earlier in this step.
    int empty=-1;
    for (int slot=13;slot<pc->m_Inventory.m_nSize && slot<255;++slot)
    {
        Plan::iterator p=plan.begin();
        while (p!=plan.end() && p->slot!=slot)
            ++p;
        if (p!=plan.end())
        {
            if (p->ref==ref && p->after<=limit-qty)
            {
                p->after+=qty;
                return true;
            }
            continue;
        }
        CGItem* item=pc->m_Inventory.GetItem(slot);
        if (!item)
        {
            if (empty<0)
                empty=slot;
        }
        else if (item->GetRecord() && item->GetRecord()->RefItemID==ref &&
                 item->GetStockCount()<=limit-qty && StrEqualNoCase(item->GetCodeName(),code.c_str()))
        {
            Change c;
            if (!Snapshot(pc,slot,item->GetStockCount()+qty,c))
                return false;
            plan.push_back(c);
            return true;
        }
    }
    if (empty<0)
        return false;
    Change c={empty,ref,0,qty,0,0};
    plan.push_back(c);
    return true;
}

class AQ_ResolveMaterial : public AQ_Base
{
    AQ_JOB_PARTS(AQ_ResolveMaterial)
public:
    DWORD actor,game,jid,step,source,count;
    bool attempted,done,committed;
    MAKESTUFF_RONDO_LOG log;
    MaterialSQL::Craft craft;
    BYTE kind,outputSlot;
    Plan plan;
    std::string sql;

    virtual void ReleaseId()
    {
        plan.clear();
        sql.clear();
        COverlapJob::ReleaseId();
    }

    CGObjPC* Player()
    {
        CGObjPC* pc=CGame::FindPCByCharID(actor);
        return pc && pc->GetGameID()==game && pc->GetJID()==jid ? pc : NULL;
    }

    virtual void OnPost()
    {
        CGObjPC* pc=Player();
        if (pc)
            pc->SetAsyncQueryPending(1);
    }

    virtual void OnUnpost()
    {
        CGObjPC* pc=Player();
        if (pc)
            pc->SetAsyncQueryPending(0);
    }

    bool Init(CGObjPC* pc,CGItem* item,DWORD slot,DWORD needed,DWORD index)
    {
        InitOwner();
        actor=pc->GetCharID();
        game=pc->GetGameID();
        jid=pc->GetJID();
        attempted=done=committed=false;
        kind=MAKESTUFF_KIND_RESOLVE_MATERIAL;
        craft=MaterialSQL::Craft();
        step=index;
        source=slot;
        count=item->GetStockCount();
        log.dwRefObjID=item->GetRefObjID();
        log.dwRondo=needed;
        plan.clear();
        for (int i=0;i<4;++i)
        {
            DWORD total,limit;
            std::string code;
            if (!ResolveMaterialCounts(item,i,count,code,total,limit) || !total)
                return false;
            const RefObjItem* ref=FindRefItem(code);
            if (!ref || ref->ID<=0 || (ref->TypeID & 2) || (ref->TypeID & 0x1C)!=0x0C)
                return false;
            log.adwCount[i]=total;
            log.astrName[i].assign(code.c_str()+(code.size()>=25 ? 25 : 0));
            while (total)
            {
                DWORD qty=total<limit ? total : limit;
                if (!PlanOutput(pc,plan,code,ref->ID,(int)qty,(int)limit))
                    return false;
                total-=qty;
            }
        }
        Change c;
        if (!Snapshot(pc,slot,0,c))
            return false;
        plan.push_back(c);
        MakeStuffStacks& stacks=GetRondoStacks(pc);
        for (size_t i=0;i<stacks.size() && needed;++i)
        {
            const PC_MAKESTUFF_ENTRY& e=stacks[i];
            if (!e.dw8)
                continue;
            DWORD take=needed<e.dw8 ? needed : e.dw8;
            if (!Snapshot(pc,e.dwSlot,e.dw8-take,c) || (DWORD)c.before!=e.dw8 ||
                (DWORD)pc->m_Inventory.GetItem(e.dwSlot)!=e.dw4)
                return false;
            plan.push_back(c);
            needed-=take;
        }
        return !needed && MaterialSQL::Build(actor,plan,sql);
    }

    WORD PostCraft(CGObjPC* pc,BYTE type,DWORD slot,DWORD cost,BYTE destination,
                   const MaterialSQL::Craft& details,Plan& changes)
    {
        InitOwner();
        actor=pc->GetCharID();
        game=pc->GetGameID();
        jid=pc->GetJID();
        attempted=done=committed=false;
        step=0;
        source=slot;
        count=1;
        kind=type;
        outputSlot=destination;
        craft=details;
        log.dwRondo=cost;
        plan.swap(changes);
        PC_MAKESTUFF_STATE& state=pc->m_MakeStuff;
        if (state.dw02 || !MaterialSQL::Build(actor,plan,sql,&craft))
        {
            ReturnToPool();
            return 2;
        }
        state.by01=kind;
        state.dw02=MATERIAL_PENDING;
        state.dw06=m_dwID;
        state.dw0A=1;
        state.dw0E=0;
        if (!GameDBJob_Post(this,1))
        {
            pc->SetAsyncQueryPending(0);
            return 2;
        }
        return 1;
    }

    // Only a complete result set with a terminal marker is authoritative.
    bool ReadResult(SQLHSTMT stmt)
    {
        SQLSMALLINT columns=0;
        if (!SQL_SUCCEEDED(SQLNumResultCols(stmt,&columns)) || columns!=3)
            return false;
        for (;;)
        {
            if (SQLFetch(stmt)!=SQL_SUCCESS)
                return false;
            SQLINTEGER slot=0,len=0;
            __int64 id=0,sn=0;
            if (SQLGetData(stmt,1,SQL_C_SLONG,&slot,sizeof(slot),&len)!=SQL_SUCCESS || len==SQL_NULL_DATA ||
                SQLGetData(stmt,2,SQL_C_SBIGINT,&id,sizeof(id),&len)!=SQL_SUCCESS || len==SQL_NULL_DATA ||
                SQLGetData(stmt,3,SQL_C_SBIGINT,&sn,sizeof(sn),&len)!=SQL_SUCCESS || len==SQL_NULL_DATA)
                return false;
            if (slot==-1 || slot==-2)
            {
                if (SQLFetch(stmt)!=SQL_NO_DATA || SQLMoreResults(stmt)!=SQL_NO_DATA)
                    return false;
                if (slot==-2)
                    return true;
                for (size_t i=0;i<plan.size();++i)
                    if (plan[i].id<=0)
                        return false;
                committed=true;
                return true;
            }
            size_t i=0;
            while (i<plan.size() && plan[i].slot!=slot)
                ++i;
            if (i==plan.size() || plan[i].id || id<=0)
                return false;
            plan[i].id=id;
            plan[i].serial=sn;
        }
    }

    virtual bool Execute()
    {
        if (attempted || !g_pShardDB)
            return false;
        attempted=true;
        SQLHSTMT stmt=CDatabase::AllocStmt(g_pShardDB->GetSession(),0);
        if (!stmt)
            return false;
        bool ok=SQL_SUCCEEDED(SQLExecDirect(stmt,(SQLCHAR*)sql.c_str(),SQL_NTS)) && ReadResult(stmt);
        SQLFreeHandle(SQL_HANDLE_STMT,stmt);
        return ok;
    }

    bool Publish(CGObjPC* pc)
    {
        PC_MAKESTUFF_STATE& state=pc->m_MakeStuff;
        if (kind==MAKESTUFF_KIND_RESOLVE_MATERIAL &&
            (step>=state.vecOwned.size() || !state.vecOwned[step] ||
            state.vecOwned[step]->dwSlot!=source || state.vecOwned[step]->dw8!=count))
            return false;
        for (size_t i=0;i<plan.size();++i)
        {
            const Change& c=plan[i];
            if (c.slot>=pc->m_Inventory.m_nSize)
                return false;
            if (!c.before)
            {
                if (pc->m_Inventory.GetItem(c.slot))
                    return false;
                continue;
            }
            if (craft.equipment==c.slot)
            {
                CGItem* equip=pc->m_Inventory.GetItem(c.slot);
                CInstanceItem* record=equip ? equip->GetRecord() : NULL;
                if (!record || !equip->IsEquip() || record->Data!=craft.durability ||
                    record->OptLevel!=craft.plus || record->MagParamNum!=craft.magic)
                    return false;
            }
            Change now;
            if (!Snapshot(pc,c.slot,0,now) || now.id!=c.id || now.serial!=c.serial ||
                now.ref!=c.ref || now.before!=c.before)
                return false;
        }

        // Allocate all new objects before changing any inventory slot.
        CDBTable* table=g_pShardDB->GetTable(4); // SHARDDB_TABLE_ITEMS (GObjPC.cpp)
        if (!table)
            return false;
        std::vector<CGItem*> created(plan.size(),(CGItem*)NULL);
        GOBJ_POSITION pos;
        DWORD world=*(DWORD*)pc->GetWorldID(&pos);
        for (size_t i=0;i<plan.size();++i)
        {
            const Change& c=plan[i];
            if (c.before)
                continue;
            CInstanceItem* r=(CInstanceItem*)table->CreateRecord();
            if (!r)
                goto Failed;
            r->InitData();
            r->ID64=c.id;
            r->Serial64=c.serial;
            r->RefItemID=c.ref;
            r->Data=c.after;
            r->OptLevel=craft.options[c.slot];
            r->ResolveRefObj();
            if (r->m_pRefObj)
                created[i]=GetSingleton_CGObjFactory()->CreateItem(r,world,0,0,1);
            if (!created[i])
            {
                table->FreeRecord(r);
                goto Failed;
            }
        }
        for (size_t i=0;i<plan.size();++i)
        {
            const Change& c=plan[i];
            if (created[i])
            {
                if (!pc->m_Inventory.SetItem(c.slot,created[i]))
                {
                    for (size_t j=0;j<i;++j)
                        if (created[j])
                            pc->m_Inventory.PopItem(plan[j].slot);
                    goto Failed;
                }
            }
        }
        for (size_t i=0;i<plan.size();++i)
        {
            const Change& c=plan[i];
            if (c.slot==(int)source && kind==MATERIAL_EQUIP)
                GetSingleton_CLogBuilder()->LogItem(pc,NULL,0x89,(BYTE)source,0xFF,log.dwRondo,0,NULL,NULL,0);
            if (c.slot==(int)source && kind==MAKESTUFF_KIND_COMPOUND)
                GetSingleton_CLogBuilder()->LogItem(pc,NULL,LOG_ITEM_COMPOUND,outputSlot,0xFF,c.ref,0,NULL,NULL,0);
            STORAGE_UPDATE u;
            u.m_pPC=u.m_pPC2=pc;
            u.m_dw30=u.m_dwOwnerID=game;
            u.m_by08=4;
            u.m_nItemSerial=c.serial;
            if (!c.before)
            {
                u.m_byOperation=14;
                u.m_bySlot=(BYTE)c.slot;
                u.m_wCount=(WORD)c.after;
                GetSingleton_CLogBuilder()->LogStorageUpdate(&u);
                pc->SendStorageUpdate(game,&u);
            }
            else if (!c.after)
            {
                u.m_byOperation=15;
                u.m_bySrcSlot=(BYTE)c.slot;
                u.m_wCount=(WORD)c.before;
                u.m_adwParam[1]=c.ref;
                pc->m_Inventory.RemoveItemByUpdate(&u,0);
                pc->SendStorageUpdate(game,&u);
            }
            else
            {
                pc->m_Inventory.GetItem(c.slot)->SetStockCount(c.after);
                pc->SendItemChange(NULL,(BYTE)c.slot,8,0,0);
            }
        }
        if (kind==MATERIAL_EQUIP)
        {
            CMsg* ack=pc->AllocMsgForPeer(MSG_RESOLVE_EQUIP_ACK);
            if (!ack)
                return false;
            BYTE success=1;
            ack->WriteBytes(&success,1);
            pc->SendMsgToPeer(ack);
            return true;
        }
        if (kind==MAKESTUFF_KIND_RESOLVE_MATERIAL)
        {
            state.vecOwned[step]->dw8=0;
            state.vecOwned[step]->dw4=0;
            GetSingleton_CLogBuilder()->LogItem(pc,NULL,LOG_ITEM_RESOLVE,0xFF,0xFF,count,0,
                                                (CGItem*)&log,log.astrName,0);
        }
        CMsg* msg=pc->AllocMsgForPeer(MSG_MAKESTUFF_ACK);
        if (!msg)
            return false;
        BYTE result=1,op=2,slot=(BYTE)source;
        msg->WriteBytes(&result,1);
        msg->WriteBytes(&op,1);
        msg->WriteBytes(&slot,1);
        msg->WriteBytes(&count,4);
        pc->SendMsgToPeer(msg);
        return true;
Failed:
        for (size_t i=0;i<created.size();++i)
            if (created[i])
                GetSingleton_CGame()->RemoveObject(GObj_Cast(created[i]));
        return false;
    }

    bool Finish(bool known)
    {
        if (done)
            return true;
        done=true;
        CGObjPC* pc=Player();
        if (!pc)
            return true;
        PC_MAKESTUFF_STATE& state=pc->m_MakeStuff;
        if (!MaterialPending(state) || state.by01!=kind || state.dw06!=m_dwID)
        {
            if (!known || committed)
                pc->Disconnect(4);
            return true;
        }
        bool cancel=state.dw02==MATERIAL_CANCEL;
        bool ok=known && committed && Publish(pc);
        if (!ok || cancel || step+1>=state.dw0A)
        {
            state.Reset();
            if (kind==MAKESTUFF_KIND_RESOLVE_MATERIAL)
                pc->SetCharacterState(CHAR_STATE_MAKESTUFF,0);
        }
        else
        {
            state.dw0E=step+1;
            state.dw06=0;
            state.dw02=1;
        }
        OnUnpost();
        if (!known || (committed && !ok))
        {
            LogPrintf(0x2000000,"Material reconciliation needed char=%u slot=%u",actor,source);
            pc->Disconnect(4);
        }
        else if (!ok && kind==MATERIAL_EQUIP)
            pc->SendError(MSG_RESOLVE_EQUIP_ACK,2);
        else if (!ok)
            pc->SendError(step ? MSG_MAKESTUFF_STEP_ERR : MSG_MAKESTUFF_ACK,2);
        else if (cancel && kind!=MATERIAL_EQUIP)
        {
            CMsg* msg=pc->AllocMsgForPeer(MSG_MAKESTUFF_ACK);
            if (msg)
            {
                BYTE ack[2]={1,1};
                msg->WriteBytes(ack,2);
                pc->SendMsgToPeer(msg);
            }
        }
        return true;
    }
    virtual bool OnComplete() { return Finish(true); }
    virtual bool OnFail() { return Finish(false); }
};
AQ_JOB_POOL(AQ_ResolveMaterial);
}

// Included in Enchant_Reinforce.cpp. DB thread never dereferences game objects.
class AQ_Wheel : public AQ_Base
{
    AQ_JOB_PARTS(AQ_Wheel)
public:
    Wheel::Snapshot data;
    Wheel::Detail detail;
    DWORD jid,session;
    bool attempted,locked,finished,uncertain;
    CGObjPC* Player()
    {
        CGObjPC* pc=CGame::FindPCByJID(jid);
        return pc && pc->GetGameID()==session && pc->GetCharID()==data.character ? pc : NULL;
    }
    virtual void OnPost()
    {
        CGObjPC* pc=Player();
        locked=pc!=NULL;
        if(pc) pc->SetAsyncQueryPending(1);
    }
    virtual void OnUnpost()
    {
        if(!locked) return;
        locked=false;
        CGObjPC* pc=Player();
        if(pc) pc->SetAsyncQueryPending(0);
    }
    virtual bool Execute()
    {
        if(attempted || !g_pShardDB) return false;
        attempted=true;
        std::string sql=data.Command();
        SQLHSTMT st=CDatabase::AllocStmt(g_pShardDB->GetSession(),0);
        if(!st) return false;
        uncertain=true;
        SQLINTEGER result=-1,len=0;
        bool ok=SQL_SUCCEEDED(SQLExecDirect(st,(SQLCHAR*)sql.c_str(),SQL_NTS)) &&
            SQL_SUCCEEDED(SQLFetch(st)) &&
            SQL_SUCCEEDED(SQLGetData(st,1,SQL_C_SLONG,&result,sizeof(result),&len)) &&
            len==sizeof(result) && SQLFetch(st)==SQL_NO_DATA;
        SQLFreeHandle(SQL_HANDLE_STMT,st);
        if(ok && result==0) uncertain=false;
        return ok && result==1;
    }
    virtual bool OnFail()
    {
        if(finished) return true;
        finished=true;
        CGObjPC* pc=Player();
        OnUnpost();
        if(pc)
        {
            pc->SendError(MSG_STONE_ENCHANT_ACK,Wheel::Rejected);
            if(uncertain) pc->Disconnect(4);
        }
        return true;
    }
    virtual bool OnComplete()
    {
        if(finished) return true;
        CGObjPC* pc=Player();
        if(!pc) { finished=true; OnUnpost(); return true; }
        CGItem* target=pc->GetInventoryItem(data.slot);
        CGItem* stone=pc->GetInventoryItem(data.stone);
        CInstanceItem* rec=target ? target->GetRecord() : NULL;
        if(!rec || !stone || rec->ID64!=data.id || rec->Serial64!=data.serial ||
            stone->GetRecord()->ID64!=data.stoneID || stone->GetRecord()->Serial64!=data.stoneSerial ||
            (unsigned)stone->GetStockCount()!=data.stock || rec->MagParamNum!=data.old.count ||
            memcmp(rec->MagParam,data.old.rows,data.old.count*sizeof(__int64))) return OnFail();
        finished=true;
        for(int i=0;i<12;++i) rec->SetMagParam(i,data.next.rows[i]);
        DBRecord_SetColumn(rec,CInstanceItem::s_TableInfo,rec->MagParamNum,data.next.count,5);
        static_cast<CGItemEquip*>(target)->UpdateStats(0);
        GetSingleton_CLogBuilder()->LogItem(pc,NULL,0x82,(BYTE)data.slot,0xFF,data.stoneRef,0,NULL,NULL,0);
        if(data.stock==1)
        {
            STORAGE_UPDATE u;
            u.m_byOperation=0x0F;
            u.m_bySrcSlot=(BYTE)data.stone;
            u.m_by08=4;
            u.m_wCount=1;
            u.m_pPC=u.m_pPC2=pc;
            u.m_adwParam[1]=data.stoneRef;
            u.m_nItemSerial=stone->GetSerial();
            pc->m_Inventory.RemoveItem((BYTE)data.stone);
            pc->SendStorageUpdate(session,&u);
        }
        else
        {
            stone->SetStockCount(data.stock-1);
            pc->SendItemChange(NULL,(BYTE)data.stone,8,0,0);
        }
        CMsg* msg=pc->AllocMsgForPeer(MSG_STONE_ENCHANT_ACK);
        if(!msg) { OnUnpost(); pc->Disconnect(4); return true; }
        BYTE head[]={1,2,1,detail.mode};
        msg->WriteBytes(head,sizeof(head));
        if(detail.mode==2)
        {
            WORD len=(WORD)strlen(detail.name);
            msg->WriteBytes(&len,2);
            msg->WriteBytes(detail.name,len);
            msg->WriteBytes(&detail.before,4);
            msg->WriteBytes(&detail.after,4);
        }
        CMsgStream& stream=PCDataStream_Attach(msg);
        stream.Write<BYTE>((BYTE)data.slot);
        target->WriteToStream(&stream,1);
        stream.Detach(msg);
        pc->SendMsgToPeer(msg);
        OnUnpost();
        return true;
    }
};
AQ_JOB_POOL(AQ_Wheel);

bool QueueWheel(CGObjPC* pc,CWheelEnchant* op)
{
    PC_MAKESTUFF_ENTRY* entries=op->GetEntries();
    CGItem* target=(CGItem*)entries[0].dw4;
    CGItem* stone=(CGItem*)entries[1].dw4;
    CInstanceItem* rec=target->GetRecord();
    if(!rec->ID64 || !stone->GetRecord()->ID64 || rec->ID64==stone->GetRecord()->ID64) return false;
    AQ_Wheel* job=AQ_Wheel::Alloc();
    if(!job) return false;
    job->InitOwner();
    job->attempted=job->finished=job->locked=job->uncertain=false;
    job->jid=GObj_Cast(pc)->GetJID();
    job->session=pc->GetGameID();
    job->detail=op->detail;
    Wheel::Snapshot& d=job->data;
    d.character=pc->GetCharID();
    d.slot=entries[0].dwSlot;
    d.stone=entries[1].dwSlot;
    d.id=rec->ID64;
    d.serial=rec->Serial64;
    d.ref=target->GetRefObjID();
    d.stoneID=stone->GetRecord()->ID64;
    d.stoneSerial=stone->GetRecord()->Serial64;
    d.stoneRef=stone->GetRefObjID();
    d.stock=stone->GetStockCount();
    d.old.count=rec->MagParamNum;
    memcpy(d.old.rows,rec->MagParam,sizeof(d.old.rows));
    d.next=op->result;
    const int locks=pc->m_nLockCount;
    if(GameDBJob_Post(job,1)) return true;
    // A failed post may already have returned job to the pool.
    if(pc->m_nLockCount>locks) pc->SetAsyncQueryPending(0);
    return false;
}

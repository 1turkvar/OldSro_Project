// Included inside the macro handler namespace. Only the game thread touches macroPlayers.
struct SettingRow
{
    BYTE key, data[916];
    WORD size;
};
bool ValidSetting(const SettingRow& r)
{
    using namespace SroMacro;
    if(!r.key)
    {
        Profile p;
        if(r.size!=sizeof(p)+1 || r.data[sizeof(p)]>1) return false;
        memcpy(&p,r.data,sizeof(p));
        return Valid(p);
    }
    if(r.key==Visibility) return r.size==1 && r.data[0]<4;
    if(r.key==MapSettings) return r.size==876;
    if(r.key==FilterSettings) return r.size==40;
    return r.key>=FirstArea && r.key<EndArea && (r.size==0 || r.size==916);
}

void SettingsReply(CGObjPC* pc,MacroSession& s,BYTE op,BYTE feature,bool ok,const SettingRow* row)
{
    using namespace SroMacro;
    CMsg* m=pc->AllocMsgForPeer(Answer);
    if(!m) return;
    WORD status=ok?1:2;
    *m << op << feature << status;
    if(op>=SeedSetting)
    {
        DWORD gid=pc->GetGameID();
        *m << gid;
        if(ok && row && row->size) m->WriteBytes(row->data,row->size);
    }
    else if(ok && op==Toggle) *m << BYTE(s.active&1);
    else if(ok && op==Sync)
    {
        *m << s.active;
        if(s.version==1)
        {
            LegacyProfile old;
            ExportLegacy(old,s.profile);
            m->WriteBytes(&old,sizeof(old));
        }
        else m->WriteBytes(&s.profile,sizeof(s.profile));
    }
    pc->SendMsgToPeer(m);
}

class AQ_PlayerSettings : public AQ_Base
{
    AQ_JOB_PARTS(AQ_PlayerSettings)
public:
    DWORD actor,gid;
    BYTE op,feature;
    bool attempted,done;
    SettingRow input;
    BYTE hunt[876];
    bool hasMap;
    std::vector<SettingRow> rows;
    virtual void ReleaseId(){rows.clear();COverlapJob::ReleaseId();}
    virtual void OnPost(){}
    virtual void OnUnpost(){}
    virtual bool Execute()
    {
        if(attempted || !g_pShardDB) return false;
        attempted=true;
        SQLHSTMT stmt=CDatabase::AllocStmt(g_pShardDB->GetSession(),0);
        if(!stmt) return false;
        char query[2700];
        const int save=op!=SroMacro::SeedSetting && op!=SroMacro::Sync;
        int n=sprintf_s(query,sizeof(query),"EXEC dbo._OldSroSettingsApply %lu,%u,%d,0x",actor,unsigned(input.key),save);
        const char digits[]="0123456789ABCDEF";
        for(int i=0;i<input.size;++i)
        {
            query[n++]=digits[input.data[i]>>4];
            query[n++]=digits[input.data[i]&15];
        }
        if(hasMap)
        {
            query[n++]=','; query[n++]='0'; query[n++]='x';
            for(int j=0;j<sizeof(hunt);++j)
            {
                query[n++]=digits[hunt[j]>>4];
                query[n++]=digits[hunt[j]&15];
            }
        }
        query[n]=0;
        SQLRETURN rc=SQLExecDirectA(stmt,(SQLCHAR*)query,SQL_NTS);
        while(SQL_SUCCEEDED(rc))
        {
            rc=SQLFetch(stmt);
            if(!SQL_SUCCEEDED(rc)) break;
            SettingRow r={0};
            SQLINTEGER len=0;
            if(SQLGetData(stmt,1,SQL_C_UTINYINT,&r.key,1,&len)!=SQL_SUCCESS || len!=1 ||
               SQLGetData(stmt,2,SQL_C_BINARY,r.data,sizeof(r.data),&len)!=SQL_SUCCESS ||
               len<0 || len>sizeof(r.data)) {rc=SQL_ERROR;break;}
            r.size=(WORD)len;
            if(!ValidSetting(r) || (rows.empty()?r.key!=input.key:
                (op!=SroMacro::Sync || r.key<2 || r.key<=rows.back().key)))
                {rc=SQL_ERROR;break;}
            rows.push_back(r);
        }
        bool ok=rc==SQL_NO_DATA && !rows.empty() && SQLMoreResults(stmt)==SQL_NO_DATA;
        SQLFreeHandle(SQL_HANDLE_STMT,stmt);
        return ok;
    }
    bool Finish(bool ok)
    {
        using namespace SroMacro;
        if(done) return true;
        done=true;
        if(!ok) LogPrintf(0x2000000,"Settings SQL failed CharID=%u key=%u",actor,input.key);
        CGObjPC* pc=CGame::FindPCByCharID(actor);
        if(!pc || pc->GetGameID()!=gid) return true;
        std::map<CGObjPC*,MacroSession>::iterator it=macroPlayers.find(pc);
        if(it==macroPlayers.end() || it->second.owner!=actor || it->second.gid!=gid) return true;
        MacroSession& s=it->second;
        s.busy[input.key]=false;
        if(ok && !input.key)
        {
            memcpy(&s.profile,rows[0].data,sizeof(Profile));
            s.active=(s.active&6)|rows[0].data[sizeof(Profile)];
            s.loaded=true;
            for(size_t i=1;i<rows.size();++i)
                SettingsReply(pc,s,SeedSetting,rows[i].key,true,&rows[i]);
        }
        SettingsReply(pc,s,op,feature,ok,ok?&rows[0]:NULL);
        return true;
    }
    virtual bool OnComplete(){return Finish(true);}
    virtual bool OnFail(){return Finish(false);}
};
AQ_JOB_POOL(AQ_PlayerSettings);

bool QueueSetting(CGObjPC* pc,MacroSession& s,BYTE op,BYTE feature,const SettingRow& r,const BYTE* map=NULL)
{
    if(!ValidSetting(r) || s.busy[r.key]) return false;
    AQ_PlayerSettings* q=AQ_PlayerSettings::Alloc();
    if(!q) return false;
    q->InitOwner();q->actor=s.owner;q->gid=s.gid;
    q->op=op;q->feature=feature;q->input=r;q->attempted=q->done=false;
    q->hasMap=map!=NULL;
    if(map) memcpy(q->hunt,map,sizeof(q->hunt));
    s.busy[r.key]=true;
    if(GameDBJob_Post(q,1)) return true;
    s.busy[r.key]=false;
    return false;
}

bool QueueProfile(CGObjPC* pc,MacroSession& s,BYTE op,BYTE feature,const SroMacro::Profile& p,BYTE enabled,const BYTE* map=NULL)
{
    SettingRow r={0};
    r.size=sizeof(p)+1;
    memcpy(r.data,&p,sizeof(p));
    r.data[sizeof(p)]=enabled;
    return QueueSetting(pc,s,op,feature,r,map);
}

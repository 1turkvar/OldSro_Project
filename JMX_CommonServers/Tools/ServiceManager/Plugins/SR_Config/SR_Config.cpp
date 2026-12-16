#include "../../../../../SilkroadOnline/Server/ServerCommon/LevelProfileFile.h"
#include "Tools/ServiceManager/Framework/ISMPlugin.h"
#include <commctrl.h>
#include "ConfigStore.h"
#include "resource.h"

using namespace ConfigStore;

class CSR_Config : public ISMPlugin
{
    HWND window;
    ISMServerArchitecture* arch;
    sSMCSetting* settings;
    std::string path;
    Snapshot data;
    int first,limit;
    bool loaded;
    bool levels;
    LevelLimits::Profile saved,draft,active;
    std::string directory;
    bool LevelAllowed() const { return Allowed() && settings->bySecurityGroup==1; }
    bool Dirty() const
    {
        return memcmp(saved.value,draft.value,sizeof(saved.value))!=0;
    }
    void RenderLevel(int i)
    {
        char current[48],details[150];
        const LevelLimits::Spec& spec=LevelLimits::specs[i];
        sprintf_s(current,sizeof(current),"%d -> %d",saved.value[i],draft.value[i]);
        sprintf_s(details,sizeof(details),"Published %d   |   range %d - %d   |   default %d",
            active.value[i],spec.low,spec.high,spec.initial);
        ListView_SetItemText(Rows(),i,1,current);
        ListView_SetItemText(Rows(),i,2,details);
    }
    void LevelState()
    {
        EnableWindow(GetDlgItem(window,IDC_LIMIT_SAVE),loaded && Dirty() && draft.Valid());
        EnableWindow(GetDlgItem(window,IDC_LIMIT_PUBLISH),loaded && !Dirty() && saved.revision>0 && saved.revision>=active.revision &&
            saved.Digest()!=active.Digest());
        char status[512];
        sprintf_s(status,sizeof(status),"SQL v%d -> draft   |   Published v%d   |   EU at cap %d   |   %s%s",
            saved.revision,active.revision,draft.EuropeanLimit(draft.value[LevelLimits::Player]),
            !draft.Valid()?"Check skill <= mastery <= player, pet, academy and teleport ranges.":
            Dirty()?"Preview with Save all.":saved.revision && saved.Digest()!=active.Digest()?"Offline publish required.":"Restart both servers after publishing.",
            draft.value[LevelLimits::Association]>draft.value[LevelLimits::Player]?" Association unreachable.":"");
        Text(IDC_STATUS,status);
    }
    bool QueryLevels()
    {
        Database db;
        int impact[6];
        if(!LevelAllowed() || !LevelLimits::Read(directory,active))
        {
            Text(IDC_STATUS,"Check group 1 and Server_Bin profile integrity.");
            return false;
        }
        const bool editable=db.Open() && db.Levels(0,saved,impact);
        if(!editable) saved=active;
        draft=saved;
        first=0;
        limit=LevelLimits::Count;
        for(int i=0;i<limit;++i)
        {
            LVITEMA row={0};
            row.mask=LVIF_TEXT;
            row.iItem=i;
            row.pszText=const_cast<char*>(LevelLimits::specs[i].label);
            if(ListView_InsertItem(Rows(),&row)!=i){ Clear(); return false; }
            RenderLevel(i);
        }
        const char* fixed[][3]={
            {"EXP technical ceiling","140","Reference only. Player profiles stop at 120."},
            {"Guild mail","3 / 4","Guild level, member / general mail"},
            {"Academy honor","30","Entry level, independent of graduation"},
            {"Trade cargo","20 - 140","Historical level used for cargo calculation"},
            {"Job fee base","20","Independent of job admission"},
            {"COS / mercenary","5 / 3","Owner / guild requirement, type dependent"},
            {"Event limits","110","Winter 2009 / summon scroll rules"},
            {"Gate / quest / item","Per data","Content-specific requirements stay unchanged"}
        };
        for(int j=0;j<(int)(sizeof(fixed)/sizeof(fixed[0]));++j)
        {
            LVITEMA row={0};
            row.mask=LVIF_TEXT;
            row.iItem=limit+j;
            row.pszText=const_cast<char*>(fixed[j][0]);
            int item=ListView_InsertItem(Rows(),&row);
            if(item<0) break;
            ListView_SetItemText(Rows(),item,1,const_cast<char*>(fixed[j][1]));
            ListView_SetItemText(Rows(),item,2,const_cast<char*>(fixed[j][2]));
        }
        loaded=editable;
        if(editable) LevelState();
        else Text(IDC_STATUS,"Published values only. Check Windows SQL access, references and LevelLimits.sql installation.");
        return editable;
    }
    void Stage(int i,const char* text)
    {
        int n;
        const LevelLimits::Spec& spec=LevelLimits::specs[i];
        if(!LevelAllowed() || !Number(text,n) || n<spec.low || n>spec.high)
        {
            Text(IDC_STATUS,"Invalid number, range or permission.");
            return;
        }
        draft.value[i]=n;
        RenderLevel(i);
        Select();
        LevelState();
    }
    void CommitLevels(bool publish)
    {
        if(!loaded || !levels || !LevelAllowed() || !draft.Valid() || publish==Dirty() ||
           (publish && (saved.revision<=0 || saved.revision<active.revision))) return;
        Database db;
        int counts[6];
        LevelLimits::Profile proposal=draft;
        if(!db.Open() || !db.Levels(1,proposal,counts))
        {
            Text(IDC_STATUS,"Preview failed. Check SQL data, permissions and revision. Query again.");
            return;
        }
        char prompt[2304];
        int used=sprintf_s(prompt,sizeof(prompt),"%s v%d\n",publish?"Publish saved":"Save changes based on",saved.revision);
        for(int i=0;i<LevelLimits::Count;++i)
        {
            int before=publish?active.value[i]:saved.value[i];
            if(before!=proposal.value[i])
                used+=sprintf_s(prompt+used,sizeof(prompt)-used,"%s   %d -> %d\n",
                    LevelLimits::specs[i].label,before,proposal.value[i]);
        }
        sprintf_s(prompt+used,sizeof(prompt)-used,
            "\nAbove limits: characters %d, mastery rows %d, COS (all) %d, skill references %d, jobs %d, guilds %d.\n"
            "No character data will be changed.\n%s",counts[0],counts[1],counts[2],counts[3],counts[4],counts[5],
            publish?"Stop both servers first. Distribute Server_Bin\\LevelLimits.dat with the matching client before restart.":"Save to SQL history only?");
        if(MessageBoxA(window,prompt,"Level & Mastery Limits",MB_YESNO|MB_DEFBUTTON2|MB_ICONWARNING)!=IDYES) return;
        if(!loaded || !levels || !LevelAllowed() || proposal.revision!=draft.revision ||
           memcmp(proposal.value,draft.value,sizeof(draft.value))!=0) return;
        LevelLimits::Guard guard;
        LevelLimits::Profile check;
        if(publish && (!guard.Open(directory,true) || !LevelLimits::Read(directory,check) ||
            check.Digest()!=active.Digest()))
        {
            Text(IDC_STATUS,"Profile locked or changed. Stop GameServer and ShardManager and query again.");
            return;
        }
        int verified[6];
        if(!db.Levels(publish?3:2,proposal,verified) ||
           memcmp(proposal.value,draft.value,sizeof(draft.value))!=0 ||
           (publish && (proposal.Digest()!=draft.Digest() || memcmp(counts,verified,sizeof(counts))!=0 ||
            !LevelLimits::Publish(directory,proposal))))
        {
            Text(IDC_STATUS,"Not confirmed. Check revision, references, characters above cap and file access. Query again.");
            return;
        }
        if(Query() && publish)
            Text(IDC_STATUS,"Published. Distribute LevelLimits.dat with the client, then restart ShardManager and GameServer.");
    }
    bool Allowed() const
    {
        return settings && settings->bLoggedIn && arch && arch->HasPermission("SMC_Plugin_SR_Config");
    }
    void Text(int id,const char* s){SetDlgItemTextA(window,id,s);}
    HWND Rows(){return GetDlgItem(window,IDC_ROWS);}
    int Selected()
    {
        int row=ListView_GetNextItem(Rows(),-1,LVNI_SELECTED);
        return loaded && row>=0 && first+row<limit ? first+row : -1;
    }
    void Select()
    {
        int i=Selected();
        if(levels && i>=0)
        {
            SetDlgItemInt(window,IDC_CURRENT,draft.value[i],FALSE);
            Text(IDC_NEW,"");
            EnableWindow(GetDlgItem(window,IDC_UPDATE),TRUE);
            EnableWindow(GetDlgItem(window,IDC_NEW),TRUE);
            Text(IDC_HELP_TEXT,"Saved -> draft. Stage each field, then Save all. Query or Clear discards unsaved values.");
            return;
        }
        Text(IDC_CURRENT,i<0?"":data.value[i].c_str());
        Text(IDC_NEW,"");
        EnableWindow(GetDlgItem(window,IDC_UPDATE),i>=0);
        EnableWindow(GetDlgItem(window,IDC_NEW),i>=0);
        char help[256]="";
        if(i>=0)
            sprintf_s(help,sizeof(help),"%s  |  %d to %d%s",fields[i].description,
                fields[i].minimum,fields[i].maximum,i>=SQL_COUNT?"  |  100 = 1x":"");
        Text(IDC_HELP_TEXT,help);
    }
    void Clear()
    {
        loaded=false;
        levels=SendDlgItemMessageA(window,IDC_SOURCE,CB_GETCURSEL,0,0)==2;
        ShowWindow(GetDlgItem(window,IDC_LIMIT_SAVE),levels?SW_SHOW:SW_HIDE);
        ShowWindow(GetDlgItem(window,IDC_LIMIT_PUBLISH),levels?SW_SHOW:SW_HIDE);
        EnableWindow(GetDlgItem(window,IDC_LIMIT_SAVE),FALSE);
        EnableWindow(GetDlgItem(window,IDC_LIMIT_PUBLISH),FALSE);
        Text(IDC_UPDATE,levels?"Stage":"Update");
        ListView_DeleteAllItems(Rows());
        data=Snapshot();
        Select();
        Text(IDC_STATUS,"Choose a local source and press Query. Changes require a server restart.");
    }
    bool Query()
    {
        Clear();
        if(!Allowed()){Text(IDC_STATUS,"Permission denied.");return false;}
        if(levels) return QueryLevels();
        const bool sql=SendDlgItemMessageA(window,IDC_SOURCE,CB_GETCURSEL,0,0)==0;
        first=sql?0:SQL_COUNT;
        limit=sql?SQL_COUNT:COUNT;
        if(sql)
        {
            Database db;
            if(!db.Open() || !db.Load(data))
            {
                Text(IDC_STATUS,"Cannot read SRO_VT_SHARD. Check local Windows SQL access and the eight INT32 settings.");
                return false;
            }
        }
        else if(!LoadFile(path.c_str(),data))
        {
            Text(IDC_STATUS,"Cannot read four unique rates in the SR_GameServer section of Server_Bin\\server.cfg.");
            return false;
        }
        for(int i=first;i<limit;++i)
        {
            LVITEMA row={0};
            row.mask=LVIF_TEXT;
            row.iItem=i-first;
            row.pszText=const_cast<char*>(fields[i].name);
            ListView_InsertItem(Rows(),&row);
            ListView_SetItemText(Rows(),row.iItem,1,const_cast<char*>(data.value[i].c_str()));
            ListView_SetItemText(Rows(),row.iItem,2,const_cast<char*>(fields[i].description));
        }
        loaded=true;
        Text(IDC_STATUS,sql?"Local SQL Server  |  SRO_VT_SHARD.dbo._RefShardContentConfig  |  Select a setting.":"Local Server_Bin\\server.cfg  |  SR_GameServer  |  Select a rate.");
        return true;
    }
    void Save()
    {
        const int index=Selected();
        if(index<0 || !Allowed()) return;
        char text[32];
        GetDlgItemTextA(window,IDC_NEW,text,sizeof(text));
        if(levels){Stage(index,text);return;}
        if(!Valid(data,index,text))
        {
            Text(IDC_STATUS,"Invalid integer or range. Trade scale limits must increase from 1 to 5.");
            return;
        }
        if(data.value[index]==text){Text(IDC_STATUS,"Value is unchanged.");return;}
        char question[320];
        sprintf_s(question,sizeof(question),"Update %s in %s?\n\n%s  ->  %s\n\nApplies on restart.",
            fields[index].name,index<SQL_COUNT?"local SRO_VT_SHARD":"local server.cfg",data.value[index].c_str(),text);
        if(MessageBoxA(window,question,"SR_Config",MB_YESNO|MB_ICONQUESTION|MB_DEFBUTTON2)!=IDYES ||
           !Allowed() || Selected()!=index) return;
        bool saved=false;
        if(index<SQL_COUNT)
        {
            Database db;
            saved=db.Open() && db.Save(data,index,text);
        }
        else saved=SaveFile(path.c_str(),data,index,text);
        if(!saved)
        {
            Clear();
            Text(IDC_STATUS,"Update not confirmed. Check permissions, locks and changed values. Query before retrying.");
            return;
        }
        if(Query() && data.value[index]==text)
            Text(IDC_STATUS,index<SQL_COUNT?"SQL value verified. Restart ShardManager and GameServer to apply.":"File verified. Backup saved beside server.cfg. Restart GameServer to apply.");
        else Text(IDC_STATUS,"Saved, but readback differs or failed. Query again before editing.");
    }
    void Init()
    {
        SendDlgItemMessageA(window,IDC_SOURCE,CB_ADDSTRING,0,(LPARAM)"Local shard - Trade (SQL)");
        SendDlgItemMessageA(window,IDC_SOURCE,CB_ADDSTRING,0,(LPARAM)"Local GameServer - Rates (file)");
        SendDlgItemMessageA(window,IDC_SOURCE,CB_ADDSTRING,0,(LPARAM)"Level & Mastery Limits");
        SendDlgItemMessageA(window,IDC_SOURCE,CB_SETCURSEL,0,0);
        SendDlgItemMessageA(window,IDC_NEW,EM_SETLIMITTEXT,11,0);
        ListView_SetExtendedListViewStyle(Rows(),LVS_EX_FULLROWSELECT|LVS_EX_GRIDLINES);
        const char* names[]={"Config name","Current","Description"};
        const int widths[]={207,85,300};
        for(int i=0;i<3;++i)
        {
            LVCOLUMNA col={0};
            col.mask=LVCF_TEXT|LVCF_WIDTH;
            col.pszText=const_cast<char*>(names[i]);
            col.cx=widths[i];
            ListView_InsertColumn(Rows(),i,&col);
        }
        Clear();
    }
    static INT_PTR CALLBACK Dialog(HWND h,UINT m,WPARAM w,LPARAM l)
    {
        CSR_Config* self=(CSR_Config*)GetWindowLongPtrA(h,DWLP_USER);
        if(m==WM_INITDIALOG)
        {
            self=(CSR_Config*)l;
            SetWindowLongPtrA(h,DWLP_USER,(LONG_PTR)self);
            self->window=h;
            self->Init();
            return TRUE;
        }
        if(!self) return FALSE;
        if(m==WM_NCDESTROY)
        {
            SetWindowLongPtrA(h,DWLP_USER,0);
            self->window=NULL;
        }
        else if(m==WM_NOTIFY && ((NMHDR*)l)->idFrom==IDC_ROWS && ((NMHDR*)l)->code==LVN_ITEMCHANGED)
            self->Select();
        else if(m==WM_COMMAND)
        {
            if(LOWORD(w)==IDC_SOURCE && HIWORD(w)==CBN_SELCHANGE) self->Clear();
            else if(LOWORD(w)==IDC_CLEAR) self->Clear();
            else if(LOWORD(w)==IDC_QUERY) self->Query();
            else if(LOWORD(w)==IDC_LIMIT_SAVE) self->CommitLevels(false);
            else if(LOWORD(w)==IDC_LIMIT_PUBLISH) self->CommitLevels(true);
            else if(LOWORD(w)==IDC_UPDATE) self->Save();
            else return FALSE;
            return TRUE;
        }
        return FALSE;
    }
public:
    CSR_Config():window(NULL),arch(NULL),settings(NULL),first(0),limit(0),loaded(false),levels(false){}
    virtual bool Create(sPluginCreateInfo* info)
    {
        if(window || !info || info->dwReserved || !info->pszName || !info->hPlugin ||
           !info->hParent || !info->pArch || !info->pSetting) return false;
        arch=info->pArch;
        settings=info->pSetting;
        if(!Allowed()) return false;
        directory=std::string(settings->szCurrentDir)+"\\..\\Server_Bin\\";
        path=std::string(settings->szCurrentDir)+"\\..\\Server_Bin\\server.cfg";
        INITCOMMONCONTROLSEX init={sizeof(init),ICC_LISTVIEW_CLASSES};
        if(!InitCommonControlsEx(&init) ||
           !CreateDialogParamA(info->hPlugin,MAKEINTRESOURCEA(IDD_CONFIG),info->hParent,Dialog,(LPARAM)this)) return false;
        strcpy_s(info->pszName,MAX_PATH,"SR_Config");
        info->pPlugin=this;
        ShowWindow(window,SW_SHOW);
        return true;
    }
    virtual void Destroy(){if(window) DestroyWindow(window);}
    virtual HWND GetHWnd(){return window;}
    virtual bool OnMsg(CMsg*,ServerFramework::CMassiveMsg*){return false;}
};

static CSR_Config plugin;
__declspec(dllexport) bool __cdecl CreatePlugin(sPluginCreateInfo* info)
{
    return plugin.Create(info);
}

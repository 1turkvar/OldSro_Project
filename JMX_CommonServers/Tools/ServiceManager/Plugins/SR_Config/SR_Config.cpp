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
        ListView_DeleteAllItems(Rows());
        data=Snapshot();
        Select();
        Text(IDC_STATUS,"Choose a local source and press Query. Changes require a server restart.");
    }
    bool Query()
    {
        Clear();
        if(!Allowed()){Text(IDC_STATUS,"Permission denied.");return false;}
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
            else if(LOWORD(w)==IDC_UPDATE) self->Save();
            else return FALSE;
            return TRUE;
        }
        return FALSE;
    }
public:
    CSR_Config():window(NULL),arch(NULL),settings(NULL),first(0),limit(0),loaded(false){}
    virtual bool Create(sPluginCreateInfo* info)
    {
        if(window || !info || info->dwReserved || !info->pszName || !info->hPlugin ||
           !info->hParent || !info->pArch || !info->pSetting) return false;
        arch=info->pArch;
        settings=info->pSetting;
        if(!Allowed()) return false;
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

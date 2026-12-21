#include "../../../../../SilkroadOnline/Server/ServerCommon/LevelProfileFile.h"
#include "../../../../../SilkroadOnline/Server/ServerCommon/LiveTooltipFile.h"
#include "Tools/ServiceManager/Framework/ISMPlugin.h"
#include <commctrl.h>
#include "../../../../../SilkroadOnline/OldCapeOptions.h"
#include "ConfigStore.h"
#include "LevelDistribution.h"
#include "WheelStore.h"
#include "resource.h"

using namespace ConfigStore;

namespace
{
    struct SwitchLabel { const char* name; const char* help; };
    const SwitchLabel switches[]={
        {"OldTooltip","Live | 0 new item details, 1 legacy tooltip"},
        {"OldCombatLog","Live | Log future combat events in system messages"},
        {"DisableTargetMenu","Live | 1 disables the target context menu"},
        {"oldBuffWnd","Live | 1 removes the leading buff icon gap"},
        {"OldMainPopupTabs","Next UI | Show legacy main window tabs"},
        {"OldUnderBar","Next UI | Legacy bottom bar"},
        {"OldQuest","Next UI | Legacy quest window"},
        {"OldWorldMap","Next UI | Legacy world map"},
        {"OldItemMall","Next UI | Legacy item mall"},
        {"OldStallNetwork","Next UI | Legacy stall network"},
        {"OldEnchant","Next UI | Legacy alchemy window"},
        {"OldAlchemyTabCount","Next UI | Legacy alchemy only: 2 combined, 4 split"},
        {"OldCos","Next UI | Legacy companion command bar"},
        {"OldExchange","Next UI | Legacy exchange window"},
        {"OldSkillName","Next UI | Legacy skill labels"},
        {"OldTarget","Next UI | Compact target window"},
        {"OldLogin","Next character selection | 1 China Wharf, 0 Europe"},
        {"NewExtQuickSlot","Next UI | Extended quick slots and pages"},
        {"SroMacroBot","Next UI | Macro and auto potion menus"},
        {"ItemLinking","Next UI | Client item links only"},
        {"AchievementTitleSystem","Next UI | Client title window only"},
        {"OldGuild","Next UI | 1 classic guild window, 0 modern"},
        {"OldCape","Locked | Shared PvP and item rules require matching builds"},
        {"OldOption","Next UI | 1 classic CIFOption, 0 modern CNIFOption"}
    };
    C_ASSERT(_countof(switches)==UIProfile::Count);
}


class CSR_Config : public ISMPlugin
{
    HWND window;
    HINSTANCE module;
    ISMServerArchitecture* arch;
    sSMCSetting* settings;
    std::string path;
    Snapshot data;
    int first,limit;
    bool loaded;
    bool levels;
    LiveTooltip::Profile tooltip;
    UIProfile::WindowStore::Profile windows;
    bool hasTooltip,hasWindows;
    bool SwitchMode() const { return SendDlgItemMessageA(window,IDC_SOURCE,CB_GETCURSEL,0,0)==3; }
    LevelLimits::Profile saved,draft,active;
    std::string directory;
    WheelStore::Editor wheel;
    bool WheelMode() const { return SendDlgItemMessageA(window,IDC_SOURCE,CB_GETCURSEL,0,0)==4; }
    void WheelState()
    {
        char status[240]={0};
        int changes=wheel.Check(status,sizeof(status));
        Text(IDC_STATUS,status);
        EnableWindow(GetDlgItem(window,IDC_LIMIT_SAVE),changes>0 && LevelAllowed());
    }
    void WheelRow(int i)
    {
        const WheelStore::Field& f=wheel.fields[i];
        char value[48],help[100];
        sprintf_s(value,sizeof(value),"%d",f.value);
        if(f.group<2 || f.group==14)
            sprintf_s(help,sizeof(help),"Range 1 - %d | Saved %d",WheelStore::Editor::High(f.group),f.original);
        else
            sprintf_s(help,sizeof(help),"%.2f%% weight | Saved %d",f.value/100.0,f.original);
        ListView_SetItemText(Rows(),i,1,value);
        ListView_SetItemText(Rows(),i,2,help);
    }
    bool QueryWheel()
    {
        if(!LevelAllowed()){Text(IDC_STATUS,"Group 1 only.");return false;}
        if(!wheel.Load(directory+"Wheel.cfg"))
        {
            Text(IDC_STATUS,"Cannot load Server_Bin\\Wheel.cfg. Check keys, ranges and totals.");
            return false;
        }
        first=0;
        limit=(int)wheel.fields.size();
        for(int i=0;i<limit;++i)
        {
            LVITEMA row={0};
            row.mask=LVIF_TEXT;
            row.iItem=i;
            row.pszText=const_cast<char*>(wheel.fields[i].label.c_str());
            ListView_InsertItem(Rows(),&row);
            WheelRow(i);
        }
        loaded=true;
        WheelState();
        return true;
    }
    void SaveWheel()
    {
        if(!loaded || !WheelMode() || !LevelAllowed()) return;
        char status[240];
        if(wheel.Check(status,sizeof(status))<=0) return;
        std::string proposal=wheel.Render();
        if(MessageBoxA(window,"Save all staged Wheel.cfg settings? Applies on next use.",
            "Wheel Alchemy",MB_YESNO|MB_ICONQUESTION|MB_DEFBUTTON2)!=IDYES ||
            !loaded || !WheelMode() || !LevelAllowed() || proposal!=wheel.Render()) return;
        if(!wheel.Save(directory+"Wheel.cfg"))
        {
            Text(IDC_STATUS,"Save not verified. Check file changes or locks. Query again.");
            return;
        }
        if(Query()) Text(IDC_STATUS,"Wheel.cfg verified. Backup saved. Applies on next use.");
    }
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
        const bool sync=saved.revision>0 &&
            !LevelDistribution::Matches(LevelDistribution::ClientDir(directory),saved);
        EnableWindow(GetDlgItem(window,IDC_LIMIT_SAVE),loaded && Dirty() && draft.Valid());
        EnableWindow(GetDlgItem(window,IDC_LIMIT_PUBLISH),loaded && !Dirty() && saved.revision>0 && saved.revision>=active.revision &&
            (saved.Digest()!=active.Digest() || sync));
        char status[512];
        sprintf_s(status,sizeof(status),"SQL v%d -> draft   |   Published v%d   |   EU at cap %d   |   %s%s",
            saved.revision,active.revision,draft.EuropeanLimit(draft.value[LevelLimits::Player]),
            !draft.Valid()?"Check skill <= mastery <= player, pet, academy and teleport ranges.":
            Dirty()?"Preview with Save all.":saved.revision && saved.Digest()!=active.Digest()?"Offline publish required.":
            sync?"Client_Bin out of sync. Publish to repair.":"Restart both servers after publishing.",
            draft.value[LevelLimits::Association]>draft.value[LevelLimits::Player]?" Association unreachable.":"");
        Text(IDC_STATUS,status);
    }
    void SqlFailure(HWND owner,const wchar_t* step,const Database& db)
    {
        std::wstring text(step);
        text+=L"\r\n";
        text+=db.Error();
        MessageBoxW(owner,text.c_str(),L"Level & Mastery Limits - SQL error",MB_OK|MB_ICONERROR);
    }
    struct ListContext
    {
        CSR_Config* plugin;
        Database* db;
        int cap,revision,total,page;
    };
    static bool LoadPage(HWND h,ListContext& ctx)
    {
        if(!ctx.plugin->LevelAllowed()) return false;
        HWND list=GetDlgItem(h,IDC_BLOCKERS);
        ListView_DeleteAllItems(list);
        BlockerPage page;
        if(!ctx.db->Blockers(ctx.revision,ctx.cap,ctx.page,page))
        {
            ctx.plugin->SqlFailure(h,L"Blocking character lookup failed. Save stopped.",*ctx.db);
            return false;
        }
        if(!ctx.plugin->LevelAllowed()) return false;
        for(int i=0;i<page.count;++i)
        {
            const LevelBlocker& row=page.rows[i];
            wchar_t numbers[4][24];
            swprintf_s(numbers[0],24,L"%d",row.id);
            swprintf_s(numbers[1],24,L"%d",row.current);
            swprintf_s(numbers[2],24,L"%d",row.maximum);
            swprintf_s(numbers[3],24,L"%d",row.deleted);
            const wchar_t* cells[]={numbers[0],row.name,numbers[1],numbers[2],numbers[3],row.Reason(ctx.cap)};
            for(int j=0;j<6;++j)
            {
                LVITEMW item={0};
                item.mask=LVIF_TEXT;
                item.iItem=i;
                item.iSubItem=j;
                item.pszText=const_cast<wchar_t*>(cells[j]);
                if(j==0) SendMessageW(list,LVM_INSERTITEMW,0,(LPARAM)&item);
                else SendMessageW(list,LVM_SETITEMTEXTW,i,(LPARAM)&item);
            }
        }
        char info[280];
        sprintf_s(info,sizeof(info),
            "Blocked: PlayerLevelCap %d | Preview count %d | Page %d | Rows %d\r\n"
            "CurLevel or MaxLevel exceeds the cap (rule 51005). No changes saved. Recheck after review.",
            ctx.cap,ctx.total,ctx.page+1,page.count);
        SetDlgItemTextA(h,IDC_BLOCK_INFO,info);
        EnableWindow(GetDlgItem(h,IDC_PREV_PAGE),ctx.page>0);
        EnableWindow(GetDlgItem(h,IDC_NEXT_PAGE),page.more);
        return true;
    }
    static INT_PTR CALLBACK BlockerDialog(HWND h,UINT m,WPARAM w,LPARAM l)
    {
        ListContext* ctx=(ListContext*)GetWindowLongPtrA(h,DWLP_USER);
        if(m==WM_INITDIALOG)
        {
            ctx=(ListContext*)l;
            SetWindowLongPtrA(h,DWLP_USER,(LONG_PTR)ctx);
            HWND list=GetDlgItem(h,IDC_BLOCKERS);
            ListView_SetExtendedListViewStyle(list,LVS_EX_FULLROWSELECT|LVS_EX_GRIDLINES);
            const char* columns[]={"CharID","CharName16","CurLevel","MaxLevel","Deleted","Above cap"};
            const int widths[]={88,200,85,85,75,185};
            for(int j=0;j<6;++j)
            {
                LVCOLUMNA col={0};
                col.mask=LVCF_TEXT|LVCF_WIDTH;
                col.pszText=const_cast<char*>(columns[j]);
                col.cx=widths[j];
                ListView_InsertColumn(list,j,&col);
            }
            if(!LoadPage(h,*ctx)) EndDialog(h,IDCANCEL);
            return TRUE;
        }
        if(m==WM_CLOSE || (m==WM_COMMAND && LOWORD(w)==IDCANCEL))
        {
            EndDialog(h,IDCANCEL);
            return TRUE;
        }
        if(m==WM_COMMAND && ctx && HIWORD(w)==BN_CLICKED &&
           (LOWORD(w)==IDC_PREV_PAGE || LOWORD(w)==IDC_NEXT_PAGE))
        {
            ctx->page+=LOWORD(w)==IDC_NEXT_PAGE?1:-1;
            if(!LoadPage(h,*ctx)) EndDialog(h,IDCANCEL);
            return TRUE;
        }
        return FALSE;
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
        if(!editable)
        {
            saved=active;
            SqlFailure(window,L"Query failed. Published values are read-only.",db);
        }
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
            Text(IDC_STATUS,"Preview failed. No changes saved.");
            SqlFailure(window,L"Preview failed.",db);
            return;
        }
        if(counts[0]>0)
        {
            char status[160];
            sprintf_s(status,sizeof(status),"Blocked: %d character(s) above level %d. No changes saved.",
                counts[0],proposal.value[LevelLimits::Player]);
            Text(IDC_STATUS,status);
            ListContext ctx={this,&db,proposal.value[LevelLimits::Player],proposal.revision,counts[0],0};
            if(DialogBoxParamW(module,MAKEINTRESOURCEW(IDD_BLOCKERS),window,BlockerDialog,(LPARAM)&ctx)==-1)
                MessageBoxA(window,status,"Cannot open blocking character list",MB_ICONERROR);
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
            publish?"Stop both servers first. Publish LevelLimits.dat to Server_Bin and Client_Bin?":"Save to SQL history only?");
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
        if(!db.Levels(publish?3:2,proposal,verified))
        {
            Text(IDC_STATUS,"SQL operation not confirmed. Query before retrying.");
            SqlFailure(window,publish?L"Publish validation failed.":L"Save all failed.",db);
            return;
        }
        if(memcmp(proposal.value,draft.value,sizeof(draft.value))!=0 ||
           (publish && (proposal.Digest()!=draft.Digest() || memcmp(counts,verified,sizeof(counts))!=0)))
        {
            Text(IDC_STATUS,"Profile or preview changed. Query again.");
            return;
        }
        if(publish)
        {
            const char* error=LevelDistribution::Publish(directory,proposal);
            if(error)
            {
                Text(IDC_STATUS,error);
                return;
            }
        }
        if(Query() && publish)
            Text(IDC_STATUS,"Server_Bin and Client_Bin verified. Restart both servers and any open client.");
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
    int SwitchValue(int i) const
    {
        if(i==UIProfile::Tooltip) return hasTooltip?(int)tooltip.old:-1;
        if(!UIProfile::Editable(i) || !hasWindows) return -1;
        return UIProfile::Value(windows.old,i);
    }
    const char* SwitchText(int i) const
    {
        if(i==UIProfile::Cape) return OldCapeOptions::Enabled?"1 (locked)":"0 (locked)";
        int v=SwitchValue(i);
        if(v<0) return UIProfile::Editable(i)?"Invalid":"Locked";
        return v==4?"4":v==2?"2":v?"1":"0";
    }
    bool QuerySwitches()
    {
        if(!LevelAllowed()){Text(IDC_STATUS,"Group 1 only.");return false;}
        hasTooltip=LiveTooltip::Read(directory,tooltip);
        hasWindows=UIProfile::WindowStore::Read(directory,windows);
        first=0;
        limit=UIProfile::Count;
        for(int i=0;i<limit;++i)
        {
            LVITEMA row={0};
            row.mask=LVIF_TEXT;
            row.iItem=i;
            row.pszText=const_cast<char*>(switches[i].name);
            if(ListView_InsertItem(Rows(),&row)!=i){Text(IDC_STATUS,"List failed. Query again.");return false;}
            ListView_SetItemText(Rows(),i,1,const_cast<char*>(SwitchText(i)));
            char description[192];
            const char* origin=i==UIProfile::Cape?"Plugin build":SwitchValue(i)<0?"Invalid":
                (i==UIProfile::Tooltip?tooltip.revision:windows.revision)?"Published":"Default";
            sprintf_s(description,sizeof(description),"%s | %s",origin,switches[i].help);
            ListView_SetItemText(Rows(),i,2,description);
        }
        loaded=true;
        char status[240];
        sprintf_s(status,sizeof(status),"OldTooltip.dat %s | UIWindowSwitch.dat %s | Values are server settings, not client acknowledgements.",
            !hasTooltip?"INVALID":tooltip.revision?"published":"default",
            !hasWindows?"INVALID":windows.revision?"published":"default");
        Text(IDC_STATUS,status);
        ListView_SetItemState(Rows(),0,LVIS_SELECTED|LVIS_FOCUSED,LVIS_SELECTED|LVIS_FOCUSED);
        Select();
        return true;
    }
    void SaveSwitch(int i,const char* text)
    {
        if(!LevelAllowed() || !UIProfile::Editable(i) || SwitchValue(i)<0) return;
        bool tip=i==UIProfile::Tooltip;
        const LiveTooltip::Profile beforeTip=tooltip;
        const UIProfile::WindowStore::Profile before=windows;
        DWORD flags=before.old;
        int v=text[0]-'0';
        if(!text[0] || text[1] || (tip ? (v!=0 && v!=1) : !UIProfile::Set(flags,i,v)))
        {
            Text(IDC_STATUS,i==UIProfile::AlchemyTabs?"Enter 2 or 4.":"Enter 0 or 1.");
            return;
        }
        if(v==SwitchValue(i) && (tip?beforeTip.revision:before.revision))
        {Text(IDC_STATUS,"Value is unchanged.");return;}
        char question[320];
        sprintf_s(question,sizeof(question),"Publish %s: %d -> %d for all players?\n\n%s\n%s",
            switches[i].name,SwitchValue(i),v,switches[i].help,
            UIProfile::Live(i)?"Applies during play.":"Players must receive the profile in game before entering the next scene.");
        if(MessageBoxA(window,question,"UI Window Switches",MB_YESNO|MB_ICONQUESTION|MB_DEFBUTTON2)!=IDYES) return;
        if(!LevelAllowed() || !SwitchMode() || Selected()!=i ||
           !(tip?LiveTooltip::Publish(directory,beforeTip,v):UIProfile::WindowStore::Publish(directory,before,flags)))
        {Text(IDC_STATUS,"Publish failed. Check permission, revision and file access. Query again.");return;}
        if(!Query()) return;
        ListView_SetItemState(Rows(),i,LVIS_SELECTED|LVIS_FOCUSED,LVIS_SELECTED|LVIS_FOCUSED);
        ListView_EnsureVisible(Rows(),i,FALSE);
        if(SwitchValue(i)!=v) Text(IDC_STATUS,"Readback mismatch. Query again.");
    }
    void Select()
    {
        int i=Selected();
        if(WheelMode())
        {
            bool edit=i>=0 && LevelAllowed();
            EnableWindow(GetDlgItem(window,IDC_NEW),edit);
            EnableWindow(GetDlgItem(window,IDC_UPDATE),edit);
            Text(IDC_NEW,"");
            Text(IDC_CURRENT,"");
            if(edit) SetDlgItemInt(window,IDC_CURRENT,wheel.fields[i].value,FALSE);
            Text(IDC_HELP_TEXT,!edit?"Select a Wheel setting. Stage changes, then Save all.":
                i==0?"Target equipment degree (1-13). Check matching magic options before changing.":
                (i<4 || wheel.fields[i].group==14)?"Maximum blue lines (1-11). One slot is reserved for protections.":
                "Weight 0-10000. 100 = 1%. Each group must total 10000. Weights above Max are ignored.");
            return;
        }
        if(SwitchMode())
        {
            bool edit=i>=0 && SwitchValue(i)>=0 && LevelAllowed();
            Text(IDC_CURRENT,i<0?"":SwitchText(i));
            Text(IDC_NEW,"");
            EnableWindow(GetDlgItem(window,IDC_UPDATE),edit);
            EnableWindow(GetDlgItem(window,IDC_NEW),edit);
            Text(IDC_UPDATE,!edit?"Publish":UIProfile::Live(i)?"Publish live":"Publish");
            char help[260]="Select a row. Next UI settings apply when the game interface is rebuilt after receiving the profile.";
            if(i>=0) sprintf_s(help,sizeof(help),"%s  %s",switches[i].help,
                !edit?"Read only.":i==UIProfile::AlchemyTabs?"Enter 2 or 4.":"0 = off, 1 = on.");
            Text(IDC_HELP_TEXT,help);
            return;
        }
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
                fields[i].minimum,fields[i].maximum,(i>=SQL_COUNT && i<SQL_COUNT+4)?"  |  100 = 1x":"");
        Text(IDC_HELP_TEXT,help);
    }
    void Clear()
    {
        loaded=false;
        levels=SendDlgItemMessageA(window,IDC_SOURCE,CB_GETCURSEL,0,0)==2;
        ShowWindow(GetDlgItem(window,IDC_LIMIT_SAVE),levels || WheelMode()?SW_SHOW:SW_HIDE);
        ShowWindow(GetDlgItem(window,IDC_LIMIT_PUBLISH),levels?SW_SHOW:SW_HIDE);
        EnableWindow(GetDlgItem(window,IDC_LIMIT_SAVE),FALSE);
        EnableWindow(GetDlgItem(window,IDC_LIMIT_PUBLISH),FALSE);
        Text(IDC_UPDATE,SwitchMode()?"Publish live":levels || WheelMode()?"Stage":"Update");
        ListView_DeleteAllItems(Rows());
        ListView_SetColumnWidth(Rows(),2,SwitchMode()?460:300);
        data=Snapshot();
        Select();
        if(WheelMode()){Text(IDC_STATUS,"Group 1 only. Query Wheel.cfg before editing.");return;}
        Text(IDC_STATUS,SwitchMode()?"Group 1 only. Query before publishing. Requires matching client and GameServer.":"Choose a local source and press Query. Changes require a server restart.");
    }
    bool Query()
    {
        Clear();
        if(!Allowed()){Text(IDC_STATUS,"Permission denied.");return false;}
        if(SwitchMode()) return QuerySwitches();
        if(WheelMode()) return QueryWheel();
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
            Text(IDC_STATUS,"Cannot read all SR_GameServer settings in Server_Bin\\server.cfg.");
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
        if(WheelMode())
        {
            int n;
            if(!LevelAllowed() || !Number(text,n) || !wheel.Stage(index,n))
            {
                Text(IDC_STATUS,"Invalid Wheel value. Check the range below the editor.");
                return;
            }
            WheelRow(index);
            Select();
            WheelState();
            return;
        }
        if(SwitchMode()){SaveSwitch(index,text);return;}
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
        SendDlgItemMessageA(window,IDC_SOURCE,CB_ADDSTRING,0,(LPARAM)"UI Window Switches (live)");
        SendDlgItemMessageA(window,IDC_SOURCE,CB_ADDSTRING,0,(LPARAM)"Wheel Alchemy (live)");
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
            if(LOWORD(w)==IDC_SOURCE && HIWORD(w)==CBN_SELCHANGE)
            {
                if(self->SwitchMode() || self->WheelMode()) self->Query();
                else self->Clear();
            }
            else if(LOWORD(w)==IDC_CLEAR) self->Clear();
            else if(LOWORD(w)==IDC_QUERY) self->Query();
            else if(LOWORD(w)==IDC_LIMIT_SAVE && self->WheelMode()) self->SaveWheel();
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
        module=info->hPlugin;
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

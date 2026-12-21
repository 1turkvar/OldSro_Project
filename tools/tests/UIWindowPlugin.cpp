// Compile with /DSR_CONFIG_TEST and the test Settings stub. No production SQL writes.
#ifndef SR_CONFIG_TEST
#error Use SR_CONFIG_TEST
#endif
#include "../../SilkroadOnline/Server/ServerCommon/LiveTooltipFile.h"
#include "Tools/ServiceManager/Framework/ISMPlugin.h"
#include "Tools/ServiceManager/Plugins/SR_Config/ConfigStore.h"
#include "Tools/ServiceManager/Plugins/SR_Config/resource.h"
#include <commctrl.h>
#include <stdlib.h>
using namespace ConfigStore;
#define REQUIRE(x) do { if(!(x)){printf("FAIL %d: %s\n",__LINE__,#x);return 1;} } while(0)
sSMCSetting::~sSMCSetting(){}
struct Mock : ISMServerArchitecture
{
    bool allowed;
#include "SRConfigMock.inc"
};
static int answer=IDNO,confirmed=0;
static BOOL CALLBACK Respond(HWND h,LPARAM)
{
    char title[64],cls[32];
    GetWindowTextA(h,title,sizeof(title));
    GetClassNameA(h,cls,sizeof(cls));
    if(!strcmp(cls,"#32770") && !strcmp(title,"UI Window Switches"))
    {
        ++confirmed;
        PostMessageA(h,WM_COMMAND,answer,0);
        return FALSE;
    }
    return TRUE;
}
static void CALLBACK Timer(HWND,UINT,UINT_PTR,DWORD)
{
    EnumThreadWindows(GetCurrentThreadId(),Respond,0);
}
static void SelectRow(HWND list,int i)
{
    ListView_SetItemState(list,-1,0,LVIS_SELECTED);
    ListView_SetItemState(list,i,LVIS_SELECTED,LVIS_SELECTED);
}
static void Save(HWND h,const char* value)
{
    SetDlgItemTextA(h,IDC_NEW,value);
    SendMessageA(h,WM_COMMAND,IDC_UPDATE,0);
}
int main(int argc,char** argv)
{
    REQUIRE(argc==3);
    const std::string dir=argv[1],path=dir+"\\Server_Bin\\server.cfg";
    HMODULE lib=LoadLibraryA(argv[2]);
    REQUIRE(lib);
    PFN_CREATE_PLUGIN create=(PFN_CREATE_PLUGIN)GetProcAddress(lib,SM_CREATE_PLUGIN_EXPORT);
    REQUIRE(create && !create(NULL));
    Mock arch;
    arch.allowed=false;
    sSMCSetting settings;
    settings.bLoggedIn=1;
    strcpy_s(settings.szCurrentDir,MAX_PATH,(dir+"\\SMC_Bin").c_str());
    sPluginCreateInfo info={0};
    char tab[MAX_PATH]={0};
    info.hParent=CreateWindowA("STATIC","",WS_POPUP,0,0,900,600,NULL,NULL,GetModuleHandle(NULL),NULL);
    info.hPlugin=lib; info.pSetting=&settings; info.pArch=&arch; info.pszName=tab;
    REQUIRE(info.hParent && !create(&info));
    arch.allowed=true;
    info.dwReserved=1;
    REQUIRE(!create(&info));
    info.dwReserved=0;
    REQUIRE(create(&info) && info.pPlugin && !strcmp(tab,"SR_Config"));
    HWND h=info.pPlugin->GetHWnd();
    REQUIRE(IsWindow(h) && !create(&info));
    settings.bySecurityGroup=2;
    SendDlgItemMessageA(h,IDC_SOURCE,CB_SETCURSEL,3,0);
    SendMessageA(h,WM_COMMAND,IDC_QUERY,0);
    HWND list=GetDlgItem(h,IDC_ROWS);
    REQUIRE(!ListView_GetItemCount(list));
    settings.bySecurityGroup=1;
    SendMessageA(h,WM_COMMAND,MAKEWPARAM(IDC_SOURCE,CBN_SELCHANGE),0);
    REQUIRE(ListView_GetItemCount(list)==UIProfile::Count);
    char first[32]={0};
    GetDlgItemTextA(h,IDC_CURRENT,first,sizeof(first));
    REQUIRE(!strcmp(first,"1"));
    SendMessageA(h,WM_COMMAND,IDC_QUERY,0);
    REQUIRE(ListView_GetItemCount(list)==UIProfile::Count);
    for(int i=0;i<UIProfile::Count;++i)
    {
        SelectRow(list,i);
        char value[32]={0},field[32]={0};
        ListView_GetItemText(list,i,1,value,32);
        GetDlgItemTextA(h,IDC_CURRENT,field,sizeof(field));
        const char* expected=i==UIProfile::Cape ? "1 (locked)" : i==UIProfile::AlchemyTabs ? "4" :
            (i==UIProfile::Guild || i==UIProfile::BuffWnd) ? "0" : "1";
        char description[192]={0};
        ListView_GetItemText(list,i,2,description,192);
        REQUIRE(strstr(description,i==UIProfile::Cape?"Plugin build | ":"Default | ")==description);
        REQUIRE(!strcmp(value,expected) && !strcmp(field,expected));
        REQUIRE(!!IsWindowEnabled(GetDlgItem(h,IDC_UPDATE))==UIProfile::Editable(i));
        REQUIRE(!!IsWindowEnabled(GetDlgItem(h,IDC_NEW))==UIProfile::Editable(i));
    }
    UINT_PTR timer=SetTimer(NULL,0,50,Timer);
    REQUIRE(timer);
    const std::string server=dir+"\\Server_Bin\\";
    UIProfile::WindowStore::Profile profile;
    SelectRow(list,UIProfile::AlchemyTabs);
    Save(h,"3");
    REQUIRE(!confirmed);
    Save(h,"2");
    REQUIRE(confirmed==1 && UIProfile::WindowStore::Read(server,profile) && !profile.revision);
    answer=IDYES;
    settings.bySecurityGroup=2;
    Save(h,"2");
    REQUIRE(confirmed==1);
    settings.bySecurityGroup=1;
    Save(h,"2");
    REQUIRE(confirmed==2 && UIProfile::WindowStore::Read(server,profile) && profile.revision==1);
    REQUIRE(UIProfile::Value(profile.old,UIProfile::AlchemyTabs)==2);
    SelectRow(list,UIProfile::CombatLog);
    Save(h,"0");
    REQUIRE(UIProfile::WindowStore::Read(server,profile) && profile.revision==2);
    REQUIRE(!UIProfile::Enabled(profile.old,UIProfile::CombatLog));
    REQUIRE(UIProfile::Value(profile.old,UIProfile::AlchemyTabs)==2);
    SelectRow(list,UIProfile::Tooltip);
    Save(h,"0");
    LiveTooltip::Profile tip;
    REQUIRE(LiveTooltip::Read(server,tip) && tip.revision==1 && !tip.old);
    REQUIRE(UIProfile::WindowStore::Read(server,profile) && profile.revision==2);
    SelectRow(list,UIProfile::Guild);
    REQUIRE(!UIProfile::Enabled(profile.old,UIProfile::Guild));
    DWORD prior=profile.old;
    Save(h,"2");
    REQUIRE(UIProfile::WindowStore::Read(server,profile) && profile.revision==2);
    Save(h,"1");
    REQUIRE(UIProfile::WindowStore::Read(server,profile) && profile.revision==3);
    REQUIRE(profile.old==(prior|UIProfile::Bit(UIProfile::Guild)));
    char saved[32]={0};
    ListView_GetItemText(list,UIProfile::Guild,1,saved,32);
    REQUIRE(!strcmp(saved,"1"));
    ListView_GetItemText(list,UIProfile::Guild,2,saved,32);
    REQUIRE(strstr(saved,"Published | ")==saved);
    GetDlgItemTextA(h,IDC_CURRENT,saved,sizeof(saved));
    REQUIRE(!strcmp(saved,"1"));
    Save(h,"0");
    REQUIRE(UIProfile::WindowStore::Read(server,profile) && profile.revision==4 && profile.old==prior);
    SelectRow(list,UIProfile::OldOption);
    ListView_GetItemText(list,UIProfile::OldOption,0,saved,32);
    REQUIRE(!strcmp(saved,"OldOption"));
    Save(h,"2");
    REQUIRE(UIProfile::WindowStore::Read(server,profile) && profile.revision==4 && profile.old==prior);
    Save(h,"0");
    REQUIRE(UIProfile::WindowStore::Read(server,profile) && profile.revision==5);
    REQUIRE(profile.old==(prior|UIProfile::Bit(UIProfile::OldOption)));
    REQUIRE(!UIProfile::Value(profile.old,UIProfile::OldOption));
    Save(h,"1");
    REQUIRE(UIProfile::WindowStore::Read(server,profile) && profile.revision==6 && profile.old==prior);
    KillTimer(NULL,timer);
    SendMessageA(h,WM_COMMAND,IDC_CLEAR,0);
    REQUIRE(!ListView_GetItemCount(list));
    arch.allowed=false;
    SendMessageA(h,WM_COMMAND,IDC_QUERY,0);
    REQUIRE(!ListView_GetItemCount(list));
    info.pPlugin->Destroy();
    REQUIRE(!IsWindow(h));
    DestroyWindow(info.hParent);
    FreeLibrary(lib);
    puts("PASS FAST DLL, group, 24 rows, locked fields, cancel, validation, save and readback");
    return 0;
}

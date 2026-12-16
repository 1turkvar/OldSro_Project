// Compile with /DSR_CONFIG_TEST and the test Settings stub. No production SQL writes.
#ifndef SR_CONFIG_TEST
#error Use SR_CONFIG_TEST
#endif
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
int main(int argc,char** argv)
{
    REQUIRE(argc==3);
    const std::string dir=argv[1],path=dir+"\\Server_Bin\\server.cfg";
    std::string file="Other\r\n{\r\nExpRatio 10\r\n}\r\nSR_GameServer\r\n{\r\n"
        "\tExpRatio 9000 // keep\r\nExpRatioParty 200\r\nDropItemRatio 300\r\nDropGoldAmountCoef 400\r\n}\r\n";
    FILE* f=NULL;
    REQUIRE(fopen_s(&f,path.c_str(),"wb")==0);
    REQUIRE(fwrite(file.data(),1,file.size(),f)==file.size());
    fclose(f);
    Snapshot a,b,bad;
    REQUIRE(LoadFile(path.c_str(),a) && a.value[8]=="9000");
    REQUIRE(!Valid(a,8,"0") && !Valid(a,8,"-1") && !Valid(a,8,"2147483648") && !Valid(a,8,"5.5"));
    bad.file=file+file;
    REQUIRE(!Parse(bad));
    REQUIRE(SaveFile(path.c_str(),a,8,"500"));
    REQUIRE(!SaveFile(path.c_str(),a,8,"900"));
    REQUIRE(LoadFile(path.c_str(),b));
    REQUIRE(b.file==file.replace(file.find("9000"),4,"500"));
    puts("PASS file, duplicate, range, stale edit, preservation");
    {
        Database db;
        REQUIRE(db.Open());
        REQUIRE(db.Fixture("CREATE TABLE #PR53Config(Service int,CodeName128 varchar(129),[Value] varchar(129),[Type] varchar(20))"));
        const char* values[]={"0","8","306","510","918","1428","2142","2856"};
        for(int i=0;i<SQL_COUNT;++i)
        {
            char sql[240];
            sprintf_s(sql,sizeof(sql),"INSERT INTO #PR53Config VALUES (1,'%s','%s','INT32')",fields[i].name,values[i]);
            REQUIRE(db.Fixture(sql));
        }
        Snapshot old,after;
        REQUIRE(db.Load(old));
        REQUIRE(!Valid(old,0,"3") && !Valid(old,1,"256") && !Valid(old,3,"919"));
        REQUIRE(db.Save(old,2,"307"));
        REQUIRE(db.Load(after) && after.value[2]=="307");
        REQUIRE(!db.Save(old,2,"308"));
    }
    puts("PASS LocalDB transaction, ranges, stale edit");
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
    SendDlgItemMessageA(h,IDC_SOURCE,CB_SETCURSEL,1,0);
    SendMessageA(h,WM_COMMAND,IDC_QUERY,0);
    HWND list=GetDlgItem(h,IDC_ROWS);
    REQUIRE(ListView_GetItemCount(list)==4);
    ListView_SetItemState(list,0,LVIS_SELECTED,LVIS_SELECTED);
    char s[32];GetDlgItemTextA(h,IDC_CURRENT,s,sizeof(s));
    REQUIRE(!strcmp(s,"500"));
    SendMessageA(h,WM_COMMAND,IDC_CLEAR,0);
    REQUIRE(!ListView_GetItemCount(list));
    arch.allowed=false;
    SendMessageA(h,WM_COMMAND,IDC_QUERY,0);
    REQUIRE(!ListView_GetItemCount(list));
    info.pPlugin->Destroy();
    REQUIRE(!IsWindow(h));
    DestroyWindow(info.hParent);
    FreeLibrary(lib);
    puts("PASS local DLL export, permission, tab, file query, selection, clear, destroy");
    return 0;
}

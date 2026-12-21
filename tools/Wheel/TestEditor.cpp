#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0501
#endif
#include "../../JMX_CommonServers/Tools/ServiceManager/Plugins/SR_Config/WheelStore.h"
#include <assert.h>

int main()
{
    const char* path="build\\Wheel\\TestEditor.cfg";
    assert(CopyFileA("SilkroadOnline\\Server\\SR_GameServer\\Wheel.cfg",path,FALSE));
    WheelStore::Editor e,other;
    assert(e.Load(path) && other.Load(path));
    char status[240];
    assert(e.Check(status,sizeof(status))==0);
    assert(e.fields.size()==109);
    assert(e.fields[37].label=="Weapon - STR" && e.fields[96].label=="Ring - FEAR");
    assert(e.fields[97].value==9 && e.fields[99].value==300);
    assert(!e.Stage(0,0) && !e.Stage(1,12) && !e.Stage(4,10001));
    assert(e.Stage(1,1) && e.Check(status,sizeof(status))<0 && !e.Save(path));
    assert(e.Stage(1,8) && e.Stage(0,8));
    assert(e.Stage(37,2100) && e.Check(status,sizeof(status))<0 && !e.Save(path));
    assert(e.Stage(38,1900) && e.Check(status,sizeof(status))==4);
    assert(e.Stage(5,200) && e.Stage(6,600));
    assert(e.Stage(97,10) && e.Stage(99,400) && e.Stage(100,400));
    assert(e.Save(path));
    assert(other.Stage(0,9) && !other.Save(path));
    WheelStore::Editor verify;
    assert(verify.Load(path) && verify.source==e.Render());
    assert(verify.fields[0].value==8 && verify.fields[1].value==8);
    assert(verify.fields[37].value==2100 && verify.fields[38].value==1900);
    assert(verify.fields[5].value==200 && verify.fields[6].value==600);
    assert(verify.fields[97].value==10 && verify.fields[99].value==400);
    WIN32_FIND_DATAA info;
    HANDLE h=FindFirstFileA("build\\Wheel\\TestEditor.cfg.*.bak",&info);
    assert(h!=INVALID_HANDLE_VALUE);
    std::string backup=std::string("build\\Wheel\\")+info.cFileName;
    FindClose(h);
    assert(ReplaceFileA(path,backup.c_str(),NULL,0,NULL,NULL));
    assert(verify.Load(path) && verify.source==other.source);
    printf("PASS %u settings, ranges, totals, active weights, conflict, readback, restore\n",
           (unsigned)e.fields.size());
}

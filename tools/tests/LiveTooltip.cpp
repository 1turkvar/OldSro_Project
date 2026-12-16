#include "../../SilkroadOnline/Server/ServerCommon/LiveTooltipFile.h"
#include <stdio.h>
#define CHECK(x) do { if(!(x)) { printf("FAIL line %d\n",__LINE__); return 1; } ++count; } while(0)
int main()
{
    using namespace LiveTooltip;
    int count=0;
    char leaf[64];
    sprintf_s(leaf,sizeof(leaf),"tooltip-test-%lu",GetCurrentProcessId());
    const std::string folder=LevelLimits::Directory()+leaf;
    CHECK(CreateDirectoryA(folder.c_str(),NULL));
    const std::string dir=folder+"\\";
    const std::string path=dir+"OldTooltip.dat";
    Profile initial,active;
    CHECK(Read(dir,initial) && initial.old==1 && !initial.revision);
    CHECK(!Publish(dir,initial,2));
    CHECK(Publish(dir,initial,0));
    CHECK(!Publish(dir,initial,1));
    CHECK(Read(dir,active) && active.revision==1 && !active.old);
    bool first=true,second=true,joining=true;
    CHECK(Apply(Version,active.old,first) && !first);
    CHECK(Apply(Version,active.old,second) && !second);
    CHECK(!Apply(Version,0,first) && !first);
    CHECK(!Apply(2,1,first) && !first);
    CHECK(!Apply(Version,2,first) && !first);
    CHECK(Apply(Version,active.old,joining) && !joining);
    HANDLE busy=CreateFileA((path+".lock").c_str(),GENERIC_WRITE,0,NULL,OPEN_EXISTING,0,NULL);
    CHECK(busy!=INVALID_HANDLE_VALUE);
    CHECK(!Publish(dir,active,1));
    CloseHandle(busy);
    CHECK(Publish(dir,active,1));
    CHECK(Read(dir,active) && active.revision==2 && active.old==1);
    CHECK(Apply(Version,active.old,first) && first);
    HANDLE f=CreateFileA(path.c_str(),GENERIC_WRITE,0,NULL,OPEN_EXISTING,0,NULL);
    CHECK(f!=INVALID_HANDLE_VALUE);
    DWORD bytes=0;
    CHECK(WriteFile(f,"X",1,&bytes,NULL) && bytes==1);
    CloseHandle(f);
    CHECK(!Read(dir,active) && active.old==1 && active.revision==2);
    CHECK(!Publish(dir,active,0));
    CHECK(DeleteFileA(path.c_str()));
    CHECK(DeleteFileA((path+".lock").c_str()));
    CHECK(RemoveDirectoryA(folder.c_str()));
    printf("PASS %d checks\n",count);
    return 0;
}

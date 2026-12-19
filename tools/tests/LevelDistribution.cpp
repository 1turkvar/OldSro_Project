#include "../../JMX_CommonServers/Tools/ServiceManager/Plugins/SR_Config/LevelDistribution.h"
#include <assert.h>
#include <stdio.h>

int main()
{
    using namespace LevelDistribution;
    char temp[MAX_PATH],root[MAX_PATH];
    assert(GetTempPathA(MAX_PATH,temp));
    assert(GetTempFileNameA(temp,"lvl",0,root));
    assert(DeleteFileA(root) && CreateDirectoryA(root,NULL));
    const std::string base=std::string(root)+"\\";
    const std::string s=base+"Server_Bin\\",c=base+"Client_Bin\\";
    const std::string sf=s+"LevelLimits.dat",cf=c+"LevelLimits.dat";
    assert(CreateDirectoryA(s.c_str(),NULL));
    Profile old;
    old.revision=3;old.reference=123;old.value[LevelLimits::China]=180;
    Profile next=old;
    next.revision=4;next.value[LevelLimits::China]=240;
    assert(LevelLimits::Publish(s,old));
    {
        LevelLimits::Guard lock;
        assert(lock.Open(s,true));
        LevelLimits::Guard second;
        assert(!second.Open(s,true));
    }
    assert(LevelDistribution::Publish(s,next) && Matches(s,old));
    assert(CreateDirectoryA(c.c_str(),NULL));
    assert(!LevelDistribution::Publish(s,next) && Matches(s,next) && Matches(c,next));
    assert(!LevelDistribution::Publish(s,next));
    assert(LevelLimits::Publish(c,old));
    assert(!LevelDistribution::Publish(s,next) && Matches(c,next));
    assert(DeleteFileA(cf.c_str()));
    assert(!LevelDistribution::Publish(s,next) && Matches(c,next));
    FILE* bad=fopen(cf.c_str(),"wb");
    assert(bad); fputs("broken",bad); fclose(bad);
    assert(!LevelDistribution::Publish(s,next) && Matches(c,next));
    puts("PASS missing directory, publish, retry, stale/missing/corrupt client");
    Profile newer=next;
    newer.revision=5;
    for(int i=0;i<2;++i)
    {
        HANDLE busy=CreateFileA((i?sf:cf).c_str(),GENERIC_READ,FILE_SHARE_READ,NULL,
                                OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
        assert(busy!=INVALID_HANDLE_VALUE);
        assert(LevelDistribution::Publish(s,newer));
        CloseHandle(busy);
        assert(Matches(s,next) && Matches(c,next));
        assert(GetFileAttributesA((cf+".rollback").c_str())==INVALID_FILE_ATTRIBUTES);
        assert(GetFileAttributesA((sf+".rollback").c_str())==INVALID_FILE_ATTRIBUTES);
    }
    assert(DeleteFileA(cf.c_str()));
    FILE* conflict=fopen((sf+".new").c_str(),"wb");
    assert(conflict);fclose(conflict);
    assert(LevelDistribution::Publish(s,newer) && Matches(s,next));
    assert(GetFileAttributesA(cf.c_str())==INVALID_FILE_ATTRIBUTES);
    assert(DeleteFileA((sf+".new").c_str()));
    assert(!LevelDistribution::Publish(s,newer) && Matches(s,newer) && Matches(c,newer));
    assert(newer.MatchesJoin(12,LevelLimits::Format,newer.revision,newer.Digest()));
    assert(!newer.MatchesJoin(12,LevelLimits::Format,next.revision,next.Digest()));
    puts("PASS exclusive guard, locked client/server, rollback, retry, join profile");
    assert(DeleteFileA(cf.c_str()) && DeleteFileA(sf.c_str()));
    assert(DeleteFileA((s+"LevelLimits.lock").c_str()));
    assert(RemoveDirectoryA(c.c_str()) && RemoveDirectoryA(s.c_str()) && RemoveDirectoryA(root));
    return 0;
}

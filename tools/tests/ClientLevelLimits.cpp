// Build into an isolated test folder. Never use a live client directory.
#include "../../SilkroadOnline/Client/client/Core/CClientLevelLimits.h"
#include <assert.h>
#include <stdio.h>

struct MediaRows
{
    SLevelRecord row;
    int missing;
    SLevelRecord* GetLevelData(BYTE level)
    {
        if (missing==level) return NULL;
        row.byLvl=level;
        row.nExp_C=4000000000i64+level;
        row.nExp_M=level;
        return &row;
    }
};

struct Join
{
    int count;
    DWORD fields[3];
    Join():count(0){}
    Join& operator<<(DWORD field)
    {
        assert(count<3);
        fields[count++]=field;
        return *this;
    }
};

int main()
{
    typedef CClientLevelLimits Limits;
    const std::string dir=LevelLimits::Directory();
    const std::string file=dir+"LevelLimits.dat";
    if (dir.empty() || GetFileAttributesA(file.c_str())!=INVALID_FILE_ATTRIBUTES) return 2;
    ClientLog_Init(NULL);
    MediaRows rows;
    rows.missing=0;
    Limits::Load();
    assert(Limits::ValidateMedia(rows) && !Limits::IsCustom());
    assert(Limits::ExperienceCap()==110 && Limits::PetExperienceCap()==110);
    assert(Limits::PlayerLevelCap()==110 && Limits::EuropeanLimit(110)==220);
    assert(Limits::MasteryLimit(119)==119 && Limits::LegacySkill());
    Join legacy;
    Limits::WriteJoinProfile(legacy);
    assert(legacy.count==0);
    Limits::ObserveServerCap(110);
    assert(Limits::ServerLevelCap()==110);
    Limits::ObserveServerCap(0);
    assert(Limits::ServerLevelCap()==0);

    LevelLimits::Profile p;
    p.revision=7;
    p.value[LevelLimits::Player]=p.value[LevelLimits::Mastery]=60;
    p.value[LevelLimits::Skill]=p.value[LevelLimits::Pet]=60;
    for(int i=1;i<=60;++i)
        p.reference=LevelLimits::AddReference(p.reference,4000000000i64+i,i);
    assert(LevelLimits::Publish(dir,p));
    Limits::Load();
    assert(Limits::ValidateMedia(rows) && Limits::Revision()==7);
    assert(Limits::ExperienceCap()==60 && Limits::PetExperienceCap()==60);
    assert(Limits::MasteryLimit(70)==60 && Limits::EuropeanLimit(60)==120);
    assert(Limits::AllowsSkill(1,60) && !Limits::AllowsSkill(1,61));
    Join custom;
    Limits::WriteJoinProfile(custom);
    assert(p.MatchesJoin(custom.count*4,custom.fields[0],custom.fields[1],custom.fields[2]));
    Limits::ObserveServerCap(110);
    assert(Limits::ServerLevelCap()==110 && Limits::PlayerLevelCap()==60 && Limits::ExperienceCap()==60);
    rows.missing=55;
    assert(!Limits::ValidateMedia(rows) && !Limits::IsValid());
    rows.missing=0;
    ++p.reference;
    assert(LevelLimits::Publish(dir,p));
    Limits::Load();
    assert(!Limits::ValidateMedia(rows) && !Limits::IsValid());
    assert(DeleteFileA(file.c_str()));
    ClientLog_Shutdown();
    puts("PASS default/custom, 0/12 byte join, server cap, missing/invalid media");
    return 0;
}

#pragma once
// V1. All participants use x86 DWORDs. Never serialize pointers or compiler padding.
namespace LevelLimits
{
enum Key { Player, Mastery, Skill, Pet, China, Europe, Factor, Job, Guild, Party, CreateGuild, JoinJob, Graduate, Mentor, Pvp, Death, Revive, Teleport, Free, Arena, Flag, Association, Count };
struct Spec { int initial, low, high; const char* label; };
static const Spec specs[Count] = {
    {110,1,120,"PlayerLevelCap"},
    {110,1,120,"MasteryLevelCap"},
    {110,1,120,"SkillLearnCap"},
    {110,1,110,"PetLevelCap"},
    {330,1,360,"ChineseMasteryTotal"},
    {240,1,240,"EuropeanMasteryTotal"},
    {2,1,3,"EuropeanFactor"},
    {7,1,7,"JobLevelCap"},
    {5,4,5,"GuildLevelCap"},
    {5,1,120,"PartyMinLevel"},
    {20,1,120,"GuildCreateMinLevel"},
    {20,20,120,"JobJoinMinLevel"},
    {40,31,119,"StudentGraduation"},
    {60,32,120,"AssistantGraduation / founder"},
    {20,1,120,"PvpMinLevel"},
    {10,1,120,"DeathPenaltyAbove"},
    {10,1,120,"FreeReviveThrough"},
    {20,1,120,"TeleportUpperThreshold"},
    {10,1,120,"TeleportLowerThreshold"},
    {20,20,120,"BattleArenaMinLevel"},
    {20,20,120,"FlagWorldMinLevel"},
    {105,1,120,"AssociationMinLevel"},
};
enum { Format=0x314D4C53, JoinBytes=12 };
struct Profile
{
    int revision;
    int reference;
    int value[Count];
    Profile() : revision(0), reference(0)
    {
        for(int i=0;i<Count;++i) value[i]=specs[i].initial;
    }
    bool Custom() const
    {
        for(int i=0;i<Count;++i) if(value[i]!=specs[i].initial) return true;
        return false;
    }
    bool Valid() const
    {
        for(int i=0;i<Count;++i)
            if(value[i]<specs[i].low || value[i]>specs[i].high) return false;
        return revision>=0 && value[Skill]<=value[Mastery] && value[Mastery]<=value[Player]
            && value[Pet]<=value[Player] && value[Graduate]<value[Mentor]
            && value[Free]<=value[Teleport];
    }
    int EuropeanLimit(int level) const
    {
        int scaled=level*value[Factor];
        return scaled<value[Europe]?scaled:value[Europe];
    }
    bool LegacySkill() const
    {
        return value[Skill]==110 && value[Mastery]==110 && value[Player]==110;
    }
    bool AllowsSkill(int id, int required) const
    {
        return !id || LegacySkill()
            || required<=value[Skill];
    }
    int MasteryLimit(int level) const
    {
        if(value[Mastery]==110 && value[Player]==110) return level;
        return level<value[Mastery]?level:value[Mastery];
    }
    bool PartyRange(int low,int high) const
    {
        return low>0 && low<=high && high<=value[Player];
    }
    bool MatchesJoin(int bytes,unsigned int format,unsigned int version,unsigned int digest) const
    {
        if (!Custom()) return bytes==0;
        return bytes==JoinBytes && format==Format && version==(unsigned int)revision && digest==Digest();
    }
    unsigned int Digest() const
    {
        unsigned int hash=2166136261u;
        for(int i=0;i<Count;++i) hash=(hash^(unsigned int)value[i])*16777619u;
        return ((hash^(unsigned int)revision)*16777619u ^ (unsigned int)reference)*16777619u;
    }
};
inline int AddReference(int hash, __int64 exp, int cost)
{
    return (int)((hash*131i64 + exp%2147483647 + cost) % 2147483647);
}
inline Profile& Current() { static Profile profile; return profile; }
inline int Get(Key k) { return Current().value[k]; }
}

#pragma once

// Both peers are Win32 little-endian. The session toggle follows TRSRO.
// Profile v1 carries OldSro's inventory references and two 24-slot orders.
namespace SroMacro
{
    enum { Request=0x7554, Answer=0xB554, Toggle=0, Save=1, Sync=2,
           Potion=0, Skill=1, Hunt=2, Version=1 };
    struct PotionSettings
    {
        DWORD item[3], enabled[3], percent[3];
        DWORD petItem[5], petMask, petHp, petHunger;
    };
    struct SkillSettings { DWORD order[2][24]; };
    struct HuntSettings { DWORD range, option[8]; };
    struct Profile { PotionSettings potion; SkillSettings skill; HuntSettings hunt; };
    C_ASSERT(sizeof(Profile)==296);

    inline bool Valid(const Profile& p)
    {
        const PotionSettings& v=p.potion;
        if (v.petMask>31 || !v.petHp || v.petHp>100 || !v.petHunger || v.petHunger>100)
            return false;
        for (int i=0;i<3;++i)
            if (v.enabled[i]>1 || (v.enabled[i] && !v.item[i]) || v.percent[i]>(i==2 ? 127U : 100U))
                return false;
        for (int i=0;i<5;++i)
            if ((v.petMask & (1U<<i)) && !v.petItem[i])
                return false;
        const DWORD limits[]={1,2,4,2,1,1,1,1};
        for (int i=0;i<8;++i)
            if (p.hunt.option[i]>limits[i])
                return false;
        return p.hunt.range>=1 && p.hunt.range<=10;
    }
    inline unsigned SectionSize(BYTE feature)
    {
        return feature==Potion ? sizeof(PotionSettings) :
               feature==Skill ? sizeof(SkillSettings) : sizeof(HuntSettings);
    }
    inline void* Section(Profile& p,BYTE feature)
    {
        if (feature==Potion) return &p.potion;
        if (feature==Skill) return &p.skill;
        return &p.hunt;
    }
}

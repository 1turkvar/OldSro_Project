#pragma once

// Both peers are Win32 little-endian. The session toggle follows TRSRO.
// Profile v1 carries OldSro's inventory references and two 24-slot orders.
namespace SroMacro
{
    enum { Request=0x7554, Answer=0xB554, Toggle=0, Save=1, Sync=2, SeedSetting=3, StoreSetting=4,
           Visibility=1, MapSettings=2, FilterSettings=3, FirstArea=4, EndArea=36,
           Potion=0, Skill=1, Hunt=2, Version=2 };
    struct LegacyPotion
    {
        DWORD item[3], enabled[3], percent[3];
        DWORD petItem[5], petMask, petHp, petHunger;
    };
    struct Vigor
    {
        DWORD item,mask,hp,mp;
        bool Valid() const
        {
            return mask<=3 && (!mask || item) && hp>=1 && hp<=100 && mp>=1 && mp<=100;
        }
        bool Needed(DWORD health,DWORD maxHealth,DWORD mana,DWORD maxMana) const
        {
            return ((mask&1) && health<maxHealth && health*100ui64<=maxHealth*(unsigned __int64)hp) ||
                   ((mask&2) && mana<maxMana && mana*100ui64<=maxMana*(unsigned __int64)mp);
        }
    };
    struct PotionSettings : LegacyPotion { Vigor vigor; };
    struct SkillSettings { DWORD order[2][24]; };
    struct HuntSettings { DWORD range, option[8]; };
    struct Profile { PotionSettings potion; SkillSettings skill; HuntSettings hunt; };
    struct LegacyProfile { LegacyPotion potion; SkillSettings skill; HuntSettings hunt; };
    C_ASSERT(sizeof(LegacyProfile)==296);
    C_ASSERT(sizeof(Profile)==312);
    inline void Upgrade(Profile& p,const LegacyProfile& old)
    {
        static_cast<LegacyPotion&>(p.potion)=old.potion;
        p.skill=old.skill;
        p.hunt=old.hunt;
        const Vigor defaults={0,0,50,30};
        p.potion.vigor=defaults;
    }
    inline void ExportLegacy(LegacyProfile& old,const Profile& p)
    {
        old.potion=p.potion;
        old.skill=p.skill;
        old.hunt=p.hunt;
    }

    inline bool Valid(const Profile& p)
    {
        const PotionSettings& v=p.potion;
        if (!v.vigor.Valid()) return false;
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

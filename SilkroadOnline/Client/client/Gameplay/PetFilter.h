#pragma once

#include <windows.h>

class CIItem;
namespace PetFilter
{
    enum Category { GOLD, RARE, WEAPON, ARMOR, SHIELD, ACCESSORY, EQUIPMENT,
                    POTION, SCROLL, ALCHEMY, OTHER, COUNT };
    enum Collector { CHARACTER, PET };
    enum Rule { PRIORITY, OWNERSHIP, GOLD_MIN, LEVEL_MIN, PLAYER_RANGE, PET_RANGE, RESERVE, RULES };
    const DWORD ALL=(1UL<<COUNT)-1;
    const DWORD goldSteps[]={0,100,500,1000,5000,10000,50000};
    const DWORD levelSteps[]={0,10,20,30,40,50,60,70,80,90,100};
    const DWORD playerMeters[]={5,4,3,2,1};
    const DWORD petMeters[]={50,40,30,20,10,5};
    const DWORD limits[]={3,3,_countof(goldSteps),_countof(levelSteps),
                          _countof(playerMeters),_countof(petMeters),6};
    struct Settings
    {
        DWORD enabled, mask[2], rule[RULES];
        void Reset()
        {
            enabled=0;
            mask[CHARACTER]=mask[PET]=ALL;
            for (int i=0;i<RULES;++i) rule[i]=0;
        }
        bool Valid() const
        {
            if (enabled>1 || ((mask[CHARACTER]|mask[PET])&~ALL)) return false;
            for (int i=0;i<RULES;++i)
                if (rule[i]>=limits[i]) return false;
            return true;
        }
        // A negative score excludes the item. Distance breaks ties within a tier.
        int Rank(Collector who,Category kind,double distanceSq,DWORD gold,DWORD level,
                 bool mine,bool party) const
        {
            if (!(mask[who]&(1UL<<kind))) return -1;
            if (rule[OWNERSHIP] && !mine && !(rule[OWNERSHIP]==2 && party)) return -1;
            const DWORD meters=who==PET ? petMeters[rule[PET_RANGE]] : playerMeters[rule[PLAYER_RANGE]];
            if (!(distanceSq<meters*meters*100.0)) return -1;
            if (kind==GOLD && gold<goldSteps[rule[GOLD_MIN]]) return -1;
            if (kind>=RARE && kind<=EQUIPMENT && level<levelSteps[rule[LEVEL_MIN]]) return -1;
            if (rule[PRIORITY]==1) return kind==RARE ? 0 : 1;
            if (rule[PRIORITY]==2) return kind==GOLD ? 0 : 1;
            return 0;
        }
    };
    C_ASSERT(sizeof(Settings)==(3+RULES)*sizeof(DWORD));
    const Settings* Active();
    void Install(DWORD owner,const Settings& settings);
    int Evaluate(const Settings& settings,Collector who,const CIItem* item,double distanceSq);
    void NoteCharacterRequest(DWORD gid);
}

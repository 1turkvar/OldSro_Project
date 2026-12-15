#pragma once
#include <windows.h>
#include <stdlib.h>

// Character-local settings. No entity pointers or runtime timers are serialized.
struct HuntRules
{
    enum { NORMAL, CHAMPION, GIANT, ELITE, UNIQUE, OTHER, CLASSES, LIMIT=24, SLOTS=24 };
    enum { DEFAULT_ORDER, PREFER, EXCLUDE };
    enum { DEFEND=1, HOLD_LOOT=2, ONLY_LIST=4 };
    DWORD mode[CLASSES], berserkMask, flags;
    DWORD species[LIMIT], excludedMask;
    DWORD skills[CLASSES][SLOTS];

    void Clear()
    {
        ZeroMemory(this,sizeof(*this));
        berserkMask=(1U<<CLASSES)-1;
    }
    bool Valid() const
    {
        if (flags>7 || (berserkMask>>CLASSES) || (excludedMask>>LIMIT)) return false;
        for (int i=0;i<CLASSES;++i)
            if (mode[i]>EXCLUDE) return false;
        for (int i=0;i<LIMIT;++i)
        {
            if (!species[i] && (excludedMask&(1U<<i))) return false;
            if (species[i]==DWORD(-1)) return false;
            if (species[i])
                for (int j=0;j<i;++j)
                    if (species[i]==species[j]) return false;
        }
        return true;
    }
    int Find(DWORD id) const
    {
        for (int i=0;i<LIMIT;++i)
            if (species[i]==id) return i;
        return -1;
    }
    bool Set(DWORD id,bool exclude)
    {
        if (!id || id==DWORD(-1)) return false;
        int i=Find(id);
        if (i<0) i=Find(0);
        if (i<0) return false;
        species[i]=id;
        if (exclude) excludedMask|=1U<<i;
        else excludedMask&=~(1U<<i);
        return true;
    }
    bool HasAllowed() const
    {
        for (int i=0;i<LIMIT;++i)
            if (species[i] && !(excludedMask&(1U<<i))) return true;
        return false;
    }
    int Priority(int base,int group,DWORD id,bool attacker) const
    {
        if (base<0 || mode[group]==EXCLUDE) return -1;
        const int index=id ? Find(id) : -1;
        if (index>=0 ? (excludedMask&(1U<<index))!=0 : (flags&ONLY_LIST)!=0) return -1;
        if ((flags&DEFEND) && attacker) return 0;
        if (index>=0) return 1;
        if (mode[group]==PREFER) return 2;
        return 3+base;
    }
};

struct HuntHits
{
    struct Hit { DWORD gid,ref,at; };
    Hit hits[16];
    unsigned next;
    void Reset() { ZeroMemory(this,sizeof(*this)); }
    void Record(DWORD gid,DWORD ref,DWORD now)
    {
        if (!gid || !ref || ref==DWORD(-1)) return;
        for (unsigned i=0;i<_countof(hits);++i)
            if (hits[i].gid==gid)
            {
                hits[i].ref=ref;
                hits[i].at=now;
                return;
            }
        Hit& hit=hits[next];
        next=(next+1)%_countof(hits);
        hit.gid=gid;
        hit.ref=ref;
        hit.at=now;
    }
    bool Recent(DWORD gid,DWORD ref,DWORD now) const
    {
        for (unsigned i=0;i<_countof(hits);++i)
            if (hits[i].gid==gid && hits[i].ref==ref && gid && now-hits[i].at<5000) return true;
        return false;
    }
};

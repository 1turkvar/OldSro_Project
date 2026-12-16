#pragma once
namespace VipBuff
{
    enum { Status=0x36EA, None=0, Iron=1, Bronze, Silver, Gold, Platinum, Top };
    // Existing shards allow these two modes without VIP. Enable on both builds to restrict them.
    const bool RequireVipMacro=false;
    inline bool AllowsMacro(unsigned tier,bool hunt)
    {
        return tier<=Top && tier>=(unsigned)(hunt?Platinum:Gold);
    }
    struct Bonus { int hit,hpmp,attack,absorb,parry,speed,hwan; };
    inline unsigned char Tier(__int64 spent,int rank)
    {
        if(spent>=5000)return rank>0 && rank<=10?Top:Platinum;
        return spent>=1000?Gold:spent>=300?Silver:spent>=100?Bronze:spent>0?Iron:0;
    }
    inline Bonus Get(unsigned tier)
    {
        static const Bonus values[]={
            {0,0,0,0,0,0,0},{0,0,0,0,0,0,0},{5,5,0,0,0,0,0},
            {10,5,0,0,0,0,0},{10,0,10,5,0,0,0},{10,0,10,10,10,5,0},
            {10,0,20,10,10,10,10}
        };
        return values[tier<=Top?tier:0];
    }
    inline const wchar_t* Name(unsigned tier)
    {
        static const wchar_t* names[]={L"",L"Iron",L"Bronze",L"Silver",L"Gold",L"Platinum",L"VIP"};
        return names[tier<=Top?tier:0];
    }
    inline int GaugeChance(int base,unsigned tier)
    {
        int result=base*(100+Get(tier).hwan)/100;
        return result>10000?10000:result;
    }
}

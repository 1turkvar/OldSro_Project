#pragma once
#include <limits.h>
#include <math.h>

namespace GameRates
{
    // The four SR_GameServer keys are positive integer percentages.
    inline int Percent(const char* text)
    {
        if (!text) return 0;
        while (*text==' ' || *text=='\t') ++text;
        int value=0;
        while (*text>='0' && *text<='9')
        {
            int digit=*text++-'0';
            if (value>(INT_MAX-digit)/10) return 0;
            value=value*10+digit;
        }
        while (*text==' ' || *text=='\t' || *text=='\r' || *text=='\n') ++text;
        return *text ? 0 : value;
    }

    struct Experience
    {
        int solo,party;
        unsigned events;
        Experience() : solo(100),party(100),events(0) {}
        void SetEvent(unsigned source,bool active)
        {
            if (active) events|=source;
            else events&=~source;
        }
        double Scale(double base,bool grouped) const
        {
            return base*(grouped ? party : solo)*(events ? 120.0 : 100.0)/10000.0;
        }
    };
    enum { WorldEvent=1, BusinessEvent=2 };
    extern Experience experience;
    void SetEvent(unsigned source,bool active);
    extern int goldPercent;

    // Keep intermediate bonuses wide. The next stage multiplies by 1.0, 0.5 or 0.0.
    inline __int64 Exp(double value)
    {
        if (!(value>0)) return 0;
        return value>=9223372036854775808.0 ? _I64_MAX : (__int64)value;
    }
    inline int Points(double value)
    {
        if (!(value>0)) return 0;
        return value>=INT_MAX ? INT_MAX : (int)value;
    }
    inline int Gold(unsigned int base,int percent,double bonus)
    {
        int count=Points(((double)base*percent)/100.0 + base*bonus);
        return !count && base ? 1 : count;
    }
}

#pragma once
namespace LiveTooltip
{
    enum { MessageId=0x36E9, Version=1, DefaultOld=1 };
    inline bool Apply(unsigned int version,unsigned int value,bool& old)
    {
        if(version!=Version || value>1 || old==(value!=0)) return false;
        old=value!=0;
        return true;
    }
}

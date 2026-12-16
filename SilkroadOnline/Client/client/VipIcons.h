#pragma once
#include "SilkroadOnline/VipBuff.h"

namespace VipIcons
{
    enum { FirstTexture = 12 };
    inline bool Visible(unsigned tier) { return tier >= VipBuff::Iron && tier <= VipBuff::Top; }
    inline const char* Path(unsigned tier)
    {
        static const char* const paths[] = {
            "", "icon\\skill\\etc\\os_vip_1.ddj", "icon\\skill\\etc\\os_vip_2.ddj",
            "icon\\skill\\etc\\os_vip_3.ddj", "icon\\skill\\etc\\os_vip_4.ddj",
            "icon\\skill\\etc\\os_vip_5.ddj", "icon\\skill\\etc\\os_vip_6.ddj"
        };
        return Visible(tier) ? paths[tier] : paths[0];
    }
}

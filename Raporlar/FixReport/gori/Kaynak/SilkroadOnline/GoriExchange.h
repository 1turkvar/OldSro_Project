#pragma once
#include <string>

namespace Gori
{
    // Local payload: NPC, inventory slot (+13), expected source and selected target.
    enum { Equipment = 0x758B, Coupon = 0x7591, MaxChoices = 9,
           EquipmentAck = 0xB58B, CouponAck = 0xB591 };

    // The reply replaces the request direction bits (0x4000 -> 0x8000).
    inline unsigned short ReplyOpcode(unsigned int request)
    {
        return request == Equipment ? EquipmentAck : request == Coupon ? CouponAck : 0;
    }
    // Shared build settings. 150 = 1.5 x Price, 15 = legacy, 0 = free.
    const unsigned int EquipmentPricePercent = 150;
    const bool ApplyRigidRules = true;
    const bool RollPlus = true;
    const bool RollWhite = true;
    const bool RollBlue = true;

    inline unsigned char PlusForRoll(unsigned char current, unsigned int roll)
    {
        if (current || !ApplyRigidRules || !RollPlus) return current;
        return roll < 31 ? 0 : roll < 61 ? 1 : roll < 76 ? 2 : roll < 91 ? 3 : roll < 99 ? 4 : 5;
    }
    inline bool Fee(unsigned __int64 price, unsigned long& value)
    {
        value = 0;
        if (price > 0xFFFFFFFFui64) return false;
        unsigned __int64 gold = price * EquipmentPricePercent / 100;
        if (gold > 0xFFFFFFFFui64) return false;
        value = (unsigned long)gold;
        return true;
    }
    // Both local builds use the same packed 16-bit STypeID.
    // Native TradeGift or local event coupon. SQL still has to enable the exact ID.
    inline bool CouponSource(unsigned short type)
    {
        if ((type & 0x7E) != 0x6C) return false;
        const int group = (type >> 7) & 15, kind = type >> 11;
        return (group == 3 && kind == 16) || (group == 9 && kind == 0);
    }

    inline bool EquipmentSource(unsigned short type)
    {
        if ((type & 0x7E) != 0x2C) return false;
        const int group = (type >> 7) & 15;
        return (group == 6 && (type >> 11) != 16) ||
               (group >= 1 && group <= 3) || (group >= 9 && group <= 11);
    }

    inline bool EquipmentPair(unsigned short from, unsigned short to)
    {
        if (!EquipmentSource(from) || !EquipmentSource(to)) return false;
        const int a = (from >> 7) & 15, b = (to >> 7) & 15;
        if (a == 6 || b == 6) return a == b && (from >> 11) != (to >> 11);
        return a != b && (a <= 3) == (b <= 3) && (from >> 11) == (to >> 11);
    }

    // Replace only a complete weapon/armour family. Keep race, sex, part, grade and rarity.
    inline const char* Choice(const std::string& code, int index, std::string& dest)
    {
        static const char* const families[] = {
            "SWORD","BLADE","SPEAR","TBLADE","BOW",
            "SWORD","TSWORD","AXE","DARKSTAFF","TSTAFF","CROSSBOW","DAGGER","HARP","STAFF",
            "CLOTHES","LIGHT","HEAVY" };
        static const char* const labels[] = {
            "Sword","Blade","Spear","Glaive","Bow",
            "One-handed Sword","Two-handed Sword","Dual Axe","Warlock Rod","Staff","Crossbow",
            "Dagger","Harp","Cleric Rod","Robe","Light Armor","Heavy Armor" };
        size_t pos = code.compare(0,11,"ITEM_EVENT_")==0 ? 11 : 5;
        if (code.compare(0,5,"ITEM_") || code.size() <= pos+3 || index < 0) return NULL;
        const bool eu = !code.compare(pos,3,"EU_");
        if (!eu && code.compare(pos,3,"CH_")) return NULL;
        pos += 3;
        bool armor = !code.compare(pos,2,"M_") || !code.compare(pos,2,"W_");
        if (armor) pos += 2;
        size_t end = code.find('_',pos);
        if (end == std::string::npos || end+3 >= code.size() || code[end+3]!='_' ||
            code[end+1]<'0' || code[end+1]>'9' || code[end+2]<'0' || code[end+2]>'9') return NULL;
        int degree = (code[end+1]-'0')*10 + code[end+2]-'0';
        if (degree < 1 || degree > 15) return NULL;
        int first = armor ? 14 : eu ? 5 : 0;
        int last = armor ? 17 : eu ? 14 : 5;
        int src = first;
        while (src < last && code.compare(pos,end-pos,families[src])) ++src;
        if (src == last) return NULL;
        for (int i=first;i<last;++i)
        {
            if (i==src || index-- != 0) continue;
            dest = code;
            dest.replace(pos,end-pos,families[i]);
            if (armor && !eu) return i==14 ? "Garment" : i==15 ? "Protector" : "Armor";
            return labels[i];
        }
        return NULL;
    }
}

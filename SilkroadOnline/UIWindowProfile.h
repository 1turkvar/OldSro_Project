#pragma once
namespace UIProfile
{
    // Stable wire bit positions. OldTooltip keeps its original two-byte message.
    enum Key {
        Tooltip, CombatLog, DisableTargetMenu, BuffWnd,
        MainPopupTabs, UnderBar, Quest, WorldMap, ItemMall, StallNetwork, Enchant,
        AlchemyTabs, Cos, Exchange, SkillName, Target, Login, ExtQuickSlot,
        MacroBot, ItemLinking, AchievementTitle, Guild, Cape, OldOption, Count
    };
    enum { LegacyVersion=2, GuildVersion=3, Version=4, PayloadBytes=5 };
    inline unsigned long Bit(int i){return 1UL<<i;}
    inline unsigned long Mask(){return (Bit(Cape)-2UL)|Bit(OldOption);}
    inline unsigned long Defaults(){return Mask() & ~(Bit(BuffWnd)|Bit(Guild)|Bit(OldOption));}
    inline bool Valid(unsigned long flags){return !(flags & ~Mask());}
    inline bool Live(int i){return i>=Tooltip && i<=BuffWnd;}
    inline bool Editable(int i){return i>=Tooltip && i<Count && i!=Cape;}
    // Old files lack bit 23 and must still open CIFOption. Store the opt-out.
    inline bool Enabled(unsigned long flags,int i){return ((flags & Bit(i))!=0)!=(i==OldOption);}
    inline bool Decode(unsigned int version,unsigned long flags,unsigned long& pending)
    {
        if(!Valid(flags)) return false;
        if(version==LegacyVersion || version==GuildVersion)
        {
            if(flags & Bit(OldOption)) return false;
            flags|=pending & Bit(OldOption);
        }
        else if(version!=Version) return false;
        if(version==LegacyVersion)
        {
            if(flags & Bit(Guild)) return false;
            // v2 has no opinion on the independent classic guild setting.
            flags|=pending & Bit(Guild);
        }
        pending=flags;
        return true;
    }
    inline bool Set(unsigned long& flags,int i,int value)
    {
        if(!Editable(i) || i==Tooltip || !Valid(flags)) return false;
        if(i==AlchemyTabs)
        {
            if(value!=2 && value!=4) return false;
            value=value==4;
        }
        else if(value!=0 && value!=1) return false;
        if(i==OldOption) value=!value;
        if(value) flags|=Bit(i); else flags&=~Bit(i);
        return true;
    }
    inline int Value(unsigned long flags,int i)
    {
        return i==AlchemyTabs ? (Enabled(flags,i)?4:2) : (Enabled(flags,i)?1:0);
    }
}

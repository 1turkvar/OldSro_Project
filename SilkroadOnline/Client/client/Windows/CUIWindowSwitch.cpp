#include "CUIWindowSwitch.h"
#include "SilkroadOnline/UIProfileFile.h"
#include "ClientLog.h"
#include "SilkroadOnline/LiveTooltip.h"
#include "SilkroadOnline/OldCapeOptions.h"
#include "SilkroadOnline/ItemLinkCommon.h"
#include "SilkroadOnline/TitleAchievementCommon.h"

namespace
{
    struct CachePolicy : UIProfile::WindowPolicy
    {
        static const char* Name(){return "UIWindowSwitch.cache";}
    };
    typedef UIProfile::Store<CachePolicy> Cache;
    std::string CacheDirectory()
    {
        char path[MAX_PATH];
        DWORD size=GetModuleFileNameA(NULL,path,MAX_PATH);
        if(!size || size>=MAX_PATH) return "";
        char* slash=strrchr(path,'\\');
        if(!slash) return "";
        slash[1]=0;
        return path;
    }
}

CUIWindowSwitch::CUIWindowSwitch()
    : OldAlchemyTabCount(4),
      bOldMainPopupTabs(true),
      bOldUnderBar(true),
      bOldQuest(true),
      bOldWorldMap(true),
      bOldItemMall(true),
      bOldGuild(false),
      bOldStallNetwork(true),
      bOldEnchant(true),
      bOldCos(true),
      bDisableTargetMenu(true),
      bOldCombatLog(true),
      bOldExchange(true),
      bOldTooltip(LiveTooltip::DefaultOld!=0),
      bOldSkillName(true),
      bOldSettings(true),
      bOldTarget(true),
      bOldCape(OldCapeOptions::Enabled),
      oldBuffWnd(false),
      bOldLogin(true),
      bNewExtQuickSlot(true),
      bSroMacroBot(true),
      bItemLinking(ItemLinkCommon::Enabled),
      bAchievementTitleSystem(TitleAchievementCommon::Enabled),
      pending(UIProfile::Defaults())
{
    Cache::Profile cached;
    if(Cache::Read(CacheDirectory(),cached) && cached.revision) pending=cached.old;
    BeginCharacterSelect();
    BeginInterface();
}

void CUIWindowSwitch::BeginCharacterSelect()
{
    bOldLogin=UIProfile::Enabled(pending,UIProfile::Login);
}

void CUIWindowSwitch::BeginInterface()
{
    using namespace UIProfile;
    bOldMainPopupTabs=Enabled(pending,MainPopupTabs);
    bOldUnderBar=Enabled(pending,UnderBar);
    bOldGuild=Enabled(pending,Guild);
    bOldQuest=Enabled(pending,Quest);
    bOldWorldMap=Enabled(pending,WorldMap);
    bOldItemMall=Enabled(pending,ItemMall);
    bOldStallNetwork=Enabled(pending,StallNetwork);
    bOldEnchant=Enabled(pending,Enchant);
    OldAlchemyTabCount=Value(pending,AlchemyTabs);
    bOldCos=Enabled(pending,Cos);
    bOldExchange=Enabled(pending,Exchange);
    bOldSkillName=Enabled(pending,SkillName);
    bOldSettings=Enabled(pending,OldOption);
    bOldTarget=Enabled(pending,Target);
    bNewExtQuickSlot=Enabled(pending,ExtQuickSlot);
    bSroMacroBot=Enabled(pending,MacroBot);
    bItemLinking=ItemLinkCommon::Enabled && Enabled(pending,ItemLinking);
    bAchievementTitleSystem=TitleAchievementCommon::Enabled && Enabled(pending,AchievementTitle);
}

void CUIWindowSwitch::ReceiveProfile(unsigned int version,unsigned long flags)
{
    using namespace UIProfile;
    if(!Decode(version,flags,pending)) return;
    const bool oldMenu=bDisableTargetMenu,oldGap=oldBuffWnd;
    bDisableTargetMenu=Enabled(flags,DisableTargetMenu);
    bOldCombatLog=Enabled(flags,CombatLog);
    oldBuffWnd=Enabled(flags,BuffWnd);
    RefreshLiveWindows(!oldMenu && bDisableTargetMenu,oldGap!=oldBuffWnd);

    // Cache structural settings only. Combat, menu and buffs come from the active server.
    const unsigned long live=Bit(CombatLog)|Bit(DisableTargetMenu)|Bit(BuffWnd);
    const unsigned long structural=(pending & ~live) | (Defaults() & live);
    const std::string dir=CacheDirectory();
    Cache::Profile previous;
    if(!Cache::Read(dir,previous) || (previous.old!=structural && !Cache::Publish(dir,previous,structural)))
        ClientLog_Write(CLOG_WARN,"UIWindowSwitch","Cannot persist %sUIWindowSwitch.cache. Session only.",dir.c_str());
    ClientLog_Write(CLOG_INFO,"UIWindowSwitch","Profile %08lX. Structural changes pending next interface.",pending);
}

CUIWindowSwitch& CUIWindowSwitch::Instance()
{
    static CUIWindowSwitch s_instance;
    return s_instance;
}

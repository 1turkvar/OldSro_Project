#include "CUIWindowSwitch.h"
#include "SilkroadOnline/LiveTooltip.h"
#include "SilkroadOnline/OldCapeOptions.h"
#include "SilkroadOnline/ItemLinkCommon.h"
#include "SilkroadOnline/TitleAchievementCommon.h"

CUIWindowSwitch::CUIWindowSwitch()
    : bOldMainPopupTabs(true),
      bOldUnderBar(true),
      bOldQuest(true),
      bOldWorldMap(true),
      bOldItemMall(true),
      bOldGuild(true),
      bOldStallNetwork(true),
      bOldEnchant(true),
      bOldCos(true),
      bDisableTargetMenu(true),
      bOldCombatLog(true),
      bOldExchange(true),
      bOldTooltip(LiveTooltip::DefaultOld!=0),
      bOldSkillName(true),
      bOldTarget(true),
      bOldCape(OldCapeOptions::Enabled),
      oldBuffWnd(false),
      bOldLogin(true),
      bNewExtQuickSlot(true),
      bSroMacroBot(true),
      bItemLinking(ItemLinkCommon::Enabled),
      bAchievementTitleSystem(TitleAchievementCommon::Enabled)
{
}

CUIWindowSwitch& CUIWindowSwitch::Instance()
{
    static CUIWindowSwitch s_instance;
    return s_instance;
}

#pragma once

// Central C++ switch controlling which legacy (CIF*) vs new (CNIF* / CIFNew*) UI windows are active.
// SR_Config supplies UIWindowProfile.h settings. Keep structural flags stable while windows exist.
class CUIWindowSwitch
{
public:
    static CUIWindowSwitch& Instance();
    int OldAlchemyTabCount; // 2 = combined material page, 4 = separate material pages
    void ReceiveProfile(unsigned int version,unsigned long flags);
    void BeginInterface();
    void BeginCharacterSelect();
    static void RefreshLiveWindows(bool closeMenu,bool layoutBuffs);

    // true = Legacy (Old UI, CIF*), false = New UI (CNIF* / CIFNew*)
    bool bOldMainPopupTabs;   // Show tab buttons (10..16) inside CIFMainPopup
    bool bOldUnderBar;        // Use CIFUnderBar instead of CNIFUnderMenuBar
    bool bOldQuest;           // Use CIFQuest (panel 76 of CIFMainPopup) instead of CNIFQuest
    bool bOldWorldMap;        // Use CIFWorldMap instead of CNIFWorldMap
    bool bOldItemMall;        // Use CIFItemMall instead of CIFNewItemMall
    bool bOldGuild;           // Classic guild at next interface creation. NIF remains the data and dialog owner.
    bool bOldStallNetwork;    // Use CIFStallNetwork instead of CNIFStallNetwork / CNIFOpenMarket
    bool bOldEnchant;         // Use legacy alchemy/enchant instead of CNIFEnchantWnd
    bool bOldCos;             // Use legacy COS command bar (toggle button + end cap)
    bool bDisableTargetMenu;  // Disable CNIFTargetMenu right-click menu (CIFTargetWindow stays active)
    bool bOldCombatLog;       // Log player combat damage/blocks to CIFSystemMessage
    bool bOldExchange;        // Use compact legacy CIFExchange without 3D previews/log box
    bool bOldTooltip;         // Use legacy item tooltip layout without socket/adv. elixir/second bubble
    bool bOldSkillName;       // Align mastery name (+45px) and hide extra skill name labels (0x14202..0x14205) in CIFSkillBoard
    bool bOldSettings;        // Use legacy CIFOption (resinfo\ifoption.txt) instead of CNIFOption (res_ui\optionwnd.2dt)
    bool bOldTarget;          // Use compact CommonEnemyPage (no Lv box) for normal mobs in CIFTargetWindow
    bool bOldCape;            // Select Free PvP by equipping the cape item.
    bool oldBuffWnd;          // true = no leading gap, false = leave one icon cell before the buff board icons
    bool bOldLogin;           // Use legacy China Wharf (0x5fbc) character select scene instead of Europe (0x6951)
    bool bNewExtQuickSlot;    // Enable VSRO274 multi-page ExtQuickSlot (F5..F8, 41..80) + ExtQuickSlotSecond (81..120)
    bool bSroMacroBot;        // Enable SRO Macro and route AutoPotion to its potion tab
    bool bItemLinking;        // Enable CTRL+LMB item linking in chat windows
    bool bAchievementTitleSystem; // Enable Achievement & Title window (D hotkey)

private:
    unsigned long pending;
    CUIWindowSwitch();
    CUIWindowSwitch(const CUIWindowSwitch&);
    CUIWindowSwitch& operator=(const CUIWindowSwitch&);
};

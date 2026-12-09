#pragma once

// Central C++ switch controlling which legacy (CIF*) vs new (CNIF* / CIFNew*) UI windows are active.
// Modify the default flags in CUIWindowSwitch::CUIWindowSwitch() (CUIWindowSwitch.cpp) and rebuild.
class CUIWindowSwitch
{
public:
    static CUIWindowSwitch& Instance();

    // true = Legacy (Old UI, CIF*), false = New UI (CNIF* / CIFNew*)
    bool bOldMainPopupTabs;   // Show tab buttons (10..16) inside CIFMainPopup
    bool bOldUnderBar;        // Use CIFUnderBar instead of CNIFUnderMenuBar
    bool bOldQuest;           // Use CIFQuest (panel 76 of CIFMainPopup) instead of CNIFQuest
    bool bOldWorldMap;        // Use CIFWorldMap instead of CNIFWorldMap
    bool bOldItemMall;        // Use CIFItemMall instead of CIFNewItemMall
    bool bOldGuild;           // Use CIFCommunity instead of CNIFGuildWnd
    bool bOldStallNetwork;    // Use CIFStallNetwork instead of CNIFStallNetwork / CNIFOpenMarket
    bool bOldEnchant;         // Use legacy alchemy/enchant instead of CNIFEnchantWnd
    bool bOldCos;             // Use legacy COS command bar (toggle button + end cap)
    bool bDisableTargetMenu;  // Disable CNIFTargetMenu right-click menu (CIFTargetWindow stays active)
    bool bOldCombatLog;       // Log player combat damage/blocks to CIFSystemMessage
    bool bOldExchange;        // Use compact legacy CIFExchange without 3D previews/log box
    bool bOldTooltip;         // Use legacy item tooltip layout without socket/adv. elixir/second bubble

private:
    CUIWindowSwitch();
    CUIWindowSwitch(const CUIWindowSwitch&);
    CUIWindowSwitch& operator=(const CUIWindowSwitch&);
};

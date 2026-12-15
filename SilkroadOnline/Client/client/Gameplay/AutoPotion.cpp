#include "AutoPotion.h"
#include "CIFMainPopup.h"
#include "CIFInventory.h"
#include "CSOItem.h"
#include "Data/CItemData.h"
#include "Data/CCharacterData.h"
#include "CGlobalDataManager.h"
#include "CCOSDataMgr.h"
#include "SCOSInfo.h"
#include "CGFXMainFrame.h"
#include "TypeID.h"
#include <stdio.h>

#include "BSLib/BSDebug.h"                  // BS_ASSERT_DIALOG
#include "CICPlayer.h"               // g_pLocalPlayer
#include "CGInterface.h"             // g_pCGInterface (the potion timers)
#include "CNInterfaceResource.h"     // g_NInterfaceResource
#include "CNIFUnderMenuBar.h"        // the shortcut slots
#include "CIFUnderBar.h"             // the old under-bar shortcut slots
#include "CUIWindowSwitch.h"         // bOldUnderBar
#include "ClientLog.h"
#include "MsgStreamBuffer.h"         // CMsgStreamBuffer
#include "CGame.h"                   // BeginNetRequest / SendNetMessage

namespace
{
    DWORD s_characterItems[AUTO_POTION_COUNT] = {0};
    SroMacro::Vigor s_vigor={0,0,50,30};
    DWORD s_lastDrink=0;
    bool s_drinking=false;
    bool s_inventoryPotions = false;
    bool s_macroPotionPaused = true;

    int FindPotion(CIFInventory& bag, DWORD refId, bool pet, int option)
    {
        if (!refId)
            return -1;
        for (int i=0;i<bag.GetItemListSize();++i)
        {
            CSOItem* item=bag.GetItemAt(i);
            if (item && item->IsValid() && item->GetRefItemId()==refId && IsMacroPotionItem(*item,pet,option))
                return i;
        }
        return -1;
    }

    const DWORD NIF_UNDER_MENU_BAR          = 175;      // CNInterfaceResource::GetInterface
    const WORD  OPCODE_AUTO_POTION_SETTINGS = 0x7158;
    const BYTE  AUTO_POTION_SETTINGS_KIND   = 2;        // the first byte of 0x7158

    // CGInterface timers of the three entries (CGInterface::OnTimer 0x789820).
    const DWORD TIMER_AUTO_POTION_HEALTH    = 14;
    const DWORD TIMER_AUTO_POTION_MANA      = 15;
    const DWORD TIMER_AUTO_POTION_CURE      = 16;

    const WORD  STATE_BIT_ALIVE             = 0x0001;   // CICharactor::m_wActiveStates, state 0
    // CICharactor::m_dwAbnormalMask bits (names ours, vSRO abnormal-state order).
    const DWORD ABNORMAL_ZOMBIE             = 0x00000020;   // no HP potion
    bool TryVigor(CIFInventory* bag)
    {
        if (!bag || !s_vigor.mask || !g_pLocalPlayer || !g_pCGInterface ||
            (g_pLocalPlayer->m_dwAbnormalMask & ABNORMAL_ZOMBIE)) return false;
        const DWORD now=GetTickCount();
        if (s_drinking && now-s_lastDrink<AUTO_POTION_DEFAULT_INTERVAL) return true;
        if (!s_vigor.Needed(g_pLocalPlayer->m_dwUnknown450,g_pLocalPlayer->m_dwMaxHealth,
                            g_pLocalPlayer->m_dwMana,g_pLocalPlayer->m_dwMaxMana)) return false;
        const int slot=FindPotion(*bag,s_vigor.item,false,MACRO_VIGOR);
        if (slot<0 || !g_pCGInterface->SendUseItemPacket(slot,-1,-1)) return false;
        s_lastDrink=now;
        s_drinking=true;
        return true;
    }


    const DWORD ABNORMAL_STUN               = 0x00004000;   // no cure potion

    // The packed form of one entry (ApplyPackedSettings / SendSettings).
    const WORD  PACKED_ENABLED              = 0x8000;
    const WORD  PACKED_PERCENT_MASK         = 0x7F00;
    const BYTE  PACKED_CUSTOM_INTERVAL      = 0x80;
    const BYTE  PACKED_INTERVAL_MASK        = 0x7F;
}

// 0x82D010. m_bCustomInterval is not set by the original (operator new memory).
CAutoPotion::CAutoPotion()
    : m_dwInterval(AUTO_POTION_DEFAULT_INTERVAL)
{
}

// 0x82CCC0
CAutoPotion::~CAutoPotion()
{
}

// 0x82CD50
SAutoPotionConfig* CAutoPotion::GetPotionConfig(BYTE byType)
{
    BS_ASSERT_DIALOG(byType < AUTO_POTION_COUNT);
    return &m_aConfig[byType];
}

// 0x82CCD0
void CAutoPotion::SetPotionEnabled(BYTE byType, BYTE bEnabled)
{
    if (byType >= AUTO_POTION_COUNT)
        return;
    m_aConfig[byType].bEnabled = bEnabled;
    m_aConfig[byType].bTimerRunning = 0;
}

// 0x82CCF0
void CAutoPotion::SetPotionSlotValue(BYTE byType, BYTE byMode, DWORD dwSlot)
{
    if (byType >= AUTO_POTION_COUNT)
        return;
    if (byMode == AUTO_POTION_ACTION_USE_SHORTCUT)
    {
        m_aConfig[byType].action.byMode = AUTO_POTION_ACTION_USE_SHORTCUT;
        m_aConfig[byType].action.dwSlot = (dwSlot >= AUTO_POTION_MAX_SLOT) ? AUTO_POTION_MAX_SLOT : dwSlot;
    }
    m_aConfig[byType].bTimerRunning = 0;
}

// 0x82D060
void CAutoPotion::SetPotionConfig(BYTE byType, BYTE bEnabled, BYTE byPercent, BYTE byMode, DWORD dwSlot)
{
    if (byType >= AUTO_POTION_COUNT)
        return;
    m_aConfig[byType].bEnabled = bEnabled;
    m_aConfig[byType].byPercent = byPercent;
    SetPotionSlotValue(byType, byMode, dwSlot);
    m_aConfig[byType].bTimerRunning = 0;
    UpdatePotionThreshold(byType);
}

// 0x82D0B0
void CAutoPotion::SetPotionPercentage(BYTE byType, BYTE byPercent)
{
    if (byType >= AUTO_POTION_COUNT)
        return;
    m_aConfig[byType].byPercent = byPercent;
    m_aConfig[byType].bTimerRunning = 0;
    UpdatePotionThreshold(byType);
}

// 0x82CDB0. The rate is a float (percent / 100.0), the product is truncated through __int64.
void CAutoPotion::UpdatePotionThreshold(BYTE byType)
{
    BS_ASSERT_DIALOG(byType < AUTO_POTION_COUNT);
    if (!g_pLocalPlayer)
        return;
    DWORD dwMax = 1;
    if (byType == AUTO_POTION_HEALTH)
        dwMax = g_pLocalPlayer->m_dwMaxHealth;
    else if (byType == AUTO_POTION_MANA)
        dwMax = g_pLocalPlayer->m_dwMaxMana;
    float fRate = (float)(m_aConfig[byType].byPercent / 100.0);
    m_aConfig[byType].dwThreshold = (DWORD)(__int64)(fRate * (double)dwMax);
}

// 0x82CE90
void CAutoPotion::UseConfiguredPotion(BYTE byType)
{
    BS_ASSERT_DIALOG(byType < AUTO_POTION_COUNT);
    if (s_macroPotionPaused && CUIWindowSwitch::Instance().bSroMacroBot)
        return;
    if (s_inventoryPotions)
    {
        if (!g_pCGInterface || !g_pLocalPlayer || !(g_pLocalPlayer->m_wActiveStates & STATE_BIT_ALIVE) ||
            g_pCGInterface->m_bInputLock || g_pCGInterface->IsUiBlockingInput(0) ||
            g_pCGInterface->IsTargetingModeActive() || CGWnd::s_pDragWindow)
            return;
        if ((byType==AUTO_POTION_HEALTH && g_pLocalPlayer->m_dwUnknown450>=g_pLocalPlayer->m_dwMaxHealth) ||
            (byType==AUTO_POTION_MANA && g_pLocalPlayer->m_dwMana>=g_pLocalPlayer->m_dwMaxMana))
            return;
        CIFMainPopup* popup=g_pCGInterface->GetMainPopup();
        CIFInventory* bag=popup ? popup->GetInventory() : NULL;
        if (byType!=AUTO_POTION_CURE && TryVigor(bag)) return;
        const int slot=bag ? FindPotion(*bag,s_characterItems[byType],false,byType) : -1;
        if (slot>=0)
            g_pCGInterface->SendUseItemPacket(slot,-1,-1);
        return;
    }
    SAutoPotionAction& action = m_aConfig[byType].action;
    if (action.byMode != AUTO_POTION_ACTION_USE_SHORTCUT ||
        !action.dwSlot || action.dwSlot > AUTO_POTION_MAX_SLOT)
        return;
    if (CUIWindowSwitch::Instance().bOldUnderBar)
    {
        if (g_pCGInterface)
        {
            CIFUnderBar* pOldBar = static_cast<CIFUnderBar*>(g_pCGInterface->GetChildById(12));
            if (pOldBar && pOldBar->CanUseQuickSlotItem((int)action.dwSlot))
            {
                ClientLog_Write(CLOG_UI, "AUTOPOT", "Use old bar type=%u slot=%u", (unsigned)byType, (unsigned)action.dwSlot);
                pOldBar->ActivateQuickSlot((int)action.dwSlot);
            }
        }
        return;
    }
    CNIFUnderMenuBar* pBar = static_cast<CNIFUnderMenuBar*>(g_NInterfaceResource.GetInterface(NIF_UNDER_MENU_BAR));
    if (pBar && pBar->CanUseItemShortcut(action.dwSlot))
        pBar->UseShortcutSlot(action.dwSlot);
}

void CAutoPotion::StartPotionTimer(BYTE byType, DWORD dwTimerId)
{
    if (m_aConfig[byType].bTimerRunning)
        return;
    m_aConfig[byType].bTimerRunning = 1;
    DWORD dwInterval = AUTO_POTION_DEFAULT_INTERVAL;
    if (m_bCustomInterval)
        dwInterval = GetInterval();
    g_pCGInterface->AddTimer(dwTimerId, dwInterval);
}

void CAutoPotion::StopPotionTimer(BYTE byType, DWORD dwTimerId)
{
    m_aConfig[byType].bTimerRunning = 0;
    g_pCGInterface->KillTimer(dwTimerId);
}

// 0x82D0E0: no HP potion while the player is a zombie (the timer keeps running).
void CAutoPotion::UpdateHealthPotion()
{
    if (!g_pLocalPlayer || !m_aConfig[AUTO_POTION_HEALTH].bEnabled)
        return;
    if ((g_pLocalPlayer->m_wActiveStates & STATE_BIT_ALIVE)
        && g_pLocalPlayer->m_dwUnknown450 /* the current HP */ <= m_aConfig[AUTO_POTION_HEALTH].dwThreshold)
    {
        if (!(g_pLocalPlayer->m_dwAbnormalMask & ABNORMAL_ZOMBIE))
            UseConfiguredPotion(AUTO_POTION_HEALTH);
        StartPotionTimer(AUTO_POTION_HEALTH, TIMER_AUTO_POTION_HEALTH);
    }
    else
    {
        StopPotionTimer(AUTO_POTION_HEALTH, TIMER_AUTO_POTION_HEALTH);
    }
}

// 0x82D160
void CAutoPotion::UpdateManaPotion()
{
    if (!g_pLocalPlayer || !m_aConfig[AUTO_POTION_MANA].bEnabled)
        return;
    if ((g_pLocalPlayer->m_wActiveStates & STATE_BIT_ALIVE)
        && g_pLocalPlayer->m_dwMana <= m_aConfig[AUTO_POTION_MANA].dwThreshold)
    {
        UseConfiguredPotion(AUTO_POTION_MANA);
        StartPotionTimer(AUTO_POTION_MANA, TIMER_AUTO_POTION_MANA);
    }
    else
    {
        StopPotionTimer(AUTO_POTION_MANA, TIMER_AUTO_POTION_MANA);
    }
}

// 0x82D1D0: no cure potion while stunned (the timer keeps running).
void CAutoPotion::UpdateCurePotion()
{
    if (!g_pLocalPlayer || !m_aConfig[AUTO_POTION_CURE].bEnabled)
        return;
    if ((g_pLocalPlayer->m_wActiveStates & STATE_BIT_ALIVE) && g_pLocalPlayer->m_dwAbnormalMask)
    {
        if (!(g_pLocalPlayer->m_dwAbnormalMask & ABNORMAL_STUN))
            UseConfiguredPotion(AUTO_POTION_CURE);
        StartPotionTimer(AUTO_POTION_CURE, TIMER_AUTO_POTION_CURE);
    }
    else
    {
        StopPotionTimer(AUTO_POTION_CURE, TIMER_AUTO_POTION_CURE);
    }
}

// 0x82CF60. Bit 15 enabled, bits 8..14 percent. The low byte holds a one-based
// page and position (1..10) in separate nibbles. Slot 40 = 0x4A, slot 120 = 0xCA.
// The interval byte stores the custom flag and a count of 100 ms units.
BYTE CAutoPotion::ApplyPackedSettings(WORD wHealth, WORD wMana, WORD wCure, BYTE byInterval)
{
    for (int i = 0; i < AUTO_POTION_COUNT; ++i)
    {
        WORD wPacked = 0;
        if (i == AUTO_POTION_HEALTH)
            wPacked = wHealth;
        else if (i == AUTO_POTION_MANA)
            wPacked = wMana;
        else if (i == AUTO_POTION_CURE)
            wPacked = wCure;

        SAutoPotionConfig& config = m_aConfig[i];
        config.byPercent = (BYTE)((wPacked & PACKED_PERCENT_MASK) >> 8);
        config.action.byMode = AUTO_POTION_ACTION_USE_SHORTCUT;
        const int page = (wPacked >> 4) & 0x0F;
        const int position = wPacked & 0x0F;
        const int slot = (page - 1) * 10 + position;
        config.action.dwSlot = page && position >= 1 && position <= 10 &&
            slot <= AUTO_POTION_MAX_SLOT ? slot : 0;
        config.bEnabled = (wPacked & PACKED_ENABLED) && config.action.dwSlot ? 1 : 0;
        config.bTimerRunning = 0;
        // Max HP/MP may already have been received before the character settings.
        UpdatePotionThreshold((BYTE)i);
    }
    m_dwInterval = 100 * (byInterval & PACKED_INTERVAL_MASK);
    m_bCustomInterval = byInterval >> 7;
    return m_bCustomInterval;
}

// 0x82D2E0
void CAutoPotion::SendSettings()
{
    if (!BeginNetRequest(OPCODE_AUTO_POTION_SETTINGS, FALSE))
        return;
    CMsgStreamBuffer msg(OPCODE_AUTO_POTION_SETTINGS);
    msg << AUTO_POTION_SETTINGS_KIND;
    for (int i = 0; i < AUTO_POTION_COUNT; ++i)
    {
        const SAutoPotionConfig& config = m_aConfig[i];
        WORD wPacked = (WORD)((config.byPercent << 8) & PACKED_PERCENT_MASK);
        BYTE byTens = 0;
        BYTE byUnits = 0;
        if (config.action.dwSlot)
        {
            byTens  = (BYTE)(config.action.dwSlot / 10);
            byUnits = (BYTE)(config.action.dwSlot % 10);
            if (byUnits)
                ++byTens;
            else
                byUnits = 10;
        }
        wPacked |= (WORD)((byUnits & 0x0F) | ((byTens & 0x0F) << 4));
        if (config.bEnabled)
            wPacked |= PACKED_ENABLED;
        msg << wPacked;
    }
    BYTE byInterval = (BYTE)(m_dwInterval / 100);
    if (m_bCustomInterval)
        byInterval |= PACKED_CUSTOM_INTERVAL;
    msg << byInterval;
    SendNetMessage(&msg);
}


namespace
{
    const int PET_INVENTORY_AREA = 70; // Same inventory target area used by SendUseItemPacket.
    const BYTE PET_COMBAT_TYPE = 3;
    const BYTE PET_READY_STATE = 3;
    const BYTE PET_DEAD_STATE = 4;
    const unsigned int PET_OPTION_MASK = (1U << PET_OPTION_COUNT) - 1;
    SPetPotionSettings s_petSettings = { 0, 80, 76 };
    LWString s_petOwner;
    DWORD s_petRetryAt = 0;
    int s_nextPetSupply = 0;

    bool GetPetSettingsPath(wchar_t* path, size_t capacity)
    {
        if (!g_pMainFrame)
            return false;
        wchar_t program[MAX_PATH];
        if (!MultiByteToWideChar(CP_ACP, 0, g_pMainFrame->m_szProgramDir, -1, program, _countof(program)))
            return false;
        wchar_t directory[MAX_PATH];
        if (swprintf_s(directory, _countof(directory), L"%s\\Setting", program) < 0)
            return false;
        if (!CreateDirectoryW(directory, NULL) && GetLastError() != ERROR_ALREADY_EXISTS)
            return false;
        return swprintf_s(path, capacity, L"%s\\MacroPet.ini", directory) >= 0;
    }

    bool PetSettingsValid(const SPetPotionSettings& settings)
    {
        return !(settings.enabled & ~PET_OPTION_MASK) &&
            settings.hpPercent >= 1 && settings.hpPercent <= 100 &&
            settings.hungerPercent >= 1 && settings.hungerPercent <= 100;
    }

    bool PetOptionEnabled(PetPotionOption option)
    {
        return (s_petSettings.enabled & (1U << option)) != 0;
    }

    void ApplyInventorySettings(CAutoPotion& potion, const DWORD* items, const BYTE* enabled, const BYTE* percent)
    {
        s_inventoryPotions = true;
        for (BYTE i=0;i<AUTO_POTION_COUNT;++i)
        {
            s_characterItems[i]=items[i];
            potion.SetPotionConfig(i,enabled[i] && items[i],percent[i],
                AUTO_POTION_ACTION_USE_SHORTCUT,0);
        }
    }

    int FindCombatPetScroll(CIFInventory& bag, DWORD refId)
    {
        int found=-1;
        for (int i=0;i<bag.GetItemListSize();++i)
        {
            CSOItem* item=bag.GetItemAt(i);
            if (!item || !item->IsValid() || (refId && item->GetRefItemId()!=refId) ||
                !IsMacroPotionItem(*item,true,PET_SUMMON))
                continue;
            if (found >= 0)
                return -1;
            found=i;
        }
        return found;
    }
}

bool IsMacroPotionItem(CSOItem& item, bool pet, int option)
{
    const SItemRecord* record=item.GetRefObjData();
    if (!item.IsValid() || !record || !record->byCanUse)
        return false;
    const STypeID type(record->wTypeBits);
    const BYTE kind=type.GetTID4();
    if (!pet)
    {
        switch (option)
        {
        case AUTO_POTION_HEALTH: return type.IsTypeId_3_3_1() && kind==1;
        case AUTO_POTION_MANA:   return type.IsTypeId_3_3_1() && kind==2;
        case MACRO_VIGOR:       return type.IsTypeId_3_3_1_3();
        case AUTO_POTION_CURE:   return type.IsTypeId_3_3_2() && (kind==1 || kind==6);
        }
        return false;
    }
    switch (option)
    {
    case PET_HP:    return type.IsTypeId_3_3_1() && kind==4;
    case PET_FEED:  return type.IsTypeId_3_3_1() && kind==9;
    case PET_CURE:  return type.IsTypeId_3_3_2() && kind==7;
    case PET_REVIVE:return type.IsTypeId_3_3_1() && kind==6;
    case PET_SUMMON:
        if (type.IsTypeId_3_2_1() && item.GetCosRefObjId())
        {
            CCharacterData* data=g_GlobalDataManager.FindCharacterDataOnDemand(item.GetCosRefObjId());
            return data && STypeID(data->GetRecord()->wTypeBits).IsTypeId_1_2_3_3();
        }
    }
    return false;
}

DWORD GetMacroPotionItem(int option)
{
    return option>=0 && option<AUTO_POTION_COUNT ? s_characterItems[option] : 0;
}

void ApplyMacroPotionProfile(CAutoPotion& potion,const DWORD* items,const BYTE* enabled,const BYTE* percent,
                            const SPetPotionSettings& pet)
{
    ApplyInventorySettings(potion,items,enabled,percent);
    s_petSettings=pet;
}

SroMacro::Vigor GetMacroVigor() { return s_vigor; }
void SetMacroVigor(const SroMacro::Vigor& value)
{
    if (value.Valid()) s_vigor=value;
}

void TickMacroPotions(CAutoPotion& potion)
{
    if (!s_inventoryPotions)
        return;
    if (s_vigor.mask && !s_macroPotionPaused && g_pLocalPlayer && g_pCGInterface &&
        (g_pLocalPlayer->m_wActiveStates & STATE_BIT_ALIVE) && !g_pCGInterface->m_bInputLock &&
        !g_pCGInterface->IsUiBlockingInput(0) && !g_pCGInterface->IsTargetingModeActive() && !CGWnd::s_pDragWindow)
    {
        CIFMainPopup* popup=g_pCGInterface->GetMainPopup();
        if (popup) TryVigor(popup->GetInventory());
    }
    if (!potion.IsPotionTimerRunning(AUTO_POTION_HEALTH))
        potion.UpdateHealthPotion();
    if (!potion.IsPotionTimerRunning(AUTO_POTION_MANA))
        potion.UpdateManaPotion();
    if (!potion.IsPotionTimerRunning(AUTO_POTION_CURE))
        potion.UpdateCurePotion();
}

void LoadPetPotionSettings()
{
    s_petOwner = g_pLocalPlayer ? g_pLocalPlayer->GetCharName() : LWString();
    ZeroMemory(s_characterItems,sizeof(s_characterItems));
    const SroMacro::Vigor defaults={0,0,50,30};
    s_vigor=defaults;
    s_drinking=false;
    s_inventoryPotions=false;
    s_macroPotionPaused=true;
    ZeroMemory(&s_petSettings,sizeof(s_petSettings));
    s_petSettings.hpPercent = 80;
    s_petSettings.hungerPercent = 76;
    s_petRetryAt = 0;
    s_nextPetSupply = 0;
    wchar_t path[MAX_PATH], encoded[320], legacyPet[160];
    if (s_petOwner.empty() || !GetPetSettingsPath(path, _countof(path)))
        return;
    wchar_t* petText=legacyPet;
    if (GetPrivateProfileStringW(L"Potion profile v2",s_petOwner.c_str(),L"",encoded,_countof(encoded),path))
    {
        petText=wcschr(encoded,L'|');
        if (!petText)
            return;
        *petText++=0;
    }
    else
    {
        GetPrivateProfileStringW(L"Character inventory v1",s_petOwner.c_str(),L"",encoded,_countof(encoded),path);
        GetPrivateProfileStringW(L"Pet v1",s_petOwner.c_str(),L"",legacyPet,_countof(legacyPet),path);
    }
    CAutoPotion* potion=g_pCGInterface ? g_pCGInterface->GetAutoPotionManager() : NULL;
    if (potion && encoded[0])
    {
        DWORD ids[AUTO_POTION_COUNT];
        unsigned int flags[AUTO_POTION_COUNT], values[AUTO_POTION_COUNT];
        if (swscanf_s(encoded,L"%lu %lu %lu %u %u %u %u %u %u",
            &ids[0],&ids[1],&ids[2],&flags[0],&flags[1],&flags[2],&values[0],&values[1],&values[2])==9 &&
            flags[0]<=1 && flags[1]<=1 && flags[2]<=1 && values[0]<=100 && values[1]<=100 && values[2]<=127)
        {
            BYTE enabled[]={BYTE(flags[0]),BYTE(flags[1]),BYTE(flags[2])};
            BYTE percent[]={BYTE(values[0]),BYTE(values[1]),BYTE(values[2])};
            ApplyInventorySettings(*potion,ids,enabled,percent);
        }
    }
    SPetPotionSettings saved={0};
    const int fields=swscanf_s(petText,L"%u %u %u %lu %lu %lu %lu %lu",
        &saved.enabled,&saved.hpPercent,&saved.hungerPercent,
        &saved.item[0],&saved.item[1],&saved.item[2],&saved.item[3],&saved.item[4]);
    if ((fields==3 || fields==8) && PetSettingsValid(saved))
        s_petSettings=saved;
}

SPetPotionSettings GetPetPotionSettings()
{
    return s_petSettings;
}

bool HasMacroPotionSetup(const CAutoPotion& potion)
{
    if (s_vigor.item && s_vigor.mask) return true;
    for (int i=0;i<AUTO_POTION_COUNT;++i)
        if (s_characterItems[i] && potion.m_aConfig[i].bEnabled)
            return true;
    for (int i=0;i<PET_OPTION_COUNT;++i)
        if (s_petSettings.item[i] && (s_petSettings.enabled & (1U<<i)))
            return true;
    return false;
}

bool IsMacroPotionPaused()
{
    return s_macroPotionPaused;
}

void SetMacroPotionPaused(bool paused)
{
    s_macroPotionPaused=paused;
}

void UpdatePetPotions()
{
    if (s_macroPotionPaused || !s_petSettings.enabled || !g_pLocalPlayer || !g_pCGInterface ||
        !(g_pLocalPlayer->m_wActiveStates & STATE_BIT_ALIVE) ||
        g_pCGInterface->m_bInputLock || g_pCGInterface->m_bCountdownActive ||
        g_pCGInterface->IsTargetingModeActive() || g_pCGInterface->IsActionLocked() ||
        CGWnd::s_pDragWindow)
        return;

    const DWORD now = GetTickCount();
    if (s_petRetryAt && static_cast<LONG>(now - s_petRetryAt) < 0)
        return;
    CCOSDataMgr* manager = g_pLocalPlayer->GetCosDataMgr();
    CIFMainPopup* popup = g_pCGInterface->GetMainPopup();
    CIFInventory* inventory = popup ? popup->GetInventory() : NULL;
    if (!manager || !inventory)
        return;

    SCOSInfo* pet = manager->FindCos(manager->m_dwCurrentCosId);
    int source = -1;
    int target = -1;
    DWORD delay = 1600;
    if (pet && pet->byType == PET_COMBAT_TYPE && pet->dwField08)
    {
        CIGIDObject* object = CIGIDObject::GetGidObject(pet->dwCosId);
        if (!object || !object->IsKindOf(&g_CICharactorRuntimeClass))
            return;
        const DWORD abnormal = static_cast<CICharactor*>(object)->m_dwAbnormalMask;
        CCharacterData* data = g_GlobalDataManager.FindCharacterDataOnDemand(pet->dwRefId);
        const DWORD maxHp = data ? data->GetRecord()->dwExt1C8 : 0;
        const bool heal = PetOptionEnabled(PET_HP) && maxHp && !(abnormal & ABNORMAL_ZOMBIE) &&
            (unsigned __int64)pet->dwField08 * 100 <= (unsigned __int64)maxHp * s_petSettings.hpPercent;
        const bool feed = PetOptionEnabled(PET_FEED) && pet->wHunger < 10000 &&
            pet->wHunger <= s_petSettings.hungerPercent * 100;
        const bool cure = PetOptionEnabled(PET_CURE) && abnormal != 0;
        if (!heal && !feed && !cure)
            return;
        const int candidates[] = {
            cure ? FindPotion(*inventory,s_petSettings.item[PET_CURE],true,PET_CURE) : -1,
            heal ? FindPotion(*inventory,s_petSettings.item[PET_HP],true,PET_HP) : -1,
            feed ? FindPotion(*inventory,s_petSettings.item[PET_FEED],true,PET_FEED) : -1
        };
        for (int i = 0; i < _countof(candidates); ++i)
        {
            const int index = (s_nextPetSupply + i) % _countof(candidates);
            if (candidates[index] < 0)
                continue;
            source = candidates[index];
            s_nextPetSupply = (index + 1) % _countof(candidates);
            break;
        }
    }
    else if (!manager->HasCosOfType(PET_COMBAT_TYPE) &&
             (PetOptionEnabled(PET_REVIVE) || PetOptionEnabled(PET_SUMMON)))
    {
        const int scroll=FindCombatPetScroll(*inventory,s_petSettings.item[PET_SUMMON]);
        if (scroll<0)
            return;
        const BYTE state=inventory->GetItemAt(scroll)->GetState();
        if (PetOptionEnabled(PET_REVIVE) && state==PET_DEAD_STATE)
        {
            source=FindPotion(*inventory,s_petSettings.item[PET_REVIVE],true,PET_REVIVE);
            target=scroll;
        }
        else if (PetOptionEnabled(PET_SUMMON) && s_petSettings.item[PET_SUMMON] && state==PET_READY_STATE)
            source=scroll;
        delay = 5000;
    }
    if (source >= 0)
    {
        s_petRetryAt = now + delay;
        g_pCGInterface->SendUseItemPacket(source, target, target < 0 ? -1 : PET_INVENTORY_AREA);
    }
}

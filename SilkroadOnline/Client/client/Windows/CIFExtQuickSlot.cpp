#include "CIFExtQuickSlot.h"
#include "CIFExtQuickSlotSlot.h"
#include "CIFExtQuickSlotOption.h"
#include "CIFSlotWithHelp.h"
#include "CIFButton.h"
#include "CIFStatic.h"
#include "CNIFUnderMenuBar.h"                   // GetSlot: the linked quick slots
#include "CIFUnderBar.h"
#include "CUIWindowSwitch.h"
#include "CGInterface.h"                        // g_pCGInterface
#include "CGFXMainFrame.h"                      // g_pMainFrame (the program directory)
#include "SDisplayConfig.h"
#include "CGame.h"                              // GetCurrentDisplayConfig
#include "SGWndRuntimeClass.h"
#include "EngineCommon/MemPoolManager.h"        // MemCacheAlloc / MemCacheFree
#include <stdio.h>                              // sprintf_s, fopen_s
#include <new>                                  // placement new

// --- runtime-class record ---
// 0x00EE9A28 (registered at 0xD6B950): "CIFExtQuickSlot", sizeof 0x378, base CIFWnd.
SGWndRuntimeClass g_CIFExtQuickSlotRuntimeClass("CIFExtQuickSlot", CIFExtQuickSlot::CreateObject,
                                                CIFExtQuickSlot::DestroyObject, &g_CIFWndRuntimeClass,
                                                sizeof(CIFExtQuickSlot), 0);

// 0x00DA0410: the CIFExtQuickSlot message map (the option button -> ToggleOptions, the expand button
// -> ToggleExpanded; registered by the dynamic initializers 0xD6B960 / 0xD6B985).
BEGIN_MSGMAP(CIFExtQuickSlot, CIFWnd)
    MSGMAP_ENTRY(0x1, 0x0, 11, 11, MSGSIG_V, CIFExtQuickSlot::ToggleOptions)                     // 0x65EEA0
    MSGMAP_ENTRY(0x1, 0x0, 12, 12, MSGSIG_V, CIFExtQuickSlot::SelectHorizontalLayout)            // 0x65F700
    MSGMAP_ENTRY(0x1, 0x0, 13, 13, MSGSIG_V, CIFExtQuickSlot::SelectVerticalLayout)              // 0x65F710
    MSGMAP_ENTRY(0x1, 0x0, 14, 14, MSGSIG_V, CIFExtQuickSlot::ToggleExpanded)                    // 0x65EED0
    MSGMAP_ENTRY(0x1, 0x0, 303, 303, MSGSIG_V, CIFExtQuickSlot::PrevPage)
    MSGMAP_ENTRY(0x1, 0x0, 304, 304, MSGSIG_V, CIFExtQuickSlot::NextPage)
END_MSGMAP()

namespace
{
    const char* const s_szLayout        = "resinfo\\ifextquickslot.txt";
    const char* const s_szOptionsPath   = "%s\\Setting\\SRExtQSOption.dat";
    const char* const s_szOptionSection = "Option";
    const char* const s_aszLayoutSection[] = { "Type1", "Type2", "Type3", "Type4" };

    const char* const s_szHOpenButton   = "interface\\quick_slot\\qsl_hopen_button.ddj";
    const char* const s_szHCloseButton  = "interface\\quick_slot\\qsl_hclose_button.ddj";
    const char* const s_szVOpenButton   = "interface\\quick_slot\\qsl_vopen_button.ddj";
    const char* const s_szVCloseButton  = "interface\\quick_slot\\qsl_vclose_button.ddj";
    const char* const s_szPageBgTex     = "interface\\ifcommon\\bg_tile\\com_bg_tile_e.ddj";
    const char* const s_szUpArrowTex    = "interface\\underbar\\ub_up_arrow.ddj";
    const char* const s_szDownArrowTex  = "interface\\underbar\\ub_down_arrow.ddj";
    const char* const s_szLeftArrowTex  = "interface\\quick_slot\\qsl_left_arrow.ddj";
    const char* const s_szRightArrowTex = "interface\\quick_slot\\qsl_right_arrow.ddj";

    const int   OPTIONS_VERSION_V1      = 1;
    const int   OPTIONS_VERSION         = 2;
    const int   PAGE_COUNT              = 4;

    const int   CONTROL_OPTION_PANEL    = 5;     // CIFExtQuickSlotOption
    const int   CONTROL_BACKGROUND      = 10;    // the frame (its size is the bar's)
    const int   CONTROL_FRAME_LAST      = 14;    // the frame parts 10..14; 14 is the expand button
    const int   CONTROL_EXPAND_BUTTON   = 14;
    const int   CONTROL_EXPANDED_PART   = 20;
    const int   CONTROL_CELL_FRAME      = 30;    // the cell frames 30..39
    const int   CONTROL_CELL            = 100;   // the cells 100..109 (CIFExtQuickSlotSlot)
    const int   CONTROL_HOTKEY_LABEL    = 200;   // Sp+1..Sp+0 labels 200..209
    const int   CONTROL_PAGE_BG         = 301;
    const int   CONTROL_PAGE_LABEL      = 302;
    const int   CONTROL_PAGE_PREV       = 303;
    const int   CONTROL_PAGE_NEXT       = 304;
    const int   CELL_COUNT              = 10;
    const int   CELLS_PER_ROW           = 5;
    const int   FIRST_LINKED_QUICKSLOT  = 41;    // the under menu bar's quick slots 41..50

    const int   CELL_PITCH              = 36;    // the cell spacing in a row / column
    const BYTE  ALPHA_TRANSPARENT       = 110;
    const BYTE  ALPHA_OPAQUE            = 0xFF;

    CIFSlotWithHelp* GetLinkedQuickSlot(CNIFUnderMenuBar* pUnderMenuBar, int nSlotIndex)
    {
        if ( !CUIWindowSwitch::Instance().bOldUnderBar && pUnderMenuBar )
            return pUnderMenuBar->GetSlot(nSlotIndex);
        if ( CUIWindowSwitch::Instance().bOldUnderBar )
        {
            if ( CIFUnderBar* pOldBar = static_cast<CIFUnderBar*>(g_pCGInterface->GetChildById(12)) )
            {
                if ( nSlotIndex >= 0 && nSlotIndex < CIFUnderBar::QUICKSLOT_COUNT )
                    return pOldBar->m_apSlots[nSlotIndex];
            }
        }
        return NULL;
    }

    CIFWnd* FindBarControl(CIFExtQuickSlot* pSelf, CInterfaceResource& res, int nId)
    {
        if ( CIFWnd* p = res.FindValueByKey(nId, false) )
            return p;
        return static_cast<CIFWnd*>(pSelf->GetChildById(nId));
    }

    void EnsureProgrammaticPageControls(CIFExtQuickSlot* pSelf, CInterfaceResource& res,
                                        BYTE byLayout, const SIZE& /*baseSize*/)
    {
        RECT rcBg, rcNext, rcPrev, rcLabel;
        const char* szNextTex = s_szUpArrowTex;
        const char* szPrevTex = s_szDownArrowTex;

        switch ( byLayout )
        {
        case CIFExtQuickSlot::LAYOUT_HORIZONTAL:
            rcBg.left = 401; rcBg.top = 0;   rcBg.right = 20; rcBg.bottom = 40;
            rcNext.left = 401; rcNext.top = 1;  rcNext.right = 20; rcNext.bottom = 12;
            rcPrev.left = 401; rcPrev.top = 26; rcPrev.right = 20; rcPrev.bottom = 12;
            rcLabel.left = 402; rcLabel.top = 14; rcLabel.right = 18; rcLabel.bottom = 12;
            break;
        case CIFExtQuickSlot::LAYOUT_HORIZONTAL_TWO_ROWS:
            rcBg.left = 209; rcBg.top = 0;   rcBg.right = 20; rcBg.bottom = 76;
            rcNext.left = 209; rcNext.top = 1;  rcNext.right = 20; rcNext.bottom = 12;
            rcPrev.left = 209; rcPrev.top = 62; rcPrev.right = 20; rcPrev.bottom = 12;
            rcLabel.left = 210; rcLabel.top = 32; rcLabel.right = 18; rcLabel.bottom = 12;
            break;
        case CIFExtQuickSlot::LAYOUT_VERTICAL:
            rcBg.left = 0;   rcBg.top = 401; rcBg.right = 42; rcBg.bottom = 20;
            rcNext.left = 28; rcNext.top = 401; rcNext.right = 12; rcNext.bottom = 20;
            rcPrev.left = 1;  rcPrev.top = 401; rcPrev.right = 12; rcPrev.bottom = 20;
            rcLabel.left = 12; rcLabel.top = 405; rcLabel.right = 17; rcLabel.bottom = 12;
            szNextTex = s_szRightArrowTex;
            szPrevTex = s_szLeftArrowTex;
            break;
        case CIFExtQuickSlot::LAYOUT_VERTICAL_TWO_ROWS:
        default:
            rcBg.left = 0;   rcBg.top = 209; rcBg.right = 77; rcBg.bottom = 20;
            rcNext.left = 63; rcNext.top = 209; rcNext.right = 12; rcNext.bottom = 20;
            rcPrev.left = 2;  rcPrev.top = 209; rcPrev.right = 12; rcPrev.bottom = 20;
            rcLabel.left = 26; rcLabel.top = 213; rcLabel.right = 25; rcLabel.bottom = 12;
            szNextTex = s_szRightArrowTex;
            szPrevTex = s_szLeftArrowTex;
            break;
        }

        POINT ptSelf;
        pSelf->GetPosition(&ptSelf);

        CIFWnd* pBg = FindBarControl(pSelf, res, CONTROL_PAGE_BG);
        if ( !pBg )
        {
            pBg = static_cast<CIFWnd*>(
                CGWnd::CreateWnd(pSelf, &g_CIFStaticRuntimeClass, &rcBg, CONTROL_PAGE_BG, 0));
            if ( pBg )
                pBg->SetPrimaryTextureName(LString(s_szPageBgTex), 0, 0);
        }
        else if ( !res.FindValueByKey(CONTROL_PAGE_BG, false) )
        {
            pBg->MoveTo(ptSelf.x + rcBg.left, ptSelf.y + rcBg.top);
            pBg->SetExtentAlias(rcBg.right, rcBg.bottom);
        }

        CIFWnd* pNext = FindBarControl(pSelf, res, CONTROL_PAGE_NEXT);
        if ( !pNext )
        {
            pNext = static_cast<CIFWnd*>(
                CGWnd::CreateWnd(pSelf, &g_CIFButtonRuntimeClass, &rcNext, CONTROL_PAGE_NEXT, 0));
        }
        else if ( !res.FindValueByKey(CONTROL_PAGE_NEXT, false) )
        {
            pNext->MoveTo(ptSelf.x + rcNext.left, ptSelf.y + rcNext.top);
            pNext->SetExtentAlias(rcNext.right, rcNext.bottom);
        }
        if ( pNext && !res.FindValueByKey(CONTROL_PAGE_NEXT, false) )
            pNext->SetPrimaryTextureName(LString(szNextTex), 0, 0);

        CIFWnd* pPrev = FindBarControl(pSelf, res, CONTROL_PAGE_PREV);
        if ( !pPrev )
        {
            pPrev = static_cast<CIFWnd*>(
                CGWnd::CreateWnd(pSelf, &g_CIFButtonRuntimeClass, &rcPrev, CONTROL_PAGE_PREV, 0));
        }
        else if ( !res.FindValueByKey(CONTROL_PAGE_PREV, false) )
        {
            pPrev->MoveTo(ptSelf.x + rcPrev.left, ptSelf.y + rcPrev.top);
            pPrev->SetExtentAlias(rcPrev.right, rcPrev.bottom);
        }
        if ( pPrev && !res.FindValueByKey(CONTROL_PAGE_PREV, false) )
            pPrev->SetPrimaryTextureName(LString(szPrevTex), 0, 0);

        CIFWnd* pLabel = FindBarControl(pSelf, res, CONTROL_PAGE_LABEL);
        if ( !pLabel )
        {
            pLabel = static_cast<CIFWnd*>(
                CGWnd::CreateWnd(pSelf, &g_CIFStaticRuntimeClass, &rcLabel, CONTROL_PAGE_LABEL, 0));
        }
        else if ( !res.FindValueByKey(CONTROL_PAGE_LABEL, false) )
        {
            pLabel->MoveTo(ptSelf.x + rcLabel.left, ptSelf.y + rcLabel.top);
            pLabel->SetExtentAlias(rcLabel.right, rcLabel.bottom);
        }
    }
}

// 0x65E870
CIFExtQuickSlot::CIFExtQuickSlot()   // : CIFWnd() (0x654520)
{
    m_bVertical     = 0;
    m_bTwoRows      = 0;
    m_bTransparent  = 0;
    m_bSlotsLocked  = 0;
    m_bWindowLocked = 0;
    m_pUnderMenuBar = NULL;
    m_bExpanded        = 1;
    m_bEnableSecondBar = 0;
    m_byLayout         = LAYOUT_NONE;
    m_nPage            = 0;
}

// 0x65EAD0 (scalar deleting 0x65EAF0)
CIFExtQuickSlot::~CIFExtQuickSlot()
{
    SaveOptions();
    // ~CIFWnd (0x653720) - implicit.
}

// 0x65E940
CIFExtQuickSlot* CIFExtQuickSlot::CreateObject()
{
    void* pBlock = MemCacheAlloc(sizeof(CIFExtQuickSlot));
    if ( !pBlock )
        return NULL;
    return new (pBlock) CIFExtQuickSlot();
}

// 0x65E840
void CIFExtQuickSlot::DestroyObject(CIFExtQuickSlot* pObject)
{
    // The original calls the scalar deleting destructor (slot 2) with flags 1.
    if ( pObject )
    {
        pObject->~CIFExtQuickSlot();
        MemCacheFree(pObject);
    }
}

// slot 0 (0x65E8C0)
void* CIFExtQuickSlot::GetClassMetadataAddress()
{
    return &g_CIFExtQuickSlotRuntimeClass;
}

// slot 1 (0x65E930): the dword at record+0x0C (0xEE9A34).
int CIFExtQuickSlot::GetClassMetadataValue()
{
    return (int)g_CIFExtQuickSlotRuntimeClass.pParent;
}

// slot 3 (0x65E860)
void* CIFExtQuickSlot::GetSharedDispatchMetadata()
{
    return &g_CIFExtQuickSlotMessageMap;
}

// 0x65E9B0
void CIFExtQuickSlot::SaveOptions()
{
    char szPath[512];
    sprintf_s(szPath, sizeof(szPath), s_szOptionsPath, g_pMainFrame->m_szProgramDir);
    FILE* pFile = NULL;
    fopen_s(&pFile, szPath, "wb+");
    if ( !pFile )
        return;
    const int nVersion = OPTIONS_VERSION;
    fwrite(&nVersion, sizeof(nVersion), 1, pFile);
    fwrite(&m_bExpanded, 1, 1, pFile);
    fwrite(&m_bVertical, 1, 1, pFile);
    fwrite(&m_bTwoRows, 1, 1, pFile);
    fwrite(&m_bTransparent, 1, 1, pFile);
    fwrite(&m_bSlotsLocked, 1, 1, pFile);
    fwrite(&m_bWindowLocked, 1, 1, pFile);
    fwrite(&m_bEnableSecondBar, 1, 1, pFile);
    fwrite(&m_nPage, sizeof(m_nPage), 1, pFile);
    fclose(pFile);
}

// 0x65EB10
void CIFExtQuickSlot::ShowOptions(BYTE bShow)
{
    CIFWnd* pPanel = m_resource.FindValueByKey(CONTROL_OPTION_PANEL, true);
    if ( !bShow )
    {
        if ( pPanel )
        {
            g_pCGInterface->OnWndToggled(pPanel);
            m_resource.DestroyControlsFromLayout(LString(s_szOptionSection));
        }
        return;
    }
    if ( pPanel )
        return;

    m_resource.CreateControlsFromLayout(LString(s_szOptionSection), this);
    CIFExtQuickSlotOption* pOption =
        static_cast<CIFExtQuickSlotOption*>(m_resource.FindValueByKey(CONTROL_OPTION_PANEL, true));
    pOption->SetOptionChecks(m_bTransparent, m_bSlotsLocked, m_bWindowLocked, m_bTwoRows,
                             CUIWindowSwitch::Instance().bNewExtQuickSlot ? m_bEnableSecondBar : 0);
    pOption->AddToTopLevelList();
    g_pCGInterface->OnWndToggled(pOption);

    // Beside the bar, on the side with more room: left / right of a vertical bar, above / below a
    // horizontal one. GetRect gives {x, y, cx, cy}.
    RECT rc;
    GetRect(&rc);
    SIZE size;
    if ( m_bVertical )
    {
        if ( rc.left >= GetCurrentDisplayConfig()->nScreenWidth >> 1 )
        {
            pOption->GetSize(&size);
            pOption->MoveTo(rc.left - size.cx, rc.top);
        }
        else
        {
            pOption->MoveTo(rc.left + rc.right, rc.top);
        }
    }
    else if ( rc.top >= GetCurrentDisplayConfig()->nScreenHeight >> 1 )
    {
        pOption->GetSize(&size);
        pOption->MoveTo(rc.left, rc.top - size.cy);
    }
    else
    {
        pOption->MoveTo(rc.left, rc.top + rc.bottom);
    }
}

// 0x65ECD0
void CIFExtQuickSlot::SetExpanded(BYTE bExpanded)
{
    m_bExpanded = bExpanded;
    if ( m_byLayout == LAYOUT_HORIZONTAL || m_byLayout == LAYOUT_HORIZONTAL_TWO_ROWS )
    {
        m_resource.FindValueByKey(CONTROL_EXPAND_BUTTON, true)->SetPrimaryTextureName(
            LString(bExpanded ? s_szHCloseButton : s_szHOpenButton), 0, 0);
    }
    else if ( m_byLayout == LAYOUT_VERTICAL || m_byLayout == LAYOUT_VERTICAL_TWO_ROWS )
    {
        m_resource.FindValueByKey(CONTROL_EXPAND_BUTTON, true)->SetPrimaryTextureName(
            LString(bExpanded ? s_szVCloseButton : s_szVOpenButton), 0, 0);
    }

    if ( m_byLayout == LAYOUT_HORIZONTAL || m_byLayout == LAYOUT_VERTICAL )
    {
        for ( int nCell = 0; nCell < CELL_COUNT; ++nCell )
        {
            m_resource.FindValueByKey(CONTROL_CELL + nCell, true)->SetVisible(m_bExpanded);
            m_resource.FindValueByKey(CONTROL_CELL_FRAME + nCell, true)->SetVisible(m_bExpanded);
        }
    }
    else if ( m_byLayout == LAYOUT_HORIZONTAL_TWO_ROWS || m_byLayout == LAYOUT_VERTICAL_TWO_ROWS )
    {
        for ( int nCell = 0; nCell < CELL_COUNT; ++nCell )
        {
            m_resource.FindValueByKey(CONTROL_CELL + nCell, true)->SetVisible(m_bExpanded);
            if ( nCell < CELLS_PER_ROW )
                m_resource.FindValueByKey(CONTROL_CELL_FRAME + nCell, true)->SetVisible(m_bExpanded);
        }
    }
    m_resource.FindValueByKey(CONTROL_EXPANDED_PART, true)->SetVisible(m_bExpanded);

    const BYTE bShowPageControls =
        (m_bExpanded && CUIWindowSwitch::Instance().bNewExtQuickSlot) ? 1 : 0;
    for ( int nId = CONTROL_PAGE_BG; nId <= CONTROL_PAGE_NEXT; ++nId )
    {
        if ( CIFWnd* pPageCtrl = FindBarControl(this, m_resource, nId) )
            pPageCtrl->SetVisible(bShowPageControls);
    }
    if ( bShowPageControls )
    {
        if ( CIFWnd* pLabel = FindBarControl(this, m_resource, CONTROL_PAGE_LABEL) )
        {
            wchar_t szPage[16];
            swprintf_s(szPage, sizeof(szPage) / sizeof(szPage[0]), L"F%d", m_nPage + 5);
            pLabel->SetText(szPage);
        }
    }
    for ( int nCell = 0; nCell < CELL_COUNT; ++nCell )
    {
        if ( CIFWnd* pHotkey = FindBarControl(this, m_resource, CONTROL_HOTKEY_LABEL + nCell) )
            pHotkey->SetVisible(bShowPageControls);
    }
}

// 0x65EEA0 (message-map handler)
void CIFExtQuickSlot::ToggleOptions()
{
    ShowOptions(m_resource.FindValueByKey(CONTROL_OPTION_PANEL, true) ? 0 : 1);
}

// 0x65EED0 (message-map handler)
void CIFExtQuickSlot::ToggleExpanded()
{
    SetExpanded(m_bExpanded == 0);
}

// 0x65EEF0
void CIFExtQuickSlot::ClearLinkedSlotTextures()
{
    const int nTotalSlots =
        CUIWindowSwitch::Instance().bNewExtQuickSlot ? (PAGE_COUNT * CELL_COUNT) : CELL_COUNT;
    for ( int nIndex = 0; nIndex < nTotalSlots; ++nIndex )
    {
        if ( CIFSlotWithHelp* pSlot = GetLinkedQuickSlot(m_pUnderMenuBar, FIRST_LINKED_QUICKSLOT + nIndex) )
        {
            pSlot->SetSlotObject(NULL);
            pSlot->SetPrimaryTextureName(LString(""), 0, 0);
        }
    }
}

// 0x65EF70
void CIFExtQuickSlot::RebuildSlotLayout()
{
    // The layout the options ask for (anything but 0 / 1 in the flags falls back to the first).
    BYTE byLayout = LAYOUT_HORIZONTAL;
    if ( !m_bVertical )
    {
        if ( m_bTwoRows == 1 )
            byLayout = LAYOUT_HORIZONTAL_TWO_ROWS;
    }
    else if ( m_bVertical == 1 )
    {
        if ( !m_bTwoRows )
            byLayout = LAYOUT_VERTICAL;
        else if ( m_bTwoRows == 1 )
            byLayout = LAYOUT_VERTICAL_TWO_ROWS;
    }

    const int nPage = CUIWindowSwitch::Instance().bNewExtQuickSlot ? m_nPage : 0;

    if ( byLayout == m_byLayout )
    {
        for ( int nCell = 0; nCell < CELL_COUNT; ++nCell )
            static_cast<CIFExtQuickSlotSlot*>(m_resource.FindValueByKey(CONTROL_CELL + nCell, true))
                ->SetLinkedSlot(GetLinkedQuickSlot(m_pUnderMenuBar, FIRST_LINKED_QUICKSLOT + nPage * CELL_COUNT + nCell));
        if ( CUIWindowSwitch::Instance().bNewExtQuickSlot )
        {
            if ( CIFWnd* pLabel = FindBarControl(this, m_resource, CONTROL_PAGE_LABEL) )
            {
                wchar_t szPage[16];
                swprintf_s(szPage, sizeof(szPage) / sizeof(szPage[0]), L"F%d", nPage + 5);
                pLabel->SetText(szPage);
            }
        }
        return;
    }

    // The old layout's controls go, the new layout's are created and the bar takes its size.
    if ( m_byLayout <= LAYOUT_VERTICAL_TWO_ROWS )
        m_resource.DestroyControlsFromLayout(LString(s_aszLayoutSection[m_byLayout]));
    m_resource.CreateControlsFromLayout(LString(s_aszLayoutSection[byLayout]), this);
    SIZE size;
    m_resource.FindValueByKey(CONTROL_BACKGROUND, true)->GetSize(&size);
    SetExtentAlias(size.cx, size.cy);
    m_byLayout = byLayout;

    if ( CUIWindowSwitch::Instance().bNewExtQuickSlot && !m_resource.FindValueByKey(CONTROL_PAGE_BG, false) )
        EnsureProgrammaticPageControls(this, m_resource, m_byLayout, size);

    POINT pt;
    GetPosition(&pt);
    for ( int nCell = 0; nCell < CELL_COUNT; ++nCell )
    {
        CIFExtQuickSlotSlot* pCell =
            static_cast<CIFExtQuickSlotSlot*>(m_resource.FindValueByKey(CONTROL_CELL + nCell, true));
        pCell->SetLinkedSlot(GetLinkedQuickSlot(m_pUnderMenuBar, FIRST_LINKED_QUICKSLOT + nPage * CELL_COUNT + nCell));
        const int nOffset = CELL_PITCH * nCell;
        switch ( m_byLayout )
        {
        case LAYOUT_HORIZONTAL:
            pCell->MoveTo(pt.x + nOffset + 43, pt.y + 4);
            break;
        case LAYOUT_HORIZONTAL_TWO_ROWS:
            if ( nCell >= CELLS_PER_ROW )
                pCell->MoveTo(pt.x + nOffset - 149, pt.y + 40);
            else
                pCell->MoveTo(pt.x + nOffset + 31, pt.y + 4);
            break;
        case LAYOUT_VERTICAL:
            pCell->MoveTo(pt.x + 5, pt.y + nOffset + 43);
            break;
        case LAYOUT_VERTICAL_TWO_ROWS:
            pCell->MoveTo(pt.x + (nCell >= CELLS_PER_ROW ? 41 : 5),
                          pt.y + (nCell >= CELLS_PER_ROW ? nOffset - 149 : nOffset + 31));
            break;
        }
        if ( CUIWindowSwitch::Instance().bNewExtQuickSlot && !m_resource.FindValueByKey(CONTROL_HOTKEY_LABEL + nCell, false) )
        {
            RECT rcCell;
            pCell->GetRect(&rcCell);
            const int nRelX = rcCell.left - pt.x;
            const int nRelY = (rcCell.top - pt.y) + 20;
            CIFWnd* pHotkey = FindBarControl(this, m_resource, CONTROL_HOTKEY_LABEL + nCell);
            if ( !pHotkey )
            {
                RECT rcHotkey = { nRelX, nRelY, 32, 12 };
                pHotkey = static_cast<CIFWnd*>(
                    CGWnd::CreateWnd(this, &g_CIFStaticRuntimeClass, &rcHotkey, CONTROL_HOTKEY_LABEL + nCell, 0));
                if ( pHotkey )
                {
                    wchar_t szKey[16];
                    swprintf_s(szKey, sizeof(szKey) / sizeof(szKey[0]), L"Sp+%d", (nCell + 1) % 10);
                    pHotkey->SetText(szKey);
                }
            }
            else
            {
                pHotkey->MoveTo(pt.x + nRelX, pt.y + nRelY);
            }
        }
    }
    SetExpanded(m_bExpanded);
}

// 0x65F390
void CIFExtQuickSlot::ApplyOptions()
{
    RebuildSlotLayout();

    const BYTE byAlpha = m_bTransparent ? ALPHA_TRANSPARENT : ALPHA_OPAQUE;
    for ( int nId = CONTROL_BACKGROUND; nId <= CONTROL_FRAME_LAST; ++nId )
        m_resource.FindValueByKey(nId, true)->SetAlpha(byAlpha);
    if ( m_bExpanded )
    {
        m_resource.FindValueByKey(CONTROL_EXPANDED_PART, true)->SetAlpha(byAlpha);
        if ( m_byLayout == LAYOUT_HORIZONTAL || m_byLayout == LAYOUT_VERTICAL )
        {
            for ( int nCell = 0; nCell < CELL_COUNT; ++nCell )
            {
                m_resource.FindValueByKey(CONTROL_CELL + nCell, true)->SetAlpha(byAlpha);
                m_resource.FindValueByKey(CONTROL_CELL_FRAME + nCell, true)->SetAlpha(byAlpha);
            }
        }
        else if ( m_byLayout == LAYOUT_HORIZONTAL_TWO_ROWS || m_byLayout == LAYOUT_VERTICAL_TWO_ROWS )
        {
            for ( int nCell = 0; nCell < CELL_COUNT; ++nCell )
            {
                m_resource.FindValueByKey(CONTROL_CELL + nCell, true)->SetAlpha(byAlpha);
                if ( nCell < CELLS_PER_ROW )
                    m_resource.FindValueByKey(CONTROL_CELL_FRAME + nCell, true)->SetAlpha(byAlpha);
            }
        }
        if ( CUIWindowSwitch::Instance().bNewExtQuickSlot )
        {
            for ( int nId = CONTROL_PAGE_BG; nId <= CONTROL_PAGE_NEXT; ++nId )
            {
                if ( CIFWnd* pPageCtrl = FindBarControl(this, m_resource, nId) )
                    pPageCtrl->SetAlpha(byAlpha);
            }
        }
    }

    for ( int nCell = 0; nCell < CELL_COUNT; ++nCell )
        m_resource.FindValueByKey(CONTROL_CELL + nCell, true)->SetFlag64(m_bSlotsLocked == 0);
    m_resource.FindValueByKey(CONTROL_BACKGROUND, true)->SetEnabled(m_bWindowLocked == 0);
}

// 0x65F580
void CIFExtQuickSlot::LoadOptions()
{
    char szPath[512];
    sprintf_s(szPath, sizeof(szPath), s_szOptionsPath, g_pMainFrame->m_szProgramDir);
    FILE* pFile = NULL;
    fopen_s(&pFile, szPath, "rb");
    if ( pFile )
    {
        int nVersion = 0;
        fread(&nVersion, sizeof(nVersion), 1, pFile);
        if ( nVersion == OPTIONS_VERSION_V1 || nVersion == OPTIONS_VERSION )
        {
            BYTE bVertical, bTwoRows, bTransparent, bSlotsLocked, bWindowLocked;
            fread(&m_bExpanded, 1, 1, pFile);
            fread(&bVertical, 1, 1, pFile);
            fread(&bTwoRows, 1, 1, pFile);
            fread(&bTransparent, 1, 1, pFile);
            fread(&bSlotsLocked, 1, 1, pFile);
            fread(&bWindowLocked, 1, 1, pFile);
            SetVerticalLayout(bVertical);
            SetTwoRowLayout(bTwoRows);
            SetTransparentBackground(bTransparent);
            SetSlotInteractionLocked(bSlotsLocked);
            SetWindowMovementLocked(bWindowLocked);
            if ( nVersion == OPTIONS_VERSION )
            {
                BYTE bSecondBar = 0;
                int  nPage      = 0;
                if ( fread(&bSecondBar, 1, 1, pFile) == 1 )
                    m_bEnableSecondBar = bSecondBar ? 1 : 0;
                if ( fread(&nPage, sizeof(nPage), 1, pFile) == 1 )
                {
                    if ( nPage >= 0 && nPage < PAGE_COUNT )
                        m_nPage = nPage;
                }
                if ( CUIWindowSwitch::Instance().bNewExtQuickSlot && !m_bEnableSecondBar )
                {
                    char szSecondPath[512];
                    sprintf_s(szSecondPath, sizeof(szSecondPath), "%s\\Setting\\SRExtQSOption2.dat", g_pMainFrame->m_szProgramDir);
                    FILE* pSecondFile = NULL;
                    fopen_s(&pSecondFile, szSecondPath, "rb");
                    if ( !pSecondFile )
                        m_bEnableSecondBar = 1;
                    else
                        fclose(pSecondFile);
                }
            }
            else if ( CUIWindowSwitch::Instance().bNewExtQuickSlot )
            {
                // Upgrading from v1 options: enable the 2nd bar by default on first launch.
                m_bEnableSecondBar = 1;
            }
        }
        fclose(pFile);
    }
    else
    {
        m_bExpanded = 1;
        m_bEnableSecondBar = CUIWindowSwitch::Instance().bNewExtQuickSlot ? 1 : 0;
        m_nPage = 0;
        SetVerticalLayout(1);
        SetTransparentBackground(1);
        SetSlotInteractionLocked(0);
        SetWindowMovementLocked(0);
        SetTwoRowLayout(1);
    }
    if ( !CUIWindowSwitch::Instance().bNewExtQuickSlot )
    {
        m_bEnableSecondBar = 0;
        m_nPage = 0;
    }
    ApplyOptions();
}

void CIFExtQuickSlot::SetEnableSecondBar(BYTE bEnable)
{
    m_bEnableSecondBar = (bEnable && CUIWindowSwitch::Instance().bNewExtQuickSlot) ? 1 : 0;
    if ( g_pCGInterface )
        g_pCGInterface->ToggleExtQuickSlotSecondWnd(m_bEnableSecondBar);
}

void CIFExtQuickSlot::SetPage(int nPage)
{
    if ( !CUIWindowSwitch::Instance().bNewExtQuickSlot )
        return;
    if ( nPage < 0 )
        nPage = PAGE_COUNT - 1;
    else if ( nPage >= PAGE_COUNT )
        nPage = 0;
    if ( nPage == m_nPage )
        return;
    m_nPage = nPage;
    RebuildSlotLayout();
}

void CIFExtQuickSlot::PrevPage()
{
    SetPage(m_nPage - 1);
}

void CIFExtQuickSlot::NextPage()
{
    SetPage(m_nPage + 1);
}

// 0x65F700 (message-map handler)
void CIFExtQuickSlot::SelectHorizontalLayout()
{
    SetVerticalLayout(0);
    ApplyOptions();
}

// 0x65F710 (message-map handler)
void CIFExtQuickSlot::SelectVerticalLayout()
{
    SetVerticalLayout(1);
    ApplyOptions();
}

// slot 10 (0x65F720)
char CIFExtQuickSlot::OnCreate(int /*nParam*/)
{
    m_resource.SetResourceNameAndHash(s_szLayout);
    m_pUnderMenuBar = g_pCGInterface->GetUnderMenuBar();
    LoadOptions();
    return 1;
}

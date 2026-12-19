#include "CIFExtQuickSlotSecond.h"
#include "CIFExtQuickSlot.h"
#include "CIFExtQuickSlotSlot.h"
#include "CIFSlotWithHelp.h"
#include "CIFButton.h"
#include "CIFStatic.h"
#include "CNIFUnderMenuBar.h"
#include "CIFUnderBar.h"
#include "CUIWindowSwitch.h"
#include "CGInterface.h"
#include "CGFXMainFrame.h"
#include "SGWndRuntimeClass.h"
#include "EngineCommon/MemPoolManager.h"
#include <stdio.h>
#include <new>

SGWndRuntimeClass g_CIFExtQuickSlotSecondRuntimeClass("CIFExtQuickSlotSecond",
                                                      CIFExtQuickSlotSecond::CreateObject,
                                                      CIFExtQuickSlotSecond::DestroyObject,
                                                      &g_CIFWndRuntimeClass,
                                                      sizeof(CIFExtQuickSlotSecond), 0);

BEGIN_MSGMAP(CIFExtQuickSlotSecond, CIFWnd)
    MSGMAP_ENTRY(0x1, 0x0, 11, 11, MSGSIG_V, CIFExtQuickSlotSecond::ToggleOptions)
    MSGMAP_ENTRY(0x1, 0x0, 12, 12, MSGSIG_V, CIFExtQuickSlotSecond::SelectHorizontalLayout)
    MSGMAP_ENTRY(0x1, 0x0, 13, 13, MSGSIG_V, CIFExtQuickSlotSecond::SelectVerticalLayout)
    MSGMAP_ENTRY(0x1, 0x0, 14, 14, MSGSIG_V, CIFExtQuickSlotSecond::ToggleExpanded)
    MSGMAP_ENTRY(0x1, 0x0, 303, 303, MSGSIG_V, CIFExtQuickSlotSecond::PrevPage)
    MSGMAP_ENTRY(0x1, 0x0, 304, 304, MSGSIG_V, CIFExtQuickSlotSecond::NextPage)
END_MSGMAP()

namespace
{
    const char* const s_szLayout               = "resinfo\\ifextquickslot.txt";
    const char* const s_szOptionsPath          = "%s\\Setting\\SRExtQSOption2.dat";
    const char* const s_aszSecondSection[]     = { "SecondType1", "SecondType2", "SecondType3", "SecondType4" };
    const char* const s_aszFallbackSection[]   = { "Type1", "Type2", "Type3", "Type4" };

    const char* const s_szHOpenButton          = "interface\\quick_slot\\qsl_hopen_button.ddj";
    const char* const s_szHCloseButton         = "interface\\quick_slot\\qsl_hclose_button.ddj";
    const char* const s_szVOpenButton          = "interface\\quick_slot\\qsl_vopen_button.ddj";
    const char* const s_szVCloseButton         = "interface\\quick_slot\\qsl_vclose_button.ddj";
    const char* const s_szPageBgTex            = "interface\\ifcommon\\bg_tile\\com_bg_tile_e.ddj";
    const char* const s_szUpArrowTex           = "interface\\underbar\\ub_up_arrow.ddj";
    const char* const s_szDownArrowTex         = "interface\\underbar\\ub_down_arrow.ddj";
    const char* const s_szLeftArrowTex         = "interface\\quick_slot\\qsl_left_arrow.ddj";
    const char* const s_szRightArrowTex        = "interface\\quick_slot\\qsl_right_arrow.ddj";

    const int   OPTIONS_VERSION                = 1;
    const int   PAGE_COUNT                     = 4;

    const int   CONTROL_BACKGROUND             = 10;
    const int   CONTROL_FRAME_LAST             = 14;
    const int   CONTROL_EXPAND_BUTTON          = 14;
    const int   CONTROL_EXPANDED_PART          = 20;
    const int   CONTROL_CELL_FRAME             = 30;
    const int   CONTROL_CELL                   = 100;
    const int   CONTROL_PAGE_BG                = 301;
    const int   CONTROL_PAGE_LABEL             = 302;
    const int   CONTROL_PAGE_PREV              = 303;
    const int   CONTROL_PAGE_NEXT              = 304;
    const int   CELL_COUNT                     = 10;
    const int   CELLS_PER_ROW                  = 5;
    const int   FIRST_LINKED_QUICKSLOT         = 81;   // quick slots 81..120

    const int   CELL_PITCH                     = 36;
    const BYTE  ALPHA_TRANSPARENT              = 110;
    const BYTE  ALPHA_OPAQUE                   = 0xFF;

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
    CIFWnd* FindSecondBarControl(CIFExtQuickSlotSecond* pSelf, CInterfaceResource& res, int nId)
    {
        if ( CIFWnd* p = res.FindValueByKey(nId, false) )
            return p;
        return static_cast<CIFWnd*>(pSelf->GetChildById(nId));
    }

    void EnsureSecondProgrammaticPageControls(CIFExtQuickSlotSecond* pSelf, CInterfaceResource& res,
                                              BYTE byLayout, const SIZE& /*baseSize*/)
    {
        RECT rcBg, rcNext, rcPrev, rcLabel;
        const char* szNextTex = s_szUpArrowTex;
        const char* szPrevTex = s_szDownArrowTex;

        switch ( byLayout )
        {
        case CIFExtQuickSlotSecond::LAYOUT_HORIZONTAL:
            rcBg.left = 401; rcBg.top = 0;   rcBg.right = 20; rcBg.bottom = 40;
            rcNext.left = 401; rcNext.top = 1;  rcNext.right = 20; rcNext.bottom = 12;
            rcPrev.left = 401; rcPrev.top = 26; rcPrev.right = 20; rcPrev.bottom = 12;
            rcLabel.left = 402; rcLabel.top = 14; rcLabel.right = 18; rcLabel.bottom = 12;
            break;
        case CIFExtQuickSlotSecond::LAYOUT_HORIZONTAL_TWO_ROWS:
            rcBg.left = 209; rcBg.top = 0;   rcBg.right = 20; rcBg.bottom = 76;
            rcNext.left = 209; rcNext.top = 1;  rcNext.right = 20; rcNext.bottom = 12;
            rcPrev.left = 209; rcPrev.top = 62; rcPrev.right = 20; rcPrev.bottom = 12;
            rcLabel.left = 210; rcLabel.top = 32; rcLabel.right = 18; rcLabel.bottom = 12;
            break;
        case CIFExtQuickSlotSecond::LAYOUT_VERTICAL:
            rcBg.left = 0;   rcBg.top = 401; rcBg.right = 42; rcBg.bottom = 20;
            rcNext.left = 28; rcNext.top = 401; rcNext.right = 12; rcNext.bottom = 20;
            rcPrev.left = 1;  rcPrev.top = 401; rcPrev.right = 12; rcPrev.bottom = 20;
            rcLabel.left = 12; rcLabel.top = 405; rcLabel.right = 17; rcLabel.bottom = 12;
            szNextTex = s_szRightArrowTex;
            szPrevTex = s_szLeftArrowTex;
            break;
        case CIFExtQuickSlotSecond::LAYOUT_VERTICAL_TWO_ROWS:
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

        CIFWnd* pBg = FindSecondBarControl(pSelf, res, CONTROL_PAGE_BG);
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

        CIFWnd* pNext = FindSecondBarControl(pSelf, res, CONTROL_PAGE_NEXT);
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

        CIFWnd* pPrev = FindSecondBarControl(pSelf, res, CONTROL_PAGE_PREV);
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

        CIFWnd* pLabel = FindSecondBarControl(pSelf, res, CONTROL_PAGE_LABEL);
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

CIFExtQuickSlotSecond::CIFExtQuickSlotSecond()
{
    m_bVertical             = 0;
    m_bTwoRows              = 0;
    m_bTransparent          = 0;
    m_bSlotsLocked          = 0;
    m_bWindowLocked         = 0;
    m_pUnderMenuBar         = NULL;
    m_bExpanded             = 1;
    m_byLayout              = LAYOUT_NONE;
    m_bUsingFallbackSection = 0;
    m_nPage                 = 0;
}

CIFExtQuickSlotSecond::~CIFExtQuickSlotSecond()
{
    SaveOptions();
}

CIFExtQuickSlotSecond* CIFExtQuickSlotSecond::CreateObject()
{
    void* pBlock = MemCacheAlloc(sizeof(CIFExtQuickSlotSecond));
    if ( !pBlock )
        return NULL;
    return new (pBlock) CIFExtQuickSlotSecond();
}

void CIFExtQuickSlotSecond::DestroyObject(CIFExtQuickSlotSecond* pObject)
{
    if ( pObject )
    {
        pObject->~CIFExtQuickSlotSecond();
        MemCacheFree(pObject);
    }
}

void* CIFExtQuickSlotSecond::GetClassMetadataAddress()
{
    return &g_CIFExtQuickSlotSecondRuntimeClass;
}

int CIFExtQuickSlotSecond::GetClassMetadataValue()
{
    return (int)g_CIFExtQuickSlotSecondRuntimeClass.pParent;
}

void* CIFExtQuickSlotSecond::GetSharedDispatchMetadata()
{
    return &g_CIFExtQuickSlotSecondMessageMap;
}

void CIFExtQuickSlotSecond::SaveOptions()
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
    fwrite(&m_nPage, sizeof(m_nPage), 1, pFile);
    fclose(pFile);
}

void CIFExtQuickSlotSecond::SetExpanded(BYTE bExpanded)
{
    m_bExpanded = bExpanded;
    if ( CIFWnd* pExpandBtn = m_resource.FindValueByKey(CONTROL_EXPAND_BUTTON, false) )
    {
        if ( m_byLayout == LAYOUT_HORIZONTAL || m_byLayout == LAYOUT_HORIZONTAL_TWO_ROWS )
        {
            pExpandBtn->SetPrimaryTextureName(
                LString(bExpanded ? s_szHCloseButton : s_szHOpenButton), 0, 0);
        }
        else if ( m_byLayout == LAYOUT_VERTICAL || m_byLayout == LAYOUT_VERTICAL_TWO_ROWS )
        {
            pExpandBtn->SetPrimaryTextureName(
                LString(bExpanded ? s_szVCloseButton : s_szVOpenButton), 0, 0);
        }
    }

    if ( m_byLayout == LAYOUT_HORIZONTAL || m_byLayout == LAYOUT_VERTICAL )
    {
        for ( int nCell = 0; nCell < CELL_COUNT; ++nCell )
        {
            if ( CIFWnd* pCell = m_resource.FindValueByKey(CONTROL_CELL + nCell, false) )
                pCell->SetVisible(m_bExpanded);
            if ( CIFWnd* pFrame = m_resource.FindValueByKey(CONTROL_CELL_FRAME + nCell, false) )
                pFrame->SetVisible(m_bExpanded);
        }
    }
    else if ( m_byLayout == LAYOUT_HORIZONTAL_TWO_ROWS || m_byLayout == LAYOUT_VERTICAL_TWO_ROWS )
    {
        for ( int nCell = 0; nCell < CELL_COUNT; ++nCell )
        {
            if ( CIFWnd* pCell = m_resource.FindValueByKey(CONTROL_CELL + nCell, false) )
                pCell->SetVisible(m_bExpanded);
            if ( nCell < CELLS_PER_ROW )
            {
                if ( CIFWnd* pFrame = m_resource.FindValueByKey(CONTROL_CELL_FRAME + nCell, false) )
                    pFrame->SetVisible(m_bExpanded);
            }
        }
    }
    if ( CIFWnd* pExpandedPart = m_resource.FindValueByKey(CONTROL_EXPANDED_PART, false) )
        pExpandedPart->SetVisible(m_bExpanded);

    for ( int nId = CONTROL_PAGE_BG; nId <= CONTROL_PAGE_NEXT; ++nId )
    {
        if ( CIFWnd* pPageCtrl = FindSecondBarControl(this, m_resource, nId) )
            pPageCtrl->SetVisible(m_bExpanded);
    }
    if ( m_bExpanded )
    {
        if ( CIFWnd* pLabel = FindSecondBarControl(this, m_resource, CONTROL_PAGE_LABEL) )
        {
            wchar_t szPage[16];
            swprintf_s(szPage, sizeof(szPage) / sizeof(szPage[0]), L"%d", m_nPage + 1);
            pLabel->SetText(szPage);
        }
    }
}

void CIFExtQuickSlotSecond::ToggleOptions()
{
    if ( !g_pCGInterface )
        return;
    if ( CIFExtQuickSlot* pPrimary = static_cast<CIFExtQuickSlot*>(g_pCGInterface->GetExtQuickSlotWnd()) )
        pPrimary->ToggleOptions();
}

void CIFExtQuickSlotSecond::ToggleExpanded()
{
    SetExpanded(m_bExpanded == 0);
}

void CIFExtQuickSlotSecond::ClearLinkedSlotTextures()
{
    const int nTotalSlots = PAGE_COUNT * CELL_COUNT;
    for ( int nIndex = 0; nIndex < nTotalSlots; ++nIndex )
    {
        if ( CIFSlotWithHelp* pSlot = GetLinkedQuickSlot(m_pUnderMenuBar, FIRST_LINKED_QUICKSLOT + nIndex) )
        {
            pSlot->SetSlotObject(NULL);
            pSlot->SetPrimaryTextureName(LString(""), 0, 0);
        }
    }
}

void CIFExtQuickSlotSecond::RebuildSlotLayout()
{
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

    if ( byLayout == m_byLayout )
    {
        for ( int nCell = 0; nCell < CELL_COUNT; ++nCell )
        {
            if ( CIFExtQuickSlotSlot* pCell =
                     static_cast<CIFExtQuickSlotSlot*>(m_resource.FindValueByKey(CONTROL_CELL + nCell, false)) )
            {
                pCell->SetLinkedSlot(
                    GetLinkedQuickSlot(m_pUnderMenuBar, FIRST_LINKED_QUICKSLOT + m_nPage * CELL_COUNT + nCell));
            }
        }
        if ( CIFWnd* pLabel = FindSecondBarControl(this, m_resource, CONTROL_PAGE_LABEL) )
        {
            wchar_t szPage[16];
            swprintf_s(szPage, sizeof(szPage) / sizeof(szPage[0]), L"%d", m_nPage + 1);
            pLabel->SetText(szPage);
        }
        return;
    }

    if ( m_byLayout <= LAYOUT_VERTICAL_TWO_ROWS )
    {
        const char* szDestroy = m_bUsingFallbackSection
            ? s_aszFallbackSection[m_byLayout]
            : s_aszSecondSection[m_byLayout];
        m_resource.DestroyControlsFromLayout(LString(szDestroy));
    }

    m_bUsingFallbackSection = 0;
    m_resource.CreateControlsFromLayout(LString(s_aszSecondSection[byLayout]), this);
    if ( !m_resource.FindValueByKey(CONTROL_BACKGROUND, false) )
    {
        m_bUsingFallbackSection = 1;
        m_resource.CreateControlsFromLayout(LString(s_aszFallbackSection[byLayout]), this);
    }

    SIZE size = { 194, 72 };
    if ( CIFWnd* pBg = m_resource.FindValueByKey(CONTROL_BACKGROUND, false) )
    {
        pBg->GetSize(&size);
        SetExtentAlias(size.cx, size.cy);
    }
    m_byLayout = byLayout;

    if ( !m_resource.FindValueByKey(CONTROL_PAGE_BG, false) )
        EnsureSecondProgrammaticPageControls(this, m_resource, m_byLayout, size);

    POINT pt;
    GetPosition(&pt);
    for ( int nCell = 0; nCell < CELL_COUNT; ++nCell )
    {
        CIFExtQuickSlotSlot* pCell =
            static_cast<CIFExtQuickSlotSlot*>(m_resource.FindValueByKey(CONTROL_CELL + nCell, false));
        if ( !pCell )
            continue;
        pCell->SetLinkedSlot(
            GetLinkedQuickSlot(m_pUnderMenuBar, FIRST_LINKED_QUICKSLOT + m_nPage * CELL_COUNT + nCell));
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
            if ( nCell >= CELLS_PER_ROW )
                pCell->MoveTo(pt.x + 41, pt.y + nOffset - 149);
            else
                pCell->MoveTo(pt.x + 5, pt.y + nOffset + 31);
            break;
        }
    }
    SetExpanded(m_bExpanded);
}

void CIFExtQuickSlotSecond::ApplyOptions()
{
    RebuildSlotLayout();

    const BYTE byAlpha = m_bTransparent ? ALPHA_TRANSPARENT : ALPHA_OPAQUE;
    for ( int nId = CONTROL_BACKGROUND; nId <= CONTROL_FRAME_LAST; ++nId )
    {
        if ( CIFWnd* pCtrl = m_resource.FindValueByKey(nId, false) )
            pCtrl->SetAlpha(byAlpha);
    }
    if ( m_bExpanded )
    {
        if ( CIFWnd* pExpandedPart = m_resource.FindValueByKey(CONTROL_EXPANDED_PART, false) )
            pExpandedPart->SetAlpha(byAlpha);
        if ( m_byLayout == LAYOUT_HORIZONTAL || m_byLayout == LAYOUT_VERTICAL )
        {
            for ( int nCell = 0; nCell < CELL_COUNT; ++nCell )
            {
                if ( CIFWnd* pCell = m_resource.FindValueByKey(CONTROL_CELL + nCell, false) )
                    pCell->SetAlpha(byAlpha);
                if ( CIFWnd* pFrame = m_resource.FindValueByKey(CONTROL_CELL_FRAME + nCell, false) )
                    pFrame->SetAlpha(byAlpha);
            }
        }
        else if ( m_byLayout == LAYOUT_HORIZONTAL_TWO_ROWS || m_byLayout == LAYOUT_VERTICAL_TWO_ROWS )
        {
            for ( int nCell = 0; nCell < CELL_COUNT; ++nCell )
            {
                if ( CIFWnd* pCell = m_resource.FindValueByKey(CONTROL_CELL + nCell, false) )
                    pCell->SetAlpha(byAlpha);
                if ( nCell < CELLS_PER_ROW )
                {
                    if ( CIFWnd* pFrame = m_resource.FindValueByKey(CONTROL_CELL_FRAME + nCell, false) )
                        pFrame->SetAlpha(byAlpha);
                }
            }
        }
        for ( int nId = CONTROL_PAGE_BG; nId <= CONTROL_PAGE_NEXT; ++nId )
        {
            if ( CIFWnd* pPageCtrl = FindSecondBarControl(this, m_resource, nId) )
                pPageCtrl->SetAlpha(byAlpha);
        }
    }

    for ( int nCell = 0; nCell < CELL_COUNT; ++nCell )
    {
        if ( CIFWnd* pCell = m_resource.FindValueByKey(CONTROL_CELL + nCell, false) )
            pCell->SetFlag64(m_bSlotsLocked == 0);
    }
    if ( CIFWnd* pBg = m_resource.FindValueByKey(CONTROL_BACKGROUND, false) )
        pBg->SetEnabled(m_bWindowLocked == 0);
}

void CIFExtQuickSlotSecond::LoadOptions()
{
    char szPath[512];
    sprintf_s(szPath, sizeof(szPath), s_szOptionsPath, g_pMainFrame->m_szProgramDir);
    FILE* pFile = NULL;
    fopen_s(&pFile, szPath, "rb");
    if ( pFile )
    {
        int nVersion = 0;
        fread(&nVersion, sizeof(nVersion), 1, pFile);
        if ( nVersion == OPTIONS_VERSION )
        {
            BYTE bVertical, bTwoRows, bTransparent, bSlotsLocked, bWindowLocked;
            int  nPage = 0;
            fread(&m_bExpanded, 1, 1, pFile);
            fread(&bVertical, 1, 1, pFile);
            fread(&bTwoRows, 1, 1, pFile);
            fread(&bTransparent, 1, 1, pFile);
            fread(&bSlotsLocked, 1, 1, pFile);
            fread(&bWindowLocked, 1, 1, pFile);
            if ( fread(&nPage, sizeof(nPage), 1, pFile) == 1 && nPage >= 0 && nPage < PAGE_COUNT )
                m_nPage = nPage;
            SetVerticalLayout(bVertical);
            SetTwoRowLayout(bTwoRows);
            SetTransparentBackground(bTransparent);
            SetSlotInteractionLocked(bSlotsLocked);
            SetWindowMovementLocked(bWindowLocked);
        }
        fclose(pFile);
    }
    else
    {
        m_bExpanded = 1;
        m_nPage = 0;
        SetVerticalLayout(1);
        SetTransparentBackground(1);
        SetSlotInteractionLocked(0);
        SetWindowMovementLocked(0);
        SetTwoRowLayout(1);
    }
    ApplyOptions();
}

void CIFExtQuickSlotSecond::SetPage(int nPage)
{
    if ( nPage < 0 )
        nPage = PAGE_COUNT - 1;
    else if ( nPage >= PAGE_COUNT )
        nPage = 0;
    if ( nPage == m_nPage )
        return;
    m_nPage = nPage;
    RebuildSlotLayout();
}

void CIFExtQuickSlotSecond::PrevPage()
{
    SetPage(m_nPage - 1);
}

void CIFExtQuickSlotSecond::NextPage()
{
    SetPage(m_nPage + 1);
}

void CIFExtQuickSlotSecond::SelectHorizontalLayout()
{
    SetVerticalLayout(0);
    ApplyOptions();
}

void CIFExtQuickSlotSecond::SelectVerticalLayout()
{
    SetVerticalLayout(1);
    ApplyOptions();
}

char CIFExtQuickSlotSecond::OnCreate(int /*nParam*/)
{
    m_resource.SetResourceNameAndHash(s_szLayout);
    m_pUnderMenuBar = g_pCGInterface->GetUnderMenuBar();
    LoadOptions();
    return 1;
}

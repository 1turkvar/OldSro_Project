#include "CNIFGiftlist.h"
#include "CIFRollBook.h"
#include "CGInterface.h"
#include "CIFSlotWithHelp.h"
#include "CIFSlotWithHelpEx.h"
#include "CNIFButton.h"
#include "CNIFPageManager.h"
#include "CNIFStatic.h"
#include "CGlobalDataManager.h"
#include "CSOItem.h"
#include "CTextStringManager.h"
#include "Data/CItemData.h"
#include "SGWndRuntimeClass.h"
#include "EngineCommon/MemPoolManager.h"
#include <stdio.h>
#include <string.h>
#include <new>

namespace
{
    const DWORD SLOT_KIND_READONLY_ITEM = 15; // SLOT_KIND_MARKET: native hover tooltip + stack badge

    const char* const s_szRowNormalTex = "interface\\event\\summer_long_item_box.ddj";
    const char* const s_szRowSelectTex = "interface\\event\\summer_long_item_select_box.ddj";

    const wchar_t* GetUITextOrFallback(const wchar_t* pszKey, const wchar_t* pszFallback)
    {
        const LWString* pTxt = g_TextStringManager.GetText(pszKey);
        return (pTxt && !pTxt->empty()) ? pTxt->c_str() : pszFallback;
    }
}

// ============================================================================
// CNIFGiftlistSlot (rows 51..55 in res_ui\nifgiftlist.2dt)
// ============================================================================
SGWndRuntimeClass g_CNIFGiftlistSlotRuntimeClass("CNIFGiftlistSlot",
                                                 CNIFGiftlistSlot::CreateObject,
                                                 CNIFGiftlistSlot::DestroyObject,
                                                 &g_CNIFSlotRuntimeClass,
                                                 sizeof(CNIFGiftlistSlot), 0);

BEGIN_MSGMAP(CNIFGiftlistSlot, CNIFWnd)
    MSGMAP_ENTRY(0x8065, 0x0, 0, 0, MSGSIG_V_WPARAM_LPARAM, CNIFGiftlistSlot::OnBindControls)
END_MSGMAP()

CNIFGiftlistSlot::CNIFGiftlistSlot()
    : m_pItemSlot(NULL)
    , m_pNo(NULL)
    , m_pName(NULL)
    , m_pQty(NULL)
    , m_bBound(false)
    , m_bHasItem(false)
    , m_bSelected(false)
{
}

CNIFGiftlistSlot::~CNIFGiftlistSlot()
{
}

CNIFGiftlistSlot* CNIFGiftlistSlot::CreateObject()
{
    void* pBlock = MemCacheAlloc(sizeof(CNIFGiftlistSlot));
    if ( !pBlock )
        return NULL;
    return new (pBlock) CNIFGiftlistSlot();
}

void CNIFGiftlistSlot::DestroyObject(CNIFGiftlistSlot* pObject)
{
    if ( pObject )
    {
        pObject->~CNIFGiftlistSlot();
        MemCacheFree(pObject);
    }
}

void* CNIFGiftlistSlot::GetClassMetadataAddress()
{
    return &g_CNIFGiftlistSlotRuntimeClass;
}

int CNIFGiftlistSlot::GetClassMetadataValue()
{
    return (int)g_CNIFGiftlistSlotRuntimeClass.pParent;
}

void* CNIFGiftlistSlot::GetSharedDispatchMetadata()
{
    return &g_CNIFGiftlistSlotMessageMap;
}

int CNIFGiftlistSlot::StubReturnZero30(int /*nFlags*/, int /*x*/, int /*y*/)
{
    // Select immediately on WM_LBUTTONDOWN anywhere on the row (including over the 32x32 item icon).
    if ( m_bHasItem )
        BubbleMessage(GetControlId(), CMD_CLICK, NULL, NULL);
    return 1;
}

int CNIFGiftlistSlot::OnBindControls(const int* /*pInfo*/, const void* /*pArgument*/)
{
    EnsureBound();
    return 0;
}

void CNIFGiftlistSlot::EnsureBound()
{
    if ( m_bBound )
        return;
    m_bBound = true;

    CIFSlotWithHelpEx* pHost = static_cast<CIFSlotWithHelpEx*>(FindChildById(CTRL_ROW_SLOT_HOST));
    if ( pHost )
    {
        pHost->m_bConsumeMouse = 0;
        m_pItemSlot = pHost->m_pSlot;
        if ( m_pItemSlot )
        {
            m_pItemSlot->SetFlag64(0);
            m_pItemSlot->m_bConsumeMouse = 0;
            m_pItemSlot->SetSlotKind(SLOT_KIND_READONLY_ITEM);
        }
    }

    m_pNo   = static_cast<CNIFStatic*>(FindChildById(CTRL_ROW_NO));
    m_pName = static_cast<CNIFStatic*>(FindChildById(CTRL_ROW_NAME));
    m_pQty  = static_cast<CNIFStatic*>(FindChildById(CTRL_ROW_QTY));

    ClearItem();
}

void CNIFGiftlistSlot::PopulateItemSlot(DWORD dwRefItemID, WORD wQty)
{
    if ( !m_pItemSlot )
        return;

    SItemRecord* pRec = dwRefItemID ? g_GlobalDataManager.GetItemData(dwRefItemID) : NULL;
    if ( !pRec )
    {
        m_pItemSlot->SetSlotObject(NULL);
        m_pItemSlot->SetVisible(0);
        return;
    }

    CSOItem preview;
    preview.Reset();
    preview.m_bValid = 1;
    preview.SetRefItemId(dwRefItemID);
    preview.SetQuantity(wQty > 0 ? (DWORD)wQty : 1);
    preview.GetRefObjData();

    m_pItemSlot->SetSlotObjectFromValue(&preview);
    m_pItemSlot->m_bSlotEnabled = 1;
    m_pItemSlot->SetFlag64(0);
    m_pItemSlot->m_bConsumeMouse = 0;
    m_pItemSlot->SetPrimaryTextureName(pRec->strAssocFileIcon, 0, 0);
    m_pItemSlot->AddStyle(0x80);
    m_pItemSlot->SetSlotKind(SLOT_KIND_READONLY_ITEM);
    m_pItemSlot->SetVisible(1);
}

void CNIFGiftlistSlot::SetItem(int nDisplayNo, DWORD dwRefItemID, WORD wQty)
{
    EnsureBound();

    wchar_t wszBuf[128];

    if ( m_pNo )
    {
        swprintf(wszBuf, 128, L"%d", nDisplayNo);
        m_pNo->SetText(wszBuf);
    }

    PopulateItemSlot(dwRefItemID, wQty);

    const wchar_t* pszName = L"Unknown Item";
    SItemRecord* pRec = dwRefItemID ? g_GlobalDataManager.GetItemData(dwRefItemID) : NULL;
    if ( pRec )
    {
        const LWString* pTxt = g_TextStringManager.GetText(pRec->strNameStrID);
        if ( pTxt && !pTxt->empty() )
            pszName = pTxt->c_str();
    }
    if ( m_pName )
        m_pName->SetText(pszName);

    if ( m_pQty )
    {
        swprintf(wszBuf, 128, L"%u", (unsigned int)(wQty > 0 ? wQty : 1));
        m_pQty->SetText(wszBuf);
    }

    m_bHasItem = true;
    SetSelected(false);
}

void CNIFGiftlistSlot::ClearItem()
{
    EnsureBound();

    m_bHasItem = false;
    m_bSelected = false;
    if ( m_pNo )   m_pNo->SetText(L"");
    if ( m_pName ) m_pName->SetText(L"");
    if ( m_pQty )  m_pQty->SetText(L"");
    PopulateItemSlot(0, 0);
    SetPrimaryTextureName(LString(s_szRowNormalTex), 0, 0);
}

bool CNIFGiftlistSlot::SetSelected(bool bSelected)
{
    if ( bSelected && !m_bHasItem )
        return false;

    m_bSelected = bSelected;
    SetPrimaryTextureName(LString(bSelected ? s_szRowSelectTex : s_szRowNormalTex), 0, 0);
    return true;
}

// ============================================================================
// CNIFGiftlist (official res_ui\nifgiftlist.2dt, NIF_ID = 171)
// ============================================================================
SGWndRuntimeClass g_CNIFGiftlistRuntimeClass("CNIFGiftlist",
                                             CNIFGiftlist::CreateObject,
                                             CNIFGiftlist::DestroyObject,
                                             &g_CNIFMainFrameRuntimeClass,
                                             sizeof(CNIFGiftlist), 0);

BEGIN_MSGMAP(CNIFGiftlist, CNIFMainFrame)
    MSGMAP_ENTRY(0x102,  0x0,    0,  0,  MSGSIG_I_WPARAM_LOWORD_LPARAM, CNIFGiftlist::OnKeyDown)
    MSGMAP_ENTRY(0x8065, 0x0,    0,  0,  MSGSIG_V_WPARAM_LPARAM,        CNIFGiftlist::OnBindControls)
    MSGMAP_ENTRY(0x1,    0x0,   10, 10,  MSGSIG_V,                      CNIFGiftlist::OnReceiveClicked)
    MSGMAP_ENTRY(0x1,    0x0,   51, 55,  MSGSIG_V_ID,                   CNIFGiftlist::OnRowClicked)
    MSGMAP_ENTRY(0x2,    0x8071,11, 11,  MSGSIG_V_MESSAGE_HWND,         CNIFGiftlist::OnPageChanged)
END_MSGMAP()

CNIFGiftlist::CNIFGiftlist()
    : m_pBtnReceive(NULL)
    , m_pPageMgr(NULL)
    , m_byEventID(0)
    , m_bCanReceive(false)
    , m_nItemCount(0)
    , m_nCurPage(0)
    , m_nSelectedIndex(-1)
{
    memset(m_apRowSlots, 0, sizeof(m_apRowSlots));
    memset(m_aItems,     0, sizeof(m_aItems));
}

CNIFGiftlist::~CNIFGiftlist()
{
}

CNIFGiftlist* CNIFGiftlist::CreateObject()
{
    void* pBlock = MemCacheAlloc(sizeof(CNIFGiftlist));
    if ( !pBlock )
        return NULL;
    return new (pBlock) CNIFGiftlist();
}

void CNIFGiftlist::DestroyObject(CNIFGiftlist* pObject)
{
    if ( pObject )
    {
        pObject->~CNIFGiftlist();
        MemCacheFree(pObject);
    }
}

void* CNIFGiftlist::GetClassMetadataAddress()
{
    return &g_CNIFGiftlistRuntimeClass;
}

int CNIFGiftlist::GetClassMetadataValue()
{
    return (int)g_CNIFGiftlistRuntimeClass.pParent;
}

void* CNIFGiftlist::GetSharedDispatchMetadata()
{
    return &g_CNIFGiftlistMessageMap;
}

char CNIFGiftlist::CloseWindow()
{
    SetVisible(0);
    return 1;
}

int CNIFGiftlist::OnBindControls(const int* /*pInfo*/, const void* /*pArgument*/)
{
    m_pBtnReceive = static_cast<CNIFButton*>(FindChildById(CTRL_BTN_RECEIVE));
    m_pPageMgr    = static_cast<CNIFPageManager*>(FindChildById(CTRL_PAGE_MGR));

    if ( m_pTitle )
    {
        m_pTitle->m_font.SetColorSlot(CNGFontTexture::SLOT_NORMAL, 0xFFFFFFFF);
        m_pTitle->SetText(GetUITextOrFallback(L"UIIT_STT_ATTENDANCE_EVENT", L"Attendance Event"));
    }

    if ( m_pBtnReceive )
    {
        m_pBtnReceive->m_font.SetColorSlot(CNGFontTexture::SLOT_NORMAL, 0xFFFFFFFF);
        m_pBtnReceive->SetText(GetUITextOrFallback(L"UIIT_STT_ATTENDANCE_EVENT_GET", L"Receive"));
    }

    if ( CNIFWnd* pPanel = static_cast<CNIFWnd*>(FindChildById(CTRL_LIST_PANEL)) )
    {
        if ( CNIFStatic* pNo = static_cast<CNIFStatic*>(pPanel->FindChildById(CTRL_HDR_NO)) )
            pNo->SetText(GetUITextOrFallback(L"UIIT_CTL_WARENETWORK_RESULT_NUMBER", L"Number"));
        if ( CNIFStatic* pItem = static_cast<CNIFStatic*>(pPanel->FindChildById(CTRL_HDR_ITEM)) )
            pItem->SetText(GetUITextOrFallback(L"UIIT_CTL_WARENETWORK_RESULT_ITEM", L"Item"));
        if ( CNIFStatic* pName = static_cast<CNIFStatic*>(pPanel->FindChildById(CTRL_HDR_NAME)) )
            pName->SetText(GetUITextOrFallback(L"UIIT_CTL_WARENETWORK_RESULT_NAME", L"Name"));
        if ( CNIFStatic* pQty = static_cast<CNIFStatic*>(pPanel->FindChildById(CTRL_HDR_QTY)) )
            pQty->SetText(GetUITextOrFallback(L"UIIT_CTL_WARENETWORK_RESULT_FIGURE", L"Quantity"));
    }

    for ( int r = 0; r < ROWS_PER_PAGE; ++r )
    {
        m_apRowSlots[r] = static_cast<CNIFGiftlistSlot*>(FindChildById(CTRL_ROW_FIRST + r));
        if ( m_apRowSlots[r] )
            m_apRowSlots[r]->EnsureBound();
    }

    if ( m_pPageMgr )
        m_pPageMgr->SetVisible(0);

    CGInterface::CenterNifWndOnScreen(this);
    SetVisible(0);
    return 0;
}

int CNIFGiftlist::OnKeyDown(int nKey, int /*nArg2*/, int /*nArg3*/)
{
    if ( nKey != VK_ESCAPE )
        return 0;
    SetVisible(0);
    return 1;
}

void CNIFGiftlist::OnPageChanged(const int* pInfo, const void* /*pArgument*/)
{
    if ( !pInfo )
        return;
    int nPage = pInfo[CNIFPageManager::PAGE_INFO_PAGE];
    if ( nPage < 0 )
        nPage = 0;
    m_nCurPage       = nPage;
    m_nSelectedIndex = -1;
    RefreshRows();
    UpdateReceiveButtonState();
}

void CNIFGiftlist::UpdateReceiveButtonState()
{
    if ( !m_pBtnReceive )
        return;
    bool bValidSel = (m_nSelectedIndex >= 0 && m_nSelectedIndex < m_nItemCount);
    m_pBtnReceive->SetEnabled(m_bCanReceive && bValidSel);
    m_pBtnReceive->SetText(m_bCanReceive ? GetUITextOrFallback(L"UIIT_STT_ATTENDANCE_EVENT_GET", L"Receive")
                                         : L"Received");
}

void CNIFGiftlist::OpenForEvent(BYTE byEventID, const SGiftItem* pItems, int nCount, bool bCanReceive)
{
    m_byEventID      = byEventID;
    m_bCanReceive    = bCanReceive;
    m_nCurPage       = 0;
    m_nSelectedIndex = -1;
    m_nItemCount     = 0;

    if ( pItems && nCount > 0 )
    {
        if ( nCount > MAX_GIFT_ITEMS )
            nCount = MAX_GIFT_ITEMS;
        memcpy(m_aItems, pItems, sizeof(SGiftItem) * nCount);
        m_nItemCount = nCount;
    }

    int nTotalPages = (m_nItemCount + ROWS_PER_PAGE - 1) / ROWS_PER_PAGE;
    if ( nTotalPages < 1 )
        nTotalPages = 1;

    if ( m_pPageMgr )
    {
        if ( nTotalPages > 1 )
        {
            m_pPageMgr->SetPages(0, (unsigned int)nTotalPages);
            m_pPageMgr->SetVisible(1);
        }
        else
        {
            m_pPageMgr->SetVisible(0);
        }
    }

    RefreshRows();
    UpdateReceiveButtonState();

    CGInterface::CenterNifWndOnScreen(this);
    SetVisible(1);
    RequestTailReorder();
}

void CNIFGiftlist::RefreshRows()
{
    int nStart = m_nCurPage * ROWS_PER_PAGE;

    for ( int r = 0; r < ROWS_PER_PAGE; ++r )
    {
        CNIFGiftlistSlot* pSlot = m_apRowSlots[r];
        if ( !pSlot )
            continue;

        int idx = nStart + r;
        if ( idx < m_nItemCount )
        {
            const SGiftItem& it = m_aItems[idx];
            pSlot->SetItem(idx + 1, it.dwRefItemID, it.wQuantity);
            if ( idx == m_nSelectedIndex )
                pSlot->SetSelected(true);
        }
        else
        {
            pSlot->ClearItem();
        }
    }
}

void CNIFGiftlist::OnRowClicked(int nCtrlId)
{
    int nRow = nCtrlId - CTRL_ROW_FIRST;
    if ( nRow < 0 || nRow >= ROWS_PER_PAGE )
        return;

    int nItemIdx = m_nCurPage * ROWS_PER_PAGE + nRow;
    if ( nItemIdx < 0 || nItemIdx >= m_nItemCount )
        return;

    for ( int r = 0; r < ROWS_PER_PAGE; ++r )
    {
        if ( m_apRowSlots[r] && m_apRowSlots[r]->HasItem() )
            m_apRowSlots[r]->SetSelected(r == nRow);
    }

    m_nSelectedIndex = nItemIdx;
    UpdateReceiveButtonState();
}

void CNIFGiftlist::OnReceiveClicked()
{
    if ( !m_bCanReceive || m_byEventID == 0 || m_nSelectedIndex < 0 || m_nSelectedIndex >= m_nItemCount )
        return;

    BYTE  byEventID         = m_byEventID;
    DWORD dwSelectedRefItem = m_aItems[m_nSelectedIndex].dwRefItemID;

    m_bCanReceive = false;
    if ( m_pBtnReceive )
        m_pBtnReceive->SetEnabled(false);

    SetVisible(0);

    if ( g_pCGInterface )
    {
        CIFRollBook* pRollBook = g_pCGInterface->GetRollBookWnd();
        if ( pRollBook )
            pRollBook->ConfirmClaimFromGiftList(byEventID, dwSelectedRefItem);
    }
}

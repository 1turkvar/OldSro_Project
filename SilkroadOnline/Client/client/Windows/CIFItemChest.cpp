#include "CIFItemChest.h"
#include "CIFItemChestGuide.h"
#include "CAlramGuideMgrWnd.h"
#include "CGInterface.h"
#include "CIFMessageBox.h"
#include "CIFSlotWithHelp.h"
#include "CNIFBarWnd.h"
#include "CNIFButton.h"
#include "CNIFPageManager.h"
#include "CNIFScrollBar.h"
#include "CNIFStatic.h"
#include "CNIFTabButton.h"
#include "CGame.h"
#include "CGlobalDataManager.h"
#include "CSOItem.h"
#include "CTextStringManager.h"
#include "Data/CItemData.h"
#include "SGWndRuntimeClass.h"
#include "CIFItemChest.h"
#include "CIFButton.h"
#include "CIFStatic.h"
#include "CIFItemMall.h"
#include "CIFNewItemMall.h"
#include "CUIWindowSwitch.h"
#include "CGInterface.h"
#include "CGFXMainFrame.h"
#include "CGame.h"
#include "CGlobalDataManager.h"
#include "CTextStringManager.h"
#include "CICPlayer.h"
#include "Data/CItemData.h"
#include "SGWndRuntimeClass.h"
#include "MsgStreamBuffer.h"
#include "CNInterfaceResource.h"
#include "CIFMainPopup.h"
#include "CIFInventory.h"
#include "EngineCommon/MemPoolManager.h"
#include <stdio.h>
#include <string.h>
#include <new>

namespace
{
    const DWORD SLOT_KIND_READONLY_ITEM = 15; // SLOT_KIND_MARKET: native hover tooltip

    // Exact control IDs of the 12 row slots in res_ui\nifgetcashitemwnd.2dt
    const int s_anGetSlotIds[CIFItemChest::ROWS_PER_PAGE] =
    {
        456, 471, 478, 485, 492, 499, 506, 513, 520, 527, 534, 541
    };

    const int s_anLogSlotIds[CIFItemChest::ROWS_PER_PAGE] =
    {
        456, 127, 134, 141, 148, 155, 162, 169, 176, 183, 190, 197
    };

    void AnsiToWideSafe(const char* src, wchar_t* dst, size_t dstCap)
    {
        if ( !dst || dstCap == 0 )
            return;
        dst[0] = L'\0';
        if ( !src || !src[0] )
            return;
        MultiByteToWideChar(CP_ACP, 0, src, -1, dst, (int)dstCap);
        dst[dstCap - 1] = L'\0';
    }
}

// ============================================================================
// Helper Row Slot 1: CNIFGetCashItemGetSlot (Items tab 3-slice row bar)
// Registered under official .2dt class name "CNIFGetCashItemGetSlot"
// ============================================================================
class CNIFGetCashItemGetSlot : public CNIFBarWnd
{
public:
    virtual void* GetClassMetadataAddress();
    virtual int   GetClassMetadataValue();
    virtual ~CNIFGetCashItemGetSlot();
    virtual void* GetSharedDispatchMetadata();

    CNIFGetCashItemGetSlot();
    static CNIFGetCashItemGetSlot* CreateObject();
    static void DestroyObject(CNIFGetCashItemGetSlot* pObject);

    int  OnBindControls(const int* pInfo, const void* pArgument);
    void OnTakeClicked();

    void SetItemRow(int nRowNum, const CIFItemChest::SChestItem* pItem, bool bCanTake);

private:
    enum
    {
        CTRL_NO   = 457,
        CTRL_NAME = 458,
        CTRL_QTY  = 459,
        CTRL_DATE = 460,
        CTRL_TYPE = 461,
        CTRL_TAKE = 463,
        CTRL_ICON = 901,
    };

    CNIFStatic*      m_pNo;
    CNIFStatic*      m_pName;
    CNIFStatic*      m_pQty;
    CNIFStatic*      m_pDate;
    CNIFStatic*      m_pType;
    CNIFButton*      m_pBtnTake;
    CIFSlotWithHelp* m_pIconSlot;
    DWORD            m_dwChestID;
};

SGWndRuntimeClass g_CNIFGetCashItemGetSlotRuntimeClass("CNIFGetCashItemGetSlot",
                                                       CNIFGetCashItemGetSlot::CreateObject,
                                                       CNIFGetCashItemGetSlot::DestroyObject,
                                                       &g_CNIFBarWndRuntimeClass,
                                                       sizeof(CNIFGetCashItemGetSlot), 0);

BEGIN_MSGMAP(CNIFGetCashItemGetSlot, CNIFWnd)
    MSGMAP_ENTRY(0x8065, 0x0,   0,   0, MSGSIG_V_WPARAM_LPARAM, CNIFGetCashItemGetSlot::OnBindControls)
    MSGMAP_ENTRY(0x1,    0x0, 463, 463, MSGSIG_V,               CNIFGetCashItemGetSlot::OnTakeClicked)
END_MSGMAP()

CNIFGetCashItemGetSlot::CNIFGetCashItemGetSlot()
    : m_pNo(NULL)
    , m_pName(NULL)
    , m_pQty(NULL)
    , m_pDate(NULL)
    , m_pType(NULL)
    , m_pBtnTake(NULL)
    , m_pIconSlot(NULL)
    , m_dwChestID(0)
{
}

CNIFGetCashItemGetSlot::~CNIFGetCashItemGetSlot()
{
}

CNIFGetCashItemGetSlot* CNIFGetCashItemGetSlot::CreateObject()
{
    void* pBlock = MemCacheAlloc(sizeof(CNIFGetCashItemGetSlot));
    if ( !pBlock )
        return NULL;
    return new (pBlock) CNIFGetCashItemGetSlot();
}

void CNIFGetCashItemGetSlot::DestroyObject(CNIFGetCashItemGetSlot* pObject)
{
    if ( pObject )
    {
        pObject->~CNIFGetCashItemGetSlot();
        MemCacheFree(pObject);
    }
}

void* CNIFGetCashItemGetSlot::GetClassMetadataAddress()   { return &g_CNIFGetCashItemGetSlotRuntimeClass; }
int   CNIFGetCashItemGetSlot::GetClassMetadataValue()     { return (int)g_CNIFGetCashItemGetSlotRuntimeClass.pParent; }
void* CNIFGetCashItemGetSlot::GetSharedDispatchMetadata() { return &g_CNIFGetCashItemGetSlotMessageMap; }

int CNIFGetCashItemGetSlot::OnBindControls(const int* /*pInfo*/, const void* /*pArgument*/)
{
    m_pNo      = static_cast<CNIFStatic*>(FindChildById(CTRL_NO));
    m_pName    = static_cast<CNIFStatic*>(FindChildById(CTRL_NAME));
    m_pQty     = static_cast<CNIFStatic*>(FindChildById(CTRL_QTY));
    m_pDate    = static_cast<CNIFStatic*>(FindChildById(CTRL_DATE));
    m_pType    = static_cast<CNIFStatic*>(FindChildById(CTRL_TYPE));
    m_pBtnTake = static_cast<CNIFButton*>(FindChildById(CTRL_TAKE));

    // Create a crisp 16x16 item icon slot inside the Name column for native item tooltips
    RECT rcSlot = { 36, 4, 16, 16 };
    m_pIconSlot = static_cast<CIFSlotWithHelp*>(
        CGWnd::CreateWnd(this, &g_CIFSlotWithHelpRuntimeClass, &rcSlot, CTRL_ICON, 0));
    if ( m_pIconSlot )
    {
        m_pIconSlot->SetExtentAlias(16, 16);
        m_pIconSlot->SetSlotKind(SLOT_KIND_READONLY_ITEM);
        m_pIconSlot->SetVisible(0);
    }

    if ( m_pName )
    {
        POINT ptSlot;
        GetPosition(&ptSlot);
        m_pName->MoveTo(ptSlot.x + 56, ptSlot.y + 5);
        m_pName->SetExtentAlias(136, 15);
        m_pName->SetLayoutValue1(0); // left-align next to icon
        m_pName->SetText(L"");
    }
    if ( m_pNo )   m_pNo->SetText(L"");
    if ( m_pQty )  m_pQty->SetText(L"");
    if ( m_pDate )
    {
        POINT ptSlot;
        GetPosition(&ptSlot);
        m_pDate->MoveTo(ptSlot.x + 278, ptSlot.y + 5);
        m_pDate->SetExtentAlias(84, 15);
        m_pDate->SetText(L"");
    }
    if ( m_pType ) m_pType->SetText(L"");
    if ( m_pBtnTake )
    {
        m_pBtnTake->SetText(L"Take");
        m_pBtnTake->SetVisible(0);
    }
    return 0;
}

void CNIFGetCashItemGetSlot::SetItemRow(int nRowNum, const CIFItemChest::SChestItem* pItem, bool bCanTake)
{
    if ( !pItem )
    {
        m_dwChestID = 0;
        if ( m_pNo )       m_pNo->SetText(L"");
        if ( m_pIconSlot ) CIFItemChest::PopulateMiniSlot(m_pIconSlot, 0, 0, 0);
        if ( m_pName )     m_pName->SetText(L"");
        if ( m_pQty )      m_pQty->SetText(L"");
        if ( m_pDate )     m_pDate->SetText(L"");
        if ( m_pType )     m_pType->SetText(L"");
        if ( m_pBtnTake )  m_pBtnTake->SetVisible(0);
        return;
    }

    m_dwChestID = pItem->dwChestID;

    wchar_t wszBuf[128];
    if ( m_pNo )
    {
        swprintf(wszBuf, 128, L"%02d", nRowNum);
        m_pNo->SetText(wszBuf);
    }

    CIFItemChest::PopulateMiniSlot(m_pIconSlot, pItem->dwRefItemID, pItem->wQuantity, pItem->byOptLevel);

    if ( m_pName )
    {
        CIFItemChest::FormatItemDisplayName(pItem->dwRefItemID, pItem->byOptLevel, wszBuf, 128);
        m_pName->SetText(wszBuf);
    }

    if ( m_pQty )
    {
        swprintf(wszBuf, 128, L"%u", (unsigned int)(pItem->wQuantity > 0 ? pItem->wQuantity : 1));
        m_pQty->SetText(wszBuf);
    }

    if ( m_pDate )
    {
        char szShort[12];
        strncpy_s(szShort,sizeof(szShort), pItem->szRegDate, 10);
        szShort[10] = '\0';
        AnsiToWideSafe(szShort, wszBuf, 128);
        m_pDate->SetText(wszBuf);
    }

    if ( m_pType )
    {
        m_pType->SetText(CIFItemChest::GetSourceTypeText(pItem->bySourceType));
    }

    if ( m_pBtnTake )
    {
        m_pBtnTake->SetVisible(1);
        m_pBtnTake->SetEnabled(bCanTake);
        m_pBtnTake->SetText(bCanTake ? L"Al" : L"Sira");
    }
}

void CNIFGetCashItemGetSlot::OnTakeClicked()
{
    if ( m_dwChestID == 0 || !g_pCGInterface )
        return;
    CIFItemChest* pChest = CIFItemChest::Find();
    if ( pChest )
        pChest->RequestTakeOne(m_dwChestID);
}

// ============================================================================
// Helper Row Slot 2: CNIFGetCashItemLogSlot (Take Log tab 3-slice row bar)
// Registered under official .2dt class name "CNIFGetCashItemLogSlot"
// ============================================================================
class CNIFGetCashItemLogSlot : public CNIFBarWnd
{
public:
    virtual void* GetClassMetadataAddress();
    virtual int   GetClassMetadataValue();
    virtual ~CNIFGetCashItemLogSlot();
    virtual void* GetSharedDispatchMetadata();

    CNIFGetCashItemLogSlot();
    static CNIFGetCashItemLogSlot* CreateObject();
    static void DestroyObject(CNIFGetCashItemLogSlot* pObject);

    int  OnBindControls(const int* pInfo, const void* pArgument);
    void SetLogRow(int nRowNum, const CIFItemChest::SChestLogItem* pLog);

private:
    enum
    {
        CTRL_NO   = 457,
        CTRL_NAME = 458,
        CTRL_QTY  = 459,
        CTRL_CHAR = 460,
        CTRL_DATE = 125,
        CTRL_TYPE = 126,
        CTRL_ICON = 902,
    };

    CNIFStatic*      m_pNo;
    CNIFStatic*      m_pName;
    CNIFStatic*      m_pQty;
    CNIFStatic*      m_pChar;
    CNIFStatic*      m_pDate;
    CNIFStatic*      m_pType;
    CIFSlotWithHelp* m_pIconSlot;
};

SGWndRuntimeClass g_CNIFGetCashItemLogSlotRuntimeClass("CNIFGetCashItemLogSlot",
                                                       CNIFGetCashItemLogSlot::CreateObject,
                                                       CNIFGetCashItemLogSlot::DestroyObject,
                                                       &g_CNIFBarWndRuntimeClass,
                                                       sizeof(CNIFGetCashItemLogSlot), 0);

BEGIN_MSGMAP(CNIFGetCashItemLogSlot, CNIFWnd)
    MSGMAP_ENTRY(0x8065, 0x0, 0, 0, MSGSIG_V_WPARAM_LPARAM, CNIFGetCashItemLogSlot::OnBindControls)
END_MSGMAP()

CNIFGetCashItemLogSlot::CNIFGetCashItemLogSlot()
    : m_pNo(NULL)
    , m_pName(NULL)
    , m_pQty(NULL)
    , m_pChar(NULL)
    , m_pDate(NULL)
    , m_pType(NULL)
    , m_pIconSlot(NULL)
{
}

CNIFGetCashItemLogSlot::~CNIFGetCashItemLogSlot()
{
}

CNIFGetCashItemLogSlot* CNIFGetCashItemLogSlot::CreateObject()
{
    void* pBlock = MemCacheAlloc(sizeof(CNIFGetCashItemLogSlot));
    if ( !pBlock )
        return NULL;
    return new (pBlock) CNIFGetCashItemLogSlot();
}

void CNIFGetCashItemLogSlot::DestroyObject(CNIFGetCashItemLogSlot* pObject)
{
    if ( pObject )
    {
        pObject->~CNIFGetCashItemLogSlot();
        MemCacheFree(pObject);
    }
}

void* CNIFGetCashItemLogSlot::GetClassMetadataAddress()   { return &g_CNIFGetCashItemLogSlotRuntimeClass; }
int   CNIFGetCashItemLogSlot::GetClassMetadataValue()     { return (int)g_CNIFGetCashItemLogSlotRuntimeClass.pParent; }
void* CNIFGetCashItemLogSlot::GetSharedDispatchMetadata() { return &g_CNIFGetCashItemLogSlotMessageMap; }

int CNIFGetCashItemLogSlot::OnBindControls(const int* /*pInfo*/, const void* /*pArgument*/)
{
    m_pNo   = static_cast<CNIFStatic*>(FindChildById(CTRL_NO));
    m_pName = static_cast<CNIFStatic*>(FindChildById(CTRL_NAME));
    m_pQty  = static_cast<CNIFStatic*>(FindChildById(CTRL_QTY));
    m_pChar = static_cast<CNIFStatic*>(FindChildById(CTRL_CHAR));
    m_pDate = static_cast<CNIFStatic*>(FindChildById(CTRL_DATE));
    m_pType = static_cast<CNIFStatic*>(FindChildById(CTRL_TYPE));

    RECT rcSlot = { 36, 4, 16, 16 };
    m_pIconSlot = static_cast<CIFSlotWithHelp*>(
        CGWnd::CreateWnd(this, &g_CIFSlotWithHelpRuntimeClass, &rcSlot, CTRL_ICON, 0));
    if ( m_pIconSlot )
    {
        m_pIconSlot->SetExtentAlias(16, 16);
        m_pIconSlot->SetSlotKind(SLOT_KIND_READONLY_ITEM);
        m_pIconSlot->SetVisible(0);
    }

    if ( m_pName )
    {
        POINT ptSlot;
        GetPosition(&ptSlot);
        m_pName->MoveTo(ptSlot.x + 56, ptSlot.y + 5);
        m_pName->SetExtentAlias(136, 15);
        m_pName->SetLayoutValue1(0);
        m_pName->SetText(L"");
    }
    if ( m_pNo )   m_pNo->SetText(L"");
    if ( m_pQty )  m_pQty->SetText(L"");
    if ( m_pChar ) m_pChar->SetText(L"");
    if ( m_pDate ) m_pDate->SetText(L"");
    if ( m_pType ) m_pType->SetText(L"");
    return 0;
}

void CNIFGetCashItemLogSlot::SetLogRow(int nRowNum, const CIFItemChest::SChestLogItem* pLog)
{
    if ( !pLog )
    {
        if ( m_pNo )       m_pNo->SetText(L"");
        if ( m_pIconSlot ) CIFItemChest::PopulateMiniSlot(m_pIconSlot, 0, 0, 0);
        if ( m_pName )     m_pName->SetText(L"");
        if ( m_pQty )      m_pQty->SetText(L"");
        if ( m_pChar )     m_pChar->SetText(L"");
        if ( m_pDate )     m_pDate->SetText(L"");
        if ( m_pType )     m_pType->SetText(L"");
        return;
    }

    wchar_t wszBuf[128];
    if ( m_pNo )
    {
        swprintf(wszBuf, 128, L"%02d", nRowNum);
        m_pNo->SetText(wszBuf);
    }

    CIFItemChest::PopulateMiniSlot(m_pIconSlot, pLog->dwRefItemID, pLog->wQuantity, pLog->byOptLevel);

    if ( m_pName )
    {
        CIFItemChest::FormatItemDisplayName(pLog->dwRefItemID, pLog->byOptLevel, wszBuf, 128);
        m_pName->SetText(wszBuf);
    }

    if ( m_pQty )
    {
        swprintf(wszBuf, 128, L"%u", (unsigned int)(pLog->wQuantity > 0 ? pLog->wQuantity : 1));
        m_pQty->SetText(wszBuf);
    }

    if ( m_pChar )
    {
        AnsiToWideSafe(pLog->szCharName, wszBuf, 128);
        m_pChar->SetText(wszBuf);
    }

    if ( m_pDate )
    {
        char szShort[12];
        strncpy_s(szShort,sizeof(szShort), pLog->szRecvDate, 10);
        szShort[10] = '\0';
        AnsiToWideSafe(szShort, wszBuf, 128);
        m_pDate->SetText(wszBuf);
    }

    if ( m_pType )
    {
        m_pType->SetText(CIFItemChest::GetSourceTypeText(pLog->bySourceType));
    }
}

// ============================================================================
// Main Window: CIFItemChest registered as official "CNIFGetCashItemWnd"
// ============================================================================
SGWndRuntimeClass g_CIFItemChestRuntimeClass("CNIFGetCashItemWnd",
                                             CIFItemChest::CreateObject,
                                             CIFItemChest::DestroyObject,
                                             &g_CNIFMainFrameRuntimeClass,
                                             sizeof(CIFItemChest), 0);

BEGIN_MSGMAP(CIFItemChest, CNIFMainFrame)
    MSGMAP_ENTRY(1,0,1763,1763,MSGSIG_V,CIFItemChest::OnDelivery)
    MSGMAP_ENTRY(0x102,  0x0,    0,   0, MSGSIG_I_WPARAM_LOWORD_LPARAM, CIFItemChest::OnKeyDown)
    MSGMAP_ENTRY(0x8065, 0x0,    0,   0, MSGSIG_V_WPARAM_LPARAM,        CIFItemChest::OnBindControls)
    MSGMAP_ENTRY(0x1,    0x0,   11,  11, MSGSIG_V,                      CIFItemChest::OnTabItemsClicked)
    MSGMAP_ENTRY(0x1,    0x0,   12,  12, MSGSIG_V,                      CIFItemChest::OnTabLogClicked)
    MSGMAP_ENTRY(0x1,    0x0,  105, 105, MSGSIG_V,                      CIFItemChest::OnTakeAllClicked)
    MSGMAP_ENTRY(0x2,    0x8071,204,204, MSGSIG_V_MESSAGE_HWND,         CIFItemChest::OnGetPageChanged)
    MSGMAP_ENTRY(0x2,    0x8071,205,205, MSGSIG_V_MESSAGE_HWND,         CIFItemChest::OnLogPageChanged)
    MSGMAP_ENTRY(0x2,    0x1,  451, 451, MSGSIG_V_MESSAGE_HWND,         CIFItemChest::OnScrollChanged)
END_MSGMAP()

CIFItemChest::CIFItemChest()
    : m_pTabItems(NULL)
    , m_pTabLog(NULL)
    , m_pGetPage(NULL)
    , m_pLogPage(NULL)
    , m_pGetScroll(NULL)
    , m_pLogScroll(NULL)
    , m_pGetPageMgr(NULL)
    , m_pLogPageMgr(NULL)
    , m_pInvRemainVal(NULL)
    , m_pBoxRemainVal(NULL)
    , m_pBtnTakeAll(NULL)
    , m_nActiveTab(TAB_ITEMS)
    , m_nItemOffset(0)
    , m_nLogOffset(0)
    , m_delivery(NULL)

    , m_bActionPending(false)
    , m_bUpdatingControls(false)
    , m_wFreeInvSlots(0)
    , m_nItemCount(0)
    , m_nLogCount(0)
{
    ZeroMemory(m_queued,sizeof(m_queued));
    memset(m_apGetSlots, 0, sizeof(m_apGetSlots));
    memset(m_apLogSlots, 0, sizeof(m_apLogSlots));
    memset(m_aItems,     0, sizeof(m_aItems));
    memset(m_aLog,       0, sizeof(m_aLog));
}

CIFItemChest::~CIFItemChest()
{
}

CIFItemChest* CIFItemChest::CreateObject()
{
    void* pBlock = MemCacheAlloc(sizeof(CIFItemChest));
    if ( !pBlock )
        return NULL;
    return new (pBlock) CIFItemChest();
}

void CIFItemChest::DestroyObject(CIFItemChest* pObject)
{
    if ( pObject )
    {
        pObject->~CIFItemChest();
        MemCacheFree(pObject);
    }
}

void* CIFItemChest::GetClassMetadataAddress()   { return &g_CIFItemChestRuntimeClass; }
int   CIFItemChest::GetClassMetadataValue()     { return (int)g_CIFItemChestRuntimeClass.pParent; }
void* CIFItemChest::GetSharedDispatchMetadata() { return &g_CIFItemChestMessageMap; }

char CIFItemChest::CloseWindow()
{
    SetVisible(0);
    return 1;
}

int CIFItemChest::OnKeyDown(int nKey, int /*nArg2*/, int /*nArg3*/)
{
    if ( nKey != VK_ESCAPE )
        return 0;
    SetVisible(0);
    return 1;
}

int CIFItemChest::OnBindControls(const int* /*pInfo*/, const void* /*pArgument*/)
{
    m_pTabItems = static_cast<CNIFTabButton*>(FindChildById(CTRL_TAB_ITEMS));
    m_pTabLog   = static_cast<CNIFTabButton*>(FindChildById(CTRL_TAB_LOG));
    m_pGetPage  = static_cast<CNIFWnd*>(FindChildById(CTRL_PAGE_GET));
    m_pLogPage  = static_cast<CNIFWnd*>(FindChildById(CTRL_PAGE_LOG));

    if ( m_pTitle )
    {
        m_pTitle->m_font.SetColorSlot(CNGFontTexture::SLOT_NORMAL, 0xFFFFE6A0);
        m_pTitle->SetText(L"Item Storage Box");
    }

    if ( m_pGetPage )
    {
        m_pGetScroll    = static_cast<CNIFScrollBar*>(m_pGetPage->FindChildById(CTRL_GET_SCROLL));
        m_pGetPageMgr   = static_cast<CNIFPageManager*>(m_pGetPage->FindChildById(CTRL_GET_PAGEMGR));
        m_pBtnTakeAll   = static_cast<CNIFButton*>(m_pGetPage->FindChildById(CTRL_BTN_TAKE_ALL));
        m_pInvRemainVal = static_cast<CNIFStatic*>(m_pGetPage->FindChildById(CTRL_INV_VAL));

        // Note: on m_pGetPage, id 205 is the Storage Box Remaining value CNIFStatic (id 204 is PageMgr)
        m_pBoxRemainVal = static_cast<CNIFStatic*>(m_pGetPage->FindChildById(CTRL_BOX_VAL));

        // Clean English fit for bottom counter labels so English text never clips into frame_msg_ boxes
        POINT ptPage;
        m_pGetPage->GetPosition(&ptPage);
        if ( CNIFStatic* pInvLbl = static_cast<CNIFStatic*>(m_pGetPage->FindChildById(CTRL_INV_LBL)) )
        {
            pInvLbl->MoveTo(ptPage.x + 12, ptPage.y + 321);
            pInvLbl->SetExtentAlias(116, 15);
            pInvLbl->SetLayoutValue1(0);
            pInvLbl->SetText(L"Inventory Remaining");
        }
        if ( CNIFWnd* pInvBox = static_cast<CNIFWnd*>(m_pGetPage->FindChildById(CTRL_INV_FRAME)) )
        {
            pInvBox->MoveTo(ptPage.x + 132, ptPage.y + 316);
            pInvBox->SetExtentAlias(86, 23);
        }
        if ( m_pInvRemainVal )
        {
            m_pInvRemainVal->MoveTo(ptPage.x + 136, ptPage.y + 321);
            m_pInvRemainVal->SetExtentAlias(74, 14);
            m_pInvRemainVal->SetLayoutValue1(2);
            m_pInvRemainVal->SetText(L"0");
        }
        if ( CNIFStatic* pBoxLbl = static_cast<CNIFStatic*>(m_pGetPage->FindChildById(CTRL_BOX_LBL)) )
        {
            pBoxLbl->MoveTo(ptPage.x + 228, ptPage.y + 321);
            pBoxLbl->SetExtentAlias(134, 15);
            pBoxLbl->SetLayoutValue1(2);
            pBoxLbl->SetText(L"Storage Box Remaining");
        }
        if ( CNIFWnd* pBoxFrm = static_cast<CNIFWnd*>(m_pGetPage->FindChildById(CTRL_BOX_FRAME)) )
        {
            pBoxFrm->MoveTo(ptPage.x + 368, ptPage.y + 316);
            pBoxFrm->SetExtentAlias(86, 23);
        }
        if ( m_pBoxRemainVal )
        {
            m_pBoxRemainVal->MoveTo(ptPage.x + 372, ptPage.y + 321);
            m_pBoxRemainVal->SetExtentAlias(74, 14);
            m_pBoxRemainVal->SetLayoutValue1(2);
            m_pBoxRemainVal->SetText(L"0");
        }

        for ( int r = 0; r < ROWS_PER_PAGE; ++r )
        {
            m_apGetSlots[r] = static_cast<CNIFGetCashItemGetSlot*>(
                m_pGetPage->FindChildById(s_anGetSlotIds[r]));
        }
    }

    if ( m_pLogPage )
    {
        m_pLogScroll  = static_cast<CNIFScrollBar*>(m_pLogPage->FindChildById(CTRL_GET_SCROLL));
        m_pLogPageMgr = static_cast<CNIFPageManager*>(m_pLogPage->FindChildById(CTRL_LOG_PAGEMGR));

        for ( int r = 0; r < ROWS_PER_PAGE; ++r )
        {
            m_apLogSlots[r] = static_cast<CNIFGetCashItemLogSlot*>(
                m_pLogPage->FindChildById(s_anLogSlotIds[r]));
        }
    }

    if (!m_delivery)
    {
        RECT r={465,32,132,22};
        m_delivery=static_cast<CIFButton*>(CGWnd::CreateWnd(this,&g_CIFButtonRuntimeClass,&r,1763,0));
        if (m_delivery)
        {
            m_delivery->SetFontHandle(g_pMainFrame->GetFontHandle(0));
            m_delivery->SetLayoutValue1(1);
            m_delivery->SetLayoutValue2(1);
            m_delivery->SetPrimaryTextureName(LString("interface\\ifcommon\\com_button.ddj"),0,0);
            m_delivery->RebuildGeometry();
            m_delivery->SetText(m_toChest ? L"F10: Item Chest" : L"F10: \x00C7" L"anta");
        }
    }
    // Activate Items tab by default (hides Log page 315, shows Get page 314)
    m_nActiveTab = TAB_ITEMS;
    if ( m_pTabLog )   m_pTabLog->SetActive(0);
    if ( m_pTabItems ) m_pTabItems->SetActive(1);

    SyncPaginationControls();
    RefreshView();

    CGInterface::CenterNifWndOnScreen(this);
    SetVisible(0);
    return 0;
}

void CIFItemChest::PopulateMiniSlot(CIFSlotWithHelp* pSlot, DWORD dwRefItemID, WORD wQty, BYTE byOpt)
{
    if ( !pSlot )
        return;

    SItemRecord* pRec = dwRefItemID ? g_GlobalDataManager.GetItemData(dwRefItemID) : NULL;
    if ( !pRec )
    {
        pSlot->SetSlotObject(NULL);
        pSlot->SetVisible(0);
        return;
    }

    CSOItem preview;
    preview.Reset();
    preview.m_bValid = 1;
    preview.SetRefItemId(dwRefItemID);
    preview.SetQuantity(wQty > 0 ? (DWORD)wQty : 1);
    if ( byOpt > 0 )
        preview.SetOptLevel(byOpt);
    preview.GetRefObjData();

    pSlot->SetSlotObjectFromValue(&preview);
    pSlot->m_bSlotEnabled = 1;
    pSlot->SetPrimaryTextureName(pRec->strAssocFileIcon, 0, 0);
    pSlot->AddStyle(0x80);
    pSlot->SetSlotKind(SLOT_KIND_READONLY_ITEM);
    pSlot->SetVisible(1);
}

void CIFItemChest::FormatItemDisplayName(DWORD dwRefItemID, BYTE byOpt, wchar_t* pszOut, size_t cchOut)
{
    const wchar_t* pszBase = L"Unknown Item";
    SItemRecord* pRec = dwRefItemID ? g_GlobalDataManager.GetItemData(dwRefItemID) : NULL;
    if ( pRec )
    {
        const LWString* pName = g_TextStringManager.GetText(pRec->strNameStrID);
        if ( pName && !pName->empty() )
            pszBase = pName->c_str();
    }

    if ( byOpt > 0 )
        swprintf(pszOut, cchOut, L"%s (+%u)", pszBase, (unsigned int)byOpt);
    else
        swprintf(pszOut, cchOut, L"%s", pszBase);
}

const wchar_t* CIFItemChest::GetSourceTypeText(BYTE bySourceType)
{
    switch ( bySourceType )
    {
    case SRC_ITEM_MALL:    return L"Item Mall";
    case SRC_ATTENDANCE:   return L"Attendance";
    case SRC_BATTLE_ARENA: return L"Battle Arena";
    case SRC_CTF:          return L"CTF";
    case SRC_GM_GIFT:      return L"GM Gift";
    case SRC_FORTRESS:     return L"Fortress War";
    case SRC_EVENT:        return L"Event";
    default:               return L"Item Mall";
    }
}

void CIFItemChest::UpdateGuideBadge()
{
    if ( !g_pCGInterface )
        return;
    CAlramGuideMgrWnd* pGuideMgr =
        static_cast<CAlramGuideMgrWnd*>(g_pCGInterface->GetAlarmGuideManager());
    if ( !pGuideMgr )
        return;
    CIFWnd* pGuide = pGuideMgr->GetOrCreateGuideWindow(CAlramGuideMgrWnd::GUIDE_ITEM_CHEST);
    if ( pGuide )
        static_cast<CIFItemChestGuide*>(pGuide)->SetItemCount(m_nItemCount);
}

void CIFItemChest::SyncPaginationControls()
{
    m_bUpdatingControls = true;

    // Items tab scroll & page manager
    int nItemMaxScroll = m_nItemCount - ROWS_PER_PAGE;
    if ( nItemMaxScroll < 0 ) nItemMaxScroll = 0;
    if ( m_nItemOffset > nItemMaxScroll ) m_nItemOffset = nItemMaxScroll;
    if ( m_nItemOffset < 0 ) m_nItemOffset = 0;

    if ( m_pGetScroll )
    {
        m_pGetScroll->SetRange(0, nItemMaxScroll, 1);
        m_pGetScroll->SetPos(m_nItemOffset);
    }
    int nItemPages = (m_nItemCount + ROWS_PER_PAGE - 1) / ROWS_PER_PAGE;
    if ( nItemPages < 1 ) nItemPages = 1;
    int nItemPage = m_nItemOffset / ROWS_PER_PAGE;
    if ( nItemPage >= nItemPages ) nItemPage = nItemPages - 1;
    if ( m_pGetPageMgr )
        m_pGetPageMgr->SetPages((unsigned int)nItemPage, (unsigned int)nItemPages);

    // Log tab scroll & page manager
    int nLogMaxScroll = m_nLogCount - ROWS_PER_PAGE;
    if ( nLogMaxScroll < 0 ) nLogMaxScroll = 0;
    if ( m_nLogOffset > nLogMaxScroll ) m_nLogOffset = nLogMaxScroll;
    if ( m_nLogOffset < 0 ) m_nLogOffset = 0;

    if ( m_pLogScroll )
    {
        m_pLogScroll->SetRange(0, nLogMaxScroll, 1);
        m_pLogScroll->SetPos(m_nLogOffset);
    }
    int nLogPages = (m_nLogCount + ROWS_PER_PAGE - 1) / ROWS_PER_PAGE;
    if ( nLogPages < 1 ) nLogPages = 1;
    int nLogPage = m_nLogOffset / ROWS_PER_PAGE;
    if ( nLogPage >= nLogPages ) nLogPage = nLogPages - 1;
    if ( m_pLogPageMgr )
        m_pLogPageMgr->SetPages((unsigned int)nLogPage, (unsigned int)nLogPages);

    m_bUpdatingControls = false;
}

void CIFItemChest::RefreshView()
{
    if ( m_nActiveTab == TAB_ITEMS )
        RefreshItemsTab();
    else
        RefreshLogTab();
}

void CIFItemChest::RefreshItemsTab()
{
    bool available=false;
    for (int i=0;i<m_nItemCount;++i) if (!m_queued[i]) available=true;
    for ( int r = 0; r < ROWS_PER_PAGE; ++r )
    {
        int idx = m_nItemOffset + r;
        if ( m_apGetSlots[r] )
        {
            if ( idx < m_nItemCount )
                m_apGetSlots[r]->SetItemRow(idx + 1, &m_aItems[idx], !m_queued[idx] && !m_bActionPending);
            else
                m_apGetSlots[r]->SetItemRow(0, NULL, false);
        }
    }

    wchar_t wszNum[32];
    if ( m_pInvRemainVal )
    {
        swprintf(wszNum, 32, L"%u", (unsigned int)m_wFreeInvSlots);
        m_pInvRemainVal->SetText(wszNum);
    }
    if ( m_pBoxRemainVal )
    {
        swprintf(wszNum, 32, L"%d", m_nItemCount);
        m_pBoxRemainVal->SetText(wszNum);
    }
    if ( m_pBtnTakeAll )
        m_pBtnTakeAll->SetEnabled(available && !m_bActionPending);
}

void CIFItemChest::RefreshLogTab()
{
    for ( int r = 0; r < ROWS_PER_PAGE; ++r )
    {
        int idx = m_nLogOffset + r;
        if ( m_apLogSlots[r] )
        {
            if ( idx < m_nLogCount )
                m_apLogSlots[r]->SetLogRow(idx + 1, &m_aLog[idx]);
            else
                m_apLogSlots[r]->SetLogRow(0, NULL);
        }
    }
}

void CIFItemChest::ToggleWindow()
{
    if ( IsVisible() )
    {
        SetVisible(0);
        return;
    }

    CGInterface::CenterNifWndOnScreen(this);
    SetVisible(1);
    RequestTailReorder();
    RequestSync();
    if ( m_nActiveTab == TAB_LOG )
        RequestLog();
}

CIFItemChest* CIFItemChest::Find(bool create)
{
    if (!g_pCGInterface) return NULL;
    CNIFWnd* wnd=g_NInterfaceResource.GetInterface(NIF_ID);
    if (!wnd && create)
        wnd=g_NInterfaceResource.LoadInterfaceFile("res_ui\\nifgetcashitemwnd.2dt",g_pCGInterface,false);
    return wnd && wnd->IsKindOf(&g_CIFItemChestRuntimeClass) ? static_cast<CIFItemChest*>(wnd) : NULL;
}

void CIFItemChest::Toggle()
{
    if (!g_pLocalPlayer) return;
    CIFItemChest* wnd=Find(true);
    if (wnd) wnd->ToggleWindow();
}

bool CIFItemChest::m_toChest=false;
static DWORD s_pendingChestPackage=0;

void CIFItemChest::ResetMallDelivery()
{
    m_toChest=false;
    s_pendingChestPackage=0;
}

void CIFItemChest::TrackPurchase(DWORD package)
{
    s_pendingChestPackage=package;
}

bool CIFItemChest::MallDelivery()
{
    return m_toChest;
}

static bool MallBusy()
{
    if (s_pendingChestPackage || !g_pCGInterface) return true;
    if (CUIWindowSwitch::Instance().bOldItemMall)
    {
        CIFItemMall* mall=g_pCGInterface->GetOldItemMallWnd();
        return mall && mall->m_dwPendingPurchase;
    }
    CIFNewItemMall* mall=static_cast<CIFNewItemMall*>(g_pCGInterface->GetNewItemMallWnd());
    return mall && mall->m_dwPendingPurchase;
}

void CIFItemChest::SelectMallDelivery(CGWnd* dialog, int id)
{
    if (id && !MallBusy())
        m_toChest=(id==DELIVERY_CHEST);
    CIFItemChest* chest=Find();
    if (chest && chest->m_delivery)
        chest->m_delivery->SetText(m_toChest ? L"F10: Item Chest" : L"F10: \x00C7" L"anta");
    if (!dialog) return;
    CIFButton* bag=static_cast<CIFButton*>(dialog->GetChildById(DELIVERY_BAG));
    CIFButton* box=static_cast<CIFButton*>(dialog->GetChildById(DELIVERY_CHEST));
    if (bag && box)
    {
        bag->SetText(m_toChest ? L"\x00C7" L"antaya g\x00F6nder" : L"[x] \x00C7" L"antaya g\x00F6nder");
        box->SetText(m_toChest ? L"[x] Item Chest'e g\x00F6nder" : L"Item Chest'e g\x00F6nder");
    }
}

void CIFItemChest::AddMallDelivery(CGWnd* dialog)
{
    if (!dialog || dialog->GetChildById(DELIVERY_BAG)) return;
    SIZE size;
    dialog->GetSize(&size);
    const int width=(size.cx-24)/2;
    dialog->SetExtentAlias(size.cx,size.cy+28);
    for (int i=0;i<2;++i)
    {
        RECT r={10+i*(width+4),size.cy-5,width,22};
        CIFButton* button=static_cast<CIFButton*>(CGWnd::CreateWnd(dialog,&g_CIFButtonRuntimeClass,&r,DELIVERY_BAG+i,0));
        if (!button) return;
        button->SetFontHandle(g_pMainFrame->GetFontHandle(0));
        button->SetLayoutValue1(1);
        button->SetLayoutValue2(1);
        button->SetPrimaryTextureName(LString("interface\\ifcommon\\com_button.ddj"),0,0);
        button->RebuildGeometry();
    }
    SelectMallDelivery(dialog,0);
    g_pCGInterface->CenterWndOnScreen(dialog,0);
}

void CIFItemChest::OnDelivery()
{
    CIFWnd* mall=g_pCGInterface->GetNewItemMallWnd();
    if (mall && mall->IsVisible()) return;
    SelectMallDelivery(NULL,m_toChest ? DELIVERY_BAG : DELIVERY_CHEST);
}
static void SendChestRequest(BYTE op,DWORD arg)
{
    CMsgStreamBuffer msg(ItemChest::Request);
    msg.BeginWrite();
    msg << op << arg;
    msg.BeginRead();
    SendNetMessage(&msg);
}

void CIFItemChest::RefreshBadge() { SendChestRequest(ItemChest::Box,0); }
void CIFItemChest::RequestSync() { RefreshBadge(); }
void CIFItemChest::RequestLog() { SendChestRequest(ItemChest::Receipts,0); }

void CIFItemChest::RequestTakeOne(DWORD id)
{
    if (!id || m_bActionPending) return;
    m_bActionPending=true;
    RefreshItemsTab();
    SendChestRequest(ItemChest::Claim,id);
}

void CIFItemChest::Receive(CMsgStreamBuffer* msg)
{
    if (msg->m_nWritten-msg->m_nRead<7)
    {
        msg->SkipRemaining();
        return;
    }
    BYTE op,result,count;
    DWORD arg;
    *msg >> op >> result >> count >> arg;
    if ((op==ItemChest::Gift || op==ItemChest::GiftAll) && !count && g_pCGInterface)
    {
        wchar_t label[100];
        swprintf_s(label,ARRAYSIZE(label),L"Item Chest: %lu hesap odul aldi.",arg);
        g_pCGInterface->ShowSystemMessageByType(1,result ? label : L"Item Chest: GiftBatch kaydini kontrol edin.");
        RefreshBadge();
        return;
    }
    if (op==ItemChest::Purchase && !count && msg->m_nRead==msg->m_nWritten && g_pCGInterface)
    {
        // Purchase replies have arg=0. Only one F10 package can be outstanding.
        const DWORD package=s_pendingChestPackage;
        if (!package) return;
        s_pendingChestPackage=0;
        g_pCGInterface->SetItemMovePending(0);
        if (CUIWindowSwitch::Instance().bOldItemMall)
        {
            CIFItemMall* mall=g_pCGInterface->GetOldItemMallWnd();
            if (mall && mall->m_dwPendingPurchase)
            {
                if (result==1)
                {
                    if (mall->m_bWishlistPurchase && (g_pCGInterface->m_listQueuedActions.empty() ||
                        (DWORD)g_pCGInterface->m_listQueuedActions.front().nFirst!=package))
                        mall->EndPendingTransaction(1);
                    else
                    {
                        if (mall->m_bPurchasing) mall->RemovePurchaseAndContinue(package,1);
                        mall->ReleasePendingPurchase();
                    }
                }
                else mall->EndPendingTransaction(1);
            }
        }
        else
        {
            CIFNewItemMall* mall=static_cast<CIFNewItemMall*>(g_pCGInterface->GetNewItemMallWnd());
            if (mall && mall->m_dwPendingPurchase)
            {
                if (result==1)
                {
                    if (mall->m_bBuyFromBasket) mall->m_dwSelectedItemId=package;
                    if (mall->m_bPurchasing) mall->RemovePurchaseAndContinue(package,1);
                    mall->ReleasePendingPurchase();
                }
                else mall->EndPendingTransaction(1);
            }
        }
        g_pCGInterface->ShowSystemMessageByType(1,result==1 ? L"Satin alinan esya Item Chest'e eklendi." :
            (result==2 ? L"Satin alma sonucu belirsiz. Tekrarlamadan once Item Chest'i kontrol edin." :
                        L"Item Chest satin almasi reddedildi."));
        RefreshBadge();
        return;
    }
    CIFItemChest* window=Find(true);
    if (!window || count>MAX_ENTRIES || msg->m_nWritten-msg->m_nRead!=count*ItemChest::BoxRowBytes)
    {
        msg->SkipRemaining();
        return;
    }
    if (op==ItemChest::Claim || op==ItemChest::ClaimAll)
    {
        window->m_bActionPending=false;
        g_pCGInterface->ShowSystemMessageByType(1,result==1 ?
            L"Teslim tamamland\u0131. E\u015fyalar \u00e7antaya eklendi." :
            result==2 ? L"\u00c7antada yeterli bo\u015f yer yok." :
            L"Teslim yap\u0131lamad\u0131. Sand\u0131\u011f\u0131 kontrol edin.");
        RefreshBadge();
        return;
    }
    if (!result || (op!=ItemChest::Box && op!=ItemChest::Receipts))
    {
        msg->SkipRemaining();
        g_pCGInterface->ShowSystemMessageByType(1,L"Item Chest okunamadi.");
        return;
    }
    for (int i=0;i<count;++i)
    {
        DWORD id,ref,amount;
        BYTE pending,source;
        char date[11],receiver[33];
        *msg >> id >> ref >> amount >> pending >> source;
        msg->ReadBytes(date,11);
        msg->ReadBytes(receiver,33);
        date[10]=receiver[32]=0;
        if (op==ItemChest::Box)
        {
            SChestItem& item=window->m_aItems[i];
            item.dwChestID=id;
            item.dwRefItemID=ref;
            item.wQuantity=(WORD)amount;
            item.bySourceType=source;
            strcpy_s(item.szRegDate,sizeof(item.szRegDate),date);
            window->m_queued[i]=pending!=0;
        }
        else
        {
            SChestLogItem& item=window->m_aLog[i];
            item.dwChestID=id;
            item.dwRefItemID=ref;
            item.wQuantity=(WORD)amount;
            item.bySourceType=source;
            strcpy_s(item.szRecvDate,sizeof(item.szRecvDate),date);
            strcpy_s(item.szCharName,sizeof(item.szCharName),receiver);
        }
    }
    if (op==ItemChest::Box)
    {
        window->m_nItemCount=count;
        CIFMainPopup* popup=g_pCGInterface->GetMainPopup();
        if (popup && popup->GetInventory())
            window->m_wFreeInvSlots=(WORD)popup->GetInventory()->CountEmptySlots();
        window->UpdateGuideBadge();
    }
    else window->m_nLogCount=count;
    window->SyncPaginationControls();
    window->RefreshView();
}

void CIFItemChest::OnTabItemsClicked()
{
    m_nActiveTab = TAB_ITEMS;
    SyncPaginationControls();
    RefreshItemsTab();
    RequestSync();
}

void CIFItemChest::OnTabLogClicked()
{
    m_nActiveTab = TAB_LOG;
    SyncPaginationControls();
    RefreshLogTab();
    RequestLog();
}

void CIFItemChest::OnGetPageChanged(const int* pInfo, const void* /*pArgument*/)
{
    if ( m_bUpdatingControls || !pInfo )
        return;
    int nPage = pInfo[CNIFPageManager::PAGE_INFO_PAGE];
    if ( nPage < 0 ) nPage = 0;
    m_nItemOffset = nPage * ROWS_PER_PAGE;
    int nMax = m_nItemCount - ROWS_PER_PAGE;
    if ( nMax < 0 ) nMax = 0;
    if ( m_nItemOffset > nMax ) m_nItemOffset = nMax;

    m_bUpdatingControls = true;
    if ( m_pGetScroll )
        m_pGetScroll->SetPos(m_nItemOffset);
    m_bUpdatingControls = false;

    RefreshItemsTab();
}

void CIFItemChest::OnLogPageChanged(const int* pInfo, const void* /*pArgument*/)
{
    if ( m_bUpdatingControls || !pInfo )
        return;
    int nPage = pInfo[CNIFPageManager::PAGE_INFO_PAGE];
    if ( nPage < 0 ) nPage = 0;
    m_nLogOffset = nPage * ROWS_PER_PAGE;
    int nMax = m_nLogCount - ROWS_PER_PAGE;
    if ( nMax < 0 ) nMax = 0;
    if ( m_nLogOffset > nMax ) m_nLogOffset = nMax;

    m_bUpdatingControls = true;
    if ( m_pLogScroll )
        m_pLogScroll->SetPos(m_nLogOffset);
    m_bUpdatingControls = false;

    RefreshLogTab();
}

void CIFItemChest::OnScrollChanged(int /*nArg1*/, int /*nArg2*/)
{
    if ( m_bUpdatingControls )
        return;

    if ( m_nActiveTab == TAB_ITEMS && m_pGetScroll )
    {
        m_nItemOffset = m_pGetScroll->GetPos();
        if ( m_nItemOffset < 0 ) m_nItemOffset = 0;
        RefreshItemsTab();
    }
    else if ( m_nActiveTab == TAB_LOG && m_pLogScroll )
    {
        m_nLogOffset = m_pLogScroll->GetPos();
        if ( m_nLogOffset < 0 ) m_nLogOffset = 0;
        RefreshLogTab();
    }
}

void CIFItemChest::OnTakeAllClicked()
{
    if (m_bActionPending || !m_nItemCount) return;
    m_bActionPending=true;
    RefreshItemsTab();
    SendChestRequest(ItemChest::ClaimAll,m_aItems[m_nItemCount-1].dwChestID);
}

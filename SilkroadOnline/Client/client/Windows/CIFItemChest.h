#pragma once

#include <windows.h>
#include "CNIFMainFrame.h"

struct SGWndRuntimeClass;
class CMsgStreamBuffer;
class CIFSlotWithHelp;
class CNIFBarWnd;
class CNIFButton;
class CNIFPageManager;
class CNIFScrollBar;
class CNIFStatic;
class CNIFTabButton;
class CNIFWnd;
class CNIFGetCashItemGetSlot;
class CNIFGetCashItemLogSlot;

// Official iSRO-R Item Storage Box (Item Chest) Window
// Loaded natively from res_ui\nifgetcashitemwnd.2dt (CNIFGetCashItemWnd, root id 206, 626x417).
// Uses authentic 3-slice CNIFBarWnd headers/rows, CNIFStretchWnd com_blacksquare_,
// CNIFTabButton tabs, CNIFVerticalScroll scrollbar, and CNIFPageManager pagination.
//
#include "../../../ItemChestProtocol.h"
class CIFButton;
class CIFItemChest : public CNIFMainFrame
{
public:
    enum
    {
        NIF_ID        = 206,
        ROWS_PER_PAGE = 12,
        MAX_ENTRIES   = 60,

        TAB_ITEMS     = 0,
        TAB_LOG       = 1,

        OPCODE_REQ    = 0x7551,
        OPCODE_ACK    = 0xB551,

        SRC_ITEM_MALL       = 1,
        SRC_ATTENDANCE      = 2,
        SRC_BATTLE_ARENA    = 3,
        SRC_CTF             = 4,
        SRC_GM_GIFT         = 5,
        SRC_FORTRESS        = 6,
        SRC_EVENT           = 7,
    };

    struct SChestItem
    {
        DWORD dwChestID;
        DWORD dwRefItemID;
        WORD  wQuantity;
        BYTE  byOptLevel;
        BYTE  bySourceType;
        char  szRegDate[17];
    };

    struct SChestLogItem
    {
        DWORD dwChestID;
        DWORD dwRefItemID;
        WORD  wQuantity;
        BYTE  byOptLevel;
        BYTE  bySourceType;
        char  szCharName[33];
        char  szRecvDate[17];
    };

public:
    virtual void* GetClassMetadataAddress();
    virtual int   GetClassMetadataValue();
    virtual ~CIFItemChest();
    virtual void* GetSharedDispatchMetadata();
    virtual char  CloseWindow();

public:
    CIFItemChest();

    static CIFItemChest* CreateObject();
    static void DestroyObject(CIFItemChest* pObject);

    void ToggleWindow();
    void RequestSync();
    void RequestLog();
    void RequestTakeOne(DWORD dwChestID);
    static CIFItemChest* Find(bool create=false);
    static void Toggle();
    static void Receive(CMsgStreamBuffer* msg);
    enum { DELIVERY_BAG = 17640, DELIVERY_CHEST = 17641 };
    static void AddMallDelivery(CGWnd* dialog);
    static void SelectMallDelivery(CGWnd* dialog, int id);
    static bool MallDelivery();
    static void ResetMallDelivery();
    static void TrackPurchase(DWORD package);
    static void RefreshBadge();
    void OnDelivery();

    int  GetItemCount() const { return m_nItemCount; }

    // Message-map handlers
    int  OnBindControls(const int* pInfo, const void* pArgument);
    int  OnKeyDown(int nKey, int nArg2, int nArg3);
    void OnTabItemsClicked();
    void OnTabLogClicked();
    void OnTakeAllClicked();
    void OnGetPageChanged(const int* pInfo, const void* pArgument);
    void OnLogPageChanged(const int* pInfo, const void* pArgument);
    void OnScrollChanged(int nArg1, int nArg2);

    static void PopulateMiniSlot(CIFSlotWithHelp* pSlot, DWORD dwRefItemID, WORD wQty, BYTE byOpt);
    static void FormatItemDisplayName(DWORD dwRefItemID, BYTE byOpt, wchar_t* pszOut, size_t cchOut);
    static const wchar_t* GetSourceTypeText(BYTE bySourceType);

private:
    void RefreshView();
    void RefreshItemsTab();
    void RefreshLogTab();
    void SyncPaginationControls();
    void UpdateGuideBadge();

private:
    enum
    {
        CTRL_TAB_ITEMS     = 11,
        CTRL_TAB_LOG       = 12,
        CTRL_PAGE_GET      = 314,
        CTRL_PAGE_LOG      = 315,

        CTRL_GET_SCROLL    = 451,
        CTRL_GET_PAGEMGR   = 204,
        CTRL_LOG_PAGEMGR   = 205,

        CTRL_BTN_TAKE_ALL  = 105,
        CTRL_INV_LBL       = 555,
        CTRL_INV_FRAME     = 558,
        CTRL_INV_VAL       = 108,
        CTRL_BOX_LBL       = 556,
        CTRL_BOX_FRAME     = 107,
        CTRL_BOX_VAL       = 205,
    };

    CNIFTabButton*          m_pTabItems;
    CNIFTabButton*          m_pTabLog;
    CNIFWnd*                m_pGetPage;
    CNIFWnd*                m_pLogPage;

    CNIFScrollBar*          m_pGetScroll;
    CNIFScrollBar*          m_pLogScroll;
    CNIFPageManager*        m_pGetPageMgr;
    CNIFPageManager*        m_pLogPageMgr;

    CNIFStatic*             m_pInvRemainVal;
    CNIFStatic*             m_pBoxRemainVal;
    CNIFButton*             m_pBtnTakeAll;

    CNIFGetCashItemGetSlot* m_apGetSlots[ROWS_PER_PAGE];
    CNIFGetCashItemLogSlot* m_apLogSlots[ROWS_PER_PAGE];

    int                     m_nActiveTab;
    int                     m_nItemOffset;
    int                     m_nLogOffset;
    CIFButton*              m_delivery;
    static bool             m_toChest;
    bool                    m_queued[MAX_ENTRIES];
    bool                    m_bActionPending;
    bool                    m_bUpdatingControls;

    WORD                    m_wFreeInvSlots;
    int                     m_nItemCount;
    int                     m_nLogCount;
    SChestItem              m_aItems[MAX_ENTRIES];
    SChestLogItem           m_aLog[MAX_ENTRIES];
};

extern SGWndRuntimeClass g_CIFItemChestRuntimeClass;

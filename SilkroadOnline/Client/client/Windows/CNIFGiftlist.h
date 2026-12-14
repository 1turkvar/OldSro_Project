#pragma once

#include <windows.h>
#include "CNIFMainFrame.h"
#include "CNIFSlot.h"

struct SGWndRuntimeClass;
class CIFSlotWithHelp;
class CNIFButton;
class CNIFPageManager;
class CNIFStatic;

// Official iSRO-R Attendance Receive Window row slot (loaded natively as "CNIFGiftlistSlot" from res_ui\nifgiftlist.2dt).
// Swaps between interface\event\summer_long_item_box.ddj and interface\event\summer_long_item_select_box.ddj (orange/yellow highlight).
class CNIFGiftlistSlot : public CNIFSlot
{
public:
    virtual void* GetClassMetadataAddress();
    virtual int   GetClassMetadataValue();
    virtual ~CNIFGiftlistSlot();
    virtual void* GetSharedDispatchMetadata();
    virtual int   StubReturnZero30(int nFlags, int x, int y);

public:
    CNIFGiftlistSlot();

    static CNIFGiftlistSlot* CreateObject();
    static void DestroyObject(CNIFGiftlistSlot* pObject);

    int  OnBindControls(const int* pInfo, const void* pArgument);
    void EnsureBound();

    void SetItem(int nDisplayNo, DWORD dwRefItemID, WORD wQty);
    void ClearItem();
    bool SetSelected(bool bSelected);
    bool HasItem() const { return m_bHasItem; }

private:
    enum
    {
        CTRL_ROW_SLOT_HOST = 56,
        CTRL_ROW_NO        = 41,
        CTRL_ROW_NAME      = 42,
        CTRL_ROW_QTY       = 43,
    };

    void PopulateItemSlot(DWORD dwRefItemID, WORD wQty);

    CIFSlotWithHelp* m_pItemSlot;
    CNIFStatic*      m_pNo;
    CNIFStatic*      m_pName;
    CNIFStatic*      m_pQty;
    bool             m_bBound;
    bool             m_bHasItem;
    bool             m_bSelected;
};

extern SGWndRuntimeClass g_CNIFGiftlistSlotRuntimeClass;

// Official iSRO-R Attendance Event Receive Window loaded natively from res_ui\nifgiftlist.2dt (526x378).
// Shown when clicking Receive on a Continuity or Accumulation reward row in CIFRollBook.
// Player clicks an item row to highlight it with the orange-yellow border (summer_long_item_select_box.ddj),
// then clicks Receive to claim that selected reward into the Item Storage Box.
class CNIFGiftlist : public CNIFMainFrame
{
public:
    enum
    {
        NIF_ID          = 171,
        ROWS_PER_PAGE   = 5,
        MAX_GIFT_ITEMS  = 16,
    };

    struct SGiftItem
    {
        DWORD dwRefItemID;
        WORD  wQuantity;
    };

public:
    virtual void* GetClassMetadataAddress();
    virtual int   GetClassMetadataValue();
    virtual ~CNIFGiftlist();
    virtual void* GetSharedDispatchMetadata();
    virtual char  CloseWindow();

public:
    CNIFGiftlist();

    static CNIFGiftlist* CreateObject();
    static void DestroyObject(CNIFGiftlist* pObject);

    void OpenForEvent(BYTE byEventID, const SGiftItem* pItems, int nCount, bool bCanReceive);

    // Message-map handlers
    int  OnBindControls(const int* pInfo, const void* pArgument);
    int  OnKeyDown(int nKey, int nArg2, int nArg3);
    void OnReceiveClicked();
    void OnRowClicked(int nCtrlId);
    void OnPageChanged(const int* pInfo, const void* pArgument);

private:
    void RefreshRows();
    void UpdateReceiveButtonState();

private:
    enum
    {
        CTRL_BTN_RECEIVE   = 10,
        CTRL_PAGE_MGR      = 11,
        CTRL_LIST_PANEL    = 46,
        CTRL_HDR_NO        = 36,
        CTRL_HDR_ITEM      = 37,
        CTRL_HDR_NAME      = 38,
        CTRL_HDR_QTY       = 39,
        CTRL_ROW_FIRST     = 51,  // 51..55
    };

    CNIFButton*       m_pBtnReceive;
    CNIFPageManager*  m_pPageMgr;
    CNIFGiftlistSlot* m_apRowSlots[ROWS_PER_PAGE];

    BYTE              m_byEventID;
    bool              m_bCanReceive;
    int               m_nItemCount;
    int               m_nCurPage;
    int               m_nSelectedIndex;
    SGiftItem         m_aItems[MAX_GIFT_ITEMS];
};

extern SGWndRuntimeClass g_CNIFGiftlistRuntimeClass;

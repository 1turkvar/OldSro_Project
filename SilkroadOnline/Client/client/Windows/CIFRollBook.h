#pragma once

#include <windows.h>
#include "CIFFrame.h"

struct SGWndRuntimeClass;
class CMsgStreamBuffer;
class CIFButton;
class CIFStatic;
class CIFNormalTile;
class CIFSlotWithHelp;
class CIFDragableArea;

// Official iSRO-R Attendance Event Window (pixel-exact layout from res_ui\nifattendanceevent.2dt).
// Protocol:
//   Client -> Server: 0x7550 (1=SYNC [wYear, byMonth], 2=CHECKIN, 3=CLAIM [byEventID])
//   Server -> Client: 0xB550 (1=SYNC, 2=CHECKIN_ACK, 3=CLAIM_ACK)
class CIFRollBook : public CIFFrame
{
public:
    enum
    {
        MAX_CALENDAR_CELLS = 35,   // Official 7 columns x 5 rows
        REWARDS_PER_PANEL  = 5,    // 5 Continuity rows (left) + 5 Accumulation rows (right)
        MAX_REWARDS        = 32,

        TAB_ATTENDANCE     = 0,
        TAB_REWARD         = 1,

        OPCODE_REQ         = 0x7550,
        OPCODE_ACK         = 0xB550,

        REQ_SYNC           = 1,
        REQ_CHECKIN        = 2,
        REQ_CLAIM          = 3,

        ACK_SYNC           = 1,
        ACK_CHECKIN        = 2,
        ACK_CLAIM          = 3,

        RES_OK              = 1,
        RES_ALREADY_CHECKED = 2,
        RES_NOT_ELIGIBLE    = 3,
        RES_ERROR           = 4,

        COUNT_TYPE_CONTINUITY   = 0,
        COUNT_TYPE_ACCUMULATION = 1,
    };

    struct SRewardEntry
    {
        BYTE  byEventID;
        BYTE  byEventDay;
        BYTE  byCountType; // 0 = Continuity days, 1 = Accumulation days
        DWORD dwRefItemID;
        WORD  wQuantity;
    };

public:
    virtual void* GetClassMetadataAddress();
    virtual int   GetClassMetadataValue();
    virtual ~CIFRollBook();
    virtual void* GetSharedDispatchMetadata();
    virtual char  OnCreate(int nParam);
    virtual char  CloseWindow();

public:
    CIFRollBook();

    static CIFRollBook* CreateObject();
    static void DestroyObject(CIFRollBook* pObject);

    void ToggleWindow();
    void RequestSync(WORD wYear = 0, BYTE byMonth = 0);
    void HandlePacket(CMsgStreamBuffer* pMsg);
    void ConfirmClaimFromGiftList(BYTE byEventID, DWORD dwSelectedRefItemID = 0);

    bool HasAlertActive() const;

    // Message-map handlers
    int  OnCloseClicked();
    int  OnTabAttendanceClicked();
    int  OnTabRewardClicked();
    int  OnPrevMonthClicked();
    int  OnNextMonthClicked();
    int  OnCheckInClicked();
    void OnReceiveButtonClicked(int nCtrlId);

private:
    void BuildUI();
    void SwitchTab(int nTab);
    void RefreshAll();
    void RefreshHeader();
    void RefreshCalendarTab();
    void RefreshRewardTab();
    void PopulateItemSlot(CIFSlotWithHelp* pSlot, DWORD dwRefItemID, WORD wQty);
    void UpdateGuideAlert();
    bool IsViewingCurrentMonth() const;

    CIFStatic* CreateLabel(int nId, int x, int y, int w, int h,
                           const wchar_t* pszText, DWORD dwColor,
                           int nHAlign, int nVAlign, bool bBold);
    CIFStatic* CreateIcon(int nId, int x, int y, int w, int h, const char* pszTex);

private:
    // Root backdrop & chrome
    CIFNormalTile*    m_pBgTile;
    CIFDragableArea*  m_pDragArea;
    CIFButton*        m_pBtnClose;
    CIFButton*        m_pBtnTabAttendance;
    CIFButton*        m_pBtnTabReward;
    CIFButton*        m_pBtnPrevMonth;
    CIFButton*        m_pBtnNextMonth;
    CIFStatic*        m_apYearDigit[4];
    CIFStatic*        m_apMonthDigit[2];
    CIFStatic*        m_pMonthName;
    CIFStatic*        m_pMainBox;

    // Tab 0: Attendance calendar (7 x 5)
    CIFStatic*        m_pDayHeaderBg;
    CIFStatic*        m_apWeekdayIcons[7];
    CIFStatic*        m_apCalCellFrame[MAX_CALENDAR_CELLS];
    CIFStatic*        m_apCalDigitTens[MAX_CALENDAR_CELLS];
    CIFStatic*        m_apCalDigitOnes[MAX_CALENDAR_CELLS];
    CIFStatic*        m_apCalStartIcon[MAX_CALENDAR_CELLS];
    CIFStatic*        m_apCalEndIcon[MAX_CALENDAR_CELLS];
    CIFStatic*        m_apCalStamp[MAX_CALENDAR_CELLS];
    CIFButton*        m_pBtnCheckIn;

    // Tab 1: Reward (2 side-by-side panels: Continuity left, Accumulation right)
    CIFStatic*        m_pContPanelBg;
    CIFStatic*        m_pContHeaderLabel;
    CIFStatic*        m_pAccumPanelBg;
    CIFStatic*        m_pAccumHeaderLabel;

    CIFStatic*        m_apContRowBg[REWARDS_PER_PANEL];
    CIFStatic*        m_apContDayLabel[REWARDS_PER_PANEL];
    CIFStatic*        m_apContSlotBack[REWARDS_PER_PANEL];
    CIFSlotWithHelp*  m_apContSlot[REWARDS_PER_PANEL];
    CIFButton*        m_apContBtnRecv[REWARDS_PER_PANEL];
    BYTE              m_abyContEventID[REWARDS_PER_PANEL];

    CIFStatic*        m_apAccumRowBg[REWARDS_PER_PANEL];
    CIFStatic*        m_apAccumDayLabel[REWARDS_PER_PANEL];
    CIFStatic*        m_apAccumSlotBack[REWARDS_PER_PANEL];
    CIFSlotWithHelp*  m_apAccumSlot[REWARDS_PER_PANEL];
    CIFButton*        m_apAccumBtnRecv[REWARDS_PER_PANEL];
    BYTE              m_abyAccumEventID[REWARDS_PER_PANEL];

    // State
    int               m_nActiveTab;
    bool              m_bHasData;
    bool              m_bCheckedToday;
    bool              m_bActionPending;

    WORD              m_wCurYear;
    BYTE              m_byCurMonth;
    BYTE              m_byCurToday;

    WORD              m_wViewYear;
    BYTE              m_byViewMonth;
    BYTE              m_byDaysInMonth;
    BYTE              m_byPrevDaysInMonth;
    BYTE              m_byFirstWeekday;

    DWORD             m_dwMonthMask;
    DWORD             m_dwClaimedMask;
    BYTE              m_byAccumDays;
    BYTE              m_byContinuityDays;
    BYTE              m_byRewardCount;
    SRewardEntry      m_aRewards[MAX_REWARDS];
};

extern SGWndRuntimeClass g_CIFRollBookRuntimeClass;

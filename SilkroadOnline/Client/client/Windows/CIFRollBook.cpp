#include "CIFRollBook.h"
#include "CIFItemChest.h"
#include "CIFRollBookGuide.h"
#include "CNIFGiftlist.h"
#include "CAlramGuideMgrWnd.h"
#include "CGInterface.h"
#include "CIFButton.h"
#include "CIFDragableArea.h"
#include "CIFMessageBox.h"
#include "CIFNormalTile.h"
#include "CIFSlotWithHelp.h"
#include "CIFStatic.h"
#include "CGFontTexture.h"
#include "CGFXMainFrame.h"
#include "CGame.h"
#include "CGlobalDataManager.h"
#include "CSOItem.h"
#include "CTextStringManager.h"
#include "Data/CItemData.h"
#include "SDisplayConfig.h"
#include "SGWndRuntimeClass.h"
#include "MsgStreamBuffer.h"
#include "EngineCommon/MemPoolManager.h"
#include <stdio.h>
#include <string.h>
#include <new>

SGWndRuntimeClass g_CIFRollBookRuntimeClass("CIFRollBook",
                                            CIFRollBook::CreateObject,
                                            CIFRollBook::DestroyObject,
                                            &g_CIFFrameRuntimeClass,
                                            sizeof(CIFRollBook), 0);

namespace
{
    // Exact official iSRO-R nifattendanceevent.2dt root geometry: (50, 66, 597, 422)
    enum
    {
        WND_WIDTH  = 597,
        WND_HEIGHT = 422,

        CTRL_BG_TILE        = 248,
        CTRL_DRAG_AREA      = 10,
        CTRL_BTN_CLOSE      = 20,
        CTRL_BTN_TAB_ATT    = 4,
        CTRL_BTN_TAB_REW    = 5,
        CTRL_BTN_PREV_MON   = 6,
        CTRL_BTN_NEXT_MON   = 7,
        CTRL_YEAR_BASE      = 11,   // 11..14
        CTRL_MON_DIGIT_BASE = 15,   // 15..16
        CTRL_MON_NAME       = 17,
        CTRL_MAIN_BOX       = 249,

        // Attendance tab controls
        CTRL_DAY_HEADER_BG  = 288,
        CTRL_WEEKDAY_BASE   = 66,   // 66..72
        CTRL_BTN_CHECKIN    = 100,
        CTRL_CAL_FRAME_BASE = 200,  // 200..234
        CTRL_CAL_TENS_BASE  = 300,  // 300..334
        CTRL_CAL_ONES_BASE  = 400,  // 400..434
        CTRL_CAL_START_BASE = 500,  // 500..534
        CTRL_CAL_END_BASE   = 600,  // 600..634
        CTRL_CAL_STAMP_BASE = 700,  // 700..734

        // Reward tab controls
        CTRL_CONT_PANEL_BG  = 800,
        CTRL_CONT_HDR_LBL   = 801,
        CTRL_ACCUM_PANEL_BG = 802,
        CTRL_ACCUM_HDR_LBL  = 803,

        CTRL_CONT_ROW_BASE  = 900,  // 900..904
        CTRL_CONT_DAY_BASE  = 910,  // 910..914
        CTRL_CONT_BACK_BASE = 920,  // 920..924
        CTRL_CONT_SLOT_BASE = 930,  // 930..934
        CTRL_CONT_BTN_BASE  = 940,  // 940..944

        CTRL_ACCUM_ROW_BASE  = 950, // 950..954
        CTRL_ACCUM_DAY_BASE  = 960, // 960..964
        CTRL_ACCUM_BACK_BASE = 970, // 970..974
        CTRL_ACCUM_SLOT_BASE = 980, // 980..984
        CTRL_ACCUM_BTN_BASE  = 990, // 990..994
    };

    const DWORD SLOT_KIND_READONLY_ITEM = 15; // SLOT_KIND_MARKET: native tooltip + stack count

    const char* const s_szFramePrefix  = "interface\\frame\\mall_sub_wnd04_";
    const char* const s_szBgTile       = "interface\\ifcommon\\bg_tile\\com_bg_tile_p.ddj";
    const char* const s_szMainBox      = "interface\\event\\summer_main_box.ddj";
    const char* const s_szDayTab       = "interface\\event\\summer_day_tab.ddj";
    const char* const s_szDayFrame     = "interface\\event\\summer_day_frame.ddj";
    const char* const s_szSelectBox    = "interface\\event\\summer_select_box.ddj";
    const char* const s_szStartIcon    = "interface\\event\\summer_start_icon.ddj";
    const char* const s_szEndIcon      = "interface\\event\\summer_end_icon.ddj";
    const char* const s_szStamp        = "interface\\event\\summer_stamp.ddj";
    const char* const s_szCloseBtn     = "interface\\event\\summer_close.ddj";
    const char* const s_szTabOn        = "interface\\event\\summer_tab_on.ddj";
    const char* const s_szTabOff       = "interface\\event\\summer_tab_off.ddj";
    const char* const s_szLeftArrow    = "interface\\event\\summer_month_left_arrow.ddj";
    const char* const s_szRightArrow   = "interface\\event\\summer_month_right_arrow.ddj";
    const char* const s_szLongBtn      = "interface\\event\\summer_long_button.ddj";
    const char* const s_szPresentWnd   = "interface\\event\\summer_present_wnd.ddj";
    const char* const s_szItemTab      = "interface\\event\\summer_item_tab.ddj";
    const char* const s_szReceiveBtn   = "interface\\event\\summer_button.ddj";

    const char* const s_aszWeekdayTex[7] =
    {
        "interface\\event\\summer_sun.ddj",
        "interface\\event\\summer_mon.ddj",
        "interface\\event\\summer_tue.ddj",
        "interface\\event\\summer_wed.ddj",
        "interface\\event\\summer_thu.ddj",
        "interface\\event\\summer_fri.ddj",
        "interface\\event\\summer_sat.ddj"
    };

    const int s_anWeekdayRect[7][4] =
    {
        {  48, 91, 36, 16 }, // SUN (98-50, 157-66)
        { 128, 94, 40, 16 }, // MON (178-50, 160-66)
        { 206, 94, 40, 16 }, // TUE (256-50, 160-66)
        { 283, 92, 40, 16 }, // WED (333-50, 158-66)
        { 368, 94, 40, 16 }, // THU (418-50, 160-66)
        { 449, 92, 40, 16 }, // FRI (499-50, 158-66)
        { 528, 94, 40, 16 }, // SAT (578-50, 160-66)
    };

    const char* const s_aszMonthTex[12] =
    {
        "interface\\event\\summer_jan.ddj",
        "interface\\event\\summer_feb.ddj",
        "interface\\event\\summer_mar.ddj",
        "interface\\event\\summer_apr.ddj",
        "interface\\event\\summer_may.ddj",
        "interface\\event\\summer_jun.ddj",
        "interface\\event\\summer_jul.ddj",
        "interface\\event\\summer_aug.ddj",
        "interface\\event\\summer_sep.ddj",
        "interface\\event\\summer_oct.ddj",
        "interface\\event\\summer_nov.ddj",
        "interface\\event\\summer_dec.ddj"
    };
}

BEGIN_MSGMAP(CIFRollBook, CIFWnd)
    MSGMAP_ENTRY(0x1, 0x0, CTRL_BTN_CLOSE,       CTRL_BTN_CLOSE,       MSGSIG_V,    CIFRollBook::OnCloseClicked)
    MSGMAP_ENTRY(0x1, 0x0, CTRL_BTN_TAB_ATT,     CTRL_BTN_TAB_ATT,     MSGSIG_V,    CIFRollBook::OnTabAttendanceClicked)
    MSGMAP_ENTRY(0x1, 0x0, CTRL_BTN_TAB_REW,     CTRL_BTN_TAB_REW,     MSGSIG_V,    CIFRollBook::OnTabRewardClicked)
    MSGMAP_ENTRY(0x1, 0x0, CTRL_BTN_PREV_MON,    CTRL_BTN_PREV_MON,    MSGSIG_V,    CIFRollBook::OnPrevMonthClicked)
    MSGMAP_ENTRY(0x1, 0x0, CTRL_BTN_NEXT_MON,    CTRL_BTN_NEXT_MON,    MSGSIG_V,    CIFRollBook::OnNextMonthClicked)
    MSGMAP_ENTRY(0x1, 0x0, CTRL_BTN_CHECKIN,     CTRL_BTN_CHECKIN,     MSGSIG_V,    CIFRollBook::OnCheckInClicked)
    MSGMAP_ENTRY(0x1, 0x0, CTRL_CONT_BTN_BASE,   CTRL_CONT_BTN_BASE + 4,  MSGSIG_V_ID, CIFRollBook::OnReceiveButtonClicked)
    MSGMAP_ENTRY(0x1, 0x0, CTRL_ACCUM_BTN_BASE,  CTRL_ACCUM_BTN_BASE + 4, MSGSIG_V_ID, CIFRollBook::OnReceiveButtonClicked)
END_MSGMAP()

CIFRollBook::CIFRollBook()
    : m_pBgTile(NULL)
    , m_pDragArea(NULL)
    , m_pBtnClose(NULL)
    , m_pBtnTabAttendance(NULL)
    , m_pBtnTabReward(NULL)
    , m_pBtnPrevMonth(NULL)
    , m_pBtnNextMonth(NULL)
    , m_pMonthName(NULL)
    , m_pMainBox(NULL)
    , m_pDayHeaderBg(NULL)
    , m_pBtnCheckIn(NULL)
    , m_pContPanelBg(NULL)
    , m_pContHeaderLabel(NULL)
    , m_pAccumPanelBg(NULL)
    , m_pAccumHeaderLabel(NULL)
    , m_nActiveTab(TAB_ATTENDANCE)
    , m_bHasData(false)
    , m_bCheckedToday(false)
    , m_bActionPending(false)
    , m_wCurYear(2026)
    , m_byCurMonth(12)
    , m_byCurToday(1)
    , m_wViewYear(2026)
    , m_byViewMonth(12)
    , m_byDaysInMonth(31)
    , m_byPrevDaysInMonth(30)
    , m_byFirstWeekday(0)
    , m_dwMonthMask(0)
    , m_dwClaimedMask(0)
    , m_byAccumDays(0)
    , m_byContinuityDays(0)
    , m_byRewardCount(0)
{
    memset(m_apYearDigit, 0, sizeof(m_apYearDigit));
    memset(m_apMonthDigit, 0, sizeof(m_apMonthDigit));
    memset(m_apWeekdayIcons, 0, sizeof(m_apWeekdayIcons));
    memset(m_apCalCellFrame, 0, sizeof(m_apCalCellFrame));
    memset(m_apCalDigitTens, 0, sizeof(m_apCalDigitTens));
    memset(m_apCalDigitOnes, 0, sizeof(m_apCalDigitOnes));
    memset(m_apCalStartIcon, 0, sizeof(m_apCalStartIcon));
    memset(m_apCalEndIcon, 0, sizeof(m_apCalEndIcon));
    memset(m_apCalStamp, 0, sizeof(m_apCalStamp));
    memset(m_apContRowBg, 0, sizeof(m_apContRowBg));
    memset(m_apContDayLabel, 0, sizeof(m_apContDayLabel));
    memset(m_apContSlotBack, 0, sizeof(m_apContSlotBack));
    memset(m_apContSlot, 0, sizeof(m_apContSlot));
    memset(m_apContBtnRecv, 0, sizeof(m_apContBtnRecv));
    memset(m_abyContEventID, 0, sizeof(m_abyContEventID));
    memset(m_apAccumRowBg, 0, sizeof(m_apAccumRowBg));
    memset(m_apAccumDayLabel, 0, sizeof(m_apAccumDayLabel));
    memset(m_apAccumSlotBack, 0, sizeof(m_apAccumSlotBack));
    memset(m_apAccumSlot, 0, sizeof(m_apAccumSlot));
    memset(m_apAccumBtnRecv, 0, sizeof(m_apAccumBtnRecv));
    memset(m_abyAccumEventID, 0, sizeof(m_abyAccumEventID));
    memset(m_aRewards, 0, sizeof(m_aRewards));
}

CIFRollBook::~CIFRollBook()
{
}

CIFRollBook* CIFRollBook::CreateObject()
{
    void* pBlock = MemCacheAlloc(sizeof(CIFRollBook));
    if ( !pBlock )
        return NULL;
    return new (pBlock) CIFRollBook();
}

void CIFRollBook::DestroyObject(CIFRollBook* pObject)
{
    if ( pObject )
    {
        pObject->~CIFRollBook();
        MemCacheFree(pObject);
    }
}

void* CIFRollBook::GetClassMetadataAddress()
{
    return &g_CIFRollBookRuntimeClass;
}

int CIFRollBook::GetClassMetadataValue()
{
    return (int)g_CIFRollBookRuntimeClass.pParent;
}

void* CIFRollBook::GetSharedDispatchMetadata()
{
    return &g_CIFRollBookMessageMap;
}

char CIFRollBook::CloseWindow()
{
    if ( g_pCGInterface )
    {
        CNIFGiftlist* pGift = g_pCGInterface->GetGiftListWnd(false);
        if ( pGift && pGift->IsVisible() )
            pGift->CloseWindow();
    }
    SetVisible(0);
    return 1;
}

bool CIFRollBook::IsViewingCurrentMonth() const
{
    return (m_wViewYear == m_wCurYear && m_byViewMonth == m_byCurMonth);
}

bool CIFRollBook::HasAlertActive() const
{
    if ( !m_bHasData )
        return false;
    if ( !m_bCheckedToday )
        return true;
    // Also pulse if any Continuity or Accumulation reward is currently unlocked and unclaimed!
    if ( IsViewingCurrentMonth() )
    {
        for ( int i = 0; i < (int)m_byRewardCount; ++i )
        {
            const SRewardEntry& rw = m_aRewards[i];
            if ( rw.byEventID == 0 || rw.byEventID > 30 )
                continue;
            bool bClaimed = (m_dwClaimedMask & (1u << (rw.byEventID - 1))) != 0;
            if ( bClaimed )
                continue;
            BYTE byProgress = (rw.byCountType == COUNT_TYPE_CONTINUITY) ? m_byContinuityDays : m_byAccumDays;
            if ( byProgress >= rw.byEventDay )
                return true;
        }
    }
    return false;
}

CIFStatic* CIFRollBook::CreateLabel(int nId, int x, int y, int w, int h,
                                    const wchar_t* pszText, DWORD dwColor,
                                    int nHAlign, int nVAlign, bool bBold)
{
    RECT rc = { x, y, w, h };
    CIFStatic* p = static_cast<CIFStatic*>(
        CGWnd::CreateWnd(this, &g_CIFStaticRuntimeClass, &rc, nId, 0));
    if ( !p )
        return NULL;
    p->SetExtentAlias(w, h);
    p->SetFontHandle(g_pMainFrame->GetFontHandle(0));
    p->SetLayoutValue1(nHAlign);
    p->SetLayoutValue2(nVAlign);
    p->m_fontTexture.SetAllColorSlots(dwColor);
    if ( bBold )
        p->m_fontTexture.AddMaskSlot(CGFontTexture::SLOT_ALL, CGFontTexture::STYLE_BOLD);
    p->SetShadow(1);
    if ( pszText )
        p->SetText(pszText);
    return p;
}

CIFStatic* CIFRollBook::CreateIcon(int nId, int x, int y, int w, int h, const char* pszTex)
{
    RECT rc = { x, y, w, h };
    CIFStatic* p = static_cast<CIFStatic*>(
        CGWnd::CreateWnd(this, &g_CIFStaticRuntimeClass, &rc, nId, 0));
    if ( !p )
        return NULL;
    p->SetExtentAlias(w, h);
    if ( pszTex && pszTex[0] )
        p->SetPrimaryTextureName(LString(pszTex), 0, 0);
    return p;
}

char CIFRollBook::OnCreate(int nParam)
{
    CIFFrame::OnCreate(nParam);
    SetExtentAlias(WND_WIDTH, WND_HEIGHT);
    LoadFrameTextures(LString(s_szFramePrefix));

    BuildUI();

    const SDisplayConfig* pCfg = GetCurrentDisplayConfig();
    if ( pCfg )
    {
        int x = (pCfg->nScreenWidth  - WND_WIDTH)  / 2;
        int y = (pCfg->nScreenHeight - WND_HEIGHT) / 2;
        if ( x < 0 ) x = 0;
        if ( y < 0 ) y = 0;
        MoveTo(x, y);
    }

    SwitchTab(TAB_ATTENDANCE);
    SetVisible(0);
    return 1;
}

void CIFRollBook::BuildUI()
{
    // 1. Official inner dark glass tile (exact .2dt id=248: (32, 32, 533, 358))
    {
        RECT rcTile = { 32, 32, 533, 358 };
        m_pBgTile = static_cast<CIFNormalTile*>(
            CGWnd::CreateWnd(this, &g_CIFNormalTileRuntimeClass, &rcTile, CTRL_BG_TILE, 0));
        if ( m_pBgTile )
        {
            m_pBgTile->SetExtentAlias(533, 358);
            m_pBgTile->SetPrimaryTextureName(LString(s_szBgTile), 0, 0);
        }
    }

    // 2. Draggable top band
    {
        RECT rcDrag = { 0, 0, WND_WIDTH - 36, 46 };
        m_pDragArea = static_cast<CIFDragableArea*>(
            CGWnd::CreateWnd(this, &g_CIFDragableAreaRuntimeClass, &rcDrag, CTRL_DRAG_AREA, 0));
        if ( m_pDragArea )
            m_pDragArea->SetExtentAlias(WND_WIDTH - 36, 46);
    }

    // 3. Close [X] button (top-right inside frame)
    {
        RECT rcClose = { WND_WIDTH - 26, 8, 16, 16 };
        m_pBtnClose = static_cast<CIFButton*>(
            CGWnd::CreateWnd(this, &g_CIFButtonRuntimeClass, &rcClose, CTRL_BTN_CLOSE, 0));
        if ( m_pBtnClose )
        {
            m_pBtnClose->SetExtentAlias(16, 16);
            m_pBtnClose->SetPrimaryTextureName(LString(s_szCloseBtn), 0, 0);
        }
    }

    // 4. Official Tabs: Attendance (13, 49, 96, 24) & Reward (114, 49, 96, 24)
    {
        RECT rcTab1 = { 13, 49, 96, 24 };
        m_pBtnTabAttendance = static_cast<CIFButton*>(
            CGWnd::CreateWnd(this, &g_CIFButtonRuntimeClass, &rcTab1, CTRL_BTN_TAB_ATT, 0));
        if ( m_pBtnTabAttendance )
        {
            m_pBtnTabAttendance->SetExtentAlias(96, 24);
            m_pBtnTabAttendance->SetPrimaryTextureName(LString(s_szTabOn), 0, 0);
            m_pBtnTabAttendance->SetFontHandle(g_pMainFrame->GetFontHandle(0));
            m_pBtnTabAttendance->SetLayoutValue1(1);
            m_pBtnTabAttendance->SetLayoutValue2(1);
            m_pBtnTabAttendance->m_fontTexture.SetAllColorSlots(0xFFFFFFFF);
            m_pBtnTabAttendance->m_fontTexture.AddMaskSlot(CGFontTexture::SLOT_ALL, CGFontTexture::STYLE_BOLD);
            m_pBtnTabAttendance->SetShadow(1);
            m_pBtnTabAttendance->SetText(L"Attendance");
        }

        RECT rcTab2 = { 114, 49, 96, 24 };
        m_pBtnTabReward = static_cast<CIFButton*>(
            CGWnd::CreateWnd(this, &g_CIFButtonRuntimeClass, &rcTab2, CTRL_BTN_TAB_REW, 0));
        if ( m_pBtnTabReward )
        {
            m_pBtnTabReward->SetExtentAlias(96, 24);
            m_pBtnTabReward->SetPrimaryTextureName(LString(s_szTabOff), 0, 0);
            m_pBtnTabReward->SetFontHandle(g_pMainFrame->GetFontHandle(0));
            m_pBtnTabReward->SetLayoutValue1(1);
            m_pBtnTabReward->SetLayoutValue2(1);
            m_pBtnTabReward->m_fontTexture.SetAllColorSlots(0xFFD8D8D8);
            m_pBtnTabReward->SetShadow(1);
            m_pBtnTabReward->SetText(L"Reward");
        }
    }

    // 5. Official Header: Left Arrow (348,50), Year Digits (377/391/405/419,47),
    //    Big Yellow Month Digits (444/468,26), Month Name (507,45), Right Arrow (568,50)
    {
        RECT rcPrev = { 348, 50, 16, 12 };
        m_pBtnPrevMonth = static_cast<CIFButton*>(
            CGWnd::CreateWnd(this, &g_CIFButtonRuntimeClass, &rcPrev, CTRL_BTN_PREV_MON, 0));
        if ( m_pBtnPrevMonth )
        {
            m_pBtnPrevMonth->SetExtentAlias(16, 12);
            m_pBtnPrevMonth->SetPrimaryTextureName(LString(s_szLeftArrow), 0, 0);
        }

        RECT rcNext = { 568, 50, 16, 12 };
        m_pBtnNextMonth = static_cast<CIFButton*>(
            CGWnd::CreateWnd(this, &g_CIFButtonRuntimeClass, &rcNext, CTRL_BTN_NEXT_MON, 0));
        if ( m_pBtnNextMonth )
        {
            m_pBtnNextMonth->SetExtentAlias(16, 12);
            m_pBtnNextMonth->SetPrimaryTextureName(LString(s_szRightArrow), 0, 0);
        }

        const int anYearX[4] = { 377, 391, 405, 419 };
        for ( int i = 0; i < 4; ++i )
            m_apYearDigit[i] = CreateIcon(CTRL_YEAR_BASE + i, anYearX[i], 47, 20, 20, "interface\\event\\summer_year_0.ddj");

        m_apMonthDigit[0] = CreateIcon(CTRL_MON_DIGIT_BASE + 0, 444, 26, 36, 44, "interface\\event\\summer_count_1.ddj");
        m_apMonthDigit[1] = CreateIcon(CTRL_MON_DIGIT_BASE + 1, 468, 26, 36, 44, "interface\\event\\summer_count_2.ddj");
        m_pMonthName      = CreateIcon(CTRL_MON_NAME,           507, 45, 56, 24, s_aszMonthTex[11]);
    }

    // 6. Official Main Semi-Transparent Gray Box (13, 71, 580, 304)
    m_pMainBox = CreateIcon(CTRL_MAIN_BOX, 13, 71, 580, 304, s_szMainBox);

    // ==================== TAB 0: ATTENDANCE CALENDAR (7 x 5) ====================
    m_pDayHeaderBg = CreateIcon(CTRL_DAY_HEADER_BG, 23, 87, 560, 28, s_szDayTab);

    for ( int c = 0; c < 7; ++c )
    {
        m_apWeekdayIcons[c] = CreateIcon(CTRL_WEEKDAY_BASE + c,
                                         s_anWeekdayRect[c][0], s_anWeekdayRect[c][1],
                                         s_anWeekdayRect[c][2], s_anWeekdayRect[c][3],
                                         s_aszWeekdayTex[c]);
    }

    for ( int i = 0; i < MAX_CALENDAR_CELLS; ++i )
    {
        int col = i % 7;
        int row = i / 7;
        int cx  = 23 + col * 80;
        int cy  = 123 + row * 48;

        m_apCalCellFrame[i] = CreateIcon(CTRL_CAL_FRAME_BASE + i, cx, cy, 80, 48, s_szDayFrame);
        m_apCalDigitTens[i] = CreateIcon(CTRL_CAL_TENS_BASE + i,  cx + 1,  cy + 1, 24, 20, "interface\\event\\summer_day_1.ddj");
        m_apCalDigitOnes[i] = CreateIcon(CTRL_CAL_ONES_BASE + i,  cx + 12, cy + 1, 24, 20, "interface\\event\\summer_day_0.ddj");

        int nStartX = (col == 0) ? (cx + 2) : (cx - 24);
        m_apCalStartIcon[i] = CreateIcon(CTRL_CAL_START_BASE + i, nStartX, cy + 16, 68, 24, s_szStartIcon);
        m_apCalEndIcon[i]   = CreateIcon(CTRL_CAL_END_BASE + i,   cx - 5,  cy + 23, 68, 24, s_szEndIcon);
        m_apCalStamp[i]     = CreateIcon(CTRL_CAL_STAMP_BASE + i, cx + 34, cy + 3,  44, 44, s_szStamp);

        if ( m_apCalStartIcon[i] ) m_apCalStartIcon[i]->SetVisible(0);
        if ( m_apCalEndIcon[i] )   m_apCalEndIcon[i]->SetVisible(0);
        if ( m_apCalStamp[i] )     m_apCalStamp[i]->SetVisible(0);
    }

    // Centered bottom "Check the attendance" button: (229, 386, 132, 24)
    {
        RECT rcBtn = { 229, 386, 132, 24 };
        m_pBtnCheckIn = static_cast<CIFButton*>(
            CGWnd::CreateWnd(this, &g_CIFButtonRuntimeClass, &rcBtn, CTRL_BTN_CHECKIN, 0));
        if ( m_pBtnCheckIn )
        {
            m_pBtnCheckIn->SetExtentAlias(132, 24);
            m_pBtnCheckIn->SetPrimaryTextureName(LString(s_szLongBtn), 0, 0);
            m_pBtnCheckIn->SetFontHandle(g_pMainFrame->GetFontHandle(0));
            m_pBtnCheckIn->SetLayoutValue1(1);
            m_pBtnCheckIn->SetLayoutValue2(1);
            m_pBtnCheckIn->m_fontTexture.SetAllColorSlots(0xFFFFFFFF);
            m_pBtnCheckIn->SetShadow(1);
            m_pBtnCheckIn->SetText(L"Check the attendance");
        }
    }

    // ==================== TAB 1: REWARD (Continuity + Accumulation) ====================
    // Left panel: (20, 86, 276, 284), header: (46, 94, 228, 15)
    m_pContPanelBg     = CreateIcon(CTRL_CONT_PANEL_BG, 20, 86, 276, 284, s_szPresentWnd);
    m_pContHeaderLabel = CreateLabel(CTRL_CONT_HDR_LBL, 46, 94, 228, 15, L"Continuity days", 0xFFFFFFFF, 1, 1, false);

    // Right panel: (303, 86, 276, 284), header: (328, 94, 228, 15)
    m_pAccumPanelBg     = CreateIcon(CTRL_ACCUM_PANEL_BG, 303, 86, 276, 284, s_szPresentWnd);
    m_pAccumHeaderLabel = CreateLabel(CTRL_ACCUM_HDR_LBL, 328, 94, 228, 15, L"Accumulation days", 0xFFFFFFFF, 1, 1, false);

    for ( int r = 0; r < REWARDS_PER_PANEL; ++r )
    {
        int ry = 116 + r * 50;

        // Left: Continuity row (x = 24)
        m_apContRowBg[r]    = CreateIcon(CTRL_CONT_ROW_BASE + r, 24, ry, 268, 48, s_szItemTab);
        m_apContDayLabel[r] = CreateLabel(CTRL_CONT_DAY_BASE + r, 30, ry + 12, 60, 24, L"", 0xFFFFFFFF, 1, 1, false);

        // Black slot backing (exact visual match for empty rows in official iSRO-R!)
        m_apContSlotBack[r] = CreateIcon(CTRL_CONT_BACK_BASE + r, 127, ry + 6, 32, 32, NULL);
        if ( m_apContSlotBack[r] )
            m_apContSlotBack[r]->SetFrontColor(0xFF000000);

        {
            RECT rcSlot = { 127, ry + 6, 32, 32 };
            m_apContSlot[r] = static_cast<CIFSlotWithHelp*>(
                CGWnd::CreateWnd(this, &g_CIFSlotWithHelpRuntimeClass, &rcSlot, CTRL_CONT_SLOT_BASE + r, 0));
            if ( m_apContSlot[r] )
            {
                m_apContSlot[r]->SetExtentAlias(32, 32);
                m_apContSlot[r]->SetSlotKind(SLOT_KIND_READONLY_ITEM);
            }
        }

        {
            RECT rcBtn = { 198, ry + 11, 88, 24 };
            m_apContBtnRecv[r] = static_cast<CIFButton*>(
                CGWnd::CreateWnd(this, &g_CIFButtonRuntimeClass, &rcBtn, CTRL_CONT_BTN_BASE + r, 0));
            if ( m_apContBtnRecv[r] )
            {
                m_apContBtnRecv[r]->SetExtentAlias(88, 24);
                m_apContBtnRecv[r]->SetPrimaryTextureName(LString(s_szReceiveBtn), 0, 0);
                m_apContBtnRecv[r]->SetFontHandle(g_pMainFrame->GetFontHandle(0));
                m_apContBtnRecv[r]->SetLayoutValue1(1);
                m_apContBtnRecv[r]->SetLayoutValue2(1);
                m_apContBtnRecv[r]->m_fontTexture.SetAllColorSlots(0xFFFFFFFF);
                m_apContBtnRecv[r]->SetShadow(1);
                m_apContBtnRecv[r]->SetText(L"Receive");
            }
        }

        // Right: Accumulation row (x = 307)
        m_apAccumRowBg[r]    = CreateIcon(CTRL_ACCUM_ROW_BASE + r, 307, ry, 268, 48, s_szItemTab);
        m_apAccumDayLabel[r] = CreateLabel(CTRL_ACCUM_DAY_BASE + r, 313, ry + 12, 60, 24, L"", 0xFFFFFFFF, 1, 1, false);

        m_apAccumSlotBack[r] = CreateIcon(CTRL_ACCUM_BACK_BASE + r, 410, ry + 6, 32, 32, NULL);
        if ( m_apAccumSlotBack[r] )
            m_apAccumSlotBack[r]->SetFrontColor(0xFF000000);

        {
            RECT rcSlot = { 410, ry + 6, 32, 32 };
            m_apAccumSlot[r] = static_cast<CIFSlotWithHelp*>(
                CGWnd::CreateWnd(this, &g_CIFSlotWithHelpRuntimeClass, &rcSlot, CTRL_ACCUM_SLOT_BASE + r, 0));
            if ( m_apAccumSlot[r] )
            {
                m_apAccumSlot[r]->SetExtentAlias(32, 32);
                m_apAccumSlot[r]->SetSlotKind(SLOT_KIND_READONLY_ITEM);
            }
        }

        {
            RECT rcBtn = { 481, ry + 11, 88, 24 };
            m_apAccumBtnRecv[r] = static_cast<CIFButton*>(
                CGWnd::CreateWnd(this, &g_CIFButtonRuntimeClass, &rcBtn, CTRL_ACCUM_BTN_BASE + r, 0));
            if ( m_apAccumBtnRecv[r] )
            {
                m_apAccumBtnRecv[r]->SetExtentAlias(88, 24);
                m_apAccumBtnRecv[r]->SetPrimaryTextureName(LString(s_szReceiveBtn), 0, 0);
                m_apAccumBtnRecv[r]->SetFontHandle(g_pMainFrame->GetFontHandle(0));
                m_apAccumBtnRecv[r]->SetLayoutValue1(1);
                m_apAccumBtnRecv[r]->SetLayoutValue2(1);
                m_apAccumBtnRecv[r]->m_fontTexture.SetAllColorSlots(0xFFFFFFFF);
                m_apAccumBtnRecv[r]->SetShadow(1);
                m_apAccumBtnRecv[r]->SetText(L"Receive");
            }
        }
    }
}

void CIFRollBook::SwitchTab(int nTab)
{
    m_nActiveTab = (nTab == TAB_REWARD) ? TAB_REWARD : TAB_ATTENDANCE;
    const unsigned char bAtt = (m_nActiveTab == TAB_ATTENDANCE) ? 1 : 0;
    const unsigned char bRew = (m_nActiveTab == TAB_REWARD) ? 1 : 0;

    if ( m_pBtnTabAttendance )
    {
        m_pBtnTabAttendance->SetPrimaryTextureName(LString(bAtt ? s_szTabOn : s_szTabOff), 0, 0);
        m_pBtnTabAttendance->m_fontTexture.SetAllColorSlots(bAtt ? 0xFFFFFFFF : 0xFFC8C8C8);
    }
    if ( m_pBtnTabReward )
    {
        m_pBtnTabReward->SetPrimaryTextureName(LString(bRew ? s_szTabOn : s_szTabOff), 0, 0);
        m_pBtnTabReward->m_fontTexture.SetAllColorSlots(bRew ? 0xFFFFFFFF : 0xFFC8C8C8);
    }

    // Show/hide Attendance tab
    if ( m_pDayHeaderBg ) m_pDayHeaderBg->SetVisible(bAtt);
    for ( int c = 0; c < 7; ++c )
        if ( m_apWeekdayIcons[c] ) m_apWeekdayIcons[c]->SetVisible(bAtt);
    for ( int i = 0; i < MAX_CALENDAR_CELLS; ++i )
    {
        if ( m_apCalCellFrame[i] ) m_apCalCellFrame[i]->SetVisible(bAtt);
        if ( m_apCalDigitTens[i] ) m_apCalDigitTens[i]->SetVisible(0);
        if ( m_apCalDigitOnes[i] ) m_apCalDigitOnes[i]->SetVisible(0);
        if ( m_apCalStartIcon[i] ) m_apCalStartIcon[i]->SetVisible(0);
        if ( m_apCalEndIcon[i] )   m_apCalEndIcon[i]->SetVisible(0);
        if ( m_apCalStamp[i] )     m_apCalStamp[i]->SetVisible(0);
    }
    if ( m_pBtnCheckIn ) m_pBtnCheckIn->SetVisible(bAtt);

    // Show/hide Reward tab
    if ( m_pContPanelBg )      m_pContPanelBg->SetVisible(bRew);
    if ( m_pContHeaderLabel )  m_pContHeaderLabel->SetVisible(bRew);
    if ( m_pAccumPanelBg )     m_pAccumPanelBg->SetVisible(bRew);
    if ( m_pAccumHeaderLabel ) m_pAccumHeaderLabel->SetVisible(bRew);
    for ( int r = 0; r < REWARDS_PER_PANEL; ++r )
    {
        if ( m_apContRowBg[r] )    m_apContRowBg[r]->SetVisible(bRew);
        if ( m_apContDayLabel[r] ) m_apContDayLabel[r]->SetVisible(bRew);
        if ( m_apContSlotBack[r] ) m_apContSlotBack[r]->SetVisible(bRew);
        if ( m_apContSlot[r] )     m_apContSlot[r]->SetVisible(bRew);
        if ( m_apContBtnRecv[r] )  m_apContBtnRecv[r]->SetVisible(bRew);

        if ( m_apAccumRowBg[r] )    m_apAccumRowBg[r]->SetVisible(bRew);
        if ( m_apAccumDayLabel[r] ) m_apAccumDayLabel[r]->SetVisible(bRew);
        if ( m_apAccumSlotBack[r] ) m_apAccumSlotBack[r]->SetVisible(bRew);
        if ( m_apAccumSlot[r] )     m_apAccumSlot[r]->SetVisible(bRew);
        if ( m_apAccumBtnRecv[r] )  m_apAccumBtnRecv[r]->SetVisible(bRew);
    }

    if ( m_bHasData )
        RefreshAll();
}

void CIFRollBook::PopulateItemSlot(CIFSlotWithHelp* pSlot, DWORD dwRefItemID, WORD wQty)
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
    preview.GetRefObjData();

    pSlot->SetSlotObjectFromValue(&preview);
    pSlot->m_bSlotEnabled = 1;
    pSlot->SetPrimaryTextureName(pRec->strAssocFileIcon, 0, 0);
    pSlot->AddStyle(0x80);
    pSlot->SetSlotKind(SLOT_KIND_READONLY_ITEM);
    pSlot->SetVisible(1);
}

void CIFRollBook::UpdateGuideAlert()
{
    if ( !g_pCGInterface )
        return;
    CAlramGuideMgrWnd* pGuideMgr =
        static_cast<CAlramGuideMgrWnd*>(g_pCGInterface->GetAlarmGuideManager());
    if ( !pGuideMgr )
        return;
    CIFWnd* pGuide = pGuideMgr->GetOrCreateGuideWindow(CAlramGuideMgrWnd::GUIDE_ROLLBOOK);
    if ( pGuide )
        static_cast<CIFRollBookGuide*>(pGuide)->SetAlertActive(HasAlertActive());
}

void CIFRollBook::RefreshAll()
{
    RefreshHeader();
    if ( m_nActiveTab == TAB_ATTENDANCE )
        RefreshCalendarTab();
    else
        RefreshRewardTab();
}

void CIFRollBook::RefreshHeader()
{
    char szTex[64];
    int nYear = (int)m_wViewYear;
    int aDigits[4] = { (nYear / 1000) % 10, (nYear / 100) % 10, (nYear / 10) % 10, nYear % 10 };
    for ( int i = 0; i < 4; ++i )
    {
        if ( m_apYearDigit[i] )
        {
            sprintf_s(szTex, sizeof(szTex), "interface\\event\\summer_year_%d.ddj", aDigits[i]);
            m_apYearDigit[i]->SetPrimaryTextureName(LString(szTex), 0, 0);
            m_apYearDigit[i]->SetVisible(1);
        }
    }

    POINT ptWnd;
    GetPosition(&ptWnd);

    int nMon = (m_byViewMonth >= 1 && m_byViewMonth <= 12) ? (int)m_byViewMonth : 1;
    if ( nMon >= 10 )
    {
        if ( m_apMonthDigit[0] )
        {
            sprintf_s(szTex, sizeof(szTex), "interface\\event\\summer_count_%d.ddj", nMon / 10);
            m_apMonthDigit[0]->MoveTo(ptWnd.x + 444, ptWnd.y + 26);
            m_apMonthDigit[0]->SetPrimaryTextureName(LString(szTex), 0, 0);
            m_apMonthDigit[0]->SetVisible(1);
        }
        if ( m_apMonthDigit[1] )
        {
            sprintf_s(szTex, sizeof(szTex), "interface\\event\\summer_count_%d.ddj", nMon % 10);
            m_apMonthDigit[1]->MoveTo(ptWnd.x + 468, ptWnd.y + 26);
            m_apMonthDigit[1]->SetPrimaryTextureName(LString(szTex), 0, 0);
            m_apMonthDigit[1]->SetVisible(1);
        }
    }
    else
    {
        if ( m_apMonthDigit[0] )
            m_apMonthDigit[0]->SetVisible(0);
        if ( m_apMonthDigit[1] )
        {
            sprintf_s(szTex, sizeof(szTex), "interface\\event\\summer_count_%d.ddj", nMon);
            m_apMonthDigit[1]->MoveTo(ptWnd.x + 458, ptWnd.y + 26);
            m_apMonthDigit[1]->SetPrimaryTextureName(LString(szTex), 0, 0);
            m_apMonthDigit[1]->SetVisible(1);
        }
    }

    if ( m_pMonthName )
    {
        m_pMonthName->SetPrimaryTextureName(LString(s_aszMonthTex[nMon - 1]), 0, 0);
        m_pMonthName->SetVisible(1);
    }

    // Arrows: allow browsing backwards up to Jan 2024 and forwards up to current month
    bool bCanNext = (m_wViewYear < m_wCurYear) || (m_wViewYear == m_wCurYear && m_byViewMonth < m_byCurMonth);
    bool bCanPrev = (m_wViewYear > 2024) || (m_wViewYear == 2024 && m_byViewMonth > 1);
    if ( m_pBtnPrevMonth ) m_pBtnPrevMonth->SetVisible(bCanPrev ? 1 : 0);
    if ( m_pBtnNextMonth ) m_pBtnNextMonth->SetVisible(bCanNext ? 1 : 0);
}

void CIFRollBook::RefreshCalendarTab()
{
    const bool bCurMon = IsViewingCurrentMonth();

    // If a 31-day month starts on Fri/Sat (first + days > 35), shift 1 week only when today > 28
    // so today is always visible in the 35-cell official grid.
    int nStartOffset = (int)m_byFirstWeekday;
    if ( nStartOffset + (int)m_byDaysInMonth > MAX_CALENDAR_CELLS && bCurMon && (int)m_byCurToday + nStartOffset > MAX_CALENDAR_CELLS )
        nStartOffset -= 7;

    char szTex[64];
    for ( int i = 0; i < MAX_CALENDAR_CELLS; ++i )
    {
        int col  = i % 7;
        int nDay = i - nStartOffset + 1;
        bool bInMonth = (nDay >= 1 && nDay <= (int)m_byDaysInMonth);
        int nDispDay = nDay;
        if ( nDay < 1 )
            nDispDay = (int)m_byPrevDaysInMonth + nDay;
        else if ( nDay > (int)m_byDaysInMonth )
            nDispDay = nDay - (int)m_byDaysInMonth;

        bool bToday    = bInMonth && bCurMon && (nDay == (int)m_byCurToday);
        bool bAttended = bInMonth && ((m_dwMonthMask & (1u << (nDay - 1))) != 0);

        if ( m_apCalCellFrame[i] )
        {
            m_apCalCellFrame[i]->SetVisible(1);
            m_apCalCellFrame[i]->SetPrimaryTextureName(LString(bToday ? s_szSelectBox : s_szDayFrame), 0, 0);
            m_apCalCellFrame[i]->SetAlpha(bInMonth ? 255 : 210);
        }

        const char* pszDigitPrefix = (col == 0) ? "interface\\event\\summer_holiday_" : "interface\\event\\summer_day_";
        unsigned char byDigitAlpha = bInMonth ? 255 : 140;

        if ( nDispDay >= 10 )
        {
            if ( m_apCalDigitTens[i] )
            {
                sprintf_s(szTex, sizeof(szTex), "%s%d.ddj", pszDigitPrefix, nDispDay / 10);
                m_apCalDigitTens[i]->SetPrimaryTextureName(LString(szTex), 0, 0);
                m_apCalDigitTens[i]->SetAlpha(byDigitAlpha);
                m_apCalDigitTens[i]->SetVisible(1);
            }
            if ( m_apCalDigitOnes[i] )
            {
                sprintf_s(szTex, sizeof(szTex), "%s%d.ddj", pszDigitPrefix, nDispDay % 10);
                m_apCalDigitOnes[i]->SetPrimaryTextureName(LString(szTex), 0, 0);
                m_apCalDigitOnes[i]->SetAlpha(byDigitAlpha);
                m_apCalDigitOnes[i]->SetVisible(1);
            }
        }
        else
        {
            if ( m_apCalDigitTens[i] )
            {
                sprintf_s(szTex, sizeof(szTex), "%s%d.ddj", pszDigitPrefix, nDispDay);
                m_apCalDigitTens[i]->SetPrimaryTextureName(LString(szTex), 0, 0);
                m_apCalDigitTens[i]->SetAlpha(byDigitAlpha);
                m_apCalDigitTens[i]->SetVisible(1);
            }
            if ( m_apCalDigitOnes[i] )
                m_apCalDigitOnes[i]->SetVisible(0);
        }

        if ( m_apCalStartIcon[i] )
            m_apCalStartIcon[i]->SetVisible((bInMonth && nDay == 1) ? 1 : 0);

        if ( m_apCalEndIcon[i] )
            m_apCalEndIcon[i]->SetVisible((bInMonth && nDay == (int)m_byDaysInMonth) ? 1 : 0);

        if ( m_apCalStamp[i] )
            m_apCalStamp[i]->SetVisible(bAttended ? 1 : 0);
    }

    if ( m_pBtnCheckIn )
    {
        bool bCanCheck = bCurMon && !m_bCheckedToday && !m_bActionPending;
        m_pBtnCheckIn->SetVisible(1);
        m_pBtnCheckIn->SetEnabled(bCanCheck);
        m_pBtnCheckIn->SetText(m_bCheckedToday ? L"Attended" : L"Check the attendance");
    }
}

void CIFRollBook::RefreshRewardTab()
{
    const bool bCurMon = IsViewingCurrentMonth();

    // Update headers with subtle live count (keeps official title clean)
    if ( m_pContHeaderLabel )
        m_pContHeaderLabel->SetTextFormatted(L"Continuity days (%u)", (unsigned int)m_byContinuityDays);
    if ( m_pAccumHeaderLabel )
        m_pAccumHeaderLabel->SetTextFormatted(L"Accumulation days (%u)", (unsigned int)m_byAccumDays);

    // Split unique EventIDs into Continuity (type 0) and Accumulation (type 1)
    // (multiple items sharing the same EventID are grouped into one milestone row and shown together in CNIFGiftlist!)
    const SRewardEntry* apCont[REWARDS_PER_PANEL]  = { NULL, NULL, NULL, NULL, NULL };
    const SRewardEntry* apAccum[REWARDS_PER_PANEL] = { NULL, NULL, NULL, NULL, NULL };
    int nCont = 0, nAccum = 0;

    for ( int i = 0; i < (int)m_byRewardCount; ++i )
    {
        if ( m_aRewards[i].byCountType == COUNT_TYPE_CONTINUITY )
        {
            bool bDup = false;
            for ( int k = 0; k < nCont; ++k )
                if ( apCont[k]->byEventID == m_aRewards[i].byEventID ) { bDup = true; break; }
            if ( !bDup && nCont < REWARDS_PER_PANEL )
                apCont[nCont++] = &m_aRewards[i];
        }
        else
        {
            bool bDup = false;
            for ( int k = 0; k < nAccum; ++k )
                if ( apAccum[k]->byEventID == m_aRewards[i].byEventID ) { bDup = true; break; }
            if ( !bDup && nAccum < REWARDS_PER_PANEL )
                apAccum[nAccum++] = &m_aRewards[i];
        }
    }

    for ( int r = 0; r < REWARDS_PER_PANEL; ++r )
    {
        // Left panel: Continuity row
        const SRewardEntry* pC = apCont[r];
        if ( pC )
        {
            m_abyContEventID[r] = pC->byEventID;
            bool bClaimed  = (pC->byEventID >= 1 && pC->byEventID <= 30) &&
                             ((m_dwClaimedMask & (1u << (pC->byEventID - 1))) != 0);
            bool bEligible = bCurMon && !bClaimed && (m_byContinuityDays >= pC->byEventDay);

            if ( m_apContDayLabel[r] )
            {
                m_apContDayLabel[r]->SetVisible(1);
                m_apContDayLabel[r]->SetTextFormatted(L"%uDay", (unsigned int)pC->byEventDay);
            }
            PopulateItemSlot(m_apContSlot[r], pC->dwRefItemID, pC->wQuantity);
            if ( m_apContBtnRecv[r] )
            {
                m_apContBtnRecv[r]->SetVisible(1);
                m_apContBtnRecv[r]->SetEnabled(bEligible && !m_bActionPending);
                m_apContBtnRecv[r]->SetText(bClaimed ? L"Received" : L"Receive");
            }
        }
        else
        {
            m_abyContEventID[r] = 0;
            if ( m_apContDayLabel[r] ) m_apContDayLabel[r]->SetText(L"");
            PopulateItemSlot(m_apContSlot[r], 0, 0);
            if ( m_apContBtnRecv[r] )  m_apContBtnRecv[r]->SetVisible(0);
        }

        // Right panel: Accumulation row
        const SRewardEntry* pA = apAccum[r];
        if ( pA )
        {
            m_abyAccumEventID[r] = pA->byEventID;
            bool bClaimed  = (pA->byEventID >= 1 && pA->byEventID <= 30) &&
                             ((m_dwClaimedMask & (1u << (pA->byEventID - 1))) != 0);
            bool bEligible = bCurMon && !bClaimed && (m_byAccumDays >= pA->byEventDay);

            if ( m_apAccumDayLabel[r] )
            {
                m_apAccumDayLabel[r]->SetVisible(1);
                m_apAccumDayLabel[r]->SetTextFormatted(L"%uDay", (unsigned int)pA->byEventDay);
            }
            PopulateItemSlot(m_apAccumSlot[r], pA->dwRefItemID, pA->wQuantity);
            if ( m_apAccumBtnRecv[r] )
            {
                m_apAccumBtnRecv[r]->SetVisible(1);
                m_apAccumBtnRecv[r]->SetEnabled(bEligible && !m_bActionPending);
                m_apAccumBtnRecv[r]->SetText(bClaimed ? L"Received" : L"Receive");
            }
        }
        else
        {
            m_abyAccumEventID[r] = 0;
            if ( m_apAccumDayLabel[r] ) m_apAccumDayLabel[r]->SetText(L"");
            PopulateItemSlot(m_apAccumSlot[r], 0, 0);
            if ( m_apAccumBtnRecv[r] )  m_apAccumBtnRecv[r]->SetVisible(0);
        }
    }
}

void CIFRollBook::ToggleWindow()
{
    if ( IsVisible() )
    {
        SetVisible(0);
        return;
    }

    SetVisible(1);
    RequestTailReorder();
    RequestSync(0, 0);
}

void CIFRollBook::RequestSync(WORD wYear, BYTE byMonth)
{
    CMsgStreamBuffer msg(OPCODE_REQ);
    msg.BeginWrite();
    BYTE byAct = REQ_SYNC;
    msg.WriteBytes(&byAct, 1);
    if ( wYear >= 2020 && byMonth >= 1 && byMonth <= 12 )
    {
        msg.WriteBytes(&wYear, 2);
        msg.WriteBytes(&byMonth, 1);
    }
    msg.BeginRead();
    SendNetMessage(&msg);
}

void CIFRollBook::HandlePacket(CMsgStreamBuffer* pMsg)
{
    if ( !pMsg )
        return;

    BYTE byType = 0;
    pMsg->ReadBytes(&byType, 1);

    const int remaining=pMsg->m_nWritten-pMsg->m_nRead;
    if ((byType==ACK_SYNC && remaining<22) || (byType==ACK_CHECKIN && remaining!=7) ||
        (byType==ACK_CLAIM && remaining!=12) || byType<1 || byType>3)
    {
        pMsg->SkipRemaining();
        m_bActionPending=false;
        if (g_pCGInterface)
            g_pCGInterface->ShowSystemMessageByType(1,L"Attendance: request failed. Check Item Chest capacity.");
        RefreshAll();
        return;
    }
    if ( byType == ACK_SYNC )
    {
        BYTE byChecked = 0;
        BYTE byCount   = 0;

        pMsg->ReadBytes(&m_wCurYear, 2);
        pMsg->ReadBytes(&m_byCurMonth, 1);
        pMsg->ReadBytes(&m_byCurToday, 1);
        pMsg->ReadBytes(&m_wViewYear, 2);
        pMsg->ReadBytes(&m_byViewMonth, 1);
        pMsg->ReadBytes(&m_byDaysInMonth, 1);
        pMsg->ReadBytes(&m_byPrevDaysInMonth, 1);
        pMsg->ReadBytes(&m_byFirstWeekday, 1);
        pMsg->ReadBytes(&m_dwMonthMask, 4);
        pMsg->ReadBytes(&m_dwClaimedMask, 4);
        pMsg->ReadBytes(&m_byAccumDays, 1);
        pMsg->ReadBytes(&m_byContinuityDays, 1);
        pMsg->ReadBytes(&byChecked, 1);
        pMsg->ReadBytes(&byCount, 1);

        if ( IsViewingCurrentMonth() )
            m_bCheckedToday = (byChecked != 0);

        if (byCount>MAX_REWARDS || remaining!=22+9*byCount || m_byFirstWeekday>6 ||
            m_byDaysInMonth<28 || m_byDaysInMonth>31 || !m_byViewMonth || m_byViewMonth>12)
        {
            pMsg->SkipRemaining();
            m_bActionPending=false;
            return;
        }
        m_byRewardCount = byCount;

        for ( BYTE i = 0; i < byCount; ++i )
        {
            pMsg->ReadBytes(&m_aRewards[i].byEventID, 1);
            pMsg->ReadBytes(&m_aRewards[i].byEventDay, 1);
            pMsg->ReadBytes(&m_aRewards[i].byCountType, 1);
            pMsg->ReadBytes(&m_aRewards[i].dwRefItemID, 4);
            pMsg->ReadBytes(&m_aRewards[i].wQuantity, 2);
            if (!m_aRewards[i].byEventID || m_aRewards[i].byEventID>10)
            {
                pMsg->SkipRemaining();
                m_byRewardCount=0;
                m_bActionPending=false;
                return;
            }
        }

        m_bHasData       = true;
        m_bActionPending = false;
        RefreshAll();
        UpdateGuideAlert();
    }
    else if ( byType == ACK_CHECKIN )
    {
        BYTE  byResult = 0;
        DWORD dwMask   = 0;
        BYTE  byAccum  = 0;
        BYTE  byStreak = 0;

        pMsg->ReadBytes(&byResult, 1);
        pMsg->ReadBytes(&dwMask, 4);
        pMsg->ReadBytes(&byAccum, 1);
        pMsg->ReadBytes(&byStreak, 1);

        m_bActionPending = false;

        if ( byResult == RES_OK || byResult == RES_ALREADY_CHECKED )
        {
            m_dwMonthMask      = dwMask;
            m_byAccumDays      = byAccum;
            m_byContinuityDays = byStreak;
            m_bCheckedToday    = true;

            if ( byResult == RES_OK && g_pCGInterface )
            {
                const LWString* pTxt = g_TextStringManager.GetText(L"UIIT_STT_ATTENDANCE_EVENT_ATTENDANCE_SUCCESS");
                LWString wstrMsg = (pTxt && !pTxt->empty()) ? *pTxt : LWString(L"Attended. Cheer up your day !!");
                CIFMessageBox* pBox = g_pCGInterface->CreateSimpleMsgBox(
                    NULL, wstrMsg, L"UIIT_STT_CONFIRM_BOX",
                    CIFMessageBox::LISTBUTTONS_CONFIRM, NULL);
                if ( pBox )
                    pBox->ApplyEventTheme();
                g_pCGInterface->ShowSystemMessageByType(0, L"[Attendance Event] Attended. Cheer up your day !!");
            }
        }

        RefreshAll();
        UpdateGuideAlert();
    }
    else if ( byType == ACK_CLAIM )
    {
        BYTE  byResult  = 0;
        BYTE  byEventID = 0;
        DWORD dwClaimed = 0;
        DWORD dwRefID   = 0;
        WORD  wQty      = 0;

        pMsg->ReadBytes(&byResult, 1);
        pMsg->ReadBytes(&byEventID, 1);
        pMsg->ReadBytes(&dwClaimed, 4);
        pMsg->ReadBytes(&dwRefID, 4);
        pMsg->ReadBytes(&wQty, 2);

        m_bActionPending = false;
        m_dwClaimedMask  = dwClaimed;

        if ( g_pCGInterface )
        {
            if ( byResult == RES_OK )
            {
                CIFItemChest::RefreshBadge();
                CNIFGiftlist* pGift = g_pCGInterface->GetGiftListWnd(false);
                if ( pGift && pGift->IsVisible() )
                    pGift->CloseWindow();

                const wchar_t* pszItemName = L"Reward";
                SItemRecord* pRec = dwRefID ? g_GlobalDataManager.GetItemData(dwRefID) : NULL;
                if ( pRec )
                {
                    const LWString* pName = g_TextStringManager.GetText(pRec->strNameStrID);
                    if ( pName && !pName->empty() )
                        pszItemName = pName->c_str();
                }
                wchar_t wszMsg[256];
                swprintf(wszMsg, 256,
                         L"[Attendance Event] %s x%u has been delivered to your Item Storage Box!",
                         pszItemName, (unsigned int)(wQty > 0 ? wQty : 1));
                g_pCGInterface->ShowSystemMessageByType(0, wszMsg);
            }
            else if ( byResult == RES_ALREADY_CHECKED )
            {
                g_pCGInterface->ShowSystemMessageByType(0, L"[Attendance Event] You have already received this reward.");
            }
            else if ( byResult == RES_NOT_ELIGIBLE )
            {
                g_pCGInterface->ShowSystemMessageByType(0, L"[Attendance Event] Attendance requirement not yet reached.");
            }
        }

        RefreshAll();
        UpdateGuideAlert();
    }
}

int CIFRollBook::OnCloseClicked()
{
    CloseWindow();
    return 1;
}

int CIFRollBook::OnTabAttendanceClicked()
{
    SwitchTab(TAB_ATTENDANCE);
    return 1;
}

int CIFRollBook::OnTabRewardClicked()
{
    SwitchTab(TAB_REWARD);
    return 1;
}

int CIFRollBook::OnPrevMonthClicked()
{
    if ( m_bActionPending )
        return 1;
    WORD wY = m_wViewYear;
    BYTE byM = m_byViewMonth;
    if ( byM <= 1 ) { byM = 12; --wY; }
    else            { --byM; }
    if ( wY < 2024 )
        return 1;
    RequestSync(wY, byM);
    return 1;
}

int CIFRollBook::OnNextMonthClicked()
{
    if ( m_bActionPending )
        return 1;
    WORD wY = m_wViewYear;
    BYTE byM = m_byViewMonth;
    if ( byM >= 12 ) { byM = 1; ++wY; }
    else             { ++byM; }
    if ( wY > m_wCurYear || (wY == m_wCurYear && byM > m_byCurMonth) )
        return 1;
    RequestSync(wY, byM);
    return 1;
}

int CIFRollBook::OnCheckInClicked()
{
    if ( !IsViewingCurrentMonth() || m_bCheckedToday || m_bActionPending )
        return 1;

    m_bActionPending = true;
    if ( m_pBtnCheckIn )
        m_pBtnCheckIn->SetEnabled(false);

    CMsgStreamBuffer msg(OPCODE_REQ);
    msg.BeginWrite();
    BYTE byAct = REQ_CHECKIN;
    msg.WriteBytes(&byAct, 1);
    msg.BeginRead();
    SendNetMessage(&msg);
    return 1;
}

void CIFRollBook::OnReceiveButtonClicked(int nCtrlId)
{
    if ( !IsViewingCurrentMonth() || m_bActionPending )
        return;

    BYTE byEventID = 0;
    if ( nCtrlId >= CTRL_CONT_BTN_BASE && nCtrlId < CTRL_CONT_BTN_BASE + REWARDS_PER_PANEL )
        byEventID = m_abyContEventID[nCtrlId - CTRL_CONT_BTN_BASE];
    else if ( nCtrlId >= CTRL_ACCUM_BTN_BASE && nCtrlId < CTRL_ACCUM_BTN_BASE + REWARDS_PER_PANEL )
        byEventID = m_abyAccumEventID[nCtrlId - CTRL_ACCUM_BTN_BASE];

    if ( byEventID == 0 || !g_pCGInterface )
        return;

    // Collect all items configured for this milestone EventID and open the official Receive Window (CNIFGiftlist)!
    CNIFGiftlist::SGiftItem aItems[CNIFGiftlist::MAX_GIFT_ITEMS];
    int nCount = 0;
    bool bEligible = false;
    for ( int i = 0; i < (int)m_byRewardCount; ++i )
    {
        if ( m_aRewards[i].byEventID != byEventID )
            continue;
        if ( nCount < CNIFGiftlist::MAX_GIFT_ITEMS )
        {
            aItems[nCount].dwRefItemID = m_aRewards[i].dwRefItemID;
            aItems[nCount].wQuantity   = m_aRewards[i].wQuantity;
            ++nCount;
        }
        bool bClaimed = (byEventID >= 1 && byEventID <= 30) &&
                        ((m_dwClaimedMask & (1u << (byEventID - 1))) != 0);
        BYTE byProgress = (m_aRewards[i].byCountType == COUNT_TYPE_CONTINUITY)
                              ? m_byContinuityDays : m_byAccumDays;
        if ( !bClaimed && byProgress >= m_aRewards[i].byEventDay )
            bEligible = true;
    }

    if ( nCount == 0 )
        return;

    CNIFGiftlist* pGift = g_pCGInterface->GetGiftListWnd(true);
    if ( pGift )
    {
        pGift->OpenForEvent(byEventID, aItems, nCount, bEligible && !m_bActionPending);
    }
    else
    {
        ConfirmClaimFromGiftList(byEventID, aItems[0].dwRefItemID);
    }
}

void CIFRollBook::ConfirmClaimFromGiftList(BYTE byEventID, DWORD dwSelectedRefItemID)
{
    if ( !IsViewingCurrentMonth() || m_bActionPending || byEventID == 0 )
        return;

    m_bActionPending = true;
    RefreshRewardTab();

    CMsgStreamBuffer msg(OPCODE_REQ);
    msg.BeginWrite();
    BYTE byAct = REQ_CLAIM;
    msg.WriteBytes(&byAct, 1);
    msg.WriteBytes(&byEventID, 1);
    msg.WriteBytes(&dwSelectedRefItemID, 4);
    msg.BeginRead();
    SendNetMessage(&msg);
}

#include "CIFExtQuickSlotOption.h"
#include "CIFExtQuickSlot.h"
#include "CIFExtQuickSlotSecond.h"
#include "CUIWindowSwitch.h"
#include "CIFCheckBox.h"
#include "CIFStatic.h"
#include "CGInterface.h"                        // g_pCGInterface (the quick-slot bar)
#include "SGWndRuntimeClass.h"
#include "EngineCommon/MemPoolManager.h"        // MemCacheAlloc / MemCacheFree
#include <new>                                  // placement new

// --- runtime-class record ---
// 0x00EE9A48 (registered at 0xD6BA20): "CIFExtQuickSlotOption", sizeof 0x7BC, base CIFMainFrame.
SGWndRuntimeClass g_CIFExtQuickSlotOptionRuntimeClass("CIFExtQuickSlotOption", CIFExtQuickSlotOption::CreateObject,
                                                      CIFExtQuickSlotOption::DestroyObject,
                                                      &g_CIFMainFrameRuntimeClass,
                                                      sizeof(CIFExtQuickSlotOption), 0);

// 0x00DA0648: the CIFExtQuickSlotOption message map (the confirm button -> ApplyAndClose,
// ApplyOptionChecks; registered by the dynamic initializer 0xD6BA40).
BEGIN_MSGMAP(CIFExtQuickSlotOption, CIFMainFrame)
    MSGMAP_NULL_ENTRY(0x1, 0x0, 25, 25, MSGSIG_V)
    MSGMAP_NULL_ENTRY(0x1, 0x0, 26, 26, MSGSIG_V)
    MSGMAP_NULL_ENTRY(0x1, 0x0, 27, 27, MSGSIG_V)
    MSGMAP_NULL_ENTRY(0x1, 0x0, 28, 28, MSGSIG_V)
    MSGMAP_NULL_ENTRY(0x1, 0x0, 38, 38, MSGSIG_V)
    MSGMAP_ENTRY(0x1, 0x0, 35, 35, MSGSIG_V, CIFExtQuickSlotOption::ApplyAndClose)               // 0x65F9B0
    MSGMAP_ENTRY(0x1, 0x0, 36, 36, MSGSIG_V, CIFExtQuickSlotOption::ApplyOptionChecks)           // 0x65F870
END_MSGMAP()

namespace
{
    const char* const s_szLayout = "resinfo\\ifextquickslotoption.txt";

    const int CONTROL_TRANSPARENT   = 25;   // check boxes
    const int CONTROL_SLOTS_LOCKED  = 26;
    const int CONTROL_WINDOW_LOCKED = 27;
    const int CONTROL_TWO_ROWS      = 28;
    const int CONTROL_CONFIRM_BTN   = 35;
    const int CONTROL_APPLY_BTN     = 36;
    const int CONTROL_SECOND_LABEL  = 37;
    const int CONTROL_SECOND_BAR    = 38;

    CIFWnd* FindOptionControl(CIFExtQuickSlotOption* pSelf, CInterfaceResource& res, int nId)
    {
        if ( CIFWnd* p = res.FindValueByKey(nId, false) )
            return p;
        return static_cast<CIFWnd*>(pSelf->GetChildById(nId));
    }
}

// 0x65F790
CIFExtQuickSlotOption::CIFExtQuickSlotOption()   // : CIFMainFrame() (0x816F20)
{
}

// 0x65F7C0 (scalar deleting 0x65F990)
CIFExtQuickSlotOption::~CIFExtQuickSlotOption()
{
    // ~CIFMainFrame (0x816F60) - implicit.
}

// 0x65F920
CIFExtQuickSlotOption* CIFExtQuickSlotOption::CreateObject()
{
    void* pBlock = MemCacheAlloc(sizeof(CIFExtQuickSlotOption));
    if ( !pBlock )
        return NULL;
    return new (pBlock) CIFExtQuickSlotOption();
}

// 0x65F760
void CIFExtQuickSlotOption::DestroyObject(CIFExtQuickSlotOption* pObject)
{
    // The original calls the scalar deleting destructor (slot 2) with flags 1.
    if ( pObject )
    {
        pObject->~CIFExtQuickSlotOption();
        MemCacheFree(pObject);
    }
}

// slot 0 (0x65F7B0)
void* CIFExtQuickSlotOption::GetClassMetadataAddress()
{
    return &g_CIFExtQuickSlotOptionRuntimeClass;
}

// slot 1 (0x65F910): the dword at record+0x0C (0xEE9A54).
int CIFExtQuickSlotOption::GetClassMetadataValue()
{
    return (int)g_CIFExtQuickSlotOptionRuntimeClass.pParent;
}

// slot 3 (0x65F780)
void* CIFExtQuickSlotOption::GetSharedDispatchMetadata()
{
    return &g_CIFExtQuickSlotOptionMessageMap;
}

// slot 10 (0x65F9D0)
char CIFExtQuickSlotOption::OnCreate(int nParam)
{
    CIFMainFrame::OnCreate(nParam);
    m_resource.SetResourceNameAndHash(s_szLayout);
    m_resource.CreateControlsFromLayout(LString("Create"), this);

    if ( CUIWindowSwitch::Instance().bNewExtQuickSlot &&
         !FindOptionControl(this, m_resource, CONTROL_SECOND_BAR) )
    {
        RECT rcSelf = { 0, 0, 0, 0 };
        GetRect(&rcSelf);

        // Shift Confirm / Apply down if legacy layout places them at y ~ 185.
        if ( CIFWnd* pConfirm = FindOptionControl(this, m_resource, CONTROL_CONFIRM_BTN) )
        {
            RECT rcBtn;
            pConfirm->GetRect(&rcBtn);
            if ( rcBtn.top - rcSelf.top < 200 )
            {
                pConfirm->MoveTo(rcBtn.left, rcBtn.top + 28);
                if ( CIFWnd* pApply = FindOptionControl(this, m_resource, CONTROL_APPLY_BTN) )
                {
                    RECT rcApply;
                    pApply->GetRect(&rcApply);
                    pApply->MoveTo(rcApply.left, rcApply.top + 28);
                }
                SIZE szWnd;
                GetSize(&szWnd);
                SetExtentAlias(szWnd.cx, szWnd.cy + 28);
            }
        }

        if ( !FindOptionControl(this, m_resource, CONTROL_SECOND_LABEL) )
        {
            RECT rcLabel = { 46, 162, 68, 16 };
            if ( CIFStatic* pLabel = static_cast<CIFStatic*>(
                     CGWnd::CreateWnd(this, &g_CIFStaticRuntimeClass, &rcLabel, CONTROL_SECOND_LABEL, 0)) )
            {
                pLabel->SetText(L"2. Slot");
                pLabel->SetVisible(1);
            }
        }

        RECT rcCheck = { 111, 161, 16, 16 };
        if ( CIFCheckBox* pCheck = static_cast<CIFCheckBox*>(
                 CGWnd::CreateWnd(this, &g_CIFCheckBoxRuntimeClass, &rcCheck, CONTROL_SECOND_BAR, 0)) )
        {
            pCheck->SetVisible(1);
        }
    }
    return 1;
}

// slot 43 (0x65F7E0)
char CIFExtQuickSlotOption::CloseWindow()
{
    static_cast<CIFExtQuickSlot*>(g_pCGInterface->GetExtQuickSlotWnd())->ShowOptions(0);
    return 0;
}

// 0x65F800
void CIFExtQuickSlotOption::SetOptionChecks(BYTE bTransparent, BYTE bSlotsLocked, BYTE bWindowLocked,
                                            BYTE bTwoRows, BYTE bSecondBar)
{
    static_cast<CIFCheckBox*>(m_resource.FindValueByKey(CONTROL_TRANSPARENT, true))->SetChecked(bTransparent);
    static_cast<CIFCheckBox*>(m_resource.FindValueByKey(CONTROL_SLOTS_LOCKED, true))->SetChecked(bSlotsLocked);
    static_cast<CIFCheckBox*>(m_resource.FindValueByKey(CONTROL_WINDOW_LOCKED, true))->SetChecked(bWindowLocked);
    static_cast<CIFCheckBox*>(m_resource.FindValueByKey(CONTROL_TWO_ROWS, true))->SetChecked(bTwoRows);
    if ( CIFWnd* pSecond = FindOptionControl(this, m_resource, CONTROL_SECOND_BAR) )
    {
        if ( CUIWindowSwitch::Instance().bNewExtQuickSlot )
        {
            pSecond->SetVisible(1);
            static_cast<CIFCheckBox*>(pSecond)->SetChecked(bSecondBar);
        }
        else
        {
            pSecond->SetVisible(0);
        }
    }
}

// 0x65F870
void CIFExtQuickSlotOption::ApplyOptionChecks()
{
    const BYTE bTrans = static_cast<CIFCheckBox*>(m_resource.FindValueByKey(CONTROL_TRANSPARENT, true))->IsChecked();
    const BYTE bSlots = static_cast<CIFCheckBox*>(m_resource.FindValueByKey(CONTROL_SLOTS_LOCKED, true))->IsChecked();
    const BYTE bWin   = static_cast<CIFCheckBox*>(m_resource.FindValueByKey(CONTROL_WINDOW_LOCKED, true))->IsChecked();
    const BYTE bTwo   = static_cast<CIFCheckBox*>(m_resource.FindValueByKey(CONTROL_TWO_ROWS, true))->IsChecked();

    CIFExtQuickSlot* pBar = static_cast<CIFExtQuickSlot*>(g_pCGInterface->GetExtQuickSlotWnd());
    pBar->SetTransparentBackground(bTrans);
    pBar->SetSlotInteractionLocked(bSlots);
    pBar->SetWindowMovementLocked(bWin);
    pBar->SetTwoRowLayout(bTwo);
    if ( CUIWindowSwitch::Instance().bNewExtQuickSlot )
    {
        if ( CIFWnd* pSecondCheck = FindOptionControl(this, m_resource, CONTROL_SECOND_BAR) )
            pBar->SetEnableSecondBar(static_cast<CIFCheckBox*>(pSecondCheck)->IsChecked());
    }
    pBar->ApplyOptions();

    if ( CUIWindowSwitch::Instance().bNewExtQuickSlot )
    {
        if ( CIFExtQuickSlotSecond* pBar2 = static_cast<CIFExtQuickSlotSecond*>(g_pCGInterface->GetExtQuickSlotSecondWnd()) )
        {
            pBar2->SetTransparentBackground(bTrans);
            pBar2->SetSlotInteractionLocked(bSlots);
            pBar2->SetWindowMovementLocked(bWin);
            pBar2->SetTwoRowLayout(bTwo);
            pBar2->ApplyOptions();
        }
    }
}

// 0x65F9B0
char CIFExtQuickSlotOption::ApplyAndClose()
{
    ApplyOptionChecks();
    return CloseWindow();
}

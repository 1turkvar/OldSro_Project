#pragma once

#include "CIFWnd.h"

class CNIFUnderMenuBar;

// CIFExtQuickSlotSecond: secondary extended quick-slot bar (interface window 134,
// resinfo\ifextquickslot.txt sections "SecondType1".."SecondType4", with fallback to
// "Type1".."Type4" on legacy media). Its ten cells (100..109) link to quick slots 81..120
// across 4 pages (1..4), and its layout/options persist in <program dir>\Setting\SRExtQSOption2.dat.
class CIFExtQuickSlotSecond : public CIFWnd
{
public:
    enum
    {
        LAYOUT_HORIZONTAL          = 0,   // "SecondType1" / "Type1"
        LAYOUT_HORIZONTAL_TWO_ROWS = 1,   // "SecondType2" / "Type2"
        LAYOUT_VERTICAL            = 2,   // "SecondType3" / "Type3"
        LAYOUT_VERTICAL_TWO_ROWS   = 3,   // "SecondType4" / "Type4"
        LAYOUT_NONE                = 0xFF,
    };

    virtual void* GetClassMetadataAddress();
    virtual int   GetClassMetadataValue();
    virtual ~CIFExtQuickSlotSecond();
    virtual void* GetSharedDispatchMetadata();
    virtual char  OnCreate(int nParam);

public:
    CIFExtQuickSlotSecond();

    static CIFExtQuickSlotSecond* CreateObject();
    static void DestroyObject(CIFExtQuickSlotSecond* pObject);

    void SetVerticalLayout(BYTE bVertical)           { m_bVertical = bVertical; }
    void SetTransparentBackground(BYTE bTransparent) { m_bTransparent = bTransparent; }
    void SetSlotInteractionLocked(BYTE bLocked)      { m_bSlotsLocked = bLocked; }
    void SetWindowMovementLocked(BYTE bLocked)       { m_bWindowLocked = bLocked; }
    void SetTwoRowLayout(BYTE bTwoRows)              { m_bTwoRows = bTwoRows; }
    int  GetPage() const                             { return m_nPage; }
    void SetPage(int nPage);
    void PrevPage();
    void NextPage();

    void SaveOptions();
    void SetExpanded(BYTE bExpanded);
    void ClearLinkedSlotTextures();
    void RebuildSlotLayout();
    void ApplyOptions();
    void LoadOptions();

    // --- message-map handlers ---
    void ToggleOptions();
    void ToggleExpanded();
    void SelectHorizontalLayout();
    void SelectVerticalLayout();

public:
    BYTE              m_bExpanded;
    BYTE              m_bVertical;
    BYTE              m_bTwoRows;
    BYTE              m_bTransparent;
    BYTE              m_bSlotsLocked;
    BYTE              m_bWindowLocked;
    BYTE              m_byLayout;
    BYTE              m_bUsingFallbackSection;
    CNIFUnderMenuBar* m_pUnderMenuBar;
    int               m_nPage;
};

extern SGWndRuntimeClass g_CIFExtQuickSlotSecondRuntimeClass;

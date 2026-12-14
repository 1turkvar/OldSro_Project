#include "CAlramGuideMgrWnd.h"
#include "CIFServerEventGuide.h"
#include "CIFOpenMarketAlramGuide.h"
#include "CIFEventGuideSecond.h"
#include "CIFConfirmReputationGuide.h"
#include "CIFEventGuide.h"
#include "CIFQuestInfoGuide.h"
#include "CIFLetterAlarmGuide.h"
#include "CIFDecoratedStatic.h"
#include "CIFItemChestGuide.h"
#include "CIFRollBookGuide.h"
#include "CGInterface.h"
#include "CUIWindowSwitch.h"
#include "CTextStringManager.h"
#include "SGWndRuntimeClass.h"
#include "EngineCommon/MemPoolManager.h"        // MemCacheAlloc / MemCacheFree
#include <new>                                  // placement new

// --- runtime-class record ---
// 0xEE99A8 (registered at 0xD6B830): "CAlramGuideMgrWnd", sizeof 0x37C, base CIFWnd.
SGWndRuntimeClass g_CAlramGuideMgrWndRuntimeClass("CAlramGuideMgrWnd", CAlramGuideMgrWnd::CreateObject, CAlramGuideMgrWnd::DestroyObject,
                                   &g_CIFWndRuntimeClass, sizeof(CAlramGuideMgrWnd), 0);

namespace
{
    const int GUIDE_SIZE      = 40;
    const int GUIDE_STEP_X    = 42;
    const int GUIDE_STEP_Y    = 44;
    const int GUIDES_PER_ROW  = 4;

    class CIFMenuGuide : public CIFDecoratedStatic
    {
    public:
        static CIFMenuGuide* CreateObject()
        {
            void* p = MemCacheAlloc(sizeof(CIFMenuGuide));
            return p ? new (p) CIFMenuGuide() : NULL;
        }
        static void DestroyObject(CIFMenuGuide* p)
        {
            if (p)
            {
                p->~CIFMenuGuide();
                MemCacheFree(p);
            }
        }
        virtual void* GetClassMetadataAddress();
        virtual int GetClassMetadataValue();
        virtual char OnCreate(int nParam)
        {
            if (!CIFDecoratedStatic::OnCreate(nParam))
                return 0;
            SetDecorationTexture(LString("icon\\etc\\mecro_0.ddj"));
            RebuildGeometry();
            const LWString* text=g_TextStringManager.GetText(L"UIIT_OLDSRO_MACRO_GUIDE_TOOLTIP");
            const LWString tip((text && !text->empty() ? text->c_str() : L"Macro men\u00fcs\u00fc"));
            SetTooltipText(&tip);
            AddStyle(STYLE_TOOLTIP);
            return 1;
        }
        virtual void RebuildGeometry()
        {
            CIFDecoratedStatic::RebuildGeometry();
            CopyDecorationVertices();
            // Keep the 32x32 icon centered inside the 40x40 guide without shrinking the hit area.
            const float centerX = (m_aDecoVertices[0].x + m_aDecoVertices[2].x) * 0.5f;
            const float centerY = (m_aDecoVertices[0].y + m_aDecoVertices[2].y) * 0.5f;
            for (int i = 0; i < 4; ++i)
            {
                SIFVertex& vertex = m_aDecoVertices[i];
                vertex.u = vertex.x < centerX ? 0.0f : 1.0f;
                vertex.v = vertex.y < centerY ? 0.0f : 1.0f;
                vertex.x = centerX + (vertex.x - centerX) * 0.8f;
                vertex.y = centerY + (vertex.y - centerY) * 0.8f;
            }
        }
        virtual int StubReturnZero29(int, int, int)
        {
            if (g_pCGInterface)
                g_pCGInterface->ToggleMacroWnd(true);
            return 1;
        }
        virtual int StubReturnZero33(int, int, int)
        {
            if (g_pCGInterface)
                g_pCGInterface->ToggleMacroWnd(true);
            return 1;
        }
    };

    SGWndRuntimeClass menuGuideClass("CIFMenuGuide", CIFMenuGuide::CreateObject,
        CIFMenuGuide::DestroyObject, &g_CIFDecoratedStaticRuntimeClass, sizeof(CIFMenuGuide), 0);
    void* CIFMenuGuide::GetClassMetadataAddress() { return &menuGuideClass; }
    int CIFMenuGuide::GetClassMetadataValue() { return (int)menuGuideClass.pParent; }

}

// 0x65BF50
CAlramGuideMgrWnd::CAlramGuideMgrWnd()   // : CIFWnd() (0x654520)
{
    m_byCreatedCount = 0;
}

// 0x65C660: ~CIFWnd (0x653720).
CAlramGuideMgrWnd::~CAlramGuideMgrWnd()
{
    DestroyGuideWindows();
}

// 0x65C000
CAlramGuideMgrWnd* CAlramGuideMgrWnd::CreateObject()
{
    void* pBlock = MemCacheAlloc(sizeof(CAlramGuideMgrWnd));
    if ( !pBlock )
        return NULL;
    return new (pBlock) CAlramGuideMgrWnd();
}

// 0x65BB60
void CAlramGuideMgrWnd::DestroyObject(CAlramGuideMgrWnd* pObject)
{
    // The original calls the scalar deleting destructor (slot 2) with flags 1.
    if ( pObject )
    {
        pObject->~CAlramGuideMgrWnd();
        MemCacheFree(pObject);
    }
}

// slot 0 (0x65BFD0)
void* CAlramGuideMgrWnd::GetClassMetadataAddress()
{
    return &g_CAlramGuideMgrWndRuntimeClass;
}

// slot 1 (0x65BFF0): the dword at record+0x0C.
int CAlramGuideMgrWnd::GetClassMetadataValue()
{
    return (int)g_CAlramGuideMgrWndRuntimeClass.pParent;
}

// slot 10 (0x65BB80)
char CAlramGuideMgrWnd::OnCreate(int /*nParam*/)
{
    SetVisible(1);
    return 1;
}

// 0x65C430
void CAlramGuideMgrWnd::LayoutGuideWindows()
{
    POINT pt;
    GetPosition(&pt);
    int nIndex = 1;
    for ( LList<CIFWnd*>::Type::iterator it = m_listGuides.begin(); it != m_listGuides.end(); ++it, ++nIndex )
    {
        pt.x -= GUIDE_STEP_X;
        CIFWnd* pGuide = *it;
        pGuide->MoveTo(pt.x, pt.y);
        pGuide->SetVisible(1);
        if ( m_byCreatedCount && !(nIndex % GUIDES_PER_ROW) )
        {
            POINT ptWindow;
            GetPosition(&ptWindow);
            pt.y += GUIDE_STEP_Y;
            pt.x = ptWindow.x;
        }
    }
}

// 0x65C4F0
void CAlramGuideMgrWnd::DestroyGuideWindows()
{
    for ( LList<CIFWnd*>::Type::iterator it = m_listGuides.begin(); it != m_listGuides.end(); ++it )
        CGWnd::ScheduleWindowDelete(*it);
}

// 0x65C540
char CAlramGuideMgrWnd::HasGuideWindow(int nControlId)
{
    for ( LList<CIFWnd*>::Type::iterator it = m_listGuides.begin(); it != m_listGuides.end(); ++it )
    {
        if ( (*it)->GetControlId() == nControlId )
            return 1;
    }
    return 0;
}

// 0x65C6F0
CIFWnd* CAlramGuideMgrWnd::GetOrCreateGuideWindow(UINT nControlId)
{
    if (nControlId == GUIDE_MACRO && !CUIWindowSwitch::Instance().bSroMacroBot)
        return NULL;
    for ( LList<CIFWnd*>::Type::iterator it = m_listGuides.begin(); it != m_listGuides.end(); ++it )
    {
        if ( (UINT)(*it)->GetControlId() == nControlId )
            return *it;
    }

    const RECT rcGuide = { 0, 0, GUIDE_SIZE, GUIDE_SIZE };   // x, y, cx, cy
    SGWndRuntimeClass* pClass = NULL;
    switch ( nControlId )
    {
    case GUIDE_ROLLBOOK: pClass = &g_CIFRollBookGuideRuntimeClass; break;
    case GUIDE_ITEM_CHEST: pClass = &g_CIFItemChestGuideRuntimeClass; break;
    case GUIDE_MACRO:               pClass = &menuGuideClass;                          break;
    case GUIDE_SERVER_EVENT:        pClass = &g_CIFServerEventGuideRuntimeClass;       break;
    case GUIDE_OPEN_MARKET:         pClass = &g_CIFOpenMarketAlramGuideRuntimeClass;   break;
    case GUIDE_EVENT_SECOND:        pClass = &g_CIFEventGuideSecondRuntimeClass;       break;
    case GUIDE_CONFIRM_REPUTATION:  pClass = &g_CIFConfirmReputationGuideRuntimeClass; break;
    case GUIDE_EVENT:               pClass = &g_CIFEventGuideRuntimeClass;             break;
    case GUIDE_QUEST_INFO:          pClass = &g_CIFQuestInfoGuideRuntimeClass;         break;
    case GUIDE_LETTER_ALARM:        pClass = &g_CIFLetterAlarmGuideRuntimeClass;       break;
    }
    CIFWnd* pGuide = pClass ? static_cast<CIFWnd*>(CGWnd::CreateWnd(this, pClass, &rcGuide, nControlId, 0)) : NULL;
    if (!pGuide)
        return NULL;
    ++m_byCreatedCount;
    m_listGuides.push_back(pGuide);
    LayoutGuideWindows();
    return pGuide;
}

void CAlramGuideMgrWnd::ArrangeGuideWindows(int x, int y)
{
    MoveTo(x, y);
    const bool showMacro = CUIWindowSwitch::Instance().bSroMacroBot;
    const bool hasMacro = HasGuideWindow(GUIDE_MACRO) != 0;
    if (showMacro && !hasMacro)
        GetOrCreateGuideWindow(GUIDE_MACRO);
    else if (!showMacro && hasMacro)
        RemoveGuideWindow(GUIDE_MACRO);
    if (!HasGuideWindow(GUIDE_ITEM_CHEST))
        GetOrCreateGuideWindow(GUIDE_ITEM_CHEST);
    if (!HasGuideWindow(GUIDE_ROLLBOOK))
        GetOrCreateGuideWindow(GUIDE_ROLLBOOK);
    else
        LayoutGuideWindows();
}

// 0x65C870
void CAlramGuideMgrWnd::RemoveGuideWindow(int nControlId)
{
    for ( LList<CIFWnd*>::Type::iterator it = m_listGuides.begin(); it != m_listGuides.end(); ++it )
    {
        if ( (*it)->GetControlId() == nControlId )
        {
            CGWnd::ScheduleWindowDelete(*it);
            m_listGuides.erase(it);
            break;
        }
    }
    LayoutGuideWindows();
}

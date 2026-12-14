#include "CIFRollBookGuide.h"
#include "CGInterface.h"
#include "SGWndRuntimeClass.h"
#include "EngineCommon/MemPoolManager.h"
#include <new>

SGWndRuntimeClass g_CIFRollBookGuideRuntimeClass("CIFRollBookGuide",
                                                 CIFRollBookGuide::CreateObject,
                                                 CIFRollBookGuide::DestroyObject,
                                                 &g_CIFDecoratedStaticRuntimeClass,
                                                 sizeof(CIFRollBookGuide), 0);

namespace
{
    const char* const s_szIconIdle   = "icon\\etc\\summer_event_calendar.ddj";
    const char* const s_szIconAlert1 = "icon\\etc\\summer_event_calendar_1.ddj";
    const char* const s_szIconAlert2 = "icon\\etc\\summer_event_calendar_2.ddj";
    const DWORD       PULSE_PERIOD   = 500;
}

CIFRollBookGuide::CIFRollBookGuide()
{
}

CIFRollBookGuide::~CIFRollBookGuide()
{
}

CIFRollBookGuide* CIFRollBookGuide::CreateObject()
{
    void* pBlock = MemCacheAlloc(sizeof(CIFRollBookGuide));
    if ( !pBlock )
        return NULL;
    return new (pBlock) CIFRollBookGuide();
}

void CIFRollBookGuide::DestroyObject(CIFRollBookGuide* pObject)
{
    if ( pObject )
    {
        pObject->~CIFRollBookGuide();
        MemCacheFree(pObject);
    }
}

void* CIFRollBookGuide::GetClassMetadataAddress()
{
    return &g_CIFRollBookGuideRuntimeClass;
}

int CIFRollBookGuide::GetClassMetadataValue()
{
    return (int)g_CIFRollBookGuideRuntimeClass.pParent;
}

char CIFRollBookGuide::OnCreate(int nParam)
{
    CIFDecoratedStatic::OnCreate(nParam);
    SetAlertActive(true);
    const LWString tip(L"Gunluk Katilim");
    SetTooltipText(&tip);
    AddStyle(STYLE_TOOLTIP);
    return 1;
}

void CIFRollBookGuide::SetAlertActive(bool bActive)
{
    if ( bActive )
    {
        SetPrimaryTextureName(LString(s_szIconAlert1), 0, 0);
        SetDecorationTexture(LString(s_szIconAlert2));
        SetBlendMode(BLEND_PULSE);
        SetAnimationDuration(PULSE_PERIOD);
        CopyDecorationVertices();
    }
    else
    {
        SetPrimaryTextureName(LString(s_szIconIdle), 0, 0);
        SetDecorationTexture(LString(""));
        SetBlendMode(BLEND_NORMAL);
    }
}

void CIFRollBookGuide::RebuildGeometry()
{
    CIFDecoratedStatic::RebuildGeometry();
    CopyDecorationVertices();
}

int CIFRollBookGuide::StubReturnZero29(int /*nFlags*/, int /*x*/, int /*y*/)
{
    if ( g_pCGInterface )
        g_pCGInterface->ToggleRollBookWnd();
    return 1;
}

#include "CIFItemChestGuide.h"
#include "CGInterface.h"
#include "CIFItemChest.h"
#include "SGWndRuntimeClass.h"
#include "EngineCommon/MemPoolManager.h"
#include <new>

SGWndRuntimeClass g_CIFItemChestGuideRuntimeClass("CIFItemChestGuide",
                                                  CIFItemChestGuide::CreateObject,
                                                  CIFItemChestGuide::DestroyObject,
                                                  &g_CIFDecoratedStaticRuntimeClass,
                                                  sizeof(CIFItemChestGuide), 0);

namespace
{
    const char* const s_szChestEmpty = "icon\\etc\\itemmall_0.ddj";
    const char* const s_szChestGlow  = "icon\\etc\\itemmall_1.ddj";
    const char* const s_szChestFull  = "icon\\etc\\itemmall_2.ddj";
    const DWORD       PULSE_PERIOD   = 500;
}

CIFItemChestGuide::CIFItemChestGuide()
    : m_nItemCount(0)
{
}

CIFItemChestGuide::~CIFItemChestGuide()
{
}

CIFItemChestGuide* CIFItemChestGuide::CreateObject()
{
    void* pBlock = MemCacheAlloc(sizeof(CIFItemChestGuide));
    if ( !pBlock )
        return NULL;
    return new (pBlock) CIFItemChestGuide();
}

void CIFItemChestGuide::DestroyObject(CIFItemChestGuide* pObject)
{
    if ( pObject )
    {
        pObject->~CIFItemChestGuide();
        MemCacheFree(pObject);
    }
}

void* CIFItemChestGuide::GetClassMetadataAddress()
{
    return &g_CIFItemChestGuideRuntimeClass;
}

int CIFItemChestGuide::GetClassMetadataValue()
{
    return (int)g_CIFItemChestGuideRuntimeClass.pParent;
}

char CIFItemChestGuide::OnCreate(int nParam)
{
    CIFDecoratedStatic::OnCreate(nParam);
    SetItemCount(0);
    const LWString tip(L"Item Chest (Ctrl+J)");
    SetTooltipText(&tip);
    AddStyle(STYLE_TOOLTIP);
    return 1;
}

void CIFItemChestGuide::SetItemCount(int nCount)
{
    m_nItemCount = nCount;
    if ( nCount > 0 )
    {
        SetPrimaryTextureName(LString(s_szChestFull), 0, 0);
        SetDecorationTexture(LString(s_szChestGlow));
        SetBlendMode(BLEND_PULSE);
        SetAnimationDuration(PULSE_PERIOD);
        CopyDecorationVertices();
    }
    else
    {
        SetPrimaryTextureName(LString(s_szChestEmpty), 0, 0);
        SetDecorationTexture(LString(""));
        SetBlendMode(BLEND_NORMAL);
    }
}

void CIFItemChestGuide::RebuildGeometry()
{
    CIFDecoratedStatic::RebuildGeometry();
    CopyDecorationVertices();
}

int CIFItemChestGuide::StubReturnZero29(int /*nFlags*/, int /*x*/, int /*y*/)
{
    if ( g_pCGInterface )
        CIFItemChest::Toggle();
    return 1;
}

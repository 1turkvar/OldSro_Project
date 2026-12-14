#pragma once

#include "CIFDecoratedStatic.h"

struct SGWndRuntimeClass;

// Official iSRO-R Item Storage Box (Item Chest) minimap alarm guide button.
// Uses official icon\etc\itemmall_0/1/2.ddj treasure chest icons.
class CIFItemChestGuide : public CIFDecoratedStatic
{
public:
    virtual void* GetClassMetadataAddress();
    virtual int   GetClassMetadataValue();
    virtual ~CIFItemChestGuide();
    virtual char  OnCreate(int nParam);
    virtual int   StubReturnZero29(int nFlags, int x, int y);
    virtual void  RebuildGeometry();

public:
    CIFItemChestGuide();

    static CIFItemChestGuide* CreateObject();
    static void DestroyObject(CIFItemChestGuide* pObject);

    void SetItemCount(int nCount);

private:
    int m_nItemCount;
};

extern SGWndRuntimeClass g_CIFItemChestGuideRuntimeClass;

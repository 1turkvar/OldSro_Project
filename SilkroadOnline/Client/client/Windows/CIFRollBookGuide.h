#pragma once

#include <windows.h>
#include "CIFDecoratedStatic.h"

struct SGWndRuntimeClass;

// Minimap alarm-guide icon for the official iSRO-R Daily Login Attendance (RollBook) system.
// Uses icon\etc\summer_event_calendar.ddj when idle, and pulses between the official Silkroad
// orange-gold / bright yellow-gold octagonal glow rings (summer_event_calendar_1.ddj <-> _2.ddj)
// while today's attendance or an unlocked reward is pending.
class CIFRollBookGuide : public CIFDecoratedStatic
{
public:
    virtual void* GetClassMetadataAddress();
    virtual int   GetClassMetadataValue();
    virtual ~CIFRollBookGuide();
    virtual char  OnCreate(int nParam);
    virtual int   StubReturnZero29(int nFlags, int x, int y);
    virtual void  RebuildGeometry();

public:
    CIFRollBookGuide();

    static CIFRollBookGuide* CreateObject();
    static void DestroyObject(CIFRollBookGuide* pObject);

    void SetAlertActive(bool bActive);

private:
    CIFRollBookGuide(const CIFRollBookGuide&);
    CIFRollBookGuide& operator=(const CIFRollBookGuide&);
};

extern SGWndRuntimeClass g_CIFRollBookGuideRuntimeClass;

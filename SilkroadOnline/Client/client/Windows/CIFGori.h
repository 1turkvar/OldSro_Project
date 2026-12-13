#pragma once
#include "CIFMainFrame.h"
class CIFListCtrl;
class CIFVerticalScroll;
class CIFSlotWithHelp;
class CIFButton;

class CIFGori : public CIFMainFrame
{
public:
    static CIFGori* CreateObject();
    static void DestroyObject(CIFGori*);
    static void Open(DWORD npc, bool coupon);
    static CIFGori* Active();
    static void Answer();
    static void Choices(BYTE slot, DWORD source, const DWORD* ids, BYTE count);
    virtual void* GetClassMetadataAddress();
    virtual int GetClassMetadataValue();
    virtual void* GetSharedDispatchMetadata();
    virtual char OnCreate(int);
    virtual char CloseWindow();
    virtual char DefaultReject(CGWnd*,int,int);
    void OnSelect(int,int);
    virtual void UpdateChildrenAndOrder();
    void OnExchange();
    void OnCancel();
private:
    void Reset();
    CIFWnd* Child(SGWndRuntimeClass*, int,int,int,int,int,const char*);
    void HidePreview();
    CIFSlotWithHelp* preview;
    int previewRow;
    CIFSlotWithHelp* slot;
    CIFListCtrl* list;
    CIFVerticalScroll* scroll;
    CIFStatic* cost;
    CIFButton* exchange;
    DWORD npcId, sourceId, fee;
    int sourceIndex;
    bool coupon, pending, hasGold;
};

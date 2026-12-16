#pragma once
#include "CIFMainFrame.h"
class CIFButton;
class CIFStatic;
class CIFVerticalScroll;
class CMsgStreamBuffer;
class CIGIDObject;

class CIFTitleWnd : public CIFMainFrame
{
public:
    enum { WINDOW_WIDTH=467, WINDOW_HEIGHT=366, ROWS=7 };
    CIFTitleWnd();
    virtual ~CIFTitleWnd();
    virtual void* GetClassMetadataAddress();
    virtual int GetClassMetadataValue();
    virtual void* GetSharedDispatchMetadata();
    virtual char OnCreate(int nParam);
    virtual char CloseWindow();
    static CIFTitleWnd* CreateObject();
    static void DestroyObject(CIFTitleWnd* pWnd);
    static void RequestSync();
    static void RequestEquipTitle(DWORD id);
    static void HandleServerAnswer(CMsgStreamBuffer* msg);
    static void ApplyName(CIGIDObject* user,DWORD id);
    static bool FormatName(CIGIDObject* user,LWString& label);
    static void RefreshName(CIGIDObject* user);
    static bool IsTitleVisible(bool self);
    static void SyncVisibility();
    static void ReceiveVisibility(DWORD gid,bool ok,BYTE flags);
    static void ApplyVisibility(bool self,bool others);
    static const wchar_t* VisibilityLabel(bool self);
    static void Forget(CIGIDObject* user);
    static bool OpenLink(const wchar_t* text);
    void OnScroll(UINT id);
    virtual void OnTimer(DWORD id);
    static void ClearCache();
    void RefreshUI();
    void OnClick(UINT id);
    bool ClosePopup();
    bool Scroll(int delta,int x,int y);
private:
    void Popup(bool detail);
    CIFMainFrame* popups[2];
    CIFButton* Button(int id,int x,int y,int w,int h,const wchar_t* name);
    CIFStatic* Label(int id,int x,int y,int w,int h);
    int tab,category,first,selected,total,linked;
    int visible[ROWS];
    CIFButton* rows[ROWS];
    CIFStatic* rowIcons[ROWS];
    CIFVerticalScroll* listScroll;
    CIFVerticalScroll* detailScroll;
    CIFStatic* gauge;
    bool adjusting;
    bool summary;
    int detailOffset;
    CIFStatic* lines[10];
    CIFStatic* status;
    CIFStatic* page;
    CIFButton* use;
    CIFButton* clear;
    CIFButton* filter[6];
    CIFButton* tabs[2];
};
extern SGWndRuntimeClass g_CIFTitleWndRuntimeClass;

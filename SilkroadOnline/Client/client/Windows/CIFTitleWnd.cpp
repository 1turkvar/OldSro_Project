#include "SilkroadOnline/VipBuff.h"
#include "CIFMagicStateBoard.h"
#include "CIFTitleWnd.h"
#include "Common/SroMacro.h"
#include "ClientLog.h"
#include "CIFButton.h"
#include "CIFVerticalScroll.h"
#include "CIFChatViewer.h"
#include "CIFEdit.h"
#include "CTextStringManager.h"
#include "SilkroadOnline/TitleLabels.h"
#include <map>
#include "CIFStatic.h"
#include "CIFNormalTile.h"
#include "CIFFrame.h"
#include "CIFStretchWnd.h"
#include "CGInterface.h"
#include "CUIWindowSwitch.h"
#include "CGame.h"
#include "MsgStreamBuffer.h"
#include "StringConvert.h"
#include "SGWndRuntimeClass.h"
#include "EngineCommon/MemPoolManager.h"
#include "SilkroadOnline/TitleAchievementCommon.h"
#include <stdio.h>
#include <new>

SGWndRuntimeClass g_CIFTitleWndRuntimeClass("CIFTitleWnd",
                                            CIFTitleWnd::CreateObject,
                                            CIFTitleWnd::DestroyObject,
                                            &g_CIFMainFrameRuntimeClass,
                                            sizeof(CIFTitleWnd), 0);
#include "CICPlayer.h"
#include "SilkroadOnline/TitleData.h"
#include <string.h>

BEGIN_MSGMAP(CIFTitleWnd, CIFMainFrame)
    MSGMAP_ENTRY(0x1, 0x0, 100, 121, MSGSIG_V_ID, CIFTitleWnd::OnClick)
    MSGMAP_ENTRY(0x2, 0x1, 215, 215, MSGSIG_V_ID, CIFTitleWnd::OnScroll)
    MSGMAP_ENTRY(0x2, 0x1, 217, 217, MSGSIG_V_ID, CIFTitleWnd::OnScroll)
END_MSGMAP()
CIFTitleWnd* CIFTitleWnd::CreateObject()
{
    void* pBlock = MemCacheAlloc(sizeof(CIFTitleWnd));
    if ( !pBlock )
        return NULL;
    return new (pBlock) CIFTitleWnd();
}

void CIFTitleWnd::DestroyObject(CIFTitleWnd* pWnd)
{
    if ( pWnd )
    {
        pWnd->~CIFTitleWnd();
        MemCacheFree(pWnd);
    }
}

void* CIFTitleWnd::GetClassMetadataAddress()
{
    return &g_CIFTitleWndRuntimeClass;
}

int CIFTitleWnd::GetClassMetadataValue()
{
    return (int)g_CIFTitleWndRuntimeClass.pParent;
}

void* CIFTitleWnd::GetSharedDispatchMetadata()
{
    return &g_CIFTitleWndMessageMap;
}


namespace {
namespace T=TitleAchievementCommon;
using namespace TitleData;
struct TitleCache
{
    bool owned[197];
    DWORD time[197],stamp[197],active;
    BYTE state[93];
    unsigned __int64 progress[129];
    bool loaded;
};
TitleCache cache;
const wchar_t* categories[]={L"All",L"General",L"Quest",L"Unique",L"Match",L"Event"};
const wchar_t* ConditionName(int type)
{
    switch(type)
    {
    case 0:return L"Gold gained";
    case 1:return L"Gold spent";
    case 6:return L"Potions used";
    case 8:return L"Character level";
    case 10:return L"Hunt";
    case 17:return L"Battle Arena wins";
    case 19:return L"Styria wins";
    case 20:return L"Fortress wins";
    case 21:return L"Investment trade";
    case 22:return L"Target trade";
    }
    return L"Condition";
}
const Title* Lookup(DWORD id)
{
    return id && id<=_countof(titles) && titles[id-1].id==(int)id ? &titles[id-1] : NULL;
}
struct Reader
{
    CMsgStreamBuffer* msg;
    template<class V> bool Read(V& v)
    {
        if(msg->m_nWritten-msg->m_nRead<(int)sizeof(V)) return false;
        msg->ReadBytes(&v,sizeof(V));
        return true;
    }
    bool End() const { return msg->m_nWritten==msg->m_nRead; }
};
bool Parse(Reader r,TitleCache& next)
{
    BYTE op=0;
    if(!r.Read(op)) return false;
    if(r.msg->m_wMsgID==T::Titles && op>=1 && op<=3)
    {
        DWORD id,seconds=0;BYTE timed=0;
        if(!r.Read(id)||!Lookup(id)) return false;
        if(op!=2 && (!r.Read(timed)||timed>1||(timed&&!r.Read(seconds)))) return false;
        if(!r.End()) return false;
        next.owned[id]=op!=2;next.time[id]=seconds;next.stamp[id]=GetTickCount();
        if(op==2 && next.active==id) next.active=0;
        return true;
    }
    if(r.msg->m_wMsgID==T::Progress && op>=1 && op<=4)
    {
        DWORD id;
        if(!next.loaded || !r.Read(id)) return false;
        if(op==1)
        {
            for(int i=0;i<_countof(rules);++i)
                if(rules[i].id==(int)id && id<_countof(next.progress))
                    return r.Read(next.progress[id]) && r.End();
        }
        else for(int i=0;i<_countof(achievements);++i)
            if(achievements[i].id==(int)id && id<_countof(next.state))
            {next.state[id]=op-1;return r.End();}
        return false;
    }
    if(r.msg->m_wMsgID==T::Titles && op==4)
    {
        DWORD count;
        if(!r.Read(count) || count>_countof(titles)) return false;
        memset(next.owned,0,sizeof(next.owned));
        memset(next.time,0,sizeof(next.time));
        DWORD stamp=GetTickCount();
        for(DWORD i=0;i<count;i++)
        {
            DWORD id; BYTE timed;
            if(!r.Read(id)||!Lookup(id)||next.owned[id]||!r.Read(timed)||timed>1) return false;
            if(timed && !r.Read(next.time[id])) return false;
            next.owned[id]=true;
            next.stamp[id]=stamp;
        }
        return r.End();
    }
    if(r.msg->m_wMsgID==T::Progress && (op==5 || op==6))
    {
        BYTE n;
        if(!next.loaded || !r.Read(n) || n>_countof(rules)) return false;
        for(int i=0;i<n;i++)
        {
            DWORD id,key;
            if(!r.Read(id)||!r.Read(key)||!id||!key||id>=_countof(next.state)||key>=_countof(next.progress)) return false;
            int j=0;
            for(;j<_countof(rules);++j)
                if(rules[j].id==(int)key && rules[j].achievement==(int)id) break;
            if(j==_countof(rules)) return false;
            next.state[id]=1;
            next.progress[key]=0;
        }
        return r.End();
    }
    if(r.msg->m_wMsgID==T::Progress && op==0)
    {
        BYTE count;
        if(!r.Read(count) || count!=_countof(achievements)) return false;
        memset(next.progress,0,sizeof(next.progress));
        memset(next.state,0,sizeof(next.state));
        for(int i=0;i<count;++i)
        {
            DWORD id; BYTE n,state;
            if(!r.Read(id)||id!=(DWORD)achievements[i].id||id>=_countof(next.state)||
               !r.Read(state)||state<1||state>3||!r.Read(n)) return false;
            next.state[id]=state;
            for(int j=0;j<_countof(rules);++j)
            {
                if(rules[j].achievement!=(int)id) continue;
                DWORD key;
                if(!n||!r.Read(key)||key!=(DWORD)rules[j].id||key>=_countof(next.progress)||
                   !r.Read(next.progress[key])) return false;
                --n;
            }
            if(n) return false;
        }
        next.loaded=true;
        return r.End();
    }
    return false;
}
}

CIFTitleWnd::CIFTitleWnd():tab(0),category(0),first(0),selected(-1),total(0),linked(0),
    listScroll(NULL),detailScroll(NULL),gauge(NULL),adjusting(true),summary(false),detailOffset(0)
{
    popups[0]=popups[1]=NULL;
    for(int i=0;i<ROWS;i++) visible[i]=-1;
}
CIFTitleWnd::~CIFTitleWnd(){KillTimer(751);}
namespace {
typedef std::map<CIGIDObject*,DWORD> TitleOwners;
TitleOwners owners;
typedef std::map<CIGIDObject*,BYTE> VipOwners;
VipOwners vipOwners;
bool showOwn=true,showOthers=true;
bool visibilityPending=false,visibilityDirty=false;
BYTE confirmedVisibility=3;
void LoadVisibility()
{
    static bool loaded=false;
    if(loaded) return;
    loaded=true;
    showOwn=GetPrivateProfileIntA("Title","ShowSelf",1,".\\Title.ini")!=0;
    showOthers=GetPrivateProfileIntA("Title","ShowOthers",1,".\\Title.ini")!=0;
}
const wchar_t* LocalLabel(const TitleLabels::Label* labels,int count,int id,const wchar_t* fallback)
{
    for(int i=0;i<count;++i) if(labels[i].id==id)
    {
        const LWString* value=g_TextStringManager.GetText(labels[i].key);
        if(value && !value->empty() && *value!=L"0" && *value!=labels[i].key &&
           value->find(L'%')==LWString::npos) return value->c_str();
        break;
    }
    return fallback;
}
// Only accept a single name substitution. Resource text is never a printf format.
bool ComposeTitle(const wchar_t* pattern,const wchar_t* name,LWString& out)
{
    if(!pattern || !*pattern || !name || !*name || wcslen(pattern)>256 || wcslen(name)>128) return false;
    LWString result;
    size_t pos=LWString::npos;
    bool inserted=false;
    for(const wchar_t* p=pattern;*p;++p)
    {
        if(*p!=L'%'){result+=*p;continue;}
        ++p;
        if(*p==L'%'){result+=L'%';continue;}
        if(*p==L'l' && p[1]==L's') ++p;
        if(*p!=L's' || inserted) return false;
        pos=result.size();
        inserted=true;
    }
    // Keep the character name outside the brackets, including suffix templates.
    if(!inserted) pos=result.size();
    size_t begin=0,end=result.size();
    while(begin<end && (result[begin]==L' ' || result[begin]==L'\t')) ++begin;
    while(end>begin && (result[end-1]==L' ' || result[end-1]==L'\t')) --end;
    if(begin==end || (pos>begin && pos<end)) return false;
    const bool suffix=pos<=begin;
    LWString title(result,begin,end-begin);
    if(title[0]!=L'<' || title[title.size()-1]!=L'>')
    {
        if(title.find(L'<')!=LWString::npos || title.find(L'>')!=LWString::npos) return false;
        title=L"<"+title+L">";
    }
    if(title.size()<=2) return false;
    LWString label;
    if(suffix) {label=name;label+=L' ';label.append(title);}
    else {label=title;label+=L' ';label.append(name);}
    out=label;
    return true;
}
const wchar_t* TitlePattern(const Title& t)
{
    if(t.id>0 && t.id<=_countof(TitleLabels::titles))
    {
        const TitleLabels::Label& entry=TitleLabels::titles[t.id-1];
        if(entry.id==t.id)
        {
            const LWString* value=g_TextStringManager.GetText(entry.key);
            if(value && !value->empty() && *value!=L"0" && *value!=entry.key) return value->c_str();
        }
    }
    return t.name;
}
const wchar_t* TitleName(const Title& t)
{
    const wchar_t* pattern=TitlePattern(t);
    static LWString previews[_countof(titles)];
    const LWString* token=g_TextStringManager.GetText(L"UIIT_STT_TITLE_NAME2");
    LWString& preview=previews[t.id-1];
    const wchar_t* name=token && !token->empty() && *token!=L"0"?token->c_str():L"[Name]";
    if(!ComposeTitle(pattern,name,preview) && !ComposeTitle(t.name,name,preview)) return t.name;
    return preview.c_str();
}
const wchar_t* AchievementName(const Achievement& a)
{
    return LocalLabel(TitleLabels::achievements,_countof(TitleLabels::achievements),a.id,a.name);
}
const wchar_t* OptionName(int opt)
{
    switch(opt)
    {
    case 211:return L"Luck";case 252:return L"Avatar DRUA";case 253:return L"Avatar DARA";
    case 254:return L"Avatar MDIA";case 390:return L"All resistance";
    case 544:return L"Party damage";case 545:return L"Self party damage";
    case 568:return L"Movement speed";case 569:return L"STR";case 570:return L"INT";
    case 572:return L"Attack rating";case 573:return L"Evade block";case 574:return L"Evade critical";
    case 575:return L"Parry ratio";case 576:return L"Max HP";case 577:return L"Max MP";
    case 578:return L"Frostbite resist";case 579:return L"Shock resist";case 580:return L"Burn resist";
    case 581:return L"Poison resist";case 582:return L"Zombie resist";case 583:return L"Critical";
    case 584:return L"Block rate";case 585:return L"Stun resist";case 586:return L"HP/MP recovery";
    case 587:return L"CSMP resist";case 588:return L"Disease resist";case 589:return L"Sleep resist";
    case 590:return L"Fear resist";
    }
    return L"Bonus";
}
void RuleText(wchar_t* out,int length,const Rule& r)
{
    const wchar_t* label=ConditionName(r.type);
    if(r.type==10)
    {
        const wchar_t* fallback=r.id==26?L"White Snake":r.id==27?L"Roc":L"Monster";
        label=LocalLabel(TitleLabels::monsters,_countof(TitleLabels::monsters),r.id,fallback);
        if(r.id>=119 && r.id<=128 && !wcscmp(label,L"Monster"))
        {
            static const wchar_t* bosses[]={L"Tiger Girl",L"Cerberus",L"Ivy",L"Uruchi",L"Isyutaru"};
            swprintf_s(out,length,L"%s (unavailable)",bosses[(r.id-119)%5]);return;
        }
    }
    if(r.type==6) label=r.target==1?L"HP potions":L"MP potions";
    if(r.type==8) swprintf_s(out,length,L"Reach level %d",r.target);
    else swprintf_s(out,length,L"%.23s  %I64u/%d",label,cache.progress[r.id],r.goal);
}
}
CIFButton* CIFTitleWnd::Button(int id,int x,int y,int w,int h,const wchar_t* name)
{
    RECT rc={x,y,w,h};
    CIFButton* b=static_cast<CIFButton*>(CGWnd::CreateWnd(this,&g_CIFButtonRuntimeClass,&rc,id,0));
    if(b)
    {
        static const char* icons[]={"ok","all","quest","unique","match","event"};
        LString path("interface\\ifcommon\\com_button.ddj");
        if(id>=113 && id<113+ROWS) path="interface\\title\\title_list.ddj";
        if(id==109) path="interface\\title\\title_use_button.ddj";
        if(id>=102 && id<108)
        {
            path="interface\\title\\title_button_";
            path.append(icons[id-102]);
            path.append(".ddj");
        }
        b->SetPrimaryTextureName(path,0,0);
        b->SetText(name);
    }
    return b;
}
CIFStatic* CIFTitleWnd::Label(int id,int x,int y,int w,int h)
{
    RECT rc={x,y,w,h};
    return static_cast<CIFStatic*>(CGWnd::CreateWnd(this,&g_CIFStaticRuntimeClass,&rc,id,0));
}
static void TitlePanel(CIFWnd* parent,int id,int x,int y,int w,int h,const char* texture,bool tiled)
{
    RECT rc={x,y,w,h};
    CIFWnd* panel=static_cast<CIFWnd*>(CGWnd::CreateWnd(parent,
        tiled?&g_CIFNormalTileRuntimeClass:&g_CIFFrameRuntimeClass,&rc,id,0));
    if(!panel) return;
    panel->SetPrimaryTextureName(LString(texture),0,0);
    if(tiled)
    {
        CIFNormalTile* tile=static_cast<CIFNormalTile*>(panel);
        const SIZE& size=tile->m_aEdgeSize[CIFTileWnd::EDGE_LEFT];
        if(!tile->m_apEdgeTex[CIFTileWnd::EDGE_LEFT] || size.cx<=0 || size.cy<=0)
        {
            tile->SetVisible(0);
            return;
        }
    }
    panel->RebuildGeometry();
}

static void SkinTitleFrame(CIFMainFrame* frame)
{
    frame->SetPrimaryTextureName(LString("interface\\frame\\mframe_wnd_"),0,0);
    frame->RebuildGeometry();
}

char CIFTitleWnd::OnCreate(int n)
{
    if(!CIFMainFrame::OnCreate(n)) return 0;
    SkinTitleFrame(this);
    // title_main.2dt uses absolute coordinates relative to (317,232).
    const char* inner="interface\\inventory\\int_window_";
    TitlePanel(this,218,14,68,440,284,"interface\\ifcommon\\bg_tile\\com_bg_tile_b.ddj",true);
    TitlePanel(this,200,12,62,446,294,inner,false);
    TitlePanel(this,212,14,65,441,31,inner,false);
    TitlePanel(this,214,261,121,190,230,"interface\\ifcommon\\bg_tile\\com_bg_tile_d.ddj",true);
    RECT border={257,118,197,234};
    CIFStretchWnd* box=static_cast<CIFStretchWnd*>(CGWnd::CreateWnd(this,&g_CIFStretchWndRuntimeClass,&border,213,0));
    if(box)
    {
        box->LoadFrameTextures(LString("interface\\ifcommon\\com_blacksquare_"));
        box->VirtualHook47(0);
        box->VirtualHook40();
    }
    CIFStatic* strip=Label(130,-34,44,40,273);
    if(strip) strip->SetPrimaryTextureName(LString("interface\\title\\title_maintab_6.ddj"),0,0);
    CIFStatic* bar=Label(204,14,96,442,24);
    if(bar) bar->SetPrimaryTextureName(LString("interface\\title\\title_menubar.ddj"),0,0);
    SetText(L"Title");
    tabs[0]=Button(100,12,40,72,24,L"Title");
    tabs[1]=Button(101,84,40,100,24,L"Achievement");
    Button(120,190,40,50,22,L"Info");
    Button(121,242,40,52,22,L"Link");
    for(int i=0;i<6;++i) filter[i]=Button(102+i,-34,64+i*39,40,40,L"");
    gauge=Label(416,83,71,366,18);
    if(gauge) gauge->SetPrimaryTextureName(LString("interface\\title\\title_gage.ddj"),0,0);
    status=Label(300,14,68,350,22);
    page=Label(301,187,95,54,20);
    clear=Button(108,364,68,88,24,L"Remove Title");
    use=Button(109,258,325,182,24,L"Use");
    LoadVisibility();
    RECT listRect={242,135,16,186},detailRect={439,135,16,161};
    listScroll=static_cast<CIFVerticalScroll*>(CGWnd::CreateWnd(this,&g_CIFVerticalScrollRuntimeClass,&listRect,217,0));
    detailScroll=static_cast<CIFVerticalScroll*>(CGWnd::CreateWnd(this,&g_CIFVerticalScrollRuntimeClass,&detailRect,215,0));
    Button(112,382,40,71,22,L"Refresh");
    for(int i=0;i<ROWS;++i)
    {
        rows[i]=Button(113+i,14,119+i*33,228,34,L"");
        rowIcons[i]=Label(400+i,15,123+i*33,28,28);
        // Decorative overlay must leave the entire row clickable.
        const int noHit[4]={29,0,0,0};
        if(rowIcons[i]) rowIcons[i]->SetHitAdjust(noHit);
    }

    CIFStatic* heading=Label(302,14,95,170,20);
    if(heading) heading->SetText(L"Name");
    heading=Label(303,258,95,182,20);
    if(heading) heading->SetText(L"Description");
    for(int i=0;i<10;++i) lines[i]=Label(310+i,262,122+i*20,175,20);
    adjusting=false;
    AddTimer(751,1000);
    RefreshUI();
    RequestSync();
    return 1;
}
bool CIFTitleWnd::ClosePopup()
{
    for(int i=1;i>=0;--i)
        if(popups[i] && popups[i]->IsVisible()){popups[i]->SetVisible(0);return true;}
    return false;
}
bool CIFTitleWnd::Scroll(int delta,int x,int y)
{
    POINT origin;
    GetPosition(&origin);
    if(x<origin.x+14 || x>=origin.x+455 || y<origin.y+119 || y>=origin.y+351) return false;
    CIFVerticalScroll* bar=x<origin.x+258?listScroll:detailScroll;
    if(bar && delta) bar->SetPos(bar->m_nPos+(delta>0?-1:1));
    return true;
}
void CIFTitleWnd::OnTimer(DWORD id)
{
    if(id!=751){CIFMainFrame::OnTimer(id);return;}
    if(IsVisible() && !tab && selected>=0 && titles[selected].minutes) RefreshUI();
}
void CIFTitleWnd::OnScroll(UINT id)
{
    if(adjusting) return;
    if(id==217 && listScroll)
    {
        first=listScroll->m_nPos;
        selected=-1;
        detailOffset=0;
    }
    if(id==215 && detailScroll) detailOffset=detailScroll->m_nPos;
    RefreshUI();
}
static CIFStatic* PopupLabel(CIFMainFrame* p,int id,int x,int y,int w,int h,const wchar_t* label,const char* tex)
{
    RECT r={x,y,w,h};
    CIFStatic* item=static_cast<CIFStatic*>(CGWnd::CreateWnd(p,&g_CIFStaticRuntimeClass,&r,id,0));
    if(item && tex) item->SetPrimaryTextureName(LString(tex),0,0);
    if(item && label) item->SetText(label);
    return item;
}
void CIFTitleWnd::Popup(bool detail)
{
    if(selected<0) return;
    ClosePopup();
    int index=detail?1:0;
    // Child geometry from title_infopopup.2dt and title_linkpopup.2dt.
    RECT rect={detail?-38:99,detail?50:136,detail?543:269,detail?266:91};
    if(popups[index]) CGWnd::DestroyWnd(popups[index]);
    CIFMainFrame* p=static_cast<CIFMainFrame*>(CGWnd::CreateWnd(this,&g_CIFMainFrameRuntimeClass,&rect,751+index,0));
    popups[index]=p;
    if(!p) return;
    SkinTitleFrame(p);
    if(detail) TitlePanel(p,11,13,42,519,210,"interface\\inventory\\int_window_",false);
    const wchar_t* name=tab?AchievementName(achievements[selected]):TitleName(titles[selected]);
    int cat=tab?achievements[selected].category:titles[selected].category;
    const char* icons[]={"all","quest","unique","match","event"};
    char path[100];
    sprintf_s(path,100,"interface\\title\\title_icon_%s%s.ddj",detail?"":"mini_",icons[cat>=0&&cat<5?cat:0]);
    p->SetText(tab?L"Achievement":L"Title");
    if(!detail)
    {
        PopupLabel(p,10,15,41,38,38,NULL,"interface\\title\\title_iconbox.ddj");
        PopupLabel(p,4,23,49,24,24,NULL,path);
        PopupLabel(p,5,55,40,202,24,name,NULL);
    }
    else
    {
        PopupLabel(p,12,24,55,497,186,NULL,"interface\\title\\title_link_popup.ddj");
        PopupLabel(p,13,32,63,168,168,NULL,path);
        PopupLabel(p,14,209,66,297,17,name,NULL);
        wchar_t text[128];
        int line=0;
        if(tab)
        {
            const Achievement& a=achievements[selected];
            for(int i=0;i<_countof(rules) && line<6;i++)
            {
                const Rule& r=rules[i];
                if(r.achievement!=a.id) continue;
                RuleText(text,128,r);
                PopupLabel(p,20+line,211,92+line*19,292,19,text,NULL);
                ++line;
            }
            if(Lookup(a.reward)) PopupLabel(p,28,211,211,292,20,TitleName(titles[a.reward-1]),NULL);
        }
        else
        {
            const Title& t=titles[selected];
            PopupLabel(p,20,211,92,292,20,cache.owned[t.id]?L"Obtained":L"Not obtained",NULL);
            if(t.opt)
            {
                if(t.opt==544 || t.opt==545) wcscpy_s(text,128,L"Party bonus unavailable");
                else swprintf_s(text,128,L"%s +%d",OptionName(t.opt),t.value);
                PopupLabel(p,21,211,116,292,20,text,NULL);
            }
            if(linked) PopupLabel(p,22,211,140,292,20,AchievementName(achievements[linked-1]),NULL);
        }
    }
    p->SetVisible(1);
}
char CIFTitleWnd::CloseWindow()
{
    if(g_pCGInterface) g_pCGInterface->ToggleTitleWnd(false);
    return 1;
}
bool CIFTitleWnd::IsTitleVisible(bool self)
{
    LoadVisibility();
    return self?showOwn:showOthers;
}
const wchar_t* CIFTitleWnd::VisibilityLabel(bool self)
{
    const wchar_t* key=self?L"UIIT_STT_CHAR_TITLE_SIGN":L"UIIT_STT_OTHER_TITLE_SIGN";
    const LWString* label=g_TextStringManager.GetText(key);
    if(label && !label->empty() && *label!=L"0" && *label!=key) return label->c_str();
    return self?L"Display own title":L"Display titles of others";
}
static void RefreshVisibility(BYTE flags)
{
    showOwn=(flags&1)!=0;showOthers=(flags&2)!=0;
    for(TitleOwners::iterator it=owners.begin();it!=owners.end();++it)
        CIFTitleWnd::RefreshName(it->first);
}
static void SendVisibility(bool seed)
{
    if(!g_pLocalPlayer) return;
    visibilityPending=true;visibilityDirty=false;
    CMsgStreamBuffer msg(SroMacro::Request);
    msg << BYTE(seed?SroMacro::SeedSetting:SroMacro::StoreSetting) << BYTE(SroMacro::Visibility)
        << BYTE((showOwn?1:0)|(showOthers?2:0));
    SendNetMessage(&msg);
}
void CIFTitleWnd::SyncVisibility()
{
    LoadVisibility();
    confirmedVisibility=BYTE((GetPrivateProfileIntA("Title","ShowSelf",1,".\\Title.ini")?1:0) |
                             (GetPrivateProfileIntA("Title","ShowOthers",1,".\\Title.ini")?2:0));
    RefreshVisibility(confirmedVisibility);
    SendVisibility(true);
}
void CIFTitleWnd::ReceiveVisibility(DWORD gid,bool ok,BYTE flags)
{
    if(!g_pLocalPlayer || gid!=g_pLocalPlayer->m_dwGID || !visibilityPending) return;
    visibilityPending=false;
    if(ok && flags<4) confirmedVisibility=flags;
    else ClientLog_Write(CLOG_NET,"TITLE","SQL visibility failed gid=%lu",gid);
    if(visibilityDirty) SendVisibility(false);
    else RefreshVisibility(confirmedVisibility);
}
void CIFTitleWnd::ApplyVisibility(bool self,bool others)
{
    LoadVisibility();
    if(self==showOwn && others==showOthers) return;
    RefreshVisibility(BYTE((self?1:0)|(others?2:0)));
    if(visibilityPending) visibilityDirty=true;
    else SendVisibility(false);
}
static void DraftLink(int tab,int selected)
{
    if(selected<0 || !g_pCGInterface) return;
    CIFChatViewer* chat=static_cast<CIFChatViewer*>(g_pCGInterface->GetChatViewer());
    if(!chat || !chat->GetInputEdit()) return;
    CIFEdit* edit=chat->GetInputEdit();
    const wchar_t* current=edit->GetText();
    LWString draft(current?current:L"");
    if(draft.find(L'[')!=LWString::npos || draft.find(L'<')!=LWString::npos)
    {g_pCGInterface->ShowSystemMessageByType(4,L"Use a separate message for a title link.");return;}
    wchar_t link[96];
    swprintf_s(link,96,L"[%s:%d %.48s]",tab?L"Achievement":L"Title",
        tab?achievements[selected].id:titles[selected].id,
        tab?AchievementName(achievements[selected]):TitleName(titles[selected]));
    if(draft.size()+wcslen(link)>120) return;
    draft.append(link);
    edit->SetText(draft.c_str());
    edit->SetFocusWindow();
}
bool CIFTitleWnd::OpenLink(const wchar_t* text)
{
    if(!text || !g_pCGInterface || !CUIWindowSwitch::Instance().bAchievementTitleSystem) return false;
    const wchar_t* p=wcsstr(text,L"[Title:");
    int mode=p?0:1;
    if(!p) p=wcsstr(text,L"[Achievement:");
    if(!p) return false;
    p+=mode?13:7;
    int id=0;
    while(*p>=L'0' && *p<=L'9' && id<1000) id=id*10+(*p++-L'0');
    if(!id || *p!=L' ' || !wcschr(p,L']')) return false;
    int count=mode?_countof(achievements):_countof(titles);
    for(int i=0;i<count;++i)
    {
        if((mode?achievements[i].id:titles[i].id)!=id) continue;
        g_pCGInterface->ToggleTitleWnd(true);
        CIFTitleWnd* w=static_cast<CIFTitleWnd*>(g_pCGInterface->GetTitleWnd());
        if(!w) return false;
        w->tab=mode;w->summary=false;w->category=0;w->selected=i;w->first=i/ROWS*ROWS;w->detailOffset=0;
        w->RefreshUI();w->Popup(true);
        return true;
    }
    return false;
}
void CIFTitleWnd::OnClick(UINT id)
{
    if(id==120){Popup(false);return;}
    if(id==121){DraftLink(tab,selected);return;}
    ClosePopup();
    detailOffset=0;
    if(id==100 || id==101 || (id>=102 && id<=107) || id==109 || (id>=113 && id<=119))
        summary=id==101 || (id==102 && tab==1);
    if(id==100||id==101){tab=id-100;category=0;first=0;selected=-1;}
    else if(id>=102&&id<=107){category=id-102;first=0;selected=-1;}
    else if(id==108){RequestEquipTitle(0);return;}
    else if(id==109)
    {
        if(!tab && selected>=0 && cache.owned[titles[selected].id])
            RequestEquipTitle(titles[selected].id);
        else if(linked)
        {
            tab=1-tab;category=0;selected=linked-1;first=selected/ROWS*ROWS;
        }
    }
    else if(id==112){RequestSync();return;}
    else if(id>=113 && id<113+ROWS && visible[id-113]>=0) selected=visible[id-113];
    RefreshUI();
}
void CIFTitleWnd::RefreshUI()
{
    wchar_t buf[160];
    int completed=0;
    for(int i=0;i<_countof(achievements);++i) if(cache.state[achievements[i].id]==2) ++completed;
    const Title* active=Lookup(cache.active);
    if(tab) swprintf_s(buf,160,L"Completed  %d / %d   (%d%%)",completed,(int)_countof(achievements),100*completed/(int)_countof(achievements));
    else swprintf_s(buf,160,L"Current Title   %.100s",active?TitleName(*active):L"No Title in Use");
    if(gauge)
    {
        gauge->SetVisible(tab && completed>0);
        if(tab && completed) gauge->SetExtentAlias(366*completed/(int)_countof(achievements),18);
    }
    if(status) status->SetText(buf);
    if(clear){clear->SetVisible(!tab);clear->SetEnabled(active!=NULL);}
    for(int i=0;i<2;i++) if(tabs[i]) tabs[i]->SetEnabled(i!=tab);
    // CIFWnd draws its front colour over the texture, not as a texture tint.
    for(int i=0;i<6;i++) if(filter[i]) filter[i]->SetFrontColor(i==category?0:0x30000000);
    swprintf_s(buf,160,L"%s  -  %s",tab?L"Achievement":L"Title",summary?L"Summary":categories[category]);
    SetText(buf);
    total=0;linked=0;
    int count=tab?(int)_countof(achievements):(int)_countof(titles);
    if(!category && first+ROWS>count) first=count>ROWS?count-ROWS:0;
    for(int i=0;i<ROWS;i++) visible[i]=-1;
    for(int i=0;i<(tab?(int)_countof(achievements):(int)_countof(titles));++i)
    {
        int cat=tab?achievements[i].category:titles[i].category;
        if(category && cat!=category-1) continue;
        if(total>=first && total<first+ROWS) visible[total-first]=i;
        ++total;
    }
    if(selected<0) selected=visible[0];
    adjusting=true;
    if(listScroll)
    {
        int limit=total>ROWS?total-ROWS:0;
        if(listScroll->m_nMax!=limit) listScroll->SetRange(0,limit,1);
        if(listScroll->m_nPos!=first) listScroll->SetPos(first);
    }
    adjusting=false;
    for(int j=0;j<ROWS;j++)
    {
        if(rowIcons[j]) rowIcons[j]->SetVisible(rows[j]!=NULL && visible[j]>=0);
        if(!rows[j]) continue;
        int i=visible[j];
        rows[j]->SetVisible(i>=0);
        if(i<0) continue;
        int id=tab?achievements[i].id:titles[i].id;
        if(rowIcons[j])
        {
            static const char* icons[]={"all","quest","unique","match","event"};
            int cat=tab?achievements[i].category:titles[i].category;
            bool obtained=tab?cache.state[id]==2:cache.owned[id];
            char path[100];
            sprintf_s(path,100,"interface\\title\\title_icon_mini_%s%s.ddj",
                icons[cat>=0 && cat<5?cat:0],obtained?"":"_gray");
            rowIcons[j]->SetPrimaryTextureName(LString(path),0,0);
        }
        rows[j]->SetFrontColor(i==selected?0x40c49a43:0);
        swprintf_s(buf,160,L"%s%.29s",!tab && cache.active==id?L"* ":L"",tab?AchievementName(achievements[i]):TitleName(titles[i]));
        rows[j]->SetText(buf);
    }
    swprintf_s(buf,160,L"%d / %d",total?first+1:0,total);
    if(page) page->SetText(buf);
    for(int i=0;i<10;++i) if(lines[i]) lines[i]->SetText(L"");
    if(use){use->SetEnabled(true);use->SetVisible(0);}
    int limit=0;
    if(tab && !summary && selected>=0)
    {
        int n=0;
        for(int j=0;j<_countof(rules);++j) if(rules[j].achievement==achievements[selected].id) ++n;
        limit=n>5?n-5:0;
    }
    if(detailOffset>limit) detailOffset=limit;
    adjusting=true;
    if(detailScroll)
    {
        if(detailScroll->m_nMax!=limit) detailScroll->SetRange(0,limit,1);
        if(detailScroll->m_nPos!=detailOffset) detailScroll->SetPos(detailOffset);
    }
    adjusting=false;
    if(tab && summary)
    {
        if(lines[0]) lines[0]->SetText(L"Achievements Summary");
        for(int c=0;c<5;++c)
        {
            int done=0,all=0;
            for(int k=0;k<_countof(achievements);++k)
                if(achievements[k].category==c){++all;if(cache.state[achievements[k].id]==2) ++done;}
            swprintf_s(buf,160,L"%s  %d / %d",categories[c+1],done,all);
            if(lines[c+2]) lines[c+2]->SetText(buf);
        }
        return;
    }
    if(selected<0) return;
    if(tab)
    {
        const Achievement& a=achievements[selected];
        if(lines[0]) lines[0]->SetText(AchievementName(a));
        swprintf_s(buf,160,L"Lv %d   %s",a.level,cache.state[a.id]==2?L"Completed":(a.id==91||a.id==92)?L"Unavailable":cache.state[a.id]==1?L"In progress":L"Locked");
        if(lines[1]) lines[1]->SetText(buf);
        int line=3,skip=detailOffset;
        if(lines[2]) lines[2]->SetText(L"Requirements");
        for(int j=0;j<_countof(rules) && line<8;j++)
        {
            const Rule& r=rules[j];
            if(r.achievement!=a.id) continue;
            if(skip){--skip;continue;}
            RuleText(buf,160,r);
            if(lines[line]) lines[line]->SetText(buf);
            ++line;
        }
        linked=a.reward;
        if(lines[9]) lines[9]->SetText(linked?L"Reward":L"No title reward");
        if(use && Lookup(linked)){use->SetText(TitleName(titles[linked-1]));use->SetVisible(1);}
    }
    else
    {
        const Title& t=titles[selected];
        if(lines[0]) lines[0]->SetText(TitleName(t));
        if(lines[1]) lines[1]->SetText(cache.owned[t.id]?L"Obtained":L"Not obtained");
        if(t.minutes)
        {
            DWORD elapsed=(GetTickCount()-cache.stamp[t.id])/1000;
            if(cache.owned[t.id]) swprintf_s(buf,160,L"Remaining  %u min",cache.time[t.id]>elapsed?(cache.time[t.id]-elapsed+59)/60:0);
            else swprintf_s(buf,160,L"Duration  %d min",t.minutes);
        }
        else wcscpy_s(buf,160,L"Permanent");
        if(lines[2]) lines[2]->SetText(buf);
        if(t.opt && lines[3])
        {
            if(t.opt==544 || t.opt==545) wcscpy_s(buf,160,L"Party bonus unavailable");
            else swprintf_s(buf,160,L"%s +%d",OptionName(t.opt),t.value);
            lines[3]->SetText(buf);
        }
        for(int i=0;i<_countof(achievements);++i) if(achievements[i].reward==t.id) linked=i+1;
        if(lines[5]) lines[5]->SetText(linked?L"Related Achievement":L"Other acquisition");
        if(linked && lines[6]) lines[6]->SetText(AchievementName(achievements[linked-1]));
        if(use)
        {
            use->SetVisible(cache.owned[t.id]||linked);
            use->SetText(cache.owned[t.id]?L"Use title":L"View achievement");
            use->SetEnabled(cache.active!=t.id);
        }
    }
}
static void SendTitle(BYTE op,DWORD id)
{
    if(!CUIWindowSwitch::Instance().bAchievementTitleSystem || !BeginNetRequest(T::OpcodeReq,FALSE)) return;
    CMsgStreamBuffer msg(T::OpcodeReq);
    msg.BeginWrite();msg<<op;if(op)msg<<id;msg.BeginRead();SendNetMessage(&msg);
}
void CIFTitleWnd::RequestSync(){SendTitle(0,0);}
void CIFTitleWnd::RequestEquipTitle(DWORD id){SendTitle(1,id);}
void CIFTitleWnd::ApplyName(CIGIDObject* obj,DWORD id)
{
    if(!obj || !obj->IsKindOf(&g_CICUserRuntimeClass)) return;
    CICUser* user=static_cast<CICUser*>(obj);
    if(id && !Lookup(id)) return;
    LoadVisibility();
    if(id) owners[obj]=id;
    else owners.erase(obj);
    RefreshName(user);
}
BYTE ClientVipTier(CIGIDObject* obj)
{
    VipOwners::iterator it=vipOwners.find(obj);
    return it==vipOwners.end()?0:it->second;
}
void ApplyVipStatus(DWORD gid,BYTE tier)
{
    bool own=gid==g_dwLocalPlayerGID;
    CIGIDObject* obj=own && g_pLocalPlayer?g_pLocalPlayer:CIGIDObject::GetGidObject(gid);
    if(!obj || !obj->IsKindOf(&g_CICUserRuntimeClass) || obj->m_dwGID!=gid)return;
    if(tier)vipOwners[obj]=tier;
    else vipOwners.erase(obj);
    CIFTitleWnd::RefreshName(obj);
    if(own && g_pCGInterface)
    {
        CIFWnd* wnd=g_pCGInterface->m_windows.FindValueByKey(22,false);
        if(wnd && wnd->IsKindOf(&g_CIFMagicStateBoardRuntimeClass))
            static_cast<CIFMagicStateBoard*>(wnd)->SetVipTier(tier);
        ClientLog_Write(CLOG_NET,"VIP","gid=%lu tier=%u",gid,(unsigned)tier);
    }
}
static bool FormatAchievement(CIGIDObject* obj,LWString& label)
{
    TitleOwners::iterator it=owners.find(obj);
    if(it==owners.end() || !CIFTitleWnd::IsTitleVisible(obj==g_pLocalPlayer)) return false;
    const Title* t=Lookup(it->second);
    if(!t || static_cast<CICUser*>(obj)->GetObjectKind()!=CICharactor::KIND_DEFAULT) return false;
    return ComposeTitle(TitlePattern(*t),obj->m_strName.c_str(),label) ||
           ComposeTitle(t->name,obj->m_strName.c_str(),label);
}
bool CIFTitleWnd::FormatName(CIGIDObject* obj,LWString& label)
{
    bool visible=FormatAchievement(obj,label);
    VipOwners::iterator it=vipOwners.find(obj);
    if(it==vipOwners.end() || it->second==VipBuff::Iron || static_cast<CICUser*>(obj)->GetObjectKind()!=CICharactor::KIND_DEFAULT)return visible;
    if(!visible)label=obj->m_strName;
    LWString badge(L"[");
    badge+=VipBuff::Name(it->second);
    badge+=L"] ";
    label=badge+label;
    return true;
}
void CIFTitleWnd::RefreshName(CIGIDObject* obj)
{
    if(!obj || !obj->IsKindOf(&g_CICUserRuntimeClass)) return;
    CICUser* user=static_cast<CICUser*>(obj);
    LWString label;
    bool visible=FormatName(user,label);
    if(!visible)
    {
        if(!user->m_strName.empty() && user->GetObjectKind()!=CICharactor::KIND_DEFAULT) label+=L'*';
        label.append(user->m_strName);
    }
    user->m_nameFont.SetTextWithDefaultFont(&label);
    TitleOwners::iterator it=owners.find(obj);
    ClientLog_Write(CLOG_NET,"TITLE","local=%d active=%lu kind=%d visible=%d hwan=%d",
        user==g_pLocalPlayer,it==owners.end()?0UL:it->second,(int)user->GetObjectKind(),visible,!user->m_strTitle.empty());
}
void CIFTitleWnd::Forget(CIGIDObject* obj)
{
    owners.erase(obj);
    vipOwners.erase(obj);
}
void CIFTitleWnd::HandleServerAnswer(CMsgStreamBuffer* msg)
{
    if(!msg) return;
    Reader reader={msg};
    if(msg->m_wMsgID==T::Active)
    {
        BYTE result=0;DWORD gid,id;
        if(!reader.Read(result)||result!=1)
        {
            msg->SkipRemaining();
            if(g_pCGInterface) g_pCGInterface->ShowSystemMessageByType(4,L"Title unavailable.");
            return;
        }
        if(!reader.Read(gid)||!reader.Read(id)||!reader.End()||(id&&!Lookup(id))){msg->SkipRemaining();return;}
        if(gid==g_dwLocalPlayerGID) cache.active=id;
        ApplyName(gid==g_dwLocalPlayerGID && g_pLocalPlayer?g_pLocalPlayer:CIGIDObject::GetGidObject(gid),id);
    }
    else
    {
        TitleCache next=cache;
        if(!Parse(reader,next)){msg->SkipRemaining();return;}
        if(msg->m_wMsgID==T::Progress && cache.loaded && g_pCGInterface)
        {
            for(int i=0;i<_countof(achievements);i++)
            {
                int id=achievements[i].id;
                if(next.state[id]==2 && cache.state[id]!=2)
                {
                    wchar_t text[140];swprintf_s(text,140,L"Achievement complete: %.110s",AchievementName(achievements[i]));
                    g_pCGInterface->ShowSystemMessageByType(4,text);
                }
            }
        }
        if(cache.active && !next.active) ApplyName(g_pLocalPlayer,0);
        cache=next;
    }
    if(g_pCGInterface)
    {
        CIFTitleWnd* w=static_cast<CIFTitleWnd*>(g_pCGInterface->GetTitleWnd());
        if(w) w->RefreshUI();
    }
}
void CIFTitleWnd::ClearCache(){visibilityPending=visibilityDirty=false;owners.clear();vipOwners.clear();memset(&cache,0,sizeof(cache));}

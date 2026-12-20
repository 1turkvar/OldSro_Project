#include "CIFCommunity.h"
#include "OldGuildAccess.h"
#include "CNIFAllianceGuild.h"
#include "CNIFHostileGuild.h"
#include "CNIFGuildWar.h"
#include "CNIFFriendWnd.h"
#include "CNIFBlockWnd.h"
#include "CNIFLetter.h"
#include "CNIFLetterSlot.h"
#include "CNIFMultiLetter.h"
#include "CNIFScrollBar.h"
#include "CNIFButton.h"
#include "SAllianceGuild.h"
#include "SHostileGuildInfo.h"
#include "SFriend.h"
#include "CGlobalDataManager.h"
#include "Data/CCharacterData.h"
#include "CIFStatic.h"
#include "CIFBarWnd.h"
#include "SStoredEntry.h"
#include "CInterfaceNetSender.h"
#include "CGInterface.h"
#include "CNIFGuildWnd.h"
#include "CNIFGuildGrantPow.h"
#include "CIFCheckBox.h"
#include "CIFEdit.h"
#include "CNIFEdit.h"
#include "CIFGuildPointUp.h"
#include "CIFGuildPositionGrant.h"
#include "CNIFStatic.h"
#include "CNIFGauge.h"
#include "CIFGuildNotifyContents.h"
#include "CIFSelectableArea.h"
#include "CIFGauge.h"
#include "CIFButton.h"
#include "CIFMessageBox.h"
#include "CMessageBoxManager.h"
#include "CIF_NPCWindow.h"
#include "CGFXMainFrame.h"
#include "CRuntimeClassRegistry.h"
#include "CTextStringManager.h"
#include "ClientLog.h"
#include <stdio.h>
#include "SGWndRuntimeClass.h"
#include "EngineCommon/MemPoolManager.h"        // MemCacheAlloc / MemCacheFree
#include <new>                                  // placement new

// --- runtime-class record ---
// 0xEEB260 (registered at 0xD6E870): "CIFCommunity", sizeof 0x7BC, base CIFMainFrame.
SGWndRuntimeClass g_CIFCommunityRuntimeClass("CIFCommunity", CIFCommunity::CreateObject, CIFCommunity::DestroyObject,
                                   &g_CIFMainFrameRuntimeClass, sizeof(CIFCommunity), 0);

// 0xDAF910: the CIFCommunity message map, walked by CObjChild::DispatchMessageToHandlers.
BEGIN_MSGMAP(CIFCommunity, CIFMainFrame)
    MSGMAP_ENTRY(0x1, 0x0, 1000, 1299, MSGSIG_V, CIFCommunity::OnGuildClick)
    MSGMAP_ENTRY(0x1, 0x0, 45, 45, MSGSIG_V, CIFCommunity::OnGuildClick)
    MSGMAP_ENTRY(0x1, 0x0, 61, 62, MSGSIG_V, CIFCommunity::OnGuildClick)
    MSGMAP_ENTRY(0x1, 0x0, 101, 106, MSGSIG_V, CIFCommunity::OnGuildClick)
    MSGMAP_ENTRY(0x1, 0x0, 121, 124, MSGSIG_V, CIFCommunity::OnGuildClick)
    MSGMAP_ENTRY(0x1, 0x0, 126, 126, MSGSIG_V, CIFCommunity::OnGuildClick)
    MSGMAP_ENTRY(0x1, 0x0, 800, 805, MSGSIG_V, CIFCommunity::OnGuildClick)
    MSGMAP_ENTRY(0x1, 0x0, 810, 811, MSGSIG_V, CIFCommunity::OnGuildClick)
    MSGMAP_ENTRY(0x1, 0x0, 820, 849, MSGSIG_V, CIFCommunity::OnGuildClick)
END_MSGMAP()

// 0x707AA0
CIFCommunity::CIFCommunity()   // : CIFMainFrame() (0x816F20)
{
}

// 0x707AD0: ~CIFMainFrame (0x816F60).
CIFCommunity::~CIFCommunity()
{
}

// 0x707B20
CIFCommunity* CIFCommunity::CreateObject()
{
    void* pBlock = MemCacheAlloc(sizeof(CIFCommunity));
    if ( !pBlock )
        return NULL;
    return new (pBlock) CIFCommunity();
}

// 0x707A70
void CIFCommunity::DestroyObject(CIFCommunity* pObject)
{
    // The original calls the scalar deleting destructor (slot 2) with flags 1.
    if ( pObject )
    {
        pObject->~CIFCommunity();
        MemCacheFree(pObject);
    }
}

// slot 0 (0x707AC0)
void* CIFCommunity::GetClassMetadataAddress()
{
    return &g_CIFCommunityRuntimeClass;
}

// slot 1 (0x707B10): the dword at record+0x0C.
int CIFCommunity::GetClassMetadataValue()
{
    return (int)g_CIFCommunityRuntimeClass.pParent;
}

// slot 3 (0x707A90)
void* CIFCommunity::GetSharedDispatchMetadata()
{
    return &g_CIFCommunityMessageMap;
}

// slot 10 (0x707AF0)
char CIFCommunity::OnCreate(int nParam)
{
    CIFMainFrame::OnCreate(nParam);
    return 1;
}

class ClassicPages
{
    CIFWnd* pages[6];
    CIFWnd* relations[2];
    CIFWnd* body;
    int sub,offset,contribution,mode;
    DWORD refreshAt,selectedMail,mailTime;
    LWString mailSender;
    DWORD keys[11],times[11];
    LWString names[11];
    bool mailSelected;
    bool Build(CIFWnd* parent,int tab);
    void Update(CNIFGuildWnd* owner);
    void Action(int id,CNIFGuildWnd* owner);
public:
    OldGuild::LetterKey pending,removing;
    LWString pendingSender,removingSender;
    DWORD reader,deleteBox;
    int active;
    ClassicPages():body(NULL),sub(0),offset(0),contribution(0),mode(0),refreshAt(0),
        selectedMail(0),mailTime(0),mailSelected(false),reader(0),deleteBox(0),active(0)
    {ZeroMemory(pages,sizeof(pages));ZeroMemory(relations,sizeof(relations));}
    bool Show(CIFWnd* guild,int tab,CNIFGuildWnd* owner);
    void Click(int id,CNIFGuildWnd* owner);
    void Tick(CNIFGuildWnd* owner);
    void Wheel(int delta,int y,CNIFGuildWnd* owner);
};

// Frame 23 remains a CIFMainFrame. Store view state on its owned child, never on NIF 176.
class CIFGuild : public CIFWnd
{
public:
    ClassicPages classic;
    bool ready,dirty;
    int first;
    DWORD guild,ids[OldGuild::Rows];
    CIFButton* cells[OldGuild::Rows][5];
    CIFButton* prev;
    CIFButton* next;
    CIFGuildNotifyContents* notice;
    CIFGuild():ready(false),dirty(true),first(0),guild(0),prev(NULL),next(NULL),notice(NULL)
    {
        ZeroMemory(ids,sizeof(ids));
        ZeroMemory(cells,sizeof(cells));
    }
    static CIFGuild* CreateObject()
    {
        void* p=MemCacheAlloc(sizeof(CIFGuild));
        return p ? new (p) CIFGuild() : NULL;
    }
    static void DestroyObject(CIFGuild* p)
    {
        if(p){p->~CIFGuild();MemCacheFree(p);}
    }
    virtual void* GetClassMetadataAddress();
    virtual int GetClassMetadataValue(){return (int)&g_CIFWndRuntimeClass;}
    CIFWnd* Item(int id){return m_resource.FindValueByKey(id,true);}
    bool Build();
    void Refresh(CNIFGuildWnd* owner);
    void Click(int id,CNIFGuildWnd* owner);
};
static SGWndRuntimeClass s_guildClass("CIFGuild", CIFGuild::CreateObject,CIFGuild::DestroyObject,
                                     &g_CIFWndRuntimeClass,sizeof(CIFGuild),0);
void* CIFGuild::GetClassMetadataAddress(){return &s_guildClass;}

namespace
{
    CIFGuild* Panel(CIFCommunity* frame)
    {
        CIFWnd* child=frame ? frame->m_resource.FindValueByKey(10,false) : NULL;
        return child && child->IsKindOf(&s_guildClass) ? static_cast<CIFGuild*>(child) : NULL;
    }

    CIFButton* GuildButton(CGWnd* parent,int id,int x,int y,int width,int height,const wchar_t* text)
    {
        RECT rc={x,y,width,height};
        CIFButton* b=static_cast<CIFButton*>(CGWnd::CreateWnd(parent,&g_CIFButtonRuntimeClass,&rc,id,0));
        if(!b) return NULL;
        b->SetFontHandle(g_pMainFrame->GetFontHandle(0));
        b->SetLayoutValue1(1);
        b->SetLayoutValue2(0);
        if(id<820) b->SetPrimaryTextureName(LString("interface\\ifcommon\\com_button.ddj"),0,0);
        b->SetText(text);
        return b;
    }
}

#include "OldGuildPages.inl"

bool CIFGuild::Build()
{
    m_resource.SetResourceNameAndHash("resinfo\\ifguild.txt");
    CIRMGroup* group=m_resource.m_pGroup;
    if(!group) return false;
    static const char* sections[]={"Create","GuildInfo","NotifySubBox","MemberView","Command","SortBtn","NotifyContents"};
    // The resource loader assumes all factories exist. Check them before constructing a single section.
    for(int i=0;i<_countof(sections);++i)
    {
        CIRMGroup::iterator it=group->find(LString(sections[i]));
        if(it==group->end() || !it->second) return false;
        for(CIRMResourceList::iterator j=it->second->begin();j!=it->second->end();++j)
        {
            if(!*j) return false;
            SGWndRuntimeClass* type=g_RuntimeClassRegistry.FindClass((*j)->m_strClassName);
            if(!type || !SGWndRuntimeClass::IsDerivedFrom(type,&g_CIFWndRuntimeClass)) return false;
        }
    }
    for(int i=0;i<_countof(sections)-1;++i)
        if(!m_resource.CreateControlsFromLayout(LString(sections[i]),this)) return false;
    const int required[]={1,2,3,31,32,80,81,38,39,40,41,42,43,44,45,61,62,63,82,101,102,103,104,105,106,121,122,123,124,126};
    for(int i=0;i<_countof(required);++i) if(!Item(required[i])) return false;
    if(!Item(32)->IsKindOf(&g_CIFGaugeRuntimeClass) || !Item(61)->IsKindOf(&g_CIFSelectableAreaRuntimeClass)) return false;
    // The classic layout mixes zero-sized (native DDJ) and explicit rectangles.
    // The installed header is 588 px wide, while frame 2 is only 440 px.
    for(int cmd=101;cmd<=106;++cmd)
        if(!Item(cmd)->IsKindOf(&g_CIFButtonRuntimeClass)) return false;
    POINT origin;
    GetPosition(&origin);
    Item(3)->SetExtent(440,99);
    Item(31)->SetExtent(290,28);
    Item(1)->MoveTo(origin.x+12,origin.y+109);
    Item(1)->SetExtent(428,199);
    Item(80)->MoveTo(origin.x+347,origin.y+139);
    Item(80)->SetExtent(94,165);
    Item(81)->m_dwBackColor=0xFF101010;
    Item(123)->SetText(g_TextStringManager.GetText(L"UIIT_STT_GUILD_POSITION")->c_str());
    Item(82)->SetVisible(0);
    Item(40)->SetVisible(0);
    Item(63)->SetVisible(0);
    CIFSelectableArea* title=static_cast<CIFSelectableArea*>(Item(61));
    title->SetStateTextures(LString("interface\\guild\\gil_windo02_on.ddj"),
                            LString("interface\\guild\\gil_windo02_off.ddj"),LString());
    title->SetSelected(0);
    // Both name and role occupy the same slot in the resource. Keep both reachable.
    Item(106)->MoveTo(origin.x+353,origin.y+277);
    Item(106)->SetText(g_TextStringManager.GetText(L"UIIT_STT_GUILD_POSITION")->c_str());
    const int x[]={18,39,170,211,261};
    const int width[]={21,131,41,50,65};
    for(int row=0;row<OldGuild::Rows;++row)
        for(int col=0;col<5;++col)
        {
            cells[row][col]=GuildButton(this,820+row*5+col,x[col],163+row*19,width[col],19,L"");
            if(!cells[row][col]) return false;
        }
    prev=GuildButton(this,810,21,280,69,22,L"<");
    next=GuildButton(this,811,255,280,69,22,L">");
    if(!prev || !next || !m_resource.CreateControlsFromLayout(LString("NotifyContents"),this)) return false;
    if(!Item(140) || !Item(140)->IsKindOf(&g_CIFGuildNotifyContentsRuntimeClass)) return false;
    notice=static_cast<CIFGuildNotifyContents*>(Item(140));
    notice->SetVisible(0);
    static const wchar_t* labels[]={L"UIIT_STT_GUILD_INFO",L"UIIT_CTL_GUILD_RESPECT",
        L"UIIT_CTL_WARSIT_WARSITUATION",L"UIIT_CTL_FRIEND",L"UIIT_STT_BLOCKMAN_BLOCK",L"UIIT_CTL_LETTER"};
    for(int tab=0;tab<6;++tab)
    {
        RECT rc={12+tab*75,36,75,24};
        CIFSelectableArea* area=static_cast<CIFSelectableArea*>(
            CGWnd::CreateWnd(GetParent(),&g_CIFSelectableAreaRuntimeClass,&rc,800+tab,0));
        if(!area) return false;
        area->SetFontHandle(g_pMainFrame->GetFontHandle(0));
        area->SetLayoutValue1(1);
        area->SetLayoutValue2(0);
        area->SetStateTextures(LString("interface\\ifcommon\\com_long_tab_on.ddj"),
                               LString("interface\\ifcommon\\com_long_tab_off.ddj"),LString());
        area->SetText(g_TextStringManager.GetText(labels[tab])->c_str());
        area->SetSelected(tab==0);
    }
    ready=true;
    return true;
}

void CIFGuild::Refresh(CNIFGuildWnd* owner)
{
    if(!owner || !ready) return;
    dirty=false;
    const OldGuild::Member me=OldGuild::Local();
    const SGuildInfo* info=g_charDependentData.GetGuild();
    if(me.guild!=guild)
    {
        first=0;
        guild=me.guild;
        notice->SetVisible(0);
        owner->SelectGuildUser(0);
    }
    if(!OldGuild::Exists(owner->m_dwSelectedMemberId)) owner->SelectGuildUser(0);
    const DWORD selected=owner->m_dwSelectedMemberId;
    const int textIds[]={38,39,41,42,43,44};
    CNIFStatic* fields[]={owner->m_pGuildName,owner->m_pLevel,owner->m_pMasterName,
                          owner->m_pMemberCount,owner->m_pPointPercent,owner->m_pGuildPoints};
    for(int i=0;i<_countof(fields);++i)
        Item(textIds[i])->SetText(guild && fields[i] ? fields[i]->GetText() : L"");
    CIFGauge* gauge=static_cast<CIFGauge*>(Item(32));
    gauge->m_fTarget=gauge->m_fCurrent=guild && owner->m_pPointGauge ? owner->m_pPointGauge->m_fTarget : 0;
    Item(61)->SetText(guild && !info->strNoticeTitle.empty() ? info->strNoticeTitle.c_str() :
                       g_TextStringManager.GetText(L"UIIT_MSG_GUILD_COMMON_NOTEXIST")->c_str());
    if(!guild) notice->SetVisible(0);
    else if(notice->IsVisible()) notice->SetNoticeText(&info->strNoticeText);
    static_cast<CIFSelectableArea*>(Item(61))->SetSelected(notice->IsVisible());
    Item(61)->SetEnabled(guild!=0);
    const bool edit=me.Allows(OldGuild::Notice,0,false);
    Item(62)->SetEnabled(edit);
    Item(62)->SetFrontColor(edit?0:0x80000000);
    Item(45)->SetEnabled(guild!=0);
    Item(45)->SetFrontColor(guild?0:0x80000000);
    for(int i=101;i<=106;++i)
    {
        // CGWnd::SetEnabled controls routing. CIFButton also selects the disabled skin.
        CIFButton* button=static_cast<CIFButton*>(Item(i));
        const bool enabled=me.Allows(i,selected,selected!=0);
        button->SetVisible(1);
        button->CGWnd::SetEnabled(enabled);
        button->SetEnabled(enabled);
    }
    if(guild)
        Item(OldGuild::Grant)->SetText(g_TextStringManager.GetText(
            me.master ? L"UIIT_CTL_GUILD_UNION_CHAT_GRANT" : L"UIIT_CTL_GUILD_UNION_CHAT_CONFIRM")->c_str());
    if(!guild) Item(38)->SetText(g_TextStringManager.GetText(L"UIIT_STT_NO_GUILD")->c_str());
    if(guild) static_cast<CIFStatic*>(Item(39))->SetTextFormatted(L"%u",(unsigned)me.level);
    const wchar_t* header=owner->m_byNameColumn==1?L"UIIT_STT_TITLE":
        owner->m_byNameColumn==2?L"UIIT_STT_GUILD_POSITION":L"UIIT_STT_GUILDSMAN";
    Item(121)->SetText(g_TextStringManager.GetText(header)->c_str());
    const int count=guild ? (int)owner->m_vecSortedMemberIds.size() : 0;
    first=OldGuild::Page(first,count);
    prev->SetEnabled(first>0);
    next->SetEnabled(first+OldGuild::Rows<count);
    for(int row=0;row<OldGuild::Rows;++row)
    {
        const int at=first+row;
        DWORD id=at<count ? owner->m_vecSortedMemberIds[at] : 0;
        const SGuildMember* member=id ? g_charDependentData.FindGuildMember(id) : NULL;
        ids[row]=member?id:0;
        for(int col=0;col<5;++col)
        {
            cells[row][col]->SetVisible(member!=NULL);
            cells[row][col]->m_fontTexture.SetAllColorSlots(id==selected ? 0xFFFFDB75 : 0xFFFFFFFF);
        }
        if(!member) continue;
        cells[row][0]->SetText(id==selected?L">":member->byStatus?L"-":L"+");
        const LWString& name=owner->m_byNameColumn==1 ? member->strNickName :
            owner->m_byNameColumn==2 ? member->strSiegeAuthority : member->strName;
        cells[row][1]->SetText(name.empty()?L"-":name.c_str());
        cells[row][2]->SetTextFormatted(L"%u",(unsigned)member->byLevel);
        const wchar_t* role=member->byPosition==0 ? L"UIIT_STT_LEADER" :
            member->byPosition==5 ? L"UIIT_STT_GUILD_STAFF" : L"UIIT_STT_GUILDSMAN";
        cells[row][3]->SetText(g_TextStringManager.GetText(role)->c_str());
        cells[row][4]->SetTextFormatted(L"%lu",member->dw28);
    }
}

void CIFGuild::Click(int id,CNIFGuildWnd* owner)
{
    if(!ready || !owner || owner->m_pMsgBox || !g_pLocalPlayer || ClassicChild(CIFCommunity::Current())) return;
    if(id>=800 && id<=805)
    {
        notice->SetVisible(0);
        if(!classic.Show(this,id-800,owner))
            ClientLog_Write(CLOG_WARN,"OldGuild","Classic tab unavailable id=%d",id);
        dirty=true;
        return;
    }
    if(classic.active){classic.Click(id,owner);return;}
    OldGuild::Member me=OldGuild::Local();
    if(!me.guild || me.guild!=guild || owner->m_pMsgBox) return;
    if(id==61)
    {
        notice->SetVisible(!notice->IsVisible());
        if(notice->IsVisible()) notice->RequestTailReorder();
        Refresh(owner);
        return;
    }
    if(notice->IsVisible() && id!=62) return;
    if(id>=820 && id<820+OldGuild::Rows*5)
    {
        DWORD target=ids[(id-820)/5];
        if(OldGuild::Exists(target)) owner->SelectGuildUser(target);
        dirty=true;
        return;
    }
    if(id==810 || id==811)
    {
        first+=id==810?-OldGuild::Rows:OldGuild::Rows;
        Refresh(owner);
        return;
    }
    if(id>=121 && id<=124)
    {
        first=0;
        owner->SortMemberList((BYTE)(id-121));
        Refresh(owner);
        return;
    }
    if(id==126){owner->OnNameColumnClicked();dirty=true;return;}
    const DWORD target=owner->m_dwSelectedMemberId;
    if(!me.Allows(id,target,OldGuild::Exists(target))) return;
    if(id==OldGuild::Notice){owner->OpenNoticeWriteWnd();return;}
    if(id==OldGuild::Points){owner->OpenGuildPointUpWnd();return;}
    if(id==OldGuild::Grant){OpenClassicRights(owner);return;}
    if(id==OldGuild::Leave)
    {
        CIF_NPCWindow* npc=static_cast<CIF_NPCWindow*>(g_pCGInterface->GetNpcWindow());
        if(!npc || !npc->IsVisible() || !npc->GetNpcUniqueId() ||
           npc->GetNpcUniqueId()!=g_pCGInterface->GetSelectedObjectId())
        {
            g_pCGInterface->ShowSystemMessageByType(0,L"Talk to the Guild Manager to leave your guild.");
            return;
        }
        CIFMessageBox* box=g_pCGInterface->GetMessageBoxManager()->CreateMessageBox(
            g_pCGInterface,CIFMessageBox::MSGBOX_GUILD_SECESSION,0,npc->GetNpcUniqueId(),LWString(L""));
        if(box){box->SetParam("ClassicGuild",guild);box->SetParam("ClassicSelf",me.self);}
        return;
    }
    owner->RunMemberAction(id<=103?id-101:id-102);
}

CIFCommunity* CIFCommunity::Current()
{
    if(!g_pCGInterface || !CUIWindowSwitch::Instance().bOldGuild) return NULL;
    CIFWnd* frame=g_pCGInterface->m_windows.FindValueByKey(23,true);
    return frame && frame->IsKindOf(&g_CIFCommunityRuntimeClass) ? static_cast<CIFCommunity*>(frame) : NULL;
}

void CIFCommunity::HideClassic()
{
    CIFCommunity* frame=Current();
    if(frame && frame->IsVisible()) frame->SetVisible(0);
}

void CIFCommunity::InvalidateGuild()
{
    CIFGuild* panel=Panel(Current());
    if(panel) panel->dirty=true;
}

bool CIFCommunity::ShowingClassicPage(int tab)
{
    CIFCommunity* frame=Current();
    CIFGuild* p=Panel(frame);
    return p && frame->IsVisible() && p->ready && p->classic.active==tab;
}

bool CIFCommunity::ToggleClassic(int tab,bool forceOpen)
{
    CIFCommunity* frame=Current();
    CNIFGuildWnd* owner=CNIFGuildWnd::Controller();
    if(!frame || !owner || !g_pLocalPlayer) return false;
    if(frame->IsVisible() && (ClassicChild(frame) || owner->m_pMsgBox))return true;
    if(frame->IsVisible() && !forceOpen){frame->SetVisible(0);return true;}
    if(owner->IsVisible()) owner->SetVisible(0);
    if(owner->m_pMsgBox) return false;
    CIFGuild* panel=Panel(frame);
    if(!panel)
    {
        if(frame->m_resource.FindValueByKey(10,false)) return false;
        RECT rc={13,61,451,320};
        panel=static_cast<CIFGuild*>(CGWnd::CreateWnd(frame,&s_guildClass,&rc,10,0));
        if(!panel) return false;
        frame->m_resource.m_interfacemap[10]=panel;
        if(!panel->Build())
        {
            ClientLog_Write(CLOG_WARN,"OldGuild","Cannot build resinfo\\ifguild.txt. Using res_ui\\guild.2dt.");
            return false;
        }
    }
    if(!panel->ready) return false;
    owner->RefreshGuildPanels();
    panel->notice->SetVisible(0);
    panel->Refresh(owner);
    if(!panel->classic.Show(panel,tab,owner)) return false;
    frame->SetVisible(1);
    frame->RequestTailReorder();
    return true;
}

void CIFCommunity::OnGuildClick()
{
    CIFGuild* panel=Panel(this);
    if(IsVisible() && panel) panel->Click(GetMessageSenderControlId(),CNIFGuildWnd::Controller());
}

void CIFCommunity::UpdateChildrenAndOrder()
{
    CIFMainFrame::UpdateChildrenAndOrder();
    if(!IsVisible() || !CUIWindowSwitch::Instance().bOldGuild) return;
    CIFGuild* panel=Panel(this);
    if(panel && panel->ready)
    {
        if(panel->classic.active) panel->classic.Tick(CNIFGuildWnd::Controller());
        else if(panel->dirty) panel->Refresh(CNIFGuildWnd::Controller());
    }
}

int CIFCommunity::OnMouseWheel(int keys,int delta,int x,int y)
{
    CIFGuild* panel=Panel(this);
    if(!panel || !panel->ready || !OldGuild::WheelStep(delta) || !IsVisible())
        return CIFMainFrame::OnMouseWheel(keys,delta,x,y);
    if(panel->classic.active){panel->classic.Wheel(delta,y,CNIFGuildWnd::Controller());return 1;}
    if(panel->notice->IsVisible()) return panel->notice->OnMouseWheel(keys,delta,x,y);
    panel->Click(OldGuild::WheelStep(delta)<0?810:811,CNIFGuildWnd::Controller());
    return 1;
}

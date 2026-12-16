$ErrorActionPreference = 'Stop'
Set-Location (Join-Path $PSScriptRoot '../..')
function Get-HandlerBody($path, $start, $end) {
    $source = [IO.File]::ReadAllText((Resolve-Path $path))
    $first = $source.IndexOf($start)
    $last = $source.IndexOf($end, $first)
    if ($first -lt 0 -or $last -le $first) { throw $path }
    $source.Substring($first, $last - $first)
}
$server = 'SilkroadOnline/Server/SR_GameServer/GObjChar_2.cpp'
$client = 'SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp'
$viewer = 'SilkroadOnline/Client/client/Windows/CIFChatViewer.cpp'
$use = 'SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp'
# Compile the actual handlers with bounded in-memory packets and test doubles for game state.
$test = @'
#include <windows.h>
#include <stdio.h>
#include <assert.h>
#include <string>
#include <vector>
#include <list>
#include "SilkroadOnline/ItemLinkCommon.h"
#include "SilkroadOnline/Server/SR_GameServer/GlobalItemLink.h"
using namespace ItemLinkCommon;
const Serial id = 0x1234567800000001ui64;
int cancel, completed, shown, cached, region, errors;
struct CMsgStreamBuffer {
    enum {m_nCapacity=4096};
    WORD flags;
    WORD* m_pSize;
    BYTE m_pData[4096];
    int m_nWritten, m_nRead, m_wMsgID;
    CMsgStreamBuffer(int op=0,const void* src=0,int len=0,int copy=1)
        :m_nWritten(len),m_nRead(0),m_wMsgID(op){flags=0x8000;m_pSize=&flags;if(len) memcpy(m_pData,src,len); }
    void SetOpcode(WORD op){m_wMsgID=op;}
    CMsgStreamBuffer& operator<<(const std::string& s){put(WORD(s.size()));WriteBytes(s.data(),(int)s.size());return *this;}
    void SkipRemaining(){m_nRead=m_nWritten;}
    int GetUnreadSize(){return m_nWritten-m_nRead;}
    void ReadBytes(void* p,int n){assert(n>=0 && n<=GetUnreadSize());memcpy(p,m_pData+m_nRead,n);m_nRead+=n;}
    void WriteBytes(const void* p,int n){assert(n>=0 && m_nWritten+n<=4096);memcpy(m_pData+m_nWritten,p,n);m_nWritten+=n;}
    template<class T> CMsgStreamBuffer& Read(T& v){ReadBytes(&v,sizeof(v));return *this;}
    template<class T> CMsgStreamBuffer& operator>>(T& v){return Read(v);}
    template<class T> CMsgStreamBuffer& put(T v){WriteBytes(&v,sizeof(v));return *this;}
    template<class T> CMsgStreamBuffer& operator<<(T v){return put(v);}
    void BeginWrite(){}
    void BeginRead(){}
};
#define m_wReadPos m_nRead
#define m_wWritePos m_nWritten
typedef CMsgStreamBuffer CMsg;
typedef std::wstring LWString;
struct SItemRecord {int strNameStrID;};
struct CItemData {
    SItemRecord* GetRecord(){static SItemRecord record;return &record;}
    CItemData* FindItemDataOnDemand(DWORD ref){return ref==24188?this:NULL;}
} g_GlobalDataManager;
struct TextManager {
    const LWString* GetText(int){static LWString name=L"Crescent";return &name;}
} g_TextStringManager;
struct CUIWindowSwitch {
    bool bItemLinking;
    static CUIWindowSwitch& Instance(){static CUIWindowSwitch ui={true};return ui;}
};
LWString LinkLabel(Serial,DWORD,const LWString& name){return name;}
struct CIFChatViewer {
    static bool FormatGlobalLinks(LWString&);
    static bool FormatItemLinkText(const wchar_t*,LWString*);
    static void CancelPendingItemLink(){++cancel;}
    static void CompletePendingItemLink(Serial s){assert(s==id);++completed;}
    static void CacheItemLink(Serial s,const BYTE*,WORD n){assert(s==id && n==8);++cached;}
    static void DisplayItemLink(Serial s,const BYTE*,WORD n){assert(s==id && n==8);++shown;}
};
struct CIFHelperBubbleWindow {
    int* m_pTargetWnd;
    int visible;
    void SetVisible(int v){visible=v;}
} bubble;
struct UI {
    CIFHelperBubbleWindow* m_pHelperBubble;
    void ShowSystemMessageByType(int,const wchar_t*){++errors;}
} ui,*g_pCGInterface=&ui;
struct Snapshot {Serial id; DWORD tick; WORD size; BYTE data[8];} s_snapshots[128];
int host,requests,other;
int* s_pLinkTooltipSlot=&host;
Serial s_requested;
bool BeginNetRequest(int op,BOOL){return op==OpcodeInfoReq;}
void SendNetMessage(CMsg* m){assert(m->m_nWritten==8);++requests;}
const int CHAT_SYSTEM_MESSAGE_TYPE=1;
struct CNetProcessIn {
    void OnItemLinkCreateAnswer(CMsg*);
    void OnItemLinkInfoAnswer(CMsg*);
    void OnChatMessage(CMsg* p){assert(p->m_wMsgID==0x3026);++region;}
};
struct SPendingItemLink { Serial dwLinkId; LWString strDisplayName; DWORD ref; };
template<class T> struct LVector {typedef std::vector<T> Type;};
std::vector<SPendingItemLink> s_globalLinks;
bool s_pendingGlobal;
DWORD s_pendingTime;
LWString s_strAwaitingLinkName;
std::string WideToLString(const LWString& s){return std::string(s.begin(),s.end());}
std::vector<SPendingItemLink> s_vecDisplayedLinks;
struct CGFontTexture {
    struct SExtent16 {int cx,cy;};
    LWString text;
    int m_nStyle;
    void GetText(LWString* out){*out=text;}
    DWORD MeasureGlyph(int,wchar_t){return 5<<16;}
    void MeasureText(SExtent16* out,int n){out->cx=n*5;}
};
template<class T> struct LList {typedef std::list<T> Type;};
struct SIFListItem {enum {ID_GROUP_START=255};int byId;CGFontTexture* pFont;};
struct CIFListCtrl {
    int m_nHoverRow,m_nTextOffsetX;
    std::list<SIFListItem> rows;
    bool IsVisible(){return true;}
    int GetRowHeight(){return 12;}
    void GetClientAreaRect(RECT* r){r->left=10;r->top=20;r->right=240;r->bottom=36;}
    int HitTestItem(MSG* m){return (m->pt.y-20)/12;}
    std::list<SIFListItem>* GetItems(){return &rows;}
};
struct Mouse {int m_nMouseX,m_nMouseY;} mouse,*g_pControler=&mouse;
struct CGObjChar {
    CMsg reply;
    int OnItemLinkCreateRequest(CMsg*);
    bool IsPC(){return true;}
    CMsg* AllocMsgForPeer(int op){reply=CMsg(op);return &reply;}
    void SendMsgToPeer(CMsg*){}
};
struct CGObjPC : CGObjChar {
    bool blocked;
    CGObjPC():blocked(false){}
    int NotifyIfBlocked(int){return blocked;}
    const char* GetCharName(){return "Sender";}
};
int liveMessages, sends,g_dwShardManagerSession=1;
struct MockNet {
    void ReleaseMsg(CMsg* m){delete m;--liveMessages;}
    void SendMsg(int,CMsg* m){assert(m->m_wMsgID==0x7808);++sends;}
} mockNet,*g_pBSNet=&mockNet;
CMsg* PC_AllocNetMsg(){++liveMessages;return new CMsg;}
struct CItemLinkManager {
    void WriteLinkInfo(Serial s,CMsg* m){m->put(BYTE(1)).put(s).put(WORD(8)).put(s);}
    static CItemLinkManager& Instance(){static CItemLinkManager m;return m;}
    bool OwnsLink(CGObjPC*,Serial s,DWORD ref){return s==id && ref==123;}
    bool CreateLink(CGObjPC*,BYTE area,BYTE slot,DWORD ref,Serial& out,BYTE& reason){
        reason=3; out=id;
        return ref==123 && ((area==SourceInventory && slot==0)||(area==SourceEquipment && slot==6));
    }
};
'@
$test += "`n" + (Get-HandlerBody $server 'int CGObjChar::OnItemLinkCreateRequest' 'int CGObjChar::OnItemLinkInfoRequest')
$test += (Get-HandlerBody $server 'static bool ReadLinkedChat' '    return n == count;') + "    return n == count;`n}`n"
$test += Get-HandlerBody $use '    struct GlobalRelay' '};'
$test += "};`n"
$test += @'
enum { GLOG_INFO, GLOG_WARN };
void GameLog_Write(int,const char*,const char*,...){}
struct Scroll : CGObjPC {
    DWORD GetCharID(){return 1;}
    int stock;
    bool failDelete;
    enum {USE_ITEM_ERR_CANT_USE=2, USE_ITEM_ERR_DELETE=3};
    BYTE m_pLifeState[32];
    bool IsExpendables(){return true;}
    int GetStockCount(){return stock;}
    void SetStockCount(int n){stock=n;}
    bool DelItem_EXT(int,int,DWORD,DWORD,int,int){if(failDelete)return false; stock=0;return true;}
    void SendUseItemError(Scroll*,CMsg*,DWORD){}
    void Use(CMsg* pMsg){
        Scroll* pItem=this;
        int nCount=0,bySlot=13;
        // CheckReqLevel returns TRUE with its error output still set to 2.
        DWORD dwResult=2;
        GlobalRelay relay;
        bool global=true;
'@
$test += Get-HandlerBody $use '    if (global)' '    else'
$test += Get-HandlerBody $use '    if (nCount)' '    CMsg* pAck = AllocMsgForPeer(MSG_USE_ITEM_ACK);'
$test += "    }`n};`n"
$test += (Get-HandlerBody $client 'void CNetProcessIn::OnItemLinkCreateAnswer' '    OnChatMessage(&region);') + "    OnChatMessage(&region);`n}`n"
$test += Get-HandlerBody $viewer '    bool ParseItemLinkTokens' '    Serial FindDisplayedItemLinkId'
$test += Get-HandlerBody $viewer '    BYTE ApplyItemLinkTokens' '    LVector<SPendingItemLink>::Type s_vecDisplayedLinks'
$test += Get-HandlerBody $viewer 'bool CIFChatViewer::FormatGlobalLinks' 'void CIFChatViewer::CancelPendingItemLink'
$test += Get-HandlerBody $viewer '    Serial FindDisplayedItemLinkId' '    Serial s_hoveredLink'
$test += Get-HandlerBody $viewer '    Serial s_hoveredLink' '    // The anti-spam window'
$test += Get-HandlerBody $viewer 'bool CIFChatViewer::FormatItemLinkText' 'bool CIFChatViewer::BeginPendingItemLink'
$whole = 'SilkroadOnline/Client/client/Windows/CIFWholeChat.cpp'
$test += @'
namespace DraftTest {
struct CIFChatViewer { static void ResetGlobalLinks(){s_globalLinks.clear();} };
struct Window {
    Window* s_sender;
    Window* m_pInput;
    const wchar_t* s_draft;
    LWString text;
    const wchar_t* GetText(){return text.c_str();}
    void SetText(const wchar_t* t){text=t;}
    void Update(int nCount){
        if(nCount<0)return;
'@
$test += Get-HandlerBody $whole '    else if (s_sender == this)' '    m_nRemainingCount = nCount;'
$test += @'
    }
};
void Run(){
    Window w;
    w.s_sender=w.m_pInput=&w;w.s_draft=L"<Crescent>";w.text=w.s_draft;
    w.Update(-1);assert(w.s_sender && w.text==w.s_draft && !s_globalLinks.empty());
    w.text=L"changed";w.Update(1);assert(!w.s_sender && w.text==L"changed" && !s_globalLinks.empty());
    w.s_sender=&w;w.text=w.s_draft;w.Update(0);assert(!w.s_sender && w.text.empty() && s_globalLinks.empty());
    puts("PASS Global draft: initial count, edited text, matching success");
}
}
'@
$sender = 'SilkroadOnline/Client/client/Windows/CGInterface.cpp'
$test += @'
int sendGlobal(CMsg& msg, const LWString& strMessage) {
    struct Record { WORD wTypeBits; } record={1|(3<<2)|(3<<5)|(3<<7)|(5<<11)};
    Record* pRecord=&record;
    int nSlot=11,kEquipmentSlotCount=13;
'@
$test += Get-HandlerBody $sender '    char encoded[ItemLinkCommon::MaxChatBytes];' '    if ( BeginNetRequest(kOpUseItem, FALSE) )'
$sendBody = Get-HandlerBody $sender '    char encoded[ItemLinkCommon::MaxChatBytes];' '        msg.BeginRead();'
$test += $sendBody.Substring($sendBody.IndexOf('        BYTE bySlot = '))
$test += @'
    return 1;
}
int main(){
    SPendingItemLink link={id,L"Crescent"};
    s_vecDisplayedLinks.push_back(link);
    link.dwLinkId=id+1;link.strDisplayName=L"Crescent #2";s_vecDisplayedLinks.push_back(link);
    CIFListCtrl board;board.m_nHoverRow=0;board.m_nTextOffsetX=2;
    CGFontTexture fonts[3]={};
    fonts[0].text=L"Test:<Crescent> <Crescent #2>";
    fonts[1].text=L"Test:<Cres";
    fonts[2].text=L"    cent>";
    for(int i=0;i<3;++i){
        SIFListItem row={i==2?0:255,&fonts[i]};board.rows.push_back(row);
    }
    mouse.m_nMouseY=22;mouse.m_nMouseX=36;assert(!LinkUnderMouse(&board));
    mouse.m_nMouseX=37;assert(LinkUnderMouse(&board)==id);
    mouse.m_nMouseX=87;assert(!LinkUnderMouse(&board));
    mouse.m_nMouseX=94;assert(LinkUnderMouse(&board)==id+1);
    mouse.m_nMouseY=34;mouse.m_nMouseX=40;assert(LinkUnderMouse(&board)==id);
    mouse.m_nMouseY=46;mouse.m_nMouseX=31;assert(!LinkUnderMouse(&board));
    mouse.m_nMouseX=33;assert(LinkUnderMouse(&board)==id);
    board.m_nHoverRow=-1;assert(!LinkUnderMouse(&board));
    puts("PASS hover: sender, edges, two links, wrap, indent, leave");
    ui.m_pHelperBubble=&bubble;
    SetHoveredLink(id);SetHoveredLink(id);assert(requests==1 && s_requested==id);
    SetHoveredLink(id+1);assert(requests==2 && s_requested!=id);
    SetHoveredLink(0);assert(!s_requested);
    s_snapshots[0].id=id;s_snapshots[0].tick=GetTickCount();s_snapshots[0].size=8;
    SetHoveredLink(id);assert(shown==1 && requests==2);shown=0;
    bubble.visible=1;bubble.m_pTargetWnd=&host;
    SetHoveredLink(0);assert(!bubble.visible && !bubble.m_pTargetWnd);
    bubble.visible=1;bubble.m_pTargetWnd=&other;
    SetHoveredLink(id+1);SetHoveredLink(0);assert(bubble.visible && bubble.m_pTargetWnd==&other);
    puts("PASS cache hit, duplicate suppression, stale request cancellation, tooltip ownership");
    LWString rendered;
    LWString token=L"\03772339069015688483:24188\037";
    assert(CIFChatViewer::FormatItemLinkText(token.c_str(),&rendered) && rendered==L"<Crescent>");
    assert(CIFChatViewer::FormatItemLinkText((L"Test_1:"+token+L" "+token).c_str(),&rendered));
    assert(rendered==L"Test_1:<Crescent> <Crescent>");
    assert(!CIFChatViewer::FormatItemLinkText(L"normal",&rendered) && rendered.empty());
    assert(!CIFChatViewer::FormatItemLinkText(L"a\0379:1\037 b",&rendered) && rendered==L"a<Item> b");
    assert(!CIFChatViewer::FormatItemLinkText(L"\037123:45",&rendered) && rendered==L"<Item>");
    CUIWindowSwitch::Instance().bItemLinking=false;
    assert(!CIFChatViewer::FormatItemLinkText(token.c_str(),&rendered) && rendered==L"<Item>");
    CUIWindowSwitch::Instance().bItemLinking=true;
    SPendingItemLink globalLink={id,L"Crescent",123};
    s_globalLinks.push_back(globalLink);
    LWString globalText=L"<Crescent><Crescent><Crescent>";
    LWString over=globalText+L"<Crescent>";
    assert(!CIFChatViewer::FormatGlobalLinks(over));
    assert(CIFChatViewer::FormatGlobalLinks(globalText));
    puts("PASS label, board, normal text, missing item, truncated token, disabled linking");
    CGObjPC pc; CNetProcessIn net;
    char globalToken[48];sprintf_s(globalToken,48,"%c%I64u:123%c",31,id,31);
    std::string single(globalToken),triple=single+single+single;
    assert(WideToLString(globalText)==triple);
    DraftTest::Run();
    {
        CMsg wire;
        assert(!sendGlobal(wire,LWString(MaxChatBytes+1,L'x')) && !wire.GetUnreadSize());
        assert(!sendGlobal(wire,LWString(L"a\0b",3)) && !wire.GetUnreadSize());
        assert(sendGlobal(wire,globalText));
        BYTE slot;WORD type;wire.Read(slot).Read(type);
        assert(slot==24 && type==(1|(3<<2)|(3<<5)|(3<<7)|(5<<11)));
        GlobalRelay relay;
        assert(relay.Prepare(&pc,&wire) && !wire.GetUnreadSize());
        puts("PASS Global Use client bytes -> server relay, limits and embedded NUL");
    }
    Scroll scroll;scroll.m_pLifeState[17]=1;scroll.stock=2;scroll.failDelete=false;
    for(int t=0;t<10;++t){
        CMsg m;
        std::string text=single;
        if(t==0)text="";
        if(t==1)text=triple+single;
        if(t==2)text[1]='9';
        if(t==3)text.erase(text.size()-1);
        scroll.blocked=t==4;
        if(t==5)m.flags=0;
        if(t==6)text=triple;
        scroll.failDelete=t==7;
        if(t==8)text="normal global";
        m<<text;
        scroll.Use(&m);
        if(t==6 && (sends!=1 || scroll.stock!=1)){
            printf("FAIL Global after level check: sends=%d stock=%d\n",sends,scroll.stock);
            return 1;
        }
        assert(sends==(t<6?0:t<8?1:2) && scroll.stock==2-sends && !liveMessages);
    }
    {
        CMsg request;
        request<<single;
        scroll.stock=11;
        int before=sends;
        scroll.Use(&request);
        assert(sends==before+1 && scroll.stock==10 && !liveMessages);
        puts("PASS Global single link after successful level check: 11 -> 10, one relay");
    }
    {
        GlobalRelay relay; CMsg request;request<<triple;
        assert(relay.Prepare(&pc,&request));
        CMsg* m=relay.msg;WORD op,n;BYTE channel;
        m->Read(op).Read(channel).Read(n);
        assert(op==0x7025 && channel==6 && n==6);
        m->m_nRead+=n;m->Read(n);assert(n==m->GetUnreadSize());
        std::string payload((char*)m->m_pData+m->m_nRead,n),decoded;
        assert(strlen(payload.c_str())==payload.size() && GlobalItemLink::Decode(payload,decoded));
        CMsg incoming(OpcodeChatAck,decoded.data(),(int)decoded.size());
        net.OnItemLinkInfoAnswer(&incoming);
        assert(region==1 && cached==3 && !incoming.GetUnreadSize());
        region=cached=0;
        decoded[59]=127;
        CMsg broken(OpcodeChatAck,decoded.data(),(int)decoded.size());
        net.OnItemLinkInfoAnswer(&broken);
        assert(region==0 && cached==0);
    }
    assert(!liveMessages);
    for(int n=1;n<=GlobalItemLink::MaxBody;n+=13){
        std::string src(n,'a'),dst;
        for(int k=0;k<n;k+=257)src[k]=0;
        std::string packed=GlobalItemLink::Encode((const BYTE*)src.data(),n);
        assert(!memchr(packed.data(),0,packed.size()) && GlobalItemLink::Decode(packed,dst) && src==dst);
    }
    puts("PASS global scroll, stack, final deletion failure, blocked, stale, 3 links through relay to chat");
    for(int size=0;size<10;++size){
        BYTE bytes[10]={2,3};
        CMsg old(0xB590,bytes,size);
        net.OnItemLinkCreateAnswer(&old);
        assert(!old.GetUnreadSize() && !completed);
        CMsg req(OpcodeCreateReq,bytes,size);
        assert(pc.OnItemLinkCreateRequest(&req)==(size==8));
        assert(!req.GetUnreadSize());
    }
    assert(cancel==10);
    DWORD slots[]={13,6,256,14};
    for(int i=0;i<4;++i){
        CMsg req(OpcodeCreateReq);req.put(slots[i]).put(DWORD(123));
        assert(pc.OnItemLinkCreateRequest(&req));
        assert(pc.reply.m_wMsgID==OpcodeCreateAck && pc.reply.m_nWritten==(i<2?9:2));
        net.OnItemLinkCreateAnswer(&pc.reply);
        assert(!pc.reply.GetUnreadSize());
    }
    assert(completed==2 && cancel==12 && errors==2);
    CMsg info(OpcodeInfoAck);info.put(BYTE(1)).put(id).put(WORD(8)).put(id);
    for(int n=0;n<=info.m_nWritten;++n){
        CMsg partial(OpcodeInfoAck,info.m_pData,n);
        net.OnItemLinkInfoAnswer(&partial);assert(!partial.GetUnreadSize());
        assert(shown==(n==info.m_nWritten));
    }
    info.put(BYTE(0));net.OnItemLinkInfoAnswer(&info);assert(shown==1);
    CMsg expired(OpcodeInfoAck); expired.put(BYTE(0)).put(id);
    net.OnItemLinkInfoAnswer(&expired);assert(errors==3);
    CMsg chat(OpcodeChatAck);chat.put(BYTE(3));
    for(int i=0;i<3;++i)chat.WriteBytes(info.m_pData,19);
    chat.put(BYTE(1)).put(DWORD(99)).put(WORD(1)).put(BYTE('x'));
    for(int n=0;n<=chat.m_nWritten;++n){
        CMsg partial(OpcodeChatAck,chat.m_pData,n);
        net.OnItemLinkInfoAnswer(&partial);assert(!partial.GetUnreadSize());
        assert(region==(n==chat.m_nWritten));
        assert(cached==3*region);
    }
    for(int count=0;count<=4;++count){
        CMsg send;send.put(BYTE(count));char text[128]={0};
        for(int i=0;i<count;++i){
            send.put(id);char token[40];sprintf_s(token,40,"%c%I64u:123%c",31,id,31);
            strcat_s(text,128,token);
        }
        send.put(BYTE(1)).put(BYTE(9)).put(WORD(strlen(text)));send.WriteBytes(text,(int)strlen(text));
        BYTE num; Serial ids[3];
        for(int n=0;n<=send.m_nWritten;++n){
            CMsg part(OpcodeChatReq,send.m_pData,n);
            assert(ReadLinkedChat(&pc,&part,num,ids)==(n==send.m_nWritten && count>=1 && count<=3));
        }
        send.m_pData[1]^=1;assert(!ReadLinkedChat(&pc,&send,num,ids));
    }
    const char* p="18446744073709551616:";Serial value;
    assert(!ReadNumber(p,p+strlen(p),':',value));
    puts("PASS legacy 02 03, lengths, slots, 64-bit, expiry, snapshot framing, chat 0-4, mismatch, overflow");
}
'@
Set-Content -LiteralPath build/item_link_test.cpp -Value $test -Encoding Ascii
cmd.exe /d /c 'call toolchain\env.cmd && cl /nologo /MT /EHa /I. /Fobuild\item_link_test.obj /Febuild\item_link_test.exe build\item_link_test.cpp && build\item_link_test.exe'
if ($LASTEXITCODE) { throw "Item link test failed ($LASTEXITCODE)" }

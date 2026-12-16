$ErrorActionPreference='Stop'
Push-Location "$PSScriptRoot/../.."
try {
    $src=Get-Content SilkroadOnline/Client/client/Windows/CIFTitleWnd.cpp -Raw
    function Read-TitleSection($start,$end) {
        $i=$src.IndexOf($start)
        $j=$src.IndexOf($end,$i)
        if($i -lt 0 -or $j -le $i){throw "Missing $start"}
        $src.Substring($i,$j-$i)
    }
    $dir='build/title-tests'
    New-Item -ItemType Directory -Force $dir|Out-Null
    $prefix=@'
#include <windows.h>
#include <stdio.h>
#include <assert.h>
#include <string>
#include <map>
#include "SilkroadOnline/TitleData.h"
#include "SilkroadOnline/VipBuff.h"
#include "SilkroadOnline/Client/client/VipIcons.h"
using namespace TitleData;
typedef std::wstring LWString;
struct Font {
    LWString text;
    void SetTextWithDefaultFont(const LWString* label){text=*label;}
};
struct CIGIDObject {
    LWString m_strName,m_strTitle;
    Font m_nameFont;
    bool IsKindOf(int*) const {return true;}
};
struct CICharactor: CIGIDObject {enum {KIND_DEFAULT=4};};
#include "Common/SroMacro.h"
struct CMsgStreamBuffer {
    explicit CMsgStreamBuffer(int){}
    CMsgStreamBuffer& operator<<(BYTE b){last=b;return *this;}
    BYTE last;
};
int sends=0;BYTE sent=0;
void SendNetMessage(CMsgStreamBuffer* msg){++sends;sent=msg->last;}
struct SNGFontVertex {float x,y;};
struct IDirect3DBaseTexture9 {};
IDirect3DBaseTexture9 textures[18],*g_ppCommonIconTextures[18];
struct RenderMock {
    IDirect3DBaseTexture9* current;
    void SetTexture(int,IDirect3DBaseTexture9* t){current=t;}
} g_RStateMgr;
struct GameMock {struct Options {bool bShowOwnName;} m_gameOptions;} g_Game;
const float kIconStep=20,kJobIconGap=4,kIconSize=16;
enum {ICON_JOB_FIRST=0,ICON_NAME_FLAG=4};
float left[3],right[3];int icon[3],draws=0;
void DrawIconQuad(SNGFontVertex* q){
    assert(draws<3);left[draws]=q[0].x;right[draws]=q[1].x;
    icon[draws++]=(int)(g_RStateMgr.current-textures);
}
struct CICUser: CICharactor {
    DWORD m_dwGID;
    int kind;
    bool flag;
    struct TitleFont {int m_nTextWidth;} m_titleFont;
    CICUser():kind(KIND_DEFAULT),flag(false){m_titleFont.m_nTextWidth=40;}
    bool HasNameFlag(){return flag;}
    void DrawNameIcons(SNGFontVertex*);
    int GetObjectKind(){return kind;}
};
struct CIFTitleWnd {
    static void ApplyName(CIGIDObject*,DWORD);
    static bool FormatName(CIGIDObject*,LWString&);
    static void RefreshName(CIGIDObject*);
    static void Forget(CIGIDObject*);
    static bool IsTitleVisible(bool);
    static void ApplyVisibility(bool,bool);
    static void SyncVisibility();
    static void ReceiveVisibility(DWORD,bool,BYTE);
};
int g_CICUserRuntimeClass,CLOG_NET;
CICUser* g_pLocalPlayer;
void ClientLog_Write(int,const char*,const char*,...){}
const wchar_t* TitlePattern(const Title& t){return t.id==1?L"Hero %s":t.name;}
'@
    $suffix=@'
int main(){
    LWString text;
    assert(ComposeTitle(L"Test %s",L"Name",text) && text==L"<Test> Name");
    assert(ComposeTitle(L"%ls 100%%",L"Name",text) && text==L"Name <100%>");
    assert(ComposeTitle(L"Master",L"Name",text) && text==L"<Master> Name");
    assert(ComposeTitle(L"<Big Spender> %s",L"Name",text) && text==L"<Big Spender> Name");
    assert(ComposeTitle(L"Japan 03",L"[Name]",text) && text==L"<Japan 03> [Name]");
    assert(ComposeTitle(L"%s <Master>",L"Name",text) && text==L"Name <Master>");
    for(int i=0;i<_countof(titles);++i){
        assert(ComposeTitle(titles[i].name,L"Test_1",text));
        assert(text[0]==L'<' && text.find(L"> Test_1")!=LWString::npos);
    }
    assert(!ComposeTitle(L"%s%s",L"Name",text));
    assert(!ComposeTitle(L"%n",L"Name",text));
    assert(!ComposeTitle(L"bad%",L"Name",text));
    assert(!ComposeTitle(L"%s",L"",text));
    CICUser a,b;g_pLocalPlayer=&a;
    a.m_dwGID=123;
    CIFTitleWnd::SyncVisibility();
    CIFTitleWnd::ReceiveVisibility(124,true,0);
    assert(visibilityPending && sends==1);
    CIFTitleWnd::ReceiveVisibility(123,true,2);
    assert(!showOwn && showOthers);
    CIFTitleWnd::ApplyVisibility(true,false);
    CIFTitleWnd::ApplyVisibility(true,true);
    assert(sends==2 && sent==1);
    CIFTitleWnd::ReceiveVisibility(123,true,1);
    assert(sends==3 && sent==3);
    CIFTitleWnd::ReceiveVisibility(123,false,255);
    assert(showOwn && !showOthers && !visibilityPending);
    a.m_strName=L"Test_1";b.m_strName=L"Test12";
    a.m_strTitle=L"Hwan";b.m_strTitle=L"Other Hwan";
    CIFTitleWnd::ApplyName(&a,1);CIFTitleWnd::ApplyName(&b,1);
    for(int flags=0;flags<4;++flags){
        CIFTitleWnd::ApplyVisibility((flags&1)!=0,(flags&2)!=0);
        assert(a.m_nameFont.text==(flags&1?L"<Hero> Test_1":L"Test_1"));
        assert(b.m_nameFont.text==(flags&2?L"<Hero> Test12":L"Test12"));
        assert(a.m_strTitle==L"Hwan" && b.m_strTitle==L"Other Hwan");
        assert(a.m_strName==L"Test_1" && b.m_strName==L"Test12");
    }
    a.kind=1;CIFTitleWnd::RefreshName(&a);assert(a.m_nameFont.text==L"*Test_1");
    a.kind=4;CIFTitleWnd::RefreshName(&a);assert(a.m_nameFont.text==L"<Hero> Test_1");
    CIFTitleWnd::ApplyName(&a,9999);assert(a.m_nameFont.text==L"<Hero> Test_1");
    CIFTitleWnd::ApplyName(&a,0);assert(a.m_nameFont.text==L"Test_1" && a.m_strTitle==L"Hwan");
    assert(!VipIcons::Visible(0) && !VipIcons::Visible(7) && !VipIcons::Path(255)[0]);
    for(int n=0;n<18;++n)g_ppCommonIconTextures[n]=&textures[n];
    g_Game.m_gameOptions.bShowOwnName=true;
    for(int tier=VipBuff::Iron;tier<=VipBuff::Top;++tier){
        char expected[64];sprintf(expected,"icon\\skill\\etc\\os_vip_%d.ddj",tier);
        assert(VipIcons::Visible(tier) && !strcmp(VipIcons::Path(tier),expected));
        vipOwners[&b]=(BYTE)tier;
        CIFTitleWnd::ApplyVisibility(true,true);
        CIFTitleWnd::RefreshName(&b);assert(b.m_nameFont.text==L"<Hero> Test12");
        CIFTitleWnd::ApplyVisibility(true,false);assert(b.m_nameFont.text==L"Test12");
        assert(ClientVipTier(&b)==tier && b.m_strName==L"Test12" && b.m_strTitle==L"Other Hwan");
        for(int flag=0;flag<2;++flag){
            SNGFontVertex quad[4]={{100,50},{200,50}};
            b.flag=flag!=0;draws=0;b.DrawNameIcons(quad);
            assert(draws==flag+1 && left[flag]==204 && right[flag]==220 && icon[flag]==11+tier);
            if(flag)assert(icon[0]==ICON_NAME_FLAG && right[0]<100);
        }
    }
    SNGFontVertex jobQuad[4]={{100,50},{200,50}};
    b.kind=1;b.flag=false;draws=0;b.DrawNameIcons(jobQuad);
    assert(draws==1 && icon[0]==ICON_JOB_FIRST);b.kind=4;
    puts("PASS six VIP badges right of name, left flag, job icon");
    CIFTitleWnd::Forget(&b);assert(owners.empty() && !ClientVipTier(&b));
    puts("PASS label formats, own/other visibility, job transition, Hwan, unequip, cleanup");
}
'@
    $entity=Get-Content SilkroadOnline/Client/client/Entity/CICUser.cpp -Raw
    $place=$entity.IndexOf('    void PlaceIcon(')
    $draw=$entity.IndexOf('void CICUser::DrawNameIcons(')
    if($place -lt 0 -or $draw -lt 0){throw 'Missing name icon renderer'}
    $code=@($prefix
        (Read-TitleSection 'const Title* Lookup' 'struct Reader')
        (Read-TitleSection 'typedef std::map<CIGIDObject*' 'const wchar_t* LocalLabel')
        (Read-TitleSection 'bool ComposeTitle' 'const wchar_t* TitlePattern')
        (Read-TitleSection 'bool CIFTitleWnd::IsTitleVisible' 'const wchar_t* CIFTitleWnd::VisibilityLabel')
        (Read-TitleSection 'static void RefreshVisibility' 'static void DraftLink')
        (Read-TitleSection 'void CIFTitleWnd::ApplyName' 'void ApplyVipStatus')
        (Read-TitleSection 'static bool FormatAchievement' 'void CIFTitleWnd::HandleServerAnswer')
        $entity.Substring($place,$entity.IndexOf('}', $place)+1-$place)
        $entity.Substring($draw,$entity.IndexOf('// Part of 0x9DEA30', $draw)-$draw)
        $suffix)
    $code.Replace('.\\Title.ini','.\\build\\title-tests\\visibility-test.ini')|Set-Content "$dir/visibility.cpp" -Encoding ascii
    cmd /c 'call toolchain\env.cmd && cl /nologo /EHsc /MT /I. build\title-tests\visibility.cpp /Fobuild\title-tests\visibility.obj /Febuild\title-tests\visibility.exe && build\title-tests\visibility.exe'
    if($LASTEXITCODE){throw 'Title visibility test failed'}
} finally {Pop-Location}

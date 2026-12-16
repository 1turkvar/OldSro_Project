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
struct CICUser: CICharactor {
    DWORD m_dwGID;
    int kind;
    CICUser():kind(KIND_DEFAULT){}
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
    vipOwners[&b]=VipBuff::Gold;
    CIFTitleWnd::RefreshName(&b);assert(b.m_nameFont.text==L"[Gold] <Hero> Test12");
    CIFTitleWnd::ApplyVisibility(true,false);assert(b.m_nameFont.text==L"[Gold] Test12");
    assert(b.m_strName==L"Test12" && b.m_strTitle==L"Other Hwan");
    vipOwners[&b]=VipBuff::Iron;
    CIFTitleWnd::RefreshName(&b);assert(b.m_nameFont.text==L"Test12");
    CIFTitleWnd::Forget(&b);assert(owners.empty() && !ClientVipTier(&b));
    puts("PASS label formats, own/other visibility, job transition, Hwan, unequip, cleanup");
}
'@
    $code=@($prefix
        (Read-TitleSection 'const Title* Lookup' 'struct Reader')
        (Read-TitleSection 'typedef std::map<CIGIDObject*' 'const wchar_t* LocalLabel')
        (Read-TitleSection 'bool ComposeTitle' 'const wchar_t* TitlePattern')
        (Read-TitleSection 'bool CIFTitleWnd::IsTitleVisible' 'const wchar_t* CIFTitleWnd::VisibilityLabel')
        (Read-TitleSection 'static void RefreshVisibility' 'static void DraftLink')
        (Read-TitleSection 'void CIFTitleWnd::ApplyName' 'void ApplyVipStatus')
        (Read-TitleSection 'static bool FormatAchievement' 'void CIFTitleWnd::HandleServerAnswer')
        $suffix)
    $code.Replace('.\\Title.ini','.\\build\\title-tests\\visibility-test.ini')|Set-Content "$dir/visibility.cpp" -Encoding ascii
    cmd /c 'call toolchain\env.cmd && cl /nologo /EHsc /MT /I. build\title-tests\visibility.cpp /Fobuild\title-tests\visibility.obj /Febuild\title-tests\visibility.exe && build\title-tests\visibility.exe'
    if($LASTEXITCODE){throw 'Title visibility test failed'}
} finally {Pop-Location}

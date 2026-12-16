$ErrorActionPreference='Stop'
Push-Location "$PSScriptRoot/../.."
try {
    $src=Get-Content SilkroadOnline/Client/client/Windows/CIFTitleWnd.cpp -Raw
    if($src -notmatch '100, 121, MSGSIG_V_ID, CIFTitleWnd::OnClick'){throw 'Missing control ID dispatch'}
    function Get-Section($start,$end) {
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
#include "SilkroadOnline/TitleData.h"
using namespace TitleData;
typedef std::string LString;
struct Control {
    bool enabled,visible;
    std::wstring text;
    std::string icon;
    void SetEnabled(bool e){enabled=e;}
    void SetVisible(bool v){visible=v;}
    void SetText(const wchar_t* s){text=s;}
    void SetFrontColor(DWORD){}
    void SetExtentAlias(int,int){}
    int m_nPos,m_nMax;
    void SetPos(int p){m_nPos=p;}
    void SetRange(int,int maximum,int){m_nMax=maximum;m_nPos=0;}
    void SetPrimaryTextureName(LString s,int,int){icon=s;}
};
struct CIFTitleWnd:Control {
    enum { ROWS=7 };
    int tab,category,first,selected,total,linked,visible[ROWS],popup,equip,sync;
    Control *rows[ROWS],*rowIcons[ROWS],*lines[10],*tabs[2],*filter[6];
    Control *listScroll,*detailScroll,*gauge,*clear,*use,*status,*page;
    bool adjusting,summary;
    int detailOffset;
    void OnScroll(UINT id);
    void ClosePopup(){popup=0;}
    void Popup(bool detail){popup=detail?2:1;}
    void RequestEquipTitle(int id){equip=id;}
    void RequestSync(){++sync;}
    void OnClick(UINT id);
    void RefreshUI();
};
int drafted=-1;
void DraftLink(int,int i){drafted=i;}
const wchar_t* TitleName(const Title& t){return t.name;}
const wchar_t* AchievementName(const Achievement& a){return a.name;}
const wchar_t* OptionName(int){return L"Option";}
void RuleText(wchar_t* buf,int,const Rule&){buf[0]=0;}
'@
    $suffix=@'
int main(){
    static CIFTitleWnd w;
    Control rows[7],icons[7],use,clear,page;
    static Control list,details;
    for(int i=0;i<7;i++){w.rows[i]=rows+i;w.rowIcons[i]=icons+i;}
    w.listScroll=&list;w.detailScroll=&details;w.use=&use;w.clear=&clear;w.page=&page;
    w.selected=-1;w.equip=-1;
    w.RefreshUI();
    assert(!clear.enabled && list.m_nPos==0 && list.m_nMax==189 && w.total==196);
    assert(use.text==L"View achievement" && icons[0].icon.find("_gray")!=std::string::npos);
    w.OnClick(109);assert(w.tab==1 && achievements[w.selected].reward==1);
    w.OnClick(109);assert(!w.tab && w.selected==0);
    w.OnClick(114);assert(w.selected==1);
    w.OnClick(120);assert(w.popup==1);
    w.OnClick(121);assert(drafted==1);
    w.OnClick(112);assert(w.sync==1 && !w.popup);
    for(int tab=0;tab<2;tab++){
        w.OnClick(100+tab);assert(w.tab==tab);
        for(int cat=0;cat<6;cat++){
            w.OnClick(102+cat);assert(w.category==cat && w.first==0);
            int count=0;
            do {
                for(int j=0;j<7;j++){
                    if(!rows[j].visible){assert(!icons[j].visible);continue;}
                    w.OnClick(113+j);assert(w.selected>=0 && w.selected==w.visible[j]);
                    int c=tab?achievements[w.selected].category:titles[w.selected].category;
                    assert(!cat || cat==c+1);if(!w.first || j==6) ++count;
                }
                if(list.m_nPos==list.m_nMax)break;
                int first=w.first;list.SetPos(first+1);w.OnScroll(217);assert(w.first==first+1);
            }while(true);
            assert(count==w.total);
            list.SetPos(0);w.OnScroll(217);assert(!w.first);
        }
    }
    cache.owned[1]=true;w.OnClick(100);assert(use.text==L"Use title");
    w.OnClick(109);assert(w.equip==1);
    cache.active=1;w.RefreshUI();assert(!use.enabled && clear.enabled);
    w.OnClick(108);assert(w.equip==0);
    puts("PASS Title buttons, links, filters, rows, paging, popups, refresh, equip and clear");
}
'@
    $code=$prefix+"`n"+(Get-Section 'struct TitleCache' 'struct Reader')+(Get-Section 'void CIFTitleWnd::OnScroll' 'static CIFStatic* PopupLabel')+(Get-Section 'void CIFTitleWnd::OnClick' 'static void SendTitle')+$suffix
    $code|Set-Content "$dir/buttons.cpp" -Encoding ascii
    cmd /c 'call toolchain\env.cmd && cl /nologo /EHsc /MT /I. build\title-tests\buttons.cpp /Fobuild\title-tests\buttons.obj /Febuild\title-tests\buttons.exe && build\title-tests\buttons.exe'
    if($LASTEXITCODE){throw 'Title buttons test failed'}
} finally {Pop-Location}


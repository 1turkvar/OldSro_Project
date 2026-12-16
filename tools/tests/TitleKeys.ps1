$ErrorActionPreference='Stop'
Push-Location "$PSScriptRoot/../.."
try {
    $src=Get-Content SilkroadOnline/Client/client/Windows/CGInterface.cpp -Raw
    function Read-KeySection($a,$b) {
        $i=$src.IndexOf($a)
        $j=$src.IndexOf($b,$i+1)
        if($i -lt 0 -or $j -lt 0){throw $a}
        $src.Substring($i,$j-$i)
    }
    $toggle=Read-KeySection 'void CGInterface::ToggleTitleWnd' '// 0x799900'
    if($toggle.Contains('AddToTopLevelList') -or !$src.Contains("nKey == 'D'") -or
        !$src.Contains('return 0x8022;')){throw 'Title modal or binding regression'}
    $d=Read-KeySection '    case 0x8022:' '    case COMMAND_HWAN:'
    $esc=Read-KeySection 'void CGInterface::HandleEscape()' '    if ( CNIFWnd* pGiftList'
    $prefix=@'
#include <windows.h>
#include <assert.h>
#include <stdio.h>
struct CIFWnd {
    bool visible;
    bool IsVisible(){return visible;}
};
struct CIFTitleWnd:CIFWnd {
    bool popup;
    bool ClosePopup(){bool was=popup;popup=false;return was;}
    void CloseWindow(){visible=false;}
} win;
struct CIFChatViewer {
    bool focus;
    CIFChatViewer* GetInputEdit(){return this;}
    bool IsFocused(){return focus;}
} chat;
int g_pLocalPlayer=1;
struct CGInterface {
    bool blocked;
    int other;
    CIFWnd* GetTitleWnd(){return &win;}
    CIFChatViewer* GetChatViewer(){return &chat;}
    bool IsUiBlockingInput(int){return blocked;}
    void ToggleTitleWnd(bool on){win.visible=on;if(!on)win.ClosePopup();}
    void HandleEscape();
    int Key(DWORD dwFlags){switch(0x8022){
'@
    $suffix=@'
    }return 0;}
};
'@
    $main=@'
    ++other;
}
int main(){
    CGInterface ui={0};
    ui.Key(0);assert(win.visible);
    ui.Key(0x40000000);assert(win.visible);
    chat.focus=true;assert(!ui.Key(0) && win.visible);chat.focus=false;
    ui.blocked=true;ui.Key(0);assert(!win.visible);
    ui.Key(0);assert(!win.visible);
    ui.blocked=false;ui.Key(0);win.popup=true;
    ui.HandleEscape();assert(win.visible && !win.popup && !ui.other);
    ui.HandleEscape();assert(!win.visible && !ui.other);
    ui.HandleEscape();assert(ui.other==1);
    puts("PASS Title D toggle, repeat, chat focus, blocked UI, popup ESC, window ESC, fallthrough");
}
'@
    $dir='build/title-tests'
    New-Item -ItemType Directory -Force $dir|Out-Null
    @($prefix,$d,$suffix,$esc,$main) | Set-Content "$dir/keys.cpp" -Encoding ascii
    cmd /c 'call toolchain\env.cmd && cl /nologo /EHsc /MT build\title-tests\keys.cpp /Fobuild\title-tests\keys.obj /Febuild\title-tests\keys.exe && build\title-tests\keys.exe'
    if($LASTEXITCODE){throw 'Title keys failed'}
} finally {Pop-Location}

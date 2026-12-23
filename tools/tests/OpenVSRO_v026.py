"""VC8 regression for the socket removal UI. Run from repo root."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
src = (root/'SilkroadOnline/Client/client/Network/CNIFSocketWnd.cpp').read_text(encoding='latin1')


def between(start, end, after=''):
    i = src.index(start, src.index(after))
    return src[i:src.index(end, i)]


lookup = between('    const SItemRecord* FindSocketStone', '    // The display name')
select = between('        const CSOItem* pItem = pSocket', '        wchar_t szText', 'void CNIFSocketWnd::OnSocketSlotSelected')
params = between('        m_pConfirmBox->SetParam("SOCKET_JOB", STATE_REMOVE)', '        m_pConfirmBox->SetVisible')
check = between('    if ( nJob == STATE_REMOVE && nResult )', '    if ( nJob == -1')
result = between('    case STATE_REMOVE:', '    CIFSlotWithHelp* pInventorySlot', 'void CNIFSocketWnd::OnSocketResult')
assert 'g_GlobalDataManager.GetItemData(' not in src
assert 'if ( !m_bBusy )' in between('void CNIFSocketWnd::OnSocketResult', '    switch ( m_nState )')
refresh = between('void CNIFSocketWnd::RefreshSocketSlots', 'void CNIFSocketWnd::OnSocketSlotSelected')
assert refresh.index('if ( !pStone )') < refresh.index('ClearSlot()') < refresh.index('SetEnabled(0)') < refresh.index('pStone->dwID')
assert 'SendSocketRemove' not in select + check + result
code = r'''
#include <cassert>
#include <cstdio>
#include <string>
#include <map>
typedef unsigned long DWORD;
typedef std::wstring LWString;
enum { STATE_IDLE, STATE_REMOVE, STATE_INSERT, SOCKET_COUNT=3, MSG_SOCKET_EMPTY,
       SOCKET_EMPTY, TIMER_PROGRESS, STATUS_REMOVE, STATUS_DEFAULT };
struct SItemRecord {};
struct CItemData {
    SItemRecord stone;
    bool missing;
    SItemRecord* GetRecord() { return missing ? NULL : &stone; }
};
struct Manager {
    CItemData data;
    CItemData* FindItemDataOnDemand(DWORD id) { return id==42 || id==43 ? &data : NULL; }
} g_GlobalDataManager;
''' + lookup + r'''
struct CSOItem {
    DWORD id;
    bool m_bValid;
    struct Option { DWORD dwValue; } options[3];
    Option* GetMagicOptionSlot(int i) { return options+i; }
    bool HasMagicOptions() { return true; }
    DWORD GetRefItemId() const { return id; }
} item;
struct CIFSlotWithHelp {
    CSOItem* obj;
    bool HasNoIcon() { return !obj; }
    CSOItem* GetSlotObject() { return obj; }
} slot, *m_apSocketSlots[3]={&slot,&slot,&slot};
struct Box {
    std::map<std::string,DWORD> args;
    void SetParam(const char* k,DWORD v) { args[k]=v; }
    DWORD GetParam(const char* k) { return args[k]; }
} box, *m_pConfirmBox=&box;
int m_nState=STATE_REMOVE, m_bySelectedSocket, cancelled;
void ShowError(int id) { assert(id==MSG_SOCKET_EMPTY); }
void CancelOperation() { ++cancelled; }
void choose(CIFSlotWithHelp* pSocket) {
''' + select + params + r'''
}
int confirm(int nResult) {
    int nJob=STATE_REMOVE;
''' + check + r'''
    return nResult;
}
int clears, stops, emptied, m_bBusy;
DWORD m_dwRemovedSkillId=300, m_dwOperationArg;
LWString message, name=L"Stone", format=L"Removed %s";
const LWString* ItemName(const SItemRecord* p) { assert(p); return &name; }
struct CIFInventory {
    int GetItemListSize() { return 1; }
    CSOItem* GetItemAt(int) { return &item; }
} inv;
CIFInventory* MainInventory() { return &inv; }
struct CNIFUnderMenuBar {
    void UpdateSkillShortcuts(DWORD id,int v) { assert(id==300 && !v); ++clears; }
} bar;
struct Ui {
    const LWString* GetText(const wchar_t*) { return &format; }
    void ShowSystemMessageByType(int,const wchar_t* s) { message=s; }
    CNIFUnderMenuBar* GetUnderMenuBar() { return &bar; }
    void PlayUiSound(const wchar_t*) {}
} g_TextStringManager, *g_pCGInterface=&g_TextStringManager, *g_pSoundBody=&g_TextStringManager;
struct Gauge { float m_fTarget,m_fCurrent; } gauge,*m_pGauge=&gauge;
void SetSocketSlotState(int,int) { ++emptied; }
void KillTimer(int) { ++stops; }
void SetStatusMessage(int) {}
void finish(DWORD id) {
    m_dwOperationArg=id;
    m_bBusy=1;
    m_nState=STATE_REMOVE;
    wchar_t szText[128];
    switch(m_nState) {
''' + result + r'''
    assert(!m_bBusy && m_nState==STATE_IDLE);
}
int main() {
    assert(!FindSocketStone(0) && !FindSocketStone((DWORD)-1));
    choose(NULL);
    choose(&slot);
    slot.obj=&item;
    item.id=99;
    choose(&slot);
    item.id=42;
    g_GlobalDataManager.data.missing=true;
    choose(&slot);
    assert(cancelled==4 && box.args.empty());
    g_GlobalDataManager.data.missing=false;
    choose(&slot);
    assert(confirm(1) && !confirm(0));
    item.id=43; assert(!confirm(1));
    item.id=42; m_bySelectedSocket=1; assert(!confirm(1));
    m_bySelectedSocket=255; assert(!confirm(1));
    m_bySelectedSocket=0; slot.obj=NULL; assert(!confirm(1));
    slot.obj=&item; g_GlobalDataManager.data.missing=true; assert(!confirm(1));
    puts("PASS missing object/data/record, valid selection, cancel, stale confirmation");
    item.m_bValid=true;
    item.options[2].dwValue=300;
    finish(42); assert(message==L"Removed " && clears==0);
    g_GlobalDataManager.data.missing=false;
    finish(42); assert(message==L"Removed Stone" && clears==0);
    item.options[2].dwValue=0;
    finish(99); assert(message==L"Removed " && clears==1);
    assert(stops==3 && emptied==3);
    puts("PASS result names, shared / last shortcut, socket and timer cleanup");
}
'''
with tempfile.TemporaryDirectory(dir=root/'build') as folder:
    work = Path(folder)
    (work/'test.cpp').write_bytes(code.encode('latin1'))
    rel = work.relative_to(root)
    command = (r'call toolchain\env.cmd && cl /nologo /MT /EHsc /O2 '
               f'/Fo{rel}\\test.obj /Fe{rel}\\test.exe {rel}\\test.cpp')
    subprocess.run(['cmd', '/c', command], cwd=root, check=True)
    subprocess.run([str(work/'test.exe')], cwd=work, check=True)

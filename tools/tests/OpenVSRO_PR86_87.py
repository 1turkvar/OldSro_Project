"""Run from the repository root with python tools/tests/OpenVSRO_PR86_87.py."""
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
client = root / 'SilkroadOnline/Client/client'
user = (client/'Entity/CICUser.cpp').read_text(encoding='latin1')
state = (client/'Entity/CICharactorStates.cpp').read_text(encoding='latin1')


def function(src, signature):
    start = src.index(signature)
    return src[start:src.index('\n}', start)+2] + '\n'


draw = function(user, 'void CICUser::DrawGuildLabel')
label = draw[draw.index('LWString strLabel;'):draw.index('m_pGuild->pNameLabel->')]
step = function(state, 'void CICharactor::State9_AnimEvent')
assert 'static LString' not in step
assert 'm_byVisibilityMode == 4' in step and 'if (!pCell)' in step
names = re.findall(r'    const LString s_str\w+\(.*?\);', state[:state.index(step.rstrip())])
assert len(names) == 4
terrain = re.findall(r'    const WORD +kGround(?:Sand|Snow) += *\d+;', state)
assert len(terrain) == 2
select = step[step.index('const LString* pTexture;'):step.index('// The toe')]
toe = step.split('FindNodeTransform(')[1].split(')')[0]
for file, values in [('CNetProcessSecond.cpp', ['strNickName', 'strWideNick']),
                     ('NetProcessInInterface.cpp', ['pMember->strNickName', 'MultiToLWString(strGrantNarrow)'])]:
    source = (client/'Network'/file).read_text(encoding='latin1')
    for value in values:
        assert 'SetGrantName(' + value + ');' in source
assert user.index('SetGrantName(strGrant);') < user.index('SetGuildByName(&m_strGuildName,')

code = r'''
#include <string>
#include <cassert>
#include <cstdio>
typedef std::wstring LWString;
typedef std::string LString;
typedef unsigned short WORD;
struct Manager {
    int count;
    void ReleaseGuild(int*) { ++count; }
    bool FindFortressIdByGuildName(const LWString&) { return false; }
} g_guildManager, g_GlobalDataManager;
struct CICUser {
    LWString m_strGrantName, m_strGuildName, m_strSiegeTitle;
    int* m_pGuild;
    bool siege;
    bool IsLocalInSiegeFortress() { return siege; }
    void SetGrantName(LWString);
    void ReleaseGuildData();
    LWString Label() {
''' + label + '''
        return strLabel;
    }
};
''' + function(user, 'void CICUser::SetGrantName') + function(user, 'void CICUser::ReleaseGuildData') + '''
namespace {
''' + '\n'.join(terrain+names) + '''
struct Event { int nFoot; };
void footprint(WORD wGround, Event* pEvent, const LString*& texture, LString& foot) {
    ''' + select + '''
    texture = pTexture;
    foot = ''' + toe + r''';
}
}
int main() {
    CICUser user;
    int guild = 1;
    user.m_pGuild = &guild;
    user.siege = false;
    user.SetGrantName(L"\x015E" L"ef");
    user.m_strGuildName = L"Old";
    assert(user.Label() == L"[Old * \x015E" L"ef]");
    user.SetGrantName(L"Captain");
    assert(user.Label() == L"[Old * Captain]");
    user.siege = true;
    user.m_strSiegeTitle = L"Fort";
    assert(user.Label() == L"[Old * Captain(Fort)]");
    user.SetGrantName(L"");
    assert(user.Label() == L"[Old * (Fort)]");
    user.siege = false;
    assert(user.Label() == L"[Old]");
    user.SetGrantName(L"Captain");
    user.ReleaseGuildData();
    user.ReleaseGuildData();
    assert(!user.m_pGuild && g_guildManager.count == 1);
    user.m_strGuildName = L"New";
    assert(user.Label() == L"[New]");
    puts("PASS guild label, update, siege, empty, release");
    for (int i=0; i<1000; ++i) {
        Event event = { i%2 };
        LString foot;
        const LString* texture = NULL;
        footprint(0, &event, texture, foot);
        assert(!texture && foot.empty());
        footprint(1, &event, texture, foot);
        assert(texture == &s_strSand && *texture == "effect\\footstep_sand.ddj");
        assert(foot == (i%2 ? "Bip01 R Toe0" : "Bip01 L Toe0"));
        footprint(9, &event, texture, foot);
        assert(texture == &s_strSnow && *texture == "effect\\footstep_snow.ddj");
        assert(foot == (i%2 ? "Bip01 R Toe0" : "Bip01 L Toe0"));
    }
    puts("PASS 1000 cycles: other, sand, snow, both feet");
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

$ErrorActionPreference='Stop'
Push-Location "$PSScriptRoot/../.."
try {
    $console = Get-Content SilkroadOnline/Client/client/Windows/CIFConsole.cpp -Raw
    $start = $console.IndexOf('    void ReportGhostUsers(')
    $end = $console.IndexOf('// 0x54C450 eventcardon', $start)
    if ($start -lt 0 -or $end -le $start) { throw 'Ghost console handlers missing' }
    foreach ($name in 'makeghostuser','clearghostuser','ghostusercount') {
        if (!$console.Contains('RegisterCommand(L"'+$name+'"')) { throw "Unregistered $name" }
    }
    $pre = @'
#include "GhostUserSpawn.h"
#include <stdio.h>
#include <assert.h>
#include <string>
#include <vector>
const DWORD kFirstGhostGID=1000000;
DWORD now=100;
int g_CICUserRuntimeClass, attempts;
bool g_pRegionManager=true, walkable=true;
struct D3DXVECTOR3 {float x,y,z;};
struct CIGIDObject {
    static CIGIDObject* GetGidObject(DWORD);
    DWORD m_dwEntityId;
    bool IsExactKindOf(int*){return true;}
};
CIGIDObject* objects[MaxGhostUsers];
CIGIDObject* CIGIDObject::GetGidObject(DWORD gid){
    assert(gid-kFirstGhostGID<MaxGhostUsers);return objects[gid-kFirstGhostGID];
}
struct Move {
    bool bLocalControl,bAdvancing,bMoving;
    void BeginMoveToPosition(WORD,const D3DXVECTOR3*){bAdvancing=bMoving=true;}
};
struct CICUser:CIGIDObject {
    bool m_bMovementFrozen,removed;
    Move m_movement;
    WORD m_wRegionId;
    D3DXVECTOR3 m_vLocalPos;
    void Despawn(int immediate){
        assert(immediate && !removed);removed=true;
        ForgetGhostUser(kFirstGhostGID+m_dwEntityId,this);
        objects[m_dwEntityId]=NULL;
    }
    void TryEnterState(int state,int){assert(state==9);}
};
CICUser local,users[MaxGhostUsers],other;
CICUser* g_pLocalPlayer=&local;
struct CGScript {
    static bool PickRandomWalkablePoint(WORD w,D3DXVECTOR3* center,int r,WORD* region,D3DXVECTOR3* dest){
        ++attempts;*region=w;*dest=*center;dest->x+=r;return true;
    }
    static bool IsLineWalkable(WORD,D3DXVECTOR3*,WORD,D3DXVECTOR3*){return walkable;}
};
#define GetTickCount() (::now)
#include "GhostUserRuntime.inl"
#undef GetTickCount
template<class T> struct LVector {typedef std::vector<T> Type;};
typedef std::wstring LWString;
typedef LVector<LWString>::Type Args;
const wchar_t* Arg(const Args& args,int i){return args[i].c_str();}
struct CIFConsole {
    int CmdMakeGhostUser(Args&);
    int CmdGhostUserCount(Args&);
    int CmdClearGhostUser(Args&);
};
struct Interface {void ShowSystemMessageByType(int,const wchar_t*){}} ui;
Interface* g_pCGInterface=&ui;
int SpawnGhostUsers(int count,float radius,bool move){
    int created=0;
    for(int i=0;i<MaxGhostUsers && created<count;++i){
        if(objects[i])continue;
        users[i].m_dwEntityId=i;users[i].removed=false;
        objects[i]=&users[i];
        if(TrackGhost(i,1,local.m_vLocalPos,move?(int)radius:0))++created;
    }
    return created;
}
namespace {
'@
    $post = @'
int main(){
    CIFConsole console;Args cmd(1,L"/makeghostuser"),single(1,L"/ghostusercount");
    int n,m;
    assert(!console.CmdMakeGhostUser(cmd));
    cmd.push_back(L"10x");cmd.push_back(L"50");
    assert(!console.CmdMakeGhostUser(cmd));
    cmd[1]=L"2";assert(console.CmdMakeGhostUser(cmd));
    assert(CountGhostUsers(n,m)==2 && !n && !m);
    cmd.push_back(L"2");assert(!console.CmdMakeGhostUser(cmd));
    assert(!ValidGhostRequest(1,5.999,true) && ValidGhostRequest(1,6,true));
    assert(ValidGhostRequest(1000,1000,false) && !ValidGhostRequest(1001,1,false));
    cmd[3]=L"1";cmd[2]=L"5";assert(!console.CmdMakeGhostUser(cmd));
    cmd[2]=L"120";cmd[1]=L"999";assert(!console.CmdMakeGhostUser(cmd));
    cmd[1]=L"100";assert(console.CmdMakeGhostUser(cmd));
    assert(CountGhostUsers(n,m)==102 && n==100 && !m);
    now+=1000;UpdateGhostUsers();UpdateGhostUsers();
    assert(attempts==12 && CountGhostUsers(n,m)==102 && m==12);
    for(int i=0;i<10;++i){now+=50;UpdateGhostUsers();}
    assert(CountGhostUsers(n,m)==102 && m==100);
    users[2].m_movement.bMoving=users[2].m_movement.bAdvancing=false;
    walkable=false;now+=1000;UpdateGhostUsers();assert(!users[2].m_movement.bMoving);
    walkable=true;now+=1000;UpdateGhostUsers();assert(users[2].m_movement.bMoving);
    objects[3]=&other;objects[4]=NULL;objects[5]=&local;
    ForgetGhostUser(kFirstGhostGID+6,&users[6]);
    assert(CountGhostUsers(n,m)==98 && n==96);
    assert(console.CmdGhostUserCount(single) && !console.CmdClearGhostUser(cmd));
    assert(console.CmdClearGhostUser(single));
    assert(!other.removed && !local.removed && !users[6].removed);
    assert(!CountGhostUsers(n,m) && !roaming && !ClearGhostUsers());
    g_pLocalPlayer=NULL;assert(!console.CmdMakeGhostUser(cmd));
    puts("PASS ghost commands, cap, static/roaming, time slice, blocked path, restart, reused IDs and clear");
}
'@
    New-Item -ItemType Directory -Force build/tests | Out-Null
    @($pre,$console.Substring($start,$end-$start),$post) | Set-Content build/tests/ghost_users.cpp -Encoding ascii
    cmd /c 'call toolchain\env.cmd && cl /nologo /MT /EHsc /ISilkroadOnline\Client\client\Entity /Fobuild\tests\ghost_users.obj /Febuild\tests\ghost_users.exe build\tests\ghost_users.cpp && build\tests\ghost_users.exe'
    if ($LASTEXITCODE) {throw 'Ghost user tests failed'}
} finally { Pop-Location }

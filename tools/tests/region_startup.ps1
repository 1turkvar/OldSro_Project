$ErrorActionPreference='Stop'
$root=(Resolve-Path (Join-Path $PSScriptRoot '../..')).Path
Push-Location $root
try {
$dir='SilkroadOnline/Server/SR_GameServer'
$path="$dir/WorldLayerObjContainer.cpp"
$map=Get-Content $path -Raw
$game=Get-Content "$dir/Game.cpp" -Raw
$process=Get-Content "$dir/MainProcess.cpp" -Raw
$events=Get-Content "$dir/EventArg.cpp" -Raw
$old=(git show "d477259:$path") -join "`n"
if ($LASTEXITCODE) {throw 'Missing pre-fix revision d477259'}
function Get-RegionFragment($code,$begin,$end) {
    $i=$code.IndexOf($begin)
    if ($i -lt 0) {throw $begin}
    $j=$code.IndexOf($end,$i+$begin.Length)
    if ($j -lt 0) {throw $end}
    $code.Substring($i,$j-$i)
}
$src=@'
#include <windows.h>
#include <stdio.h>
#include <map>
#include <vector>
#include <algorithm>
#include <process.h>
#define CHECK(expr) do { if(!(expr)){printf("FAIL line %d %s\n",__LINE__,#expr);exit(1);} } while(0)
int failures=0;
void BSAssertFail(){++failures;}
struct CRegion{
    WORD server;
    BOOL online;
    int writes;
    CRegion(WORD index):server(index),online(TRUE),writes(0){}
    WORD GetBodyID(){return server;}
    void SetOnline(BOOL b){online=b;++writes;}
};
typedef std::map<DWORD,CRegion*> RegionMap;
struct CWorldMap{
    RegionMap regions;
    bool ready;
    CWorldMap():ready(false){}
    BOOL InitializeStructures(){return ready;}
    RegionMap* GetRegions(){return &regions;}
};
struct CGameWorld{
    CWorldMap* GetWorldMap(){return NULL;}
    RegionMap* GetRegionMap(){return NULL;}
};
struct CGameWorldMgr{
    typedef std::map<DWORD,CGameWorld*> WorldMap;
    WorldMap m_mapWorld;
    CGameWorld* FindWorld(WORD);
    void RequestGameWorlds(){CHECK(false);}
} mgr;
CGameWorldMgr* GetSingleton_CGameWorldMgr(){return &mgr;}
struct OldMap{static int SetGameServerOnline(WORD,BOOL);};
typedef std::map<WORD,CWorldMap*> WorldMapMap;
struct CMap{
    WorldMapMap m_mapWorld;
    CMap();
    ~CMap();
    void Clear();
    BOOL InitializeStructures();
    CWorldMap* FindWorldMap(WORD);
    static int SetGameServerOnline(WORD,BOOL);
};
CMap* g_pMap;
CMap* GetSingleton_CMap(){return g_pMap;}
std::map<WORD,int> g_mapShardGameServerIndex;
struct SERVER_BODY {WORD wID;int pShard,nState,pModule;};
int CertModule_FindByName(const char*){return 2;}
struct CMainProcess {void OnServerBodyStateChanged(SERVER_BODY*,int);};
typedef std::vector<SERVER_BODY*> ServerBodyList;
ServerBodyList bodies,*g_pServerBodyList=&bodies;
SERVER_BODY self={16,1,4,1},peer={42,1,5,1},*g_pSelfBody=&self;
struct CGame{
    std::vector<DWORD> m_vecGameServer;
    BOOL IsGameServerOnline(DWORD);
    void OnGameServerUp(WORD);
    void OnGameServerDown(WORD);
    void Snapshot();
} game;
CGame* GetSingleton_CGame(){return &game;}
'@
$src+="`n"+(Get-RegionFragment $events 'CGameWorld* CGameWorldMgr::FindWorld(' '// sub_5F6C90')
$src+=(Get-RegionFragment $old 'int CMap::SetGameServerOnline(' 'void* CMap::FindRegion(').Replace('CMap::','OldMap::')
$src+="namespace {`n"+(Get-RegionFragment $map 'CRITICAL_SECTION s_regionStateLock;' '    for (WorldMapMap::iterator it = m_mapWorld.begin();')
$src+="    m_mapWorld.clear();`n}`n"
$src+=(Get-RegionFragment $map 'BOOL CMap::InitializeStructures()' 'void CMap::OnShardMsg(')
$src+=(Get-RegionFragment $map 'int CMap::SetGameServerOnline(' 'void* CMap::FindRegion(')
$src+=(Get-RegionFragment $game 'BOOL CGame::IsGameServerOnline(' '// sub_411870')
$src+=(Get-RegionFragment $game 'void CGame::OnGameServerUp(' '// sub_4181D0')
$src+=(Get-RegionFragment $process 'void CMainProcess::OnServerBodyStateChanged(' '// 0x402bf0')
$src+="void CGame::Snapshot(){`n"+(Get-RegionFragment $game '// The other game servers of the farm' '// The town guard.')+"}`n"
$src+=@'
unsigned __stdcall Notify(void*){
    for(int i=0;i<2000;++i) CMap::SetGameServerOnline(16,(i%2)==0);
    return 0;
}
int main(){
    CHECK(OldMap::SetGameServerOnline(16,FALSE)==0 && failures==3);
    printf("PASS pre-fix: 3 assertions for body 16 offline\n");
    failures=0;
    CMap map;g_pMap=&map;
    CMainProcess mainProcess;
    mainProcess.OnServerBodyStateChanged(&self,5);
    CHECK(failures==0 && !game.IsGameServerOnline(16));
    CHECK(!map.InitializeStructures());
    CWorldMap world;
    CRegion a(1),b(1),other(2),edge(3);
    map.m_mapWorld[1]=&world;
    world.regions[1]=&a;world.regions[2]=&b;world.regions[3]=NULL;
    world.regions[4]=&other;world.regions[5]=&edge;
    g_mapShardGameServerIndex[16]=1;g_mapShardGameServerIndex[42]=2;g_mapShardGameServerIndex[65535]=3;
    CHECK(!map.SetGameServerOnline(42,FALSE));
    CHECK(!map.SetGameServerOnline(42,TRUE));
    CHECK(!map.SetGameServerOnline(65535,FALSE));
    CHECK(!map.InitializeStructures() && !a.writes && !other.writes);
    world.ready=true;
    CHECK(map.InitializeStructures() && !a.online && !b.online && other.online && !edge.online);
    CHECK(a.writes==1 && b.writes==1 && other.writes==1 && edge.writes==1);
    CHECK(map.InitializeStructures() && a.writes==1);
    CHECK(!map.SetGameServerOnline(1,TRUE) && !a.online);
    self.nState=5;
    mainProcess.OnServerBodyStateChanged(&self,4);
    CHECK(game.IsGameServerOnline(16) && a.online && b.online);
    CHECK(map.SetGameServerOnline(42,FALSE)==1 && !other.online && a.online);
    bodies.push_back(&self);bodies.push_back(&peer);
    mainProcess.OnServerBodyStateChanged(&peer,4);
    game.Snapshot();game.Snapshot();
    CHECK(!failures && game.m_vecGameServer.size()==2 && other.online);
    peer.nState=4;
    mainProcess.OnServerBodyStateChanged(&peer,5);
    CHECK(!other.online && a.online && !game.IsGameServerOnline(42));
    peer.nState=5;
    mainProcess.OnServerBodyStateChanged(&peer,4);
    CHECK(other.online && game.IsGameServerOnline(42));
    puts("PASS production state callback: local 5->4->5, peer join/snapshot/drop/rejoin");
    map.Clear();map.SetGameServerOnline(16,FALSE);map.Clear();
    map.m_mapWorld[1]=&world;
    CHECK(map.InitializeStructures() && a.online);
    printf("PASS deferred replay, last state, server mapping, missing/failed world, peer snapshot, cleanup\n");
    for(int i=0;i<40;++i){
        map.Clear();map.m_mapWorld[1]=&world;
        HANDLE h=(HANDLE)_beginthreadex(NULL,0,Notify,NULL,0,NULL);
        CHECK(h!=NULL && map.InitializeStructures());
        CHECK(WaitForSingleObject(h,10000)==WAIT_OBJECT_0);CloseHandle(h);
        CHECK(!a.online && !b.online && !failures);
        CHECK(map.SetGameServerOnline(16,TRUE)==2);
    }
    puts("PASS 40 initialization races, 80000 notifications, zero assertions");
}
'@
New-Item -ItemType Directory -Force build/tests|Out-Null
Set-Content build/tests/region_startup.cpp $src -Encoding ascii
cmd.exe /d /c "call toolchain\env.cmd && cl /nologo /O2 /MT /EHsc /Fobuild\tests\region_startup.obj /Febuild\tests\region_startup.exe build\tests\region_startup.cpp && build\tests\region_startup.exe"
if ($LASTEXITCODE) {throw 'Region startup regression failed'}
} finally {Pop-Location}

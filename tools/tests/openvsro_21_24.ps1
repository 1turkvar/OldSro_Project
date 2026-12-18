$ErrorActionPreference='Stop'
Set-Location (Join-Path $PSScriptRoot '../..')
function Get-Fragment($text,$start,$end) {
    $i=$text.IndexOf($start)
    if($i -lt 0){throw $start}
    $j=$text.IndexOf($end,$i+$start.Length)
    if($j -lt 0){throw $end}
    $text.Substring($i,$j-$i)
}
$move=Get-Content SilkroadOnline/Client/client/Core/SMovementCtl.cpp -Raw
$app=Get-Content JMX_ServerFramework/ServerFramework/ServerApp.cpp -Raw
$src=@'
#include <stdio.h>
#include <math.h>
#include <assert.h>
#include <string.h>
#include <stdlib.h>
#undef assert
#define assert(x) do { if(!(x)){printf("FAIL line %d %s\n",__LINE__,#x);exit(1);} } while(0)
struct Vector3 {float x,y,z;};
struct NavPlace : Vector3 {NavPlace(){memset(this,0,sizeof(*this));} int dw00,dw04,w0A,wRegionID;};
struct Pos {NavPlace place;};
struct Owner {
    NavPlace m_vLocalPos;
    int m_wRegionId;
    NavPlace GetCurrentPlace(){return m_vLocalPos;}
};
float ComputeRegionDistanceXZ(NavPlace* a,NavPlace* b,Vector3* v){
    v->x=b->x-a->x;v->y=0;v->z=b->z-a->z;
    return sqrtf(v->x*v->x+v->z*v->z);
}
enum {MODE_NONE=0, MODE_TO_POSITION=1, DIR=2};
'@
$src+="`n"+(Get-Fragment $move '    const float  kArrivalPassRange' '    // CGInterface derives')
$src+=@'
bool step(Pos& serverPos,Pos serverDest,Vector3 vServerDir,float fStep,int byMode){
    int bMoving=1,bAdvancing=0;
'@
$src+=Get-Fragment ($move.Substring($move.IndexOf('int SMovementCtl::StepMovement()'))) '    int bArrived = 0;' '    DWORD dwResult = g_pRegionManager->ResolveMove'
$src+=@'
    serverPos.place=next;return bArrived!=0;
}
bool advance(Owner* pOwner,Pos destPos,Vector3 vDirection,float fDistance,int byMode){
    float fSpeedScale=1;
'@
$src+=Get-Fragment ($move.Substring($move.IndexOf('int SMovementCtl::AdvanceMovement('))) '    int bArrived = 0;' '    DWORD dwResult = g_pRegionManager->ResolveMove'
$src+=@'
    pOwner->m_vLocalPos=next;return bArrived!=0;
}
bool first,second;int called,logs;
bool InitLocalData(){assert(called++==0);return first;}
bool OnLocalDataInitialized(){assert(called++==1);return second;}
void InitMonitorCounters(){assert(called++==2);}
struct Body {int byDivisionID;} body={15},*g_pSelfBody=&body;
struct Global {const char* szServiceName;} g_ServerGlobals={"sample"};
int g_dwSelfDivisionID;
void LogPrintf(int,const char* fmt,const char*){logs=strstr(fmt,"successfully")?1:-1;}
void start(){
    enum {SERVER_CONTROL_INIT_LOCAL_DATA=1};
    switch(1){
'@
$src+=Get-Fragment $app '    case SERVER_CONTROL_INIT_LOCAL_DATA:' '        break;'
$src+=@'
    }
}
int main(){
    int rates[]={60,144,250};
    Vector3 dir={0.6f,0,0.8f};
    for(int p=0;p<2;p++)for(int i=0;i<3;i++){
        Pos a={},b={};a.place.x=a.place.z=p?18000.f:500.f;
        b.place.x=a.place.x+60;b.place.z=a.place.z+80;
        int f=0; do{++f;assert(f<5*rates[i]);}while(!step(a,b,dir,30.f/rates[i],MODE_TO_POSITION));
        assert(a.place.x==b.place.x && a.place.z==b.place.z);
        printf("PASS start=%d fps=%d frame=%d\n",p?18000:500,rates[i],f);
    }
    Owner owner={};Pos dest={};Vector3 east={1,0,0};
    dest.place.x=-10;
    assert(!advance(&owner,dest,east,1,MODE_TO_POSITION) && owner.m_vLocalPos.x==1);
    dest.place.x=1.05f;dest.place.z=0.3f;
    assert(advance(&owner,dest,east,0.1f,MODE_TO_POSITION) && fabs(owner.m_vLocalPos.z-0.3f)<0.00001f);
    Pos a={};assert(!step(a,dest,east,1,DIR) && a.place.x==1 && !a.place.z);
    for(int k=0;k<4;++k){
        first=(k&1)!=0;second=(k&2)!=0;called=logs=g_dwSelfDivisionID=0;start();
        assert(called==3 && g_dwSelfDivisionID==15);
#ifdef JMX_FRAMEWORK_2011
        assert(logs==1);
#else
        assert(logs==(first && second?1:-1));
#endif
    }
    puts("PASS near/far owner, directional movement, four startup combinations");
}
'@
New-Item -ItemType Directory -Force build/tests|Out-Null
Set-Content -Encoding ascii build/tests/open2124.cpp $src
foreach($version in 'legacy','2011'){
    $flag=if($version -eq '2011'){'/DJMX_FRAMEWORK_2011'}else{'/UJMX_FRAMEWORK_2011'}
    $out="build\tests\open2124_$version"
    cmd.exe /d /c "call toolchain\env.cmd && cl /nologo /O2 /MT /EHsc $flag /Fo$out.obj /Fe$out.exe build\tests\open2124.cpp && $out.exe"
    if($LASTEXITCODE){throw $version}
}
$gs='SilkroadOnline/Server/SR_GameServer'
$checks=@{
    'Game.cpp'=@('GetSingleton_CGameWorldMgr()->DeleteWorlds();')
    'WorldMap.cpp'=@('CanReturnTo(m_wWorldID) == 1 && pRegion->IsActive() == 1')
    'WorldLayerObjContainer.cpp'=@('delete pMap;', 'm_mapWorld.clear();')
    'GameServer.cpp'=@('if (g_bGameServerWatchdogRun)')
    'GObjNPC.cpp'=@('byValue = (BYTE)it->dwKind;')
    'GObjPC.cpp'=@('pPC->SendError(0xB034, (WORD)pJob->m_n68);')
    'Object/GObjPC_MsgHandler.cpp'=@('SendError(MSG_PARTY_INVITE_ACK, wResult);',
        'SendError(MSG_GUILD_DISBAND_ACK, GUILD_ERROR_PERMISSION);',
        'MSG_FMARKET_ENTER_ACK, FMARKET_ERROR_BLOCKED2);',
        'MSG_CAMP_B471_ACK, wResult);','MSG_CAMP_LEAVE_ACK, CAMP_ERROR_LEAVE);')
}
foreach($file in $checks.Keys){
    $code=Get-Content (Join-Path $gs $file) -Raw
    $offset=0
    foreach($part in $checks[$file]){
        $found=$code.IndexOf($part,$offset)
        if($found -lt 0){throw "$file missing $part"}
        if($file -eq 'WorldLayerObjContainer.cpp'){$offset=$found+$part.Length}
    }
}
Write-Output 'PASS shutdown and ACK source checks'

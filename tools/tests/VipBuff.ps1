$ErrorActionPreference='Stop'
Push-Location "$PSScriptRoot/../.."
try {
    $src=Get-Content SilkroadOnline/Server/SR_GameServer/VipBuffManager.inl -Raw
    $start=$src.IndexOf('    static void Apply(')
    $end=$src.IndexOf('    void Enter(', $start)
    if($start -lt 0 -or $end -le $start){throw 'Missing VIP bonus function'}
    $network=Get-Content SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp -Raw
    $receive=$network.IndexOf('void CNetProcessIn::OnVipBuff(')
    $next=$network.IndexOf('void CNetProcessIn::OnTitleAchievementAnswer(', $receive)
    if($receive -lt 0 -or $next -le $receive){throw 'Missing VIP packet reader'}
    $pre=@'
#include <windows.h>
#include <stdio.h>
#include <assert.h>
#include <map>
#include "SilkroadOnline/VipBuff.h"
struct CMsgStreamBuffer {
    BYTE data[8];int m_nWritten,m_nRead;
    void SkipRemaining(){m_nRead=m_nWritten;}
    template<class T>CMsgStreamBuffer& operator>>(T& value){
        assert(m_nRead+sizeof(value)<=m_nWritten);
        memcpy(&value,data+m_nRead,sizeof(value));m_nRead+=sizeof(value);return *this;
    }
};
struct CNetProcessIn { void OnVipBuff(CMsgStreamBuffer* msg); };
DWORD received=0;BYTE grade=0;
void ApplyVipStatus(DWORD gid,BYTE tier){received=gid;grade=tier;}
PACKET_READER
namespace VipBuff {
struct Keeper {
    float val[200];int kind[200];DWORD owner[200];
    Keeper(){ZeroMemory(this,sizeof(*this));}
    void Set(WORD p,int k,DWORD key,float v){assert(p<200);val[p]=v;kind[p]=k;owner[p]=key;}
    void RemoveFromAll(DWORD key){for(int i=0;i<200;++i)if(owner[i]==key)val[i]=0;}
};
struct TestKeeper: Keeper {void Update(){}};
struct CGObjPC {
    TestKeeper m_Param;
    int hp,mp,sends;
    CGObjPC():hp(100),mp(100),sends(0){}
    int GetMaxHP(){return 100+(int)m_Param.val[3];}
    int GetMaxMP(){return 100+(int)m_Param.val[4];}
    int GetCurHP(){return hp;} int GetCurMP(){return mp;}
    void SetCurHP(int v){hp=v;} void SetCurMP(int v){mp=v;}
    void UpdateSpeed(){} void SendCharStats(){++sends;} void SendVitalChange(){}
};
typedef std::map<DWORD,BYTE> Grades;
Grades grades;bool valid=true;BYTE source;
struct Online { DWORD jid;BYTE tier; };
void Send(CGObjPC*,CGObjPC*,BYTE){}
#define GameLog_Write(...) ((void)0)
'@
    $post=@'
}
int main(){
    using namespace VipBuff;
    CNetProcessIn client;CMsgStreamBuffer packet={{0x78,0x56,0x34,0x12,6,0},0,0};
    for(int size=0;size<=6;++size){
        received=grade=0;packet.m_nRead=0;packet.m_nWritten=size;
        client.OnVipBuff(&packet);assert(packet.m_nRead==size);
        assert(size==5?(received==0x12345678 && grade==6):received==0);
    }
    packet.m_nWritten=5;packet.m_nRead=0;packet.data[4]=7;
    client.OnVipBuff(&packet);assert(received==0);
    packet.m_nRead=0;packet.data[4]=0;client.OnVipBuff(&packet);
    assert(received==0x12345678 && grade==0);
    assert(Tier(-1,1)==0 && Tier(0,1)==0 && Tier(1,1)==Iron && Tier(99,1)==Iron);
    assert(Tier(100,1)==Bronze && Tier(299,1)==Bronze && Tier(300,1)==Silver && Tier(999,1)==Silver);
    assert(Tier(1000,1)==Gold && Tier(4999,1)==Gold && Tier(5000,11)==Platinum);
    assert(Tier(5000,10)==Top && Tier(5000,1)==Top && Tier(5000,0)==Platinum);
    assert(Tier(5000000000i64,11)==Platinum && Get(255).attack==0);
    assert(GaugeChance(800,Top)==880 && GaugeChance(800,Platinum)==800 && GaugeChance(9999,Top)==10000);
    assert(!AllowsMacro(Silver,false) && AllowsMacro(Gold,false) && !AllowsMacro(Gold,true) && AllowsMacro(Platinum,true));
    CGObjPC pc;Online s={42,0};Keeper& k=pc.m_Param;
    k.Set(1,0,99,10);
    for(int from=0;from<=6;++from)for(int to=0;to<=6;++to){
        grades[42]=(BYTE)from;Apply(&pc,s,true);
        if(from==2 || from==3)pc.hp=pc.mp=105;
        grades[42]=(BYTE)to;Apply(&pc,s,false);
        int sends=pc.sends;
        Apply(&pc,s,false);assert(sends==pc.sends && s.tier==to && k.val[1]==10);
        int hp=to==2 || to==3 ? 5:0;
        assert(k.val[3]==hp && k.val[4]==hp && pc.hp<=100+hp && pc.mp<=100+hp);
        assert(k.val[11]==(to<2?0:to==2?5:10) && k.val[9]==(to>=5?10:0));
        assert(k.val[23]==(to<5?0:to==5?5:10) && k.val[24]==k.val[23]);
        for(int i=128;i<=131;++i)assert(k.val[i]==(to<4?0:to==6?20:10) && k.kind[i]==0);
        for(int j=174;j<=177;++j)assert(k.val[j]==(to<4?0:to==4?-5:-10) && (!k.val[j] || k.kind[j]==2));
    }
    valid=false;Apply(&pc,s,false);assert(!s.tier && !k.val[128] && !k.val[11]);
    puts("PASS VIP packets, thresholds, Top 10, macro, Hwan, 49 transitions, refresh, expiry (mock keeper)");
}
'@
    New-Item -ItemType Directory -Force build/vip-tests |Out-Null
    $pre=$pre.Replace('PACKET_READER',$network.Substring($receive,$next-$receive))
    ($pre+[Environment]::NewLine+$src.Substring($start,$end-$start)+$post)|Set-Content build/vip-tests/test.cpp -Encoding ascii
    cmd /c 'call toolchain\env.cmd && cl /nologo /EHsc /MT /I. build\vip-tests\test.cpp /Fobuild\vip-tests\test.obj /Febuild\vip-tests\test.exe && build\vip-tests\test.exe'
    if($LASTEXITCODE){throw 'VIP test failed'}
} finally {Pop-Location}

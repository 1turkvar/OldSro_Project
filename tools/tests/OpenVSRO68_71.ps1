$ErrorActionPreference='Stop'
Push-Location (Join-Path $PSScriptRoot '../..')
try {
    function Get-SourceSlice($path,$begin,$end) {
        $body=(Get-Content -LiteralPath $path -Raw).Replace([string][char]13,'')
        $i=$body.IndexOf($begin)
        if ($i -lt 0) {throw "$path missing $begin"}
        $j=$body.IndexOf($end,$i+$begin.Length)
        if ($j -lt 0) {throw "$path missing $end"}
        $body.Substring($i,$j-$i)
    }
    $shop='SilkroadOnline/Server/SR_GameServer/GPackageItem.cpp'
    $code=@'
#include <winsock2.h>
#include <windows.h>
#include <stdio.h>
#include <string>
#include <list>
#include "TacticsBudget.h"
#define CHECK(x) do {if(!(x)){printf("FAIL line %d: %s\n",__LINE__,#x);exit(1);}}while(0)
#define BSAssertFail() CHECK(false)
@POOL@
struct Unit {
    DWORD id;
    void SetID(DWORD n){id=n;}
    DWORD GetID(){return id;}
};
static CTacticsBudget pending;
enum {COS_OP_ADD_NEW=0,COS_OP_LOAD=3};
enum {AQ_TYPE_COS_MANIPULATOR=5,COS_ERROR_SUMMON_FAILED=0x1811};
struct AQ_Base {int m_nType;};
struct AQ_COSManipulator: AQ_Base {
    int m_nKind;DWORD m_dwOwnerID;
    AQ_COSManipulator(int kind,DWORD id):m_nKind(kind),m_dwOwnerID(id){m_nType=AQ_TYPE_COS_MANIPULATOR;}
};
struct CGameAI {
    static DWORD ReleaseSummon(const void* job){return pending.Release(job);}
};
struct CGObjChar {
    DWORD m_dwGameID;bool pc;int locks;
    bool IsPC(){return pc;}
    void SetAsyncQueryPending(int busy){locks+=busy?1:-1;}
};
struct CGObjPC:CGObjChar {DWORD character;DWORD GetCharID(){return character;}};
static CGObjPC owner;
CGObjChar* GObj_Cast(CGObjChar* p){return p;}
struct CGame {static CGObjChar* FindObjectByID(DWORD id){return id ? &owner : NULL;}};
@RESOLVE@
struct Queue {
    bool accept;
    bool PostJobToTask(AQ_Base* job,int){
        owner.SetAsyncQueryPending(1);
        if(!accept){
            pending.Release(job);
            static_cast<AQ_COSManipulator*>(job)->m_dwOwnerID=0;
        }
        return accept;
    }
};
BOOL post(AQ_Base* pJob,Queue* pMain){
    int pTask=1;
@QUEUE@
}
struct Manager {bool ok;bool PostLoadJob(DWORD,DWORD){return ok;}};
int loadPet(Manager* pMgr,WORD* pwResult){
    DWORD dwCOSID=1,dwArg2=2;
    BYTE* pEntry=NULL;
@LOAD@
    return -1;
}
#define BSMessageBoxPrintf printf
#define BSAssertDialog(a,b,c) true
#define REF_PRICE_CURRENCY_COUNT 16
struct RefPrice {
    DWORD dwMask;
    __int64 aCost[16];
    RefPrice(){memset(this,0,sizeof(*this));}
    static const int* GetCurrencyTypeTable();
    static BOOL AllCurrenciesOfKind(int,DWORD,const int*);
    static BOOL HasOnlyAllowedCurrencies(DWORD,const int*);
    __int64 GetSilkCost() const;
    void SetCost(int,__int64);
};
struct RefPricePolicyOfItem {int PaymentDevice,Cost;};
struct RefPackageItem {
    RefPrice Price;
    std::string CodeName128;
    void ValidateCost(const RefPricePolicyOfItem&);
    void add(int d,int c){RefPricePolicyOfItem row={d,c};ValidateCost(row);}
};
@PRICES@
struct Player {
    int m_adw2188[3];
    void SetSilk(int a,int b,int c,int){m_adw2188[0]=a;m_adw2188[1]=b;m_adw2188[2]=c;}
};
bool Shop_IsIntAmount(__int64 n){return n>=0 && n<=0x7ffffffe;}
RefPrice* Shop_GetUpdatePrice(RefPrice* p){return p;}
int checkPayment(Player* pPC,RefPrice* pPrice,RefPrice* pUpdate){
    DWORD dwMask;
@CHECK@
    return 1;
}
void pay(Player* pPC,RefPrice* pPrice,RefPrice* pPaid){
@PAY@
}
int chest(Player* player,RefPrice& price,RefPrice& paid,int expectedOwn,int expectedGift){
@CHEST@
    CHECK(own==expectedOwn && gift==expectedGift);
    return 1;
}
struct Packet {
    BYTE data[11]; int pos;
    template<class T> void ReadBytes(T* dest,int n){
        CHECK(n<=sizeof(T) && pos+n<=11);
        memcpy(dest,data+pos,n);pos+=n;
    }
};
typedef std::wstring LWString;
struct TextManager {
    const LWString* GetText(int){CHECK(false);return NULL;}
} g_TextStringManager;
struct PetRef {int strNameStrID;};
void pet(ULONGLONG value,int byType=3){
    Packet p={{0},0};Packet* pMsg=&p;
    memcpy(p.data,&value,8);p.data[8]=27;p.data[9]=0x34;p.data[10]=0x12;
    DWORD dwQwordLo=0,dwQwordHi=0;BYTE byField12=0;WORD wHunger=0;
    LWString strName;PetRef ref={0};PetRef* pCharData=&ref;
@PET@
    if(byType==2){CHECK(!p.pos && wHunger==10000 && !dwQwordLo && !dwQwordHi);return;}
    CHECK(p.pos==11 && byField12==27 && wHunger==0x1234);
    CHECK(((ULONGLONG(dwQwordHi)<<32)|dwQwordLo)==value);
}
struct Frame {
    HWND m_hWnd, child;
    void ClearPlugins(){CHECK(!IsWindow(m_hWnd) && !IsWindow(child));}
};
void closeFrame(bool closed){
    Frame frame;
    frame.m_hWnd=CreateWindowA("STATIC","",WS_POPUP,0,0,1,1,NULL,NULL,NULL,NULL);
    frame.child=CreateWindowA("STATIC","",WS_CHILD,0,0,1,1,frame.m_hWnd,NULL,NULL,NULL);
    CHECK(frame.m_hWnd && frame.child);
    if(closed)CHECK(DestroyWindow(frame.m_hWnd));
@CLOSE@
}
int main(){
    pet(0,2);pet(0);pet(0xffffffff);pet(0x100000000ui64);pet(0x76543210abcdef98ui64);
    puts("PASS 71 EXP, level, hunger and cursor");
    for(int first=0;first<2;++first){
        RefPackageItem pkg;
        if(first)pkg.add(2,10);
        pkg.add(4,0);pkg.add(16,0);
        if(!first)pkg.add(2,10);
        RefPrice paid;
        Player p={{9,25,30}};
        CHECK(pkg.Price.dwMask==2 && checkPayment(&p,&pkg.Price,&paid)==0x1880);
        p.m_adw2188[0]=20;
        paid.aCost[4]=1;
        CHECK(checkPayment(&p,&pkg.Price,&paid)==2);
        paid.aCost[4]=0;
        CHECK(checkPayment(&p,&pkg.Price,&paid)==1 && chest(&p,pkg.Price,paid,10,0)==1);
        pay(&p,&pkg.Price,&paid);
        CHECK(p.m_adw2188[0]==10 && p.m_adw2188[1]==25 && p.m_adw2188[2]==30);
        pkg.add(4,10);pkg.add(16,10);paid.aCost[4]=2;
        CHECK(pkg.Price.dwMask==22 && checkPayment(&p,&pkg.Price,&paid)==1);
        CHECK(chest(&p,pkg.Price,paid,0,8)==1);
        pay(&p,&pkg.Price,&paid);
        CHECK(p.m_adw2188[0]==10 && p.m_adw2188[1]==17 && p.m_adw2188[2]==28);
    }
    puts("PASS 68 payment mask, insufficient funds, bag and chest split");
    CTacticsBudget b;int x,y;
    AI::CInstancePool<Unit> pool;
    CHECK(pool.Initialize(3) && pool.GetFreeCount()==3);
    Unit* firstUnit=pool.Alloc();
    CHECK(firstUnit && firstUnit->GetID()==1 && pool.Alloc() && pool.Alloc());
    CHECK(!pool.GetFreeCount() && !pool.Alloc() && pool.Free(firstUnit));
    CHECK(pool.GetFreeCount()==1 && pool.Alloc()==firstUnit);
    AQ_COSManipulator job(COS_OP_ADD_NEW,55);
    owner.pc=true;owner.character=10;owner.m_dwGameID=55;
    Queue queue={false};
    owner.locks=2;
    CHECK(pending.Hold(&job,10,1,1) && !post(&job,&queue) && owner.locks==2);
    CHECK(pending.CanSpawn(1,0,true));
    job.m_dwOwnerID=55;
    queue.accept=true;
    CHECK(post(&job,&queue) && owner.locks==3);
    owner.SetAsyncQueryPending(0);
    Manager mgr={false};WORD result=1;
    CHECK(!loadPet(&mgr,&result) && result==COS_ERROR_SUMMON_FAILED);
    mgr.ok=true;CHECK(loadPet(&mgr,&result)==1 && result==1);
    CHECK(pending.Hold(&job,10,1,1) && ResolveCOSOwner(&job)==&owner && !ResolveCOSOwner(&job));
    job.m_nKind=COS_OP_LOAD;
    CHECK(pending.Hold(&job,11,1,1) && !ResolveCOSOwner(&job));
    owner.m_dwGameID=56;
    CHECK(pending.Hold(&job,10,1,1) && !ResolveCOSOwner(&job));
    job.m_dwOwnerID=0;
    CHECK(pending.Hold(&job,10,1,1) && !ResolveCOSOwner(&job) && pending.CanSpawn(1,0,true));
    CHECK(b.ReadCount(NULL,50000,50000,500000)==50000);
    CHECK(b.ReadCount("999999",50000,50000,500000)==500000);
    CHECK(b.ReadCount("49999",50000,50000,500000)==50000);
    CHECK(b.ReadCount("50000",1000,0,25000)==25000);
    CHECK(b.ReadCount("0",1000,0,25000)==0 && b.ReadCount("bad",1000,0,25000)==1000);
    CHECK(b.CanSpawn(1001,1000,false) && !b.CanSpawn(1000,1000,false));
    CHECK(b.CanSpawn(1,1000,true) && !b.CanSpawn(0,1000,true));
    CHECK(b.Hold(&x,10,1,1) && !b.Hold(&y,11,1,1) && !b.CanSpawn(1,0,true));
    CHECK(!b.Hold(&x,10,1,5) && b.Release(&x)==10 && !b.Release(&x));
    CHECK(!b.Hold(&x,10,3,2) && b.Hold(&x,10,3,4) && b.Hold(&y,11,1,4));
    CHECK(!b.CanSpawn(4,0,false) && b.Release(&y)==11 && b.CanSpawn(4,0,true));
    CHECK(b.Release(&x)==10 && b.Hold(&y,12,4,4) && b.Release(&y)==12);
    puts("PASS 69 bounds, last slot, concurrent pending jobs, cancel and reuse");
    closeFrame(true);closeFrame(false);
    puts("PASS 70 closed and live Win32 frames with child");
}
'@
    $code=$code.Replace('@POOL@',(Get-SourceSlice 'SilkroadOnline/Server/SR_GameServer/InstancePool.h' 'namespace AI' '// namespace AI'))
    $code=$code.Replace('@RESOLVE@',(Get-SourceSlice 'SilkroadOnline/Server/SR_GameServer/AsyncQuery.cpp' 'static CGObjPC* ResolveCOSOwner' 'bool AQ_COSManipulator::OnComplete()'))
    $pc='SilkroadOnline/Server/SR_GameServer/GObjPC.cpp'
    $code=$code.Replace('@QUEUE@',(Get-SourceSlice $pc 'DWORD summonOwner = 0;' "`n}`n`n/// sub_4E7250"))
    $code=$code.Replace('@LOAD@',(Get-SourceSlice $pc "if (!pEntry)`n    {`n        if (!pMgr->PostLoadJob" '    CGObj* pCOS = *(CGObj**)(pEntry'))
    $code=$code.Replace('@PRICES@',(Get-SourceSlice 'SilkroadOnline/Server/ServerCommon/RefDataShop.cpp' 'static const int s_anCurrencyType' '// Lookups by country'))
    $code=$code.Replace('@CHECK@',(Get-SourceSlice $shop '    dwMask = pPrice->dwMask;' '    if (pPrice->dwMask & 8)'))
    $code=$code.Replace('@PAY@',(Get-SourceSlice $shop  "DWORD dwMask = pPrice->dwMask;`n    if (!(dwMask & 4)" "`n}`n`n// sub_618FE0"))
    $code=$code.Replace('@CHEST@',(Get-SourceSlice $shop 'const __int64 point=(price.dwMask' '    const BYTE count=ShopGoods_ClampBuyCount'))
    $code=$code.Replace('@PET@',(Get-SourceSlice 'SilkroadOnline/Client/client/ResInfo/CCOSDataMgr.cpp' 'if (byType == 3)' '    // High-flag'))
    $code=$code.Replace('@CLOSE@',(Get-SourceSlice 'JMX_CommonServers/Tools/ServiceManager/SMC/WinMain.cpp' 'if (IsWindow(frame.m_hWnd))' 'g_ServerArchitecture.Clear();'))
    New-Item build/tests/pr6871 -ItemType Directory -Force|Out-Null
    Set-Content build/tests/pr6871/test.cpp $code -Encoding ascii
    cmd.exe /d /c "call toolchain\env.cmd && cl /nologo /MT /EHsc /ISilkroadOnline\Server\SR_GameServer /Fobuild\tests\pr6871\ /Febuild\tests\pr6871\test.exe build\tests\pr6871\test.cpp user32.lib"
    if($LASTEXITCODE){throw 'Build failed'}
    & ./build/tests/pr6871/test.exe
    if($LASTEXITCODE){throw 'Regression failed'}
} finally {Pop-Location}

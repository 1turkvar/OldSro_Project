$ErrorActionPreference='Stop'
Push-Location "$PSScriptRoot/../.."
try {
    $src=Get-Content SilkroadOnline/Client/client/Windows/CIFTitleWnd.cpp -Raw
    $i=$src.IndexOf('namespace T=TitleAchievementCommon;')
    $j=$src.IndexOf('CIFTitleWnd::CIFTitleWnd()')
    if($i -lt 0 -or $j -le $i){throw 'Missing title reader'}
    $dir='build/title-tests'
    New-Item -ItemType Directory -Force $dir|Out-Null
    $prefix=@'
#include <windows.h>
#include <stdio.h>
#include <assert.h>
#include "SilkroadOnline/TitleData.h"
#include "SilkroadOnline/TitleAchievementCommon.h"
struct CMsgStreamBuffer {
    BYTE data[4096]; int m_nWritten,m_nRead; WORD m_wMsgID;
    void ReadBytes(void* p,int n){assert(m_nRead+n<=m_nWritten);memcpy(p,data+m_nRead,n);m_nRead+=n;}
    template<class V> void put(V v){assert(m_nWritten+sizeof(v)<=4096);memcpy(data+m_nWritten,&v,sizeof(v));m_nWritten+=sizeof(v);}
};
namespace {
'@
    $suffix=@'
void verify(CMsgStreamBuffer& msg) {
    Reader r={&msg};
    int size=msg.m_nWritten;
    for(int i=0;i<=size+1;i++){
        TitleCache next=cache;
        msg.m_nWritten=i; msg.m_nRead=0;
        assert(Parse(r,next)==(i==size));
        if(i==size) cache=next;
    }
    printf("PASS %04X size=%d with all truncations and trailing byte\n",msg.m_wMsgID,size);
}
int main(){
    CMsgStreamBuffer msg={0}; msg.m_wMsgID=T::Titles;
    msg.put<BYTE>(4);msg.put<DWORD>(_countof(titles));
    for(int i=0;i<_countof(titles);++i){
        assert(titles[i].id==i+1);
        msg.put<DWORD>(i+1);msg.put<BYTE>(titles[i].minutes?1:0);
        if(titles[i].minutes)msg.put<DWORD>(60);
    }
    verify(msg);assert(cache.owned[196] && cache.time[14]==60);
    msg.m_nWritten=0; msg.m_wMsgID=T::Progress;
    msg.put<BYTE>(0);msg.put<BYTE>(_countof(achievements));
    for(int i=0;i<_countof(achievements);i++){
        int id=achievements[i].id,count=0;
        msg.put<DWORD>(id);msg.put<BYTE>(1);
        for(int j=0;j<_countof(rules);++j) if(rules[j].achievement==id)count++;
        assert(count>0);msg.put<BYTE>(count);
        for(int j=0;j<_countof(rules);++j) if(rules[j].achievement==id){
            msg.put<DWORD>(rules[j].id);msg.put<unsigned __int64>(0x100000001ui64);
        }
    }
    verify(msg); assert(cache.progress[128]==0x100000001ui64);
    for(BYTE op=1;op<=3;++op){
        msg.m_wMsgID=T::Titles;msg.m_nWritten=0;
        msg.put<BYTE>(op);msg.put<DWORD>(14);
        if(op!=2){msg.put<BYTE>(1);msg.put<DWORD>(1234);}
        verify(msg);assert(cache.owned[14]==(op!=2) && cache.time[14]==(op==2?0:1234));
    }
    for(BYTE op=1;op<=4;++op){
        msg.m_wMsgID=T::Progress;msg.m_nWritten=0;
        msg.put<BYTE>(op);msg.put<DWORD>(op==1?128:92);
        if(op==1)msg.put<unsigned __int64>(0x200000002ui64);
        verify(msg);assert(op==1?cache.progress[128]==0x200000002ui64:cache.state[92]==op-1);
    }
    for(BYTE op=5;op<=6;++op){
        msg.m_wMsgID=T::Progress;msg.m_nWritten=0;
        msg.put<BYTE>(op);msg.put<BYTE>(1);msg.put<DWORD>(92);msg.put<DWORD>(128);
        verify(msg);assert(cache.state[92]==1 && cache.progress[128]==0);
        msg.m_nWritten=0;msg.put<BYTE>(op);msg.put<BYTE>(1);msg.put<DWORD>(91);msg.put<DWORD>(128);
        msg.m_nRead=0; Reader r={&msg};TitleCache next=cache;
        assert(!Parse(r,next));
    }
    return 0;
}
'@
    ($prefix+$src.Substring($i,$j-$i)+$suffix)|Set-Content "$dir/packets.cpp" -Encoding ascii
    cmd /c 'call toolchain\env.cmd && cl /nologo /MT /I. build\title-tests\packets.cpp /Fobuild\title-tests\packets.obj /Febuild\title-tests\packets.exe && build\title-tests\packets.exe'
    if($LASTEXITCODE){throw 'Title packet test failed'}
} finally {Pop-Location}

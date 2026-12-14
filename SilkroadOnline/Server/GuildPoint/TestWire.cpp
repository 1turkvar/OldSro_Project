#include <windows.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct CMsg {
    DWORD m_dwSessionID;
    BYTE data[64];
    int pos,len;
    CMsg():m_dwSessionID(8),pos(0),len(0){}
    WORD GetOpcode(){return 0xB8F7;}
    int GetUnreadSize(){return len-pos;}
    void SkipRemaining(){pos=len;}
    void WriteBytes(const void* p,int count){assert(len+count<=64);memcpy(data+len,p,count);len+=count;}
    void ReadBytes(void* p,int count){assert(pos+count<=len);memcpy(p,data+pos,count);pos+=count;}
    template<class T>CMsg& operator>>(T& value){ReadBytes(&value,sizeof(T));return *this;}
    void put(DWORD n){WriteBytes(&n,4);}
};
static int success=0,failure=0,unlocked=0,notifyCount=0;
struct CGObjPC {
    DWORD game,character;
    DWORD GetGameID(){return game;}
    DWORD GetCharID(){return character;}
};
static CGObjPC player={7,9};
CGObjPC* FindLockablePC(DWORD id){return id==19 ? &player : NULL;}
struct transaction {
    WORD m_wOpcode;
    virtual ~transaction(){}
    virtual void OnSuccess(CMsg*){++success;}
    virtual void OnFailure(WORD code){assert(code==2);++failure;}
    virtual void Unlock(){++unlocked;}
};
struct trs_sm_guildjob:transaction {
    DWORD m_dwRequester,m_dwOwnerID,m_dwParam1;
    BYTE m_byQueryType,m_abData[16];
    trs_sm_guildjob(){m_wOpcode=0xB8F7;m_dwRequester=19;m_dwOwnerID=7;m_dwParam1=9;
        m_byQueryType=42;memset(m_abData,1,16);}
    CGObjPC* DonationOwner() const;
};
struct COverlappedJobMgr {
    transaction* job;
    transaction* Find(DWORD id,int erase){assert(id==7);transaction* p=job;if(erase)job=NULL;return p;}
    BOOL OnJobResult(DWORD,CMsg*);
};
void BSAssertFail(){assert(false);}
enum {GUILD_OK=1,GUILD_ERR_FAILED=2,GUILD_ERR_GUILD_NOT_FOUND=3};
struct CGuild {};
CGuild* FindGuildT(DWORD id){assert(id==5);static CGuild guild;return &guild;}
WORD CommitDonation(CGuild*,int amount,DWORD character,int sp,const BYTE* key,DWORD mode,bool& publish){
    assert(character==9 && sp==20 && key[0]==1 && key[15]==1);
    publish=amount<=sp && mode==0;return amount<=sp ? 1 : 2;
}
void SendDonateSPResult(DWORD,DWORD,int){++notifyCount;}
void LogPrintf(int,const char*,...){}
static CMsg reply;
CMsg* AllocAck(DWORD owner){assert(owner==7);reply=CMsg();return &reply;}
void SendAck(DWORD session,CMsg*){assert(session==8);}
struct CGuildManager {void OnDonateSP42(CMsg*);};
#include "gp-wire.inc"
int main(){
    CGuildManager sm;
    COverlappedJobMgr gs;
    for(int i=0;i<3;i++){
        trs_sm_guildjob* job=new trs_sm_guildjob;
        gs.job=job;
        assert(job->DonationOwner()==&player);
        player.game=8;assert(!job->DonationOwner());player.game=7;
        player.character=10;assert(!job->DonationOwner());player.character=9;
        CMsg request;
        request.put(7);request.put(5);request.put(9);request.put(i==1 ? 21 : 5);
        request.put(20);request.WriteBytes(job->m_abData,16);request.put(i==2 ? 1 : 0);
        sm.OnDonateSP42(&request);
        assert(!request.GetUnreadSize());
        CMsg stale=reply;stale.data[1]=2;
        assert(!gs.OnJobResult(7,&stale) && gs.job==job);
        CMsg partial=reply;--partial.len;
        assert(!gs.OnJobResult(7,&partial) && gs.job==job);
        CMsg repeated=reply;
        assert(gs.OnJobResult(7,&reply) && !gs.job);
        assert(!gs.OnJobResult(7,&repeated));
    }
    assert(success==2 && failure==1 && unlocked==3 && notifyCount==1);
    puts("PASS: type 42, session, character, stale/partial/duplicate ACK, status, failure, unlock");
    return 0;
}

"""Exercise the production result reader and callback with deterministic dependencies."""
from pathlib import Path
import tempfile
import subprocess

root = Path(__file__).resolve().parents[1]
gs = root/'SilkroadOnline/Server/SR_GameServer'
job = (gs/'ResolveMaterialJob.inl').read_text('latin1')
header = (gs/'MakeStuff.h').read_text('latin1')
code = r"""
#include <stdio.h>
#include <stdlib.h>
#include "ResolveMaterialSQL.h"
#define CHECK(x) if (!(x)) { printf("Failed line %d\n",__LINE__); exit(1); }
enum { SQL_SUCCESS, SQL_NO_DATA, SQL_NULL_DATA=-1, SQL_C_SLONG=4, SQL_C_SBIGINT=-25 };
#define SQL_SUCCEEDED(x) ((x)==SQL_SUCCESS)
typedef int SQLINTEGER;
typedef short SQLSMALLINT;
struct Rows {int keys[4];int count,index;};
typedef Rows* SQLHSTMT;
int SQLNumResultCols(Rows*,short* c){*c=3;return 0;}
int SQLFetch(Rows*r){return ++r->index<r->count?SQL_SUCCESS:SQL_NO_DATA;}
int SQLMoreResults(Rows*){return SQL_NO_DATA;}
int SQLGetData(Rows*r,int col,int,void*p,int n,int*size){
    *size=n;
    if(col==1) *(int*)p=r->keys[r->index];
    else *(__int64*)p=col==2?80:180;
    return 0;
}
enum {MAKESTUFF_KIND_RESOLVE_MATERIAL=1,MAKESTUFF_KIND_COMPOUND=2,MSG_RESOLVE_EQUIP_ACK=0xB157,CHAR_STATE_MAKESTUFF=15,
      MSG_MAKESTUFF_STEP_ERR=0x3156,MSG_MAKESTUFF_ACK=0xB155};
struct PC_MAKESTUFF_STATE {
    DWORD by01,dw02,dw06,dw0A,dw0E;
    void Reset(){dw02=dw06=0;}
};
@pending@
struct CMsg {void WriteBytes(BYTE*,int){}};
struct CGObjPC {
    PC_MAKESTUFF_STATE m_MakeStuff;
    int errors,disconnects,acks,release,last;
    void SetCharacterState(int,int){}
    void Disconnect(int){++disconnects;}
    void SendError(int op,int){last=op;++errors;}
    CMsg* AllocMsgForPeer(int){static CMsg m;return &m;}
    void SendMsgToPeer(CMsg*){++acks;}
    DWORD GetGameID(){return 2;}
    DWORD GetJID(){return 3;}
} pc;
struct CGame {static CGObjPC* FindPCByCharID(DWORD id){return id==1?&pc:NULL;}};
void LogPrintf(int,const char*,DWORD,DWORD){}
struct Job {
    MaterialSQL::Plan plan;
    bool done,committed,allow;
    DWORD actor,game,jid,m_dwID,step,source;
    BYTE kind;
    int published;
    Job():done(false),committed(false),allow(true),actor(1),game(2),jid(3),
        m_dwID(8),step(0),source(15),kind(1),published(0){
        ZeroMemory(&pc,sizeof(pc));
        pc.m_MakeStuff.by01=1;pc.m_MakeStuff.dw02=MATERIAL_PENDING;
        pc.m_MakeStuff.dw06=8;pc.m_MakeStuff.dw0A=2;
        MaterialSQL::Change c={13,101,0,4,0,0};plan.push_back(c);
    }
    bool Publish(CGObjPC*){++published;return allow;}
    void OnUnpost(){++pc.release;}
    @player@
    @read@
    @finish@
};
int main(){
    { Job j;Rows r={{-2},1,-1};CHECK(j.ReadResult(&r) && !j.committed);
      j.OnComplete();j.OnComplete();CHECK(!j.published && pc.errors==1 && pc.release==1 && !pc.m_MakeStuff.dw02); }
    { Job j;Rows r={{13,-1},2,-1};CHECK(j.ReadResult(&r) && j.committed && j.plan[0].id==80 && j.plan[0].serial==180);
      j.OnComplete();j.OnComplete();CHECK(j.published==1 && pc.release==1 && pc.m_MakeStuff.dw02==1 && pc.m_MakeStuff.dw0E==1); }
    { Job j;Rows r={{13},1,-1};CHECK(!j.ReadResult(&r));j.OnFail();CHECK(pc.disconnects==1 && !j.published); }
    { Job j;Rows r={{-1},1,-1};CHECK(!j.ReadResult(&r)); }
    { Job j;Rows r={{13,13,-1},3,-1};CHECK(!j.ReadResult(&r)); }
    { Job j;Rows r={{14,-1},2,-1};CHECK(!j.ReadResult(&r)); }
    { Job j;j.game=4;j.committed=true;j.OnComplete();CHECK(!j.published && !pc.release && !pc.disconnects); }
    { Job j;j.jid=4;j.committed=true;j.OnComplete();CHECK(!j.published && !pc.release); }
    { Job j;j.m_dwID=9;j.committed=true;j.OnComplete();CHECK(!j.published && pc.disconnects==1); }
    { Job j;j.committed=true;j.allow=false;j.OnComplete();CHECK(pc.disconnects==1 && !pc.acks); }
    { Job j;j.committed=true;pc.m_MakeStuff.dw02=MATERIAL_CANCEL;j.OnComplete();CHECK(j.published==1 && pc.acks==1 && !pc.m_MakeStuff.dw02); }
    { Job j;j.committed=true;j.step=1;j.OnComplete();CHECK(j.published==1 && !pc.m_MakeStuff.dw02); }
    const BYTE kinds[]={MAKESTUFF_KIND_COMPOUND,MATERIAL_EQUIP};
    for (size_t i=0;i<ARRAYSIZE(kinds);++i) {
      const BYTE k=kinds[i];
      { Job j;j.kind=k;pc.m_MakeStuff.by01=k;pc.m_MakeStuff.dw0A=1;
        j.committed=true;j.OnComplete();j.OnComplete();CHECK(j.published==1 && pc.release==1 && !pc.m_MakeStuff.dw02); }
      { Job j;j.kind=k;pc.m_MakeStuff.by01=k;j.OnComplete();j.OnComplete();
        CHECK(pc.errors==1 && pc.last==(k==MAKESTUFF_KIND_COMPOUND?MSG_MAKESTUFF_ACK:MSG_RESOLVE_EQUIP_ACK) && !j.published); }
      { Job j;j.kind=k;j.committed=true;j.OnComplete();CHECK(!j.published && pc.disconnects==1); }
    }
    puts("PASS 18 result, ownership and replay scenarios");
}
"""
for key, text, start, stop in [
    ('pending',header,'enum { MATERIAL_PENDING','class CMakeStuff_ResolveMaterial :'),
    ('player',job,'CGObjPC* Player()', 'virtual void OnPost()'),
    ('read',job,'bool ReadResult(', 'virtual bool Execute()'),
    ('finish',job,'bool Finish(', '\n};')]:
    pos=text.index(start)
    code=code.replace('@'+key+'@',text[pos:text.index(stop,pos)])
with tempfile.TemporaryDirectory(dir=root/'build') as tmp:
    Path(tmp,'test.cpp').write_text(code,encoding='latin1')
    for opts in [['/Od','/RTC1'],['/O2']]:
        subprocess.run(['cl','/nologo','/MT','/EHa','/GS','/W4','/I'+str(gs),*opts,'test.cpp'],
                       check=True,cwd=tmp)
        subprocess.run([str(Path(tmp,'test.exe'))],cwd=tmp,check=True,timeout=20)

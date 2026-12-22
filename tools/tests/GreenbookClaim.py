# Run from project root with Python 3, PowerShell, VC8 and local SRO_VT_ACCOUNT.
import subprocess
from pathlib import Path

root = Path(__file__).resolve().parents[2]
src = root / 'JMX_CommonServers/GlobalManager'
out = root / 'build/greenbook-check'
out.mkdir(exist_ok=True, parents=True)
jobs = (src/'GlobalManagerJobs.cpp').read_text(encoding='latin1')
main = (src/'GlobalManagerMainProcess.cpp').read_text(encoding='latin1')
job = 'COverlapJob_ResetPlayTimeOfGlobalServer'


def method(text, start):
    pos = text.index(start)
    return text[pos:text.index('\n}', pos)+2] + '\n'


cpp = r'''
#include <windows.h>
#include <strsafe.h>
#include <stdio.h>
#include <string>
#include <vector>
#include <assert.h>
#include <time.h>
DWORD clockNow=1797858000;
int resets=0, sends=0, queued=0, errors=0, rc=0, releases=0;
bool failQueue=false, failAlloc=false;
LONG sqlValue;
void LogPrintf(int level, const char* fmt,...){ if(level) ++errors; }
void BSAssertFail(){assert(false);}
struct CDateTime {
    __time32_t t;
    CDateTime(DWORD v):t(v){}
    CDateTime(int y,int m,int d,int,int,int){
        tm tt={0};tt.tm_year=y-1900;tt.tm_mon=m-1;tt.tm_mday=d;tt.tm_isdst=-1;t=_mktime32(&tt);
    }
    static CDateTime GetCurrent(){return CDateTime(clockNow);}
    int GetYear(){return _localtime32(&t)->tm_year+1900;}
    int GetMonth(){return _localtime32(&t)->tm_mon+1;}
    int GetDay(){return _localtime32(&t)->tm_mday;}
    DWORD GetTime(){return t;}
};
struct CTask{} owner;
struct Query {
    int m_nSession,m_nRowSize,m_nBufferSize;
    DWORD m_dwParam;
    BYTE* m_pBuffer;
    void* m_pSession;
    int ExecuteFormat(const char*,const char*){*(LONG*)m_pBuffer=sqlValue;return rc;}
};
void* g_pAccountDBSession=0;
struct COverlapJob_ResetPlayTimeOfGlobalServer {
    Query m_Query;
    CTask* m_pOwner;
    DWORD m_dwTime;
    int m_nType,m_bTimedOut,m_nState;
    std::string m_strQuery;
    void Init(CTask* t){m_pOwner=t;}
    void ReturnToPool(){++releases;}
    static COverlapJob_ResetPlayTimeOfGlobalServer* Alloc();
    bool Setup(int,DWORD);bool Execute();bool OnComplete();bool OnFail();
} currentJob;
typedef COverlapJob_ResetPlayTimeOfGlobalServer Job;
Job* Job::Alloc(){return failAlloc?NULL:&currentJob;}
struct Users {void ResetPlayTimes(){++resets;}} g_ContentUserManager;
struct CERT_SHARD {WORD wManagerID;} shard;
typedef std::vector<CERT_SHARD*> CertShardList;
CertShardList shards,*g_pCertShardList=&shards;
enum { GM_MSG_PLAYTIME_RESET=0x231F, GM_TIMER_PLAYTIME_RESET=0x23 };
struct CMsg {
    void SetOpcode(int v){assert(v==0x231F);}
    void WriteBytes(const void* p,int n){assert(n==4 && *(DWORD*)p==0);}
} msg;
struct Net {CMsg* AllocMsg(int){return &msg;}} net,*g_pBSNet=&net;
bool RelayMsgToBody_6008(void*,CMsg*,WORD,int,int,int){++sends;return true;}
struct CGlobalManagerMainProcess {
    DWORD m_dwLastPlayTimeReset,period;
    CTask* GetOwner(){return &owner;}
    void SetTimerPeriod(int,DWORD ms){period=ms;}
    void SchedulePlayTimeReset(BOOL){period=86400000;}
    bool SendOverlapJob(Job* j,void*){if(failQueue){j->ReturnToPool();return false;}++queued;return true;}
    bool IsPlayTimeResetDue();
    bool OnPlayTimeResetTimer(BYTE);
    void FinishPlayTimeReset(DWORD,LONG);
} proc,*g_pGlobalManagerProcess=&proc;
void GlobalManagerMain_SetLastPlayTimeReset(DWORD v){proc.m_dwLastPlayTimeReset=v;}
'''
cpp += method(main, 'static DWORD s_pendingReset')
cpp += method(main, 'bool CGlobalManagerMainProcess::OnPlayTimeResetTimer')
cpp += method(main, 'void CGlobalManagerMainProcess::FinishPlayTimeReset')
for name in ['Setup', 'Execute', 'OnComplete', 'OnFail']:
    cpp += method(jobs, 'bool '+job+'::'+name+'(')
cpp += r'''
void tick(){assert(proc.OnPlayTimeResetTimer(0x23));}
void finish(LONG v){sqlValue=v;assert(currentJob.Execute());currentJob.OnComplete();}
int main(){
    shards.push_back(&shard);
    failAlloc=true;tick();assert(errors && !queued && !resets && proc.period==60000);
    failAlloc=false;failQueue=true;tick();assert(releases==1 && !queued && !resets);
    failQueue=false;tick();tick();assert(queued==1 && !resets);
    FILE* out=fopen("build/greenbook-check/claim.sql","w");assert(out);
    fputs(currentJob.m_strQuery.c_str(),out);fclose(out);
    int before=errors;
    rc=-2;assert(!currentJob.Execute());currentJob.OnFail();
    assert(errors==before+3 && !resets && !sends && !proc.m_dwLastPlayTimeReset);
    rc=0;clockNow+=60;tick();finish(clockNow);currentJob.OnComplete();tick();
    assert(queued==2 && resets==1 && sends==1);
    proc.m_dwLastPlayTimeReset=0;assert(currentJob.Setup(0,0));finish(clockNow);tick();
    assert(queued==2 && resets==1);
    proc.m_dwLastPlayTimeReset=0;tick();finish(-(LONG)clockNow);tick();
    assert(queued==3 && resets==1 && sends==1);
    clockNow+=86400;tick();DWORD old=clockNow;clockNow+=121;tick();
    proc.FinishPlayTimeReset(old,old);assert(resets==1);
    finish(clockNow);tick();assert(resets==2 && sends==2);
    clockNow+=86400;tick();old=clockNow;clockNow+=86400;finish(old);
    assert(resets==2 && s_pendingReset==clockNow);finish(clockNow);
    assert(resets==3 && sends==3);
    puts("PASS allocation, queue, SQL error/retry, duplicate, reload, lost ACK, late ACK, next day");
}
'''
(out/'reset.cpp').write_text(cpp,encoding='latin1')
subprocess.run(['cmd','/c',r'call toolchain\env.cmd && cl /nologo /MT /EHsc /D_WIN32_WINNT=0x0501 build\greenbook-check\reset.cpp /Fobuild\greenbook-check\reset.obj /Febuild\greenbook-check\reset.exe && build\greenbook-check\reset.exe'],cwd=root,check=True)
# Verify x86 ODBC SQL_C_BINARY decoding used by CDBQuery with a session-only table.
odbc = r'''
#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <assert.h>
#include <stdio.h>
void check(SQLRETURN v){assert(SQL_SUCCEEDED(v));}
int main(){
    SQLHENV env;SQLHDBC db;SQLHSTMT stmt;
    check(SQLAllocHandle(SQL_HANDLE_ENV,SQL_NULL_HANDLE,&env));
    check(SQLSetEnvAttr(env,SQL_ATTR_ODBC_VERSION,(SQLPOINTER)SQL_OV_ODBC3,0));
    check(SQLAllocHandle(SQL_HANDLE_DBC,env,&db));
    check(SQLDriverConnectA(db,NULL,(SQLCHAR*)"DRIVER={ODBC Driver 17 for SQL Server};SERVER=.;DATABASE=SRO_VT_ACCOUNT;Trusted_Connection=Yes;",SQL_NTS,NULL,0,NULL,SQL_DRIVER_NOPROMPT));
    check(SQLAllocHandle(SQL_HANDLE_STMT,db,&stmt));
    check(SQLExecDirectA(stmt,(SQLCHAR*)"CREATE TABLE #claim(LatestResetTime int NOT NULL)",SQL_NTS));
    SQLFreeStmt(stmt,SQL_CLOSE);
    for(int i=0;i<2;i++){
        check(SQLExecDirectA(stmt,(SQLCHAR*)"@SQL@",SQL_NTS));
        check(SQLFetch(stmt));
        SQLINTEGER stamp=0; SQLLEN bytes=0;
        check(SQLGetData(stmt,1,SQL_C_BINARY,&stamp,4,&bytes));
        assert(bytes==4 && stamp==(i==0?1797858000:-1797858000));
        assert(SQLFetch(stmt)==SQL_NO_DATA);
        SQLFreeStmt(stmt,SQL_CLOSE);
    }
    SQLFreeHandle(SQL_HANDLE_STMT,stmt);SQLDisconnect(db);
    SQLFreeHandle(SQL_HANDLE_DBC,db);SQLFreeHandle(SQL_HANDLE_ENV,env);
    puts("PASS x86 ODBC signed 4-byte result, first and duplicate");
}
'''
query = (out/'claim.sql').read_text().replace('dbo._WriteOutResetPlayTime','#claim')
assert '_WriteOutResetPlayTime' not in query and '#claim' in query
(out/'odbc.cpp').write_text(odbc.replace('@SQL@',query),encoding='ascii')
subprocess.run(['cmd','/c',r'call toolchain\env.cmd && cl /nologo /MT /EHsc build\greenbook-check\odbc.cpp /Fobuild\greenbook-check\odbc.obj /Febuild\greenbook-check\odbc.exe odbc32.lib && build\greenbook-check\odbc.exe'],cwd=root,check=True)
subprocess.run(['pwsh','-NoProfile','-File','tools/tests/GreenbookClaim.ps1'],cwd=root,check=True)

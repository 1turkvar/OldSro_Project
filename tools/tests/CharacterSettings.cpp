// VC8 integration fixture. Uses a real SQL session, rolled back even on disconnect.
#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <assert.h>
#include <stdio.h>
#include <map>
#include <vector>
#include "Common/SroMacro.h"
struct CMsg
{
    BYTE bytes[1024]; int count;
    CMsg():count(0){}
    void WriteBytes(const void* p,int n){assert(count+n<=sizeof(bytes));memcpy(bytes+count,p,n);count+=n;}
    template<class T> CMsg& operator<<(T value){WriteBytes(&value,sizeof(value));return *this;}
};
struct CGObjPC
{
    DWORD gid;
    std::vector<CMsg> sent;
    DWORD GetGameID(){return gid;}
    CMsg* AllocMsgForPeer(int){return new CMsg;}
    void SendMsgToPeer(CMsg* m){sent.push_back(*m);delete m;}
} player;
struct CGame { static CGObjPC* FindPCByCharID(DWORD){return &player;} };
struct DB { SQLHDBC dbc; SQLHDBC GetSession(){return dbc;} } db,*g_pShardDB=&db;
struct CDatabase
{
    static SQLHSTMT AllocStmt(SQLHDBC dbc,int)
    {
        SQLHSTMT h;
        assert(SQL_SUCCEEDED(SQLAllocHandle(SQL_HANDLE_STMT,dbc,&h)));
        return h;
    }
};
struct COverlapJob { void ReleaseId(){} };
struct AQ_Base:COverlapJob { void InitOwner(){} };
#define AQ_JOB_PARTS(T) public: static T* Alloc(){return new T;}
#define AQ_JOB_POOL(T)
#define LogPrintf(level,fmt,actor,key) printf(fmt,actor,key)
class AQ_PlayerSettings;
AQ_PlayerSettings* pending=NULL;
int GameDBJob_Post(AQ_PlayerSettings* q,int){assert(!pending);pending=q;return 1;}
struct MacroSession
{
    DWORD owner,gid;
    bool busy[SroMacro::EndArea],loaded;
    BYTE active,version;
    SroMacro::Profile profile;
};
std::map<CGObjPC*,MacroSession> macroPlayers;
#include "SilkroadOnline/Server/SR_GameServer/Object/MacroSettings.inl"
void Finish()
{
    assert(pending && pending->Execute());
    pending->OnComplete();
    pending->OnComplete();
    delete pending;
    pending=NULL;
}
int main()
{
    using namespace SroMacro;
    SQLHENV env;
    assert(SQL_SUCCEEDED(SQLAllocHandle(SQL_HANDLE_ENV,SQL_NULL_HANDLE,&env)));
    assert(SQL_SUCCEEDED(SQLSetEnvAttr(env,SQL_ATTR_ODBC_VERSION,(SQLPOINTER)SQL_OV_ODBC3,0)));
    assert(SQL_SUCCEEDED(SQLAllocHandle(SQL_HANDLE_DBC,env,&db.dbc)));
    SQLCHAR source[]="Driver={SQL Server};Server=.;Database=SRO_VT_SHARD;Trusted_Connection=Yes;";
    assert(SQL_SUCCEEDED(SQLDriverConnectA(db.dbc,NULL,source,SQL_NTS,NULL,0,NULL,SQL_DRIVER_NOPROMPT)));
    SQLHSTMT h=CDatabase::AllocStmt(db.dbc,0);
    SQLCHAR query[]="SET NOCOUNT ON; BEGIN TRAN; DECLARE @id int=(SELECT MIN(CharID) FROM dbo._Char WHERE CharID>0); DELETE dbo._OldSroSettings WHERE CharID=@id; SELECT @id";
    assert(SQL_SUCCEEDED(SQLExecDirectA(h,query,SQL_NTS)) && SQL_SUCCEEDED(SQLFetch(h)));
    MacroSession& s=macroPlayers[&player];
    SQLINTEGER len;
    assert(SQL_SUCCEEDED(SQLGetData(h,1,SQL_C_ULONG,&s.owner,4,&len)) && len==4 && s.owner);
    SQLFreeHandle(SQL_HANDLE_STMT,h);
    s.gid=player.gid=123;
    s.version=Version;
    LegacyProfile old={0};
    old.hunt.range=3;old.potion.petHp=80;old.potion.petHunger=70;
    Profile p;Upgrade(p,old);
    assert(QueueProfile(&player,s,Sync,Potion,p,0));Finish();
    assert(s.loaded && player.sent.size()==1 && player.sent.back().count==317);
    BYTE map[876]={1};
    p.hunt.range=6;
    assert(QueueProfile(&player,s,Save,Hunt,p,0,map));Finish();
    SettingRow r={0};r.key=Visibility;r.size=1;r.data[0]=2;
    assert(QueueSetting(&player,s,SeedSetting,r.key,r));
    assert(!QueueSetting(&player,s,StoreSetting,r.key,r));Finish();
    assert(player.sent.back().count==9 && player.sent.back().bytes[8]==2);
    r.key=35;r.size=0;
    assert(QueueSetting(&player,s,StoreSetting,r.key,r));Finish();
    player.sent.clear();
    assert(QueueProfile(&player,s,Sync,Potion,p,0));Finish();
    assert(player.sent.size()==3 && player.sent[0].count==884 && player.sent[1].count==8 && player.sent[2].count==317);
    assert(s.profile.hunt.range==6);
    assert(QueueProfile(&player,s,Toggle,Potion,p,1));++player.gid;Finish();
    assert(!s.active && player.sent.size()==3);
    h=CDatabase::AllocStmt(db.dbc,0);
    assert(SQL_SUCCEEDED(SQLExecDirectA(h,(SQLCHAR*)"ROLLBACK",SQL_NTS)));
    SQLFreeHandle(SQL_HANDLE_STMT,h);
    SQLDisconnect(db.dbc);
    SQLFreeHandle(SQL_HANDLE_DBC,db.dbc);
    SQLFreeHandle(SQL_HANDLE_ENV,env);
    puts("PASS ODBC SQL, profile sync, map, title, deletion, duplicate completion, stale session, rollback");
}

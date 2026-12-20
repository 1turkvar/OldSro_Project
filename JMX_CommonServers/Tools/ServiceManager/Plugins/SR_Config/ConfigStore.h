#pragma once
#include "../../../../../SilkroadOnline/Server/ServerCommon/LevelLimits.h"
#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <string>
#include <limits.h>
#include <stdio.h>
#include <string.h>

namespace ConfigStore
{
struct Field { const char* name; const char* description; int minimum, maximum; };
static const Field fields[] = {
    {"TRADE_SAFETY_OPTION","0 = limited, 1 = disabled, 2 = unlimited",0,2},
    {"TRADE_SAFETY_NUM","Safe trade count",0,255},
    {"TRADE_MON_FACTOR","Trade monster factor",1,INT_MAX},
    {"TRADESCALE1_AMOUNT_MAX","Trade scale 1 maximum",1,INT_MAX},
    {"TRADESCALE2_AMOUNT_MAX","Trade scale 2 maximum",1,INT_MAX},
    {"TRADESCALE3_AMOUNT_MAX","Trade scale 3 maximum",1,INT_MAX},
    {"TRADESCALE4_AMOUNT_MAX","Trade scale 4 maximum",1,INT_MAX},
    {"TRADESCALE5_AMOUNT_MAX","Trade scale 5 maximum",1,INT_MAX},
    {"ExpRatio","EXP_RATIO",1,INT_MAX},
    {"ExpRatioParty","EXP_RATIO_FOR_PARTY",1,INT_MAX},
    {"DropItemRatio","DROP_ITEM_RATIO",1,INT_MAX},
    {"DropGoldAmountCoef","DROP_GOLDAMOUNT_COEF",1,INT_MAX},
    {"PetPageCount","Grab pet pages (28 slots/page)",1,7}
};
enum { SQL_COUNT=8, COUNT=sizeof(fields)/sizeof(fields[0]) };
struct Snapshot
{
    std::string value[COUNT], file;
    size_t offset[COUNT];
    Snapshot() { memset(offset,0,sizeof(offset)); }
};
static bool Number(const std::string& s,int& n)
{
    if(s.empty() || s.size()>10) return false;
    n=0;
    for(size_t i=0;i<s.size();++i)
    {
        int d=s[i]-'0';
        if(d<0 || d>9 || n>(INT_MAX-d)/10) return false;
        n=n*10+d;
    }
    return true;
}
static bool Valid(const Snapshot& data,int index,const std::string& text)
{
    if(index<0 || index>=COUNT) return false;
    int n;
    if(!Number(text,n) || n<fields[index].minimum || n>fields[index].maximum) return false;
    if(index>=3 && index<SQL_COUNT)
    {
        int other;
        if(index>3 && (!Number(data.value[index-1],other) || n<=other)) return false;
        if(index<7 && (!Number(data.value[index+1],other) || n>=other)) return false;
    }
    return true;
}
static bool Parse(Snapshot& data)
{
    const std::string& file=data.file;
    bool found=false,inside=false,pending=false;
    if(file.find('\0')!=std::string::npos) return false;
    for(size_t pos=0;pos<file.size();)
    {
        const size_t start=pos;
        size_t end=file.find('\n',pos);
        pos=end==std::string::npos?file.size():end+1;
        std::string line=file.substr(start,end-start);
        size_t comment=line.find("//");
        if(comment!=std::string::npos) line.erase(comment);
        size_t first=line.find_first_not_of(" \t\r");
        if(first==std::string::npos) continue;
        line.erase(line.find_last_not_of(" \t\r")+1);
        if(pending)
        {
            if(line.substr(first)!="{") return false;
            pending=false;
            inside=true;
            continue;
        }
        size_t stop=line.find_first_of(" \t{",first);
        std::string key=line.substr(first,stop-first);
        if(!_stricmp(key.c_str(),"SR_GameServer"))
        {
            if(found) return false;
            found=true;
            if(stop==std::string::npos) pending=true;
            else
            {
                if(line.substr(line.find_first_not_of(" \t",stop))!="{") return false;
                inside=true;
            }
            continue;
        }
        if(!inside) continue;
        if(line.substr(first)=="}"){inside=false;continue;}
        if(line.find_first_of("{}")!=std::string::npos) return false;
        for(int i=SQL_COUNT;i<COUNT;++i)
        {
            if(_stricmp(key.c_str(),fields[i].name)) continue;
            if(!data.value[i].empty() || stop==std::string::npos) return false;
            size_t value=line.find_first_not_of(" \t",stop);
            if(value==std::string::npos) return false;
            data.value[i]=line.substr(value);
            data.offset[i]=start+value;
        }
    }
    if(!found || inside || pending) return false;
    for(int i=SQL_COUNT;i<COUNT;++i)
        if(!Valid(data,i,data.value[i])) return false;
    return true;
}
static bool LoadFile(const char* path,Snapshot& out)
{
    HANDLE h=CreateFileA(path,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,0,NULL);
    if(h==INVALID_HANDLE_VALUE) return false;
    DWORD upper=0,size=GetFileSize(h,&upper),got=0;
    bool ok=false;
    if(!upper && size && size<=1024*1024)
    {
        out.file.resize(size);
        ok=ReadFile(h,&out.file[0],size,&got,NULL)!=0 && got==size;
    }
    CloseHandle(h);
    return ok && Parse(out);
}
static bool SaveFile(const char* path,const Snapshot& data,int index,const std::string& text)
{
    if(index<SQL_COUNT || !Valid(data,index,text)) return false;
    std::string updated=data.file;
    updated.replace(data.offset[index],data.value[index].size(),text);
    std::string tmp=std::string(path)+".srconfig.tmp";
    SYSTEMTIME t;
    GetLocalTime(&t);
    char suffix[64];
    sprintf_s(suffix,sizeof(suffix),".%04u%02u%02u-%02u%02u%02u-%03u.bak",
        t.wYear,t.wMonth,t.wDay,t.wHour,t.wMinute,t.wSecond,t.wMilliseconds);
    std::string backup=std::string(path)+suffix;
    if(GetFileAttributesA(backup.c_str())!=INVALID_FILE_ATTRIBUTES) return false;
    HANDLE h=CreateFileA(tmp.c_str(),GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
    if(h==INVALID_HANDLE_VALUE) return false;
    DWORD n=0;
    bool ok=WriteFile(h,updated.data(),(DWORD)updated.size(),&n,NULL)!=0 &&
            n==updated.size() && FlushFileBuffers(h)!=0;
    CloseHandle(h);
    Snapshot current;
    if(ok && LoadFile(path,current) && current.file==data.file &&
       ReplaceFileA(path,tmp.c_str(),backup.c_str(),0,NULL,NULL)) return true;
    DeleteFileA(tmp.c_str());
    return false;
}

struct LevelBlocker
{
    int id, current, maximum, deleted;
    wchar_t name[65];
    const wchar_t* Reason(int cap) const
    {
        if(current>cap && maximum>cap) return L"CurLevel + MaxLevel";
        return current>cap ? L"CurLevel" : L"MaxLevel";
    }
};

struct BlockerPage
{
    enum { Size=50 };
    LevelBlocker rows[Size];
    int count;
    bool more;
    BlockerPage():count(0),more(false){}
};

class Database
{
    SQLHENV env;
    SQLHDBC dbc;
    SQLHSTMT stmt;
    bool connected,transaction;
    std::wstring error;
    bool Diagnostic(SQLSMALLINT type,SQLHANDLE handle,const wchar_t* fallback)
    {
        error=fallback;
        if(handle) for(SQLSMALLINT i=1;i<=8;++i)
        {
            SQLWCHAR state[6]={0},message[2048]={0};
            SQLINTEGER code=0;
            SQLSMALLINT length=0;
            if(!SQL_SUCCEEDED(SQLGetDiagRecW(type,handle,i,state,&code,message,2048,&length))) break;
            wchar_t prefix[80];
            swprintf_s(prefix,80,L"\r\n\r\nSQLSTATE %s | SQL %ld\r\n",state,(long)code);
            error+=prefix;
            error+=message;
        }
        return false;
    }
    bool StatementError(const wchar_t* fallback)
    {
        bool result=Diagnostic(SQL_HANDLE_STMT,stmt,fallback);
        if(stmt) SQLFreeStmt(stmt,SQL_CLOSE);
        return result;
    }
    bool ReadInt(int column,int& value)
    {
        SQLLEN bytes=0;
        return SQLGetData(stmt,(SQLUSMALLINT)column,SQL_C_SLONG,&value,sizeof(value),&bytes)==SQL_SUCCESS &&
               bytes==sizeof(value);
    }
    bool Finish()
    {
        if(SQLMoreResults(stmt)!=SQL_NO_DATA) return StatementError(L"Unexpected SQL result or late error.");
        SQLFreeStmt(stmt,SQL_CLOSE);
        return true;
    }
    Database(const Database&);
    Database& operator=(const Database&);
public:
    Database():env(NULL),dbc(NULL),stmt(NULL),connected(false),transaction(false){}
    ~Database()
    {
        if(stmt) SQLFreeHandle(SQL_HANDLE_STMT,stmt);
        if(transaction) SQLEndTran(SQL_HANDLE_DBC,dbc,SQL_ROLLBACK);
        if(connected) SQLDisconnect(dbc);
        if(dbc) SQLFreeHandle(SQL_HANDLE_DBC,dbc);
        if(env) SQLFreeHandle(SQL_HANDLE_ENV,env);
    }
    const wchar_t* Error() const {return error.c_str();}
    bool Blockers(int revision,int cap,int page,BlockerPage& out)
    {
        out.count=0;
        out.more=false;
        error.clear();
        if(!stmt || revision<0 || cap<1 || cap>120 || page<0 || page>42949672)
            return StatementError(L"Invalid blocker request.");
        char sql[160];
        sprintf_s(sql,sizeof(sql),"EXEC dbo._LevelLimits @Mode=4,@Expected=%d,@Player=%d,@Page=%d",
            revision,cap,page);
        if(!SQL_SUCCEEDED(SQLExecDirectA(stmt,(SQLCHAR*)sql,SQL_NTS)))
            return StatementError(L"Cannot query blocking characters.");
        SQLRETURN rc;
        while((rc=SQLFetch(stmt))!=SQL_NO_DATA)
        {
            if(rc!=SQL_SUCCESS) return StatementError(L"Cannot fetch blocking characters.");
            if(out.count==BlockerPage::Size){out.more=true; continue;}
            LevelBlocker& row=out.rows[out.count];
            SQLLEN bytes=0;
            if(!ReadInt(1,row.id) ||
               SQLGetData(stmt,2,SQL_C_WCHAR,row.name,sizeof(row.name),&bytes)!=SQL_SUCCESS ||
               bytes<0 || bytes>=(SQLLEN)sizeof(row.name) ||
               !ReadInt(3,row.current) || !ReadInt(4,row.maximum) || !ReadInt(5,row.deleted))
                return StatementError(L"Invalid character result.");
            ++out.count;
        }
        return Finish();
    }
    bool Levels(int mode,LevelLimits::Profile& profile,int* impact)
    {
        error.clear();
        if(mode<0 || mode>3 || !stmt || !profile.Valid()) return StatementError(L"Invalid profile request.");
        // Only typed integers are emitted. The procedure validates every field again.
        char sql[768];
        int used=sprintf_s(sql,sizeof(sql),"EXEC dbo._LevelLimits %d,%d",mode,profile.revision);
        if(mode==1 || mode==2)
            for(int i=0;i<LevelLimits::Count;++i)
                used+=sprintf_s(sql+used,sizeof(sql)-used,",%d",profile.value[i]);
        if(!SQL_SUCCEEDED(SQLExecDirectA(stmt,(SQLCHAR*)sql,SQL_NTS)))
            return StatementError(L"Profile procedure failed.");
        if(SQLFetch(stmt)!=SQL_SUCCESS) return StatementError(L"Profile row missing or unreadable.");
        int result[2+LevelLimits::Count+6];
        for(int i=0;i<2+LevelLimits::Count+6;++i)
            if(!ReadInt(i+1,result[i])) return StatementError(L"Invalid profile column.");
        if(SQLFetch(stmt)!=SQL_NO_DATA) return StatementError(L"Expected one profile row.");
        if(!Finish()) return false;
        LevelLimits::Profile read;
        read.revision=result[0];
        read.reference=result[1];
        for(int i=0;i<LevelLimits::Count;++i) read.value[i]=result[i+2];
        if(!read.Valid() || read.reference<0) return StatementError(L"Invalid profile returned by SQL.");
        for(int i=0;i<6;++i) impact[i]=result[i+2+LevelLimits::Count];
        profile=read;
        return true;
    }
    bool Open()
    {
#ifdef SR_CONFIG_TEST
        const char* connection="DRIVER={ODBC Driver 17 for SQL Server};SERVER=(localdb)\\MSSQLLocalDB;DATABASE=tempdb;Trusted_Connection=Yes;";
#else
        const char* connection="DRIVER={ODBC Driver 17 for SQL Server};SERVER=.;DATABASE=SRO_VT_SHARD;Trusted_Connection=Yes;";
#endif
        error.clear();
        if(!SQL_SUCCEEDED(SQLAllocHandle(SQL_HANDLE_ENV,NULL,&env)))
            return Diagnostic(SQL_HANDLE_ENV,env,L"Cannot allocate ODBC environment.");
        if(!SQL_SUCCEEDED(SQLSetEnvAttr(env,SQL_ATTR_ODBC_VERSION,(SQLPOINTER)SQL_OV_ODBC3,0)) ||
           !SQL_SUCCEEDED(SQLAllocHandle(SQL_HANDLE_DBC,env,&dbc)))
            return Diagnostic(SQL_HANDLE_ENV,env,L"Cannot initialize ODBC.");
        if(!SQL_SUCCEEDED(SQLSetConnectAttr(dbc,SQL_LOGIN_TIMEOUT,(SQLPOINTER)5,0)))
            return Diagnostic(SQL_HANDLE_DBC,dbc,L"Cannot set login timeout.");
        connected=SQL_SUCCEEDED(SQLDriverConnectA(dbc,NULL,(SQLCHAR*)connection,SQL_NTS,NULL,0,NULL,SQL_DRIVER_NOPROMPT));
        if(!connected || !SQL_SUCCEEDED(SQLAllocHandle(SQL_HANDLE_STMT,dbc,&stmt)))
            return Diagnostic(SQL_HANDLE_DBC,dbc,L"Cannot connect or allocate SQL statement.");
        if(!SQL_SUCCEEDED(SQLSetStmtAttr(stmt,SQL_ATTR_QUERY_TIMEOUT,(SQLPOINTER)5,0)))
            return StatementError(L"Cannot set query timeout.");
        return true;
    }
#ifdef SR_CONFIG_TEST
    bool Fixture(const char* sql)
    {
        bool ok=SQL_SUCCEEDED(SQLExecDirectA(stmt,(SQLCHAR*)sql,SQL_NTS));
        SQLFreeStmt(stmt,SQL_CLOSE);
        return ok;
    }
#define CONFIG_TABLE "#PR53Config"
#else
#define CONFIG_TABLE "dbo._RefShardContentConfig"
#endif
    bool Load(Snapshot& data)
    {
        const char* sql=transaction ?
            "SELECT CodeName128, [Value] FROM " CONFIG_TABLE " WITH (UPDLOCK,HOLDLOCK) WHERE Service=1 AND [Type]='INT32'" :
            "SELECT CodeName128, [Value] FROM " CONFIG_TABLE " WHERE Service=1 AND [Type]='INT32'";
        if(!SQL_SUCCEEDED(SQLExecDirectA(stmt,(SQLCHAR*)sql,SQL_NTS))) return false;
        SQLRETURN rc;
        while((rc=SQLFetch(stmt))!=SQL_NO_DATA)
        {
            char key[160],value[160];
            SQLLEN len;
            if(!SQL_SUCCEEDED(rc) || SQLGetData(stmt,1,SQL_C_CHAR,key,sizeof(key),&len)!=SQL_SUCCESS ||
               len<=0 || len!=(SQLLEN)strlen(key)) return false;
            for(int i=0;i<SQL_COUNT;++i)
            {
                if(strcmp(key,fields[i].name)) continue;
                if(!data.value[i].empty() ||
                   SQLGetData(stmt,2,SQL_C_CHAR,value,sizeof(value),&len)!=SQL_SUCCESS ||
                   len<=0 || len!=(SQLLEN)strlen(value)) return false;
                data.value[i]=value;
            }
        }
        SQLFreeStmt(stmt,SQL_CLOSE);
        for(int i=0;i<SQL_COUNT;++i)
            if(!Valid(data,i,data.value[i])) return false;
        return true;
    }
    bool Save(const Snapshot& previous,int index,const std::string& text)
    {
        if(index<0 || index>=SQL_COUNT || !Valid(previous,index,text)) return false;
        if(!SQL_SUCCEEDED(SQLSetConnectAttr(dbc,SQL_ATTR_AUTOCOMMIT,(SQLPOINTER)SQL_AUTOCOMMIT_OFF,0))) return false;
        transaction=true;
        Snapshot actual;
        if(!Load(actual)) return false;
        for(int i=0;i<SQL_COUNT;++i)
            if(actual.value[i]!=previous.value[i]) return false;
        const char* sql="UPDATE " CONFIG_TABLE " SET [Value]=? WHERE Service=1 AND [Type]='INT32' AND CodeName128=? AND [Value]=?";
        SQLLEN sizes[]={SQL_NTS,SQL_NTS,SQL_NTS};
        const char* args[]={text.c_str(),fields[index].name,previous.value[index].c_str()};
        for(int i=0;i<3;++i)
            if(!SQL_SUCCEEDED(SQLBindParameter(stmt,(SQLUSMALLINT)(i+1),SQL_PARAM_INPUT,SQL_C_CHAR,
                SQL_VARCHAR,129,0,(SQLPOINTER)args[i],0,&sizes[i]))) return false;
        SQLLEN count=0;
        if(!SQL_SUCCEEDED(SQLExecDirectA(stmt,(SQLCHAR*)sql,SQL_NTS)) ||
           !SQL_SUCCEEDED(SQLRowCount(stmt,&count)) || count!=1) return false;
        SQLFreeStmt(stmt,SQL_CLOSE);
        SQLFreeStmt(stmt,SQL_RESET_PARAMS);
        Snapshot verified;
        if(!Load(verified)) return false;
        for(int i=0;i<SQL_COUNT;++i)
            if(verified.value[i]!=(i==index?text:previous.value[i])) return false;
        if(!SQL_SUCCEEDED(SQLEndTran(SQL_HANDLE_DBC,dbc,SQL_COMMIT))) return false;
        transaction=false;
        return true;
    }
#undef CONFIG_TABLE
};
}

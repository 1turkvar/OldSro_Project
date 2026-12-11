#define _CRT_SECURE_NO_WARNINGS
#include "SR_GameServer/GameLog.h"

#include <stdio.h>
#include <stdarg.h>
#include <string.h>

namespace
{
    const int kOnceCacheSize = 256;

    struct SOnceEntry
    {
        const void* pKey;
        DWORD       dwLastTick;
    };

    CRITICAL_SECTION s_csLog;
    bool             s_bCsInit         = false;
    bool             s_bInitialized    = false;
    FILE*            s_pFile           = NULL;
    char             s_szLogDir[MAX_PATH];
    char             s_szBaseStamp[32];
    int              s_nPartIndex      = 0;
    DWORD            s_dwBytesWritten  = 0;
    DWORD            s_dwMaxBytes      = 32u * 1024u * 1024u;

    BOOL             s_bEnabled        = TRUE;
    BOOL             s_bFlushEveryLine = TRUE;
    BOOL             s_bTriggerTrace   = TRUE;
    BOOL             s_bWorldTrace     = TRUE;
    BOOL             s_bSpawnTrace     = TRUE;
    BOOL             s_bDbTrace        = TRUE;
    BOOL             s_bNetTrace       = TRUE;

    SOnceEntry       s_aOnceCache[kOnceCacheSize];
    int              s_nOnceCursor     = 0;

    void EnsureCriticalSection()
    {
        if (!s_bCsInit)
        {
            InitializeCriticalSection(&s_csLog);
            s_bCsInit = true;
        }
    }

    const char* LevelToString(EGameLogLevel eLevel)
    {
        switch (eLevel)
        {
        case GLOG_INFO:    return "INFO";
        case GLOG_WARN:    return "WARN";
        case GLOG_ERR:     return "ERR";
        case GLOG_TRIGGER: return "TRIG";
        case GLOG_WORLD:   return "WORLD";
        case GLOG_SPAWN:   return "SPAWN";
        case GLOG_DB:      return "DB";
        case GLOG_NET:     return "NET";
        default:           return "LOG";
        }
    }

    void OpenLogFileLocked()
    {
        if (s_pFile)
        {
            fclose(s_pFile);
            s_pFile = NULL;
        }
        char szPath[MAX_PATH];
        if (s_nPartIndex == 0)
            _snprintf(szPath, sizeof(szPath) - 1, "%s\\SR_GameServer_%s.log", s_szLogDir, s_szBaseStamp);
        else
            _snprintf(szPath, sizeof(szPath) - 1, "%s\\SR_GameServer_%s_part%d.log", s_szLogDir, s_szBaseStamp, s_nPartIndex);
        szPath[sizeof(szPath) - 1] = '\0';
        s_pFile = fopen(szPath, "ab");
        s_dwBytesWritten = 0;
    }

    void WriteFormattedLocked(EGameLogLevel eLevel, const char* pszTag, const char* pszMessage)
    {
        if (!s_pFile || !s_bEnabled)
            return;

        if (s_dwBytesWritten >= s_dwMaxBytes)
        {
            ++s_nPartIndex;
            OpenLogFileLocked();
            if (!s_pFile)
                return;
        }

        SYSTEMTIME st;
        GetLocalTime(&st);
        DWORD dwTid = GetCurrentThreadId();
        char szLine[2048];
        int nLen = _snprintf(
            szLine,
            sizeof(szLine) - 1,
            "[%02u:%02u:%02u.%03u] [T:%04X] [%-5s] [%s] %s\r\n",
            (unsigned)st.wHour,
            (unsigned)st.wMinute,
            (unsigned)st.wSecond,
            (unsigned)st.wMilliseconds,
            (unsigned)(dwTid & 0xFFFFu),
            LevelToString(eLevel),
            pszTag ? pszTag : "GEN",
            pszMessage ? pszMessage : ""
        );
        if (nLen < 0)
            nLen = (int)strlen(szLine);
        szLine[sizeof(szLine) - 1] = '\0';

        fwrite(szLine, 1, (size_t)nLen, s_pFile);
        s_dwBytesWritten += (DWORD)nLen;
        if (s_bFlushEveryLine)
            fflush(s_pFile);
    }

    void ResolveExeDirectory(char* pszOut, size_t cchOut)
    {
        if (!pszOut || cchOut == 0)
            return;
        DWORD dwLen = GetModuleFileNameA(NULL, pszOut, (DWORD)(cchOut - 1));
        if (dwLen == 0)
        {
            _snprintf(pszOut, cchOut - 1, ".");
            pszOut[cchOut - 1] = '\0';
            return;
        }
        pszOut[cchOut - 1] = '\0';
        char* pSlash = strrchr(pszOut, '\\');
        if (!pSlash)
            pSlash = strrchr(pszOut, '/');
        if (pSlash)
            *pSlash = '\0';
    }
}

void GameLog_Init(const char* pszExeDir)
{
    EnsureCriticalSection();
    EnterCriticalSection(&s_csLog);
    if (s_bInitialized)
    {
        LeaveCriticalSection(&s_csLog);
        return;
    }

    char szExeDir[MAX_PATH];
    if (pszExeDir && pszExeDir[0])
    {
        _snprintf(szExeDir, sizeof(szExeDir) - 1, "%s", pszExeDir);
        szExeDir[sizeof(szExeDir) - 1] = '\0';
    }
    else
    {
        ResolveExeDirectory(szExeDir, sizeof(szExeDir));
    }

    char szIniPath[MAX_PATH];
    _snprintf(szIniPath, sizeof(szIniPath) - 1, "%s\\GameLog.ini", szExeDir);
    szIniPath[sizeof(szIniPath) - 1] = '\0';

    s_bEnabled        = GetPrivateProfileIntA("GameLog", "Enabled", 1, szIniPath) != 0;
    s_bFlushEveryLine = GetPrivateProfileIntA("GameLog", "FlushEveryLine", 1, szIniPath) != 0;
    s_bTriggerTrace   = GetPrivateProfileIntA("GameLog", "TraceTrigger", 1, szIniPath) != 0;
    s_bWorldTrace     = GetPrivateProfileIntA("GameLog", "TraceWorld", 1, szIniPath) != 0;
    s_bSpawnTrace     = GetPrivateProfileIntA("GameLog", "TraceSpawn", 1, szIniPath) != 0;
    s_bDbTrace        = GetPrivateProfileIntA("GameLog", "TraceDB", 1, szIniPath) != 0;
    s_bNetTrace       = GetPrivateProfileIntA("GameLog", "TraceNet", 1, szIniPath) != 0;
    int nMaxMB        = GetPrivateProfileIntA("GameLog", "MaxFileSizeMB", 32, szIniPath);
    if (nMaxMB < 1)   nMaxMB = 1;
    if (nMaxMB > 512) nMaxMB = 512;
    s_dwMaxBytes      = (DWORD)nMaxMB * 1024u * 1024u;

    _snprintf(s_szLogDir, sizeof(s_szLogDir) - 1, "%s\\GameLog", szExeDir);
    s_szLogDir[sizeof(s_szLogDir) - 1] = '\0';
    CreateDirectoryA(s_szLogDir, NULL);

    SYSTEMTIME st;
    GetLocalTime(&st);
    _snprintf(
        s_szBaseStamp,
        sizeof(s_szBaseStamp) - 1,
        "%04u%02u%02u_%02u%02u%02u",
        (unsigned)st.wYear,
        (unsigned)st.wMonth,
        (unsigned)st.wDay,
        (unsigned)st.wHour,
        (unsigned)st.wMinute,
        (unsigned)st.wSecond
    );
    s_szBaseStamp[sizeof(s_szBaseStamp) - 1] = '\0';
    s_nPartIndex = 0;
    memset(s_aOnceCache, 0, sizeof(s_aOnceCache));
    s_nOnceCursor = 0;

    if (s_bEnabled)
        OpenLogFileLocked();

    s_bInitialized = true;
    WriteFormattedLocked(GLOG_INFO, "BOOT", "SR_GameServer GameLog initialized");
    LeaveCriticalSection(&s_csLog);
}

void GameLog_Shutdown()
{
    if (!s_bCsInit)
        return;
    EnterCriticalSection(&s_csLog);
    if (s_bInitialized)
    {
        WriteFormattedLocked(GLOG_INFO, "BOOT", "SR_GameServer GameLog shutting down");
        if (s_pFile)
        {
            fclose(s_pFile);
            s_pFile = NULL;
        }
        s_bInitialized = false;
    }
    LeaveCriticalSection(&s_csLog);
}

bool GameLog_IsCategoryEnabled(EGameLogLevel eLevel)
{
    if (!s_bInitialized || !s_bEnabled)
        return false;
    switch (eLevel)
    {
    case GLOG_TRIGGER: return s_bTriggerTrace != FALSE;
    case GLOG_WORLD:   return s_bWorldTrace != FALSE;
    case GLOG_SPAWN:   return s_bSpawnTrace != FALSE;
    case GLOG_DB:      return s_bDbTrace != FALSE;
    case GLOG_NET:     return s_bNetTrace != FALSE;
    default:           return true;
    }
}

void GameLog_Write(EGameLogLevel eLevel, const char* pszTag, const char* pszFormat, ...)
{
    if (!GameLog_IsCategoryEnabled(eLevel) || !pszFormat)
        return;

    char szMsg[1536];
    va_list args;
    va_start(args, pszFormat);
    _vsnprintf(szMsg, sizeof(szMsg) - 1, pszFormat, args);
    va_end(args);
    szMsg[sizeof(szMsg) - 1] = '\0';

    EnterCriticalSection(&s_csLog);
    WriteFormattedLocked(eLevel, pszTag, szMsg);
    LeaveCriticalSection(&s_csLog);
}

void GameLog_WriteOnceKey(EGameLogLevel eLevel, const void* pKey, const char* pszTag, const char* pszFormat, ...)
{
    if (!GameLog_IsCategoryEnabled(eLevel) || !pszFormat)
        return;

    EnterCriticalSection(&s_csLog);
    if (pKey)
    {
        for (int i = 0; i < kOnceCacheSize; ++i)
        {
            if (s_aOnceCache[i].pKey == pKey)
            {
                LeaveCriticalSection(&s_csLog);
                return;
            }
        }
        s_aOnceCache[s_nOnceCursor].pKey = pKey;
        s_aOnceCache[s_nOnceCursor].dwLastTick = GetTickCount();
        s_nOnceCursor = (s_nOnceCursor + 1) % kOnceCacheSize;
    }

    char szMsg[1536];
    va_list args;
    va_start(args, pszFormat);
    _vsnprintf(szMsg, sizeof(szMsg) - 1, pszFormat, args);
    va_end(args);
    szMsg[sizeof(szMsg) - 1] = '\0';

    WriteFormattedLocked(eLevel, pszTag, szMsg);
    LeaveCriticalSection(&s_csLog);
}

void GameLog_LogException(EXCEPTION_POINTERS* pExceptionInfo)
{
    if (!s_bInitialized)
        GameLog_Init(NULL);
    if (!pExceptionInfo || !pExceptionInfo->ExceptionRecord)
        return;

    EXCEPTION_RECORD* er = pExceptionInfo->ExceptionRecord;
    CONTEXT* ctx = pExceptionInfo->ContextRecord;
    char szMod[MAX_PATH] = { 0 };
    MEMORY_BASIC_INFORMATION mbi;
    if (VirtualQuery(er->ExceptionAddress, &mbi, sizeof(mbi)) && mbi.AllocationBase)
        GetModuleFileNameA((HMODULE)mbi.AllocationBase, szMod, sizeof(szMod) - 1);

    GameLog_Write(
        GLOG_ERR,
        "CRASH",
        "Exception code=0x%08X addr=0x%p mod=%s EAX=0x%08X EBX=0x%08X ECX=0x%08X EDX=0x%08X ESI=0x%08X EDI=0x%08X EBP=0x%08X ESP=0x%08X",
        (unsigned)er->ExceptionCode,
        er->ExceptionAddress,
        szMod[0] ? szMod : "unknown",
        ctx ? (unsigned)ctx->Eax : 0u,
        ctx ? (unsigned)ctx->Ebx : 0u,
        ctx ? (unsigned)ctx->Ecx : 0u,
        ctx ? (unsigned)ctx->Edx : 0u,
        ctx ? (unsigned)ctx->Esi : 0u,
        ctx ? (unsigned)ctx->Edi : 0u,
        ctx ? (unsigned)ctx->Ebp : 0u,
        ctx ? (unsigned)ctx->Esp : 0u
    );
}

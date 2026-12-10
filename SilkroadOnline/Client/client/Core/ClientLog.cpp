#define _CRT_SECURE_NO_WARNINGS
#include "ClientLog.h"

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
    BOOL             s_bRenderTrace    = TRUE;
    BOOL             s_bNetTrace       = TRUE;
    BOOL             s_bAudioTrace     = TRUE;
    BOOL             s_bUITrace        = TRUE;
    BOOL             s_bAssetTrace     = TRUE;

    SOnceEntry       s_aOnceCache[kOnceCacheSize];
    int              s_nOnceCursor     = 0;

    const char* LevelToString(EClientLogLevel eLevel)
    {
        switch (eLevel)
        {
        case CLOG_INFO:   return "INFO";
        case CLOG_WARN:   return "WARN";
        case CLOG_ERR:    return "ERR";
        case CLOG_NET:    return "NET";
        case CLOG_UI:     return "UI";
        case CLOG_RENDER: return "RENDER";
        case CLOG_AUDIO:  return "AUDIO";
        case CLOG_ASSET:  return "ASSET";
        default:          return "LOG";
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
            _snprintf(szPath, sizeof(szPath) - 1, "%s\\sro_client_%s.log", s_szLogDir, s_szBaseStamp);
        else
            _snprintf(szPath, sizeof(szPath) - 1, "%s\\sro_client_%s_part%d.log", s_szLogDir, s_szBaseStamp, s_nPartIndex);
        szPath[sizeof(szPath) - 1] = '\0';
        s_pFile = fopen(szPath, "ab");
        s_dwBytesWritten = 0;
    }

    void WriteFormattedLocked(EClientLogLevel eLevel, const char* pszTag, const char* pszMessage)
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
        char szLine[2400];
        int nLen = _snprintf(
            szLine,
            sizeof(szLine) - 1,
            "[%02u:%02u:%02u.%03u] [T:%04X] [%-6s] [%s] %s\r\n",
            (unsigned)st.wHour,
            (unsigned)st.wMinute,
            (unsigned)st.wSecond,
            (unsigned)st.wMilliseconds,
            (unsigned)GetCurrentThreadId(),
            LevelToString(eLevel),
            pszTag ? pszTag : "CORE",
            pszMessage ? pszMessage : ""
        );
        if (nLen < 0)
        {
            szLine[sizeof(szLine) - 3] = '\r';
            szLine[sizeof(szLine) - 2] = '\n';
            szLine[sizeof(szLine) - 1] = '\0';
            nLen = (int)strlen(szLine);
        }
        if (nLen > 0)
        {
            size_t written = fwrite(szLine, 1, (size_t)nLen, s_pFile);
            s_dwBytesWritten += (DWORD)written;
            if (s_bFlushEveryLine || eLevel == CLOG_ERR || eLevel == CLOG_WARN)
                fflush(s_pFile);
        }
    }
}

void ClientLog_Init(const char* pszExeDir)
{
    if (!s_bCsInit)
    {
        InitializeCriticalSection(&s_csLog);
        s_bCsInit = true;
    }

    EnterCriticalSection(&s_csLog);
    if (s_bInitialized)
    {
        LeaveCriticalSection(&s_csLog);
        return;
    }

    memset(s_aOnceCache, 0, sizeof(s_aOnceCache));
    s_nOnceCursor = 0;

    char szDir[MAX_PATH];
    szDir[0] = '\0';
    if (pszExeDir && pszExeDir[0])
    {
        strncpy(szDir, pszExeDir, sizeof(szDir) - 1);
        szDir[sizeof(szDir) - 1] = '\0';
    }
    else
    {
        GetModuleFileNameA(NULL, szDir, sizeof(szDir) - 1);
        szDir[sizeof(szDir) - 1] = '\0';
        size_t n = strlen(szDir);
        while (n > 0 && szDir[n - 1] != '\\' && szDir[n - 1] != '/')
            --n;
        szDir[n] = '\0';
    }

    size_t nLen = strlen(szDir);
    if (nLen > 0 && (szDir[nLen - 1] == '\\' || szDir[nLen - 1] == '/'))
        szDir[nLen - 1] = '\0';

    char szIni[MAX_PATH];
    _snprintf(szIni, sizeof(szIni) - 1, "%s\\Setting\\ClientLog.ini", szDir);
    szIni[sizeof(szIni) - 1] = '\0';

    s_bEnabled        = GetPrivateProfileIntA("ClientLog", "Enabled", 1, szIni) != 0;
    s_bFlushEveryLine = GetPrivateProfileIntA("ClientLog", "FlushEveryLine", 1, szIni) != 0;
    s_bRenderTrace    = GetPrivateProfileIntA("ClientLog", "RenderTrace", 1, szIni) != 0;
    s_bNetTrace       = GetPrivateProfileIntA("ClientLog", "NetTrace", 1, szIni) != 0;
    s_bAudioTrace     = GetPrivateProfileIntA("ClientLog", "AudioTrace", 1, szIni) != 0;
    s_bUITrace        = GetPrivateProfileIntA("ClientLog", "UITrace", 1, szIni) != 0;
    s_bAssetTrace     = GetPrivateProfileIntA("ClientLog", "AssetTrace", 1, szIni) != 0;
    int nMaxMB        = GetPrivateProfileIntA("ClientLog", "MaxSizeMB", 32, szIni);
    if (nMaxMB < 1)   nMaxMB = 1;
    if (nMaxMB > 512) nMaxMB = 512;
    s_dwMaxBytes = (DWORD)nMaxMB * 1024u * 1024u;

    _snprintf(s_szLogDir, sizeof(s_szLogDir) - 1, "%s\\Log", szDir);
    s_szLogDir[sizeof(s_szLogDir) - 1] = '\0';

    if (s_bEnabled)
    {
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
        OpenLogFileLocked();
    }

    s_bInitialized = true;
    WriteFormattedLocked(CLOG_INFO, "LOG", "ClientLog initialized");
    LeaveCriticalSection(&s_csLog);
}

void ClientLog_Shutdown()
{
    if (!s_bCsInit)
        return;
    EnterCriticalSection(&s_csLog);
    if (s_pFile)
    {
        WriteFormattedLocked(CLOG_INFO, "LOG", "ClientLog shutdown");
        fflush(s_pFile);
        fclose(s_pFile);
        s_pFile = NULL;
    }
    s_bInitialized = false;
    LeaveCriticalSection(&s_csLog);
}

bool ClientLog_IsCategoryEnabled(EClientLogLevel eLevel)
{
    if (!s_bInitialized || !s_bEnabled)
        return false;
    switch (eLevel)
    {
    case CLOG_RENDER: return s_bRenderTrace != FALSE;
    case CLOG_NET:    return s_bNetTrace != FALSE;
    case CLOG_AUDIO:  return s_bAudioTrace != FALSE;
    case CLOG_UI:     return s_bUITrace != FALSE;
    case CLOG_ASSET:  return s_bAssetTrace != FALSE;
    default:          return true;
    }
}

void ClientLog_Write(EClientLogLevel eLevel, const char* pszTag, const char* pszFormat, ...)
{
    if (!ClientLog_IsCategoryEnabled(eLevel) || !pszFormat)
        return;

    char szBuffer[2048];
    va_list args;
    va_start(args, pszFormat);
    _vsnprintf(szBuffer, sizeof(szBuffer) - 1, pszFormat, args);
    va_end(args);
    szBuffer[sizeof(szBuffer) - 1] = '\0';

    EnterCriticalSection(&s_csLog);
    WriteFormattedLocked(eLevel, pszTag, szBuffer);
    LeaveCriticalSection(&s_csLog);
}

void ClientLog_WriteOnceKey(EClientLogLevel eLevel, const void* pKey, const char* pszTag, const char* pszFormat, ...)
{
    if (!ClientLog_IsCategoryEnabled(eLevel) || !pszFormat || !pKey)
        return;

    EnterCriticalSection(&s_csLog);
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

    char szBuffer[2048];
    va_list args;
    va_start(args, pszFormat);
    _vsnprintf(szBuffer, sizeof(szBuffer) - 1, pszFormat, args);
    va_end(args);
    szBuffer[sizeof(szBuffer) - 1] = '\0';

    WriteFormattedLocked(eLevel, pszTag, szBuffer);
    LeaveCriticalSection(&s_csLog);
}

void ClientLog_LogException(EXCEPTION_POINTERS* pExceptionInfo)
{
    if (!s_bCsInit || !pExceptionInfo || !pExceptionInfo->ExceptionRecord)
        return;

    const EXCEPTION_RECORD* rec = pExceptionInfo->ExceptionRecord;
    const CONTEXT* ctx = pExceptionInfo->ContextRecord;

    char szModName[MAX_PATH];
    strcpy(szModName, "unknown");
    DWORD_PTR modOffset = (DWORD_PTR)rec->ExceptionAddress;

    MEMORY_BASIC_INFORMATION mbi;
    if (VirtualQuery(rec->ExceptionAddress, &mbi, sizeof(mbi)) && mbi.AllocationBase)
    {
        HMODULE hMod = (HMODULE)mbi.AllocationBase;
        if (GetModuleFileNameA(hMod, szModName, sizeof(szModName) - 1) > 0)
        {
            szModName[sizeof(szModName) - 1] = '\0';
            const char* pszSlash = strrchr(szModName, '\\');
            if (pszSlash)
                memmove(szModName, pszSlash + 1, strlen(pszSlash + 1) + 1);
        }
        modOffset = (DWORD_PTR)rec->ExceptionAddress - (DWORD_PTR)hMod;
    }

    ClientLog_Write(
        CLOG_ERR,
        "CRASH",
        "Exception code=0x%08X addr=0x%08X (%s+0x%X) flags=0x%X",
        (unsigned)rec->ExceptionCode,
        (unsigned)(DWORD_PTR)rec->ExceptionAddress,
        szModName,
        (unsigned)modOffset,
        (unsigned)rec->ExceptionFlags
    );

    if (ctx)
    {
        ClientLog_Write(
            CLOG_ERR,
            "CRASH",
            "Regs EIP=0x%08X ESP=0x%08X EBP=0x%08X EAX=0x%08X EBX=0x%08X ECX=0x%08X EDX=0x%08X ESI=0x%08X EDI=0x%08X",
            (unsigned)ctx->Eip,
            (unsigned)ctx->Esp,
            (unsigned)ctx->Ebp,
            (unsigned)ctx->Eax,
            (unsigned)ctx->Ebx,
            (unsigned)ctx->Ecx,
            (unsigned)ctx->Edx,
            (unsigned)ctx->Esi,
            (unsigned)ctx->Edi
        );
    }
}

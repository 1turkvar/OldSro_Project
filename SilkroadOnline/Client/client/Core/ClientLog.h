#pragma once

#include <windows.h>

enum EClientLogLevel
{
    CLOG_INFO   = 0,
    CLOG_WARN   = 1,
    CLOG_ERR    = 2,
    CLOG_NET    = 3,
    CLOG_UI     = 4,
    CLOG_RENDER = 5,
    CLOG_AUDIO  = 6,
    CLOG_ASSET  = 7
};

void ClientLog_Init(const char* pszExeDir);
void ClientLog_Shutdown();
bool ClientLog_IsCategoryEnabled(EClientLogLevel eLevel);
void ClientLog_Write(EClientLogLevel eLevel, const char* pszTag, const char* pszFormat, ...);
void ClientLog_WriteOnceKey(EClientLogLevel eLevel, const void* pKey, const char* pszTag, const char* pszFormat, ...);
void ClientLog_LogException(EXCEPTION_POINTERS* pExceptionInfo);

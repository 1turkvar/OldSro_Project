#pragma once

#include <windows.h>

enum EGameLogLevel
{
    GLOG_INFO    = 0,
    GLOG_WARN    = 1,
    GLOG_ERR     = 2,
    GLOG_TRIGGER = 3,
    GLOG_WORLD   = 4,
    GLOG_SPAWN   = 5,
    GLOG_DB      = 6,
    GLOG_NET     = 7
};

void GameLog_Init(const char* pszExeDir);
void GameLog_Shutdown();
bool GameLog_IsCategoryEnabled(EGameLogLevel eLevel);
void GameLog_Write(EGameLogLevel eLevel, const char* pszTag, const char* pszFormat, ...);
void GameLog_WriteOnceKey(EGameLogLevel eLevel, const void* pKey, const char* pszTag, const char* pszFormat, ...);
void GameLog_LogException(EXCEPTION_POINTERS* pExceptionInfo);

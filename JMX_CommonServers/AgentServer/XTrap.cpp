#include "XTrap.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <list>
#include <strsafe.h>

#include "User.h"
#include "Common/Framework/MassiveMsg.h"
#include "ServerFramework/ServerConfig.h"
#include "ServerFramework/ServerDataExtern.h"

PFN_XTRAP_S_START           g_pfnXTrap_S_Start;
PFN_XTRAP_S_SESSIONINIT     g_pfnXTrap_S_SessionInit;
PFN_XTRAP_S_SETACTIVECODE   g_pfnXTrap_S_SetActiveCode;
PFN_XTRAP_CS_STEP           g_pfnXTrap_CS_Step1;
PFN_XTRAP_CS_STEP           g_pfnXTrap_CS_Step3;
FARPROC                     g_pfnXTrap_S_SessionReset;
FARPROC                     g_pfnXTrap_S_SetModuleOn;
FARPROC                     g_pfnXTrap_S_SetModuleOff;
FARPROC                     g_pfnXTrap_S_SetOption;
FARPROC                     g_pfnXTrap_S_SaveLog;
FARPROC                     g_pfnXTrap_CS_Loading;
FARPROC                     g_pfnXTrap_S_SendGamePacket;
FARPROC                     g_pfnXTrap_S_RecvGamePacket;
HMODULE                     g_hXTrapModule;

BYTE g_abXTrapMap[XTRAP_MAP_COUNT][XTRAP_MAP_SIZE];

DWORD g_dwXTrapLastBroadcastTick;

// BUG(AS-004): XTrap_S_SetActiveCode (and XTrap_S_SaveLog) are not among the checked procedures,
// although XTrap_Initialize calls XTrap_S_SetActiveCode.
DWORD XTrap_LoadDll()
{
    char szDll[17];
    memcpy(szDll, "XTrap4Server.Dll", sizeof(szDll));
    g_hXTrapModule = LoadLibraryA(szDll);
    if (!g_hXTrapModule)
        return GetLastError() | XTRAP_LOAD_FAILED;

    g_pfnXTrap_S_Start = (PFN_XTRAP_S_START)GetProcAddress(g_hXTrapModule, "XTrap_S_Start");
    g_pfnXTrap_S_SessionInit =
        (PFN_XTRAP_S_SESSIONINIT)GetProcAddress(g_hXTrapModule, "XTrap_S_SessionInit");
    g_pfnXTrap_S_SetActiveCode =
        (PFN_XTRAP_S_SETACTIVECODE)GetProcAddress(g_hXTrapModule, "XTrap_S_SetActiveCode");
    g_pfnXTrap_CS_Step1 = (PFN_XTRAP_CS_STEP)GetProcAddress(g_hXTrapModule, "XTrap_CS_Step1");
    g_pfnXTrap_CS_Step3 = (PFN_XTRAP_CS_STEP)GetProcAddress(g_hXTrapModule, "XTrap_CS_Step3");
    g_pfnXTrap_S_SessionReset = GetProcAddress(g_hXTrapModule, "XTrap_S_SessionReset");
    g_pfnXTrap_S_SetModuleOn = GetProcAddress(g_hXTrapModule, "XTrap_S_SetModuleOn");
    g_pfnXTrap_S_SetModuleOff = GetProcAddress(g_hXTrapModule, "XTrap_S_SetModuleOff");
    g_pfnXTrap_S_SetOption = GetProcAddress(g_hXTrapModule, "XTrap_S_SetOption");
    g_pfnXTrap_S_SaveLog = GetProcAddress(g_hXTrapModule, "XTrap_S_SaveLog");
    g_pfnXTrap_CS_Loading = GetProcAddress(g_hXTrapModule, "XTrap_CS_Loading");
    g_pfnXTrap_S_SendGamePacket = GetProcAddress(g_hXTrapModule, "XTrap_S_SendGamePacket");
    g_pfnXTrap_S_RecvGamePacket = GetProcAddress(g_hXTrapModule, "XTrap_S_RecvGamePacket");

    if (g_pfnXTrap_S_Start && g_pfnXTrap_S_SessionInit && g_pfnXTrap_CS_Step1
        && g_pfnXTrap_CS_Step3 && g_pfnXTrap_S_SessionReset && g_pfnXTrap_S_SetModuleOn
        && g_pfnXTrap_S_SetModuleOff && g_pfnXTrap_S_SetOption && g_pfnXTrap_CS_Loading
        && g_pfnXTrap_S_SendGamePacket && g_pfnXTrap_S_RecvGamePacket)
    {
        return 0;
    }
    return XTRAP_LOAD_MISSING_PROC;
}

void XTrap_WriteAdminLog(const char* pszFormat, ...)
{
    if (!pszFormat)
        return;

    char szDir[MAX_PATH];
    if (StringCchPrintfA(szDir, MAX_PATH, "%s\\AgentLog", g_ServerGlobals.szModuleDir))
        return;
    CreateDirectoryA(szDir, NULL);

    SYSTEMTIME st;
    GetLocalTime(&st);

    char szFile[MAX_PATH];
    if (StringCchPrintfA(szFile, MAX_PATH, "%s\\XTrap_%04d-%02d-%02d.log",
                         szDir, st.wYear, st.wMonth, st.wDay))
        return;

    char szText[1024];
    va_list args;
    va_start(args, pszFormat);
    int n = _vsnprintf_s(szText, sizeof(szText), sizeof(szText) - 1, pszFormat, args);
    va_end(args);
    if (n < 0)
        szText[sizeof(szText) - 1] = 0;

    FILE* pFile = NULL;
    if (fopen_s(&pFile, szFile, "a") == 0 && pFile)
    {
        fprintf(pFile, "[%04d-%02d-%02d %02d:%02d:%02d.%03d] %s\n",
                st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond,
                st.wMilliseconds, szText);
        fclose(pFile);
    }
}

DWORD XTrap_Initialize()
{
    FILE* pFile = NULL;
    if (fopen_s(&pFile, "map1.cs3", "rb"))
    {
        LogPrintf(0x2000000, "[For Xtrap] Failed to open XTrap map1 file!!");
        XTrap_WriteAdminLog("[Init] Failed to open map1.cs3");
        return 1;
    }
    fread(g_abXTrapMap[0], XTRAP_MAP_SIZE, 1, pFile);
    fclose(pFile);
    if (fopen_s(&pFile, "map2.cs3", "rb"))
    {
        LogPrintf(0x2000000, "[For Xtrap] Failed to open XTrap map2 file!!");
        XTrap_WriteAdminLog("[Init] Failed to open map2.cs3");
        return 1;
    }
    fread(g_abXTrapMap[1], XTRAP_MAP_SIZE, 1, pFile);
    fclose(pFile);
    DWORD dwLoadRet = XTrap_LoadDll();
    if (dwLoadRet)
    {
        LogPrintf(0x2000000, "[For Xtrap] Failed to XTrap Load DLL!!");
        XTrap_WriteAdminLog("[Init] XTrap_LoadDll failed: 0x%08X (%lu)", dwLoadRet, dwLoadRet);
        return 1;
    }
    DWORD dwStartRet = g_pfnXTrap_S_Start(XTRAP_TIMEOUT, XTRAP_MAP_COUNT, g_abXTrapMap, NULL);
    if (dwStartRet)
    {
        XTrap_WriteAdminLog("[Init] XTrap_S_Start failed: 0x%08X (%lu)", dwStartRet, dwStartRet);
        return 1;
    }
    DWORD dwActiveRet = g_pfnXTrap_S_SetActiveCode(XTRAP_ACTIVE_CODE);
    XTrap_WriteAdminLog("[Init] XTrap initialized (SetActiveCode=0x%08X, Timeout=%d, StepInterval=%d)",
                        dwActiveRet, XTRAP_TIMEOUT, XTRAP_STEP_INTERVAL);
    return dwActiveRet;
}

int XTrap_IsStepDue(sUser* pUser)
{
    if (!pUser)
        return 0;
    if (GetTickCount() - pUser->dwXTrapTick > XTRAP_STEP_INTERVAL)
    {
        pUser->dwXTrapTick = GetTickCount();
        return 1;
    }
    return 0;
}

// The user's AgentServer.exe is patched here (AGENT_XTRAP_DETECTION_OFF builds that variant):
// the check of the XTrap_CS_Step1 result is an unconditional jump, so a detected user is never
// collected, and the call made for each collected user is replaced by NOPs.
// RECONSTRUCTED: the jump at 0x4046e5 is "eb 7e" after "test ebx, ebx" (ebx = the Step1 result);
// the original is taken as "74 7e" (jz: skip on 0, the XTrap success value).
// RECONSTRUCTED: the NOPed instruction at 0x40479b is one 5-byte instruction after
// "mov esi, [node + 8]" (the collected user) without argument pushes, i.e. a direct call with the
// user in a register. No such helper is left in the binary; the user is taken to be
// disconnected as the module does with every misbehaving client (DisconnectSession(session, 1),
// e.g. the traffic filter, 0x620D, 0x6905).
void XTrap_BroadcastStep1()
{
    BYTE abChallenge[1 + XTRAP_PACKET_SIZE];
    abChallenge[0] = 0;
    memset(abChallenge + 1, 0, XTRAP_PACKET_SIZE);
    std::list<sUser*> listDetected;
    for (AgentUserMap::iterator it = g_UserManager.m_mapUser.begin();
         it != g_UserManager.m_mapUser.end(); ++it)
    {
        sUser* pUser = it->second;
        if (!pUser)
        {
            LogPrintf(0, "[For Xtrap] Broadcasting Target User Is NULL");
            continue;
        }
        DWORD dwPrevXTrapTick = pUser->dwXTrapTick;
        if (XTrap_IsStepDue(pUser) != 1)
            continue;
        abChallenge[0] = 1;
        DWORD dwResult = g_pfnXTrap_CS_Step1(pUser->abXTrapSession, abChallenge + 1);
        CMsg* pMsg = g_pBSNet->AllocMsg(TRUE);
        pMsg->SetOpcode(0x2113);
        BYTE byType = 1;
        pMsg->WriteBytes(&byType, 1);
        pMsg->WriteBytes(abChallenge, sizeof(abChallenge));
        const int sendResult = g_pBSNet->SendMsg(pUser->dwSessionID, pMsg);
        g_pBSNet->ReleaseMsg(pMsg);
        XTrap_WriteAdminLog("[Step1] JID=%lu SessionID=%lu Bytes=%u Step1Result=0x%08lX SendResult=%d",
                            pUser->dwJID, pUser->dwSessionID, (unsigned int)(1 + sizeof(abChallenge)),
                            dwResult, sendResult);
#ifdef AGENT_XTRAP_DETECTION_OFF
        (void)dwResult;
        (void)dwPrevXTrapTick;
#else
        if (!dwResult)
            continue;
        DWORD dwNow = GetTickCount();
        DWORD dwXTrapElapsed = dwNow - dwPrevXTrapTick;
        DWORD dwRecvElapsed = dwNow - pUser->dwRecvTick;
        std::string strIP;
        if (g_pBSNet->GetSessionPeerAddress(pUser->dwSessionID, &strIP, NULL, NULL) != 1)
        {
            char szIP[32];
            StringCchPrintfA(szIP, sizeof(szIP), "%lu.%lu.%lu.%lu",
                             (pUser->dwIP) & 0xFF,
                             (pUser->dwIP >> 8) & 0xFF,
                             (pUser->dwIP >> 16) & 0xFF,
                             (pUser->dwIP >> 24) & 0xFF);
            strIP = szIP;
        }
        LogPrintf(0x2000000, "[For Xtrap] Hack Detect!! %s (Result=0x%08X, JID=%lu, IP=%s)",
                  pUser->strID.c_str(), dwResult, pUser->dwJID, strIP.c_str());
        LogPrintf(0x2000001, "[For Xtrap] Hack Detect!! %s (Result=0x%08X, JID=%lu, IP=%s)",
                  pUser->strID.c_str(), dwResult, pUser->dwJID, strIP.c_str());
        XTrap_WriteAdminLog(
            "[HackDetect] UserID=%s JID=%lu SessionID=%lu IP=%s Step1Result=0x%08X(%lu) "
            "Action=Disconnect XTrapElapsedMs=%lu TrafficWindowAgeMs=%lu TrafficWindowPacketCount=%lu",
            pUser->strID.c_str(), pUser->dwJID, pUser->dwSessionID, strIP.c_str(),
            dwResult, dwResult, dwXTrapElapsed, dwRecvElapsed, pUser->dwRecvCount);
        listDetected.push_back(pUser);
#endif
    }
#ifndef AGENT_XTRAP_DETECTION_OFF
    for (std::list<sUser*>::iterator it = listDetected.begin(); it != listDetected.end(); ++it)
    {
        sUser* pUser = *it;
        g_pBSNet->DisconnectSession(pUser->dwSessionID, 1);
    }
#endif
    listDetected.clear();
}

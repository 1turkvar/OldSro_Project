#include "CertificationServer.h"

#include <map>
#include <stdarg.h>
#include <stdio.h>
#include <string>

#include "BSLib/BSDebug.h"
#include "BSLib/DB/Database.h"
#include "BillingServer.h"
#include "CertDB.h"
#include "CertificationMainProcess.h"
#include "ServerFramework/ServerConfig.h"
#include "ServerFramework/ServerDataExtern.h"
#include "ServerFramework/ServerProcess.h"

using namespace ServerFramework;

CCertificationServer g_CertificationServer;

CDBSessionMgr* g_pCertificationDBSession = NULL;
CDBSessionMgr* g_pAccountDBSession = NULL;

void CertStartupLog(const char* pszFmt, ...)
{
    char szDir[MAX_PATH];
    DWORD dwLen = GetModuleFileNameA(NULL, szDir, MAX_PATH);
    if (dwLen == 0 || dwLen >= MAX_PATH)
        return;
    char* pSlash = strrchr(szDir, '\\');
    if (pSlash)
        strcpy_s(pSlash + 1, MAX_PATH - (size_t)(pSlash + 1 - szDir), "CertLog");
    else
        strcpy_s(szDir, MAX_PATH, "CertLog");

    CreateDirectoryA(szDir, NULL);

    char szPath[MAX_PATH];
    if (sprintf_s(szPath, sizeof(szPath), "%s\\CertStartup.txt", szDir) < 0)
        return;

    FILE* pFile = NULL;
    if (fopen_s(&pFile, szPath, "a") != 0 || !pFile)
        return;

    SYSTEMTIME st;
    GetLocalTime(&st);
    fprintf(pFile, "[%04u-%02u-%02u %02u:%02u:%02u.%03u] ",
            st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);

    va_list ap;
    va_start(ap, pszFmt);
    vfprintf(pFile, pszFmt, ap);
    va_end(ap);
    fprintf(pFile, "\n");
    fflush(pFile);
    fclose(pFile);
}

const char* CCertificationServer::FindConfigValue(const char* pszKey)
{
    std::string strKey(pszKey);
    std::map<std::string, std::string>::iterator it = g_ServerGlobals.mapExtra.find(strKey);
    if (it == g_ServerGlobals.mapExtra.end())
        return NULL;
    return it->second.c_str();
}

CCertificationServer::CCertificationServer()
{
}

CCertificationServer::~CCertificationServer()
{
}

void CCertificationServer::SetDefaultEngineConfig()
{
    m_EngineParam.aSocket[0].nSendQueueLimit = -1;
    m_EngineParam.aSocket[1].nSendQueueLimit = -1;
    m_EngineParam.dwFlags = 0x33;
    m_EngineParam.nAcceptCount = 100;
    m_EngineParam.dwMaxConnectTime = 60;
    MEMORYSTATUS status;
    GlobalMemoryStatus(&status);
    m_EngineParam.dwFileCacheLimit = (DWORD)(status.dwTotalPhys >> 2);
    m_EngineParam.dw8C = 0x112;
    m_EngineParam.dw90 = 0x201;
    m_EngineParam.aSocket[1].dwSendMode = 1;
    m_EngineParam.aSocket[0].dwSendMode = 0;
    m_EngineParam.nSendFileType = 2;
    m_EngineParam.nRecvFileType = 1;
    m_EngineParam.bSecurityMode = 3;
}

bool CCertificationServer::RegisterMainProcessTask()
{
    CertStartupLog("RegisterMainProcessTask: entering");
    BSInstallSETranslator();
    bool bOk = g_pBSNet->RegisterProactor(SERVER_TASK_MAIN, NULL,
                                          &CCertificationMainProcess::classCCertificationMainProcess,
                                          NULL)
        && g_pBSNet->StartProactorWorkers(SERVER_TASK_MAIN, 1, 0, 0, 0, NULL) != FALSE;
    CertStartupLog("RegisterMainProcessTask: result=%d", bOk ? 1 : 0);
    return bOk;
}

// The certification server is the root: there is nobody to certify against. Load the
// architecture from SRO_CERTIFICATION instead (the framework then treats this module
// exactly like every other one: listener, architecture view, status broadcasts), switch
// to state 5 (in service) and start the billing pages.
bool CCertificationServer::RequestServerCertification()
{
    CertStartupLog("RequestServerCertification: entering");
    const char* pszCertDB = FindConfigValue("CertificationDBConfig");
    if (!pszCertDB)
    {
        CertStartupLog("RequestServerCertification: ERROR CertificationDBConfig missing in Server.cfg");
        LogPrintf(0x2000000, "CertificationDBConfig required !!!");
        return false;
    }
    CertStartupLog("RequestServerCertification: CertificationDBConfig='%s'", pszCertDB);
    if (!CDatabase::InitEnvironment(pszCertDB))
    {
        CertStartupLog("RequestServerCertification: ERROR CDatabase::InitEnvironment failed");
        LogPrintf(0x2000000, "cannot initialize DB environment");
        return false;
    }
    g_pCertificationDBSession = CDatabase::CreateSession(NULL);
    if (!g_pCertificationDBSession)
    {
        CertStartupLog("RequestServerCertification: ERROR CDatabase::CreateSession(NULL) failed");
        LogPrintf(0x2000000, "cannot connect DB");
        return false;
    }
    CertStartupLog("RequestServerCertification: CertificationDB connected");
    LogPrintf(0, "DB Connected.");

    const char* pszAccountDB = FindConfigValue("AccountDBConfig");
    if (pszAccountDB)
    {
        CertStartupLog("RequestServerCertification: connecting AccountDBConfig");
        g_pAccountDBSession = CDatabase::CreateSession(pszAccountDB);
        if (!g_pAccountDBSession)
        {
            CertStartupLog("RequestServerCertification: WARN AccountDB CreateSession failed");
            LogPrintf(0x2000000, "cannot connect to account DB : billing_silkdatacall answers -1");
        }
        else
        {
            CertStartupLog("RequestServerCertification: AccountDB connected");
            LogPrintf(0, "Account DB Connected Successfully");
        }
    }

    if (!CertDB_LoadArchitecture(g_pCertificationDBSession))
    {
        CertStartupLog("RequestServerCertification: ERROR CertDB_LoadArchitecture failed");
        return false;
    }
    CertStartupLog("RequestServerCertification: architecture loaded (modules=%d, bodies=%d, cords=%d)",
                   (int)g_pCertModuleList->size(), (int)g_pServerBodyList->size(),
                   (int)g_pServerCordList->size());
    LogPrintf(0, "certification architecture loaded: %d modules, %d bodies, %d cords",
              (int)g_pCertModuleList->size(), (int)g_pServerBodyList->size(),
              (int)g_pServerCordList->size());

    if (!CreateListener())
    {
        CertStartupLog("RequestServerCertification: ERROR CreateListener failed");
        return false;
    }
    CertStartupLog("RequestServerCertification: CreateListener succeeded");

    SetServerState(5);
    bool bBilling = BillingServer_Start();
    CertStartupLog("RequestServerCertification: BillingServer_Start=%d", bBilling ? 1 : 0);
    return true;
}

bool CCertificationServer::OnShutdown()
{
    BillingServer_Stop();
    return true;
}

#include "CertificationServer.h"

#include <process.h>

#include "ServerFramework/ServerApp.h"

// _WinMain@16
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR lpCmdLine, int)
{
    CertStartupLog("WinMain: starting CertificationServer (cmdLine='%s')", lpCmdLine ? lpCmdLine : "");
    g_pServerApp = &g_CertificationServer;
    int nRet = ServerFramework::CServerApp::Startup(hInstance, lpCmdLine);
    CertStartupLog("WinMain: CServerApp::Startup exited with code %d", nRet);
    return nRet;
}

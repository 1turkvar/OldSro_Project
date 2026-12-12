#pragma once

#include <windows.h>

// The X-TRAP anti-cheat client library (XTrap4Client, linked statically into the original exe at
// 0xB78EE0 .. 0xB8xxxx; its log lines read "[X-TRAP] %s %s"). The library is third-party code and is
// not part of this repository. CGame reports incoming challenges as unsupported until the
// client library is integrated.

// 0xB78EE0 (InitInstance, right after the main window exists): install the module's alive callback
// and start its keep-alive check.
// TODO(port): 0xB78EE0 body not recovered (third-party X-TRAP library).
inline int XTrap_C_KeepAlive()
{
    return 0;
}

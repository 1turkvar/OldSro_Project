#pragma once

#include <windows.h>

// The caller owns the open file, including any client log appended after the dump.
BOOL BSDebugWriteDumpFile(HANDLE file, EXCEPTION_POINTERS* info, BOOL scanMemory);

#pragma once
#include <windows.h>

class CGameWorld;
class CGameWorldMgr;
class CSiegeFortress;

// Borrowed for the duration of guild-info serialization. No ownership transfer.
CGameWorld* FortressWorldForGuild(CGameWorldMgr* manager, WORD id, CSiegeFortress* fortress);

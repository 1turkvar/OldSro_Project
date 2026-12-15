#pragma once

#include <windows.h>

// 0x9E18F0 (free, cdecl; index FindNearestItemId): the GID of the nearest dropped item (CIItem) within
// 50 world units of the local player that nobody is picking up; 0 when there is none (CGInterface's
// pick-up hotkey).
DWORD FindNearestItemId();

struct HuntPolygon;
struct D3DXVECTOR3;
DWORD FindHuntItem(WORD region, const D3DXVECTOR3& center, float radius, DWORD skipId, const HuntPolygon* area=NULL,float pickupRange=50.0f);
bool RequestGroundPickup(DWORD id);

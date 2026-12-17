// Client-only test users. Entries never own an entity and are dropped on GID unregister.
namespace
{
    struct GhostSlot
    {
        CICUser* user;
        DWORD entity;
        WORD region;
        D3DXVECTOR3 center;
        int radius;
        DWORD nextMove;
    };
    GhostSlot ghosts[MaxGhostUsers];
    unsigned roaming, nextGhost;
    DWORD lastGhostTick;

    void DropGhost(GhostSlot& slot)
    {
        if (slot.user && slot.radius)
            --roaming;
        slot.user = NULL;
        slot.radius = 0;
    }

    CICUser* ResolveGhost(unsigned index)
    {
        GhostSlot& slot = ghosts[index];
        if (!slot.user)
            return NULL;
        CIGIDObject* obj = CIGIDObject::GetGidObject(kFirstGhostGID + index);
        if (!obj || obj != slot.user || obj == g_pLocalPlayer ||
            obj->m_dwEntityId != slot.entity || !obj->IsExactKindOf(&g_CICUserRuntimeClass))
        {
            DropGhost(slot);
            return NULL;
        }
        return slot.user;
    }

    bool TrackGhost(unsigned index, WORD region, const D3DXVECTOR3& center, int radius)
    {
        if (index >= MaxGhostUsers)
            return false;
        CIGIDObject* obj = CIGIDObject::GetGidObject(kFirstGhostGID + index);
        if (!obj || obj == g_pLocalPlayer || !obj->IsExactKindOf(&g_CICUserRuntimeClass))
            return false;
        GhostSlot& slot = ghosts[index];
        DropGhost(slot);
        slot.user = static_cast<CICUser*>(obj);
        slot.entity = obj->m_dwEntityId;
        slot.region = region;
        slot.center = center;
        slot.radius = radius;
        slot.nextMove = GetTickCount() + (index * 73u) % 800u;
        if (radius)
            ++roaming;
        return true;
    }
}

void ForgetGhostUser(DWORD gid, CIGIDObject* object)
{
    const DWORD index = gid - kFirstGhostGID;
    if (index < MaxGhostUsers && ghosts[index].user == object)
        DropGhost(ghosts[index]);
}

int CountGhostUsers(int& moving, int& walking)
{
    int total = 0;
    moving = walking = 0;
    for (unsigned i = 0; i < MaxGhostUsers; ++i)
    {
        CICUser* user = ResolveGhost(i);
        if (!user)
            continue;
        ++total;
        if (ghosts[i].radius)
            ++moving;
        if (user->m_movement.bAdvancing)
            ++walking;
    }
    return total;
}

int ClearGhostUsers()
{
    int removed = 0;
    for (unsigned i = 0; i < MaxGhostUsers; ++i)
    {
        CICUser* user = ResolveGhost(i);
        if (!user)
            continue;
        DropGhost(ghosts[i]);
        user->Despawn(1);
        ++removed;
    }
    return removed;
}

void UpdateGhostUsers()
{
    if (!roaming || !g_pLocalPlayer || !g_pRegionManager)
        return;
    const DWORD now = GetTickCount();
    if (now - lastGhostTick < 50)
        return;
    lastGhostTick = now;
    // Bound navigation work per frame, including when no destination is reachable.
    unsigned budget = 12;
    for (unsigned n = 0; n < MaxGhostUsers && budget; ++n)
    {
        const unsigned i = nextGhost;
        nextGhost = (nextGhost + 1) % MaxGhostUsers;
        GhostSlot& slot = ghosts[i];
        if (!slot.radius || (LONG)(now - slot.nextMove) < 0)
            continue;
        CICUser* user = ResolveGhost(i);
        if (!user || user->m_bMovementFrozen || user->m_movement.bLocalControl ||
            user->m_movement.bAdvancing || user->m_movement.bMoving)
            continue;
        --budget;
        slot.nextMove = now + 500 + (i * 37u) % 500u;
        WORD region;
        D3DXVECTOR3 dest;
        if (!CGScript::PickRandomWalkablePoint(slot.region, &slot.center, slot.radius, &region, &dest))
            continue;
        const float dx = dest.x - user->m_vLocalPos.x;
        const float dz = dest.z - user->m_vLocalPos.z;
        if (region == user->m_wRegionId && dx * dx + dz * dz <= 25.0f)
            continue;
        if (!CGScript::IsLineWalkable(user->m_wRegionId, &user->m_vLocalPos, region, &dest))
            continue;
        // Same movement controller and state as OnObjectMove, without a network request.
        user->m_movement.BeginMoveToPosition(region, &dest);
        user->TryEnterState(9, 0);
    }
}

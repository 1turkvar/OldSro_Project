#pragma once

#include "NavMesh_new/RegionID.h"
#include <vector>

class CICMonster;

class CHuntNavigation
{
public:
    enum Result { ATTACK, WALKING, NO_ROUTE, NO_MESH, SEARCH_LIMIT };

    CHuntNavigation();
    Result Approach(const CICMonster& target, const NavPlace& center, float radius);
    void Cancel();
    void Reset();
    void Pause();
    void Skip(DWORD target, Result reason);
    unsigned GetSkippedTargets(DWORD* targets) const;
    enum { SKIP_COUNT = 8 };

private:
    bool OwnsWaypoint() const;

    std::vector<NavPlace> m_route;
    NavPlace m_goal;
    DWORD m_owner;
    DWORD m_target;
    DWORD m_progressAt;
    DWORD m_waitAt;
    float m_bestDistance;
    unsigned m_waypoint;
    unsigned m_replans;
    bool m_sent;
    struct SSkippedTarget
    {
        DWORD id;
        DWORD at;
        DWORD duration;
    };
    SSkippedTarget m_skipped[SKIP_COUNT];
    unsigned m_nextSkip;
};

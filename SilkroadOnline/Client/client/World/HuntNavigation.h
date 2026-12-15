#pragma once

#include "NavMesh_new/RegionID.h"
#include <vector>
#include "HuntPolygon.h"

class CICMonster;

class CHuntNavigation
{
public:
    enum Result { ATTACK, WALKING, NO_ROUTE, NO_MESH, SEARCH_LIMIT, TARGET_NOT_SELECTED, ARRIVED, INTERRUPTED };

    CHuntNavigation();
    void SetPolygon(const HuntPolygon& polygon) { m_polygon=polygon; }
    Result Approach(const CICMonster& target, const NavPlace& center, float radius);
    Result WalkTo(const NavPlace& goal);
    void NoteAttack(const CICMonster& target);
    bool HasDirectApproach(const CICMonster& target) const;
    bool Patrol(const NavPlace& center, float radius, bool compact);
    bool IsDiscouraged(const NavPlace& from,const NavPlace& to,DWORD now) const;
    enum PatrolState { WAIT_SCAN, OTHER_MOVE, MISSING_CELL, NO_STEP, STALLED, PATROL_MOVING };
    PatrolState PatrolStatus() const { return m_patrolState; }
    bool IsPatrolling() const { return m_patrolling && m_sent; }
    void CancelPatrol();
    void CancelPursuit();
    void Cancel();
    void Reset();
    void Pause();
    void Skip(DWORD target, Result reason);
    unsigned GetSkippedTargets(DWORD* targets) const;
    enum { SKIP_COUNT = 8 };

private:
    bool OwnsWaypoint() const;
    bool SendWaypoint(const NavPlace& player, const NavPlace& destination, DWORD now);
    bool HasWaypointProgress(const NavPlace& player, DWORD now);
    Result TrySidestep(const NavPlace& player, const NavPlace& goal, const NavPlace& center,
                       float radius, float clearance, DWORD now);

    struct FailedDirection
    {
        WORD region;
        float x,z,dx,dz;
        DWORD at;
        unsigned failures;
    };
    FailedDirection m_failed[8];
    unsigned m_nextFailed;
    int DirectionIndex(const NavPlace& from,const NavPlace& to,DWORD now) const;
    void RecordStall(const NavPlace& from,const NavPlace& to,DWORD now);
    void ClearStall(const NavPlace& from,const NavPlace& to,DWORD now);
    PatrolState m_patrolState;
    unsigned m_visits[HuntPolygon::MAX_CORNERS];
    HuntPolygon m_polygon;
    std::vector<NavPlace> m_route;
    NavPlace m_goal;
    NavPlace m_destination;
    NavPlace m_legStart;
    DWORD m_owner;
    DWORD m_target;
    DWORD m_progressAt;
    DWORD m_waitAt;
    float m_bestDistance;
    unsigned m_waypoint;
    unsigned m_replans;
    NavPlace m_attackOrigin;
    DWORD m_attackAt;
    DWORD m_attackHealth;
    unsigned m_sidestep;
    bool m_attackPending;
    bool m_sent;
    bool m_patrolling;
    DWORD m_patrolStarted;
    DWORD m_patrolLastProbe;
    unsigned m_patrolStep;
    struct SSkippedTarget
    {
        DWORD id;
        DWORD at;
        DWORD duration;
    };
    SSkippedTarget m_skipped[SKIP_COUNT];
    unsigned m_nextSkip;
};

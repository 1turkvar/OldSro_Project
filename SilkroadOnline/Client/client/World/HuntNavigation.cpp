#include "NavMesh_new/RegionManagerBody.h"
#include "HuntNavigation.h"
#include "CICMonster.h"
#include "CICPlayer.h"
#include "CGInterface.h"
#include "Data/CCharacterData.h"
#include "SMovementCtl.h"
#include <math.h>
#include <map>
#include <queue>

namespace
{
    const DWORD MOVE_BLOCKED = 0x00000001;
    const DWORD MOVE_OUT_OF_MESH = 0x10000000;
    const float GRID_STEP = 32.0f;
    const float MAX_PROBE_STEP = 64.0f;
    const float ARRIVAL_DISTANCE = 5.0f;
    const float TARGET_DRIFT = 48.0f;
    const float SURFACE_TOLERANCE = 8.0f;
    const float MAX_WAYPOINT_DISTANCE = 128.0f;
    const float MIN_PROGRESS = 2.0f;
    const DWORD PROGRESS_TIMEOUT = 3500;
    const unsigned MAX_REPLANS = 2;
    const unsigned MAX_EXPANSIONS = 160;
    const unsigned MAX_PROBES = 2400;

    enum Passage { CLEAR, BLOCKED, UNKNOWN, PROBE_LIMIT };

    float DistanceXZ(const NavPlace& a, const NavPlace& b)
    {
        const float x = a.x - b.x;
        const float z = a.z - b.z;
        return (float)sqrt(x*x + z*z);
    }

    bool SameSurface(const NavPlace& a, const NavPlace& b)
    {
        return a.wRegionID == b.wRegionID && a.dw04 == b.dw04 &&
            fabs(a.y - b.y) <= SURFACE_TOLERANCE;
    }

    Passage ResolveStep(const NavPlace& start, NavPlace& end, unsigned* probes)
    {
        if (!g_pRegionManager || !start.dw00)
            return UNKNOWN;
        if (probes)
        {
            if (*probes == MAX_PROBES)
                return PROBE_LIMIT;
            ++*probes;
        }
        NavPlace from = start;
        const NavPlace requested = end;
        const DWORD result = g_pRegionManager->ResolveMove(1, 1, &from, &end, NULL, NULL);
        if (result & MOVE_OUT_OF_MESH)
            return UNKNOWN;
        if ((result & MOVE_BLOCKED) || end.wRegionID != requested.wRegionID ||
            DistanceXZ(end, requested) > 1.5f)
            return BLOCKED;
        return end.dw00 ? CLEAR : UNKNOWN;
    }

    // Validate the center and both sides of the character. Each query carries the
    // resolved cell and height forward so a point on a bridge stays on its surface.
    Passage ResolveSegment(const NavPlace& start, const NavPlace& target, float clearance,
                           NavPlace& end, unsigned* probes = NULL)
    {
        if (!start.dw00 || start.wRegionID != target.wRegionID)
            return UNKNOWN;
        const float distance = DistanceXZ(start, target);
        const int steps = 1 + (int)(distance / MAX_PROBE_STEP);
        const float sideX = distance > 0.0f ? (target.z - start.z) * clearance / distance : 0.0f;
        const float sideZ = distance > 0.0f ? (start.x - target.x) * clearance / distance : 0.0f;
        end = start;
        for (int i=1; i<=steps; ++i)
        {
            const float fraction = (float)i / steps;
            NavPlace next = end;
            next.x = start.x + (target.x - start.x)*fraction;
            next.z = start.z + (target.z - start.z)*fraction;
            Passage passage = ResolveStep(end, next, probes);
            if (passage != CLEAR)
                return passage;
            for (int side=-1; clearance > 0.0f && distance > 0.0f && side<=1; side+=2)
            {
                NavPlace shoulder = end;
                shoulder.x += sideX * side;
                shoulder.z += sideZ * side;
                passage = ResolveStep(end, shoulder, probes);
                if (passage != CLEAR)
                    return passage;
                NavPlace shoulderEnd = shoulder;
                shoulderEnd.x = next.x + sideX * side;
                shoulderEnd.z = next.z + sideZ * side;
                passage = ResolveStep(shoulder, shoulderEnd, probes);
                if (passage != CLEAR)
                    return passage;
                if (!SameSurface(next, shoulderEnd))
                    return BLOCKED;
            }
            end = next;
        }
        return CLEAR;
    }

    Passage CheckApproach(const NavPlace& start, const NavPlace& target, float clearance,
                          unsigned* probes = NULL)
    {
        if (!target.dw00)
            return UNKNOWN;
        NavPlace end;
        const Passage passage = ResolveSegment(start, target, clearance, end, probes);
        return passage == CLEAR && !SameSurface(end, target) ? BLOCKED : passage;
    }

    struct SNodeKey
    {
        int x, z;
        DWORD cell, object;

        bool operator<(const SNodeKey& other) const
        {
            if (x != other.x) return x < other.x;
            if (z != other.z) return z < other.z;
            if (cell != other.cell) return cell < other.cell;
            return object < other.object;
        }
    };

    struct SNode
    {
        NavPlace place;
        int x, z, parent;
        float cost;
        bool closed;
    };

    struct SOpenNode
    {
        int index;
        float score;

        bool operator<(const SOpenNode& other) const { return score > other.score; }
    };

    CHuntNavigation::Result PlanRoute(const NavPlace& start, const NavPlace& target,
                                      const NavPlace& center, float radius, float clearance,
                                      std::vector<NavPlace>& route)
    {
        typedef std::map<SNodeKey, int> NodeIndex;
        NodeIndex index;
        std::vector<SNode> nodes;
        std::priority_queue<SOpenNode> open;
        const SNode root = { start, 0, 0, -1, 0.0f, false };
        const SNodeKey rootKey = { 0, 0, start.dw00, start.dw04 };
        const SOpenNode first = { 0, DistanceXZ(start, target) };
        nodes.push_back(root);
        index[rootKey] = 0;
        open.push(first);
        bool missingMesh = false;
        unsigned expanded = 0;
        unsigned probes = 0;
        // Cardinal edges and verified diagonals. No edge may leave the hunt circle.
        const int directions[8][2] = { {1,0}, {-1,0}, {0,1}, {0,-1},
                                        {1,1}, {1,-1}, {-1,1}, {-1,-1} };
        while (!open.empty())
        {
            const int current = open.top().index;
            open.pop();
            if (nodes[current].closed)
                continue;
            if (expanded++ == MAX_EXPANSIONS)
                return CHuntNavigation::SEARCH_LIMIT;
            nodes[current].closed = true;
            const SNode node = nodes[current];
            const Passage approach = node.parent >= 0 ?
                CheckApproach(node.place, target, clearance, &probes) : BLOCKED;
            if (approach == PROBE_LIMIT)
                return CHuntNavigation::SEARCH_LIMIT;
            if (approach == CLEAR)
            {
                for (int i=current; nodes[i].parent>=0; i=nodes[i].parent)
                    route.push_back(nodes[i].place);
                // Stored from goal to start; the executor consumes points from the back.
                return CHuntNavigation::WALKING;
            }

            for (unsigned d=0; d<8; ++d)
            {
                SNode next = node;
                next.x += directions[d][0];
                next.z += directions[d][1];
                NavPlace destination = node.place;
                destination.x = start.x + next.x * GRID_STEP;
                destination.z = start.z + next.z * GRID_STEP;
                if (DistanceXZ(destination, center) > radius)
                    continue;
                const Passage passage = ResolveSegment(node.place, destination, clearance, next.place, &probes);
                if (passage == PROBE_LIMIT)
                    return CHuntNavigation::SEARCH_LIMIT;
                if (passage != CLEAR)
                {
                    missingMesh = missingMesh || passage == UNKNOWN;
                    continue;
                }

                const SNodeKey key = { next.x, next.z, next.place.dw00, next.place.dw04 };
                NodeIndex::iterator found = index.find(key);
                next.parent = current;
                next.cost += DistanceXZ(node.place, next.place);
                next.closed = false;
                int nextIndex;
                if (found == index.end())
                {
                    nextIndex = (int)nodes.size();
                    index[key] = nextIndex;
                    nodes.push_back(next);
                }
                else
                {
                    nextIndex = found->second;
                    if (nodes[nextIndex].closed || nodes[nextIndex].cost <= next.cost)
                        continue;
                    nodes[nextIndex] = next;
                }
                const SOpenNode entry = { nextIndex, next.cost + DistanceXZ(next.place, target) };
                open.push(entry);
            }
        }
        return missingMesh ? CHuntNavigation::NO_MESH : CHuntNavigation::NO_ROUTE;
    }
}

CHuntNavigation::CHuntNavigation()
    : m_owner(0), m_target(0), m_progressAt(0), m_waitAt(0), m_bestDistance(0),
      m_waypoint(0), m_replans(0), m_sent(false), m_nextSkip(0)
{
    ZeroMemory(m_skipped, sizeof(m_skipped));
    ZeroMemory(&m_goal, sizeof(m_goal));
}

bool CHuntNavigation::OwnsWaypoint() const
{
    if (!m_sent || !g_pCGInterface)
        return false;
    const CNavigationDeadreckon* movement = g_pCGInterface->GetMovementController();
    const NavPlace& waypoint = m_route[m_waypoint];
    return !movement->m_bPendingMove && !movement->m_bResendPending && !movement->m_dwTargetGID &&
        movement->m_place.wRegionID == waypoint.wRegionID &&
        movement->m_place.x == waypoint.x && movement->m_place.y == waypoint.y &&
        movement->m_place.z == waypoint.z;
}

void CHuntNavigation::Cancel()
{
    if (OwnsWaypoint() && g_pLocalPlayer && g_pLocalPlayer->m_dwGID == m_owner &&
        g_pLocalMovementOwner == g_pLocalPlayer &&
        g_pLocalPlayer->m_wRegionId == m_route[m_waypoint].wRegionID)
        g_pCGInterface->RequestStopMovement();
    m_sent = false;
    m_route.clear();
    m_target = 0;
    m_replans = 0;
}

void CHuntNavigation::Reset()
{
    Cancel();
    ZeroMemory(m_skipped, sizeof(m_skipped));
    m_nextSkip = 0;
}

void CHuntNavigation::Pause()
{
    m_progressAt = m_waitAt = GetTickCount();
}

void CHuntNavigation::Skip(DWORD target, Result reason)
{
    Cancel();
    SSkippedTarget& entry = m_skipped[m_nextSkip];
    entry.id = target;
    entry.at = GetTickCount();
    entry.duration = reason == NO_MESH ? 3000 : 10000;
    m_nextSkip = (m_nextSkip + 1) % SKIP_COUNT;
}

unsigned CHuntNavigation::GetSkippedTargets(DWORD* targets) const
{
    const DWORD now = GetTickCount();
    unsigned count = 0;
    for (unsigned i=0; i<SKIP_COUNT; ++i)
    {
        if (m_skipped[i].id && now - m_skipped[i].at < m_skipped[i].duration)
            targets[count++] = m_skipped[i].id;
    }
    return count;
}

CHuntNavigation::Result CHuntNavigation::Approach(const CICMonster& target, const NavPlace& center, float radius)
{
    const DWORD now = GetTickCount();
    const NavPlace player = g_pLocalPlayer->GetCurrentPlace();
    const NavPlace goal = target.GetCurrentPlace();
    const SCharacterRecord* record = g_pLocalPlayer->m_pCharRecord;
    const float clearance = record ? (float)record->dwBCRadius : 0.0f;

    if (m_target != target.m_dwGID)
    {
        Cancel();
        m_owner = g_pLocalPlayer->m_dwGID;
        m_target = target.m_dwGID;
    }
    if (m_sent && !OwnsWaypoint())
    {
        // A different movement request replaced ours. Give it time to run.
        m_sent = false;
        m_route.clear();
        m_waitAt = now;
        return WALKING;
    }
    if (m_route.empty() && now - m_waitAt < 750)
        return WALKING;

    if (m_sent)
    {
        const NavPlace& waypoint = m_route[m_waypoint];
        const float distance = DistanceXZ(player, waypoint);
        if (distance <= ARRIVAL_DISTANCE && SameSurface(player, waypoint))
        {
            m_sent = false;
            m_route.resize(m_waypoint);
            m_waitAt = now - 750;
        }
        else
        {
            if (distance < m_bestDistance - MIN_PROGRESS)
            {
                m_bestDistance = distance;
                m_progressAt = now;
            }
            if (now - m_progressAt < PROGRESS_TIMEOUT)
                return WALKING;
            const unsigned replans = m_replans + 1;
            Cancel();
            m_target = target.m_dwGID;
            m_replans = replans;
            if (m_replans > MAX_REPLANS)
                return NO_ROUTE;
        }
    }

    const Passage direct = CheckApproach(player, goal, clearance);
    if (direct == CLEAR)
    {
        Cancel();
        return ATTACK;
    }
    if (direct == UNKNOWN && (!player.dw00 || !goal.dw00 || !g_pRegionManager))
        return NO_MESH;

    if (!m_route.empty() && (DistanceXZ(goal, m_goal) > TARGET_DRIFT || !SameSurface(goal, m_goal)))
        m_route.clear();
    if (m_route.empty())
    {
        const Result planned = PlanRoute(player, goal, center, radius, clearance, m_route);
        if (planned != WALKING)
            return planned == NO_ROUTE && direct == UNKNOWN ? NO_MESH : planned;
        m_goal = goal;
        m_waitAt = now;
    }

    for (unsigned i=0; i<m_route.size(); ++i)
    {
        const NavPlace& point = m_route[i];
        if (DistanceXZ(player, point) > MAX_WAYPOINT_DISTANCE ||
            CheckApproach(player, point, clearance) != CLEAR)
            continue;
        if (g_pCGInterface->GetMovementController()->TryMoveToHuntWaypoint(point))
        {
            m_waypoint = i;
            m_bestDistance = DistanceXZ(player, point);
            m_progressAt = now;
            m_sent = true;
            return WALKING;
        }
        break;
    }
    if (now - m_waitAt >= PROGRESS_TIMEOUT)
        return NO_ROUTE;
    return WALKING;
}

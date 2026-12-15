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
    const DWORD ATTACK_PROGRESS_TIMEOUT = 4500;
    const float SIDESTEP_DISTANCE = 40.0f;
    const DWORD PATROL_WAIT = 1500;
    const float PATROL_RADIUS_SHARE = 0.65f;
    const float MIN_PATROL_LEG = 16.0f;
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

    bool InsideLeg(const HuntPolygon& area,const NavPlace& a,const NavPlace& b)
    {
        return !area.count || (area.region==a.wRegionID && area.region==b.wRegionID &&
               area.Allows(a.x,a.z,b.x,b.z));
    }

    CHuntNavigation::Result PlanRoute(const NavPlace& start, const NavPlace& target,
                                      const NavPlace& center, float radius, float clearance,
                                      const HuntPolygon& area, std::vector<NavPlace>& route)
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
            const Passage approach = node.parent >= 0 && InsideLeg(area,node.place,target) ?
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
                if (area.count ? !InsideLeg(area,node.place,destination) : DistanceXZ(destination, center)>radius)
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
      m_waypoint(0), m_replans(0), m_attackAt(0), m_attackHealth(0),
      m_sidestep(0), m_attackPending(false), m_sent(false), m_patrolling(false),
      m_patrolStarted(0), m_patrolLastProbe(0), m_patrolStep(0), m_nextSkip(0)
{
    ZeroMemory(m_skipped, sizeof(m_skipped));
    m_polygon.Clear();
    m_nextFailed=0;
    m_patrolState=WAIT_SCAN;
    ZeroMemory(m_failed,sizeof(m_failed));
    ZeroMemory(m_visits,sizeof(m_visits));
    ZeroMemory(&m_goal, sizeof(m_goal));
}

// Remember a short approach corridor, never a permanent obstacle or a mesh pointer.
int CHuntNavigation::DirectionIndex(const NavPlace& from,const NavPlace& to,DWORD now) const
{
    const float length=DistanceXZ(from,to);
    if (length<=ARRIVAL_DISTANCE || from.wRegionID!=to.wRegionID) return -1;
    for (unsigned i=0;i<_countof(m_failed);++i)
    {
        const FailedDirection& f=m_failed[i];
        const float x=from.x-f.x,z=from.z-f.z;
        if (f.failures && f.region==from.wRegionID && now-f.at<10000 &&
            x*x+z*z<=GRID_STEP*GRID_STEP &&
            (to.x-from.x)*f.dx+(to.z-from.z)*f.dz>=0.90f*length)
            return i;
    }
    return -1;
}

bool CHuntNavigation::IsDiscouraged(const NavPlace& from,const NavPlace& to,DWORD now) const
{
    const int i=DirectionIndex(from,to,now);
    return i>=0 && m_failed[i].failures>=2;
}

void CHuntNavigation::RecordStall(const NavPlace& from,const NavPlace& to,DWORD now)
{
    const float length=DistanceXZ(from,to);
    if (length<=ARRIVAL_DISTANCE || from.wRegionID!=to.wRegionID) return;
    int i=DirectionIndex(from,to,now);
    if (i<0)
    {
        i=m_nextFailed;
        m_nextFailed=(m_nextFailed+1)%_countof(m_failed);
        m_failed[i].failures=0;
    }
    FailedDirection& f=m_failed[i];
    f.region=from.wRegionID;
    f.x=from.x; f.z=from.z;
    f.dx=(to.x-from.x)/length; f.dz=(to.z-from.z)/length;
    f.at=now;
    ++f.failures;
}

void CHuntNavigation::ClearStall(const NavPlace& from,const NavPlace& to,DWORD now)
{
    const int i=DirectionIndex(from,to,now);
    if (i>=0) m_failed[i].failures=0;
}

bool CHuntNavigation::OwnsWaypoint() const
{
    if (!m_sent || !g_pCGInterface)
        return false;
    const CNavigationDeadreckon* movement = g_pCGInterface->GetMovementController();
    return !movement->m_bPendingMove && !movement->m_bResendPending && !movement->m_dwTargetGID &&
        movement->m_place.wRegionID == m_destination.wRegionID &&
        movement->m_place.x == m_destination.x && movement->m_place.y == m_destination.y &&
        movement->m_place.z == m_destination.z;
}

bool CHuntNavigation::SendWaypoint(const NavPlace& player, const NavPlace& destination, DWORD now)
{
    if (!InsideLeg(m_polygon,player,destination) ||
        !m_polygon.Allows(player.x,player.z,int(destination.x),int(destination.z)) ||
        !g_pCGInterface->GetMovementController()->TryMoveToHuntWaypoint(destination))
        return false;
    m_legStart=player;
    m_destination = destination;
    m_bestDistance = DistanceXZ(player, destination);
    m_progressAt = now;
    m_sent = true;
    return true;
}

bool CHuntNavigation::HasWaypointProgress(const NavPlace& player, DWORD now)
{
    const float distance = DistanceXZ(player, m_destination);
    if (distance < m_bestDistance - MIN_PROGRESS)
    {
        ClearStall(m_legStart,m_destination,now);
        m_bestDistance = distance;
        m_progressAt = now;
    }
    return now - m_progressAt < PROGRESS_TIMEOUT;
}

void CHuntNavigation::Cancel()
{
    if (OwnsWaypoint() && g_pLocalPlayer && g_pLocalPlayer->m_dwGID == m_owner &&
        g_pLocalMovementOwner == g_pLocalPlayer &&
        g_pLocalPlayer->m_wRegionId == m_destination.wRegionID)
        g_pCGInterface->RequestStopMovement();
    m_sent = false;
    m_patrolling = false;
    m_route.clear();
    m_target = 0;
    m_replans = 0;
    m_attackPending = false;
    m_sidestep = 0;
}

void CHuntNavigation::Reset()
{
    Cancel();
    m_waitAt = GetTickCount() - 750;
    ZeroMemory(m_skipped, sizeof(m_skipped));
    m_nextSkip = 0;
    m_patrolStep = m_nextFailed = 0;
    m_patrolState=WAIT_SCAN;
    ZeroMemory(m_failed,sizeof(m_failed));
    ZeroMemory(m_visits,sizeof(m_visits));
}

void CHuntNavigation::CancelPatrol()
{
    if (m_patrolling)
        Cancel();
}

void CHuntNavigation::CancelPursuit()
{
    if (m_target)
        Cancel();
}

void CHuntNavigation::Pause()
{
    m_progressAt = GetTickCount();
    if (m_attackPending) m_attackAt=m_progressAt;
    if (!m_route.empty() && !m_sent)
        m_waitAt = m_progressAt;
}

void CHuntNavigation::Skip(DWORD target, Result reason)
{
    Cancel();
    SSkippedTarget& entry = m_skipped[m_nextSkip];
    entry.id = target;
    entry.at = GetTickCount();
    entry.duration = reason == NO_MESH || reason == TARGET_NOT_SELECTED ? 3000 : 10000;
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

bool CHuntNavigation::HasDirectApproach(const CICMonster& target) const
{
    const SCharacterRecord* record = g_pLocalPlayer->m_pCharRecord;
    const float clearance = record ? (float)record->dwBCRadius : 0.0f;
    const NavPlace player=g_pLocalPlayer->GetCurrentPlace(),goal=target.GetCurrentPlace();
    return InsideLeg(m_polygon,player,goal) && CheckApproach(player,goal,clearance)==CLEAR;
}

bool CHuntNavigation::Patrol(const NavPlace& center, float radius, bool compact)
{
    const DWORD now = GetTickCount();
    NavPlace player = g_pLocalPlayer->GetCurrentPlace();
    const SCharacterRecord* record = g_pLocalPlayer->m_pCharRecord;
    const float clearance = record ? (float)record->dwBCRadius : 0.0f;
    const float diagonal = 0.70710678f;
    // Break ties in sweep order. Keep following a selected point across short steps.
    const float directions[][2] = { {1,0}, {diagonal,diagonal}, {0,1}, {-diagonal,diagonal},
                                   {-1,0}, {-diagonal,-diagonal}, {0,-1}, {diagonal,-diagonal}, {0,0} };
    const unsigned pointCount = m_polygon.count ? m_polygon.count : _countof(directions);

    if (!m_patrolling)
    {
        m_patrolState=WAIT_SCAN;
        Cancel();
        m_owner = g_pLocalPlayer->m_dwGID;
        m_patrolling = true;
        m_patrolStarted = m_patrolLastProbe = now;
    }
    if (m_sent)
    {
        if (!OwnsWaypoint())
        {
            m_sent = false;
            m_patrolStarted = now;
            m_patrolState=OTHER_MOVE;
            return false;
        }
        if (DistanceXZ(player, m_destination) <= ARRIVAL_DISTANCE && SameSurface(player, m_destination))
        {
            m_sent = false;
            ClearStall(m_legStart,m_destination,now);
            m_patrolState=WAIT_SCAN;
        }
        else if (HasWaypointProgress(player, now))
            return true;
        else
        {
            RecordStall(player,m_destination,now);
            ++m_visits[m_patrolStep];
            m_patrolState=STALLED;
            const unsigned nextPoint = (m_patrolStep + 1) % pointCount;
            Cancel();
            m_patrolStep = nextPoint;
            return false;
        }
    }

    if (g_pLocalPlayer->m_movement.bMoving || g_pLocalPlayer->m_movement.bAdvancing ||
        player.wRegionID != center.wRegionID)
    {
        m_patrolState=OTHER_MOVE;
        return false;
    }
    if (now - m_patrolStarted < PATROL_WAIT || now - m_patrolLastProbe < PATROL_WAIT)
        return false;

    m_patrolLastProbe = now;
    if (!player.dw00 && (!g_pRegionManager || !g_pRegionManager->ResolveCell(&player, NULL) ||
                         player.wRegionID != center.wRegionID))
    {
        m_patrolState=MISSING_CELL;
        return false;
    }

    m_patrolState=NO_STEP;
    const float sweep = radius * (compact ? 0.35f : PATROL_RADIUS_SHARE);
    bool tried[HuntPolygon::MAX_CORNERS]={false};
    const unsigned start=m_patrolStep;
    NavPlace fallback;
    unsigned deferred=pointCount;
    for (unsigned i=0; i<pointCount; ++i)
    {
        unsigned best=pointCount;
        for (unsigned j=0;j<pointCount;++j)
        {
            const unsigned k=(start+j)%pointCount;
            if (!tried[k] && (best==pointCount || m_visits[k]<m_visits[best])) best=k;
        }
        m_patrolStep=best;
        tried[best]=true;
        NavPlace goal = center;
        if (m_polygon.count)
        {
            // Keep the patrol point inside reach even near a concavity.
            const HuntPolygon::Point& corner=m_polygon.points[m_patrolStep];
            const float share=compact ? 0.35f : PATROL_RADIUS_SHARE;
            goal.x=center.x+(corner.x-center.x)*share;
            goal.z=center.z+(corner.z-center.z)*share;
            // A concavity can hide the interpolated point from the player.
            if (!InsideLeg(m_polygon,player,goal))
            {
                goal.x=player.x+(corner.x-player.x)*share;
                goal.z=player.z+(corner.z-player.z)*share;
            }
        }
        else
        {
            goal.x += directions[m_patrolStep][0] * sweep;
            goal.z += directions[m_patrolStep][1] * sweep;
        }
        const float distance = DistanceXZ(player, goal);
        if (distance<=ARRIVAL_DISTANCE)
        {
            ++m_visits[best];
            continue;
        }
        const float firstLeg = distance < MAX_WAYPOINT_DISTANCE ? distance : MAX_WAYPOINT_DISTANCE;
        // Validate the next command, even when the far end of this direction is blocked.
        for (float length=firstLeg; length>ARRIVAL_DISTANCE; length*=0.5f)
        {
            const float scale = length / distance;
            NavPlace waypoint = player;
            // The position movement encoder truncates these coordinates to integers.
            waypoint.x = (float)(int)(player.x + (goal.x - player.x)*scale);
            waypoint.z = (float)(int)(player.z + (goal.z - player.z)*scale);
            NavPlace resolved;
            if (DistanceXZ(player, waypoint) > ARRIVAL_DISTANCE &&
                (m_polygon.count ? InsideLeg(m_polygon,player,waypoint) : DistanceXZ(waypoint,center)<=radius) &&
                ResolveSegment(player, waypoint, clearance, resolved) == CLEAR)
            {
                if (IsDiscouraged(player,resolved,now))
                {
                    if (deferred==pointCount) { fallback=resolved; deferred=best; }
                    break;
                }
                if (SendWaypoint(player, resolved, now))
                {
                    m_patrolState=PATROL_MOVING;
                    return true;
                }
            }
            if (length <= MIN_PATROL_LEG)
                break;
        }
    }
    if (deferred<pointCount && SendWaypoint(player,fallback,now))
    {
        m_patrolStep=deferred;
        m_patrolState=PATROL_MOVING;
        return true;
    }
    m_patrolStep=(start+1)%pointCount;
    return false;
}

// Manual travel is outside combat. Only verified, same-region segments may be sent.
CHuntNavigation::Result CHuntNavigation::WalkTo(const NavPlace& goal)
{
    const DWORD now=GetTickCount();
    NavPlace player=g_pLocalPlayer->GetCurrentPlace();
    if (player.wRegionID!=goal.wRegionID || !goal.dw00) return NO_MESH;
    if (!player.dw00 && (!g_pRegionManager || !g_pRegionManager->ResolveCell(&player,NULL) ||
        player.wRegionID!=goal.wRegionID)) return NO_MESH;
    if (m_sent && !OwnsWaypoint()) return INTERRUPTED;
    if (DistanceXZ(player,goal)<=ARRIVAL_DISTANCE && SameSurface(player,goal)) return ARRIVED;
    if (m_sent)
    {
        if (DistanceXZ(player,m_destination)<=ARRIVAL_DISTANCE && SameSurface(player,m_destination))
            m_sent=false;
        else if (HasWaypointProgress(player,now)) return WALKING;
        else
        {
            RecordStall(player,m_destination,now);
            const unsigned retries=m_replans+1;
            Cancel();
            if (retries>MAX_REPLANS) return NO_ROUTE;
            m_replans=retries;
            return WALKING;
        }
    }
    else if (g_pLocalPlayer->m_movement.bMoving || g_pLocalPlayer->m_movement.bAdvancing)
        return INTERRUPTED;

    m_owner=g_pLocalPlayer->m_dwGID;
    const SCharacterRecord* record=g_pLocalPlayer->m_pCharRecord;
    const float width=record ? (float)record->dwBCRadius : 0.0f;
    const float distance=DistanceXZ(player,goal);
    if (distance<=ARRIVAL_DISTANCE) return NO_ROUTE;
    const float scale=distance>MAX_WAYPOINT_DISTANCE ? MAX_WAYPOINT_DISTANCE/distance : 1.0f;
    NavPlace step=player, resolved;
    step.x=(float)(int)(player.x+(goal.x-player.x)*scale);
    step.z=(float)(int)(player.z+(goal.z-player.z)*scale);
    if (!IsDiscouraged(player,step,now) && ResolveSegment(player,step,width,resolved)==CLEAR &&
        (scale<1.0f || SameSurface(resolved,goal)))
        return SendWaypoint(player,resolved,now) ? WALKING : INTERRUPTED;

    m_route.clear();
    const Result plan=PlanRoute(player,goal,player,2800.0f,width,m_polygon,m_route);
    if (plan!=WALKING) return plan;
    for (unsigned i=0;i<m_route.size();++i)
    {
        const NavPlace& p=m_route[i];
        if (p.wRegionID!=player.wRegionID || p.x<0 || p.z<0 || p.x>=1920 || p.z>=1920 ||
            DistanceXZ(player,p)>MAX_WAYPOINT_DISTANCE || IsDiscouraged(player,p,now) ||
            CheckApproach(player,p,width)!=CLEAR) continue;
        return SendWaypoint(player,p,now) ? WALKING : INTERRUPTED;
    }
    return NO_ROUTE;
}

void CHuntNavigation::NoteAttack(const CICMonster& target)
{
    if (m_attackPending)
        return;
    m_attackOrigin = g_pLocalPlayer->GetCurrentPlace();
    m_attackHealth = target.m_dwHealth;
    m_attackAt = GetTickCount();
    m_attackPending = true;
}

CHuntNavigation::Result CHuntNavigation::TrySidestep(const NavPlace& player, const NavPlace& goal,
                                                     const NavPlace& center, float radius,
                                                     float clearance, DWORD now)
{
    const float distance = DistanceXZ(player, goal);
    if (distance <= ARRIVAL_DISTANCE)
        return InsideLeg(m_polygon,player,goal) ? ATTACK : NO_ROUTE;
    const float forwardX = (goal.x - player.x) / distance;
    const float forwardZ = (goal.z - player.z) / distance;
    const float width = clearance + SIDESTEP_DISTANCE;
    // Try both sides, then peel away diagonally and finally back out.
    const float directions[][2] = { {1,0}, {-1,0}, {1,-1}, {-1,-1}, {0,-1}, {2,0}, {-2,0} };
    while (m_sidestep < _countof(directions))
    {
        const float side = directions[m_sidestep][0] * width;
        const float back = directions[m_sidestep][1] * width;
        NavPlace waypoint = player;
        waypoint.x = (float)(int)(player.x - forwardZ * side + forwardX * back);
        waypoint.z = (float)(int)(player.z + forwardX * side + forwardZ * back);
        NavPlace resolved;
        if (m_polygon.count ? InsideLeg(m_polygon,player,waypoint) : DistanceXZ(waypoint,center)<=radius)
        {
            Passage passage = ResolveSegment(player, waypoint, clearance, resolved);
            if (passage == BLOCKED && clearance > 0.0f)
            {
                // The full-width probe can hit the obstacle already touching the
                // player. Keep the native center trace and require room at the exit.
                NavPlace exit;
                const float leg = DistanceXZ(player, waypoint);
                if (leg > ARRIVAL_DISTANCE &&
                    ResolveSegment(player, waypoint, 0.0f, resolved) == CLEAR)
                {
                    exit = resolved;
                    const float sideX = (waypoint.z - player.z) * clearance / leg;
                    const float sideZ = (player.x - waypoint.x) * clearance / leg;
                    exit.x += sideX;
                    exit.z += sideZ;
                    if (ResolveStep(resolved, exit, NULL) == CLEAR && SameSurface(resolved, exit))
                    {
                        exit = resolved;
                        exit.x -= sideX;
                        exit.z -= sideZ;
                        if (ResolveStep(resolved, exit, NULL) == CLEAR && SameSurface(resolved, exit))
                            passage = CLEAR;
                    }
                }
            }
            if (passage == CLEAR)
            {
                if (SendWaypoint(player, resolved, now))
                {
                    ++m_sidestep;
                    return WALKING;
                }
                if (now - m_attackAt < ATTACK_PROGRESS_TIMEOUT + 1000)
                    return WALKING;
            }
        }
        ++m_sidestep;
    }
    return NO_ROUTE;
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
        m_waitAt = now - 750;
    }
    if (m_sent && !OwnsWaypoint())
    {
        // A different movement request replaced ours. Give it time to run.
        m_sent = false;
        m_route.clear();
        m_waitAt = now;
        m_attackPending = false;
        return WALKING;
    }
    if (m_route.empty() && now - m_waitAt < 750)
        return WALKING;

    if (m_sent)
    {
        const bool sidestep = m_route.empty();
        if (DistanceXZ(player, m_destination) <= ARRIVAL_DISTANCE && SameSurface(player, m_destination))
        {
            m_sent = false;
            ClearStall(m_legStart,m_destination,now);
            if (sidestep)
                m_attackPending = false;
            else
                m_route.resize(m_waypoint);
            m_waitAt = now - 750;
        }
        else
        {
            if (HasWaypointProgress(player, now))
                return WALKING;
            RecordStall(player,m_destination,now);
            if (sidestep)
            {
                m_sent = false;
                return TrySidestep(player, goal, center, radius, clearance, now);
            }
            const unsigned replans = m_replans + 1;
            Cancel();
            m_target = target.m_dwGID;
            m_replans = replans;
            if (m_replans > MAX_REPLANS)
                return NO_ROUTE;
            if (IsDiscouraged(player,m_destination,now))
            {
                m_attackAt=now-ATTACK_PROGRESS_TIMEOUT;
                const Result escape=TrySidestep(player,goal,center,radius,clearance,now);
                if (escape==WALKING) return escape;
            }
        }
    }

    const Passage direct = InsideLeg(m_polygon,player,goal) ? CheckApproach(player, goal, clearance) : BLOCKED;
    if (direct == CLEAR)
    {
        m_route.clear();
        m_replans = 0;
        if (m_attackPending)
        {
            const float progress = (player.x - m_attackOrigin.x)*(goal.x - player.x) +
                                   (player.z - m_attackOrigin.z)*(goal.z - player.z);
            if (target.m_dwHealth < m_attackHealth ||
                progress > MIN_PROGRESS * DistanceXZ(player, goal))
            {
                m_attackPending = false;
                ClearStall(m_attackOrigin,goal,now);
                if (target.m_dwHealth < m_attackHealth)
                    m_sidestep = 0;
            }
            else if (now - m_attackAt >= ATTACK_PROGRESS_TIMEOUT)
            {
                if (!m_sidestep && DistanceXZ(player,m_attackOrigin)<MIN_PROGRESS &&
                    (g_pLocalPlayer->m_movement.bMoving || g_pLocalPlayer->m_movement.bAdvancing))
                    RecordStall(player,goal,now);
                return TrySidestep(player, goal, center, radius, clearance, now);
            }
        }
        return ATTACK;
    }
    if (direct == UNKNOWN && (!player.dw00 || !goal.dw00 || !g_pRegionManager))
        return NO_MESH;

    if (!m_route.empty() && (DistanceXZ(goal, m_goal) > TARGET_DRIFT || !SameSurface(goal, m_goal)))
        m_route.clear();
    if (m_route.empty())
    {
        if (direct == BLOCKED && m_attackPending && now - m_attackAt >= ATTACK_PROGRESS_TIMEOUT)
        {
            const Result escape = TrySidestep(player, goal, center, radius, clearance, now);
            if (escape != NO_ROUTE)
                return escape;
        }
        m_attackPending = false;
        const Result planned = PlanRoute(player, goal, center, radius, clearance, m_polygon, m_route);
        if (planned != WALKING)
        {
            if (direct == UNKNOWN)
                return planned == NO_ROUTE ? NO_MESH : planned;
            if (!m_sidestep)
                m_attackAt = now - ATTACK_PROGRESS_TIMEOUT;
            const Result escape = TrySidestep(player, goal, center, radius, clearance, now);
            return escape == NO_ROUTE ? planned : escape;
        }
        m_goal = goal;
        m_waitAt = now;
    }

    for (unsigned i=0; i<m_route.size(); ++i)
    {
        const NavPlace& point = m_route[i];
        if (DistanceXZ(player, point) > MAX_WAYPOINT_DISTANCE ||
            !InsideLeg(m_polygon,player,point) || CheckApproach(player, point, clearance) != CLEAR)
            continue;
        if (SendWaypoint(player, point, now))
        {
            m_waypoint = i;
            return WALKING;
        }
        break;
    }
    if (now - m_waitAt >= PROGRESS_TIMEOUT)
        return NO_ROUTE;
    return WALKING;
}

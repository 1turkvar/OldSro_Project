#include "CVisibleChecker.h"
#include <string.h>
#include "CGlobalObj.h"
#include "EngineCommon/MemPoolManager.h"
#include "CFrustum.h"                    // g_matrixPool64_1112F10 (the 64-byte matrix pool)
#include "CRStateMgr.h"   // g_RStateMgr (0x01112428): the render-state cache and the D3D9 device

// ---- shared engine globals / helpers (addresses in comments) -------------------------------------

namespace {
    const DWORD POINT_VERTEX_FVF = D3DFVF_XYZ | D3DFVF_DIFFUSE;   // 0x42 = 66
    enum { SUN_POINTS = 5, BATCH_POINTS = 128, PARTICLE_POINTS = 128, MAX_QUERY_AGE = 8 };
    DWORD s_nextTicket = 0; // Never restart the sequence on Reset.

    struct SPointQuery
    {
        IDirect3DQuery9* query;
        DWORD frame;
        DWORD ticket;
        BOOL visible;

        void Drop()
        {
            if (query)
                query->Release();
            query = NULL;
            ticket = 0;
        }

        bool Ensure()
        {
            if (!query && FAILED(g_RStateMgr.m_pDevice->CreateQuery(D3DQUERYTYPE_OCCLUSION, &query)))
                query = NULL;
            return query != NULL;
        }

        bool Expired() const
        {
            return g_GlobalObj.GetOption188() - frame > MAX_QUERY_AGE;
        }

        bool Poll()
        {
            if (!ticket)
                return false;
            if (!Expired())
            {
                DWORD pixels = 0;
                HRESULT hr = query->GetData(&pixels, sizeof(pixels), 0);
                if (hr == S_FALSE)
                    return false;
                if (hr == S_OK)
                {
                    visible = pixels != 0;
                    ticket = 0;
                    return true;
                }
            }
            Drop();
            return false;
        }
    };
}

struct SVisibilityPool
{
    SPointQuery points[SUN_POINTS + BATCH_POINTS];
    SPointQuery particles[PARTICLE_POINTS];
    unsigned sunIndex;
    unsigned particleOffset;
    unsigned remaining;
    DWORD savedDepthWrite;
    DWORD savedColorWrite;
};

// ---- ctor / dtor ---------------------------------------------------------------------------------
CVisibleChecker::CVisibleChecker()
{
    m_pQueries = NULL;
    m_vertex.color = 0xFFFFFFFF;
    m_pWorldMatrix = static_cast<D3DXMATRIX*>(g_matrixPool64_1112F10.Alloc());
    if (m_pWorldMatrix)
        D3DXMatrixIdentity(m_pWorldMatrix);   // quirk 5: stays identity for the object's whole lifetime
}

CVisibleChecker::~CVisibleChecker()
{
    Release();
}

// ---- resource management -------------------------------------------------------------------------
void CVisibleChecker::ReleaseQuery()
{
    if (!m_pQueries)
        return;
    for (unsigned i = 0; i < SUN_POINTS + BATCH_POINTS; ++i)
        m_pQueries->points[i].Drop();
    for (unsigned i = 0; i < PARTICLE_POINTS; ++i)
        m_pQueries->particles[i].Drop();
    MemCacheFree(m_pQueries);
    m_pQueries = NULL;
}

void CVisibleChecker::Release()
{
    ReleaseQuery();
    if (m_pWorldMatrix)
    {
        g_matrixPool64_1112F10.Free(m_pWorldMatrix);   // 0xBC0970
        m_pWorldMatrix = 0;
    }
}

bool CVisibleChecker::CreateQuery()
{
    ReleaseQuery();
    if (!g_RStateMgr.m_pDevice || !m_pWorldMatrix)
        return false;
    m_pQueries = static_cast<SVisibilityPool*>(MemCacheAlloc(sizeof(SVisibilityPool)));
    if (!m_pQueries)
        return false;
    memset(m_pQueries, 0, sizeof(SVisibilityPool));
    if (m_pQueries->points[0].Ensure())
        return true;
    ReleaseQuery();
    return false;
}

// ---- shared draw pass ----------------------------------------------------------------------------
void CVisibleChecker::BeginVisibilityPass()
{
    g_RStateMgr.m_pTransformCache->matWorld = *m_pWorldMatrix;   // the transform cache copy (64 bytes)
    g_RStateMgr.m_pDevice->SetTransform(D3DTS_WORLD, m_pWorldMatrix);
    m_pQueries->savedDepthWrite = TRUE;
    m_pQueries->savedColorWrite = 0xF;
    g_RStateMgr.GetRenderState(D3DRS_ZWRITEENABLE, &m_pQueries->savedDepthWrite);
    g_RStateMgr.GetRenderState(D3DRS_COLORWRITEENABLE, &m_pQueries->savedColorWrite);
    g_RStateMgr.SetRenderState(D3DRS_ZENABLE, TRUE);
    g_RStateMgr.SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
    g_RStateMgr.SetRenderState(D3DRS_COLORWRITEENABLE, 0);
    g_RStateMgr.SetFVF(POINT_VERTEX_FVF);
}

void CVisibleChecker::EndVisibilityPass()
{
    g_RStateMgr.SetRenderState(D3DRS_ZWRITEENABLE, m_pQueries->savedDepthWrite);
    g_RStateMgr.SetRenderState(D3DRS_COLORWRITEENABLE, m_pQueries->savedColorWrite);
}

bool CVisibleChecker::IssuePoint(IDirect3DQuery9* query, const D3DXVECTOR3& point)
{
    m_vertex.x = point.x;
    m_vertex.y = point.y;
    m_vertex.z = point.z;
    if (FAILED(query->Issue(D3DISSUE_BEGIN)))
        return false;
    HRESULT draw = g_RStateMgr.DrawPrimitiveUP(D3DPT_POINTLIST, 1, &m_vertex, sizeof(SVisibleVertex));
    HRESULT end = query->Issue(D3DISSUE_END);
    return SUCCEEDED(draw) && SUCCEEDED(end);
}

bool CVisibleChecker::TestPoint(const D3DXVECTOR3& point, unsigned index)
{
    if (index >= SUN_POINTS + BATCH_POINTS)
        return false;
    SPointQuery& slot = m_pQueries->points[index];
    if (slot.Expired())
        slot.visible = FALSE;
    slot.Poll();
    if (!slot.ticket && slot.Ensure())
    {
        if (IssuePoint(slot.query, point))
        {
            slot.frame = g_GlobalObj.GetOption188();
            slot.ticket = 1;
        }
        else
            slot.Drop();
    }
    return slot.visible != FALSE;
}

unsigned CVisibleChecker::BeginParticlePass(unsigned count)
{
    if (!m_pQueries)
        return 0;
    BeginVisibilityPass();
    m_pQueries->remaining = PARTICLE_POINTS;
    unsigned start = count > PARTICLE_POINTS ? m_pQueries->particleOffset % count : 0;
    m_pQueries->particleOffset = count > PARTICLE_POINTS ? start + PARTICLE_POINTS : 0;
    return start;
}

void CVisibleChecker::EndParticlePass()
{
    if (m_pQueries)
        EndVisibilityPass();
}

bool CVisibleChecker::ReadParticle(DWORD& ticket, BOOL& visible)
{
    if (!ticket || !m_pQueries)
    {
        ticket = 0;
        return false;
    }
    SPointQuery& slot = m_pQueries->particles[ticket % PARTICLE_POINTS];
    if (slot.ticket == ticket)
    {
        if (slot.Poll())
        {
            ticket = 0;
            visible = slot.visible;
            return true;
        }
        if (slot.ticket)
            return false;
    }
    ticket = 0;
    return false;
}

void CVisibleChecker::SubmitParticle(DWORD& ticket, const D3DXVECTOR3& point)
{
    if (!m_pQueries || ticket || !m_pQueries->remaining)
        return;
    for (unsigned i = 0; i < PARTICLE_POINTS; ++i)
    {
        if (++s_nextTicket == 0)
            ++s_nextTicket;
        SPointQuery& slot = m_pQueries->particles[s_nextTicket % PARTICLE_POINTS];
        if (slot.ticket)
        {
            if (!slot.Expired())
                continue;
            slot.Drop();
        }
        if (!slot.Ensure())
            return;
        if (!IssuePoint(slot.query, point))
        {
            slot.Drop();
            return;
        }
        slot.frame = g_GlobalObj.GetOption188();
        slot.ticket = ticket = s_nextTicket;
        --m_pQueries->remaining;
        return;
    }
    m_pQueries->remaining = 0;
}

// ---- test entry points
bool CVisibleChecker::IsPointVisible(const D3DXVECTOR3* pPos)
{
    if (!m_pQueries || !pPos)
        return false;
    // DrawSunFlare submits its centre and four offsets in fixed order.
    unsigned index = m_pQueries->sunIndex;
    m_pQueries->sunIndex = (index + 1) % SUN_POINTS;
    BeginVisibilityPass();
    bool bVisible = TestPoint(*pPos, index);
    EndVisibilityPass();
    return bVisible;
}

void CVisibleChecker::CheckVectorVisibility(LVector<D3DXVECTOR3>::Type* pVector)
{
    if (!m_pQueries || !pVector || pVector->empty())
        return;
    unsigned index = SUN_POINTS;
    BeginVisibilityPass();
    for (LVector<D3DXVECTOR3>::Type::iterator it = pVector->begin(); it != pVector->end(); ++it)
    {
        D3DXVECTOR3 point = *it;
        bool bVisible = TestPoint(point, index++);
        it->x = bVisible ? 1.0f : 0.0f;
    }
    EndVisibilityPass();
}

void CVisibleChecker::CheckListVisibility(LList<D3DXVECTOR3>::Type* pList)
{
    if (!m_pQueries || !pList || pList->empty())
        return;
    unsigned index = SUN_POINTS;
    BeginVisibilityPass();
    for (LList<D3DXVECTOR3>::Type::iterator it = pList->begin(); it != pList->end(); ++it)
    {
        D3DXVECTOR3 point = *it;
        bool bVisible = TestPoint(point, index++);
        it->x = bVisible ? 1.0f : 0.0f;
    }
    EndVisibilityPass();
}

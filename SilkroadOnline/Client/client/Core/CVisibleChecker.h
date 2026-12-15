#pragma once

#include <windows.h>
#include <stddef.h>
#include <d3d9.h>                 // IDirect3DDevice9, IDirect3DQuery9
#include <d3dx9math.h>            // D3DXMATRIX, D3DXVECTOR3
#include "IVisibleChecker.h"

// The point vertex drawn for the occlusion query: position + diffuse colour (FVF D3DFVF_XYZ|DIFFUSE).
struct SVisibleVertex
{
    float x;       // +0x00
    float y;       // +0x04
    float z;       // +0x08
    DWORD color;   // +0x0C  always 0xFFFFFFFF (colour write is disabled during the test)
};

C_ASSERT(sizeof(SVisibleVertex) == 16);

struct SVisibilityPool;

// CVisibleChecker (RTTI .?AVCVisibleChecker@@, vtable 0xE0E6DC). A Direct3D9 occlusion-query point
// visibility tester: it draws a 1-pixel D3DPT_POINTLIST with depth test on and colour write off,
// wrapped in an occlusion query, and reports whether any pixel passed. Owned by value inside
// CObjRenderer at +0x88. sizeof 0x1C.
class CVisibleChecker : public IVisibleChecker
{
public:
    // 0xC808F0: m_pQueries=0, vertex colour 0xFFFFFFFF, allocate the (identity) world matrix from the
    // transform pool.
    CVisibleChecker();
    // 0xC809B0 / slot 0 (0xC80A10): Release() then let the base reset the vptr.
    virtual ~CVisibleChecker();

    // slot 1 (0xC80A30).
    virtual bool IsPointVisible(const D3DXVECTOR3* pPos);
    // slot 2 (0xC80D20).
    virtual void CheckListVisibility(LList<D3DXVECTOR3>::Type* pList);
    // slot 3 (0xC80B70).
    virtual void CheckVectorVisibility(LVector<D3DXVECTOR3>::Type* pVector);

    // Particle tickets survive only until their result is consumed or the runtime restarts.
    bool ReadParticle(DWORD& ticket, BOOL& visible);
    void SubmitParticle(DWORD& ticket, const D3DXVECTOR3& point);
    unsigned BeginParticlePass(unsigned count);
    void EndParticlePass();

    // Allocate the pool and verify device query support.
    bool CreateQuery();
    // 0xC806D0: release the occlusion query.
    void ReleaseQuery();
    // 0xC80980: release the query and free the world matrix.
    void Release();

private:
    // Shared draw pass used by the three test entry points.
    void BeginVisibilityPass();
    void EndVisibilityPass();
    bool IssuePoint(IDirect3DQuery9* query, const D3DXVECTOR3& point);
    bool TestPoint(const D3DXVECTOR3& point, unsigned index);

public:
    SVisibilityPool* m_pQueries;      // +0x04  owned, released on device loss
    SVisibleVertex   m_vertex;        // +0x08  the point drawn (16 bytes)
    D3DXMATRIX*      m_pWorldMatrix;  // +0x18  identity world matrix (transform-pool block, 64 bytes)
};

C_ASSERT(sizeof(CVisibleChecker) == 0x1C);
C_ASSERT(offsetof(CVisibleChecker, m_pQueries) == 0x04);
C_ASSERT(offsetof(CVisibleChecker, m_vertex) == 0x08);
C_ASSERT(offsetof(CVisibleChecker, m_pWorldMatrix) == 0x18);

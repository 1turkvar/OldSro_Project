#pragma once
#include "InstanceStream.h"
#include "CRStateMgr.h"
#include "CGlobalObj.h"

namespace ParticleBatch
{
    typedef SInstanceStream::Particle Item;

    inline bool Matrix(D3DXMATRIX& wvp)
    {
        IDirect3DDevice9* d = g_RStateMgr.m_pDevice;
        D3DXMATRIX world;
        if (!g_instanceStream.ParticlesReady() || !d ||
            FAILED(d->GetTransform(D3DTS_WORLD, &world)))
            return false;
        const D3DXMATRIX* vp = g_GlobalObj.GetViewProjection();
        if (vp)
        {
            D3DXMatrixMultiply(&wvp, &world, vp);
            return true;
        }
        D3DXMATRIX view, projection, wv;
        if (FAILED(d->GetTransform(D3DTS_VIEW, &view)) ||
            FAILED(d->GetTransform(D3DTS_PROJECTION, &projection)))
            return false;
        D3DXMatrixMultiply(&wv, &world, &view);
        D3DXMatrixMultiply(&wvp, &wv, &projection);
        return true;
    }

    inline bool Submit(const Item* items, UINT count, const D3DXMATRIX& wvp, bool rain)
    {
        if (!items || !count || (count == 1 && !items[0].effect[0]))
            return false;
        g_RStateMgr.FlushRenderStates();
        if (!g_instanceStream.DrawParticles(g_RStateMgr.m_pDevice, items, count, &wvp._11, rain))
            return false;
        ++g_RStateMgr.m_nDrawCallCount;
        g_RStateMgr.m_nPrimitiveCount += count * (rain ? 1 : 2);
        return true;
    }
}

#include "CBufRender.h"
#include "CRStateMgr.h"      // g_RStateMgr: the D3D9 device

// 0x0110F670: the back buffer description (CGFXMainFrame.cpp); its multisample type is used for the
// depth/stencil surface.
extern D3DSURFACE_DESC g_d3dsdBackBuffer;

// 0x9ED940
CBufRender::CBufRender()
{
    // Install the vftable, then zero the nine data DWORDs. Original write order: +8, +4, +0C, +14,
    // +10, +18, +1C, +20, +24 (all zero).
    m_pSurface      = 0;
    m_pTexture      = 0;
    m_pDepthSurface = 0;
    m_field14       = 0;
    m_field10       = 0;
    m_blRendering   = 0;
    m_blOldRendring = 0;
    m_pSavedTarget  = 0;
    m_pSavedDepth   = 0;
}

// 0x9EDAD0
CBufRender::~CBufRender()
{
    // The vftable is reinstalled by the compiler, then cleanup is delegated to ReleaseResources
    // (original: a tail-jump to 0x9ED970 with ECX preserved).
    ReleaseResources();
}

// 0x9ED970
int CBufRender::ReleaseResources()
{
    if (m_blRendering)
        EndRendering();

    if (m_pTexture)      { m_pTexture->Release();      m_pTexture      = 0; }
    if (m_pDepthSurface) { m_pDepthSurface->Release(); m_pDepthSurface = 0; }
    return 1;
}

// 0x9EDAE0
int CBufRender::Create(UINT cx, UINT cy)
{
    if ((int)g_RStateMgr.m_pDevice->CreateTexture(cx, cy, 1, D3DUSAGE_RENDERTARGET, D3DFMT_X1R5G5B5,
                                                  D3DPOOL_DEFAULT, &m_pTexture, NULL) < 0)
        return 0;

    // Any nonzero result (not only a negative one) counts as a failure here.
    if (g_RStateMgr.m_pDevice->CreateDepthStencilSurface(cx, cy, D3DFMT_D16, g_d3dsdBackBuffer.MultiSampleType,
                                                         1, FALSE, &m_pDepthSurface, NULL) != D3D_OK)
    {
        if (m_pTexture) { m_pTexture->Release(); m_pTexture = 0; }
        return 0;
    }
    return 1;
}

// 0x9EDB60
int CBufRender::BeginRendering(int oldSceneState)
{
    IDirect3DDevice9* pDevice = g_RStateMgr.m_pDevice;
    if (!pDevice || !m_pTexture || !m_pDepthSurface || m_blRendering)
        return 0;

    if (FAILED(m_pTexture->GetSurfaceLevel(0, &m_pSurface)) ||
        FAILED(pDevice->GetRenderTarget(0, &m_pSavedTarget)))
    {
        ReleaseRenderSurfaces();
        return 0;
    }

    const HRESULT hrDepth = pDevice->GetDepthStencilSurface(&m_pSavedDepth);
    if ((FAILED(hrDepth) && hrDepth != D3DERR_NOTFOUND) ||
        (oldSceneState && pDevice->EndScene() != D3D_OK))
    {
        ReleaseRenderSurfaces();
        return 0;
    }
    m_blOldRendring = oldSceneState;

    if (FAILED(pDevice->SetRenderTarget(0, m_pSurface)) ||
        FAILED(pDevice->SetDepthStencilSurface(m_pDepthSurface)) ||
        FAILED(pDevice->BeginScene()))
    {
        RestoreRenderState(pDevice);
        return 0;
    }

    m_blRendering = 1;
    if (FAILED(pDevice->Clear(0, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0xFF000000, 1.0f, 0)))
    {
        EndRendering();
        return 0;
    }
    return 1;
}

// 0x9EDC90
int CBufRender::EndRendering()
{
    if (!m_blRendering)
        return 0;

    IDirect3DDevice9* pDevice = g_RStateMgr.m_pDevice;
    const bool bEnded = pDevice && pDevice->EndScene() == D3D_OK;
    const bool bRestored = RestoreRenderState(pDevice);
    return bEnded && bRestored;
}

void CBufRender::ReleaseRenderSurfaces()
{
    if (m_pSavedTarget) { m_pSavedTarget->Release(); m_pSavedTarget = 0; }
    if (m_pSavedDepth)  { m_pSavedDepth->Release();  m_pSavedDepth = 0; }
    if (m_pSurface)     { m_pSurface->Release();     m_pSurface = 0; }
}

bool CBufRender::RestoreRenderState(IDirect3DDevice9* pDevice)
{
    bool bRestored = false;
    if (pDevice)
    {
        const HRESULT hrTarget = pDevice->SetRenderTarget(0, m_pSavedTarget);
        const HRESULT hrDepth = pDevice->SetDepthStencilSurface(m_pSavedDepth);
        bRestored = SUCCEEDED(hrTarget) && SUCCEEDED(hrDepth);
        if (m_blOldRendring && FAILED(pDevice->BeginScene()))
            bRestored = false;
    }

    ReleaseRenderSurfaces();
    m_blRendering   = 0;
    m_blOldRendring = 0;
    return bRestored;
}

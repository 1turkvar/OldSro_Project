#pragma once

#include <windows.h>
#include <stddef.h>
#include <d3d9.h>     // IDirect3DTexture9, IDirect3DSurface9

// CBufRender (RTTI .?AVCBufRender@@, vftable 0xDE4814, 1 slot). Root, no base. Renders into an
// off-screen texture surface, saving/restoring the device's render target and depth/stencil. sizeof
// 0x28 (CIFQuickPartySlot's constructor allocates it with operator new(0x28)).
class CBufRender
{
public:
    // 0x9ED940: install the vftable and zero the nine data DWORDs.
    CBufRender();

    // 0x9EDAD0 (slot 0 scalar deleting destructor 0x9EDD40): the ordinary destructor reinstalls the
    // vftable and then tail-calls ReleaseResources. The scalar deleting thunk additionally frees this
    // via j__free (0xB42C7C) when its flags bit 0 is set and returns the original this.
    virtual ~CBufRender();

    // 0x9EDAE0: create the cx x cy render-target texture (one level, D3DFMT_X1R5G5B5, default pool)
    // and a matching D16 depth/stencil surface (the back buffer's multisample type, quality 1, no
    // discard). 0 when either fails (the texture is released again when the depth surface fails).
    int Create(UINT cx, UINT cy);

    // 0x9EDB60: begin rendering into the texture, optionally interrupting the current scene.
    // On failure, restore the saved device state and release any temporary references.
    int BeginRendering(int oldSceneState);

    // 0x9EDC90: end the off-screen scene and restore device state even if EndScene fails.
    int EndRendering();

    // 0x9ED970: end any active scene, then release the texture and depth/stencil surface.
    int ReleaseResources();

private:
    void ReleaseRenderSurfaces();
    bool RestoreRenderState(IDirect3DDevice9* pDevice);

public:
    IDirect3DTexture9* m_pTexture;     // +0x04  render source texture (persistent; owner unresolved)
    IDirect3DSurface9* m_pSurface;     // +0x08  acquired level-0 surface of m_pTexture
    IDirect3DSurface9* m_pDepthSurface; // +0x0C  depth/stencil target (persistent; owner unresolved)
    int                m_field10;      // +0x10  zeroed by ctor; meaning unresolved
    int                m_field14;      // +0x14  zeroed by ctor; meaning unresolved
    int                m_blRendering;  // +0x18  4-byte "rendering active" flag (assert spelling m_blRendering)
    int                m_blOldRendring; // +0x1C  4-byte "resume old scene" flag (assert spelling, incl. typo)
    IDirect3DSurface9* m_pSavedTarget; // +0x20  saved device render target 0
    IDirect3DSurface9* m_pSavedDepth;  // +0x24  saved device depth/stencil surface
};

C_ASSERT(offsetof(CBufRender, m_pTexture)      == 0x04);
C_ASSERT(offsetof(CBufRender, m_pSurface)      == 0x08);
C_ASSERT(offsetof(CBufRender, m_pDepthSurface) == 0x0C);
C_ASSERT(offsetof(CBufRender, m_field10)       == 0x10);
C_ASSERT(offsetof(CBufRender, m_field14)       == 0x14);
C_ASSERT(offsetof(CBufRender, m_blRendering)   == 0x18);
C_ASSERT(offsetof(CBufRender, m_blOldRendring) == 0x1C);
C_ASSERT(offsetof(CBufRender, m_pSavedTarget)  == 0x20);
C_ASSERT(offsetof(CBufRender, m_pSavedDepth)   == 0x24);
C_ASSERT(sizeof(CBufRender)                    == 0x28);

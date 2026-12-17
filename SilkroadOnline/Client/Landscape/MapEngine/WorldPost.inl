// Shared by SWorld.cpp and the offscreen D3D9 test. Single client owner: g_World.
#include "WorldPostShaders.h"

namespace
{
    struct SWaterHistory
    {
        bool enhanced;
        DWORD draw, time;
        WORD region;
        float height;
        bool below, valid;
        D3DXMATRIX view, projection;

        bool Reuse(DWORD current, DWORD now, WORD zone, float level, bool submerged,
                   const SGFXCamera& camera) const
        {
            const DWORD age = current - draw;
            return valid && age >= 1 && age <= (enhanced ? 3u : 1u) && now - time <= 40 &&
                   zone == region && level == height && submerged == below &&
                   memcmp(&view, &camera.matView, sizeof(view)) == 0 &&
                   memcmp(&projection, &camera.matProj, sizeof(projection)) == 0;
        }
    };

    template<class Slot>
    UINT ConfigureShadows(IDirect3DDevice9* device, Slot* slots, int count, UINT previous, bool ultra)
    {
        UINT size = ultra ? 256 : 128;
        for (;;)
        {
            bool ready = device != NULL;
            for (int i = 0; i < count; ++i)
            {
                if (previous != size) ReleaseAndClear(slots[i].pTexture);
                if (ready && !slots[i].pTexture)
                    ready = SUCCEEDED(device->CreateTexture(size, size, 1, D3DUSAGE_RENDERTARGET,
                        D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &slots[i].pTexture, NULL));
            }
            if (ready) return size;
            for (int i = 0; i < count; ++i) ReleaseAndClear(slots[i].pTexture);
            if (!device || size == 128) return 128;
            size = 128;
        }
    }

    // Commit both surfaces together. A failed upgrade leaves a working pair usable.
    bool CreateReflectionPair(IDirect3DDevice9* device, UINT size,
                              IDirect3DTexture9*& texture, IDirect3DSurface9*& depth)
    {
        if (!device || !size)
            return false;
        IDirect3DTexture9* color = NULL;
        IDirect3DSurface9* z = NULL;
        if (FAILED(device->CreateTexture(size, size, 1, D3DUSAGE_RENDERTARGET,
            D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &color, NULL)))
            return false;
        if (FAILED(device->CreateDepthStencilSurface(size, size, D3DFMT_D16,
            D3DMULTISAMPLE_NONE, 0, FALSE, &z, NULL)))
        {
            color->Release();
            return false;
        }
        ReleaseAndClear(texture);
        ReleaseAndClear(depth);
        texture = color;
        depth = z;
        return true;
    }

    // A screen-space vertex with one texture coordinate (D3DFVF_XYZRHW | D3DFVF_TEX1): ApplyGlow's quads.
    struct SGlowVertex
    {
        enum { FVF = D3DFVF_XYZRHW | D3DFVF_TEX1 };

        float fX;       // +0x00 pixels
        float fY;       // +0x04
        float fZ;       // +0x08
        float fRhw;     // +0x0C
        float fU;       // +0x10
        float fV;       // +0x14
    };
    C_ASSERT(sizeof(SGlowVertex) == 24);

    void SetGlowVertex(SGlowVertex& vertex, float fX, float fY, float fRhw, float fU, float fV)
    {
        vertex.fX = fX;
        vertex.fY = fY;
        vertex.fZ = 0.0f;
        vertex.fRhw = fRhw;
        vertex.fU = fU;
        vertex.fV = fV;
    }

    struct SWorldPost
    {
        unsigned drawCalls;
        IDirect3DPixelShader9* bright;
        IDirect3DPixelShader9* blur;
        IDirect3DPixelShader9* composite;
        UINT width, height, smallWidth, smallHeight;
        bool fxaa;
        D3DVIEWPORT9 viewport;

        void Release()
        {
            ReleaseAndClear(bright);
            ReleaseAndClear(blur);
            ReleaseAndClear(composite);
        }

        void Init(IDirect3DDevice9* device, bool glow, bool ultra = false)
        {
            Release();
            width = (UINT)g_fBackBufferWidth;
            height = (UINT)g_fBackBufferHeight;
            fxaa = true;
            char path[MAX_PATH];
            DWORD length = GetModuleFileNameA(NULL, path, MAX_PATH);
            if (length && length < MAX_PATH)
            {
                char* slash = strrchr(path, '\\');
                const char suffix[] = "\\Setting\\Graphics.ini";
                if (slash && (slash - path) + sizeof(suffix) <= sizeof(path))
                {
                    memcpy(slash, suffix, sizeof(suffix));
                    fxaa = GetPrivateProfileIntA("Graphics", "FXAA", 1, path) != 0;
                }
            }
            if (ultra) fxaa = true;
            if ((!glow && !fxaa) || g_d3dCaps.PixelShaderVersion < D3DPS_VERSION(3, 0))
                return;
            if (FAILED(device->CreatePixelShader(s_Composite, &composite)) ||
                (glow && (FAILED(device->CreatePixelShader(s_Bright, &bright)) ||
                          FAILED(device->CreatePixelShader(s_Blur, &blur)))))
            {
                Release();
                return;
            }
            // Keep aspect ratio and bound the cost of both blur targets.
            const float maxWidth = ultra ? 1920.f : 640.f;
            const float maxHeight = ultra ? 1080.f : 360.f;
            float scale = ultra ? 0.5f : 0.25f;
            if (width * scale > maxWidth) scale = maxWidth / width;
            if (height * scale > maxHeight) scale = maxHeight / height;
            smallWidth = (UINT)(width * scale + 0.5f);
            smallHeight = (UINT)(height * scale + 0.5f);
            if (!smallWidth) smallWidth = 1;
            if (!smallHeight) smallHeight = 1;
        }

        bool Pass(IDirect3DDevice9* d, IDirect3DSurface9* target, IDirect3DTexture9* src,
                  IDirect3DPixelShader9* shader, UINT w, UINT h, float dx, float dy)
        {
            const float step[4] = { dx, dy, 0, 0 };
            if (FAILED(d->SetTexture(0, NULL)) || FAILED(d->SetRenderTarget(0, target)) ||
                FAILED(d->SetTexture(0, src)) || FAILED(d->SetPixelShader(shader)) ||
                FAILED(d->SetPixelShaderConstantF(0, step, 1)))
                return false;
            SGlowVertex quad[4];
            SetGlowVertex(quad[0], -0.5f, -0.5f, 1, 0, 0);
            SetGlowVertex(quad[1], w - 0.5f, -0.5f, 1, 1, 0);
            SetGlowVertex(quad[2], w - 0.5f, h - 0.5f, 1, 1, 1);
            SetGlowVertex(quad[3], -0.5f, h - 0.5f, 1, 0, 1);
            ++drawCalls;
            return SUCCEEDED(d->DrawPrimitiveUP(D3DPT_TRIANGLEFAN, 2, quad, sizeof(SGlowVertex)));
        }

        bool Bloom(IDirect3DDevice9* d, IDirect3DTexture9* scene,
                   IDirect3DTexture9* a, IDirect3DTexture9* b)
        {
            IDirect3DSurface9* x = NULL;
            IDirect3DSurface9* y = NULL;
            bool ok = a && b && bright && blur &&
                SUCCEEDED(a->GetSurfaceLevel(0, &x)) && SUCCEEDED(b->GetSurfaceLevel(0, &y)) &&
                Pass(d, x, scene, bright, smallWidth, smallHeight, 0.25f / smallWidth, 0.25f / smallHeight) &&
                Pass(d, y, a, blur, smallWidth, smallHeight, 1.0f / smallWidth, 0) &&
                Pass(d, x, b, blur, smallWidth, smallHeight, 0, 1.0f / smallHeight);
            ReleaseAndClear(x);
            ReleaseAndClear(y);
            return ok;
        }

        void Finish(IDirect3DDevice9* d, IDirect3DSurface9* output, IDirect3DTexture9* scene,
                    IDirect3DTexture9* a, IDirect3DTexture9* b, bool glow, BYTE threshold, BYTE alpha)
        {
            // Native calls are isolated from CRStateMgr. Drain pending writes before taking the snapshot.
            g_RStateMgr.FlushRenderStates();
            IDirect3DStateBlock9* saved = NULL;
            IDirect3DSurface9* depth = NULL;
            HRESULT ds = d->GetDepthStencilSurface(&depth);
            bool canBlur = (SUCCEEDED(ds) || ds == D3DERR_NOTFOUND) &&
                           SUCCEEDED(d->SetDepthStencilSurface(NULL));
            d->CreateStateBlock(D3DSBT_ALL, &saved);
            d->SetVertexShader(NULL);
            d->SetFVF(SGlowVertex::FVF);
            d->SetRenderState(D3DRS_ZENABLE, FALSE);
            d->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
            d->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
            d->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
            d->SetRenderState(D3DRS_FOGENABLE, FALSE);
            d->SetRenderState(D3DRS_STENCILENABLE, FALSE);
            d->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);
            d->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
            d->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
            d->SetRenderState(D3DRS_COLORWRITEENABLE, 15);
            d->SetTexture(1, NULL);
            for (DWORD sampler = 0; sampler < 2; ++sampler)
            {
                d->SetSamplerState(sampler, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
                d->SetSamplerState(sampler, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
                d->SetSamplerState(sampler, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
                d->SetSamplerState(sampler, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
                d->SetSamplerState(sampler, D3DSAMP_MIPFILTER, D3DTEXF_NONE);
            }
            float controls[4] = { 0.5f + threshold / 255.0f, 0, fxaa ? 1.0f : 0.0f, 0 };
            d->SetPixelShaderConstantF(1, controls, 1);
            if (glow && canBlur && Bloom(d, scene, a, b))
            {
                // The blurred surface must stop being a target before binding it to s1.
                if (SUCCEEDED(d->SetRenderTarget(0, output)) && SUCCEEDED(d->SetTexture(1, a)))
                    controls[1] = alpha / 510.0f;
            }
            d->SetPixelShaderConstantF(1, controls, 1);
            if (!Pass(d, output, scene, composite, width, height, 1.0f / width, 1.0f / height))
            {
                // Present the unfiltered world if the programmable pass fails.
                d->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                d->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                d->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                d->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                d->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
                d->SetTextureStageState(0, D3DTSS_TEXCOORDINDEX, 0);
                d->SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
                Pass(d, output, scene, NULL, width, height, 0, 0);
            }
            d->SetTexture(0, NULL);
            d->SetTexture(1, NULL);
            d->SetPixelShader(NULL);
            d->SetRenderTarget(0, output);
            if (canBlur)
                d->SetDepthStencilSurface(depth);
            if (!saved || FAILED(saved->Apply()))
            {
                g_RStateMgr.ResetCachedStates();
                g_RStateMgr.m_pVertexShader = NULL;
                g_RStateMgr.SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
                g_RStateMgr.SetRenderState(D3DRS_ZENABLE, TRUE);
            }
            d->SetViewport(&viewport);
            ReleaseAndClear(saved);
            ReleaseAndClear(depth);
        }
    };

    SWorldPost s_post = { 0 };
}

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
        UINT size = ultra ? 512 : 128;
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
            size = (size == 512) ? 256 : 128;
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
        IDirect3DVertexBuffer9* quadVB;
        UINT width, height, smallWidth, smallHeight;
        bool fxaa;
        float cas, vibrance, tonemap, clarity, contrast, gammaVal, vignette, splitTone, macroClarity;
        DWORD anisotropy;
        bool deband;
        D3DVIEWPORT9 viewport;

        void Release()
        {
            ReleaseAndClear(quadVB);
            ReleaseAndClear(bright);
            ReleaseAndClear(blur);
            ReleaseAndClear(composite);
        }

        void Init(IDirect3DDevice9* device, bool glow, bool ultra = false)
        {
            Release();
            width = (UINT)g_fBackBufferWidth;
            height = (UINT)g_fBackBufferHeight;
            const int defCas = ultra ? 28 : 25;
            const int defVib = ultra ? 22 : 15;
            const int defTm  = ultra ? 28 : 20;
            const int defClr = ultra ? 18 : 15;
            const int defCon = ultra ? 104 : 103;
            const int defGam = ultra ? 96 : 98;
            const int defVig = ultra ? 12 : 0;
            const int defSpl = ultra ? 15 : 0;
            const int defMac = ultra ? 14 : 8;
            const int defAf  = ultra ? 16 : 8;
            fxaa = true;
            cas = defCas / 100.0f;
            vibrance = defVib / 100.0f;
            tonemap = defTm / 100.0f;
            clarity = defClr / 100.0f;
            contrast = defCon / 100.0f;
            gammaVal = defGam / 100.0f;
            vignette = defVig / 100.0f;
            splitTone = defSpl / 100.0f;
            macroClarity = defMac / 100.0f;
            anisotropy = (DWORD)defAf;
            deband = true;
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
                    int casPct = GetPrivateProfileIntA("Graphics", "CAS", defCas, path);
                    if (casPct < 0) casPct = 0;
                    if (casPct > 100) casPct = 100;
                    cas = casPct / 100.0f;
                    int vibPct = GetPrivateProfileIntA("Graphics", "Vibrance", defVib, path);
                    if (vibPct < 0) vibPct = 0;
                    if (vibPct > 100) vibPct = 100;
                    vibrance = vibPct / 100.0f;
                    int tmPct = GetPrivateProfileIntA("Graphics", "Tonemap", defTm, path);
                    if (tmPct < 0) tmPct = 0;
                    if (tmPct > 100) tmPct = 100;
                    tonemap = tmPct / 100.0f;
                    int clrPct = GetPrivateProfileIntA("Graphics", "Clarity", defClr, path);
                    if (clrPct < 0) clrPct = 0;
                    if (clrPct > 100) clrPct = 100;
                    clarity = clrPct / 100.0f;
                    int conPct = GetPrivateProfileIntA("Graphics", "Contrast", defCon, path);
                    if (conPct < 50) conPct = 50;
                    if (conPct > 150) conPct = 150;
                    contrast = conPct / 100.0f;
                    int gamPct = GetPrivateProfileIntA("Graphics", "Gamma", defGam, path);
                    if (gamPct < 50) gamPct = 50;
                    if (gamPct > 150) gamPct = 150;
                    gammaVal = gamPct / 100.0f;
                    int vigPct = GetPrivateProfileIntA("Graphics", "Vignette", defVig, path);
                    if (vigPct < 0) vigPct = 0;
                    if (vigPct > 100) vigPct = 100;
                    vignette = vigPct / 100.0f;
                    int splPct = GetPrivateProfileIntA("Graphics", "SplitTone", defSpl, path);
                    if (splPct < 0) splPct = 0;
                    if (splPct > 100) splPct = 100;
                    splitTone = splPct / 100.0f;
                    int macPct = GetPrivateProfileIntA("Graphics", "MacroClarity", defMac, path);
                    if (macPct < 0) macPct = 0;
                    if (macPct > 100) macPct = 100;
                    macroClarity = macPct / 100.0f;
                    int afVal = GetPrivateProfileIntA("Graphics", "Anisotropy", defAf, path);
                    if (afVal < 1) afVal = 1;
                    if (afVal > 16) afVal = 16;
                    anisotropy = (DWORD)afVal;
                    deband = GetPrivateProfileIntA("Graphics", "Deband", 1, path) != 0;
                }
            }
            if (ultra) fxaa = true;
            if ((g_d3dCaps.TextureFilterCaps & D3DPTFILTERCAPS_MINFANISOTROPIC) == 0 || g_d3dCaps.MaxAnisotropy <= 1)
                anisotropy = 1;
            else if (anisotropy > g_d3dCaps.MaxAnisotropy)
                anisotropy = g_d3dCaps.MaxAnisotropy;
            const bool quality = cas > 0.001f || vibrance > 0.001f || tonemap > 0.001f ||
                                 clarity > 0.001f || macroClarity > 0.001f ||
                                 contrast < 0.999f || contrast > 1.001f ||
                                 gammaVal < 0.999f || gammaVal > 1.001f ||
                                 vignette > 0.001f || splitTone > 0.001f || deband;
            if ((!glow && !fxaa && !quality) || g_d3dCaps.PixelShaderVersion < D3DPS_VERSION(3, 0))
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
            if (SUCCEEDED(device->CreateVertexBuffer(8 * sizeof(SGlowVertex), D3DUSAGE_WRITEONLY,
                                                     SGlowVertex::FVF, D3DPOOL_DEFAULT, &quadVB, NULL)))
            {
                SGlowVertex* v = NULL;
                if (SUCCEEDED(quadVB->Lock(0, 8 * sizeof(SGlowVertex), reinterpret_cast<void**>(&v), 0)))
                {
                    SetGlowVertex(v[0], -0.5f, -0.5f, 1, 0, 0);
                    SetGlowVertex(v[1], smallWidth - 0.5f, -0.5f, 1, 1, 0);
                    SetGlowVertex(v[2], smallWidth - 0.5f, smallHeight - 0.5f, 1, 1, 1);
                    SetGlowVertex(v[3], -0.5f, smallHeight - 0.5f, 1, 0, 1);
                    SetGlowVertex(v[4], -0.5f, -0.5f, 1, 0, 0);
                    SetGlowVertex(v[5], width - 0.5f, -0.5f, 1, 1, 0);
                    SetGlowVertex(v[6], width - 0.5f, height - 0.5f, 1, 1, 1);
                    SetGlowVertex(v[7], -0.5f, height - 0.5f, 1, 0, 1);
                    if (FAILED(quadVB->Unlock()))
                        ReleaseAndClear(quadVB);
                }
                else
                {
                    ReleaseAndClear(quadVB);
                }
            }
        }

        bool Pass(IDirect3DDevice9* d, IDirect3DSurface9* target, IDirect3DTexture9* src,
                  IDirect3DPixelShader9* shader, UINT w, UINT h, float dx, float dy)
        {
            const float step[4] = { dx, dy, 0, 0 };
            if (FAILED(d->SetTexture(0, NULL)) || FAILED(d->SetRenderTarget(0, target)) ||
                FAILED(d->SetTexture(0, src)) || FAILED(d->SetPixelShader(shader)) ||
                FAILED(d->SetPixelShaderConstantF(0, step, 1)))
                return false;
            ++drawCalls;
            if (quadVB && ((w == smallWidth && h == smallHeight) || (w == width && h == height)))
            {
                const UINT startVertex = (w == smallWidth && h == smallHeight) ? 0u : 4u;
                if (SUCCEEDED(d->SetStreamSource(0, quadVB, 0, sizeof(SGlowVertex))))
                    return SUCCEEDED(d->DrawPrimitive(D3DPT_TRIANGLEFAN, startVertex, 2));
            }
            SGlowVertex quad[4];
            SetGlowVertex(quad[0], -0.5f, -0.5f, 1, 0, 0);
            SetGlowVertex(quad[1], w - 0.5f, -0.5f, 1, 1, 0);
            SetGlowVertex(quad[2], w - 0.5f, h - 0.5f, 1, 1, 1);
            SetGlowVertex(quad[3], -0.5f, h - 0.5f, 1, 0, 1);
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
            // Native calls are isolated from CRStateMgr. Drain pending writes before saving touched states.
            g_RStateMgr.FlushRenderStates();
            IDirect3DSurface9* depth = NULL;
            HRESULT ds = d->GetDepthStencilSurface(&depth);
            bool canBlur = (SUCCEEDED(ds) || ds == D3DERR_NOTFOUND) &&
                           SUCCEEDED(d->SetDepthStencilSurface(NULL));

            static const D3DRENDERSTATETYPE kRS[] = {
                D3DRS_ZENABLE, D3DRS_ZWRITEENABLE, D3DRS_ALPHABLENDENABLE, D3DRS_ALPHATESTENABLE,
                D3DRS_FOGENABLE, D3DRS_STENCILENABLE, D3DRS_SCISSORTESTENABLE, D3DRS_CULLMODE,
                D3DRS_FILLMODE, D3DRS_COLORWRITEENABLE
            };
            static const DWORD kRSVal[] = {
                FALSE, FALSE, FALSE, FALSE, FALSE, FALSE, FALSE, D3DCULL_NONE, D3DFILL_SOLID, 15
            };
            static const D3DSAMPLERSTATETYPE kSS[] = {
                D3DSAMP_ADDRESSU, D3DSAMP_ADDRESSV, D3DSAMP_MINFILTER, D3DSAMP_MAGFILTER, D3DSAMP_MIPFILTER
            };
            static const DWORD kSSVal[] = {
                D3DTADDRESS_CLAMP, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR, D3DTEXF_LINEAR, D3DTEXF_NONE
            };
            DWORD oldRS[10];
            DWORD oldSS[2][5];
            IDirect3DVertexShader9* oldVS = NULL;
            IDirect3DVertexBuffer9* oldVB = NULL;
            UINT oldOff = 0, oldStride = 0;
            DWORD oldFVF = 0;
            float oldPSConst[20];
            for (int i = 0; i < 10; ++i)
            {
                if (FAILED(d->GetRenderState(kRS[i], &oldRS[i])))
                    oldRS[i] = (i == 0 || i == 1) ? TRUE : 0;
            }
            for (DWORD s = 0; s < 2; ++s)
                for (int i = 0; i < 5; ++i)
                    d->GetSamplerState(s, kSS[i], &oldSS[s][i]);
            d->GetVertexShader(&oldVS);
            d->GetFVF(&oldFVF);
            d->GetStreamSource(0, &oldVB, &oldOff, &oldStride);
            const bool hadPSC = SUCCEEDED(d->GetPixelShaderConstantF(0, oldPSConst, 5));

            d->SetVertexShader(NULL);
            d->SetFVF(SGlowVertex::FVF);
            for (int i = 0; i < 10; ++i)
                d->SetRenderState(kRS[i], kRSVal[i]);
            d->SetTexture(1, NULL);
            for (DWORD sampler = 0; sampler < 2; ++sampler)
                for (int i = 0; i < 5; ++i)
                    d->SetSamplerState(sampler, kSS[i], kSSVal[i]);
            float controls[4] = { 0.5f + threshold / 255.0f, 0, fxaa ? 1.0f : 0.0f, 0 };
            float params[4] = { cas, vibrance, deband ? 1.0f : 0.0f, tonemap };
            float grade[4] = { clarity, contrast, gammaVal, vignette };
            float cine[4] = { splitTone, macroClarity, 0, 0 };
            d->SetPixelShaderConstantF(1, controls, 1);
            d->SetPixelShaderConstantF(2, params, 1);
            d->SetPixelShaderConstantF(3, grade, 1);
            d->SetPixelShaderConstantF(4, cine, 1);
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
                DWORD oldTSS[7];
                static const DWORD kStage[7] = { 0, 0, 0, 0, 1, 0, 0 };
                static const D3DTEXTURESTAGESTATETYPE kTSType[7] = {
                    D3DTSS_COLOROP, D3DTSS_COLORARG1, D3DTSS_ALPHAOP, D3DTSS_ALPHAARG1,
                    D3DTSS_COLOROP, D3DTSS_TEXCOORDINDEX, D3DTSS_TEXTURETRANSFORMFLAGS
                };
                for (int i = 0; i < 7; ++i)
                    d->GetTextureStageState(kStage[i], kTSType[i], &oldTSS[i]);
                d->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                d->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                d->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                d->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                d->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
                d->SetTextureStageState(0, D3DTSS_TEXCOORDINDEX, 0);
                d->SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
                Pass(d, output, scene, NULL, width, height, 0, 0);
                for (int i = 0; i < 7; ++i)
                    d->SetTextureStageState(kStage[i], kTSType[i], oldTSS[i]);
            }
            d->SetTexture(0, NULL);
            d->SetTexture(1, NULL);
            d->SetPixelShader(NULL);
            d->SetRenderTarget(0, output);
            if (canBlur)
                d->SetDepthStencilSurface(depth);
            if (hadPSC)
                d->SetPixelShaderConstantF(0, oldPSConst, 5);
            d->SetStreamSource(0, oldVB, oldOff, oldStride);
            d->SetFVF(oldFVF);
            d->SetVertexShader(oldVS);
            for (DWORD s = 0; s < 2; ++s)
                for (int i = 0; i < 5; ++i)
                    d->SetSamplerState(s, kSS[i], oldSS[s][i]);
            for (int i = 0; i < 10; ++i)
                d->SetRenderState(kRS[i], oldRS[i]);
            d->SetViewport(&viewport);
            ReleaseAndClear(oldVB);
            ReleaseAndClear(oldVS);
            ReleaseAndClear(depth);
        }
    };

    SWorldPost s_post = { 0 };
}

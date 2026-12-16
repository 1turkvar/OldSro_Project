#pragma once
#include <windows.h>
#include <d3d9.h>
#ifndef D3DSTREAMSOURCE_INDEXEDDATA
#define D3DSTREAMSOURCE_INDEXEDDATA  (1<<30)
#endif
#ifndef D3DSTREAMSOURCE_INSTANCEDATA
#define D3DSTREAMSOURCE_INSTANCEDATA (2<<30)
#endif
#include <string.h>
#include "InstanceShaders.h"
#include "GraphicsBackend.h"
#include "CrowdRender.h"

// Shared by the object and label passes. Both submit synchronously on the render thread.
struct SInstanceStream
{
    enum { MAX_ITEMS = 128, BUFFER_BYTES = 65536 };
    struct Mesh
    {
        float wvp[16], viewZ[4], light[4], ambient[4];
    };
    struct Glyph
    {
        float bounds[4], uv[4];
        DWORD color;
    };
    IDirect3DVertexBuffer9* data;
    IDirect3DVertexBuffer9* quad;
    IDirect3DIndexBuffer9* indices;
    IDirect3DVertexDeclaration9* meshDecl;
    IDirect3DVertexDeclaration9* glyphDecl;
    IDirect3DVertexShader9* meshVS;
    IDirect3DVertexShader9* glyphVS;
    IDirect3DVertexShader9* skinVS;
    IDirect3DVertexDeclaration9* skinDecl;
    enum { FIRST_ROW = 32, MAX_ROWS = 216 };
    enum { POSE_WIDTH = 256, POSE_HEIGHT = 16, MAX_POSE_ROWS = 228 };
    IDirect3DTexture9* poseTexture;
    IDirect3DVertexShader9* textureSkinVS;
    float poseScratch[POSE_HEIGHT * MAX_POSE_ROWS * 4];
    float uploadedPose[POSE_HEIGHT * MAX_POSE_ROWS * 4];
    UINT uploadedCount, uploadedRows;
    DWORD poseUploads, poseReuses;
    DWORD skinDraws, skinItems;
    IDirect3DPixelShader9* meshPS;
    IDirect3DPixelShader9* glyphPS;
    UINT cursor;
    bool offsets;
    bool enabled;
    bool paused;
    bool Active() const { return enabled && !paused; }
    DWORD meshDraws, meshItems, glyphDraws, glyphItems;

    template<class T> static void Drop(T*& p)
    {
        if (p)
            p->Release();
        p = NULL;
    }

    void Release()
    {
        CrowdRender::On12Active() = false;
        uploadedCount = uploadedRows = 0;
        enabled = false;
        paused = false;
        Drop(data);
        Drop(quad);
        Drop(indices);
        Drop(meshDecl);
        Drop(glyphDecl);
        Drop(meshVS);
        Drop(glyphVS);
        Drop(skinVS);
        Drop(textureSkinVS);
        Drop(poseTexture);
        Drop(skinDecl);
        Drop(meshPS);
        Drop(glyphPS);
    }

    void Init(IDirect3DDevice9* d)
    {
        Release();
        meshDraws = meshItems = glyphDraws = glyphItems = cursor = 0;
        skinDraws = skinItems = 0;
        poseUploads = poseReuses = 0;
        CrowdRender::On12Active() = d && GraphicsBackend::IsOn12(d);
        D3DCAPS9 caps;
        if (!d || FAILED(d->GetDeviceCaps(&caps)) ||
            caps.VertexShaderVersion < D3DVS_VERSION(3,0) ||
            caps.PixelShaderVersion < D3DPS_VERSION(3,0) ||
            caps.MaxStreams < 2 || caps.MaxStreamStride < sizeof(Mesh) ||
            !(caps.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT))
            return;
        offsets = (caps.DevCaps2 & D3DDEVCAPS2_STREAMOFFSET) != 0;
        const D3DVERTEXELEMENT9 mesh[] = {
            {0, 0, D3DDECLTYPE_FLOAT3, 0, D3DDECLUSAGE_POSITION, 0},
            {0,12, D3DDECLTYPE_FLOAT3, 0, D3DDECLUSAGE_NORMAL, 0},
            {0,24, D3DDECLTYPE_FLOAT2, 0, D3DDECLUSAGE_TEXCOORD, 0},
            {1, 0, D3DDECLTYPE_FLOAT4, 0, D3DDECLUSAGE_TEXCOORD, 1},
            {1,16, D3DDECLTYPE_FLOAT4, 0, D3DDECLUSAGE_TEXCOORD, 2},
            {1,32, D3DDECLTYPE_FLOAT4, 0, D3DDECLUSAGE_TEXCOORD, 3},
            {1,48, D3DDECLTYPE_FLOAT4, 0, D3DDECLUSAGE_TEXCOORD, 4},
            {1,64, D3DDECLTYPE_FLOAT4, 0, D3DDECLUSAGE_TEXCOORD, 5},
            {1,80, D3DDECLTYPE_FLOAT4, 0, D3DDECLUSAGE_TEXCOORD, 6},
            {1,96, D3DDECLTYPE_FLOAT4, 0, D3DDECLUSAGE_TEXCOORD, 7},
            D3DDECL_END()
        };
        const D3DVERTEXELEMENT9 glyph[] = {
            {0, 0, D3DDECLTYPE_FLOAT2, 0, D3DDECLUSAGE_POSITION, 0},
            {1, 0, D3DDECLTYPE_FLOAT4, 0, D3DDECLUSAGE_TEXCOORD, 0},
            {1,16, D3DDECLTYPE_FLOAT4, 0, D3DDECLUSAGE_TEXCOORD, 1},
            {1,32, D3DDECLTYPE_D3DCOLOR, 0, D3DDECLUSAGE_COLOR, 0},
            D3DDECL_END()
        };
        const float corners[] = {0,0, 1,0, 1,1, 0,1};
        const WORD order[] = {0,1,2, 0,2,3};
        void* p = NULL;
        if (FAILED(d->CreateVertexDeclaration(mesh, &meshDecl)) ||
            FAILED(d->CreateVertexDeclaration(glyph, &glyphDecl)) ||
            FAILED(d->CreateVertexShader(s_StaticInstance, &meshVS)) ||
            FAILED(d->CreateVertexShader(s_GlyphInstance, &glyphVS)) ||
            FAILED(d->CreatePixelShader(s_StaticPixel, &meshPS)) ||
            FAILED(d->CreatePixelShader(s_GlyphPixel, &glyphPS)) ||
            FAILED(d->CreateVertexBuffer(BUFFER_BYTES, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY,
                                         0, D3DPOOL_DEFAULT, &data, NULL)) ||
            FAILED(d->CreateVertexBuffer(sizeof(corners), D3DUSAGE_WRITEONLY, 0, D3DPOOL_DEFAULT, &quad, NULL)) ||
            FAILED(d->CreateIndexBuffer(sizeof(order), D3DUSAGE_WRITEONLY, D3DFMT_INDEX16,
                                        D3DPOOL_DEFAULT, &indices, NULL)) ||
            FAILED(quad->Lock(0, sizeof(corners), &p, 0)))
        {
            Release();
            return;
        }
        memcpy(p, corners, sizeof(corners));
        if (FAILED(quad->Unlock()) || FAILED(indices->Lock(0, sizeof(order), &p, 0)))
        {
            Release();
            return;
        }
        memcpy(p, order, sizeof(order));
        if (FAILED(indices->Unlock()))
        {
            Release();
            return;
        }
        // Failure of the optional skin path must leave static and label batches intact.
        D3DVERTEXELEMENT9 skin[13] = {
            {0, 0, D3DDECLTYPE_FLOAT3, 0, D3DDECLUSAGE_POSITION, 0},
            {0,12, D3DDECLTYPE_FLOAT1, 0, D3DDECLUSAGE_BLENDWEIGHT, 0},
            {0,16, D3DDECLTYPE_D3DCOLOR, 0, D3DDECLUSAGE_BLENDINDICES, 0},
            {0,20, D3DDECLTYPE_FLOAT3, 0, D3DDECLUSAGE_NORMAL, 0},
            {0,32, D3DDECLTYPE_FLOAT2, 0, D3DDECLUSAGE_TEXCOORD, 0}
        };
        memcpy(skin + 5, mesh + 3, sizeof(mesh) - 3 * sizeof(mesh[0]));
        if (caps.MaxVertexShaderConst >= FIRST_ROW + MAX_ROWS &&
            SUCCEEDED(d->CreateVertexDeclaration(skin, &skinDecl)) &&
            FAILED(d->CreateVertexShader(s_SkinInstance, &skinVS)))
            Drop(skinDecl);
        if (skinVS && (caps.Caps2 & D3DCAPS2_DYNAMICTEXTURES) &&
            (caps.VertexTextureFilterCaps & D3DPTFILTERCAPS_MINFPOINT) &&
            (caps.VertexTextureFilterCaps & D3DPTFILTERCAPS_MAGFPOINT))
        {
            IDirect3D9* api = NULL;
            D3DDISPLAYMODE display;
            if (SUCCEEDED(d->GetDirect3D(&api)) && SUCCEEDED(d->GetDisplayMode(0, &display)) &&
                SUCCEEDED(api->CheckDeviceFormat(caps.AdapterOrdinal, caps.DeviceType, display.Format,
                    D3DUSAGE_QUERY_VERTEXTEXTURE | D3DUSAGE_DYNAMIC, D3DRTYPE_TEXTURE, D3DFMT_A32B32G32R32F)) &&
                SUCCEEDED(d->CreateTexture(POSE_WIDTH, POSE_HEIGHT, 1, D3DUSAGE_DYNAMIC,
                    D3DFMT_A32B32G32R32F, D3DPOOL_DEFAULT, &poseTexture, NULL)) &&
                FAILED(d->CreateVertexShader(s_TextureSkinInstance, &textureSkinVS)))
                Drop(poseTexture);
            Drop(api);
        }
        enabled = true;
    }

    // Rows are packed tightly per actor. The GPU texture has one pitched scanline per pose.
    bool DrawTextureSkin(IDirect3DDevice9* d, const Mesh* items, UINT count, const float* mode,
                         IDirect3DVertexBuffer9* vb, IDirect3DIndexBuffer9* ib, INT base,
                         UINT vertices, UINT first, UINT triangles, const float* poses, UINT perPose)
    {
        if (!enabled || !d || !textureSkinVS || !poseTexture || !poses || !items ||
            count < 2 || count > POSE_HEIGHT || !perPose || perPose > MAX_POSE_ROWS || perPose % 3)
            return false;
        // The scratch address is stable even when the animation or actor order changes.
        const UINT bytes = count * perPose * 16;
        const bool cache = CrowdRender::On12Active();
        if (cache && uploadedCount == count && uploadedRows == perPose &&
            !memcmp(uploadedPose, poses, bytes))
            ++poseReuses;
        else
        {
            uploadedCount = 0;
            D3DLOCKED_RECT lock;
            if (FAILED(poseTexture->LockRect(0, &lock, NULL, D3DLOCK_DISCARD)))
                return false;
            for (UINT i = 0; i < count; ++i)
                memcpy((BYTE*)lock.pBits + i * lock.Pitch, poses + i * perPose * 4, perPose * 16);
            if (FAILED(poseTexture->UnlockRect(0)))
                return false;
            ++poseUploads;
            if (cache)
            {
                memcpy(uploadedPose, poses, bytes);
                uploadedRows = perPose;
                uploadedCount = count;
            }
        }
        const DWORD unit = D3DVERTEXTEXTURESAMPLER0;
        IDirect3DBaseTexture9* old = NULL;
        DWORD minF, magF, mipF;
        if (FAILED(d->GetSamplerState(unit, D3DSAMP_MINFILTER, &minF)) ||
            FAILED(d->GetSamplerState(unit, D3DSAMP_MAGFILTER, &magF)) ||
            FAILED(d->GetSamplerState(unit, D3DSAMP_MIPFILTER, &mipF)) ||
            FAILED(d->GetTexture(unit, &old)))
            return false;
        bool ok = SUCCEEDED(d->SetSamplerState(unit, D3DSAMP_MINFILTER, D3DTEXF_POINT)) &&
                  SUCCEEDED(d->SetSamplerState(unit, D3DSAMP_MAGFILTER, D3DTEXF_POINT)) &&
                  SUCCEEDED(d->SetSamplerState(unit, D3DSAMP_MIPFILTER, D3DTEXF_NONE)) &&
                  SUCCEEDED(d->SetTexture(unit, poseTexture)) &&
                  Draw(d, items, count, mode, vb, ib, base, vertices, first, triangles,
                       false, NULL, poses, 0, true);
        d->SetTexture(unit, old);
        d->SetSamplerState(unit, D3DSAMP_MINFILTER, minF);
        d->SetSamplerState(unit, D3DSAMP_MAGFILTER, magF);
        d->SetSamplerState(unit, D3DSAMP_MIPFILTER, mipF);
        Drop(old);
        return ok;
    }

    // Caller flushes pending states first. Restore raw device bindings behind the engine cache.
    // A successful draw must never be submitted again, even if the device is lost during restore.
    bool Draw(IDirect3DDevice9* d, const void* items, UINT count, const float* mode,
              IDirect3DVertexBuffer9* vb, IDirect3DIndexBuffer9* ib,
              INT base, UINT vertices, UINT first, UINT triangles, bool text,
              const float* meshPs = NULL, const float* bones = NULL, UINT rows = 0, bool useTexture = false)
    {
        if (useTexture && (!textureSkinVS || !bones || rows))
            return false;
        if (bones && (text || !skinVS || !skinDecl || (!useTexture && !rows) || rows > MAX_ROWS || rows % 3))
            return false;
        if (!enabled || !d || !items || count < 2 || count > MAX_ITEMS || !vb || !ib ||
            !vertices || !triangles || d->GetSoftwareVertexProcessing())
            return false;
        const UINT stride = text ? sizeof(Glyph) : sizeof(Mesh);
        const UINT bytes = stride * count;
        const UINT aligned = (cursor + 15) & ~15u;
        const UINT start = offsets && aligned + bytes <= BUFFER_BYTES ? aligned : 0;
        void* dst = NULL;
        if (FAILED(data->Lock(start, bytes, &dst, start ? D3DLOCK_NOOVERWRITE : D3DLOCK_DISCARD)))
            return false;
        memcpy(dst, items, bytes);
        if (FAILED(data->Unlock()))
        {
            enabled = false;
            return false;
        }
        cursor = start + bytes;

        IDirect3DVertexShader9* oldVS = NULL;
        IDirect3DPixelShader9* oldPS = NULL;
        IDirect3DVertexDeclaration9* oldDecl = NULL;
        IDirect3DIndexBuffer9* oldIB = NULL;
        IDirect3DVertexBuffer9 *old0 = NULL, *old1 = NULL;
        IDirect3DBaseTexture9* tex0 = NULL;
        UINT off0, off1, size0, size1, freq0, freq1;
        float constants[4];
        float psConsts[8];
        bool psOk = true;
        bool drawn = false;
        if (!text)
            psOk = SUCCEEDED(d->GetPixelShaderConstantF(0, psConsts, 2));
        if (psOk &&
            SUCCEEDED(d->GetStreamSourceFreq(0, &freq0)) && freq0 == 1 &&
            SUCCEEDED(d->GetStreamSourceFreq(1, &freq1)) && freq1 == 1 &&
            SUCCEEDED(d->GetStreamSource(0, &old0, &off0, &size0)) &&
            SUCCEEDED(d->GetStreamSource(1, &old1, &off1, &size1)) &&
            SUCCEEDED(d->GetIndices(&oldIB)) && SUCCEEDED(d->GetVertexShader(&oldVS)) &&
            SUCCEEDED(d->GetPixelShader(&oldPS)) &&
            SUCCEEDED(d->GetVertexDeclaration(&oldDecl)) &&
            SUCCEEDED(d->GetVertexShaderConstantF(0, constants, 1)))
        {
            bool psSetup = true;
            if (!text)
            {
                if (meshPs)
                {
                    psSetup = SUCCEEDED(d->SetPixelShaderConstantF(0, meshPs, 2));
                }
                else
                {
                    DWORD fogEnable = 0, fogColorDw = 0, colorOp = D3DTOP_MODULATE;
                    d->GetRenderState(D3DRS_FOGENABLE, &fogEnable);
                    d->GetRenderState(D3DRS_FOGCOLOR, &fogColorDw);
                    d->GetTextureStageState(0, D3DTSS_COLOROP, &colorOp);
                    d->GetTexture(0, &tex0);
                    const float meshPsData[8] = {
                        ((fogColorDw >> 16) & 0xFF) / 255.0f,
                        ((fogColorDw >> 8) & 0xFF) / 255.0f,
                        (fogColorDw & 0xFF) / 255.0f,
                        fogEnable ? 1.0f : 0.0f,
                        tex0 ? 1.0f : 0.0f,
                        colorOp == D3DTOP_MODULATE2X ? 2.0f : 1.0f,
                        0.0f, 0.0f
                    };
                    Drop(tex0);
                    psSetup = SUCCEEDED(d->SetPixelShaderConstantF(0, meshPsData, 2));
                }
            }
            float saved[MAX_ROWS * 4];
            const bool savedBones = bones && !useTexture && SUCCEEDED(d->GetVertexShaderConstantF(FIRST_ROW, saved, rows));
            drawn = psSetup && (!bones || useTexture || (savedBones &&
                    SUCCEEDED(d->SetVertexShaderConstantF(FIRST_ROW, bones, rows)))) &&
                    SUCCEEDED(d->SetVertexDeclaration(bones ? skinDecl : text ? glyphDecl : meshDecl)) &&
                    SUCCEEDED(d->SetVertexShader(useTexture ? textureSkinVS : bones ? skinVS : text ? glyphVS : meshVS)) &&
                    SUCCEEDED(d->SetPixelShader(text ? glyphPS : meshPS)) &&
                    SUCCEEDED(d->SetVertexShaderConstantF(0, mode, 1)) &&
                    SUCCEEDED(d->SetIndices(ib)) &&
                    SUCCEEDED(d->SetStreamSource(0, vb, 0, bones ? 40 : text ? 8 : 32)) &&
                    SUCCEEDED(d->SetStreamSource(1, data, start, stride)) &&
                    SUCCEEDED(d->SetStreamSourceFreq(0, D3DSTREAMSOURCE_INDEXEDDATA | count)) &&
                    SUCCEEDED(d->SetStreamSourceFreq(1, D3DSTREAMSOURCE_INSTANCEDATA | 1)) &&
                    SUCCEEDED(d->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, base, 0, vertices, first, triangles));
            d->SetStreamSourceFreq(1, 1);
            d->SetStreamSourceFreq(0, 1);
            d->SetStreamSource(1, old1, off1, size1);
            d->SetStreamSource(0, old0, off0, size0);
            d->SetIndices(oldIB);
            d->SetVertexShaderConstantF(0, constants, 1);
            if (savedBones)
                d->SetVertexShaderConstantF(FIRST_ROW, saved, rows);
            if (!text)
                d->SetPixelShaderConstantF(0, psConsts, 2);
            d->SetPixelShader(oldPS);
            d->SetVertexShader(oldVS);
            d->SetVertexDeclaration(oldDecl);
            if (!drawn && useTexture)
                Drop(textureSkinVS);
            else if (!drawn)
                enabled = false;
        }
        Drop(tex0);
        Drop(old0);
        Drop(old1);
        Drop(oldIB);
        Drop(oldVS);
        Drop(oldPS);
        Drop(oldDecl);
        if (drawn)
        {
            ++(bones ? skinDraws : text ? glyphDraws : meshDraws);
            (bones ? skinItems : text ? glyphItems : meshItems) += count;
        }
        return drawn;
    }
};

C_ASSERT(sizeof(SInstanceStream::Mesh) == 112);
C_ASSERT(sizeof(SInstanceStream::Glyph) == 36);
extern SInstanceStream g_instanceStream;

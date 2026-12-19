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
#include "CpuGroups.h"
#include "GraphicsBackend.h"
#include "CrowdRender.h"
#include "BonePalette.h"
#include "VertexPath.h"

// Shared by the object and label passes. Both submit synchronously on the render thread.
struct SInstanceStream
{
    enum { MAX_ITEMS = 128, MAX_GLYPHS = 1024, GLYPH_PAGES = 4, BUFFER_BYTES = 65536 };
    struct Particle
    {
        float origin[3], age, velocity[3], life;
        float right[3], startScale, up[3], endScale, rect[4];
        DWORD startColor, endColor;
        float effect[4]; // EasyFX, captured alpha, RGB multiplier, additive color
    };
    IDirect3DVertexDeclaration9* particleDecl;
    IDirect3DVertexShader9* particleVS;
    IDirect3DPixelShader9* particlePS;
    DWORD particleItems, particleDraws, particleMotion, particleFallback;
    bool ParticlesReady() const { return Active() && particleDecl && particleVS && particlePS; }
    struct Mesh
    {
        float wvp[16], viewZ[4], light[4], ambient[4];
    };
    struct EnvMesh
    {
        Mesh transform;
        float axisX[3], axisY[3];
        DWORD factor;
    };
    struct Glyph
    {
        float bounds[4], uv[4];
        DWORD color;
        float depth, page;

        void SetBox(float x, float y, float right, float bottom, DWORD tint, float z = 0.5f)
        {
            bounds[0] = x; bounds[1] = y; bounds[2] = right; bounds[3] = bottom;
            uv[0] = uv[1] = uv[2] = uv[3] = -2.0f;
            color = tint;
            depth = z;
            page = 0;
        }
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
    IDirect3DVertexShader9 *cycleVS, *envCycleVS;
    struct CycleRows
    {
        UINT count, second[POSE_HEIGHT];
        float time[POSE_HEIGHT];
        float data[POSE_HEIGHT * MAX_POSE_ROWS * 4];
    };
    IDirect3DVertexShader9 *envVS, *envTextureVS;
    IDirect3DPixelShader9* envPS;
    IDirect3DVertexDeclaration9* envDecl;
    bool EnvReady() const { return envVS && envDecl && envPS; }
    float poseScratch[POSE_HEIGHT * MAX_POSE_ROWS * 4];
    enum { POSE_PAGES = 16 };
    struct PosePage
    {
        IDirect3DTexture9* texture;
        UINT count, rows;
        DWORD hashes[POSE_HEIGHT];
        float values[POSE_HEIGHT * MAX_POSE_ROWS * 4];

        static DWORD HashPose(const float* pose, UINT rowCount)
        {
            const DWORD* words = reinterpret_cast<const DWORD*>(pose);
            const UINT n = rowCount * 4;
            DWORD h = 2166136261u;
            for (UINT i = 0; i < n; i += 4)
            {
                h = (h ^ words[i]) * 16777619u;
                h = (h ^ words[i + 3]) * 16777619u;
            }
            return h;
        }
        // A byte match covers the full ordered matrix set, including identity.
        // No actor pointer remains in this GPU cache after the render pass.
        UINT Find(const float* pose, DWORD hash) const
        {
            for (UINT j = 0; j < count; ++j)
                if (hashes[j] == hash && !memcmp(values + j * rows * 4, pose, rows * 16))
                    return j;
            return count;
        }
        bool Match(const float* poses, UINT actors, UINT stride, const DWORD* rowHashes, UINT* map) const
        {
            if (!texture || !count || rows != stride) return false;
            for (UINT i = 0; i < actors; ++i)
            {
                map[i] = Find(poses + i * stride * 4, rowHashes[i]);
                if (map[i] == count) return false;
            }
            return true;
        }
    };
    PosePage posePages[POSE_PAGES];
    UINT uploadedCount, nextPage, pageCount;
    DWORD poseUploads, poseReuses;
    DWORD skinDraws, skinItems;
    IDirect3DPixelShader9* meshPS;
    IDirect3DPixelShader9* equipmentPS;
    IDirect3DPixelShader9* glyphPS;
    IDirect3DPixelShader9* glyphPagesPS;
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

    DWORD stateGets, stateSets, stateReuses;
#include "InstanceState.inl"

    void Release()
    {
        CrowdRender::On12Active() = false;
        uploadedCount = nextPage = pageCount = 0;
        poseTexture = NULL; // non-owning alias for page zero
        for (unsigned page=0; page<POSE_PAGES; ++page)
        {
            Drop(posePages[page].texture);
            posePages[page].count = posePages[page].rows = 0;
        }
        enabled = false;
        paused = false;
        Drop(particlePS);
        Drop(particleVS);
        Drop(particleDecl);
        Drop(data);
        Drop(quad);
        Drop(indices);
        Drop(meshDecl);
        Drop(glyphDecl);
        Drop(meshVS);
        Drop(glyphVS);
        Drop(envVS);
        Drop(cycleVS);
        Drop(envCycleVS);
        Drop(envTextureVS);
        Drop(envPS);
        Drop(envDecl);
        Drop(skinVS);
        Drop(textureSkinVS);
        Drop(skinDecl);
        Drop(meshPS);
        Drop(equipmentPS);
        Drop(glyphPS);
        Drop(glyphPagesPS);
    }

    void Init(IDirect3DDevice9* d)
    {
        Release();
        meshDraws = meshItems = glyphDraws = glyphItems = cursor = 0;
        particleItems = particleDraws = particleMotion = particleFallback = 0;
        skinDraws = skinItems = 0;
        stateGets = stateSets = stateReuses = 0;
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
            {1,36, D3DDECLTYPE_FLOAT2, 0, D3DDECLUSAGE_TEXCOORD, 2},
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
        // Optional. A failed creation keeps the original single-page path available.
        d->CreatePixelShader(s_GlyphPagesPixel, &glyphPagesPS);
        const D3DVERTEXELEMENT9 particles[] = {
            {0, 0, D3DDECLTYPE_FLOAT2, 0, D3DDECLUSAGE_POSITION, 0},
            {1, 0, D3DDECLTYPE_FLOAT4, 0, D3DDECLUSAGE_TEXCOORD, 0},
            {1, 16, D3DDECLTYPE_FLOAT4, 0, D3DDECLUSAGE_TEXCOORD, 1},
            {1, 32, D3DDECLTYPE_FLOAT4, 0, D3DDECLUSAGE_TEXCOORD, 2},
            {1, 48, D3DDECLTYPE_FLOAT4, 0, D3DDECLUSAGE_TEXCOORD, 3},
            {1, 64, D3DDECLTYPE_FLOAT4, 0, D3DDECLUSAGE_TEXCOORD, 4},
            {1, 80, D3DDECLTYPE_D3DCOLOR, 0, D3DDECLUSAGE_COLOR, 0},
            {1, 84, D3DDECLTYPE_D3DCOLOR, 0, D3DDECLUSAGE_COLOR, 1},
            {1, 88, D3DDECLTYPE_FLOAT4, 0, D3DDECLUSAGE_TEXCOORD, 5},
            D3DDECL_END()
        };
        if (FAILED(d->CreateVertexDeclaration(particles, &particleDecl)) ||
            FAILED(d->CreateVertexShader(s_ParticleInstance, &particleVS)) ||
            FAILED(d->CreatePixelShader(s_ParticlePixel, &particlePS)))
        {
            Drop(particleDecl);
            Drop(particleVS);
            Drop(particlePS);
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
        if (skinVS)
            d->CreatePixelShader(s_EquipmentPixel, &equipmentPS);
        if (skinVS && caps.MaxStreamStride >= sizeof(EnvMesh))
        {
            D3DVERTEXELEMENT9 elements[16];
            memcpy(elements,skin,12*sizeof(skin[0]));
            const D3DVERTEXELEMENT9 extra[] = {
                {1,112,D3DDECLTYPE_FLOAT3,0,D3DDECLUSAGE_TEXCOORD,8},
                {1,124,D3DDECLTYPE_FLOAT3,0,D3DDECLUSAGE_TEXCOORD,9},
                {1,136,D3DDECLTYPE_D3DCOLOR,0,D3DDECLUSAGE_COLOR,0},
                D3DDECL_END()
            };
            memcpy(elements+12,extra,sizeof(extra));
            if (FAILED(d->CreateVertexDeclaration(elements,&envDecl)) ||
                FAILED(d->CreateVertexShader(s_EnvSkinInstance,&envVS)) ||
                FAILED(d->CreatePixelShader(s_EnvPixel,&envPS)))
            {
                Drop(envDecl);
                Drop(envVS);
                Drop(envPS);
            }
        }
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
        if (textureSkinVS && poseTexture)
        {
            posePages[0].texture = poseTexture;
            pageCount = 1;
            while (pageCount < POSE_PAGES &&
                SUCCEEDED(d->CreateTexture(POSE_WIDTH, POSE_HEIGHT, 1, D3DUSAGE_DYNAMIC,
                    D3DFMT_A32B32G32R32F, D3DPOOL_DEFAULT, &posePages[pageCount].texture, NULL)))
                ++pageCount;
        }
        if (textureSkinVS)
            d->CreateVertexShader(s_CycleTextureSkinInstance,&cycleVS);
        if (textureSkinVS && EnvReady())
            d->CreateVertexShader(s_EnvCycleTextureSkinInstance,&envCycleVS);
        if (textureSkinVS && EnvReady())
            d->CreateVertexShader(s_EnvTextureSkinInstance,&envTextureVS);
        enabled = true;
    }

    // Each draw is submitted immediately. Recycle a page only with DISCARD,
    // never update a live dynamic texture in place.
    PosePage* ResolvePose(const float* poses, UINT count, UINT perPose, UINT* map, bool allowUpload)
    {
        using namespace PerformancePanel;
        if (!poses || !map || !pageCount || !count || count>POSE_HEIGHT ||
            !perPose || perPose>MAX_POSE_ROWS || perPose%3) return NULL;
        DWORD rowHashes[POSE_HEIGHT];
        for (UINT i = 0; i < count; ++i)
            rowHashes[i] = PosePage::HashPose(poses + i * perPose * 4, perPose);
        for (UINT offset = 1; offset <= pageCount; ++offset)
        {
            PosePage& page = posePages[(nextPage + pageCount - offset) % pageCount];
            if (!page.count || page.rows != perPose) continue;
            if (page.Match(poses, count, perPose, rowHashes, map))
            {
                ++poseReuses;
                if (MeasuringModel()) cpuGroups.ticks[PoseHits] += count;
                return &page;
            }
        }
        if (!allowUpload) return NULL;
        PosePage& page = posePages[nextPage];
        if (!page.texture) return NULL;
        nextPage = (nextPage + 1) % pageCount;
        page.count = 0;
        page.rows = perPose;
        for (UINT i = 0; i < count; ++i)
        {
            const float* row = poses + i * perPose * 4;
            map[i] = page.Find(row, rowHashes[i]);
            if (map[i] == page.count)
            {
                page.hashes[page.count] = rowHashes[i];
                memcpy(page.values + page.count * perPose * 4, row, perPose * 16);
                ++page.count;
            }
        }
        const UINT unique=page.count;
        page.count=0;
        D3DLOCKED_RECT lock;
        LARGE_INTEGER begin,end;
        const bool timed=MeasuringModel() && QueryPerformanceCounter(&begin);
        HRESULT hr=page.texture->LockRect(0,&lock,NULL,D3DLOCK_DISCARD);
        if (timed && QueryPerformanceCounter(&end) && end.QuadPart>=begin.QuadPart)
            cpuGroups.ticks[PoseLock]+=end.QuadPart-begin.QuadPart;
        if (FAILED(hr)) return NULL;
        const bool valid=lock.pBits && lock.Pitch >= (INT)(perPose*16);
        if (valid)
            for (UINT r=0; r<unique; ++r)
                memcpy((BYTE*)lock.pBits+r*lock.Pitch,page.values+r*perPose*4,perPose*16);
        if (FAILED(page.texture->UnlockRect(0)) || !valid) return NULL;
        page.count=unique;
        ++poseUploads;
        uploadedCount=unique;
        if (MeasuringModel())
        {
            cpuGroups.ticks[PoseBytes]+=unique*perPose*16;
            cpuGroups.ticks[PoseHits]+=count-unique;
        }
        return &page;
    }

    bool DrawTextureSkin(IDirect3DDevice9* d, const Mesh* items, UINT count, const float* mode,
                         IDirect3DVertexBuffer9* vb, IDirect3DIndexBuffer9* ib, INT base,
                         UINT vertices, UINT first, UINT triangles, const float* poses, UINT perPose,
                         const EnvMesh* env = NULL, DrawState* shared = NULL, bool allowUpload = true,
                         const CycleRows* cycle = NULL)
    {
        if (!enabled || !d || !textureSkinVS || !poseTexture || !poses || !items || !mode ||
            (env && (!EnvReady() || !envTextureVS)) ||
            count < 2 || count > POSE_HEIGHT || !perPose || perPose > MAX_POSE_ROWS || perPose % 3)
            return false;
        if (cycle)
        {
            if (!(env ? envCycleVS : cycleVS) || cycle->count<count || cycle->count>POSE_HEIGHT) return false;
            for (UINT i=0;i<count;++i)
                if (cycle->second[i]>=cycle->count || !(cycle->time[i]>=0 && cycle->time[i]<=1)) return false;
        }
        UINT map[POSE_HEIGHT];
        PosePage* page;
        {
            PerformancePanel::ModelScope poseTime(PerformancePanel::ModelBones);
            page=ResolvePose(cycle ? cycle->data : poses,cycle ? cycle->count : count,perPose,map,allowUpload);
        }
        if (!page) return false;
        // A different equipment group may reference a subset in a new order.
        Mesh mapped[POSE_HEIGHT];
        EnvMesh reflected[POSE_HEIGHT];
        for (UINT i=0; i<count; ++i)
        {
            const float row = cycle ? (float)(16*map[i]+map[cycle->second[i]])+0.5f*cycle->time[i] : (float)map[i];
            if (env)
            {
                reflected[i]=env[i];
                reflected[i].transform.ambient[3]=row;
            }
            else
            {
                mapped[i]=items[i];
                mapped[i].ambient[3]=row;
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
                  SUCCEEDED(d->SetTexture(unit, page->texture)) &&
                  Draw(d, env ? items : mapped, count, mode, vb, ib, base, vertices, first, triangles,
                       false, NULL, poses, 0, true, false, env ? reflected : NULL, false, shared, cycle!=NULL);
        d->SetTexture(unit, old);
        d->SetSamplerState(unit, D3DSAMP_MINFILTER, minF);
        d->SetSamplerState(unit, D3DSAMP_MAGFILTER, magF);
        d->SetSamplerState(unit, D3DSAMP_MIPFILTER, mipF);
        Drop(old);
        return ok;
    }

    bool DrawParticles(IDirect3DDevice9* d, const Particle* items, UINT count, const float* wvp, bool rain)
    {
        return ParticlesReady() && wvp && items && (count != 1 || (!rain && items[0].effect[0] > 0)) &&
            Draw(d, items, count, wvp, quad, indices, 0, 4, 0, rain ? 1 : 2, true, NULL, NULL, 0, false, true);
    }

    // Stage zero belongs to the font renderer. Borrow extra stages only for this call.
    bool DrawGlyphs(IDirect3DDevice9* d, const Glyph* items, UINT count, const float* mode,
                    IDirect3DTexture9* const* atlas, unsigned pages)
    {
        if (!d || !atlas || !pages || pages > GLYPH_PAGES || !count || count > MAX_GLYPHS)
            return false;
        if (pages == 1)
            return Draw(d,items,count,mode,quad,indices,0,4,0,2,true);
        if (!glyphPagesPS) return false;
        static const D3DSAMPLERSTATETYPE states[] = {
            D3DSAMP_ADDRESSU, D3DSAMP_ADDRESSV, D3DSAMP_MINFILTER, D3DSAMP_MAGFILTER,
            D3DSAMP_MIPFILTER
        };
        DWORD saved[GLYPH_PAGES][_countof(states)];
        IDirect3DBaseTexture9* old[GLYPH_PAGES] = {0};
        bool ready = true;
        for (unsigned s=0; s<pages && ready; ++s)
        {
            if (!atlas[s] || (s && FAILED(d->GetTexture(s,&old[s])))) ready = false;
            for (unsigned k=0; k<_countof(states) && ready; ++k)
                ready = SUCCEEDED(d->GetSamplerState(s,states[k],&saved[s][k]));
        }
        unsigned touched = 0;
        for (unsigned s=1; s<pages && ready; ++s)
        {
            touched = s;
            ready = SUCCEEDED(d->SetTexture(s,atlas[s]));
            for (unsigned k=0; k<_countof(states) && ready; ++k)
                if (saved[s][k] != saved[0][k])
                    ready = SUCCEEDED(d->SetSamplerState(s,states[k],saved[0][k]));
        }
        bool ok = ready && Draw(d,items,count,mode,quad,indices,0,4,0,2,true,
                                NULL,NULL,0,false,false,NULL,true);
        for (unsigned s=1; s<pages; ++s)
        {
            if (s <= touched)
            {
                d->SetTexture(s,old[s]);
                for (unsigned k=0; k<_countof(states); ++k)
                    if (saved[s][k] != saved[0][k])
                        d->SetSamplerState(s,states[k],saved[s][k]);
            }
            Drop(old[s]);
        }
        return ok;
    }

    // Caller flushes pending states first. Restore raw device bindings behind the engine cache.
    // A successful draw must never be submitted again, even if the device is lost during restore.
    bool Draw(IDirect3DDevice9* d, const void* items, UINT count, const float* mode,
              IDirect3DVertexBuffer9* vb, IDirect3DIndexBuffer9* ib,
              INT base, UINT vertices, UINT first, UINT triangles, bool text,
              const float* meshPs = NULL, const float* bones = NULL, UINT rows = 0, bool useTexture = false, bool particles = false,
              const EnvMesh* env = NULL, bool pages = false, DrawState* shared = NULL, bool cycle = false)
    {
        if (pages && (!glyphPagesPS || !text || particles)) return false;
        if (env && (!bones || !EnvReady() || (useTexture && !envTextureVS))) return false;
        if (!env && bones && mode[2] > 0.5f && !equipmentPS) return false;
        if (useTexture && (!textureSkinVS || !bones || rows))
            return false;
        if (bones && (text || !skinVS || !skinDecl || (!useTexture && !rows) || rows > MAX_ROWS || rows % 3))
            return false;
        if (!enabled || !d || !items || !count || (count == 1 && !particles) || count > (UINT)(text && !particles ? MAX_GLYPHS : MAX_ITEMS) || !vb || !ib ||
            !vertices || !triangles || d->GetSoftwareVertexProcessing())
            return false;
        const UINT stride = particles ? sizeof(Particle) : text ? sizeof(Glyph) : env ? sizeof(EnvMesh) : sizeof(Mesh);
        const UINT bytes = stride * count;
        const UINT aligned = (cursor + 15) & ~15u;
        const UINT start = offsets && aligned + bytes <= BUFFER_BYTES ? aligned : 0;
        void* dst = NULL;
        if (FAILED(data->Lock(start, bytes, &dst, start ? D3DLOCK_NOOVERWRITE : D3DLOCK_DISCARD)))
            return false;
        memcpy(dst, env ? static_cast<const void*>(env) : items, bytes);
        if (FAILED(data->Unlock()))
        {
            enabled = false;
            return false;
        }
        cursor = start + bytes;

        DrawState local;
        DrawState& state = shared && bones ? *shared : local;
        bool drawn = false;
        if (state.Begin(*this,d,particles ? 4 : 1,!text))
        {
            const bool glow = !env && bones && mode[2] > 0.5f;
            bool ready = text || (meshPs ? state.Pixel(meshPs) : state.MeshPixel(env ? mode[3] : 0.0f));
            if (ready && bones && !useTexture)
            {
                PerformancePanel::ModelScope boneTime(PerformancePanel::ModelBones);
                ready = state.Palette(bones,rows);
            }
            drawn = ready && state.Bind(
                env ? envDecl : particles ? particleDecl : bones ? skinDecl : text ? glyphDecl : meshDecl,
                cycle ? (env ? envCycleVS : cycleVS) : env ? (useTexture ? envTextureVS : envVS) : particles ? particleVS :
                    useTexture ? textureSkinVS : bones ? skinVS : text ? glyphVS : meshVS,
                env ? envPS : particles ? particlePS : text ? (pages ? glyphPagesPS : glyphPS) :
                    glow ? equipmentPS : meshPS,
                mode,ib,vb,bones ? 40 : text ? 8 : 32,start,stride,count);
            if (drawn)
            {
                PerformancePanel::ModelScope drawTime(PerformancePanel::ModelDraw, !text);
                drawn = SUCCEEDED(d->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, base, 0, vertices, first, triangles));
            }
            if (!drawn) state.Restore();
            if (!drawn && cycle) { if (env) Drop(envCycleVS); else Drop(cycleVS); }
            else if (!drawn && particles)
                Drop(particleVS);
            else if (!drawn && pages)
                Drop(glyphPagesPS);
            else if (!drawn && env)
                Drop(envPS);
            else if (!drawn && glow)
                Drop(equipmentPS);
            else if (!drawn && useTexture)
                Drop(textureSkinVS);
            else if (!drawn)
                enabled = false;
        }
        if (drawn)
        {
            if (bones && PerformancePanel::MeasuringModel())
                ++PerformancePanel::cpuGroups.ticks[useTexture ? PerformancePanel::PoseTexDraw : PerformancePanel::PoseConstDraw];
            if (!text && !particles)
                VertexPath::Current().Record(vertices * count, bones != NULL, false);
            ++(particles ? particleDraws : bones ? skinDraws : text ? glyphDraws : meshDraws);
            (particles ? particleItems : bones ? skinItems : text ? glyphItems : meshItems) += count;
        }
        return drawn;
    }
};

C_ASSERT(sizeof(SInstanceStream::Particle) == 104);
C_ASSERT(sizeof(SInstanceStream::Mesh) == 112);
C_ASSERT(sizeof(SInstanceStream::EnvMesh) == 140);
C_ASSERT(sizeof(SInstanceStream::Glyph) == 44);
C_ASSERT(sizeof(SInstanceStream::Glyph) * SInstanceStream::MAX_GLYPHS <= SInstanceStream::BUFFER_BYTES);
extern SInstanceStream g_instanceStream;

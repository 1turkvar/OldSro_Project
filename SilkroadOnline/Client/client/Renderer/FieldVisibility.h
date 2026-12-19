#pragma once
#include <windows.h>
#include <d3d9.h>
#include <d3dx9math.h>
#include <string.h>
#include <math.h>

class CIObject;
namespace FieldVisibility
{
    // Pick the corner with maximum signed distance. Equality touches the plane.
    inline bool Intersects(const D3DXPLANE* planes, const float* bounds)
    {
        for (int i = 0; i < 6; ++i)
        {
            const D3DXPLANE& p = planes[i];
            float distance = p.a * bounds[p.a < 0 ? 0 : 3] +
                             p.b * bounds[p.b < 0 ? 1 : 4] +
                             p.c * bounds[p.c < 0 ? 2 : 5] + p.d;
            if (distance < 0)
                return false;
        }
        return true;
    }

    inline float DistanceSquared(const float* box, const D3DXVECTOR3& eye)
    {
        float d = 0;
        for (int i = 0; i < 3; ++i)
        {
            float v = eye[i];
            float delta = v < box[i] ? box[i] - v : v > box[i+3] ? v - box[i+3] : 0;
            d += delta * delta;
        }
        return d;
    }

    // Keep the closest 400 units at full detail. Only delay a transition
    // towards a coarser mesh, never a transition back to a finer one.
    inline int Level(float distance2, int previous)
    {
        int level = 0;
        for (int i = 1; i <= 4; ++i)
        {
            float limit = 200.0f * (i + 1) + (previous < i ? 20.0f : 0.0f);
            if (!(distance2 >= limit * limit))
                break;
            level = i;
        }
        return level;
    }

    // Quantize the centre, padding the entire cell. A small movement can reuse
    // an outstanding query only while its original box encloses the new pose.
    inline bool ActorBounds(const float* pos, float body, float reach, const D3DXVECTOR3& eye, float* bounds)
    {
        const float extent = body * 1.25f + reach;
        if (!(body > 0 && reach >= 0 && extent <= 512))
            return false;
        for (int i=0; i<3; ++i)
        {
            if (!(pos[i] > -1000000 && pos[i] < 1000000))
                return false;
            float scaled = pos[i] * 0.125f;
            int icell = (int)scaled;
            if (scaled < (float)icell) --icell;
            float cell = (float)(icell * 8);
            bounds[i] = cell - extent;
            bounds[i+3] = cell + 8.0f + extent;
        }
        return DistanceSquared(bounds, eye) >= 80.0f * 80.0f;
    }

    // Queries run before any map objects, against terrain depth only.
    // Slots own their queries and a copy of the bounding box, never model pointers.
    template<int Size, int Limit, int Age>
    struct QueryPool
    {
        enum { Capacity = Size, Budget = Limit, Lifetime = Age };
        struct Slot
        {
            IDirect3DQuery9* query;
            DWORD key, seen, issued, owner, model;
            float bounds[6];
            bool pending, hidden;
            BYTE visibleStreak;

            DWORD Interval() const { return Lifetime << visibleStreak; }

            void Clear()
            {
                if (query) query->Release();
                memset(this, 0, sizeof(*this));
            }
        };
        Slot slots[Capacity];
        D3DMATRIX view, projection;
        D3DVIEWPORT9 viewport;
        DWORD region, frame;
        unsigned cursor;
        bool active, unsupported;

        void Release()
        {
            for (int i = 0; i < Capacity; ++i)
                slots[i].Clear();
            memset(this, 0, sizeof(*this));
        }

        bool Hidden(DWORD key, const float* bounds, DWORD owner = 0, DWORD model = 0)
        {
            if (!active || !key)
                return false;
            // A clipped near face can make a box look empty even when it covers the camera.
            // Require the padded volume to be strictly in front of the D3D near plane.
            float z = view._43;
            for (int j=0; j<3; ++j)
            {
                float axis = view.m[j][2];
                if (!(bounds[j] <= bounds[j+3])) return false;
                z += axis * (axis < 0 ? bounds[j+3]+2 : bounds[j]-2);
            }
            if (!(projection._33 > 0 && z * projection._33 + projection._43 > 0))
                return false;
            // Entity IDs are consecutive. Probe four slots and check both object and
            // compound-model identity. No borrowed pointer is dereferenced on later frames.
            const unsigned hash = (owner ? key : key >> 4) * 2654435761u;
            Slot* match = NULL;
            Slot* freeSlot = NULL;
            for (unsigned probe=0; probe<(owner ? 4u : 1u); ++probe)
            {
                Slot& candidate = slots[(hash + probe) % Capacity];
                if (candidate.key == key && candidate.owner == owner && candidate.model == model)
                {
                    match = &candidate;
                    break;
                }
                if (!freeSlot && (!candidate.key || frame-candidate.seen > 1))
                    freeSlot = &candidate;
            }
            if (!match && !freeSlot)
                return false;
            Slot& s = match ? *match : *freeSlot;
            if (!match || frame-s.seen > 1 || memcmp(s.bounds, bounds, sizeof(s.bounds)))
            {
                s.hidden = s.pending = false;
                s.visibleStreak = 0;
                s.issued = frame - Lifetime;
                s.key = key;
                s.owner = owner;
                s.model = model;
                memcpy(s.bounds, bounds, sizeof(s.bounds));
            }
            s.seen = frame;
            return s.hidden && !s.pending && frame - s.issued <= Lifetime;
        }

        static bool Prepare(IDirect3DDevice9* d)
        {
            const D3DMATRIX identity = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
            return SUCCEEDED(d->SetVertexShader(NULL)) && SUCCEEDED(d->SetPixelShader(NULL)) &&
                SUCCEEDED(d->SetFVF(D3DFVF_XYZ)) && SUCCEEDED(d->SetTransform(D3DTS_WORLD, &identity)) &&
                SUCCEEDED(d->SetRenderState(D3DRS_LIGHTING, FALSE)) &&
                SUCCEEDED(d->SetRenderState(D3DRS_FOGENABLE, FALSE)) &&
                SUCCEEDED(d->SetRenderState(D3DRS_ZENABLE, D3DZB_TRUE)) &&
                SUCCEEDED(d->SetRenderState(D3DRS_ZWRITEENABLE, FALSE)) &&
                SUCCEEDED(d->SetRenderState(D3DRS_ZFUNC, D3DCMP_LESSEQUAL)) &&
                SUCCEEDED(d->SetRenderState(D3DRS_COLORWRITEENABLE, 0)) &&
                SUCCEEDED(d->SetRenderState(D3DRS_STENCILENABLE, FALSE)) &&
                SUCCEEDED(d->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE)) &&
                SUCCEEDED(d->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE)) &&
                SUCCEEDED(d->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE)) &&
                SUCCEEDED(d->SetRenderState(D3DRS_CLIPPLANEENABLE, 0)) &&
                SUCCEEDED(d->SetRenderState(D3DRS_CLIPPING, TRUE)) &&
                SUCCEEDED(d->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID)) &&
                SUCCEEDED(d->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE)) &&
                SUCCEEDED(d->SetRenderState(D3DRS_DEPTHBIAS, 0)) &&
                SUCCEEDED(d->SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS, 0)) &&
                SUCCEEDED(d->SetRenderState(D3DRS_MULTISAMPLEMASK, 0xffffffff)) &&
                SUCCEEDED(d->SetTextureStageState(0,D3DTSS_COLOROP,D3DTOP_SELECTARG1)) &&
                SUCCEEDED(d->SetTextureStageState(0,D3DTSS_COLORARG1,D3DTA_DIFFUSE)) &&
                SUCCEEDED(d->SetTextureStageState(0,D3DTSS_ALPHAOP,D3DTOP_DISABLE)) &&
                SUCCEEDED(d->SetTextureStageState(1,D3DTSS_COLOROP,D3DTOP_DISABLE));
        }

        static bool Issue(IDirect3DDevice9* d, Slot& s)
        {
            static const WORD ix[] = {
                0,1,3,0,3,2, 4,6,7,4,7,5, 0,4,5,0,5,1,
                2,3,7,2,7,6, 0,2,6,0,6,4, 1,5,7,1,7,3
            };
            float v[8][3];
            for (int i = 0; i < 8; ++i)
                for (int j = 0; j < 3; ++j)
                    v[i][j] = (i & (1 << j)) ? s.bounds[j+3]+2 : s.bounds[j]-2;
            if (FAILED(s.query->Issue(D3DISSUE_BEGIN)))
                return false;
            HRESULT draw = d->DrawIndexedPrimitiveUP(D3DPT_TRIANGLELIST,0,8,12,ix,D3DFMT_INDEX16,v,12);
            HRESULT end = s.query->Issue(D3DISSUE_END);
            return SUCCEEDED(draw) && SUCCEEDED(end);
        }

        unsigned Begin(IDirect3DDevice9* d, DWORD now, DWORD area, bool enabled)
        {
            D3DMATRIX v, p;
            D3DVIEWPORT9 vp;
            if (!d || !enabled || unsupported || FAILED(d->GetViewport(&vp)) ||
                FAILED(d->GetTransform(D3DTS_VIEW,&v)) || FAILED(d->GetTransform(D3DTS_PROJECTION,&p)))
            {
                active = false;
                return 0;
            }
            bool same = active && now-frame == 1 && region == area &&
                !memcmp(&v,&view,sizeof(v)) && !memcmp(&p,&projection,sizeof(p)) &&
                !memcmp(&vp,&viewport,sizeof(vp));
            active = true;
            frame = now;
            region = area;
            if (!same)
            {
                view = v;
                projection = p;
                viewport = vp;
                for (int k=0; k<Capacity; ++k)
                {
                    slots[k].key = 0;
                    slots[k].visibleStreak = 0;
                    slots[k].issued = now - Lifetime;
                    slots[k].pending = slots[k].hidden = false;
                }
                return 0;
            }
            IDirect3DStateBlock9* saved = NULL;
            unsigned submitted = 0;
            unsigned resume = cursor;
            for (unsigned n=0; n<Capacity; ++n)
            {
                Slot& s = slots[cursor];
                cursor = (cursor + 1) % Capacity;
                if (!s.key || frame-s.seen != 1)
                    continue;
                if (s.pending)
                {
                    DWORD samples = 0;
                    HRESULT hr = s.query->GetData(&samples,sizeof(samples),0);
                    if (hr == S_FALSE && frame-s.issued <= 4)
                        continue;
                    if (hr != S_OK || frame-s.issued > 4)
                    {
                        s.Clear();
                        continue;
                    }
                    s.pending = false;
                    s.hidden = samples == 0;
                    // Only defer retesting visible objects. Hidden bounds keep the original expiry.
                    if (s.hidden)
                        s.visibleStreak = 0;
                    else if (s.visibleStreak < 4)
                        ++s.visibleStreak;
                }
                if (submitted == Budget || (s.query && frame-s.issued < s.Interval()))
                    continue;
                if (!s.query && FAILED(d->CreateQuery(D3DQUERYTYPE_OCCLUSION,&s.query)))
                {
                    unsupported = true;
                    active = false;
                    break;
                }
                if (!saved && (FAILED(d->CreateStateBlock(D3DSBT_ALL,&saved)) || !Prepare(d)))
                {
                    active = false;
                    break;
                }
                s.hidden = false;
                if (!Issue(d,s))
                {
                    s.Clear();
                    active = false;
                    break;
                }
                s.issued = frame;
                s.pending = true;
                ++submitted;
                resume = cursor;
            }
            cursor = resume;
            if (saved)
            {
                if (FAILED(saved->Apply()))
                    active = false;
                saved->Release();
            }
            return submitted;
        }
    };
    typedef QueryPool<96,12,12> Pool;
    typedef QueryPool<256,16,16> ActorPool;
    extern Pool terrain;
    extern ActorPool actors;
    inline bool& Paused()
    {
        static bool paused = false;
        return paused;
    }
    inline void SetPaused(bool pause, bool reset = false)
    {
        if (reset || Paused() != pause)
        {
            terrain.active = actors.active = false;
            Paused() = pause;
        }
    }

    // Render-thread scope. Leave the A/B switch and world options untouched.
    inline bool& IntroActive()
    {
        static bool active = false;
        return active;
    }

    class IntroScope
    {
        bool previous;
        IntroScope(const IntroScope&);
        IntroScope& operator=(const IntroScope&);
    public:
        IntroScope() : previous(IntroActive())
        {
            IntroActive() = true;
            terrain.active = actors.active = false;
        }
        ~IntroScope() { IntroActive() = previous; }
    };

    inline bool AllowQueries() { return !IntroActive() && !Paused(); }
    inline bool KeepLargeScenery(bool reflection) { return IntroActive() && !reflection; }

    struct Counters
    {
        DWORD terrainQueries, terrainHidden, actorQueries, candidates, users, mobs, equipment;
    };
    extern Counters totals;
    extern const void* current;
    bool HideActorModel(::CIObject* object);
}

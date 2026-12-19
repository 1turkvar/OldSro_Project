#pragma once
#include <d3d9.h>

// Model submissions on the render thread. Vertex counts are submitted ranges,
// not post-transform cache misses. CPU cloth work is measured separately.
namespace VertexPath
{
    inline DWORD Preferred(DWORD flags, D3DDEVTYPE type, const D3DCAPS9& caps)
    {
        if (!(flags & D3DCREATE_MIXED_VERTEXPROCESSING) || type != D3DDEVTYPE_HAL ||
            !(caps.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT) ||
            caps.VertexShaderVersion < D3DVS_VERSION(3,0) || caps.MaxVertexShaderConst < 256)
            return flags;
        return (flags & ~D3DCREATE_MIXED_VERTEXPROCESSING) | D3DCREATE_HARDWARE_VERTEXPROCESSING;
    }

    struct Stats
    {
        unsigned hwDraw, swDraw, hwVertices, swVertices, hwSkin, swSkin, cloth, switches, failures, gpuCloth, clothDraws, keyHit, keyMiss;
    };

    struct State
    {
        Stats totals;
        DWORD flags;
        bool software;

        void Init(IDirect3DDevice9* device, DWORD creation)
        {
            flags = creation;
            software = (flags & D3DCREATE_SOFTWARE_VERTEXPROCESSING) != 0;
            if (flags & D3DCREATE_MIXED_VERTEXPROCESSING)
                software = device->GetSoftwareVertexProcessing() != FALSE;
        }

        const char* Mode() const
        {
            if (flags & D3DCREATE_HARDWARE_VERTEXPROCESSING) return "HW";
            if (flags & D3DCREATE_MIXED_VERTEXPROCESSING) return "MIX";
            return flags & D3DCREATE_SOFTWARE_VERTEXPROCESSING ? "SW" : "NA";
        }

        void Select(IDirect3DDevice9* device, bool wantSoftware, DWORD& cached)
        {
            if ((flags & D3DCREATE_MIXED_VERTEXPROCESSING) &&
                (cached != (DWORD)wantSoftware || software != wantSoftware))
            {
                if (SUCCEEDED(device->SetSoftwareVertexProcessing(wantSoftware)))
                {
                    if (software != wantSoftware) ++totals.switches;
                    software = wantSoftware;
                }
                else
                {
                    ++totals.failures;
                    software = device->GetSoftwareVertexProcessing() != FALSE;
                }
            }
            cached = software ? TRUE : FALSE;
        }

        void Record(unsigned vertices, bool skin, bool sw)
        {
            ++(sw ? totals.swDraw : totals.hwDraw);
            (sw ? totals.swVertices : totals.hwVertices) += vertices;
            if (skin) ++(sw ? totals.swSkin : totals.hwSkin);
        }
    };

    inline State& Current()
    {
        static State state = {0};
        return state;
    }
}

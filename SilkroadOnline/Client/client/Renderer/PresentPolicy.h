#pragma once
#include <d3d9.h>

namespace PresentPolicy
{
    enum Mode { Auto, Sync, ExtraBuffer };

    // Reset can rewrite its in/out parameters. Query only at creation and reset.
    inline bool ReadBack(IDirect3DDevice9* device, D3DPRESENT_PARAMETERS& pp)
    {
        IDirect3DSwapChain9* chain = NULL;
        if (!device || FAILED(device->GetSwapChain(0, &chain)))
            return false;
        D3DPRESENT_PARAMETERS actual;
        HRESULT hr = chain->GetPresentParameters(&actual);
        chain->Release();
        if (FAILED(hr))
            return false;
        pp.BackBufferCount = actual.BackBufferCount;
        pp.PresentationInterval = actual.PresentationInterval;
        return true;
    }

    inline Mode Preference()
    {
        char value[16];
        DWORD size = GetEnvironmentVariableA("OLDSRO_PRESENT", value, sizeof(value));
        if (size && size < sizeof(value))
        {
            if (!lstrcmpiA(value, "sync")) return Sync;
            if (!lstrcmpiA(value, "extra")) return ExtraBuffer;
        }
        return Auto;
    }

    inline UINT InitialInterval(UINT caps, Mode mode)
    {
        UINT preferred = mode == Sync ? D3DPRESENT_INTERVAL_ONE : D3DPRESENT_INTERVAL_IMMEDIATE;
        return (caps & preferred) ? preferred : D3DPRESENT_INTERVAL_DEFAULT;
    }

    inline UINT Buffers(const D3DPRESENT_PARAMETERS& pp, Mode mode)
    {
        return mode == ExtraBuffer && pp.PresentationInterval == D3DPRESENT_INTERVAL_IMMEDIATE &&
               pp.MultiSampleType == D3DMULTISAMPLE_NONE && pp.SwapEffect == D3DSWAPEFFECT_DISCARD ? 2 : 1;
    }

    inline bool RetrySingle(HRESULT hr, D3DPRESENT_PARAMETERS& requested)
    {
        if (requested.BackBufferCount != 2 || (hr != D3DERR_OUTOFVIDEOMEMORY &&
            hr != E_OUTOFMEMORY && hr != D3DERR_INVALIDCALL && hr != D3DERR_NOTAVAILABLE))
            return false;
        requested.BackBufferCount = 1;
        return true;
    }
}

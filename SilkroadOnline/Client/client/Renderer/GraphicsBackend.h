#pragma once
#include <windows.h>
#include <d3d9.h>
#include <string.h>

namespace GraphicsBackend
{
    enum { Row = 14, Independent = 2 };
    const wchar_t Label[] = L"DirectX (yeniden ba\u015flat)";
    const wchar_t Native[] = L"D3D9";
    const wchar_t Experimental[] = L"D3D9On12 (deneysel)";
    // Windows SDK 10.0.26100.0 d3d9on12.h ABI. The VC8 SDK predates this optional export.
    struct Args
    {
        BOOL enable;
        IUnknown* device;
        IUnknown* queues[2];
        UINT count;
        UINT nodeMask;
    };
    typedef IDirect3D9* (WINAPI *CreateOn12)(UINT, Args*, UINT);

    inline CreateOn12 Factory()
    {
        // The executable already imports Direct3DCreate9 from this module.
        HMODULE dll = GetModuleHandleA("d3d9.dll");
        return dll ? reinterpret_cast<CreateOn12>(GetProcAddress(dll, "Direct3DCreate9On12")) : NULL;
    }

    inline IDirect3D9* Create(bool on12)
    {
        if (!on12)
            return Direct3DCreate9(D3D_SDK_VERSION);
        CreateOn12 create = Factory();
        Args args = { TRUE, NULL, { NULL, NULL }, 0, 0 };
        return create ? create(D3D_SDK_VERSION, &args, 1) : NULL;
    }

    inline bool IsOn12(IDirect3DDevice9* device)
    {
        // IID_IDirect3DDevice9On12, queried on the actual device, not the factory.
        const GUID iid = { 0xe7fda234, 0xb589, 0x4049, {0x94,0x0d,0x88,0x78,0x97,0x75,0x31,0xc8} };
        IUnknown* bridge = NULL;
        if (!device || FAILED(device->QueryInterface(iid, (void**)&bridge)))
            return false;
        bridge->Release();
        return true;
    }

    inline bool ConfigPath(char* path)
    {
        DWORD length = GetModuleFileNameA(NULL, path, MAX_PATH);
        if (!length || length >= MAX_PATH)
            return false;
        char* slash = strrchr(path, '\\');
        const char suffix[] = "\\Setting\\Graphics.ini";
        if (!slash || slash - path + sizeof(suffix) > MAX_PATH)
            return false;
        memcpy(slash, suffix, sizeof(suffix));
        return true;
    }

    inline bool Requested()
    {
        char path[MAX_PATH], value[32];
        if (!ConfigPath(path))
            return false;
        GetPrivateProfileStringA("Graphics", "Renderer", "D3D9", value, sizeof(value), path);
        return !lstrcmpiA(value, "D3D9On12");
    }

    inline bool Save(bool on12)
    {
        char path[MAX_PATH];
        if (!ConfigPath(path))
            return false;
        char* slash = strrchr(path, '\\');
        *slash = 0;
        if (!CreateDirectoryA(path, NULL) && GetLastError() != ERROR_ALREADY_EXISTS)
            return false;
        *slash = '\\';
        return WritePrivateProfileStringA("Graphics", "Renderer", on12 ? "D3D9On12" : "D3D9", path) != FALSE;
    }

    inline void Apply(int selection)
    {
        if (selection != 0 && selection != 1)
            return;
        const bool on12 = selection == 1;
        if (on12 == Requested())
            return;
        if (!Save(on12))
            MessageBoxW(NULL, L"Setting\\Graphics.ini kaydedilemedi.", L"DirectX", MB_ICONWARNING);
        else
            MessageBoxW(NULL, L"DirectX se\u00e7imi oyun yeniden ba\u015flat\u0131ld\u0131\u011f\u0131nda uygulanacak.",
                        L"DirectX", MB_ICONINFORMATION);
    }
}

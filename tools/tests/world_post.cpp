// Offscreen D3D9 regression. No client data files, network, or Present call.
#include <windows.h>
#include <stdio.h>
#include "../../SilkroadOnline/Client/client/Core/SDisplayConfig.h"
#include <stdlib.h>
#include <d3d9.h>
#include "../../SilkroadOnline/Client/client/Renderer/GraphicsBackend.h"
#include <d3dx9math.h>
#include "../../SilkroadOnline/Client/client/Renderer/WorldLabels.h"

// Only the two matrices participate in the cache key. No game window is needed.
struct SGFXCamera
{
    D3DXMATRIX matView;
    D3DXMATRIX matProj;
};

#define CHECK(x) do { if (!(x)) { printf("FAIL line %d: %s\n", __LINE__, #x); exit(1); } } while (0)
#define OK(x) do { HRESULT hr = (x); if (FAILED(hr)) { printf("FAIL line %d: %08X\n", __LINE__, hr); exit(2); } } while (0)

template<class T> void ReleaseAndClear(T*& p)
{
    if (p) p->Release();
    p = NULL;
}

D3DCAPS9 g_d3dCaps;
float g_fBackBufferWidth = 320, g_fBackBufferHeight = 180;

// No pending engine state in this standalone device. A failed state restore is a test failure.
struct StateCache
{
    void FlushRenderStates() {}
    void ResetCachedStates() { CHECK(false); }
    void SetRenderState(int, int) {}
    IDirect3DVertexShader9* m_pVertexShader;
} g_RStateMgr;

#include "WorldPost.inl"

static void CheckWaterHistory()
{
    SGFXCamera camera;
    memset(&camera, 0, sizeof(camera));
    SWaterHistory history;
    memset(&history, 0, sizeof(history));
    history.time = 100;
    history.draw = 7;
    history.region = 4;
    history.height = 12;
    CHECK(!history.Reuse(8, 125, 4, 12, false, camera));
    history.valid = true;
    CHECK(history.Reuse(8, 140, 4, 12, false, camera));
    CHECK(!history.Reuse(9, 125, 4, 12, false, camera));
    CHECK(!history.Reuse(8, 141, 4, 12, false, camera));
    CHECK(!history.Reuse(8, 120, 5, 12, false, camera));
    CHECK(!history.Reuse(8, 120, 4, 13, false, camera));
    CHECK(!history.Reuse(8, 120, 4, 12, true, camera));
    history.enhanced = true;
    CHECK(history.Reuse(10, 140, 4, 12, false, camera));
    CHECK(!history.Reuse(11, 120, 4, 12, false, camera));
    CHECK(!history.Reuse(10, 141, 4, 12, false, camera));
    CHECK(!history.Reuse(7, 100, 4, 12, false, camera));
    for (int profile=0; profile<2; ++profile)
    {
        history.enhanced = profile != 0;
        history.valid = false;
        int draws = 0;
        for (DWORD frame=0; frame<120; ++frame)
        {
            if (!history.Reuse(frame,frame*10,4,12,false,camera))
            {
                history.valid = true;
                history.time = frame*10;
                history.draw = frame;
                ++draws;
            }
        }
        CHECK(draws == (profile ? 30 : 60));
        printf("Static 120 frames at 10 ms: enhanced=%d reflections=%d\n",profile,draws);
    }
    history.time = 100;
    history.draw = 7;
    camera.matView._41 = 1;
    CHECK(!history.Reuse(8, 120, 4, 12, false, camera));
    camera.matView._41 = 0;
    camera.matProj._11 = 2;
    CHECK(!history.Reuse(8, 120, 4, 12, false, camera));
}

static void CheckLabelQueue()
{
    WorldLabels::Queue q = {0};
    CHECK(!q.Add(1,&q,false));
    q.Begin(true);
    CHECK(!q.Add(0,&q,false) && !q.Add(1,&q,true));
    for (unsigned i=1;i<=q.Capacity;++i) CHECK(q.Add(i,&q,false));
    CHECK(!q.Add(1,&q,false));
    CHECK(q.End()==q.Capacity && !q.Add(1,&q,false));
    CHECK(q.items[0].identity==&q && q.items[1].id==2 && !q.End());
}

static void DrawLabelProbe(IDirect3DDevice9* d)
{
    IDirect3DStateBlock9* saved=NULL;
    OK(d->CreateStateBlock(D3DSBT_ALL,&saved));
    OK(d->SetFVF(D3DFVF_XYZRHW|D3DFVF_DIFFUSE));
    OK(d->SetTextureStageState(0,D3DTSS_COLOROP,D3DTOP_SELECTARG1));
    OK(d->SetTextureStageState(0,D3DTSS_COLORARG1,D3DTA_DIFFUSE));
    OK(d->SetRenderState(D3DRS_CULLMODE,D3DCULL_NONE));
    OK(d->SetRenderState(D3DRS_ZWRITEENABLE,TRUE));
    OK(d->SetRenderState(D3DRS_ZENABLE,FALSE));
    OK(d->SetRenderState(D3DRS_ZFUNC,D3DCMP_NEVER));
    OK(d->SetRenderState(D3DRS_ALPHATESTENABLE,TRUE));
    OK(d->SetRenderState(D3DRS_ALPHAFUNC,D3DCMP_NEVER));
    struct Vertex { float x,y,z,w; DWORD color; };
    Vertex line[]={{249.5f,89.5f,.5f,1,0xffffffff},{269.5f,89.5f,.5f,1,0xffffffff},
                   {269.5f,90.5f,.5f,1,0xffffffff},{249.5f,90.5f,.5f,1,0xffffffff}};
    {
        WorldLabels::LabelStates<IDirect3DDevice9> labels(*d);
        OK(d->DrawPrimitiveUP(D3DPT_TRIANGLEFAN,2,line,sizeof(Vertex)));
    }
    DWORD value;
    OK(d->GetRenderState(D3DRS_ZWRITEENABLE,&value)); CHECK(value);
    OK(d->GetRenderState(D3DRS_ZENABLE,&value)); CHECK(!value);
    OK(d->GetRenderState(D3DRS_ZFUNC,&value)); CHECK(value==D3DCMP_NEVER);
    OK(d->GetRenderState(D3DRS_ALPHATESTENABLE,&value)); CHECK(value);
    OK(saved->Apply());
    saved->Release();
}

static void CheckPixels(IDirect3DSurface9* read, int mode)
{
    D3DLOCKED_RECT lock;
    OK(read->LockRect(&lock, NULL, D3DLOCK_READONLY));
    int mixed = 0;
    for (int y = 10; y < 170; ++y)
    {
        DWORD* row = (DWORD*)((BYTE*)lock.pBits + y * lock.Pitch);
        for (int x = 27 + y/2; x <= 33 + y/2; ++x)
        {
            int c = row[x] & 255;
            if (c > 0 && c < 255) ++mixed;
        }
    }
    DWORD* row = (DWORD*)((BYTE*)lock.pBits + 90 * lock.Pitch);
    for (int x=250;x<270;++x) CHECK((row[x]&255)==(x<260?255:0));
    CHECK(!(((DWORD*)((BYTE*)lock.pBits + 89 * lock.Pitch))[255]&255));
    int halo = row[182] & 255;
    printf("mode=%d mixed=%d halo=%d\n", mode, mixed, halo);
    CHECK((row[135] & 255) == 255 && (row[302] & 255) == 0);
    CHECK((mode & 2) ? halo > 0 : halo == 0);
    if (mode < 2) CHECK(mode ? mixed > 0 : mixed == 0);
    OK(read->UnlockRect());
}

static IDirect3DTexture9* Target(IDirect3DDevice9* d, UINT width, UINT height)
{
    IDirect3DTexture9* t = NULL;
    OK(d->CreateTexture(width, height, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &t, NULL));
    return t;
}

static void CheckPasses(IDirect3DDevice9* d, bool ultra = false)
{
    s_post.Init(d, true, ultra);
    CHECK(!ultra || s_post.fxaa);
    CHECK(s_post.composite && s_post.bright && s_post.blur);
    CHECK(s_post.smallWidth == (ultra ? 160 : 80) && s_post.smallHeight == (ultra ? 90 : 45));
    printf("Ultra=%u bloom=%ux%u FXAA=%u\n",ultra,s_post.smallWidth,s_post.smallHeight,s_post.fxaa);
    IDirect3DTexture9* scene = Target(d, 320, 180);
    IDirect3DTexture9* a = Target(d, s_post.smallWidth, s_post.smallHeight);
    IDirect3DTexture9* b = Target(d, s_post.smallWidth, s_post.smallHeight);
    const UINT size = ultra ? 1024 : (GraphicsBackend::IsOn12(d) ? 640 : 512);
    IDirect3DTexture9* water = NULL;
    IDirect3DSurface9 *depth, *z, *mirror, *out, *input, *read;
    OK(d->GetDepthStencilSurface(&depth));
    z = NULL;
    CHECK(CreateReflectionPair(d, size, water, z));
    CHECK(!CreateReflectionPair(d, 0, water, z));
    OK(water->GetSurfaceLevel(0, &mirror));
    D3DSURFACE_DESC colorDesc, depthDesc;
    OK(mirror->GetDesc(&colorDesc));
    OK(z->GetDesc(&depthDesc));
    CHECK(colorDesc.Width == size && colorDesc.Height == size &&
          depthDesc.Width == size && depthDesc.Height == size);
    printf("Reflection color and depth %ux%u\n",size,size);
    OK(d->GetRenderTarget(0, &out));
    OK(scene->GetSurfaceLevel(0, &input));
    OK(d->CreateOffscreenPlainSurface(320, 180, D3DFMT_X8R8G8B8, D3DPOOL_SYSTEMMEM, &read, NULL));
    OK(d->GetViewport(&s_post.viewport));
    for (int mode = 0; mode < 4; ++mode)
    {
        OK(d->SetRenderTarget(0, input));
        OK(d->BeginScene());
        OK(d->SetDepthStencilSurface(NULL));
        OK(d->SetRenderTarget(0, mirror));
        OK(d->SetDepthStencilSurface(z));
        OK(d->Clear(0, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0xff008080, 1, 0));
        OK(d->SetDepthStencilSurface(NULL));
        OK(d->SetRenderTarget(0, input));
        OK(d->SetDepthStencilSurface(depth));
        OK(d->Clear(0, NULL, D3DCLEAR_TARGET, 0xff000000, 1, 0));
        // Slanted left edge for FXAA, vertical right edge for bloom.
        for (int y = 0; y < 180; ++y)
        {
            D3DRECT r = {30 + y/2, y, 180, y + 1};
            OK(d->Clear(1, &r, D3DCLEAR_TARGET, 0xffffffff, 1, 0));
        }
        OK(d->Clear(0,NULL,D3DCLEAR_ZBUFFER,0,1,0));
        D3DRECT occluder={260,80,280,100};
        OK(d->Clear(1,&occluder,D3DCLEAR_ZBUFFER,0,.25f,0));
        s_post.fxaa = (mode & 1) != 0;
        s_post.cas = 0;
        s_post.vibrance = 0;
        s_post.tonemap = 0;
        s_post.deband = false;
        s_post.drawCalls = 0;
        s_post.Finish(d, out, scene, a, b, (mode & 2) != 0, 40, 198);
        CHECK(s_post.drawCalls == ((mode & 2) ? 4u : 1u));
        DrawLabelProbe(d);
        OK(d->EndScene());
        IDirect3DSurface9* restored = NULL;
        OK(d->GetDepthStencilSurface(&restored));
        CHECK(restored == depth);
        restored->Release();
        OK(d->GetRenderTarget(0, &restored));
        CHECK(restored == out);
        restored->Release();
        IDirect3DPixelShader9* ps = NULL;
        OK(d->GetPixelShader(&ps));
        CHECK(!ps);
        OK(d->GetRenderTargetData(out, read));
        CheckPixels(read, mode);
    }
    mirror->Release();
    water->Release();
    z->Release();
    depth->Release();
    input->Release();
    read->Release();
    out->Release();
    a->Release();
    b->Release();
    scene->Release();
    s_post.Release();
}

int main(int argc, char** argv)
{
    SDisplayConfig profile = {0};
    profile.custom.abEntry[5] = 1;
    profile.ApplyPreset(SDisplayConfig::PRESET_HIGH);
    SDisplayQuality high = profile.current;
    profile.ApplyPreset(SDisplayConfig::PRESET_ULTRA);
    CHECK(profile.byPreset == 5 && !memcmp(&profile.current,&high,sizeof(high)));
    profile.ApplyPreset(SDisplayConfig::PRESET_CUSTOM);
    CHECK(profile.byPreset == 4 && profile.current.abEntry[5] == 1);
    CheckLabelQueue();
    CheckWaterHistory();
    const bool on12 = argc == 2 && !strcmp(argv[1], "--on12");
    CHECK(argc == 1 || on12);
    IDirect3D9* api = GraphicsBackend::Create(on12);
    CHECK(api);
    D3DADAPTER_IDENTIFIER9 ident;
    OK(api->GetAdapterIdentifier(0, 0, &ident));
    printf("%s\n", ident.Description);
    D3DPRESENT_PARAMETERS pp = {0};
    pp.Windowed = TRUE;
    pp.SwapEffect = D3DSWAPEFFECT_DISCARD;
    pp.BackBufferWidth = 320;
    pp.BackBufferHeight = 180;
    pp.BackBufferFormat = D3DFMT_X8R8G8B8;
    pp.hDeviceWindow = CreateWindowA("STATIC", "Offscreen", WS_POPUP, 0, 0, 320, 180,
                                    NULL, NULL, GetModuleHandle(NULL), NULL);
    CHECK(pp.hDeviceWindow);
    pp.EnableAutoDepthStencil = TRUE;
    pp.AutoDepthStencilFormat = D3DFMT_D16;
    IDirect3DDevice9* d = NULL;
    OK(api->CreateDevice(0, D3DDEVTYPE_HAL, pp.hDeviceWindow,
                         D3DCREATE_MIXED_VERTEXPROCESSING | D3DCREATE_MULTITHREADED, &pp, &d));
    OK(d->GetDeviceCaps(&g_d3dCaps));
    const bool active = GraphicsBackend::IsOn12(d);
    CHECK(!on12 || active);
    printf("Renderer requested=%s active=%s\n", on12 ? "D3D9On12" : "D3D9", active ? "D3D9On12" : "D3D9");
    CheckPasses(d);
    CheckPasses(d,true);
    struct TestSlot { IDirect3DTexture9* pTexture; };
    TestSlot slots[10] = {0};
    UINT size = 128;
    for (int pass=0;pass<3;++pass) {
        size=ConfigureShadows(d, slots, 10, size, pass==1);
        CHECK(size==(pass==1 ? 512u : 128u));
        for (int i=0;i<10;++i) {
            D3DSURFACE_DESC desc;
            CHECK(slots[i].pTexture);
            OK(slots[i].pTexture->GetLevelDesc(0,&desc));
            CHECK(desc.Width==size && desc.Height==size);
        }
        printf("Shadow targets 10 x %ux%u\n",size,size);
    }
    ConfigureShadows(NULL, slots, 10, size, false);
    for (int i=0;i<10;++i) CHECK(!slots[i].pTexture);
    OK(d->Reset(&pp));
    CHECK(GraphicsBackend::IsOn12(d) == active);
    CheckPasses(d);
    CheckPasses(d,true);
    g_fBackBufferWidth = 3840;
    g_fBackBufferHeight = 2160;
    s_post.Init(d, true);
    CHECK(s_post.smallWidth == 640 && s_post.smallHeight == 360);
    s_post.Init(d, true, true);
    CHECK(s_post.smallWidth == 1920 && s_post.smallHeight == 1080);
    g_fBackBufferWidth = 3440;
    g_fBackBufferHeight = 1440;
    s_post.Init(d, true);
    CHECK(s_post.smallWidth == 640 && s_post.smallHeight == 268);
    g_d3dCaps.PixelShaderVersion = D3DPS_VERSION(2, 0);
    s_post.Init(d, true);
    CHECK(!s_post.composite && !s_post.bright && !s_post.blur);
    s_post.Release();
    d->Release();
    api->Release();
    DestroyWindow(pp.hDeviceWindow);
    puts("PASS water cache, post passes, reset, target sizes and PS2 selection");
    return 0;
}

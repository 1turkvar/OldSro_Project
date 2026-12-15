// D3D9 hardware regression. Draw to a hidden backbuffer and compare against individual fans.
#include <stdio.h>
#include <stdlib.h>
#include "InstanceStream.h"

#define CHECK(x) do { if (!(x)) { printf("FAIL line %d: %s\n", __LINE__, #x); exit(1); } } while (0)
#define OK(x) do { HRESULT hr = (x); if (FAILED(hr)) { printf("FAIL line %d: %08X\n", __LINE__, hr); exit(2); } } while (0)

enum { WIDTH = 320, HEIGHT = 180, LABELS = 80, QUADS = 20 };
SInstanceStream g_instanceStream = {0};
static DWORD pixels[WIDTH * HEIGHT];
static IDirect3DDevice9* d;

static void Read(bool compare)
{
    IDirect3DSurface9 *back, *system;
    OK(d->GetRenderTarget(0, &back));
    OK(d->CreateOffscreenPlainSurface(WIDTH, HEIGHT, D3DFMT_X8R8G8B8, D3DPOOL_SYSTEMMEM, &system, NULL));
    OK(d->GetRenderTargetData(back, system));
    D3DLOCKED_RECT lock;
    OK(system->LockRect(&lock, NULL, D3DLOCK_READONLY));
    unsigned different = 0, lit = 0;
    for (int y = 0; y < HEIGHT; ++y)
    {
        DWORD* row = (DWORD*)((BYTE*)lock.pBits + y * lock.Pitch);
        for (int x = 0; x < WIDTH; ++x)
        {
            DWORD color = row[x] & 0xFFFFFF;
            DWORD& reference = pixels[y * WIDTH + x];
            if (compare && reference != color) ++different;
            reference = color;
            if (color) ++lit;
        }
    }
    OK(system->UnlockRect());
    system->Release();
    back->Release();
    printf("lit=%u changed=%u\n", lit, different);
    CHECK(lit && !different);
}

static void CheckState()
{
    UINT f;
    OK(d->GetStreamSourceFreq(0, &f)); CHECK(f == 1);
    OK(d->GetStreamSourceFreq(1, &f)); CHECK(f == 1);
    IDirect3DVertexShader9* vs;
    OK(d->GetVertexShader(&vs)); CHECK(!vs);
    IDirect3DVertexBuffer9* stream;
    UINT stride, offset;
    OK(d->GetStreamSource(1, &stream, &offset, &stride)); CHECK(!stream);
    IDirect3DIndexBuffer9* ib;
    OK(d->GetIndices(&ib)); CHECK(!ib);
}

struct Vertex { float x,y,z,rhw,u,v; };
static void Labels(bool gpu)
{
    const float mode[] = {2.0f/WIDTH, -2.0f/HEIGHT, 0.5f, 0};
    OK(d->Clear(0,NULL,D3DCLEAR_TARGET,0xff000000,1,0));
    OK(d->BeginScene());
    for (int label = 0; label < LABELS; ++label)
    {
        SInstanceStream::Glyph run[QUADS];
        for (int i = 0; i < QUADS; ++i)
        {
            const bool shadow = !(i & 1);
            float x = (label%5)*64 + i/2*6 + shadow - 0.5f;
            float y = (label/5)*11 + shadow - 0.5f;
            DWORD color = shadow ? 0xA0000000 : 0xD0FFB080;
            if (gpu)
            {
                SInstanceStream::Glyph glyph = {{x,y,x+7,y+9},{0,0,1,1},color};
                run[i] = glyph;
            }
            else
            {
                const Vertex quad[] = {{x,y,.5f,.1f,0,0},{x+7,y,.5f,.1f,1,0},
                                       {x+7,y+9,.5f,.1f,1,1},{x,y+9,.5f,.1f,0,1}};
                OK(d->SetRenderState(D3DRS_TEXTUREFACTOR,color));
                OK(d->DrawPrimitiveUP(D3DPT_TRIANGLEFAN,2,quad,sizeof(Vertex)));
            }
        }
        if (gpu)
            CHECK(g_instanceStream.Draw(d,run,QUADS,mode,g_instanceStream.quad,
                                        g_instanceStream.indices,0,4,0,2,true));
    }
    OK(d->EndScene());
}

static void CheckMesh()
{
    const float points[][8] = {
        {0,0,0,0,0,1,0,0},{1,0,0,0,0,1,1,0},{1,1,0,0,0,1,1,1},{0,1,0,0,0,1,0,1}
    };
    IDirect3DVertexBuffer9* vb;
    OK(d->CreateVertexBuffer(sizeof(points), D3DUSAGE_WRITEONLY, 0, D3DPOOL_DEFAULT, &vb, NULL));
    void* data;
    OK(vb->Lock(0,0,&data,0));
    memcpy(data,points,sizeof(points));
    OK(vb->Unlock());
    SInstanceStream::Mesh batch[3] = {0};
    for (int i = 0; i < 3; ++i)
    {
        batch[i].wvp[0] = 0.25f;
        batch[i].wvp[3] = -0.75f + 0.5f*i;
        batch[i].wvp[5] = -0.5f;
        batch[i].wvp[7] = 0.25f;
        batch[i].wvp[11] = 0.5f;
        batch[i].wvp[15] = 1;
        batch[i].ambient[i] = 1;
        batch[i].viewZ[3] = (float)i;
    }
    float mode[4] = {0};
    float fog[4] = {0,2,0.5f,0};
    OK(d->SetVertexShaderConstantF(16,fog,1));
    OK(d->SetTexture(0,NULL));
    OK(d->SetTextureStageState(0,D3DTSS_COLOROP,D3DTOP_SELECTARG1));
    OK(d->SetTextureStageState(0,D3DTSS_COLORARG1,D3DTA_DIFFUSE));
    OK(d->SetTextureStageState(0,D3DTSS_ALPHAOP,D3DTOP_DISABLE));
    OK(d->SetRenderState(D3DRS_ALPHABLENDENABLE,FALSE));
    OK(d->SetRenderState(D3DRS_FOGCOLOR,0));
    for (int pass = 0; pass < 2; ++pass)
    {
        OK(d->SetRenderState(D3DRS_FOGENABLE,pass));
        OK(d->Clear(0,NULL,D3DCLEAR_TARGET,0,1,0));
        OK(d->BeginScene());
        CHECK(!g_instanceStream.Draw(d,batch,1,mode,vb,g_instanceStream.indices,0,4,0,2,false));
        CHECK(!g_instanceStream.Draw(d,batch,129,mode,vb,g_instanceStream.indices,0,4,0,2,false));
        CHECK(g_instanceStream.Draw(d,batch,3,mode,vb,g_instanceStream.indices,0,4,0,2,false));
        OK(d->EndScene());
        CheckState();
        Read(false);
        DWORD* row = pixels + 90 * WIDTH;
        printf("mesh %06X %06X %06X\n",row[60],row[140],row[220]);
        CHECK(row[60] == 0xff0000);
        CHECK(pass ? (row[140] == 0x008000 || row[140] == 0x007f00) : row[140] == 0x00ff00);
        CHECK(row[220] == (pass ? 0 : 255));
    }
    vb->Release();
}

static void Run()
{
    g_instanceStream.Init(d);
    CHECK(g_instanceStream.enabled);
    IDirect3DTexture9* tex;
    OK(d->CreateTexture(8,8,1,0,D3DFMT_A8R8G8B8,D3DPOOL_MANAGED,&tex,NULL));
    D3DLOCKED_RECT lock;
    OK(tex->LockRect(0,&lock,NULL,0));
    for (int y=0; y<8; ++y)
        for (int x=0; x<8; ++x)
            ((DWORD*)((BYTE*)lock.pBits + y*lock.Pitch))[x] = (x+y)%3 ? 0xffffffff : 0x30ffffff;
    OK(tex->UnlockRect(0));
    OK(d->SetTexture(0,tex));
    OK(d->SetRenderState(D3DRS_LIGHTING,FALSE));
    OK(d->SetRenderState(D3DRS_ZENABLE,FALSE));
    OK(d->SetRenderState(D3DRS_CULLMODE,D3DCULL_NONE));
    OK(d->SetRenderState(D3DRS_ALPHABLENDENABLE,TRUE));
    OK(d->SetRenderState(D3DRS_SRCBLEND,D3DBLEND_SRCALPHA));
    OK(d->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_INVSRCALPHA));
    OK(d->SetFVF(D3DFVF_XYZRHW | D3DFVF_TEX1));
    OK(d->SetTextureStageState(0,D3DTSS_COLOROP,D3DTOP_MODULATE));
    OK(d->SetTextureStageState(0,D3DTSS_ALPHAOP,D3DTOP_MODULATE));
    for (int pass=0; pass<2; ++pass)
    {
        DWORD arg = pass ? D3DTA_DIFFUSE : D3DTA_TFACTOR;
        OK(d->SetTextureStageState(0,D3DTSS_COLORARG2,arg));
        OK(d->SetTextureStageState(0,D3DTSS_ALPHAARG2,arg));
        Labels(pass != 0);
        CheckState();
        Read(pass != 0);
    }
    CHECK(g_instanceStream.glyphItems == LABELS*QUADS && g_instanceStream.glyphDraws == LABELS);
    printf("label quads=%lu draws=%lu\n",g_instanceStream.glyphItems,g_instanceStream.glyphDraws);
    CheckMesh();
    tex->Release();
    g_instanceStream.Release();
}

int main()
{
    IDirect3D9* api = Direct3DCreate9(D3D_SDK_VERSION);
    CHECK(api);
    D3DADAPTER_IDENTIFIER9 id;
    OK(api->GetAdapterIdentifier(0,0,&id));
    puts(id.Description);
    D3DPRESENT_PARAMETERS pp = {0};
    pp.Windowed = TRUE;
    pp.SwapEffect = D3DSWAPEFFECT_DISCARD;
    pp.BackBufferWidth = WIDTH;
    pp.BackBufferHeight = HEIGHT;
    pp.BackBufferFormat = D3DFMT_X8R8G8B8;
    pp.hDeviceWindow = CreateWindowA("STATIC","Offscreen",WS_POPUP,0,0,WIDTH,HEIGHT,NULL,NULL,GetModuleHandle(NULL),NULL);
    CHECK(pp.hDeviceWindow);
    OK(api->CreateDevice(0,D3DDEVTYPE_HAL,pp.hDeviceWindow,
                         D3DCREATE_MIXED_VERTEXPROCESSING | D3DCREATE_MULTITHREADED,&pp,&d));
    Run();
    OK(d->Reset(&pp));
    Run();
    d->Release();
    api->Release();
    DestroyWindow(pp.hDeviceWindow);
    puts("PASS instancing and reset");
    return 0;
}

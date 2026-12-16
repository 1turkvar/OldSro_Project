// D3D9 hardware regression. Draw to a hidden backbuffer and compare against individual fans.
#include <stdio.h>
#include <stdlib.h>
#include "InstanceStream.h"
#include "CrowdRender.h"
#include "SkinQueue.h"
#include "PerformancePanel.h"
#include "FrameTiming.h"
#include "PresentPolicy.h"
#include "GraphicsBackend.h"
#include "PerformanceLog.h"

#define CHECK(x) do { if (!(x)) { printf("FAIL line %d: %s\n", __LINE__, #x); exit(1); } } while (0)
#define OK(x) do { HRESULT hr = (x); if (FAILED(hr)) { printf("FAIL line %d: %08X\n", __LINE__, hr); exit(2); } } while (0)

enum { WIDTH = 320, HEIGHT = 180, LABELS = 80, QUADS = 20 };
SInstanceStream g_instanceStream = {0};
static DWORD pixels[WIDTH * HEIGHT];
static IDirect3DDevice9* d;

static void CheckCrowd()
{
    using namespace CrowdRender;
    CHECK(!IsCrowded(99) && IsCrowded(100) && IsCrowded(101));
    int users = 8;
    {
        ScopedReflection mirror(users);
        CHECK(users == 0);
        users += 12;
    }
    CHECK(users == 8);
    puts("PASS crowd threshold and reflection isolation");
    CHECK(!On12Active() && InitialSkip(2, 7) == 2);
    On12Active() = true;
    for (int level = 0; level <= 4; ++level)
    {
        const int cap = SkipLimit(level);
        int updates[60] = {0};
        for (int actor = 0; actor < 120; ++actor)
        {
            int state = InitialSkip(cap, actor), last = -1;
            for (int tick = 0; tick < 60; ++tick)
            {
                if (!SkipPose(state, cap, 16))
                {
                    ++updates[tick];
                    last = tick;
                }
                CHECK(last >= 0 && tick - last <= cap);
            }
        }
        CHECK(updates[0] == 120);
        for (int t = 1; t < 60; ++t)
            CHECK(updates[t] == 120 / (cap + 1));
    }
    On12Active() = false;
    puts("PASS crowd 120 actors, fresh transition, then 120/60/40 updates per frame");
    for (int lod = 0; lod <= 4; ++lod)
    {
        int limit = SkipLimit(lod), skipped = limit, poses = 0;
        for (int frame = 0; frame < 60; ++frame)
            if (!SkipPose(skipped, limit, 16))
                ++poses;
        CHECK(poses == (lod < 2 ? 60 : lod < 4 ? 30 : 20));
        CHECK(!SkipPose(skipped, limit, 33));
        CHECK(!SkipPose(skipped, limit, 0));
    }
    Key keys[Window];
    unsigned order[Window];
    int resources[4];
    for (unsigned n = 0; n <= Window; ++n)
    {
        for (unsigned trial = 0; trial < 100; ++trial)
        {
            for (unsigned i = 0; i < n; ++i)
            {
                keys[i].resource = resources + (trial ? rand() % 4 : i % 2);
                keys[i].material = trial ? rand() % 2 : 0;
                keys[i].variant = trial ? rand() % 3 : 0;
            }
            bool grouped = Group(keys, n, order);
            if (!trial && n >= 5)
                CHECK(grouped && order[0] == 0 && order[1] == 2 && order[2] == 4);
            bool seen[Window] = {false};
            for (unsigned j = 0; j < n; ++j)
            {
                unsigned idx = grouped ? order[j] : j;
                CHECK(idx < n && !seen[idx]);
                seen[idx] = true;
                unsigned matches = 0;
                for (unsigned k = 0; k < n; ++k)
                    if (keys[k] == keys[idx])
                    {
                        if (k < idx)
                            CHECK(seen[k]);
                        ++matches;
                    }
                if (matches >= 3)
                {
                    unsigned span = 1;
                    while (span <= j && keys[grouped ? order[j-span] : j-span] == keys[idx])
                        ++span;
                    for (unsigned p = j + 1; p < n && keys[grouped ? order[p] : p] == keys[idx]; ++p)
                        ++span;
                    CHECK(span == matches);
                }
            }
        }
    }
    puts("PASS crowd LOD and 3300 queue permutations");
}

static void CheckBones()
{
    using namespace CrowdRender;
    enum { first = 29, bones = 33 };
    float packed[bones * 12], actual[bones * 12];
    for (int i = 0; i < bones; ++i)
    {
        float matrix[16];
        for (int j = 0; j < 16; ++j)
            matrix[j] = (float)(i * 16 + j);
        PackBone(packed + 12 * i, matrix);
    }
    int calls = 0;
    for (int start = 0; start < bones; start += BonesPerBlock)
    {
        int size = bones - start;
        if (size > BonesPerBlock)
            size = BonesPerBlock;
        OK(d->SetVertexShaderConstantF(first + 3 * start, packed + 12 * start, 3 * size));
        ++calls;
    }
    OK(d->GetVertexShaderConstantF(first, actual, 3 * bones));
    for (int k = 0; k < bones * 12; ++k)
        CHECK(actual[k] == (float)(16 * (k / 12) + 4 * (k % 4) + (k % 12) / 4));
    CHECK(calls == 3);
    puts("PASS 33 bones, 3 uploads, 396 matching floats");
}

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

static void CheckMeter()
{
    using namespace PerformancePanel;
    Monitor monitor;
    monitor.Reset(Monitor::WarmOn);
    Counts start = {0xfffffff0u, 10, 20, 2, 4, 6};
    Counts end = {16, 20, 1620, 4, 6, 86};
    for (int i = 0; i < 550; ++i)
        monitor.Sample(20, 120, 100, 110, true, start, end);
    CHECK(monitor.phase == Monitor::WarmOff && monitor.Paused());
    CHECK(monitor.on.frames == 500 && monitor.on.Fps() == 50);
    CHECK(monitor.on.Saved() == 1558 && monitor.on.Average(monitor.on.world) == 100);
    CHECK(monitor.on.Average(monitor.on.users) == 110 && monitor.on.crowded == 500);
    for (int j = 0; j < 440; ++j)
        monitor.Sample(25,1678,1658,110,true,start,start);
    CHECK(monitor.phase == Monitor::Result && !monitor.Paused());
    CHECK(monitor.off.frames == 400 && monitor.off.Fps() == 40 && !monitor.off.Saved());
    monitor.Reset(Monitor::WarmOff);
    monitor.Sample(1001,0,0,0,false,start,start);
    CHECK(!monitor.Paused() && monitor.phase == Monitor::Interrupted && !monitor.display.frames);
    puts("PASS A/B windows, interruption, counter wrap and savings");
    CHECK(GpuClock::Duration(100,120,1000,FALSE) == 20);
    CHECK(!GpuClock::Duration(100,120,1000,TRUE));
    CHECK(!GpuClock::Duration(100,120,0,FALSE));
    CHECK(!GpuClock::Duration(120,100,1000,FALSE));
    monitor.Reset(Monitor::MeasureOn);
    for (int frame = 0; frame < 25; ++frame)
        monitor.Sample(20,100,80,120,true,start,end,18,1);
    CHECK(monitor.display.Estimate() == PerformancePanel::Unknown);
    for (unsigned i = 0; i < 25; ++i)
        monitor.AddGpu(1,Monitor::MeasureOn,6);
    CHECK(monitor.display.Estimate() == Cpu && monitor.on.GpuMs() == 6);
    CHECK(!monitor.live.gpuSamples && !monitor.off.gpuSamples);
    monitor.phase = Monitor::MeasureOff;
    for (int frame = 0; frame < 25; ++frame)
    {
        monitor.Sample(20,200,180,120,true,start,start,7,frame == 3 ? 10 : 2);
        monitor.AddGpu(2,Monitor::MeasureOff,18);
    }
    CHECK(monitor.display.Estimate() == Gpu && monitor.off.GpuMs() == 18);
    monitor.AddGpu(1,Monitor::MeasureOn,6);
    CHECK(monitor.display.gpuSamples == 25 && monitor.on.gpuSamples == 26);
    Window w = monitor.display;
    CHECK(w.peakPresent == 10 && w.present == 58 && monitor.live.peakPresent == 0);
    w.gpu = 25 * 5;
    w.present = 25 * 12;
    CHECK(w.Estimate() == PresentWait);
    w.present = 0;
    CHECK(w.Estimate() == Mixed);
    puts("PASS CPU, GPU, Present, missing data, delayed phases and disjoint timestamps");
}

static void CheckLog()
{
    using namespace PerformancePanel;
    Monitor m;
    m.Reset(Monitor::Live);
    PerformanceLog log = {0};
    Counts zero = {0};
    Counts scene = {0};
    scene.characters = 115;
    scene.reflections = 1;
    scene.reused = 2;
    PerformanceLog::Context context = { "live",D3DPRESENT_INTERVAL_IMMEDIATE,1,"test",320,180,640 };
    for (unsigned i = 0; i < 51; ++i)
    {
        log.BeforeSample(m,20,true,context);
        m.Sample(20,120,100,80,true,zero,scene,18,1);
        if (i == 49)
        {
            CHECK(m.display.Average(m.display.users) == 80 && m.display.Average(m.display.characters) == 115);
            CHECK(m.display.crowded == 25 && m.display.reflections == 25 && m.display.reused == 50);
        }
        if (i == 24)
            for (int j = 0; j < 25; ++j)
                m.AddGpu(1,Monitor::Live,3);
    }
    log.Flush(m);
    m.Reset(Monitor::Live);
    log.Flush(m);
}

static void CheckTiming()
{
    using namespace PerformancePanel;
    GpuClock clock = {0};
    Monitor meter;
    meter.Reset(Monitor::MeasureOn);
    CHECK(!clock.Init(NULL));
    CHECK(clock.Init(d));
    LARGE_INTEGER hz, begin, stop, done;
    CHECK(QueryPerformanceFrequency(&hz));
    Counts counts = {0};
    for (int pass = 0; pass < 2; ++pass)
    {
        meter.phase = pass ? Monitor::MeasureOff : Monitor::MeasureOn;
        DWORD arg = pass ? D3DTA_TFACTOR : D3DTA_DIFFUSE;
        OK(d->SetTextureStageState(0,D3DTSS_COLORARG2,arg));
        OK(d->SetTextureStageState(0,D3DTSS_ALPHAARG2,arg));
        for (int frame = 0; frame < 120; ++frame)
        {
            CHECK(QueryPerformanceCounter(&begin));
            CpuClock cpu = {0};
            cpu.Begin();
            clock.Poll(meter);
            clock.Begin(meter.period,meter.phase);
            Labels(!pass);
            clock.End();
            cpu.Stop();
            const double cpuMs = cpu.Finish(hz.QuadPart);
            CHECK(cpuMs > 0 && !cpu.ticks);
            CHECK(QueryPerformanceCounter(&stop));
            OK(d->Present(NULL,NULL,NULL,NULL));
            CHECK(QueryPerformanceCounter(&done));
            meter.Sample((done.QuadPart-begin.QuadPart)*1000.0/hz.QuadPart,
                         pass ? LABELS*QUADS : LABELS,0,0,false,counts,counts,cpuMs,
                         (done.QuadPart-stop.QuadPart)*1000.0/hz.QuadPart);
        }
    }
    clock.Poll(meter);
    for (int k = 0; k < 2; ++k)
    {
        const Window& run = k ? meter.off : meter.on;
        D3DPRESENT_PARAMETERS actual = {0};
        CHECK(PresentPolicy::ReadBack(d,actual));
        PerformanceLog::Context ctx = { k ? "off" : "on",actual.PresentationInterval,actual.BackBufferCount,
            GraphicsBackend::IsOn12(d) ? "D3D9On12" : "D3D9", WIDTH, HEIGHT, 0 };
        PerformanceLog::Write(run,ctx,"synthetic");
        printf("Timing %s frames=%u GPU samples=%u CPU %.3f GPU %.3f Present %.3f ms\n",
            k ? "OFF" : "ON",run.frames,run.gpuSamples,run.CpuMs(),run.GpuMs(),run.Average(run.present));
        CHECK(run.frames == 120 && run.gpuSamples && run.gpuSamples <= run.frames && run.GpuMs() > 0);
        CHECK(run.Average(run.calls) == (k ? LABELS*QUADS : LABELS));
    }
    clock.Reset();
    CHECK(!clock.pending && !clock.open && !clock.ready);
}

static void BenchmarkLabels()
{
    LARGE_INTEGER frequency, begin, end;
    CHECK(QueryPerformanceFrequency(&frequency));
    double ms[2] = {0};
    // Alternate AB/BA. Drain the hidden render target once per block, outside game code.
    for (int block = 0; block < 8; ++block)
    {
        int gpu = (block ^ (block >> 1)) & 1;
        g_instanceStream.paused = gpu == 0;
        DWORD arg = gpu ? D3DTA_DIFFUSE : D3DTA_TFACTOR;
        OK(d->SetTextureStageState(0,D3DTSS_COLORARG2,arg));
        OK(d->SetTextureStageState(0,D3DTSS_ALPHAARG2,arg));
        DWORD calls = g_instanceStream.glyphDraws;
        CHECK(QueryPerformanceCounter(&begin));
        for (int frame = 0; frame < 30; ++frame)
            Labels(g_instanceStream.Active());
        Read(true);
        CHECK(QueryPerformanceCounter(&end));
        CHECK(g_instanceStream.glyphDraws - calls == (gpu ? 30*LABELS : 0));
        ms[gpu] += (end.QuadPart - begin.QuadPart) * 1000.0 / frequency.QuadPart;
    }
    g_instanceStream.paused = false;
    printf("80 labels, 120 frames per mode, ms/frame OFF %.3f ON %.3f\n",ms[0]/120,ms[1]/120);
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

static void CheckSkin(IDirect3DTexture9* texture)
{
    struct Vertex { float x,y,z,weight; DWORD slots; float nx,ny,nz,u,v; };
    C_ASSERT(sizeof(Vertex) == 40);
    const Vertex vertices[] = {
        {0,0,0,0.25f,0x0201,0,0,1,0,0}, {1,0,0,0.25f,0x0201,0,0,1,1,0},
        {1,1,0,0.25f,0x0201,0,0,1,1,1}, {0,1,0,0.25f,0x0201,0,0,1,0,1}
    };
    IDirect3DVertexBuffer9* vb;
    OK(d->CreateVertexBuffer(sizeof(vertices),D3DUSAGE_WRITEONLY,0,D3DPOOL_DEFAULT,&vb,NULL));
    void* dst;
    OK(vb->Lock(0,0,&dst,0));
    memcpy(dst,vertices,sizeof(vertices));
    OK(vb->Unlock());
    SInstanceStream::Mesh instances[3] = {0};
    float bones[108] = {0}, before[108], after[108];
    for (int i = 0; i < 3; ++i)
    {
        SInstanceStream::Mesh& mesh = instances[i];
        mesh.wvp[0] = 0.25f;
        mesh.wvp[3] = -0.75f;
        mesh.wvp[5] = -0.5f;
        mesh.wvp[7] = 0.25f;
        mesh.wvp[11] = 0.5f;
        mesh.wvp[15] = 1;
        mesh.ambient[i] = 0.25f;
        mesh.ambient[3] = (float)(i * 9);
        for (int slot = 0; slot < 3; ++slot)
        {
            float* bone = bones + 36*i + slot*12;
            bone[0] = bone[5] = bone[10] = 1;
            // 25% of (2i + 3) and 75% of (2i - 1) yields 2i.
            if (slot)
                bone[3] = (float)(2*i + (slot == 1 ? 3 : -1));
        }
    }
    float mode[4] = {0};
    OK(d->SetTexture(0,texture));
    OK(d->SetTextureStageState(0,D3DTSS_COLOROP,D3DTOP_MODULATE2X));
    OK(d->SetRenderState(D3DRS_FOGENABLE,FALSE));
    OK(d->GetVertexShaderConstantF(32,before,27));
    OK(d->Clear(0,NULL,D3DCLEAR_TARGET,0,1,0));
    OK(d->BeginScene());
    CHECK(!g_instanceStream.Draw(d,instances,3,mode,vb,g_instanceStream.indices,0,4,0,2,false,NULL,bones,219));
    CHECK(g_instanceStream.Draw(d,instances,3,mode,vb,g_instanceStream.indices,0,4,0,2,false,NULL,bones,27));
    OK(d->EndScene());
    OK(d->GetVertexShaderConstantF(32,after,27));
    CHECK(!memcmp(before,after,sizeof(before)));
    CHECK(g_instanceStream.skinItems == 3 && g_instanceStream.skinDraws == 1);
    CheckState();
    Read(false);
    DWORD* row = pixels + WIDTH*90;
    printf("skin %06X %06X %06X\n",row[60],row[140],row[220]);
    for (int k = 0; k < 3; ++k)
    {
        DWORD color = row[60+80*k];
        int shift = (2-k)*8;
        CHECK(color == (128u << shift) || color == (127u << shift));
        CHECK(!row[30+80*k] && !row[90+80*k]);
    }
    // Exercise the last palette registers, an unbound slot, directional light and linear fog.
    float full[SInstanceStream::MAX_ROWS * 4] = {0};
    float saved[SInstanceStream::MAX_ROWS * 4], restored[SInstanceStream::MAX_ROWS * 4];
    float diffuse[] = {0.5f,0.5f,0.5f,1};
    float fog[] = {0,2,0.5f,0};
    OK(d->SetVertexShaderConstantF(11,diffuse,1));
    OK(d->SetVertexShaderConstantF(16,fog,1));
    OK(d->SetRenderState(D3DRS_FOGENABLE,TRUE));
    OK(d->GetVertexShaderConstantF(32,saved,SInstanceStream::MAX_ROWS));
    OK(vb->Lock(0,0,&dst,0));
    for (int v = 0; v < 4; ++v)
    {
        Vertex vertex = vertices[v];
        vertex.slots = 0x2300;
        vertex.weight = 0.5f;
        ((Vertex*)dst)[v] = vertex;
    }
    OK(vb->Unlock());
    for (int p = 0; p < 2; ++p)
    {
        SInstanceStream::Mesh& m = instances[p];
        m.ambient[p] = 0;
        m.ambient[3] = (float)(p * 108);
        m.viewZ[3] = (float)p;
        m.light[2] = 1;
        float* pose = full + p * 432;
        memcpy(pose,bones,12*sizeof(float));
        memcpy(pose+420,bones,12*sizeof(float));
        pose[423] = (float)(4*p);
    }
    OK(d->Clear(0,NULL,D3DCLEAR_TARGET,0,1,0));
    OK(d->BeginScene());
    CHECK(g_instanceStream.Draw(d,instances,2,mode,vb,g_instanceStream.indices,0,4,0,2,false,NULL,
                                full,SInstanceStream::MAX_ROWS));
    OK(d->EndScene());
    OK(d->GetVertexShaderConstantF(32,restored,SInstanceStream::MAX_ROWS));
    CHECK(!memcmp(saved,restored,sizeof(saved)));
    CheckState();
    Read(false);
    CHECK(row[60] == 0xffffff && (row[140] == 0x808080 || row[140] == 0x7f7f7f) && !row[220]);
    puts("PASS skin slot 0/35, full palette, diffuse and fog");
    SkinQueue::Coverage mask = {0};
    mask.Mark(0);
    mask.Mark(2);
    CHECK(mask.Has(0) && !mask.Has(1) && mask.Has(2) && !mask.Complete(3));
    mask.Mark(1);
    CHECK(mask.Complete(3));
    for (unsigned bit = 3; bit < 32; ++bit)
        mask.Mark(bit);
    CHECK(mask.Complete(32) && !mask.Complete(33) && !mask.Has(32));

    CHECK(g_instanceStream.textureSkinVS && g_instanceStream.poseTexture);
    const unsigned actors = SInstanceStream::POSE_HEIGHT;
    const unsigned stride = SInstanceStream::MAX_POSE_ROWS;
    float* palette = g_instanceStream.poseScratch;
    SInstanceStream::Mesh group[actors] = {0};
    memset(palette,0,sizeof(g_instanceStream.poseScratch));
    for (unsigned actor = 0; actor < actors; ++actor)
    {
        SInstanceStream::Mesh& mesh = group[actor];
        mesh.wvp[0] = 0.1f;
        mesh.wvp[3] = -1.0f;
        mesh.wvp[5] = -1;
        mesh.wvp[7] = 0.5f;
        mesh.wvp[11] = 0.5f;
        mesh.wvp[15] = 1;
        mesh.ambient[0] = mesh.ambient[1] = mesh.ambient[2] = 0.5f;
        mesh.ambient[3] = (float)actor;
        float* pose = palette + actor * stride * 4;
        memcpy(pose,bones,12*sizeof(float));
        memcpy(pose+75*12,bones,12*sizeof(float));
        pose[75*12+3] = 2.5f * actor;
    }
    OK(vb->Lock(0,0,&dst,0));
    for (int vert = 0; vert < 4; ++vert)
    {
        Vertex a = vertices[vert];
        a.slots = 75 << 8;
        a.weight = 0.5f;
        ((Vertex*)dst)[vert] = a;
    }
    OK(vb->Unlock());
    IDirect3DTexture9* textures[2];
    const DWORD colors[2] = {0xffcc2200,0xff0099ee};
    for (int t = 0; t < 2; ++t)
    {
        OK(d->CreateTexture(1,1,1,0,D3DFMT_A8R8G8B8,D3DPOOL_MANAGED,&textures[t],NULL));
        D3DLOCKED_RECT rect;
        OK(textures[t]->LockRect(0,&rect,NULL,0));
        *(DWORD*)rect.pBits = colors[t];
        OK(textures[t]->UnlockRect(0));
    }
    OK(d->SetRenderState(D3DRS_FOGENABLE,FALSE));
    OK(d->Clear(0,NULL,D3DCLEAR_TARGET,0,1,0));
    const DWORD unit = D3DVERTEXTEXTURESAMPLER0;
    DWORD oldMin;
    OK(d->GetSamplerState(unit,D3DSAMP_MINFILTER,&oldMin));
    DWORD calls = g_instanceStream.skinDraws;
    DWORD items = g_instanceStream.skinItems;
    const bool cached = GraphicsBackend::IsOn12(d);
    CHECK(cached == CrowdRender::On12Active());
    CHECK(!g_instanceStream.uploadedCount);
    OK(d->BeginScene());
    CHECK(!g_instanceStream.DrawTextureSkin(d,group,actors,mode,vb,g_instanceStream.indices,0,4,0,1,palette,stride+3));
    CHECK(!g_instanceStream.DrawTextureSkin(d,group,actors+1,mode,vb,g_instanceStream.indices,0,4,0,1,palette,stride));
    for (int mat = 0; mat < 2; ++mat)
    {
        OK(d->SetTexture(0,textures[mat]));
        CHECK(g_instanceStream.DrawTextureSkin(d,group,actors,mode,vb,g_instanceStream.indices,
                                               0,4,mat*3,1,palette,stride));
    }
    OK(d->EndScene());
    CheckState();
    DWORD current;
    OK(d->GetSamplerState(unit,D3DSAMP_MINFILTER,&current));
    CHECK(current == oldMin);
    IDirect3DBaseTexture9* previous;
    OK(d->GetTexture(unit,&previous));
    CHECK(!previous);
    CHECK(g_instanceStream.skinDraws == calls+2 && g_instanceStream.skinItems == items+32);
    Read(false);
    for (int cell = 0; cell < 16; ++cell)
    {
        CHECK(pixels[60 * WIDTH + cell*20 + 12] == (colors[0] & 0xffffff));
        CHECK(pixels[120 * WIDTH + cell*20 + 4] == (colors[1] & 0xffffff));
        CHECK(!pixels[90 * WIDTH + cell*20 + 18]);
    }
    OK(d->SetTexture(0,NULL));
    textures[0]->Release();
    textures[1]->Release();
    puts("PASS 16 poses, slot 75, 2 materials, 32 items in 2 draws");
    CHECK(g_instanceStream.poseUploads == (cached ? 1u : 2u));
    CHECK(g_instanceStream.poseReuses == (cached ? 1u : 0u));
    palette[75*12+3] += 1.0f;
    OK(d->BeginScene());
    CHECK(g_instanceStream.DrawTextureSkin(d,group,actors,mode,vb,g_instanceStream.indices,
                                           0,4,0,1,palette,stride));
    OK(d->EndScene());
    CHECK(g_instanceStream.poseUploads == (cached ? 2u : 3u));
    puts("PASS crowd palette reuse and changed bone upload");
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
    BenchmarkLabels();
    CheckTiming();
    CheckMesh();
    CheckSkin(tex);
    tex->Release();
    g_instanceStream.Release();
}

int main(int argc, char** argv)
{
    const bool on12 = argc == 2 && !strcmp(argv[1], "--on12");
    CHECK(argc == 1 || on12);
    ClientLog_Init(NULL);
    CheckLog();
    CheckCrowd();
    CheckMeter();
    IDirect3D9* api = GraphicsBackend::Create(on12);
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
    using namespace PresentPolicy;
    CHECK(InitialInterval(0,Auto) == D3DPRESENT_INTERVAL_DEFAULT);
    CHECK(InitialInterval(D3DPRESENT_INTERVAL_ONE,Sync) == D3DPRESENT_INTERVAL_ONE);
    CHECK(Buffers(pp,ExtraBuffer) == 1);
    D3DPRESENT_PARAMETERS attempt = pp;
    attempt.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;
    CHECK(Buffers(attempt,Auto) == 1 && Buffers(attempt,ExtraBuffer) == 2);
    attempt.MultiSampleType = D3DMULTISAMPLE_2_SAMPLES;
    CHECK(Buffers(attempt,ExtraBuffer) == 1);
    attempt.BackBufferCount = 2;
    CHECK(!RetrySingle(D3D_OK,attempt) && !RetrySingle(D3DERR_DEVICELOST,attempt));
    CHECK(RetrySingle(D3DERR_OUTOFVIDEOMEMORY,attempt) && attempt.BackBufferCount == 1);
    CHECK(!RetrySingle(D3DERR_OUTOFVIDEOMEMORY,attempt));
    D3DCAPS9 caps;
    OK(api->GetDeviceCaps(0,D3DDEVTYPE_HAL,&caps));
    puts("PASS interval, buffers, retry, peak Present");
    pp.hDeviceWindow = CreateWindowA("STATIC","Offscreen",WS_POPUP,0,0,WIDTH,HEIGHT,NULL,NULL,GetModuleHandle(NULL),NULL);
    CHECK(pp.hDeviceWindow);
    OK(api->CreateDevice(0,D3DDEVTYPE_HAL,pp.hDeviceWindow,
                         D3DCREATE_MIXED_VERTEXPROCESSING | D3DCREATE_MULTITHREADED,&pp,&d));
    const bool active = GraphicsBackend::IsOn12(d);
    CHECK(!on12 || active);
    printf("Renderer requested=%s active=%s\n", on12 ? "D3D9On12" : "D3D9", active ? "D3D9On12" : "D3D9");
    CheckBones();
    Run();
    for (UINT buffers = 3; buffers > 0; --buffers)
    {
        D3DPRESENT_PARAMETERS fast = pp;
        Mode mode = buffers == 3 ? Sync : buffers == 2 ? ExtraBuffer : Auto;
        fast.PresentationInterval = InitialInterval(caps.PresentationIntervals,mode);
        fast.BackBufferCount = Buffers(fast,mode);
        const UINT expected = fast.BackBufferCount;
        OK(d->Reset(&fast));
        CHECK(GraphicsBackend::IsOn12(d) == active);
        D3DPRESENT_PARAMETERS actual = {0};
        CHECK(!ReadBack(NULL,actual) && ReadBack(d,actual));
        CHECK(actual.BackBufferCount == expected && actual.PresentationInterval == InitialInterval(caps.PresentationIntervals,mode));
        printf("Interval=%08X buffers=%u\n",actual.PresentationInterval,actual.BackBufferCount);
        CheckBones();
        Run();
    }
    d->Release();
    api->Release();
    DestroyWindow(pp.hDeviceWindow);
    puts("PASS instancing and reset");
    ClientLog_Shutdown();
    return 0;
}

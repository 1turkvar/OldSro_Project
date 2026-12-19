// D3D9 hardware regression. Draw to a hidden backbuffer and compare against individual fans.
#include <stdio.h>
#include <stdlib.h>
#include "InstanceStream.h"
#include "CrowdRender.h"
#include "SkinQueue.h"
#include "PerformancePanel.h"
#include "SkinLayoutCache.h"
#include "ClothSkin.h"
#include "../Engine_3D/SharedTrack.h"
#include "FrameTiming.h"
#include "PresentPolicy.h"
#include "GraphicsBackend.h"
#include "PerformanceLog.h"
#include "ModelEquipment.h"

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
    CHECK(!On12Active() && InitialSkip(2, 7) == -2);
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
    const bool savedBudget = DetailBudget();
    for (int budget = 0; budget < 2; ++budget)
    {
        DetailBudget() = budget != 0;
        const int expected[2][5] = {
            {60, 60, 30, 20, 15},
            {60, 30, 20, 15, 12}
        };
        for (int lod = 0; lod <= 4; ++lod)
        {
            int limit = SkipLimit(lod), skipped = limit, poses = 0;
            for (int frame = 0; frame < 60; ++frame)
                if (!SkipPose(skipped, limit, 16))
                    ++poses;
            CHECK(poses == expected[budget][lod]);
            CHECK(!SkipPose(skipped, limit, 33));
            CHECK(!SkipPose(skipped, limit, 0));
        }
    }
    DetailBudget() = savedBudget;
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

#include "field_visibility.inl"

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
static void Labels(bool gpu, bool boxes = false, IDirect3DTexture9** pages = NULL)
{
    const float mode[] = {2.0f/WIDTH, -2.0f/HEIGHT, 0.5f, 0};
    OK(d->Clear(0,NULL,D3DCLEAR_TARGET,0xff000000,1,0));
    OK(d->BeginScene());
    SInstanceStream::Glyph packed[SInstanceStream::MAX_GLYPHS];
    const unsigned capacity = pages ? SInstanceStream::MAX_GLYPHS : SInstanceStream::MAX_ITEMS;
    unsigned count = 0;
    for (int label = 0; label < LABELS; ++label)
    {
        SInstanceStream::Glyph* run = packed + count;
        if (boxes)
        {
            float x = (label%5)*64 - 0.5f, y = (label/5)*11 - 0.5f;
            const DWORD tint = 0x80306090;
            memset(&run[0],0xff,sizeof(run[0]));
            run[0].SetBox(x,y,x+63,y+11,tint,0.25f + label * 0.005f);
            CHECK(run[0].color==tint && run[0].uv[0]==-2.0f && run[0].uv[3]==-2.0f);
            if (!gpu)
            {
                const Vertex quad[] = {{x,y,.5f,.1f,0,0},{x+63,y,.5f,.1f,1,0},
                    {x+63,y+11,.5f,.1f,1,1},{x,y+11,.5f,.1f,0,1}};
                OK(d->SetRenderState(D3DRS_TEXTUREFACTOR,tint));
                OK(d->SetTextureStageState(0,D3DTSS_COLOROP,D3DTOP_SELECTARG2));
                OK(d->SetTextureStageState(0,D3DTSS_ALPHAOP,D3DTOP_SELECTARG2));
                OK(d->DrawPrimitiveUP(D3DPT_TRIANGLEFAN,2,quad,sizeof(Vertex)));
                OK(d->SetTextureStageState(0,D3DTSS_COLOROP,D3DTOP_MODULATE));
                OK(d->SetTextureStageState(0,D3DTSS_ALPHAOP,D3DTOP_MODULATE));
            }
        }
        for (int i = 0; i < QUADS; ++i)
        {
            const bool shadow = !(i & 1);
            float x = (label%5)*64 + i/2*6 + shadow - 0.5f;
            float y = (label/5)*11 + shadow - 0.5f;
            DWORD color = shadow ? 0xA0000000 : 0xD0FFB080;
            if (gpu)
            {
                SInstanceStream::Glyph glyph = {{x,y,x+7,y+9},{0,0,1,1},color,0.25f + label * 0.005f};
                glyph.page = pages ? (float)((label+i)%4) : 0;
                run[i + boxes] = glyph;
            }
            else
            {
                if (pages) OK(d->SetTexture(0,pages[(label+i)%4]));
                const Vertex quad[] = {{x,y,.5f,.1f,0,0},{x+7,y,.5f,.1f,1,0},
                                       {x+7,y+9,.5f,.1f,1,1},{x,y+9,.5f,.1f,0,1}};
                OK(d->SetRenderState(D3DRS_TEXTUREFACTOR,color));
                OK(d->DrawPrimitiveUP(D3DPT_TRIANGLEFAN,2,quad,sizeof(Vertex)));
            }
        }
        if (gpu)
        {
            count += QUADS + boxes;
            if (!boxes || count + QUADS + 1 > capacity || label + 1 == LABELS)
            {
                if (pages)
                    CHECK(g_instanceStream.DrawGlyphs(d,packed,count,mode,pages,4));
                else CHECK(g_instanceStream.Draw(d,packed,count,mode,g_instanceStream.quad,
                                            g_instanceStream.indices,0,4,0,2,true));
                count = 0;
            }
        }
    }
    OK(d->EndScene());
}

static void CheckSkinLayoutCache()
{
    using namespace SkinLayoutCache;
    Cache& c = Get();
    int ids[3] = {0};
    Key k;
    Entry* e;
    Invalidate(ids);
    k.Init(ids, ids+1, ids+2, 0, 1, 3);
    CHECK(!c.Lookup(k,e));
    e->key = k;
    e->equal = false;
    k.Init(ids+1, ids, ids+2, 0, 1, 3);
    CHECK(c.Lookup(k,e) && !e->equal);
    ++k.variant;
    CHECK(!c.Lookup(k,e));
    --k.variant;
    ++k.set;
    CHECK(!c.Lookup(k,e));
    --k.set;
    ++k.count;
    CHECK(!c.Lookup(k,e));
    --k.count;
    for (int i=0; i<3; ++i)
    {
        e->key = k;
        e->equal = true;
        CHECK(c.Lookup(k,e) && e->equal);
        Invalidate(ids+i);
        k.Init(ids, ids+1, ids+2, 0, 1, 3);
        CHECK(!c.Lookup(k,e));
    }
    Material* m;
    c.LookupMaterial(123,m);
    m->valid = true;
    m->flags = 123;
    m->eligible = false;
    CHECK(c.LookupMaterial(123,m) && !m->eligible);
    CHECK(!c.LookupMaterial(124,m));
    puts("PASS skin layout cache LOD set count invalidation and material flags");
}

static void CheckSharedTrack()
{
    STransform7 first = {0}, last = {0}, result = {0}, out = {0};
    first.quat[3] = last.quat[3] = result.quat[3] = 1;
    last.trans[0] = 6;
    result.trans[0] = 3;
    SharedTrack::Sample& sample = SharedTrack::Group(&first,200)[95];
    sample.Store(first,last,0.5f,result);
    CHECK(sample.Read(first,last,0.5f,out) && !memcmp(&result,&out,sizeof(out)));
    CHECK(!sample.Read(first,last,0.51f,out));
    first.quat[0]=0.01f;
    CHECK(!sample.Read(first,last,0.5f,out));
    first.quat[0]=0;
    last.trans[0] += 1;
    CHECK(!sample.Read(first,last,0.5f,out));
    puts("PASS shared local track exact match and changed pose");
}

static void CheckMeter()
{
    CheckSharedTrack();
    CheckSkinLayoutCache();
    using namespace PerformancePanel;
    Monitor monitor;
    monitor.Reset(Monitor::WarmOn);
    Counts start = {0xfffffff0u, 10, 20, 2, 4, 6};
    Counts end = {16, 20, 1620, 4, 6, 86};
    start.stateGets = 0xfffffff0u;
    end.stateGets = 8;
    end.stateSets = 33;
    end.stateReuses = 2;
    start.layoutHits = 0xffffffffu;
    end.layoutHits = 2;
    end.layoutMisses = 4;
    end.layoutBypass = 5;
    end.materialHits = 6;
    end.materialMisses = 7;
    end.boneShared = 12;
    end.boneUploads = 3;
    end.boneSkipped = 2;
    end.boneRowsSaved = 18;
    end.poseUploads = 4;
    end.poseReuses = 1;
    start.vp.hwVertices = 0xfffffff0u;
    end.vp.hwVertices = 16;
    end.vp.swVertices = 24;
    end.vp.hwDraw = 5;
    end.vp.swDraw = 3;
    end.vp.hwSkin = 4;
    end.vp.swSkin = 2;
    end.vp.cloth = 19;
    end.vp.gpuCloth = 128;
    end.vp.clothDraws = 2;
    start.vp.keyHit = 0xfffffffeu;
    end.vp.keyHit = 10;
    end.vp.keyMiss = 9;
    end.vp.switches = 2;
    end.vp.failures = 1;
    start.particles = 0xfffffff0u;
    end.particles = 48;
    end.particleCalls = 3;
    end.particleMotion = 44;
    end.particleFallback = 7;
    start.actorQueries = 0xfffffffcu;
    end.actorQueries = 12;
    end.terrainQueries = 11;
    end.terrainHidden = 15;
    end.candidates = 300;
    end.usersHidden = 40;
    end.mobsHidden = 8;
    end.equipmentHidden = 97;
    for (int i = 0; i < 550; ++i)
        monitor.Sample(20, 120, 100, 110, true, start, end);
    CHECK(monitor.phase == Monitor::WarmOff && monitor.Paused());
    CHECK(monitor.on.frames == 500 && monitor.on.Fps() == 50);
    CHECK(monitor.on.Average(monitor.on.stateGets)==24 && monitor.on.Average(monitor.on.stateSets)==33);
    CHECK(monitor.on.Average(monitor.on.stateReuses)==2);
    CHECK(monitor.on.Average(monitor.on.layoutHits)==3 && monitor.on.Average(monitor.on.layoutMisses)==4 && monitor.on.Average(monitor.on.layoutBypass)==5);
    CHECK(monitor.on.Average(monitor.on.materialHits)==6 && monitor.on.Average(monitor.on.materialMisses)==7);
    CHECK(monitor.on.Average(monitor.on.boneShared)==12 && monitor.on.Average(monitor.on.boneRowsSaved)==18);
    CHECK(monitor.on.Average(monitor.on.boneUploads+monitor.on.poseUploads)==7);
    CHECK(monitor.on.Average(monitor.on.boneSkipped+monitor.on.poseReuses)==3);
    CHECK(monitor.on.Average(monitor.on.hwVertices)==32 && monitor.on.Average(monitor.on.swVertices)==24);
    CHECK(monitor.on.Average(monitor.on.hwDraw)==5 && monitor.on.Average(monitor.on.swDraw)==3);
    CHECK(monitor.on.Average(monitor.on.hwSkin)==4 && monitor.on.Average(monitor.on.swSkin)==2);
    CHECK(monitor.on.Average(monitor.on.cloth)==19 && monitor.on.Average(monitor.on.failures)==1);
    CHECK(monitor.on.Average(monitor.on.switches)==2);
    CHECK(monitor.on.Average(monitor.on.keyHit)==12 && monitor.on.Average(monitor.on.keyMiss)==9);
    CHECK(monitor.on.Average(monitor.on.gpuCloth)==128 && monitor.on.Average(monitor.on.clothDraws)==2);
    CHECK(monitor.on.Average(monitor.on.particles) == 64 && monitor.on.Average(monitor.on.particleCalls) == 3);
    CHECK(monitor.on.Average(monitor.on.particleMotion) == 44 && monitor.on.Average(monitor.on.particleFallback) == 7);
    CHECK(monitor.on.Saved() == 1558 && monitor.on.Average(monitor.on.world) == 100);
    CHECK(monitor.on.Average(monitor.on.users) == 110 && monitor.on.crowded == 500);
    CHECK(monitor.on.Average(monitor.on.actorQueries)==16 && monitor.on.Average(monitor.on.candidates)==300);
    CHECK(monitor.on.Average(monitor.on.usersHidden)==40 && monitor.on.Average(monitor.on.mobsHidden)==8);
    CHECK(monitor.on.Average(monitor.on.equipmentHidden)==97);
    PerformanceLog::Context visibilityCtx = {"on",0,1,"test",320,180,0};
    PerformanceLog::Write(monitor.on,visibilityCtx,"visibility_test");
    for (int j = 0; j < 440; ++j)
        monitor.Sample(25,1678,1658,110,true,start,start);
    CHECK(monitor.phase == Monitor::Result && !monitor.Paused());
    CHECK(monitor.off.frames == 400 && monitor.off.Fps() == 40 && !monitor.off.Saved());
    CHECK(!monitor.off.stateGets && !monitor.off.stateSets && !monitor.off.stateReuses);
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

namespace PerformancePanel { __declspec(thread) CpuGroups cpuGroups; }

static void CheckCpuGroups()
{
    using namespace PerformancePanel;
    CpuClock cpu = {0};
    cpu.Reset();
    { CpuScope idle(GroupUI); CHECK(!cpuGroups.active); }
    cpuGroups.Begin(GroupUpdate, 10);
    cpuGroups.Change(GroupAnim, 12);
    cpuGroups.Change(GroupUpdate, 17);
    cpuGroups.Stop(20);
    CHECK(cpuGroups.ticks[GroupAnim] == 5 && cpuGroups.ticks[GroupUpdate] == 5);
    cpuGroups.Begin(GroupWorld, 30);
    cpuGroups.Stop(29);
    CHECK(cpuGroups.failed && !cpuGroups.active);
    cpu.Reset();
    cpu.Begin(GroupUpdate);
    {
        CpuScope stale(GroupCharacter);
        cpu.Reset();
        cpu.Begin(GroupWorld);
    }
    CHECK(cpuGroups.current == GroupWorld);
    {
        CpuScope outer(GroupModel);
        {
            CpuScope inner(GroupNames);
            CpuScope duplicate(GroupNames);
            CHECK(cpuGroups.current == GroupNames);
        }
        CHECK(cpuGroups.current == GroupModel);
    }
    CHECK(cpuGroups.current == GroupWorld);
    cpu.Stop();
    cpu.Reset();
    Monitor m;
    m.Reset(Monitor::MeasureOn);
    Counts zero = {0};
    double parts[SampleCount] = {0};
    parts[GroupAnim] = 4;
    parts[GroupUI] = 2;
    for (int i = 0; i < 500; ++i)
        m.Sample(20,0,0,0,false,zero,zero,6,1,parts);
    CHECK(m.phase == Monitor::WarmOff && m.on.groupSamples == 500);
    CHECK(m.display.GroupMs(GroupAnim)==4 && m.on.GroupMs(GroupUI)==2);
    m.Reset(Monitor::Live);
    CHECK(!m.on.groupSamples && !m.display.GroupMs(GroupAnim));
    m.Sample(20,0,0,0,false,zero,zero,-1,1,parts);
    CHECK(!m.live.groupSamples);
    puts("PASS exclusive CPU groups, cancellation, nested scopes and A/B windows");
}

static void CheckDetailGroups()
{
    using namespace PerformancePanel;
    cpuGroups.Reset();
    cpuGroups.Begin(GroupModel,100);
    cpuGroups.section=Scan;
    cpuGroups.Change(GroupModel,105);
    cpuGroups.detail=ModelBones;
    cpuGroups.Change(GroupNames,111);
    cpuGroups.section=NameAtlas;
    cpuGroups.Change(GroupNames,115);
    cpuGroups.section=NameSubmit;
    cpuGroups.Change(GroupNames,122);
    cpuGroups.section=GroupOther;
    cpuGroups.Stop(125);
    CHECK(cpuGroups.ticks[GroupModel]==11 && cpuGroups.ticks[Scan]==5);
    CHECK(cpuGroups.ticks[ModelRest]==5 && cpuGroups.ticks[ModelBones]==6);
    CHECK(cpuGroups.ticks[GroupNames]==14 && cpuGroups.ticks[NameAtlas]==4);
    CHECK(cpuGroups.ticks[NamePrepare]==3 && cpuGroups.ticks[NameSubmit]==7);
    CpuClock clock={0};
    clock.Reset();
    clock.Begin(GroupModel);
    {
        SectionScope scan(Scan);
        { SectionScope nested(TransformPrep); SectionScope ignored(NameSubmit); }
        CHECK(cpuGroups.section==Scan);
        scan.End();
        CHECK(cpuGroups.section==GroupOther);
    }
    clock.Stop();
    clock.Begin(GroupNames);
    {
        SectionScope prepare(NamePrepare);
        SectionScope atlas(NameAtlas);
        SectionScope repeated(NameAtlas);
    }
    clock.Stop();
    EquipmentKeys& keys=Equipment();
    keys.Reset();
    int a,b,c;
    keys.Add(&a,1); keys.Add(&a,2); keys.Add(&b,1); keys.Add(&c,1);
    keys.MarkOmission(&a,HiddenGear);
    keys.Find(&a,2)->Reach(GearFull);
    keys.MarkOmission(&b,SpecialGear);
    Counts start={0}, end={0};
    keys.Tally(end.gear,end.mods,cpuGroups.ticks);
    CHECK(end.gear[GearUnsubmitted]==3 && end.gear[GearFull]==1);
    LARGE_INTEGER hz;
    CHECK(QueryPerformanceFrequency(&hz));
    double parts[SampleCount]={0};
    double cpu=clock.Finish(hz.QuadPart,parts);
    CHECK(parts[HiddenGear]==1 && parts[SpecialGear]==1 && parts[NoQueueGear]==1);
    CHECK(parts[ScanN]==1 && parts[TransformN]==1 && parts[SubmitN]==0);
    CHECK(parts[PrepareN]==1 && parts[AtlasN]==1);
    Window w={0};
    parts[SlotBatches]=2;
    parts[SlotInstances]=5;
    parts[MixedInstances]=3;
    parts[CycleItems]=7; parts[CycleRejected]=3; parts[CycleErrors]=1; parts[CycleCache]=12; parts[CycleSkipped]=5; parts[CycleClipHits]=4;
    parts[PoseTexDraw]=2; parts[PoseConstDraw]=3;
    parts[PoseBytes]=384; parts[PoseConstBytes]=192;
    parts[PoseLock]=0.01234; parts[PoseHits]=4; parts[PosePackHits]=2; parts[PoseFallback]=1;
    w.Add(20,0,0,0,false,start,end,cpu,0,parts);
    CHECK(w.GroupMs(SlotBatches)==2 && w.GroupMs(SlotInstances)==5 && w.GroupMs(MixedInstances)==3);
    PerformanceLog::Context ctx={"live",0,1,"test",320,180,0};
    PerformanceLog::Write(w,ctx,"section_test");
    LegacyPalette()=true;
    PreferPoseTexture()=true;
    PerformanceLog::Write(w,ctx,"legacy_test");
    LegacyPalette()=false;
    CycleEnabled()=true;
    PerformanceLog::Write(w,ctx,"cycle_test");
    CycleVerify()=false;
    PerformanceLog::Write(w,ctx,"cycle_fast_test");
    CycleVerify()=true;
    CycleEnabled()=false;
    PreferPoseTexture()=false;
    LegacyPalette()=false;
    keys.Reset();
    clock.Begin(GroupModel);
    {
        SectionScope canceled(Match);
        clock.Reset();
        clock.Begin(GroupNames);
    }
    CHECK(cpuGroups.section==GroupOther && !cpuGroups.ticks[MatchN]);
    clock.Reset();
    puts("PASS exclusive sections, sample counts, omission partition and cancellation");
}

static void CheckModelGroups()
{
    using namespace PerformancePanel;
    EquipmentKeys& keys = Equipment();
    keys.Reset();
    int a=0,b=0;
    keys.Add(&a,7); keys.Add(&a,9); keys.Add(&a,7);
    keys.Add(NULL,7); keys.Add(&a,0); keys.Add(&a,0xffffffffu);
    CHECK(keys.count==2 && !keys.Has(&b,7) && keys.Has(&a,9));
    CHECK(!IsEquipment(&a,7));
    keys.Add(&b,7);
    keys.ReachOwner(&a,GearQueue);
    keys.Find(&a,7)->Reach(GearPartial);
    keys.Find(&a,7)->Reach(GearFull);
    keys.Find(&a,7)->Reach(GearMaterial);
    keys.Find(&a,9)->Reach(GearMismatch);
    CHECK(!keys.Find(&b,9));
    Counts gearFrame = {0};
    keys.Tally(gearFrame.gear);
    CHECK(gearFrame.gear[GearFull]==1 && gearFrame.gear[GearMismatch]==1 &&
          gearFrame.gear[GearUnsubmitted]==1 && !gearFrame.gear[GearPartial]);
    CHECK(keys.count==3 && keys.Find(&b,7)->stage==GearUnsubmitted);
    CpuClock cpu={0};
    cpu.Reset();
    cpu.Begin(GroupModel);
    {
        ModelScope equipment(ModelEquipment,IsEquipment(&a,7));
        ModelScope material(ModelMaterial);
        CHECK(cpuGroups.equipment && cpuGroups.detail==ModelMaterial);
        {
            ModelScope bones(ModelBones);
            CHECK(cpuGroups.detail==ModelBones && cpuGroups.equipment);
            CpuScope fx(GroupEffects);
            ModelScope ignored(ModelDraw);
            CHECK(cpuGroups.current==GroupEffects && cpuGroups.detail==ModelBones);
        }
        CHECK(cpuGroups.detail==ModelMaterial);
    }
    CHECK(!cpuGroups.equipment && cpuGroups.detail==ModelRest);
    {
        ModelScope cancelled(ModelDraw);
        cpu.Reset();
        cpu.Begin(GroupUpdate);
    }
    CHECK(cpuGroups.current==GroupUpdate && cpuGroups.detail==ModelRest);
    cpu.Reset();
    keys.Reset();
    CHECK(!keys.Has(&a,7));
    for (unsigned i=1;i<=EquipmentKeys::Capacity+1;++i) keys.Add(&a,i);
    CHECK(keys.incomplete && keys.count==EquipmentKeys::Capacity);
    keys.Tally(gearFrame.gear);
    CHECK(gearFrame.gear[GearUnsubmitted]==EquipmentKeys::Capacity && !gearFrame.gear[GearFull]);
    keys.Reset();
    CHECK(!keys.incomplete);
    Monitor m;
    m.Reset(Monitor::MeasureOn);
    Counts zero = {0};
    double parts[SampleCount] = {0};
    parts[GroupModel]=10; parts[ModelMaterial]=4; parts[ModelBones]=2;
    parts[ModelDraw]=3; parts[ModelRest]=1; parts[ModelEquipment]=6;
    for(int i=0;i<500;++i) m.Sample(20,0,0,0,false,zero,zero,10,1,parts);
    CHECK(m.on.GroupMs(ModelEquipment)==6 && m.display.GroupMs(ModelDraw)==3);
    CHECK(m.on.GroupMs(ModelMaterial)+m.on.GroupMs(ModelBones)+m.on.GroupMs(ModelDraw)+
          m.on.GroupMs(ModelRest)==m.on.GroupMs(GroupModel));
    PerformanceLog::Context context = {"on",0,1,"test",320,180,0};
    PerformanceLog::Write(m.on,context,"model_test");

    // 960 single-class keys plus two mixed keys. Repeated visits must not
    // double count or revive a rejection superseded by a successful draw.
    for (unsigned id=1; id<=963; ++id)
    {
        keys.Add(&a,id);
        EquipmentKeys::Entry* entry=keys.Find(&a,id);
        if (id<=960)
            entry->Reject(1u << ((id-1)%McUnknown), MrForeign, MsActive);
        else
            entry->Reject((1u<<McParticle)|(1u<<McEquipPow),MrMultiple,MsAnimation);
        entry->Reject(1u<<McUnknown,MrInvalid,MsActive);
        if (id==963) entry->Reach(GearFull);
    }
    keys.Tally(gearFrame.gear,gearFrame.mods);
    CHECK(gearFrame.gear[GearModifier]==962 && gearFrame.gear[GearFull]==1);
    for (int cls=0; cls<McUnknown; ++cls) CHECK(gearFrame.mods[cls]==80);
    CHECK(gearFrame.mods[McMixed]==2 && !gearFrame.mods[McUnknown]);
    CHECK(gearFrame.mods[ModHas+McParticle]==82 && gearFrame.mods[ModHas+McEquipPow]==82);
    CHECK(gearFrame.mods[ModWhy+MrForeign]==960 && gearFrame.mods[ModWhy+MrMultiple]==2);
    CHECK(gearFrame.mods[ModFrom+MsActive]==960 && gearFrame.mods[ModFrom+MsAnimation]==2);
    Monitor modifiers;
    modifiers.Reset(Monitor::MeasureOn);
    for (int j=0; j<500; ++j)
        modifiers.Sample(20,7000,5000,170,true,zero,gearFrame,18,1,parts);
    CHECK(modifiers.on.Mod(McMixed)==2 && modifiers.on.Mod(ModHas+McParticle)==82);
    modifiers.phase=Monitor::MeasureOff;
    keys.Reset();
    keys.Tally(gearFrame.gear,gearFrame.mods);
    for (int j=0; j<500; ++j)
        modifiers.Sample(20,7000,5000,170,true,zero,gearFrame,18,1,parts);
    CHECK(modifiers.phase==Monitor::Result && modifiers.on.Gear(GearModifier)==962);
    for (int j=0; j<ModCount; ++j) CHECK(!modifiers.off.mods[j]);
    context.run=32;
    PerformanceLog::Summaries(modifiers,context,true);
    for (int j=0; j<ModCount; ++j) modifiers.on.mods[j]=(j+1)*modifiers.on.frames;
    PerformanceLog::Write(modifiers.on,context,"modifier_order");
    keys.Reset();
    for (int detail=GdContext; detail<GdCount; ++detail)
    {
        keys.Add(&a,detail);
        EquipmentKeys::Entry* e=keys.Find(&a,detail);
        if (detail<GdEffectMismatch)
            e->Reject(1u<<McEnvMap,MrDescriptor,MsActive,(GearDetail)detail);
        else
            e->Mismatch((GearDetail)detail);
        e->Mismatch(GdLayoutMismatch);
        if (detail<GdEffectMismatch) e->Reach(GearFull);
    }
    keys.Tally(gearFrame.gear,gearFrame.mods);
    CHECK(gearFrame.gear[GearFull]==13 && gearFrame.gear[GearMismatch]==3);
    for (int d=GdContext; d<GdCount; ++d)
        CHECK(gearFrame.mods[ModDetail+d-1]==(unsigned)(d>=GdEffectMismatch));
    keys.Reset();
    for (int env=GdContext; env<=GdSelector; ++env)
    {
        keys.Add(&a,env);
        keys.Find(&a,env)->Reject(1u<<McEnvMap,MrDescriptor,MsActive,(GearDetail)env);
    }
    keys.Tally(gearFrame.gear,gearFrame.mods);
    CHECK(gearFrame.mods[ModWhy+MrDescriptor]==13);
    for (int field=GdContext; field<=GdSelector; ++field)
        CHECK(gearFrame.mods[ModDetail+field-1]==1);
    keys.Reset();
    puts("PASS EnvMap descriptor and mesh mismatch detail counters");
    int resources[3]={0};
    for (unsigned peer=1; peer<=5; ++peer)
    {
        keys.Add(&a,peer);
        EquipmentKeys::Entry* part=keys.Find(&a,peer);
        part->Reach(peer==5 ? GearFull : GearUnique);
        keys.Observe(part,&resources[peer/2],peer==2 ? 1 : 0);
        keys.Observe(part,&resources[0],0);
    }
    keys.Tally(gearFrame.gear,gearFrame.mods);
    CHECK(gearFrame.mods[ModSolo]==1 && gearFrame.mods[ModOtherSet]==2 && gearFrame.mods[ModSameSet]==1);
    keys.Reset();
    keys.Add(&a,1);
    keys.Find(&a,1)->Reach(GearUnique);
    keys.Observe(keys.Find(&a,1),&resources[2],0);
    keys.Tally(gearFrame.gear,gearFrame.mods);
    CHECK(gearFrame.mods[ModSolo]==1 && !gearFrame.mods[ModOtherSet] && !gearFrame.mods[ModSameSet]);
    keys.Reset();
    puts("PASS shared equipment resource and material peers, duplicate visit and frame reset");
    puts("PASS 962 synthetic modifier rejections, mixed classes, priority and phase isolation");
    // Unique sentinel values expose missing fields and vararg ordering mistakes.
    for (int stage=0; stage<GearCount; ++stage)
        for (int rep=0; rep<=stage; ++rep)
        {
            unsigned key = 1 + stage*GearCount + rep;
            keys.Add(&a,key);
            keys.Find(&a,key)->Reach((GearStage)stage);
        }
    keys.Tally(gearFrame.gear,gearFrame.mods);
    Monitor gearMonitor;
    gearMonitor.Reset(Monitor::MeasureOn);
    for (int f=0; f<500; ++f)
        gearMonitor.Sample(20,7000,5000,190,true,zero,gearFrame,18,1,parts);
    CHECK(gearMonitor.on.GearTotal()==keys.count);
    for (int stage=0; stage<GearCount; ++stage)
        CHECK(gearMonitor.on.Gear((GearStage)stage)==stage+1);
    gearMonitor.phase=Monitor::MeasureOff;
    keys.Reset();
    keys.Add(&a,8);
    keys.ReachOwner(&a,GearOff);
    keys.Tally(gearFrame.gear,gearFrame.mods);
    for (int f=0; f<500; ++f)
        gearMonitor.Sample(20,7000,5000,190,true,zero,gearFrame,18,1,parts);
    CHECK(gearMonitor.phase==Monitor::Result && gearMonitor.off.GearTotal()==1 &&
          gearMonitor.off.Gear(GearOff)==1 && !gearMonitor.off.Gear(GearFull));
    context.run=31;
    PerformanceLog::Summaries(gearMonitor,context,true);
    keys.Reset();
    puts("PASS equipment reasons, unique keys, stage priority, A/B isolation and log order");
    puts("PASS model partition, equipment isolation, overflow, nested effects and cancellation");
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
            { CpuScope labels(GroupNames); Labels(!pass); }
            clock.End();
            cpu.Stop();
            LONGLONG accounted = 0;
            for (int part = 0; part < GroupCount; ++part)
                accounted += cpuGroups.ticks[part];
            CHECK(!cpuGroups.failed && accounted == cpu.ticks);
            double parts[SampleCount] = {0};
            const double cpuMs = cpu.Finish(hz.QuadPart,parts);
            double total = 0;
            for(int i=0;i<GroupCount;++i) total+=parts[i];
            // D3D9 can set x87 precision to 24 bits. Check exact ticks above,
            // then allow relative rounding of the converted millisecond values.
            CHECK(total-cpuMs < cpuMs*0.000001 && cpuMs-total < cpuMs*0.000001);
            CHECK(cpuMs > 0 && !cpu.ticks);
            CHECK(QueryPerformanceCounter(&stop));
            OK(d->Present(NULL,NULL,NULL,NULL));
            CHECK(QueryPerformanceCounter(&done));
            meter.Sample((done.QuadPart-begin.QuadPart)*1000.0/hz.QuadPart,
                         pass ? LABELS*QUADS : LABELS,0,0,false,counts,counts,cpuMs,
                         (done.QuadPart-stop.QuadPart)*1000.0/hz.QuadPart,parts);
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
        CHECK(run.groupSamples == run.frames && run.GroupMs(GroupNames) > 0);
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

static void CheckParticles()
{
    CHECK(g_instanceStream.ParticlesReady());
    const float wvp[16] = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
    float saved[16], after[16];
    OK(d->GetVertexShaderConstantF(0, saved, 4));
    SInstanceStream::Particle a[3] = {0};
    a[0].origin[0] = -0.75f;
    a[0].velocity[0] = 0.5f;
    a[0].life = 1;
    a[0].age = 0.5f;
    a[0].startColor = 0xffff0000;
    a[0].endColor = 0xff0000ff;
    a[0].right[0] = a[0].up[1] = 0.5f;
    a[0].endScale = 1;
    a[1] = a[2] = a[0];
    a[1].origin[0] = 0;
    a[1].age = 1;
    a[2].age = 1.5f;
    OK(d->SetRenderState(D3DRS_ALPHABLENDENABLE,FALSE));
    OK(d->Clear(0,NULL,D3DCLEAR_TARGET,0,1,0));
    OK(d->BeginScene());
    g_instanceStream.paused = true;
    CHECK(!g_instanceStream.DrawParticles(d,a,3,wvp,false));
    g_instanceStream.paused = false;
    CHECK(!g_instanceStream.DrawParticles(d,a,1,wvp,false));
    CHECK(!g_instanceStream.DrawParticles(d,a,SInstanceStream::MAX_ITEMS+1,wvp,false));
    CHECK(g_instanceStream.DrawParticles(d,a,3,wvp,false));
    OK(d->EndScene());
    Read(false);
    DWORD* row = pixels + HEIGHT/2 * WIDTH;
    CHECK((row[80] & 0xfefefe) == 0x800080 || row[80] == 0x7f007f);
    CHECK(!row[40] && !row[160] && row[240] == 0xff);
    for (int i=0; i<2; ++i)
    {
        a[i].origin[0] = i ? 0.5f : -0.5f;
        a[i].velocity[0] = 0;
        a[i].origin[1] = 0.5f;
        a[i].velocity[1] = -1;
        a[i].life = -1;
        a[i].age = 1;
        a[i].up[1] = 1;
        a[i].right[0] = 0.25f;
    }
    OK(d->Clear(0,NULL,D3DCLEAR_TARGET,0,1,0));
    OK(d->BeginScene());
    CHECK(g_instanceStream.DrawParticles(d,a,2,wvp,true));
    OK(d->EndScene());
    Read(false);
    CHECK(row[80] == 0xff0000 && row[240] == 0xff0000 && !row[160]);
    OK(d->SetRenderState(D3DRS_ALPHABLENDENABLE,TRUE));
    for (int k=0; k<2; ++k)
    {
        a[k].life = 1200;
        a[k].age = 600;
        a[k].origin[1] = a[k].velocity[1] = 0;
        a[k].rect[0] = 0.1875f;
        a[k].rect[1] = 0.0625f;
        a[k].startColor = 0xffffffff;
        a[k].endColor = 0x03ffffff;
    }
    OK(d->Clear(0,NULL,D3DCLEAR_TARGET,0,1,0));
    OK(d->BeginScene());
    CHECK(g_instanceStream.DrawParticles(d,a,2,wvp,false));
    OK(d->EndScene());
    Read(false);
    CHECK((row[80]&255) >= 128 && (row[80]&255) <= 130);
    // The EasyFX graph alpha is multiplied by the captured emitter alpha with an
    // integer shift. The two quads use the same graph key but different blend modes.
    for (int j=0; j<2; ++j)
    {
        a[j].origin[0] = j ? 0.75f : -0.75f;
        a[j].velocity[0] = j ? -0.0625f : 0.0625f;
        a[j].age = 4;
        a[j].life = 4096;
        a[j].effect[0] = 1;
        a[j].effect[1] = j ? 255.0f : 128.0f;
        a[j].effect[2] = j ? 2.0f : 1.0f;
        a[j].startColor = 0xff804020;
    }
    OK(d->Clear(0,NULL,D3DCLEAR_TARGET,0,1,0));
    OK(d->BeginScene());
    CHECK(g_instanceStream.DrawParticles(d,a,2,wvp,false));
    OK(d->EndScene());
    Read(false);
    CHECK(row[80] == 0x402010 && row[240] == 0xff8040 && !row[40] && !row[280]);
    OK(d->Clear(0,NULL,D3DCLEAR_TARGET,0,1,0));
    OK(d->BeginScene());
    CHECK(g_instanceStream.DrawParticles(d,a,1,wvp,false));
    OK(d->EndScene());
    Read(false);
    CHECK(row[80] == 0x402010 && !row[240]);
    CHECK(g_instanceStream.particleItems == 10 && g_instanceStream.particleDraws == 5);
    puts("PASS EasyFX multi-step motion, graph tint, alpha and modulate2x");
    OK(d->GetVertexShaderConstantF(0, after, 4));
    CHECK(!memcmp(saved, after, sizeof(saved)));
    CheckState();
    OK(d->SetRenderState(D3DRS_ALPHABLENDENABLE,TRUE));
    puts("PASS particles motion, tint, expiry, rain, fallback and bindings");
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
    ClothSkin::Palette paletteMap = {0};
    ClothSkin::Vertex clothVertices[4];
    memcpy(clothVertices,vertices,sizeof(clothVertices));
    for (int i=0;i<4;++i)
    {
        CHECK(paletteMap.Encode(clothVertices[i],23,7,0.25f));
        CHECK(!memcmp(&vertices[i],&clothVertices[i],sizeof(Vertex)));
    }
    CHECK(paletteMap.count==2 && paletteMap.bones[0]==23 && paletteMap.bones[1]==7);
    ClothSkin::Vertex probe;
    CHECK(paletteMap.Encode(probe,7,255,1) && probe.slots==0x0202);
    CHECK(!paletteMap.Encode(probe,255,7,1) && !paletteMap.Encode(probe,7,255,0.5f));
    CHECK(!paletteMap.Encode(probe,23,7,-1) && !paletteMap.Encode(probe,23,7,1.01f));
    for (int i=0;i<75;++i) CHECK(paletteMap.Encode(probe,(BYTE)i,255,1));
    CHECK(!paletteMap.Encode(probe,75,255,1) && paletteMap.count==75);
    IDirect3DVertexBuffer9* vb;
    OK(d->CreateVertexBuffer(sizeof(clothVertices),D3DUSAGE_WRITEONLY,0,D3DPOOL_MANAGED,&vb,NULL));
    void* dst;
    OK(vb->Lock(0,0,&dst,0));
    memcpy(dst,clothVertices,sizeof(clothVertices));
    OK(vb->Unlock());
    puts("PASS cloth packed weights, palette limits and managed VB");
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
    // Ordinary equipment shares c29+ only within one actor. Mutate the
    // middle bone in place and verify the complete GPU result.
    {
        float original[36], actual[36], expected[36], src[3][16] = {0};
        const float* matrices[3] = {src[0],src[1],src[2]};
        OK(d->GetVertexShaderConstantF(29,original,9));
        for (int i=0;i<3;++i)
            src[i][0] = src[i][5] = src[i][10] = src[i][15] = 1;
        BonePalette::Actor actor;
        BonePalette::Stats start = BonePalette::Counters();
        CHECK(actor.Submit(d,29,matrices,3));
        CHECK(actor.Submit(d,29,matrices,3));
        src[1][12] = 19;
        CHECK(actor.Submit(d,29,matrices,3));
        CHECK(BonePalette::Counters().uploads-start.uploads==2);
        CHECK(BonePalette::Counters().skipped-start.skipped==1);
        CHECK(BonePalette::Counters().shared-start.shared==5);
        CHECK(BonePalette::Counters().savedRows-start.savedRows==15);
        for (int i=0;i<3;++i) CrowdRender::PackBone(expected+12*i,src[i]);
        OK(d->GetVertexShaderConstantF(29,actual,9));
        CHECK(!memcmp(expected,actual,sizeof(actual)));
        CHECK(actor.Submit(d,29,matrices,1));
        CHECK(actor.Submit(d,29,matrices,3));
        CHECK(!actor.Submit(d,29,matrices,76));
        BonePalette::Actor second;
        CHECK(second.Submit(d,29,matrices,3));
        CHECK(BonePalette::Counters().uploads-start.uploads==3);
        src[0][3] = 33; // unused fourth column
        CHECK(second.Submit(d,29,matrices,3));
        CHECK(BonePalette::Counters().uploads-start.uploads==3);
        src[0][12] = 7;
        matrices[1] = NULL;
        CHECK(!second.Submit(d,29,matrices,3) && second.valid==0);
        matrices[1] = src[1];
        CHECK(second.Submit(d,29,matrices,3));
        CHECK(BonePalette::Counters().uploads-start.uploads==4);
        OK(d->GetVertexShaderConstantF(29,actual,9));
        expected[3]=7;
        CHECK(!memcmp(expected,actual,sizeof(actual)));
        float scalar[13], vectorRows[13], source[17];
        for (int j=0;j<16;++j) source[1+j]=(float)(j-5);
        CHECK(BonePalette::Actor::UpdateScalar(scalar+1,source+1,false));
        CHECK(!BonePalette::Actor::UpdateScalar(scalar+1,source+1,true));
        if (BonePalette::Actor::HasSIMD())
        {
            CHECK(BonePalette::Actor::UpdateSIMD(vectorRows+1,source+1,false));
            CHECK(!memcmp(scalar+1,vectorRows+1,48));
            CHECK(!BonePalette::Actor::UpdateSIMD(vectorRows+1,source+1,true));
            for (unsigned j=0;j<16;++j)
            {
                const unsigned value = j==5 ? 0x80000000u : (0x7fc00001u+j);
                memcpy(source+1+j,&value,4);
                bool changed = BonePalette::Actor::UpdateScalar(scalar+1,source+1,true);
                CHECK(changed == (j%4!=3));
                CHECK(BonePalette::Actor::UpdateSIMD(vectorRows+1,source+1,true)==changed);
                CHECK(!memcmp(scalar+1,vectorRows+1,48));
            }
        }
        puts("PASS palette scalar/SIMD bits, fourth column, invalid socket recovery");
        BonePalette::Actor legacy;
        CHECK(legacy.SubmitLegacy(d,29,matrices,3));
        OK(d->GetVertexShaderConstantF(29,actual,9));
        CHECK(!memcmp(expected,actual,sizeof(actual)));
        CHECK(legacy.SubmitLegacy(d,29,matrices,1));
        CHECK(legacy.SubmitLegacy(d,29,matrices,3));
        CHECK(!legacy.SubmitLegacy(d,29,matrices,76));
        matrices[1]=NULL;
        CHECK(!legacy.SubmitLegacy(d,29,matrices,3) && !legacy.valid);
        matrices[1]=src[1];
        CHECK(legacy.SubmitLegacy(d,29,matrices,3));
        puts("PASS legacy and packed palette GPU equivalence");
        OK(d->SetVertexShaderConstantF(29,original,9));
        puts("PASS actor palette reuse, changed middle bone, shrink/grow, actor isolation");
    }
    // Shared skin pass: grow the palette, repeat it and switch the instance count.
    BonePalette::Stats paletteStart = BonePalette::Counters();
    DWORD gets = g_instanceStream.stateGets, sets = g_instanceStream.stateSets;
    DWORD reuse = g_instanceStream.stateReuses;
    float psBefore[8],psAfter[8],vsBefore[4],vsAfter[4];
    OK(d->GetPixelShaderConstantF(0,psBefore,2));
    OK(d->GetVertexShaderConstantF(0,vsBefore,1));
    OK(d->Clear(0,NULL,D3DCLEAR_TARGET,0,1,0));
    OK(d->BeginScene());
    {
        SInstanceStream::DrawState scope;
        scope.Material(true,D3DTOP_MODULATE2X);
        for (int n=2;n<=4;++n)
        {
            const unsigned actors=n==2 ? 2 : 3;
            CHECK(g_instanceStream.Draw(d,instances,actors,mode,vb,g_instanceStream.indices,
                0,4,0,2,false,NULL,bones,actors*9,false,false,NULL,false,&scope));
        }
    }
    OK(d->EndScene());
    Read(true);
    CheckState();
    OK(d->GetVertexShaderConstantF(32,after,27));
    OK(d->GetPixelShaderConstantF(0,psAfter,2));
    OK(d->GetVertexShaderConstantF(0,vsAfter,1));
    CHECK(!memcmp(before,after,sizeof(before)) && !memcmp(psBefore,psAfter,sizeof(psBefore)));
    CHECK(!memcmp(vsBefore,vsAfter,sizeof(vsBefore)));
    CHECK(BonePalette::Counters().uploads-paletteStart.uploads==2);
    CHECK(BonePalette::Counters().skipped-paletteStart.skipped==1);
    CHECK(BonePalette::Counters().savedRows-paletteStart.savedRows==45);
    CHECK(g_instanceStream.stateReuses-reuse==2 && g_instanceStream.stateGets-gets==31);
    CHECK(g_instanceStream.stateSets-sets>=35);
    printf("PASS skin state cache gets=%lu sets=%lu reuse=%lu\n",g_instanceStream.stateGets-gets,
        g_instanceStream.stateSets-sets,g_instanceStream.stateReuses-reuse);
    {
        SInstanceStream::DrawState rejected;
        OK(d->SetStreamSourceFreq(0,D3DSTREAMSOURCE_INDEXEDDATA|2));
        CHECK(!rejected.Begin(g_instanceStream,d,1,true));
        UINT freq=0;
        OK(d->GetStreamSourceFreq(0,&freq));
        CHECK(freq==(D3DSTREAMSOURCE_INDEXEDDATA|2));
        OK(d->SetStreamSourceFreq(0,1));
    }
    // Same mesh and stages, distinct per-instance pulse colours.
    mode[2] = 1;
    IDirect3DTexture9* base;
    OK(d->CreateTexture(1,1,1,0,D3DFMT_A8R8G8B8,D3DPOOL_MANAGED,&base,NULL));
    D3DLOCKED_RECT box;
    OK(base->LockRect(0,&box,NULL,0));
    *(DWORD*)box.pBits = 0xff102030;
    OK(base->UnlockRect(0));
    OK(d->SetTexture(1,base));
    for (int factor = 1; factor <= 2; ++factor)
    {
        OK(d->SetTextureStageState(0,D3DTSS_COLOROP,factor==1 ? D3DTOP_MODULATE : D3DTOP_MODULATE2X));
        OK(d->SetTextureStageState(1,D3DTSS_COLOROP,D3DTOP_ADD));
        OK(d->SetTextureStageState(1,D3DTSS_COLORARG1,D3DTA_TEXTURE));
        OK(d->SetTextureStageState(1,D3DTSS_COLORARG2,D3DTA_CURRENT));
        OK(d->SetTextureStageState(1,D3DTSS_ALPHAOP,D3DTOP_SELECTARG1));
        OK(d->SetTextureStageState(1,D3DTSS_ALPHAARG1,D3DTA_TEXTURE));
        OK(d->Clear(0,NULL,D3DCLEAR_TARGET,0,1,0));
        OK(d->BeginScene());
        CHECK(g_instanceStream.Draw(d,instances,3,mode,vb,g_instanceStream.indices,0,4,0,2,false,NULL,bones,27));
        OK(d->EndScene());
        Read(false);
        for (int p = 0; p < 3; ++p)
        {
            DWORD result = row[60+80*p] - 0x102030;
            CHECK(result == (64u*factor << (16-8*p)) || result == ((64u*factor-1) << (16-8*p)));
        }
    }
    // Change pixel shader and modulation in the same scope, with existing IB/VB bindings.
    OK(d->SetIndices(g_instanceStream.indices));
    OK(d->SetStreamSource(0,vb,0,sizeof(Vertex)));
    OK(d->Clear(0,NULL,D3DCLEAR_TARGET,0,1,0));
    OK(d->BeginScene());
    {
        SInstanceStream::DrawState scope;
        for (unsigned pass=0; pass<3; ++pass)
        {
            mode[2]=pass ? 1.0f : 0.0f;
            DWORD op=pass==1 ? D3DTOP_MODULATE : D3DTOP_MODULATE2X;
            OK(d->SetTextureStageState(0,D3DTSS_COLOROP,op));
            scope.Material(true,op);
            CHECK(g_instanceStream.Draw(d,instances,3,mode,vb,g_instanceStream.indices,
                0,4,0,2,false,NULL,bones,27,false,false,NULL,false,&scope));
        }
    }
    OK(d->EndScene());
    Read(true);
    IDirect3DIndexBuffer9* restoredIB=NULL;
    IDirect3DVertexBuffer9* restoredVB=NULL;
    UINT offset=0,strideBytes=0;
    OK(d->GetIndices(&restoredIB));
    OK(d->GetStreamSource(0,&restoredVB,&offset,&strideBytes));
    CHECK(restoredIB==g_instanceStream.indices && restoredVB==vb && !offset && strideBytes==sizeof(Vertex));
    restoredIB->Release();
    restoredVB->Release();
    OK(d->SetIndices(NULL));
    OK(d->SetStreamSource(0,NULL,0,0));
    puts("PASS shared base/glow transition and nonempty stream restore");
    IDirect3DTexture9* pattern;
    OK(d->CreateTexture(4,1,1,0,D3DFMT_A8R8G8B8,D3DPOOL_MANAGED,&pattern,NULL));
    OK(pattern->LockRect(0,&box,NULL,0));
    DWORD* strip = (DWORD*)box.pBits;
    strip[0] = strip[1] = 0xffffffff;
    strip[2] = strip[3] = 0xff000000;
    OK(pattern->UnlockRect(0));
    OK(d->SetTexture(0,pattern));
    instances[1].light[0] = 0.5f;
    OK(d->Clear(0,NULL,D3DCLEAR_TARGET,0,1,0));
    OK(d->BeginScene());
    CHECK(g_instanceStream.Draw(d,instances,3,mode,vb,g_instanceStream.indices,0,4,0,2,false,NULL,bones,27));
    OK(d->EndScene());
    Read(false);
    CHECK(row[50] != 0x102030 && row[70] == 0x102030);
    CHECK(row[130] == 0x102030 && row[150] != 0x102030);
    instances[1].light[0] = 0;
    OK(d->SetTexture(0,texture));
    pattern->Release();
    base->Release();
    puts("PASS equipment pulse and base texture, independent UV scroll");
    mode[2] = 0;
    OK(d->SetTexture(1,NULL));
    OK(d->SetTextureStageState(1,D3DTSS_COLOROP,D3DTOP_DISABLE));
    OK(d->SetTextureStageState(1,D3DTSS_ALPHAOP,D3DTOP_DISABLE));
    OK(d->SetTextureStageState(0,D3DTSS_COLOROP,D3DTOP_MODULATE2X));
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
    // The same material can start at different ordinals in covered meshes.
    // Simulate two successful ranges, with a third range left to the normal path.
    SkinQueue::Coverage left = {0}, right = {0};
    for (unsigned i=0;i<2;++i)
    {
        left.MarkSlot(0,i);
        right.MarkSlot(3,i);
    }
    CHECK(left.bits==3 && right.bits==24);
    CHECK(!left.Complete(3) && !right.Complete(5));
    left.MarkSlot(2,0);
    CHECK(left.Complete(3) && !right.Has(2));
    right.MarkSlot(31,1);
    right.MarkSlot(32,0);
    right.MarkSlot(1,~0u);
    CHECK(right.bits==24);
    CHECK(SkinQueue::MaskedEnvironment(2,true));
    CHECK(!SkinQueue::MaskedEnvironment(2,false));
    CHECK(!SkinQueue::MaskedEnvironment(1,true));
    CHECK(!SkinQueue::MaskedEnvironment(0,true));
    puts("PASS per-owner material coverage, failed range fallback and glow mask");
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
    CHECK(g_instanceStream.poseUploads == 1u);
    CHECK(g_instanceStream.poseReuses == 1u);
    CHECK(g_instanceStream.pageCount>=1 && g_instanceStream.pageCount<=SInstanceStream::POSE_PAGES);
    CHECK(PerformancePanel::cpuGroups.ticks[PerformancePanel::PoseBytes]==actors*stride*16);
    CHECK(PerformancePanel::cpuGroups.ticks[PerformancePanel::PoseHits]==actors);
    CHECK(PerformancePanel::cpuGroups.ticks[PerformancePanel::PoseTexDraw]==2);
    palette[75*12+3] += 1.0f;
    OK(d->BeginScene());
    CHECK(g_instanceStream.DrawTextureSkin(d,group,actors,mode,vb,g_instanceStream.indices,
                                           0,4,0,1,palette,stride));
    OK(d->EndScene());
    CHECK(g_instanceStream.poseUploads == 2u);
    puts("PASS crowd palette reuse and changed bone upload");

    // Same actor poses in a different order, including a duplicated actor.
    // Input ambient.w is deliberately not a usable row number.
    float subset[3*stride*4];
    const unsigned order[3]={14,4,14};
    SInstanceStream::Mesh subsetMesh[3];
    for (unsigned j=0;j<3;++j)
    {
        memcpy(subset+j*stride*4,palette+order[j]*stride*4,stride*16);
        subsetMesh[j]=group[j];
        subsetMesh[j].ambient[3]=-1;
    }
    UINT map[actors];
    CHECK(g_instanceStream.ResolvePose(subset,3,stride,map,false));
    CHECK(map[0]==14 && map[1]==4 && map[2]==14);
    CHECK(!g_instanceStream.ResolvePose(subset,3,stride-3,map,false));
    CHECK(!g_instanceStream.ResolvePose(subset,3,0,map,true));
    CHECK(!g_instanceStream.ResolvePose(NULL,3,stride,map,true));
    CHECK(!g_instanceStream.ResolvePose(subset,3,stride,NULL,true));
    OK(d->SetTexture(0,texture));
    OK(d->Clear(0,NULL,D3DCLEAR_TARGET,0,1,0));
    OK(d->BeginScene());
    CHECK(g_instanceStream.DrawTextureSkin(d,subsetMesh,3,mode,vb,g_instanceStream.indices,
        0,4,0,2,subset,stride,NULL,NULL,false));
    OK(d->EndScene());
    CheckState();
    Read(false);
    CHECK(pixels[60*WIDTH+14*20+12] && pixels[60*WIDTH+4*20+12]);
    CHECK(!pixels[60*WIDTH+12] && !pixels[60*WIDTH+32]);
    CHECK(subsetMesh[0].ambient[3]==-1 && subsetMesh[1].ambient[3]==-1);
    CHECK(g_instanceStream.poseUploads==2);
    // A changed row must miss without evicting the old group during a probe.
    subset[75*12+3]+=7;
    CHECK(!g_instanceStream.ResolvePose(subset,3,stride,map,false));
    CHECK(g_instanceStream.poseUploads==2);
    memcpy(subset+2*stride*4,subset,stride*16);
    SInstanceStream::PosePage* page=g_instanceStream.ResolvePose(subset,3,stride,map,true);
    CHECK(page && page->count==2 && map[0]==0 && map[1]==1 && map[2]==0);
    CHECK(g_instanceStream.poseUploads==3);
    if (g_instanceStream.pageCount>1)
        CHECK(g_instanceStream.ResolvePose(palette,actors,stride,map,false));
    for (unsigned pass=0;pass<g_instanceStream.pageCount;++pass)
    {
        subset[75*12+3]+=1;
        CHECK(g_instanceStream.ResolvePose(subset,2,stride,map,true));
    }
    CHECK(!g_instanceStream.ResolvePose(palette,actors,stride,map,false));
    OK(d->SetTexture(0,NULL));
    puts("PASS shared pose pixels, subset reorder, deduplication, missed probe and page recycling");

    // Blend two distinct temporal samples and compare all pixels to a single pose.
    CHECK(g_instanceStream.cycleVS && g_instanceStream.envCycleVS);
    static SInstanceStream::CycleRows cycle;
    cycle.count=4;
    memcpy(cycle.data,palette,3*stride*16);
    cycle.data[75*12+3]=0; // undo the earlier upload invalidation in this test fixture
    memcpy(cycle.data+3*stride*4,palette+8*stride*4,stride*16);
    cycle.second[0]=3; cycle.time[0]=0.25f;
    cycle.second[1]=3; cycle.time[1]=1.0f;
    cycle.second[2]=2; cycle.time[2]=0.0f;
    memcpy(subset,palette+2*stride*4,stride*16);
    memcpy(subset+stride*4,palette+8*stride*4,stride*16);
    memcpy(subset+2*stride*4,palette+2*stride*4,stride*16);
    OK(d->SetTexture(0,texture));
    for (int pass=0;pass<2;++pass)
    {
        OK(d->Clear(0,NULL,D3DCLEAR_TARGET,0,1,0));
        OK(d->BeginScene());
        cycle.second[1]=4;
        CHECK(!g_instanceStream.DrawTextureSkin(d,subsetMesh,3,mode,vb,g_instanceStream.indices,
            0,4,0,2,subset,stride,NULL,NULL,true,&cycle));
        cycle.second[1]=3;
        CHECK(g_instanceStream.DrawTextureSkin(d,subsetMesh,3,mode,vb,g_instanceStream.indices,
            0,4,0,2,subset,stride,NULL,NULL,true,pass ? &cycle : NULL));
        OK(d->EndScene());
        CheckState();
        Read(pass!=0);
        CHECK(pixels[60*WIDTH+2*20+12] && pixels[60*WIDTH+8*20+12]);
    }
    OK(d->SetTexture(0,NULL));
    puts("PASS cycle temporal interpolation, endpoints, mixed batch and invalid row");

    // Reference colours for the three CRTModEnvMap paths. Three different
    // normal transforms, identical base UVs, and alpha bytes 0/1/255.
    CHECK(g_instanceStream.EnvReady() && g_instanceStream.envTextureVS);
    IDirect3DStateBlock9* state;
    OK(d->CreateStateBlock(D3DSBT_ALL,&state));
    OK(vb->Lock(0,0,&dst,0));
    memcpy(dst,vertices,sizeof(vertices));
    OK(vb->Unlock());
    const DWORD sphere[] = {0xff201008,0xff081020,0xff102008,0xff303030};
    const DWORD cloth[] = {0x00102030,0x01102030,0xff102030,0xff102030};
    for (int sampler=0; sampler<2; ++sampler)
    {
        IDirect3DTexture9* image;
        OK(d->CreateTexture(4,1,1,0,D3DFMT_A8R8G8B8,D3DPOOL_MANAGED,&image,NULL));
        OK(image->LockRect(0,&box,NULL,0));
        memcpy(box.pBits,sampler ? cloth : sphere,sizeof(cloth));
        OK(image->UnlockRect(0));
        OK(d->SetTexture(sampler,image));
        OK(d->SetSamplerState(sampler,D3DSAMP_MINFILTER,D3DTEXF_POINT));
        OK(d->SetSamplerState(sampler,D3DSAMP_MAGFILTER,D3DTEXF_POINT));
        image->Release();
    }
    OK(d->SetRenderState(D3DRS_ALPHAFUNC,D3DCMP_GREATEREQUAL));
    OK(d->SetRenderState(D3DRS_ALPHAREF,1));
    OK(d->SetTextureStageState(0,D3DTSS_COLOROP,D3DTOP_MODULATE2X));
    SInstanceStream::EnvMesh env[3]={0};
    for (int i=0; i<3; ++i)
    {
        env[i].transform.wvp[0]=0.25f;
        env[i].transform.wvp[3]=-0.75f;
        env[i].transform.wvp[5]=-0.5f;
        env[i].transform.wvp[7]=0.25f;
        env[i].transform.wvp[11]=0.5f;
        env[i].transform.wvp[15]=1;
        for (int j=0; j<3; ++j) env[i].transform.ambient[j]=0.5f;
        env[i].axisX[2]=0.25f*i-0.375f;
    }
    for (int path=0; path<3; ++path)
    {
        mode[3]=path==2 ? (float)D3DTOP_ADD : (float)path;
        for (int cut=0; cut<2; ++cut)
        {
            OK(d->SetRenderState(D3DRS_ALPHATESTENABLE,cut));
            DWORD reference[9];
            for (int useTex=-1; useTex<3; ++useTex)
            {
                for (int i=0; i<3; ++i)
                {
                    env[i].transform.ambient[3]=(float)(useTex ? i : 9*i);
                    env[i].factor=path==0 ? 0xff000000u + i*0x00010203 : 0xffffffffu;
                }
                OK(d->Clear(0,NULL,D3DCLEAR_TARGET,0,1,0));
                OK(d->BeginScene());
                if (useTex<0)
                {
                    // Fixed-function reference for the original EnvMap texture stages.
                    struct Ref {float x,y,z,rhw; DWORD diffuse; float s,t,u,v;};
                    OK(d->SetFVF(D3DFVF_XYZRHW|D3DFVF_DIFFUSE|D3DFVF_TEX2));
                    OK(d->SetTextureStageState(0,D3DTSS_COLOROP,path==0?D3DTOP_MODULATEALPHA_ADDCOLOR:
                                              path==1?D3DTOP_MODULATE2X:D3DTOP_SELECTARG1));
                    OK(d->SetTextureStageState(0,D3DTSS_COLORARG1,path==0?D3DTA_TFACTOR:D3DTA_TEXTURE));
                    OK(d->SetTextureStageState(0,D3DTSS_COLORARG2,path==0?D3DTA_TEXTURE:D3DTA_TFACTOR));
                    OK(d->SetTextureStageState(0,D3DTSS_ALPHAOP,path==1?D3DTOP_SELECTARG1:D3DTOP_DISABLE));
                    OK(d->SetTextureStageState(0,D3DTSS_ALPHAARG1,D3DTA_TEXTURE));
                    OK(d->SetTextureStageState(1,D3DTSS_COLOROP,path==1?D3DTOP_MODULATEALPHA_ADDCOLOR:D3DTOP_ADD));
                    OK(d->SetTextureStageState(1,D3DTSS_COLORARG1,D3DTA_TEXTURE));
                    OK(d->SetTextureStageState(1,D3DTSS_COLORARG2,D3DTA_CURRENT));
                    OK(d->SetTextureStageState(1,D3DTSS_ALPHAOP,D3DTOP_SELECTARG1));
                    OK(d->SetTextureStageState(1,D3DTSS_ALPHAARG1,D3DTA_TEXTURE));
                    OK(d->SetTextureStageState(2,D3DTSS_COLOROP,path==1?D3DTOP_MODULATE2X:D3DTOP_DISABLE));
                    OK(d->SetTextureStageState(2,D3DTSS_COLORARG1,D3DTA_DIFFUSE));
                    OK(d->SetTextureStageState(2,D3DTSS_COLORARG2,D3DTA_CURRENT));
                    for(int i=0; i<3; ++i)
                    {
                        float x=40.0f+80*i, s=0.125f+0.25f*i;
                        DWORD light=0xff808080;
                        Ref q[]={{x,67.5f,0.5f,1,light,s,.5f,0,0},{x+40,67.5f,0.5f,1,light,s,.5f,1,0},
                                 {x+40,112.5f,0.5f,1,light,s,.5f,1,1},{x,112.5f,0.5f,1,light,s,.5f,0,1}};
                        OK(d->SetRenderState(D3DRS_TEXTUREFACTOR,env[i].factor));
                        OK(d->DrawPrimitiveUP(D3DPT_TRIANGLEFAN,2,q,sizeof(Ref)));
                    }
                    OK(d->EndScene());
                    Read(false);
                    for(int i=0; i<9; ++i) reference[i]=row[45+80*(i/3)+10*(i%3)];
                    continue;
                }
                if (useTex==2)
                {
                    cycle.count=6;
                    for (unsigned i=0;i<3;++i)
                    {
                        cycle.second[i]=i+3; cycle.time[i]=0.5f;
                        memcpy(cycle.data+36*i,bones+36*i,144);
                        memcpy(cycle.data+36*(i+3),bones+36*i,144);
                        for (int j=3;j<36;j+=12)
                        {
                            cycle.data[36*i+j]-=1;
                            cycle.data[36*(i+3)+j]+=1;
                        }
                    }
                }
                bool drawn=useTex ?
                    g_instanceStream.DrawTextureSkin(d,instances,3,mode,vb,g_instanceStream.indices,
                        0,4,0,2,bones,9,env,NULL,true,useTex==2 ? &cycle : NULL) :
                    g_instanceStream.Draw(d,instances,3,mode,vb,g_instanceStream.indices,
                        0,4,0,2,false,NULL,bones,27,false,false,env);
                CHECK(drawn);
                OK(d->EndScene());
                CheckState();
                Read(useTex!=0);
                for (int q=0; q<9; ++q)
                {
                    DWORD value=row[45+80*(q/3)+10*(q%3)];
                    for(int shift=0;shift<24;shift+=8)
                        CHECK(abs(int((value>>shift)&255)-int((reference[q]>>shift)&255))<=1);
                }
                for (int i=0; i<3; ++i)
                {
                    const DWORD reflection=sphere[i]&0xffffff;
                    const DWORD expected=0x102030 + (path==0 ? reflection+i*0x010203 :
                        path==1 ? 2*reflection : reflection);
                    CHECK(row[65+i*80]==expected);
                    CHECK(row[45+i*80]==(cut ? 0u : path==1 ? 0x102030u : expected));
                    CHECK(row[55+i*80]==(path==1 ? 0x102030u : expected));
                }
            }
        }
    }
    // Reserved04 below threshold still enables GEQUAL/1 when the alpha bit is set.
    IDirect3DBaseTexture9* clothOnly=NULL;
    OK(d->GetTexture(1,&clothOnly));
    OK(d->SetTexture(0,clothOnly));
    clothOnly->Release();
    OK(d->SetTexture(1,NULL));
    OK(d->SetTextureStageState(0,D3DTSS_COLOROP,D3DTOP_MODULATE2X));
    mode[2]=mode[3]=0;
    for (int cut=0;cut<2;++cut)
    {
        OK(d->SetRenderState(D3DRS_ALPHATESTENABLE,cut));
        for (int pose=0;pose<2;++pose)
        {
            for (int a=0;a<3;++a)
            {
                instances[a]=env[a].transform;
                instances[a].ambient[3]=(float)(pose ? a : 9*a);
            }
            OK(d->Clear(0,NULL,D3DCLEAR_TARGET,0,1,0));
            OK(d->BeginScene());
            CHECK(pose ? g_instanceStream.DrawTextureSkin(d,instances,3,mode,vb,g_instanceStream.indices,
                0,4,0,2,bones,9) : g_instanceStream.Draw(d,instances,3,mode,vb,g_instanceStream.indices,
                0,4,0,2,false,NULL,bones,27));
            OK(d->EndScene());
            Read(pose!=0);
            for (int a=0;a<3;++a)
            {
                CHECK(row[45+a*80]==(cut ? 0u : 0x102030u));
                CHECK(row[55+a*80]==0x102030u && row[65+a*80]==0x102030u);
            }
        }
    }
    puts("PASS threshold base only, alpha 0/1/255 and both pose paths");
    OK(state->Apply());
    state->Release();
    puts("PASS EnvMap per-actor normals, tint, ADD, lighting, alpha 0/1/255 and both pose paths");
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
    OK(d->SetTextureStageState(0,D3DTSS_COLORARG2,D3DTA_TFACTOR));
    OK(d->SetTextureStageState(0,D3DTSS_ALPHAARG2,D3DTA_TFACTOR));
    Labels(false,true);
    Read(false);
    OK(d->SetTextureStageState(0,D3DTSS_COLORARG2,D3DTA_DIFFUSE));
    OK(d->SetTextureStageState(0,D3DTSS_ALPHAARG2,D3DTA_DIFFUSE));
    DWORD startLabels = g_instanceStream.glyphDraws;
    Labels(true,true);
    CHECK(g_instanceStream.glyphDraws - startLabels == 14);
    Read(true);
    puts("PASS combined name box and glyphs");
    CHECK(g_instanceStream.glyphPagesPS);
    IDirect3DTexture9* pages[4] = {tex,NULL,NULL,NULL};
    for (unsigned p=1; p<4; ++p)
    {
        OK(d->CreateTexture(1,1,1,0,D3DFMT_A8R8G8B8,D3DPOOL_MANAGED,&pages[p],NULL));
        OK(pages[p]->LockRect(0,&lock,NULL,0));
        *(DWORD*)lock.pBits = 0xc0000000u | (0xffu << ((p-1)*8));
        OK(pages[p]->UnlockRect(0));
    }
    IDirect3DStateBlock9* labelState=NULL;
    OK(d->CreateStateBlock(D3DSBT_ALL,&labelState));
    OK(d->SetTextureStageState(0,D3DTSS_COLORARG2,D3DTA_TFACTOR));
    OK(d->SetTextureStageState(0,D3DTSS_ALPHAARG2,D3DTA_TFACTOR));
    Labels(false,true,pages);
    Read(false);
    OK(labelState->Apply());
    OK(d->SetTexture(2,tex));
    OK(d->SetSamplerState(2,D3DSAMP_MAGFILTER,D3DTEXF_LINEAR));
    startLabels=g_instanceStream.glyphDraws;
    Labels(true,true,pages);
    const unsigned expectedDraws = (LABELS * (QUADS + 1) + SInstanceStream::MAX_GLYPHS - 1) / SInstanceStream::MAX_GLYPHS;
    CHECK(g_instanceStream.glyphDraws-startLabels==expectedDraws);
    Read(true);
    DWORD restored=0;
    OK(d->GetSamplerState(2,D3DSAMP_MAGFILTER,&restored));
    CHECK(restored==D3DTEXF_LINEAR);
    IDirect3DBaseTexture9* previousPage=NULL;
    OK(d->GetTexture(2,&previousPage));
    CHECK(previousPage==tex);
    previousPage->Release();
    OK(labelState->Apply());
    labelState->Release();
    for (unsigned p=1;p<4;++p) pages[p]->Release();
    puts("PASS 80 labels with four atlases in four ordered draws and restored sampler");
    CheckParticles();
    CheckTiming();
    {
        using namespace PerformancePanel;
        CpuClock cpu={0};
        cpu.Reset();
        cpu.Begin(GroupModel);
        CheckMesh();
        CHECK(cpuGroups.ticks[ModelDraw]>0 && !cpuGroups.ticks[ModelBones]);
        LONGLONG before=cpuGroups.ticks[ModelDraw];
        CheckSkin(tex);
        cpu.Stop();
        CHECK(cpuGroups.ticks[ModelDraw]>before && cpuGroups.ticks[ModelBones]>0);
        CHECK(cpuGroups.ticks[PoseConstDraw]>0 && cpuGroups.ticks[PoseConstBytes]>0);
        CHECK(cpuGroups.ticks[PoseTexDraw]>0 && cpuGroups.ticks[PosePackHits]==0);
        CHECK(cpuGroups.ticks[GroupModel]==cpuGroups.ticks[ModelMaterial]+cpuGroups.ticks[ModelDraw]+
              cpuGroups.ticks[ModelBones]+cpuGroups.ticks[ModelRest]);
        cpu.Reset();
        puts("PASS hardware model draw and bone timing");
    }
    tex->Release();
    g_instanceStream.Release();
}

int main(int argc, char** argv)
{
    const bool on12 = argc >= 2 && !strcmp(argv[1], "--on12");
    const bool mixed = argc >= 2 && !strcmp(argv[argc-1], "--mixed");
    CHECK(argc == 1 + (on12 ? 1 : 0) + (mixed ? 1 : 0));
    ClientLog_Init(NULL);
    CheckFieldMath();
    CheckVisibilityAB();
    CheckCpuGroups();
    CheckDetailGroups();
    CheckModelGroups();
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
    const DWORD legacy = D3DCREATE_MIXED_VERTEXPROCESSING | D3DCREATE_MULTITHREADED;
    const DWORD sw = D3DCREATE_SOFTWARE_VERTEXPROCESSING | D3DCREATE_MULTITHREADED;
    const DWORD preferred = VertexPath::Preferred(legacy,D3DDEVTYPE_HAL,caps);
    CHECK(VertexPath::Preferred(sw,D3DDEVTYPE_HAL,caps)==sw);
    CHECK(VertexPath::Preferred(legacy,D3DDEVTYPE_REF,caps)==legacy);
    D3DCAPS9 low = caps;
    low.MaxVertexShaderConst = 255;
    CHECK(VertexPath::Preferred(legacy,D3DDEVTYPE_HAL,low)==legacy);
    low = caps;
    low.DevCaps &= ~D3DDEVCAPS_HWTRANSFORMANDLIGHT;
    CHECK(VertexPath::Preferred(legacy,D3DDEVTYPE_HAL,low)==legacy);
    low = caps;
    low.VertexShaderVersion = D3DVS_VERSION(2,0);
    CHECK(VertexPath::Preferred(legacy,D3DDEVTYPE_HAL,low)==legacy);
    const DWORD flags = mixed ? legacy : preferred;
    OK(api->CreateDevice(0,D3DDEVTYPE_HAL,pp.hDeviceWindow,flags,&pp,&d));
    D3DDEVICE_CREATION_PARAMETERS params;
    OK(d->GetCreationParameters(&params));
    CHECK((params.BehaviorFlags & flags)==flags);
    VertexPath::State& vp = VertexPath::Current();
    vp.Init(d,flags);
    DWORD cached = ~0u;
    vp.Select(d,true,cached);
    CHECK(vp.software == ((flags & D3DCREATE_MIXED_VERTEXPROCESSING)!=0));
    CHECK(!!d->GetSoftwareVertexProcessing()==vp.software);
    vp.Select(d,false,cached);
    CHECK(!vp.software && !d->GetSoftwareVertexProcessing() && !vp.totals.failures);
    printf("PASS VP mode=%s flags=%X switches=%u\n", vp.Mode(), flags, vp.totals.switches);
    const bool active = GraphicsBackend::IsOn12(d);
    CHECK(!on12 || active);
    printf("Renderer requested=%s active=%s\n", on12 ? "D3D9On12" : "D3D9", active ? "D3D9On12" : "D3D9");
    CheckBones();
    CheckFieldDepth();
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
        CheckFieldDepth();
        Run();
    }
    CHECK(vp.totals.hwDraw && vp.totals.hwSkin && vp.totals.hwVertices);
    CHECK(!vp.totals.swDraw && !vp.totals.swVertices && !vp.totals.swSkin);
    printf("PASS VP draws=%u skin=%u vertices=%u\n",vp.totals.hwDraw,vp.totals.hwSkin,vp.totals.hwVertices);
    d->Release();
    api->Release();
    DestroyWindow(pp.hDeviceWindow);
    puts("PASS instancing and reset");
    ClientLog_Shutdown();
    return 0;
}

#include "FrameTiming.h"
#include "SkinLayoutCache.h"
#include "FieldVisibility.h"
#include "ModelEquipment.h"
#include "CrowdRender.h"
#include "GraphicsBackend.h"
#include "PerformanceLog.h"
#include "RenderSnapshot.h"
// Rendering counters stop before the overlay. Timings include the overlay and separate Present.
namespace PerformancePanel
{
    __declspec(thread) CpuGroups cpuGroups;
    static Monitor meter;
    static PerformanceLog perfLog;
    static CGFontTexture* font;
    static Counts baseline;
    static unsigned sceneCalls;
    static const char* renderer;
    static LARGE_INTEGER frequency, last;
    static bool dirty, collecting;
    static int fontHandle;
    static GpuClock clockGpu;
    static CpuClock clockCpu;
    static LARGE_INTEGER presentStart;
    static Counts finalCounts;
    static unsigned finalCalls, finalUsers;
    static bool captured, initialInstancing;
    static unsigned runId;
    static unsigned previousCloth, previousKeyHit, previousKeyMiss;
    static bool haveClothBaseline;

    static Counts Snapshot()
    {
        Counts c = { g_instanceStream.skinItems, g_instanceStream.meshItems, g_instanceStream.glyphItems,
                     g_instanceStream.skinDraws, g_instanceStream.meshDraws, g_instanceStream.glyphDraws };
        c.vp = VertexPath::Current().totals;
        c.stateGets = g_instanceStream.stateGets;
        c.stateSets = g_instanceStream.stateSets;
        c.stateReuses = g_instanceStream.stateReuses;
        c.layoutHits = SkinLayoutCache::Get().hits;
        c.layoutMisses = SkinLayoutCache::Get().misses;
        c.layoutBypass = SkinLayoutCache::Get().bypass;
        c.materialHits = SkinLayoutCache::Get().materialHits;
        c.materialMisses = SkinLayoutCache::Get().materialMisses;
        c.boneShared = BonePalette::Counters().shared;
        c.boneUploads = BonePalette::Counters().uploads;
        c.boneSkipped = BonePalette::Counters().skipped;
        c.boneRowsSaved = BonePalette::Counters().savedRows;
        c.poseUploads = g_instanceStream.poseUploads;
        c.poseReuses = g_instanceStream.poseReuses;
        c.particles = g_instanceStream.particleItems;
        c.particleCalls = g_instanceStream.particleDraws;
        c.particleMotion = g_instanceStream.particleMotion;
        c.particleFallback = g_instanceStream.particleFallback;
        c.terrainQueries = FieldVisibility::totals.terrainQueries;
        c.terrainHidden = FieldVisibility::totals.terrainHidden;
        c.actorQueries = FieldVisibility::totals.actorQueries;
        c.candidates = FieldVisibility::totals.candidates;
        c.usersHidden = FieldVisibility::totals.users;
        c.mobsHidden = FieldVisibility::totals.mobs;
        c.equipmentHidden = FieldVisibility::totals.equipment;
        return c;
    }

    static void Reset(Monitor::Phase phase, Monitor::Test target = Monitor::Instancing)
    {
        perfLog.Flush(meter);
        if (phase == Monitor::Interrupted && meter.Running())
            target = meter.test;
        FieldVisibility::SetPaused(false, phase == Monitor::WarmOn && target == Monitor::Occlusion);
        if (phase == Monitor::WarmOn)
        {
            initialInstancing = g_instanceStream.enabled;
            ++runId;
        }
        g_instanceStream.paused = false;
        collecting = false;
        captured = false;
        clockCpu.Reset();
        clockGpu.Reset();
        last.QuadPart = 0;
        meter.Reset(phase, target);
        dirty = true;
    }

    static void Interrupt()
    {
        Reset(meter.Running() ? Monitor::Interrupted : Monitor::Live);
        renderer = NULL;
        delete font;
        font = NULL;
        fontHandle = 0;
    }

    static bool showDetails = false;

    void TogglePoseTexture()
    {
        if (meter.Running()) return;
        Reset(Monitor::Live);
        if (CycleEnabled())
        {
            if (CycleVerify()) CycleVerify() = false;
            else { CycleVerify() = true; CycleEnabled() = false; PreferPoseTexture() = false; }
        }
        else if (PreferPoseTexture()) { CycleEnabled() = true; CycleVerify() = true; }
        else { PreferPoseTexture() = true; CycleVerify() = true; }
        meter.visible = showDetails = dirty = true;
    }

    void ToggleCrowdBudget()
    {
        if (meter.Running()) return;
        Reset(Monitor::Live);
        CrowdRender::DetailBudget() = !CrowdRender::DetailBudget();
        meter.visible = dirty = true;
    }

    void CaptureAll()
    {
        int fxaa = 1, cas = 35, vibrance = 15, deband = 1;
        char iniPath[MAX_PATH];
        if (GraphicsBackend::ConfigPath(iniPath))
        {
            fxaa = GetPrivateProfileIntA("Graphics", "FXAA", 1, iniPath);
            cas = GetPrivateProfileIntA("Graphics", "CAS", 35, iniPath);
            vibrance = GetPrivateProfileIntA("Graphics", "Vibrance", 15, iniPath);
            deband = GetPrivateProfileIntA("Graphics", "Deband", 1, iniPath);
        }
        const char* poseMode = CycleEnabled() ? (CycleVerify() ? "cycle" : "cycle_fast")
                                              : (PreferPoseTexture() ? "texture" : "auto");
        const int width = (int)g_fBackBufferWidth;
        const int height = (int)g_fBackBufferHeight;
        const bool wasRunning = meter.Running();
        const RenderSnapshot::Frame& snap = RenderSnapshot::Current().ReadFrame();
        ClientLog_Write(CLOG_RENDER, "PERF_FULL",
            "action=%s renderer=%s size=%dx%d vp=%s instancing=%u palette=%s pose_mode=%s crowd_budget=%u fxaa=%d cas=%d vibrance=%d deband=%d snapshot_api=1 snap_cmds=%u snap_drop=%u snap_grp=%u snap_skin=%u snap_stat=%u snap_dyn=%u snap_lbl=%u snap_ui=%u anim_pool_api=1 skin_mt_workers=%u",
            wasRunning ? "stop" : "start",
            renderer ? renderer : (GraphicsBackend::Requested() ? "D3D9On12" : "D3D9"),
            width, height,
            VertexPath::Current().Mode(),
            (unsigned)g_instanceStream.enabled,
            LegacyPalette() ? "legacy" : "packed",
            poseMode,
            (unsigned)CrowdRender::DetailBudget(),
            fxaa, cas, vibrance, deband,
            snap.commandCount, snap.droppedCommands,
            snap.CountKind(RenderSnapshot::CMD_SKIN_GROUP),
            snap.CountKind(RenderSnapshot::CMD_SKIN_SINGLE),
            snap.CountKind(RenderSnapshot::CMD_STATIC_MESH),
            snap.CountKind(RenderSnapshot::CMD_DYNAMIC_MESH),
            snap.CountKind(RenderSnapshot::CMD_WORLD_LABEL),
            snap.CountKind(RenderSnapshot::CMD_UI_QUAD),
            PerformancePanel::SkinWorkers());
        // Flush any accumulated PERF / PERF_STATE / PERF_DETAIL / PERF_MOD immediately.
        perfLog.Flush(meter);
        if (wasRunning)
        {
            Reset(Monitor::Live);
        }
        else
        {
            Reset(g_instanceStream.enabled ? Monitor::WarmOn : Monitor::Live, Monitor::Instancing);
        }
        meter.visible = true;
        showDetails = true;
        dirty = true;
    }

    void ToggleDetails(bool changePalette)
    {
        if (changePalette && meter.Running()) return;
        if (changePalette || !meter.visible)
        {
            // Flush the previous path before changing its log label.
            Reset(Monitor::Live);
            if (changePalette) LegacyPalette() = !LegacyPalette();
            showDetails = true;
        }
        else showDetails = !showDetails;
        meter.visible = true;
        dirty = true;
    }

    void Toggle(bool compare, bool occlusion)
    {
        if (compare)
        {
            showDetails = false;
            meter.visible = true;
            Monitor::Test target = occlusion ? Monitor::Occlusion : Monitor::Instancing;
            if (meter.Running() && meter.test == target)
                Reset(Monitor::Live);
            else
                Reset(occlusion || g_instanceStream.enabled ? Monitor::WarmOn : Monitor::Interrupted, target);
        }
        else
        {
            meter.visible = !meter.visible;
            Reset(Monitor::Live);
            if (!meter.visible) { LegacyPalette() = false; PreferPoseTexture() = false; CycleEnabled() = false; CycleVerify() = true; showDetails = false; }
        }
    }

    void CancelFrame()
    {
        haveClothBaseline = false;
        clockCpu.Reset();
        if (last.QuadPart || clockGpu.ready || meter.Running() || collecting || captured)
            Reset(meter.Running() ? Monitor::Interrupted : Monitor::Live);
    }

    void UpdateTiming(bool start)
    {
        if (meter.visible && g_pCGInterface && g_pLocalPlayer && g_bAppActive)
        {
            if (start)
                clockCpu.Begin(GroupUpdate);
            else
                clockCpu.Stop();
        }
    }

    void StartFrame()
    {
        if (!meter.visible || !g_pCGInterface || !g_pLocalPlayer || !g_bAppActive)
        {
            CancelFrame();
            return;
        }
        Equipment().Reset();
        clockCpu.Begin();
        if (clockGpu.Init(g_RStateMgr.m_pDevice))
        {
            clockGpu.Poll(meter);
            if (last.QuadPart)
                clockGpu.Begin(meter.period, meter.phase);
        }
    }

    static void Begin()
    {
        // Reset before either outdoor or dungeon drawing, even with the panel closed.
        CICUser::s_nRenderCount = 0;
        CrowdRender::WaterStats().rendered = CrowdRender::WaterStats().reused = 0;
        collecting = meter.visible && g_pCGInterface && g_pLocalPlayer && g_bAppActive;
        if (!collecting)
        {
            CancelFrame();
            return;
        }
        if (!frequency.QuadPart)
            QueryPerformanceFrequency(&frequency);
        if (!frequency.QuadPart || !meter.ValidConfig(g_instanceStream.enabled, initialInstancing))
        {
            Reset(Monitor::Interrupted);
            return;
        }
        baseline = Snapshot();
        // Cloth updates also run before Begin. Include the preceding update once.
        if (haveClothBaseline)
        {
            baseline.vp.cloth = previousCloth;
            baseline.vp.keyHit = previousKeyHit;
            baseline.vp.keyMiss = previousKeyMiss;
        }
        VertexPath::State& vp = VertexPath::Current();
        if (vp.flags & D3DCREATE_MIXED_VERTEXPROCESSING)
            vp.software = g_RStateMgr.m_pDevice->GetSoftwareVertexProcessing() != FALSE;
        if (!renderer)
            renderer = GraphicsBackend::IsOn12(g_pd3dDevice) ? "D3D9On12" : "D3D9";
        sceneCalls = 0;
        g_instanceStream.paused = meter.PauseInstances();
        FieldVisibility::SetPaused(meter.PauseOcclusion());
    }

    static void End()
    {
        // Keep panel rendering identical in both benchmark phases.
        g_instanceStream.paused = false;
        if (!collecting)
            return;
        collecting = false;
        finalCalls = g_RStateMgr.m_nDrawCallCount;
        finalUsers = (unsigned)CICUser::s_nRenderCount;
        finalCounts = Snapshot();
        previousCloth = finalCounts.vp.cloth;
        previousKeyHit = finalCounts.vp.keyHit;
        previousKeyMiss = finalCounts.vp.keyMiss;
        haveClothBaseline = true;
        Equipment().Tally(finalCounts.gear, finalCounts.mods, cpuGroups.ticks);
        finalCounts.gearIncomplete = Equipment().incomplete ? 1 : 0;
        finalCounts.characters = CClassLink<CICharactor>::ms_nCount;
        finalCounts.reflections = CrowdRender::WaterStats().rendered;
        finalCounts.reused = CrowdRender::WaterStats().reused;
        captured = true;
    }

    void BeforePresent()
    {
        clockGpu.End();
        if (!captured)
            return;
        clockCpu.Stop();
        if (!QueryPerformanceCounter(&presentStart))
            CancelFrame();
    }

    void AfterPresent(bool success)
    {
        if (!captured)
            return;
        captured = false;
        LARGE_INTEGER now;
        if (!success || !QueryPerformanceCounter(&now) || !meter.ValidConfig(g_instanceStream.enabled, initialInstancing))
        {
            Reset(Monitor::Interrupted);
            return;
        }
        double parts[SampleCount] = {0};
        const bool validGroups = !cpuGroups.failed && !Equipment().incomplete;
        const double cpu = clockCpu.Finish(frequency.QuadPart, parts);
        if (last.QuadPart)
        {
            double elapsed = (now.QuadPart - last.QuadPart) * 1000.0 / frequency.QuadPart;
            if (elapsed <= 0 || elapsed > 1000)
            {
                CancelFrame();
                return;
            }
            const double present = (now.QuadPart - presentStart.QuadPart) * 1000.0 / frequency.QuadPart;
            Monitor::Phase old = meter.phase;
            const D3DPRESENT_PARAMETERS& pp = g_pCamera->m_d3dpp;
            PerformanceLog::Context ctx = { "on", pp.PresentationInterval, pp.BackBufferCount, renderer,
                pp.BackBufferWidth, pp.BackBufferHeight, CrowdRender::WaterStats().size };
            ctx.SetPhase(meter, g_instanceStream.enabled, runId);
            perfLog.BeforeSample(meter, elapsed, g_instanceStream.enabled != 0, ctx);
            meter.Sample(elapsed, finalCalls, sceneCalls, finalUsers,
                         g_GlobalObj.m_bManyCharacters != 0, baseline, finalCounts, cpu, present, validGroups ? parts : NULL);
            if (old == Monitor::MeasureOff && meter.phase == Monitor::Result)
            {
                FieldVisibility::SetPaused(false);
                PerformanceLog::Summaries(meter,ctx,initialInstancing);
            }
            if (old != meter.phase || !meter.live.frames)
                dirty = true;
        }
        last = now;
    }

    static const wchar_t* Hint(const Window& w)
    {
        switch (w.Estimate())
        {
        case Cpu: return L"CPU (ana i\u015f par\u00e7ac\u0131\u011f\u0131)";
        case Gpu: return L"GPU";
        case PresentWait: return L"Present";
        case Mixed: return L"Karma veya kare s\u0131n\u0131r\u0131";
        default: return clockGpu.failed ? L"GPU zamanlamas\u0131 yok" : L"Yetersiz veri";
        }
    }

    static void Times(const Window& w, wchar_t* text, size_t size)
    {
        wchar_t cpu[24] = L"--", gpu[24] = L"--";
        if (w.cpuSamples)
            StringCchPrintfW(cpu, _countof(cpu), L"%.2f", w.CpuMs());
        if (w.gpuSamples)
            StringCchPrintfW(gpu, _countof(gpu), L"%.2f", w.GpuMs());
        StringCchPrintfW(text, size, L"CPU %s ms    GPU %s ms", cpu, gpu);
    }

    static void UpdateOcclusionText()
    {
        wchar_t text[1024];
        const wchar_t* instances = initialInstancing ? L"ON" : L"OFF";
        if (meter.Running())
        {
            const bool warm = meter.phase == Monitor::WarmOn || meter.phase == Monitor::WarmOff;
            const Window& run = meter.Paused() ? meter.off : meter.on;
            const Window& w = meter.display;
            StringCchPrintfW(text,_countof(text),
                L"  OCCLUSION A/B  #%u    %s  \n"
                L"  Instancing %s   |   %s %.1f/%.0f sn  \n"
                L"  %.1f FPS    %.0f draw    %.0f karakter  \n"
                L"  Model %.2f ms    G\u00f6r\u00fcn\u00fcrl\u00fck %.2f ms  \n"
                L"  Sorgu   harita %.1f   akt\u00f6r %.1f  \n"
                L"  Elenen   oyuncu %.1f   mob %.1f  \n"
                L"  Kameray\u0131 sabit tut, oyunda kal  \n"
                L"  Ctrl+Shift+F9  |  \u0130ptal  ",
                runId, meter.Paused() ? L"B  OFF" : L"A  ON", instances,
                warm ? L"Haz\u0131rl\u0131k" : L"Test", (warm ? meter.warm : run.ms)/1000.0, warm ? 1.0 : 10.0,
                w.Fps(),w.Average(w.calls),w.Average(w.characters),w.GroupMs(GroupModel),w.GroupMs(GroupVisibility),
                w.Average(w.terrainQueries),w.Average(w.actorQueries),w.Average(w.usersHidden),w.Average(w.mobsHidden));
        }
        else if (meter.phase == Monitor::Result)
        {
            const Window& a = meter.on;
            const Window& b = meter.off;
            const wchar_t* note = !meter.CleanOff() ? L"B faz\u0131nda eleme var, tekrar edin" :
                !meter.HasQueries() ? L"Sorgu yok, sonu\u00e7 ge\u00e7ersiz" :
                !a.actorQueries ? L"Yaln\u0131z harita sorgusu var" :
                !a.usersHidden && !a.mobsHidden ? L"Karakter elemesi yok" : L"Test tamamland\u0131";
            wchar_t groups[160] = L"  CPU grup \u00f6rnekleri eksik  ";
            if (meter.GroupCoverage())
                StringCchPrintfW(groups,_countof(groups),
                    L"  Model ms        %.3f   /   %.3f  \n  G\u00f6r\u00fcn\u00fcrl\u00fck ms  %.3f   /   %.3f  ",
                    a.GroupMs(GroupModel),b.GroupMs(GroupModel),a.GroupMs(GroupVisibility),b.GroupMs(GroupVisibility));
            StringCchPrintfW(text,_countof(text),
                L"  OCCLUSION #%u   |   Instancing %s  \n"
                L"  Kare ort.       A ON   /   B OFF  \n"
                L"  FPS             %.2f   /   %.2f  \n"
                L"  Draw            %.1f   /   %.1f  \n"
                L"  Karakter        %.1f   /   %.1f  \n"
                L"%s\n"
                L"  Sorgu           %.1f   /   %.1f  \n"
                L"  Elenen harita   %.1f   /   %.1f  \n"
                L"  Oyuncu          %.1f   /   %.1f  \n"
                L"  Mob             %.1f   /   %.1f  \n"
                L"  Ekipman         %.1f   /   %.1f  \n"
                L"  A-B   FPS %+.2f%%   Draw %+.1f  \n"
                L"  %s  \n  Ctrl+Shift+F9  |  Tekrar  ",
                runId,instances,a.Fps(),b.Fps(),a.Average(a.calls),b.Average(b.calls),
                a.Average(a.characters),b.Average(b.characters),groups,
                a.Average(a.actorQueries+a.terrainQueries),b.Average(b.actorQueries+b.terrainQueries),
                a.Average(a.terrainHidden),b.Average(b.terrainHidden),
                a.Average(a.usersHidden),b.Average(b.usersHidden),a.Average(a.mobsHidden),b.Average(b.mobsHidden),
                a.Average(a.equipmentHidden),b.Average(b.equipmentHidden),meter.FpsDelta(),meter.DrawDelta(),note);
        }
        else
            StringCchCopyW(text,_countof(text),L"  Occlusion testi kesildi  \n  Ctrl+Shift+F9  |  Tekrar  ");
        font->SetText(text);
    }

    static void GearText(const Window& sample, bool result, wchar_t* out, size_t length)
    {
        static const wchar_t* const labels[] = {
            L"G\u00f6nderilmedi", L"Kapal\u0131", L"Kalabal\u0131k kapal\u0131", L"Ba\u011flam / shader", L"Nokta \u0131\u015f\u0131k", L"Binek", L"Dekor",
            L"Tezgah / bekleme", L"Kuyruk dolu", L"Model ko\u015fulu", L"Model bayra\u011f\u0131", L"Renk / alfa", L"\u0130z efekti", L"Kuyrukta",
            L"Tek karakter", L"Render durumu", L"D\u00f6n\u00fc\u015f\u00fcm", L"Geometri yok", L"Par\u00e7a paleti", L"Modifiye / parlama", L"Kapasite", L"Geometri", L"\u00c7izim ge\u00e7i\u015fi",
            L"Veri d\u00fczeni", L"Ortak mesh yok", L"LOD / materyal", L"Palet / e\u015f eksik", L"Materyal / aral\u0131k", L"Kemik s\u0131n\u0131r\u0131 / poz", L"GPU \u00e7izim hatas\u0131"
        };
        C_ASSERT(_countof(labels) == GearPartial);
        // Disabled and never submitted are not failed GPU draws.
        int top[3] = {-1,-1,-1};
        for (int i = GearCrowd; i < GearPartial; ++i)
        {
            if (!sample.gear[i]) continue;
            for (int j=0; j<3; ++j)
            {
                if (top[j] >= 0 && sample.gear[top[j]] >= sample.gear[i]) continue;
                for (int k=2; k>j; --k) top[k] = top[k-1];
                top[j] = i;
                break;
            }
        }
        StringCchPrintfW(out,length,
            L"EK\u0130PMAN / kare %s%s  %.1f\n  Tam %.1f  K\u0131smi %.1f  Kapal\u0131 %.1f\n  G\u00f6nderilmedi %.1f  Ret %.1f",
            result ? L"(A)" : L"", sample.gearIncomplete ? L" EKS\u0130K" : L"", sample.GearTotal(),
            sample.Gear(GearFull), sample.Gear(GearPartial), sample.Gear(GearOff),
            sample.Gear(GearUnsubmitted), sample.GearTotal() - sample.Gear(GearFull) -
            sample.Gear(GearPartial) - sample.Gear(GearOff) - sample.Gear(GearUnsubmitted));
        for (int n=0; n<3 && top[n]>=0; ++n)
        {
            wchar_t line[96];
            StringCchPrintfW(line,_countof(line),L"\n  %d. %s  %.1f",n+1,labels[top[n]],sample.Average(sample.gear[top[n]]));
            StringCchCatW(out,length,line);
        }
        if (sample.gear[GearUnique])
        {
            wchar_t peers[96];
            StringCchPrintfW(peers,_countof(peers),L"\n  Tek %.0f  Farkli %.0f  Ayni %.0f",
                             sample.Mod(ModSolo),sample.Mod(ModOtherSet),sample.Mod(ModSameSet));
            StringCchCatW(out,length,peers);
        }
        static const wchar_t* const fields[] = {
            L"", L"baglam", L"veri", L"esik", L"detay", L"imza", L"baslik", L"tur", L"hedef",
            L"handle", L"renderer", L"doku", L"islem", L"secici", L"efekt", L"indeks", L"materyal/LOD"
        };
        C_ASSERT(_countof(fields)==GdCount);
        for (int group=0; group<2; ++group)
        {
            int best = GdNone;
            for (int d=group ? GdEffectMismatch : GdContext; d<(group ? GdCount : GdEffectMismatch); ++d)
                if (sample.mods[ModDetail+d-1] && (!best || sample.mods[ModDetail+d-1]>sample.mods[ModDetail+best-1]))
                    best=d;
            if (best)
            {
                wchar_t line[96];
                StringCchPrintfW(line,_countof(line),L"\n  %s ret  %s %.1f",group ? L"Mesh" : L"Env",
                                 fields[best],sample.Mod(ModDetail+best-1));
                StringCchCatW(out,length,line);
            }
        }
        if (!sample.gear[GearModifier]) return;
        static const wchar_t* const names[] = {
            L"Mtrl", L"MultiTex", L"TexAni", L"EnvMap", L"BumpEnv", L"Particle", L"Sound",
            L"DyJoint", L"DyVertex", L"DyLattice", L"MultiTexRev", L"EquipPow", L"Bilinmeyen", L"Karma"
        };
        static const wchar_t* const reasons[] = {
            L"Ge\u00e7ersiz", L"\u00c7oklu", L"Di\u011fer tip", L"Veri yok", L"Ba\u011flant\u0131", L"Ba\u011flam",
            L"Tan\u0131m", L"Shader", L"Renk op0", L"Renk op1", L"Doku"
        };
        C_ASSERT(_countof(names)==McCount);
        C_ASSERT(_countof(reasons)==MrCount);
        wchar_t detail[96];
        StringCchPrintfW(detail,_countof(detail),L"\n  MOD / kare   Aktif %.1f  Anim %.1f",
                         sample.Mod(ModFrom+MsActive),sample.Mod(ModFrom+MsAnimation));
        StringCchCatW(out,length,detail);
        unsigned used = 0;
        for (int rank=0; rank<3; ++rank)
        {
            int best = -1;
            for (int k=0; k<McCount; ++k)
                if (!(used & (1u<<k)) && sample.mods[k] && (best<0 || sample.mods[k]>sample.mods[best])) best=k;
            if (best<0) break;
            used |= 1u<<best;
            StringCchPrintfW(detail,_countof(detail),L"\n  %d. %s  %.1f",rank+1,names[best],sample.Mod(best));
            StringCchCatW(out,length,detail);
        }
        int why=0;
        for (int r=1; r<MrCount; ++r)
            if (sample.mods[ModWhy+r]>sample.mods[ModWhy+why]) why=r;
        StringCchPrintfW(detail,_countof(detail),L"\n  En s\u0131k ret  %s  %.1f",reasons[why],sample.Mod(ModWhy+why));
        StringCchCatW(out,length,detail);
    }

    static void UpdateText()
    {
        const Window& w = meter.display;
        wchar_t timing[96];
        Times(w, timing, _countof(timing));
        wchar_t status[512] = L"Ctrl+Shift+F9  |  Occlusion A/B\nCtrl+Shift+F11  |  Instancing A/B";
        if (meter.test == Monitor::Occlusion && meter.phase != Monitor::Live)
        {
            UpdateOcclusionText();
            return;
        }
        if (!g_instanceStream.enabled)
            StringCchCopyW(status, _countof(status), L"Instancing kapal\u0131\nCtrl+Shift+F9  |  Occlusion A/B");
        else if (meter.Running())
        {
            const bool warm = meter.phase == Monitor::WarmOn || meter.phase == Monitor::WarmOff;
            const Window& run = meter.Paused() ? meter.off : meter.on;
            StringCchPrintfW(status, _countof(status), L"%s  %s  |  %.1f / %.0f sn\nKameray\u0131 sabit tut  |  Ctrl+Shift+F11 iptal",
                      meter.Paused() ? L"B  OFF" : L"A  ON", warm ? L"Haz\u0131rl\u0131k" : L"Test",
                      (warm ? meter.warm : run.ms) / 1000.0, warm ? 1.0 : 10.0);
        }
        else if (meter.phase == Monitor::Result)
        {
            const Window& a = meter.on;
            const Window& b = meter.off;
            wchar_t on[96], off[96];
            Times(a, on, _countof(on));
            Times(b, off, _countof(off));
            StringCchPrintfW(status, _countof(status),
                L"A/B  |  FPS   /   Draw   /   Oyuncu\n"
                L"ON     %.1f    /    %.0f    /    %.1f\n"
                L"OFF   %.1f    /    %.0f    /    %.1f\n"
                L"ON    %s\nOFF  %s\n"
                L"ON    %s\nOFF  %s\n"
                L"FPS fark\u0131  %+.1f%%  |  Draw fark\u0131  %+.0f\n%s",
                a.Fps(),a.Average(a.calls),a.Average(a.users),
                b.Fps(),b.Average(b.calls),b.Average(b.users),
                on,off,Hint(a),Hint(b),
                100.0 * (a.Fps() / b.Fps() - 1),a.Average(a.calls)-b.Average(b.calls),
                !a.Saved() ? L"Uygun instancing grubu bulunamad\u0131" :
                a.crowded == a.frames && b.crowded == b.frames ?
                    L"Kalabal\u0131k modu aktif" : L"Kalabal\u0131k modu s\u00fcrekli aktif de\u011fildi");
        }
        else if (meter.phase == Monitor::Interrupted)
            StringCchCopyW(status, _countof(status), L"Test kesildi  |  Ctrl+Shift+F11 tekrar");

        const D3DPRESENT_PARAMETERS& pp = g_pCamera->m_d3dpp;
        const wchar_t* interval = pp.PresentationInterval == D3DPRESENT_INTERVAL_IMMEDIATE ? L"OFF" :
            pp.PresentationInterval == D3DPRESENT_INTERVAL_DEFAULT ? L"DEFAULT" :
            pp.PresentationInterval == D3DPRESENT_INTERVAL_ONE ? L"ON" :
            pp.PresentationInterval == D3DPRESENT_INTERVAL_TWO ? L"2x" :
            pp.PresentationInterval == D3DPRESENT_INTERVAL_THREE ? L"3x" : L"4x";
        if (showDetails)
        {
            wchar_t detail[1536];
            StringCchPrintfW(detail,_countof(detail),
                L"  CPU DETAY   Ctrl+F10   %u/%u  \n"
                L"  %.1f FPS   Model %.2f   Kemik %.2f ms  \n"
                L"  Palet %s   Ctrl+Shift+F10  \n"
                L"  Poz %s   Ctrl+Shift+F8  \n"
                L"  Kalabal\u0131k %s   Ctrl+Shift+F7  \n"
                L"  Sabit %.1f   Doku %.1f   Geri %.1f  \n"
                L"  Poz KiB sabit %.2f   doku %.2f  \n"
                L"  Doku kilit %.4f ms   Sat\u0131r %.1f  \n"
                L"  Ortak palet %.1f   Y\u00fckleme %.1f  \n"
                L"  Anim GPU %.1f   Ret %.1f  \n"
                L"  Sapma %.1f   Ortak %.1f   Atla %.1f   Klip %.1f  \n"
                L"  Model kalan %.3f ms   |   ms / adet  \n"
                L"  Aday tarama  %.3f / %.1f  \n"
                L"  Mesh ve materyal  %.3f / %.1f  \n"
                L"  D\u00f6n\u00fc\u015f\u00fcm  %.3f / %.1f  \n"
                L"  Durum geri alma  %.3f / %.1f  \n"
                L"  Callback  %.3f / %.1f  \n"
                L"  \u0130sim toplam %.3f ms  \n"
                L"  \u0130sim haz\u0131rlama  %.3f / %.1f  \n"
                L"  Glif atlas\u0131  %.3f / %.1f  \n"
                L"  Yaz\u0131 g\u00f6nderim  %.3f / %.1f  \n"
                L"  Materyal grup %.1f   \u00d6rnek %.1f  \n"
                L"  Karma efekt \u00f6rnek %.1f  \n"
                L"  G\u00f6nderilmedi %.1f / kare  \n"
                L"  G\u00f6r\u00fcnmez %.1f   \u00d6zel %.1f  \n"
                L"  Kuyru\u011fa ula\u015fmad\u0131 %.1f  \n  %s  ",
                w.groupSamples,w.frames,w.Fps(),w.GroupMs(GroupModel),w.GroupMs(ModelBones),
                LegacyPalette() ? L"eski" : L"yeni",CycleEnabled() ? (CycleVerify() ? L"anim" : L"anim_fast") : PreferPoseTexture() ? L"doku" : L"otomatik",
                CrowdRender::DetailBudget() ? L"ON" : L"OFF",
                w.GroupMs(PoseConstDraw),w.GroupMs(PoseTexDraw),w.GroupMs(PoseFallback),
                w.GroupMs(PoseConstBytes)/1024,w.GroupMs(PoseBytes)/1024,
                w.GroupMs(PoseLock),w.GroupMs(PoseHits),w.GroupMs(PosePackHits),w.Average(w.poseUploads),
                w.GroupMs(CycleItems),w.GroupMs(CycleRejected),w.GroupMs(CycleErrors),w.GroupMs(CycleCache),w.GroupMs(CycleSkipped),w.GroupMs(CycleClipHits),
                w.GroupMs(ModelRest),
                w.GroupMs(Scan),w.GroupMs(ScanN),
                w.GroupMs(Match),w.GroupMs(MatchN),
                w.GroupMs(TransformPrep),w.GroupMs(TransformN),
                w.GroupMs(RestorePass),w.GroupMs(RestoreN),
                w.GroupMs(CallbackPass),w.GroupMs(CallbackN),
                w.GroupMs(GroupNames),
                w.GroupMs(NamePrepare),w.GroupMs(PrepareN),
                w.GroupMs(NameAtlas),w.GroupMs(AtlasN),
                w.GroupMs(NameSubmit),w.GroupMs(SubmitN),
                w.GroupMs(SlotBatches),w.GroupMs(SlotInstances),w.GroupMs(MixedInstances),
                w.Gear(GearUnsubmitted),w.GroupMs(HiddenGear),w.GroupMs(SpecialGear),w.GroupMs(NoQueueGear),status);
            font->SetText(detail);
            return;
        }
        wchar_t gear[896];
        const bool result = meter.phase == Monitor::Result;
        GearText(result ? meter.on : w, result, gear, _countof(gear));
        wchar_t text[3072];
        StringCchPrintfW(text, _countof(text),
            L"  Ctrl+F11   |   Ctrl+F10 Detay  \n"
            L"  %.1f FPS     %.2f ms    Maks. %.1f ms  \n"
            L"  %s  \n"
            L"  Present %.2f ms    Maks. %.2f ms  \n"
            L"  %s VSync %s   BB %u   GPU %u/%u  \n"
            L"  Olas\u0131 s\u0131n\u0131r   %s  \n"
            L"  Draw / kare    %.0f     3D  %.0f  \n"
            L"  Oyuncu %.0f    Karakter %.0f/%u  \n"
            L"  Kalabal\u0131k %s    Su %u  |  %u / %u  \n"
            L"  CPU ms/kare    %u/%u  \n"
            L"  G\u00fcncelleme %.2f   Anim. %.2f  \n"
            L"  Karakter %.2f   Model %.2f  \n"
            L"  G\u00f6r\u00fcn\u00fcrl\u00fck %.2f   D\u00fcnya %.2f  \n"
            L"  G\u00f6lge %.2f   Su %.2f  \n"
            L"  Efekt %.2f   \u0130sim %.2f  \n"
            L"  Aray\u00fcz %.2f   Di\u011fer %.2f  \n"
            L"  MODEL ms/kare  (ekipman dahil)  \n"
            L"  Materyal %.2f    Kemik %.2f  \n"
            L"  Draw %.2f    Kalan %.2f  \n"
            L"  Ekipman pay\u0131 %.2f ms  \n"
            L"  VP %S HW/SW %.0f/%.0f  \n"
            L"  Skin HW/SW %.0f/%.0f  \n"
            L"  Vtx HW/SW %.0f/%.0f  \n"
            L"  Kumas CPU/GPU %.0f/%.0f  \n"
            L"  Kumas draw %.0f VP hata %.0f  \n"
            L"  Anim ortak/yeni %.0f/%.0f  \n"
            L"  GPU INSTANCING    %s  \n"
            L"  \u00d6rnek / Draw     |     Kare ort.  \n"
            L"  \u0130skelet       %.1f  /  %.1f  \n"
            L"  Statik         %.1f  /  %.1f  \n"
            L"  Yaz\u0131           %.1f  /  %.1f  \n"
            L"  Tahmini tasarruf    %.1f draw  \n"
            L"  DX9 atlanan Get %.0f Set %.0f  \n"
            L"  Durum tekrar kullanimi %.0f  \n"
            L"  Mesh isabet/kayip %.0f/%.0f  \n"
            L"  Mat. isabet/kayip %.0f/%.0f  \n"
            L"  Kemik ortak %.0f satir kaz. %.0f  \n"
            L"  Palet yaz/atla %.0f/%.0f  \n"
            L"  %s  \n"
            L"  Par\u00e7ac\u0131k GPU %.1f / %.1f draw  \n"
            L"  FX hareket %.1f   CPU quad %.1f  \n"
            L"  Harita sorgu %.1f  Eleme %.1f  \n"
            L"  Akt\u00f6r aday %.1f  Sorgu %.1f  \n"
            L"  Elenen oyuncu %.1f  Mob %.1f  \n"
            L"  Elenen ekipman %.1f  \n"
            L"  %s  ",
            w.Fps(),w.Average(w.ms),w.peak,timing,w.Average(w.present),w.peakPresent,
            GraphicsBackend::IsOn12(g_pd3dDevice) ? L"D3D9On12" : L"D3D9",
            interval,pp.BackBufferCount,w.gpuSamples,w.frames,Hint(w),
            w.Average(w.calls),w.Average(w.world),
            w.Average(w.users),w.Average(w.characters),(unsigned)CrowdRender::CharacterThreshold,
            g_GlobalObj.m_bManyCharacters ? L"ON" : L"OFF",CrowdRender::WaterStats().size,
            (unsigned)w.reflections,(unsigned)w.reused,
            w.groupSamples,w.frames,
            w.GroupMs(GroupUpdate), w.GroupMs(GroupAnim), w.GroupMs(GroupCharacter), w.GroupMs(GroupModel),
            w.GroupMs(GroupVisibility), w.GroupMs(GroupWorld), w.GroupMs(GroupShadow), w.GroupMs(GroupWater),
            w.GroupMs(GroupEffects), w.GroupMs(GroupNames), w.GroupMs(GroupUI), w.GroupMs(GroupOther),
            w.GroupMs(ModelMaterial), w.GroupMs(ModelBones), w.GroupMs(ModelDraw),
            w.GroupMs(ModelRest), w.GroupMs(ModelEquipment),
            VertexPath::Current().Mode(),w.Average(w.hwDraw),w.Average(w.swDraw),
            w.Average(w.hwSkin),w.Average(w.swSkin),
            w.Average(w.hwVertices),w.Average(w.swVertices),
            w.Average(w.cloth),w.Average(w.gpuCloth),w.Average(w.clothDraws),w.Average(w.failures),
            w.Average(w.keyHit),w.Average(w.keyMiss),
            !g_instanceStream.enabled ? L"N/A" : meter.PauseInstances() ? L"OFF" : L"ON",
            w.Average(w.skin),w.Average(w.skinCalls),w.Average(w.mesh),w.Average(w.meshCalls),
            w.Average(w.glyph),w.Average(w.glyphCalls),w.Saved(),
            w.Average(w.stateGets),w.Average(w.stateSets),w.Average(w.stateReuses),
            w.Average(w.layoutHits),w.Average(w.layoutMisses),
            w.Average(w.materialHits),w.Average(w.materialMisses),
            w.Average(w.boneShared),w.Average(w.boneRowsSaved),
            w.Average(w.boneUploads+w.poseUploads),w.Average(w.boneSkipped+w.poseReuses),gear,
            w.Average(w.particles),w.Average(w.particleCalls),
            w.Average(w.particleMotion),w.Average(w.particleFallback),
            w.Average(w.terrainQueries), w.Average(w.terrainHidden),
            w.Average(w.candidates), w.Average(w.actorQueries),
            w.Average(w.usersHidden), w.Average(w.mobsHidden), w.Average(w.equipmentHidden),status);
        font->SetText(text);
    }

    static void Draw(int handle)
    {
        if (!handle)
            return;
        if (!font)
        {
            font = new CGFontTexture;
            font->SetAllColorSlots(0xffd8f4ff);
            font->SetBackColor(0xd8101c29);
            font->SetLineSpacing(3);
            dirty = true;
        }
        if (dirty || fontHandle != handle)
        {
            fontHandle = handle;
            font->SetFontHandle(handle);
            UpdateText();
            dirty = false;
        }
        int x = (int)g_fBackBufferWidth - font->GetTextWidth() - 12;
        int y = (int)g_fBackBufferHeight - font->GetTextHeight() - 86;
        if (y < 2 && font->m_nLineSpacing > 0)
        {
            font->SetLineSpacing(0);
            UpdateText();
            y = (int)g_fBackBufferHeight - font->GetTextHeight() - 86;
        }
        if (x < 2) x = 2;
        if (y < 2) y = 2;
        D3DXVECTOR3 center((float)(x + font->GetTextWidth()/2),
                           (float)(y + font->GetTextHeight()/2), g_aGFontQuad_EEDDA8[0].z);
        font->RenderBackground(&center, 255);
        g_RStateMgr.SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    }
}

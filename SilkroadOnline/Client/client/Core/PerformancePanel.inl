#include "FrameTiming.h"
#include "CrowdRender.h"
#include "GraphicsBackend.h"
#include "PerformanceLog.h"
// Rendering counters stop before the overlay. Timings include the overlay and separate Present.
namespace PerformancePanel
{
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
    static bool captured;

    static Counts Snapshot()
    {
        Counts c = { g_instanceStream.skinItems, g_instanceStream.meshItems, g_instanceStream.glyphItems,
                     g_instanceStream.skinDraws, g_instanceStream.meshDraws, g_instanceStream.glyphDraws };
        return c;
    }

    static void Reset(Monitor::Phase phase)
    {
        perfLog.Flush(meter);
        g_instanceStream.paused = false;
        collecting = false;
        captured = false;
        clockCpu.Reset();
        clockGpu.Reset();
        last.QuadPart = 0;
        meter.Reset(phase);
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

    void Toggle(bool compare)
    {
        if (compare)
        {
            meter.visible = true;
            Reset(meter.Running() ? Monitor::Live :
                  g_instanceStream.enabled ? Monitor::WarmOn : Monitor::Interrupted);
        }
        else
        {
            meter.visible = !meter.visible;
            Reset(Monitor::Live);
        }
    }

    void CancelFrame()
    {
        clockCpu.Reset();
        if (last.QuadPart || clockGpu.ready || meter.Running() || collecting || captured)
            Reset(meter.Running() ? Monitor::Interrupted : Monitor::Live);
    }

    void UpdateTiming(bool start)
    {
        if (meter.visible && g_pCGInterface && g_pLocalPlayer && g_bAppActive)
        {
            if (start)
                clockCpu.Begin();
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
        if (!frequency.QuadPart || (meter.Running() && !g_instanceStream.enabled))
        {
            Reset(Monitor::Interrupted);
            return;
        }
        baseline = Snapshot();
        if (!renderer)
            renderer = GraphicsBackend::IsOn12(g_pd3dDevice) ? "D3D9On12" : "D3D9";
        sceneCalls = 0;
        g_instanceStream.paused = meter.Paused();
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
        if (!success || !QueryPerformanceCounter(&now) || (meter.Running() && !g_instanceStream.enabled))
        {
            Reset(Monitor::Interrupted);
            return;
        }
        const double cpu = clockCpu.Finish(frequency.QuadPart);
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
            perfLog.BeforeSample(meter, elapsed, g_instanceStream.enabled != 0, ctx);
            meter.Sample(elapsed, finalCalls, sceneCalls, finalUsers,
                         g_GlobalObj.m_bManyCharacters != 0, baseline, finalCounts, cpu, present);
            if (old == Monitor::MeasureOff && meter.phase == Monitor::Result)
            {
                PerformanceLog::Write(meter.on, ctx, "summary");
                ctx.mode = "off";
                PerformanceLog::Write(meter.off, ctx, "summary");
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

    static void UpdateText()
    {
        const Window& w = meter.display;
        wchar_t timing[96];
        Times(w, timing, _countof(timing));
        wchar_t status[512] = L"Ctrl+Shift+F11  |  A/B testi";
        if (!g_instanceStream.enabled)
            StringCchCopyW(status, _countof(status), L"Instancing desteklenmiyor veya devre d\u0131\u015f\u0131");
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
        wchar_t text[1024];
        StringCchPrintfW(text, _countof(text),
            L"  PERFORMANS     /     Ctrl+F11  \n"
            L"  %.1f FPS     %.2f ms    Maks. %.1f ms  \n"
            L"  %s  \n"
            L"  Present %.2f ms    Maks. %.2f ms  \n"
            L"  %s VSync %s   BB %u   GPU %u/%u  \n"
            L"  Olas\u0131 s\u0131n\u0131r   %s  \n"
            L"  Draw / kare    %.0f     3D  %.0f  \n"
            L"  Oyuncu %.0f    Karakter %.0f/%u  \n"
            L"  Kalabal\u0131k %s    Su %u  |  %u / %u  \n"
            L"  GPU INSTANCING    %s  \n"
            L"  \u00d6rnek / Draw     |     Kare ort.  \n"
            L"  \u0130skelet       %.1f  /  %.1f  \n"
            L"  Statik         %.1f  /  %.1f  \n"
            L"  Yaz\u0131           %.1f  /  %.1f  \n"
            L"  Tahmini tasarruf    %.1f draw  \n"
            L"  %s  ",
            w.Fps(),w.Average(w.ms),w.peak,timing,w.Average(w.present),w.peakPresent,
            GraphicsBackend::IsOn12(g_pd3dDevice) ? L"D3D9On12" : L"D3D9",
            interval,pp.BackBufferCount,w.gpuSamples,w.frames,Hint(w),
            w.Average(w.calls),w.Average(w.world),
            w.Average(w.users),w.Average(w.characters),(unsigned)CrowdRender::CharacterThreshold,
            g_GlobalObj.m_bManyCharacters ? L"ON" : L"OFF",CrowdRender::WaterStats().size,
            (unsigned)w.reflections,(unsigned)w.reused,
            !g_instanceStream.enabled ? L"N/A" : meter.Paused() ? L"OFF" : L"ON",
            w.Average(w.skin),w.Average(w.skinCalls),w.Average(w.mesh),w.Average(w.meshCalls),
            w.Average(w.glyph),w.Average(w.glyphCalls),w.Saved(),status);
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

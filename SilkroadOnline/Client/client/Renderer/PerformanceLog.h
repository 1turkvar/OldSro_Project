#pragma once
#include <stdio.h>
#include <string.h>
#include "PerformancePanel.h"
#include "../Core/ClientLog.h"

namespace PerformancePanel
{
    struct PerformanceLog
    {
        struct Context
        {
            const char* mode;
            unsigned interval, buffers;
            const char* renderer;
            unsigned width, height, waterSize;
        };
        Context current, pending;

        static const char* Mode(Monitor::Phase phase, bool enabled)
        {
            switch (phase)
            {
            case Monitor::WarmOn: return "warm_on";
            case Monitor::WarmOff: return "warm_off";
            case Monitor::MeasureOn: return "on";
            case Monitor::MeasureOff: return "off";
            default: return enabled ? "live" : "disabled";
            }
        }

        static const char* LimitName(Limit limit)
        {
            switch (limit)
            {
            case Cpu: return "CPU";
            case Gpu: return "GPU";
            case PresentWait: return "Present";
            case Mixed: return "mixed";
            default: return "unknown";
            }
        }

        static void Write(const Window& w, const Context& ctx, const char* kind)
        {
            if (!w.frames || !ClientLog_IsCategoryEnabled(CLOG_RENDER))
                return;
            char cpu[32] = "NA", gpu[32] = "NA";
            if (w.cpuSamples)
                sprintf_s(cpu, sizeof(cpu), "%.3f", w.CpuMs());
            if (w.gpuSamples)
                sprintf_s(gpu, sizeof(gpu), "%.3f", w.GpuMs());
            ClientLog_Write(CLOG_RENDER, "PERF",
                "kind=%s mode=%s frames=%u ms=%.2f fps=%.2f frame_ms=%.3f peak_ms=%.3f "
                "cpu_ms=%s gpu_ms=%s cpu_n=%u gpu_n=%u present_ms=%.3f present_peak_ms=%.3f "
                "draw=%.2f draw3d=%.2f players=%.2f crowd_frames=%u saved=%.2f "
                "interval=0x%08X buffers=%u renderer=%s size=%ux%u characters=%.2f "
                "water_size=%u reflections=%u reused=%u limit=%s",
                kind, ctx.mode, w.frames, w.ms, w.Fps(), w.Average(w.ms), w.peak,
                cpu, gpu, w.cpuSamples, w.gpuSamples, w.Average(w.present), w.peakPresent,
                w.Average(w.calls), w.Average(w.world), w.Average(w.users), (unsigned)w.crowded,
                w.Saved(), ctx.interval, ctx.buffers, ctx.renderer ? ctx.renderer : "unknown",
                ctx.width, ctx.height, w.Average(w.characters), ctx.waterSize,
                (unsigned)w.reflections, (unsigned)w.reused, LimitName(w.Estimate()));
        }

        // Keep the displayed window open for late GPU queries until Sample replaces it.
        void BeforeSample(const Monitor& m, double elapsed, bool enabled, const Context& context)
        {
            const char* mode = Mode(m.phase, enabled);
            if (!m.live.frames)
            {
                current = context;
                current.mode = mode;
            }
            else if (strcmp(current.mode, mode) != 0 || current.waterSize != context.waterSize ||
                     current.width != context.width || current.height != context.height ||
                     current.interval != context.interval || current.buffers != context.buffers)
                current.mode = "transition";
            if (m.live.ms + elapsed >= Monitor::WindowMs)
            {
                Write(m.display, pending, "window");
                pending = current;
            }
        }

        void Flush(const Monitor& m)
        {
            Write(m.display, pending, "window");
            Write(m.live, current, "partial");
        }
    };
}

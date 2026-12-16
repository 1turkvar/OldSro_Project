#pragma once

namespace PerformancePanel
{
    void Toggle(bool compare);
    void UpdateTiming(bool start);
    void StartFrame();
    void BeforePresent();
    void AfterPresent(bool success);
    void CancelFrame();

    enum Limit { Unknown, Cpu, Gpu, PresentWait, Mixed };

    struct Counts
    {
        unsigned skin, mesh, glyph, skinCalls, meshCalls, glyphCalls;
        unsigned characters, reflections, reused;
    };

    struct Window
    {
        unsigned frames;
        double ms, peak, calls, world, users, crowded;
        double characters, reflections, reused;
        double skin, mesh, glyph, skinCalls, meshCalls, glyphCalls;
        double cpu, gpu, present, peakPresent;
        unsigned cpuSamples, gpuSamples;

        double CpuMs() const { return cpuSamples ? cpu / cpuSamples : 0; }
        double GpuMs() const { return gpuSamples ? gpu / gpuSamples : 0; }
        Limit Estimate() const
        {
            if (frames < 4 || cpuSamples * 2 < frames || gpuSamples * 2 < frames || ms <= 0)
                return Unknown;
            const double c = CpuMs(), g = GpuMs(), frame = Average(ms);
            if (g >= 0.80 * frame && g > 1.2 * c)
                return Gpu;
            if (c >= 0.80 * frame && c > 1.2 * g)
                return Cpu;
            if (Average(present) >= 0.30 * frame && g < 0.80 * frame)
                return PresentWait;
            return Mixed;
        }

        double Average(double total) const { return frames ? total / frames : 0; }
        double Fps() const { return ms > 0 ? frames * 1000.0 / ms : 0; }
        double Saved() const { return Average(skin + mesh + glyph - skinCalls - meshCalls - glyphCalls); }

        void Add(double elapsed, unsigned draws, unsigned scene, unsigned players, bool crowd,
                 const Counts& start, const Counts& end, double cpuMs, double presentMs)
        {
            ++frames;
            if (cpuMs >= 0)
            {
                ++cpuSamples;
                cpu += cpuMs;
            }
            present += presentMs;
            if (presentMs > peakPresent)
                peakPresent = presentMs;
            ms += elapsed;
            if (elapsed > peak)
                peak = elapsed;
            calls += draws;
            world += scene;
            users += players;
            characters += end.characters;
            reflections += end.reflections;
            reused += end.reused;
            if (crowd)
                ++crowded;
            // Unsigned deltas also handle a lifetime counter wrapping within a frame.
            skin += end.skin - start.skin;
            mesh += end.mesh - start.mesh;
            glyph += end.glyph - start.glyph;
            skinCalls += end.skinCalls - start.skinCalls;
            meshCalls += end.meshCalls - start.meshCalls;
            glyphCalls += end.glyphCalls - start.glyphCalls;
        }
    };

    struct Monitor
    {
        enum { WindowMs = 500 };
        enum Phase { Live, WarmOn, MeasureOn, WarmOff, MeasureOff, Result, Interrupted };
        Phase phase;
        Window live, display, on, off;
        unsigned period;
        double warm;
        bool visible;

        bool Running() const { return phase >= WarmOn && phase <= MeasureOff; }
        bool Paused() const { return phase == WarmOff || phase == MeasureOff; }
        void Reset(Phase next)
        {
            Window empty = {0};
            live = display = on = off = empty;
            warm = 0;
            period = 1;
            phase = next;
        }
        void AddGpu(unsigned interval, Phase source, double duration)
        {
            if (duration <= 0 || duration > 1000)
                return;
            Window* w = interval == period ? &live : interval + 1 == period ? &display : 0;
            if (w)
            {
                w->gpu += duration;
                ++w->gpuSamples;
            }
            if (source == MeasureOn || source == MeasureOff)
            {
                Window& run = source == MeasureOn ? on : off;
                run.gpu += duration;
                ++run.gpuSamples;
            }
        }
        void Sample(double elapsed, unsigned calls, unsigned scene, unsigned players, bool crowd,
                    const Counts& start, const Counts& end, double cpuMs = -1, double presentMs = 0)
        {
            if (elapsed <= 0 || elapsed > 1000)
            {
                if (Running())
                    Reset(Interrupted);
                return;
            }
            live.Add(elapsed,calls,scene,players,crowd,start,end,cpuMs,presentMs);
            if (live.ms >= WindowMs)
            {
                display = live;
                ++period;
                Window empty = {0};
                live = empty;
            }
            if (!Running())
                return;
            if (phase == WarmOn || phase == WarmOff)
            {
                warm += elapsed;
                if (warm >= 1000)
                {
                    warm = 0;
                    phase = phase == WarmOn ? MeasureOn : MeasureOff;
                }
                return;
            }
            Window& run = phase == MeasureOn ? on : off;
            run.Add(elapsed,calls,scene,players,crowd,start,end,cpuMs,presentMs);
            if (run.ms >= 10000)
                phase = phase == MeasureOn ? WarmOff : Result;
        }
    };
}

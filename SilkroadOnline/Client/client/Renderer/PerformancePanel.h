#pragma once
#include "CpuGroups.h"
#include "VertexPath.h"
#include "ModelEquipment.h"

namespace PerformancePanel
{
    void Toggle(bool compare, bool occlusion = false);
    void ToggleDetails(bool changePalette);
    void TogglePoseTexture();
    void ToggleCrowdBudget();
    void CaptureAll();
    void UpdateTiming(bool start);
    void StartFrame();
    void BeforePresent();
    void AfterPresent(bool success);
    void CancelFrame();

    enum Limit { Unknown, Cpu, Gpu, PresentWait, Mixed };

    struct Counts
    {
        unsigned skin, mesh, glyph, skinCalls, meshCalls, glyphCalls;
        VertexPath::Stats vp;
        unsigned stateGets, stateSets, stateReuses;
        unsigned layoutHits, layoutMisses, layoutBypass, materialHits, materialMisses;
        unsigned boneShared, boneUploads, boneSkipped, boneRowsSaved, poseUploads, poseReuses;
        unsigned characters, reflections, reused;
        unsigned particles, particleCalls, particleMotion, particleFallback;
        unsigned terrainQueries, terrainHidden, actorQueries, candidates, usersHidden, mobsHidden, equipmentHidden;
        unsigned gear[GearCount], gearIncomplete, mods[ModCount];
    };

    struct Window
    {
        unsigned frames;
        double ms, peak, calls, world, users, crowded;
        double hwDraw, swDraw, hwVertices, swVertices, hwSkin, swSkin, cloth, switches, failures, gpuCloth, clothDraws, keyHit, keyMiss;
        double stateGets, stateSets, stateReuses;
        double layoutHits, layoutMisses, layoutBypass, materialHits, materialMisses;
        double boneShared, boneUploads, boneSkipped, boneRowsSaved, poseUploads, poseReuses;
        double characters, reflections, reused;
        double particles, particleCalls, particleMotion, particleFallback;
        double terrainQueries, terrainHidden, actorQueries, candidates, usersHidden, mobsHidden, equipmentHidden;
        double skin, mesh, glyph, skinCalls, meshCalls, glyphCalls;
        double cpu, gpu, present, peakPresent;
        unsigned cpuSamples, gpuSamples, groupSamples;
        double gear[GearCount], gearIncomplete, mods[ModCount];
        double Mod(unsigned index) const { return Average(mods[index]); }
        double Gear(GearStage stage) const { return Average(gear[stage]); }
        double GearTotal() const
        {
            double n = 0;
            for (int i=0; i<GearCount; ++i) n += gear[i];
            return Average(n);
        }
        double groups[SampleCount];
        double GroupMs(CpuGroup group) const { return groupSamples ? groups[group] / groupSamples : 0; }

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
                 const Counts& start, const Counts& end, double cpuMs, double presentMs, const double* parts = 0)
        {
            ++frames;
            if (cpuMs >= 0)
            {
                ++cpuSamples;
                cpu += cpuMs;
                if (parts)
                {
                    ++groupSamples;
                    for (int i = 0; i < SampleCount; ++i) groups[i] += parts[i];
                }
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
            hwDraw += end.vp.hwDraw - start.vp.hwDraw;
            swDraw += end.vp.swDraw - start.vp.swDraw;
            hwVertices += end.vp.hwVertices - start.vp.hwVertices;
            swVertices += end.vp.swVertices - start.vp.swVertices;
            hwSkin += end.vp.hwSkin - start.vp.hwSkin;
            swSkin += end.vp.swSkin - start.vp.swSkin;
            cloth += end.vp.cloth - start.vp.cloth;
            gpuCloth += end.vp.gpuCloth - start.vp.gpuCloth;
            clothDraws += end.vp.clothDraws - start.vp.clothDraws;
            keyHit += end.vp.keyHit - start.vp.keyHit;
            keyMiss += end.vp.keyMiss - start.vp.keyMiss;
            switches += end.vp.switches - start.vp.switches;
            failures += end.vp.failures - start.vp.failures;
            stateGets += end.stateGets - start.stateGets;
            stateSets += end.stateSets - start.stateSets;
            stateReuses += end.stateReuses - start.stateReuses;
            layoutHits += end.layoutHits - start.layoutHits;
            layoutMisses += end.layoutMisses - start.layoutMisses;
            layoutBypass += end.layoutBypass - start.layoutBypass;
            materialHits += end.materialHits - start.materialHits;
            materialMisses += end.materialMisses - start.materialMisses;
            boneShared += end.boneShared - start.boneShared;
            boneUploads += end.boneUploads - start.boneUploads;
            boneSkipped += end.boneSkipped - start.boneSkipped;
            boneRowsSaved += end.boneRowsSaved - start.boneRowsSaved;
            poseUploads += end.poseUploads - start.poseUploads;
            poseReuses += end.poseReuses - start.poseReuses;
            skin += end.skin - start.skin;
            mesh += end.mesh - start.mesh;
            glyph += end.glyph - start.glyph;
            skinCalls += end.skinCalls - start.skinCalls;
            meshCalls += end.meshCalls - start.meshCalls;
            glyphCalls += end.glyphCalls - start.glyphCalls;
            particles += end.particles - start.particles;
            particleCalls += end.particleCalls - start.particleCalls;
            particleMotion += end.particleMotion - start.particleMotion;
            particleFallback += end.particleFallback - start.particleFallback;
            terrainQueries += end.terrainQueries - start.terrainQueries;
            terrainHidden += end.terrainHidden - start.terrainHidden;
            actorQueries += end.actorQueries - start.actorQueries;
            candidates += end.candidates - start.candidates;
            usersHidden += end.usersHidden - start.usersHidden;
            mobsHidden += end.mobsHidden - start.mobsHidden;
            equipmentHidden += end.equipmentHidden - start.equipmentHidden;
            for (int i=0; i<GearCount; ++i) gear[i] += end.gear[i];
            gearIncomplete += end.gearIncomplete;
            for (int j=0; j<ModCount; ++j) mods[j] += end.mods[j];
        }
    };

    struct Monitor
    {
        enum { WindowMs = 500 };
        enum Phase { Live, WarmOn, MeasureOn, WarmOff, MeasureOff, Result, Interrupted };
        enum Test { Instancing, Occlusion };
        Phase phase;
        Test test;
        Window live, display, on, off;
        unsigned period;
        double warm;
        bool visible;

        bool Running() const { return phase >= WarmOn && phase <= MeasureOff; }
        bool Paused() const { return phase == WarmOff || phase == MeasureOff; }
        bool PauseInstances() const { return test == Instancing && Paused(); }
        bool PauseOcclusion() const { return test == Occlusion && Paused(); }
        bool ValidConfig(bool enabled, bool initial) const
        {
            return !Running() || (test == Occlusion ? enabled == initial : enabled);
        }
        void Reset(Phase next, Test target = Instancing)
        {
            test = target;
            Window empty = {0};
            live = display = on = off = empty;
            warm = 0;
            period = 1;
            phase = next;
        }
        bool CleanOff() const
        {
            return !off.actorQueries && !off.terrainQueries && !off.usersHidden &&
                   !off.mobsHidden && !off.equipmentHidden && !off.terrainHidden;
        }
        bool HasQueries() const { return on.actorQueries + on.terrainQueries > 0; }
        bool GroupCoverage() const
        {
            return on.frames && off.frames && on.frames == on.groupSamples && off.frames == off.groupSamples;
        }
        double FpsDelta() const { return off.Fps() > 0 ? 100.0 * (on.Fps()/off.Fps()-1) : 0; }
        double DrawDelta() const { return on.Average(on.calls) - off.Average(off.calls); }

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
                    const Counts& start, const Counts& end, double cpuMs = -1, double presentMs = 0, const double* parts = 0)
        {
            if (elapsed <= 0 || elapsed > 1000)
            {
                if (Running())
                    Reset(Interrupted, test);
                return;
            }
            live.Add(elapsed,calls,scene,players,crowd,start,end,cpuMs,presentMs,parts);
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
            run.Add(elapsed,calls,scene,players,crowd,start,end,cpuMs,presentMs,parts);
            if (run.ms >= 10000)
                phase = phase == MeasureOn ? WarmOff : Result;
        }
    };
}

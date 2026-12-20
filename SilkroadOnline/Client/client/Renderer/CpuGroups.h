#pragma once
#include <windows.h>

namespace PerformancePanel
{
    enum CpuGroup { GroupUpdate, GroupAnim, GroupCharacter, GroupModel, GroupVisibility, GroupWorld, GroupShadow, GroupWater, GroupEffects, GroupNames, GroupUI, GroupOther, GroupCount,
        // Detail counters overlap GroupModel. Equipment is a separate inclusive slice.
        ModelRest = GroupCount, ModelMaterial, ModelBones, ModelDraw, ModelEquipment,
        Scan, Match, TransformPrep, RestorePass, CallbackPass, NameAtlas, NameSubmit, NamePrepare, PoseLock,
        TimedCount, ScanN = TimedCount, MatchN, TransformN, RestoreN, CallbackN, AtlasN, SubmitN, PrepareN,
        HiddenGear, SpecialGear, NoQueueGear, SlotBatches, SlotInstances, MixedInstances,
        PoseConstDraw, PoseTexDraw, PoseBytes, PoseHits, PoseFallback, PosePackHits, PoseConstBytes, CycleItems, CycleRejected, CycleErrors, CycleCache, CycleSkipped, CycleClipHits, SampleCount };

    inline bool& CycleEnabled()
    {
        static bool enabled = false;
        return enabled;
    }

    inline bool& CycleVerify()
    {
        static bool verify = true;
        return verify;
    }

    inline unsigned& SkinWorkers()
    {
        static unsigned workers = 0;
        return workers;
    }

    inline bool& PreferPoseTexture()
    {
        static bool prefer = false;
        return prefer;
    }

    inline bool& LegacyPalette()
    {
        static bool legacy = false;
        return legacy;
    }

    // One active interval per main-thread update or render pass. Worker threads stay inactive.
    struct CpuGroups
    {
        LONGLONG ticks[SampleCount], last;
        unsigned generation;
        CpuGroup current, detail, section;
        bool equipment;
        bool active, failed;

        void Reset()
        {
            ++generation;
            active = failed = false;
            ZeroMemory(ticks, sizeof(ticks));
        }
        void Begin(CpuGroup group, LONGLONG now)
        {
            ++generation;
            current = group;
            detail = ModelRest;
            section = GroupOther;
            equipment = false;
            last = now;
            active = !failed;
        }
        void Change(CpuGroup next, LONGLONG now)
        {
            if (now < last) { failed = true; active = false; return; }
            ticks[current] += now - last;
            if (current == GroupModel)
            {
                ticks[detail] += now - last;
                if (detail == ModelRest && section >= Scan && section <= CallbackPass)
                    ticks[section] += now - last;
                if (equipment) ticks[ModelEquipment] += now - last;
            }
            else if (current == GroupNames)
                ticks[section == NameAtlas || section == NameSubmit ? section : NamePrepare] += now - last;
            current = next;
            last = now;
        }
        void Switch(CpuGroup next)
        {
            LARGE_INTEGER now;
            if (QueryPerformanceCounter(&now)) Change(next, now.QuadPart);
            else { failed = true; active = false; }
        }
        void Stop(LONGLONG now)
        {
            if (active) Change(GroupOther, now);
            active = false;
        }
    };
    extern __declspec(thread) CpuGroups cpuGroups;

    inline bool MeasuringAny() { return cpuGroups.active; }
    inline bool MeasuringModel() { return cpuGroups.active && cpuGroups.current == GroupModel; }

    // Exclusive subintervals. Model counters partition only the existing rest bucket.
    class SectionScope
    {
        unsigned generation;
        CpuGroup previous;
        bool changed;
        SectionScope(const SectionScope&);
        SectionScope& operator=(const SectionScope&);
    public:
        explicit SectionScope(CpuGroup next)
        {
            changed = cpuGroups.active && cpuGroups.section != next &&
                (next >= NameAtlas ? cpuGroups.current == GroupNames :
                 cpuGroups.current == GroupModel && cpuGroups.detail == ModelRest);
            if (!changed) return;
            generation = cpuGroups.generation;
            previous = cpuGroups.section;
            cpuGroups.Switch(cpuGroups.current);
            cpuGroups.section = next;
            ++cpuGroups.ticks[ScanN + next - Scan];
        }
        void End()
        {
            if (changed && cpuGroups.active && generation == cpuGroups.generation)
            {
                cpuGroups.Switch(cpuGroups.current);
                cpuGroups.section = previous;
            }
            changed = false;
        }
        ~SectionScope() { End(); }
    };

    class ModelScope
    {
        unsigned generation;
        CpuGroup previous;
        bool gear, changed;
        ModelScope(const ModelScope&);
        ModelScope& operator=(const ModelScope&);
    public:
        explicit ModelScope(CpuGroup next, bool enabled = true)
        {
            changed = enabled && MeasuringModel() &&
                (next == ModelEquipment ? !cpuGroups.equipment : cpuGroups.detail != next);
            if (!changed) return;
            generation = cpuGroups.generation;
            previous = cpuGroups.detail;
            gear = cpuGroups.equipment;
            cpuGroups.Switch(GroupModel);
            if (next == ModelEquipment) cpuGroups.equipment = true;
            else cpuGroups.detail = next;
        }
        ~ModelScope()
        {
            if (changed && cpuGroups.active && generation == cpuGroups.generation)
            {
                cpuGroups.Switch(cpuGroups.current);
                cpuGroups.detail = previous;
                cpuGroups.equipment = gear;
            }
        }
    };

    // Charge time to the innermost group. A cancelled frame invalidates outstanding scopes.
    class CpuScope
    {
        unsigned generation;
        CpuGroup previous;
        bool changed;
        CpuScope(const CpuScope&);
        CpuScope& operator=(const CpuScope&);
    public:
        explicit CpuScope(CpuGroup group)
        {
            changed = cpuGroups.active && cpuGroups.current != group;
            if (!changed) return;
            generation = cpuGroups.generation;
            previous = cpuGroups.current;
            cpuGroups.Switch(group);
        }
        ~CpuScope()
        {
            if (changed && cpuGroups.active && generation == cpuGroups.generation)
                cpuGroups.Switch(previous);
        }
    };
}

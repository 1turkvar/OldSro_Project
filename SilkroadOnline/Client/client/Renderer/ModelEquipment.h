#pragma once
#include "CpuGroups.h"
#include "GearDetail.h"

namespace PerformancePanel
{
    // One terminal outcome per owner/attachment key per frame. Later stages win
    // when multiple passes visit the same key. Successful ranges take priority.
    enum GearStage
    {
        GearUnsubmitted, GearOff, GearCrowd, GearContext, GearLight, GearRide, GearDeco, GearStall,
        GearBusy, GearModel, GearFlags, GearColor, GearTrail, GearQueue, GearSolo,
        GearState, GearTransform, GearMissing, GearCallback, GearModifier, GearLimit, GearGeometry, GearPass, GearLayout,
        GearUnique, GearMismatch, GearPalette, GearMaterial, GearBones, GearDraw, GearPartial, GearFull, GearCount
    };

    // Runtime type order from CFxModManager::FreeRuntimeModifier (m_field18).
    enum ModClass
    {
        McMtrl, McMultiTex, McTexAni, McEnvMap, McBumpEnv, McParticle, McSound,
        McJoint, McVertex, McLattice, McMultiRev, McEquipPow, McUnknown, McMixed, McCount
    };
    enum ModReason
    {
        MrInvalid, MrMultiple, MrForeign, MrNoData, MrBinding, MrContext,
        MrDescriptor, MrShader, MrOp0, MrOp1, MrTexture, MrCount
    };
    enum ModSource { MsUnknown, MsActive, MsAnimation, MsCount };
    enum { ModHas = McCount, ModWhy = ModHas + McMixed, ModFrom = ModWhy + MrCount,
           ModDetail = ModFrom + MsCount, ModSolo = ModDetail + GdCount - 1,
           ModOtherSet, ModSameSet, ModCount };

    // Snapshot player attachment keys before the skin queue can defer submission.
    // Owner pointers are opaque identities, never dereferenced by the profiler.
    struct EquipmentKeys
    {
        enum { Buckets = 4096, Capacity = 16384 };
        struct Entry
        {
            const void* owner;
            DWORD key;
            unsigned next, ownerNext;
            const void* mesh;
            unsigned meshNext;
            int materialSet;
            GearStage stage;
            CpuGroup omission;
            unsigned short modMask;
            BYTE modReason, modSource, detail;
            void Mismatch(GearDetail reason)
            {
                if (stage >= GearMismatch) return;
                stage = GearMismatch;
                detail = (BYTE)reason;
            }
            void Reject(unsigned mask, ModReason why, ModSource source, GearDetail reason = GdNone)
            {
                if (stage >= GearModifier) return;
                stage = GearModifier;
                detail = (BYTE)reason;
                mask &= (1u << McMixed) - 1;
                modMask = (unsigned short)(mask ? mask : 1u << McUnknown);
                modReason = (BYTE)why;
                modSource = (BYTE)source;
            }
            void Reach(GearStage s) { if (stage < s) stage = s; }
        };
        Entry entries[Capacity];
        unsigned heads[Buckets], owners[Buckets], meshes[Buckets], count;
        bool incomplete;
        void Reset()
        {
            ZeroMemory(heads, sizeof(heads));
            ZeroMemory(owners, sizeof(owners));
            ZeroMemory(meshes, sizeof(meshes));
            count = 0;
            incomplete = false;
        }
        unsigned Hash(const void* owner, DWORD key) const
        {
            return (((DWORD_PTR)owner >> 4) ^ (key * 2654435761u)) & (Buckets-1);
        }
        bool Has(const void* owner, DWORD key) const
        {
            for (unsigned i = heads[Hash(owner,key)]; i; i = entries[i-1].next)
                if (entries[i-1].owner == owner && entries[i-1].key == key) return true;
            return false;
        }
        Entry* Find(const void* owner, DWORD key)
        {
            for (unsigned i = heads[Hash(owner,key)]; i; i = entries[i-1].next)
                if (entries[i-1].owner == owner && entries[i-1].key == key) return &entries[i-1];
            return NULL;
        }
        void ReachOwner(const void* owner, GearStage stage)
        {
            for (unsigned i = owners[Hash(owner,0)]; i; i = entries[i-1].ownerNext)
                if (entries[i-1].owner == owner) entries[i-1].Reach(stage);
        }
        // Identity only, valid within one frame. Do not dereference deferred resources.
        void Observe(Entry* e, const void* resource, int set)
        {
            if (e->mesh || !resource) return;
            unsigned& head = meshes[Hash(resource,0)];
            e->mesh = resource;
            e->materialSet = set;
            e->meshNext = head;
            head = (unsigned)(e - entries) + 1;
        }
        unsigned Peer(const Entry& e) const
        {
            unsigned result = ModSolo;
            for (unsigned i=meshes[Hash(e.mesh,0)]; i; i=entries[i-1].meshNext)
            {
                const Entry& other = entries[i-1];
                if (&other == &e || other.mesh != e.mesh) continue;
                if (other.materialSet == e.materialSet) return ModSameSet;
                result = ModOtherSet;
            }
            return result;
        }
        void MarkOmission(const void* owner, CpuGroup reason)
        {
            if (!owner || (reason != HiddenGear && reason != SpecialGear)) return;
            for (unsigned i = owners[Hash(owner,0)]; i; i = entries[i-1].ownerNext)
            {
                Entry& e = entries[i-1];
                if (e.owner == owner && e.stage == GearUnsubmitted)
                    e.omission = reason;
            }
        }
        void Tally(unsigned* out, unsigned* mods = NULL, LONGLONG* samples = NULL) const
        {
            ZeroMemory(out, GearCount * sizeof(unsigned));
            if (mods) ZeroMemory(mods, ModCount * sizeof(unsigned));
            for (unsigned i=0; i<count; ++i)
            {
                const Entry& e = entries[i];
                ++out[e.stage];
                if (samples && e.stage == GearUnsubmitted) ++samples[e.omission];
                if (mods && e.stage == GearUnique && e.mesh) ++mods[Peer(e)];
                if (mods && (e.stage == GearModifier || e.stage == GearMismatch) && e.detail)
                    ++mods[ModDetail + e.detail - 1];
                if (!mods || e.stage != GearModifier) continue;
                unsigned category = McUnknown;
                for (unsigned mask=e.modMask, k=0; mask; mask>>=1, ++k)
                    if (mask & 1)
                    {
                        ++mods[ModHas+k];
                        category = k;
                    }
                if (e.modMask & (e.modMask-1)) category = McMixed;
                ++mods[category];
                ++mods[ModWhy+e.modReason];
                ++mods[ModFrom+e.modSource];
            }
        }
        void Add(const void* owner, DWORD key)
        {
            if (!owner || !key || key == 0xffffffffu || Has(owner,key)) return;
            if (count == Capacity) { incomplete = true; return; }
            unsigned& head = heads[Hash(owner,key)];
            Entry& entry = entries[count];
            entry.owner = owner;
            entry.mesh = NULL;
            entry.key = key;
            entry.next = head;
            entry.stage = GearUnsubmitted;
            entry.omission = NoQueueGear;
            entry.modMask = 1u << McUnknown;
            entry.modReason = MrInvalid;
            entry.modSource = MsUnknown;
            entry.detail = GdNone;
            unsigned& list = owners[Hash(owner,0)];
            entry.ownerNext = list;
            list = count + 1;
            head = ++count;
        }
    };
    inline EquipmentKeys& Equipment()
    {
        static EquipmentKeys keys = {0};
        return keys;
    }
    inline bool IsEquipment(const void* owner, DWORD key)
    {
        return MeasuringModel() && Equipment().Has(owner,key);
    }
}

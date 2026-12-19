#include "SkinLayoutCache.h"

// Compare only after resource and effective index buffer have matched.
// Coverage may hide submeshes. Never share a mask across different range layouts.
static bool CompareSkinSlots(CRTGeometry* a, CRTGeometry* b, bool sharedSet, int count, int only = -1)
{
    const MaterialSlotVector& left = GetMaterialSlots(a);
    const MaterialSlotVector& right = GetMaterialSlots(b);
    if (count <= 0 || count != GetMaterialSlotCount(b) || (size_t)count > left.size() || (size_t)count > right.size())
        return false;
    const int stop = only < 0 ? count : only + 1;
    if (stop > count) return false;
    for (int i = only < 0 ? 0 : only; i < stop; ++i)
    {
        const SCRTGeometryMaterialSlotElem& x = left[i];
        const SCRTGeometryMaterialSlotElem& y = right[i];
        if (x.triangleCount != y.triangleCount)
            return false;
        if (!x.triangleCount)
            continue;
        if (!sharedSet && FindMaterial(a, i) != FindMaterial(b, i))
            return false;
        if ((!sharedSet || !a->m_materialOverrides.empty() || !b->m_materialOverrides.empty()) &&
            a->GetMaterialTexture(i) != b->GetMaterialTexture(i))
            return false;
        if (&left == &right)
            continue;
        if (x.ranges.size() != y.ranges.size())
            return false;
        for (size_t j = 0; j < x.ranges.size(); ++j)
        {
            const SCRTGeometryRangeElem& p = x.ranges[j];
            const SCRTGeometryRangeElem& q = y.ranges[j];
            if (p.firstIndex != q.firstIndex || p.indexCount != q.indexCount ||
                p.baseVertex != q.baseVertex || p.vertexCount != q.vertexCount ||
                *GetRangeBones(p) != *GetRangeBones(q))
                return false;
        }
    }
    return true;
}

// Mirror CRTModDriver::SetModifierRange and SetModifierParameters. Only the
// geometry with this key receives the set's object/material state changes.
// Borrow the live pulse and UV scroll for this render traversal only.
// Any extra modifier must run through its original bind/restore pair.
static unsigned SkinModBit(const CRTMod* mod)
{
    using namespace PerformancePanel;
    if (!mod) return 1u << McUnknown;
    DWORD type = mod->m_field18;
    // CRTModMtrl can retain CRTMod's unset type. The factory creates
    // the material variant only for descriptor header zero.
    if (type == 0xffffffff && mod->m_field04 &&
        reinterpret_cast<const IModData*>(mod->m_field04)->m_header == 0)
        type = McMtrl;
    return 1u << (type < McUnknown ? type : (DWORD)McUnknown);
}

// Ignore only proven no-op modifiers. Unknown or geometry-changing effects
// keep the original draw, including their bind/restore callbacks.
static bool InspectSkinSet(CRTModSet* set, DWORD key, ModDataProgEquipPow* data,
                           CRTModProgEquipPow*& glow, PerformancePanel::EquipmentKeys::Entry* gear,
                           PerformancePanel::ModSource source, CRTModEnvMap::Instance& env, bool& reduced)
{
    using namespace PerformancePanel;
    if (!set)
    {
        if (gear) gear->Reject(1u << McUnknown, MrInvalid, source);
        return false;
    }
    if (set->m_dw04 != key || set->m_modifiers.empty()) return true;
    // Particle entries render in Reserved03. Their inherited Reserved04/05
    // are no-ops. Leave updates and owner callbacks in the original pass.
    CRTMod* mod = NULL;
    CRTMod* materialEnv = NULL;
    CRTMod* objectEnv = NULL;
    bool inactivePower = false;
    unsigned mask = 0;
    bool multiple = false;
    for (LList<CRTMod*>::Type::iterator it=set->m_modifiers.begin(); it!=set->m_modifiers.end(); ++it)
    {
        CRTMod* current = *it;
        if (!current)
        {
            if (gear) gear->Reject(1u << McUnknown, MrInvalid, source);
            return false;
        }
        if (current->m_field18 == McParticle || current->m_field18 == McVertex) continue;
        if (gear) mask |= SkinModBit(current);
        if (current->m_field18 == McEquipPow && data && current->m_field04 == (DWORD)data &&
            current->m_context08 && data->m_header == PROG_EQUIP_POW_CLASS_ID && data->m_word1 == 1 &&
            !static_cast<CRTModProgEquipPow*>(current)->IsActive())
        {
            inactivePower = true;
            continue;
        }
        if (current->m_field18 == McEnvMap && current->m_field04)
        {
            const DWORD envKind = reinterpret_cast<const IModData*>(current->m_field04)->m_word1;
            if (envKind == 2)
            {
                if (materialEnv) multiple = true;
                materialEnv = current;
                continue;
            }
            if (envKind == 1)
            {
                if (objectEnv) multiple = true;
                objectEnv = current;
                continue;
            }
        }
        if (mod) multiple = true;
        mod = current;
    }
    const bool activePower = glow != NULL ||
        (mod && mod->m_field18 == McEquipPow && data && mod->m_field04 == (DWORD)data &&
         data->m_header == PROG_EQUIP_POW_CLASS_ID && data->m_word1 == 1 && mod->m_context08 &&
         static_cast<CRTModProgEquipPow*>(mod)->IsActive());
    // CRTModProgEquipPow::Reserved04 sets 0x10000 and overwrites stage 0/1 and alpha states,
    // causing CRTModEnvMap::Reserved04/05 to early-return for both kind 1 and kind 2.
    if (objectEnv)
    {
        if (activePower)
            reduced = true;
        else if (mod) multiple = true;
        else mod = objectEnv;
    }
    if (materialEnv)
    {
        if (SkinQueue::MaskedEnvironment(reinterpret_cast<const IModData*>(materialEnv->m_field04)->m_word1, activePower))
            reduced = true;
        else if (mod) multiple = true;
        else mod = materialEnv;
    }
    if (inactivePower && (mod || env.mod)) reduced = true;
    if (!mod) return true;
    if (multiple)
    {
        if (gear) gear->Reject(mask, MrMultiple, source);
        return false;
    }
    // ReactivateAllModSets can list the same program twice.
    if ((glow && mod == glow) || (env.mod && mod == env.mod)) return true;
    ModReason why;
    if (!mod) why = MrInvalid;
    else if (glow || env.mod) why = MrMultiple;
    else if (mod->m_field18 == McEnvMap)
    {
        GearDetail reason = static_cast<CRTModEnvMap*>(mod)->DescribeInstance(env);
        if (reason == GdNone)
        {
            if (env.baseOnly || g_instanceStream.EnvReady()) return true;
            why = MrShader;
        }
        else
        {
            if (gear) gear->Reject(1u << McEnvMap, MrDescriptor, source, reason);
            return false;
        }
    }
    else if (mod->m_field18 != McEquipPow) why = MrForeign;
    else if (!data) why = MrNoData;
    else if (mod->m_field04 != (DWORD)data) why = MrBinding;
    else if (!mod->m_context08) why = MrContext;
    else if (data->m_header != PROG_EQUIP_POW_CLASS_ID || data->m_word1 != 1) why = MrDescriptor;
    else why = MrCount;
    if (why != MrCount)
    {
        if (gear) gear->Reject(SkinModBit(mod) | (glow ? 1u << McEquipPow : 0) | (env.mod ? 1u << McEnvMap : 0), why, source);
        return false;
    }
    glow = static_cast<CRTModProgEquipPow*>(mod);
    return true;
}

static bool SameSkinGlow(CRTModProgEquipPow* a, CRTModProgEquipPow* b)
{
    if (!a || !b) return a == b;
    const ModDataProgEquipPow* x = reinterpret_cast<const ModDataProgEquipPow*>(a->m_field04);
    const ModDataProgEquipPow* y = reinterpret_cast<const ModDataProgEquipPow*>(b->m_field04);
    return x->m_pResource == y->m_pResource && x->m_bAlphaTest == y->m_bAlphaTest &&
           x->m_dwStage0ColorOp == y->m_dwStage0ColorOp && x->m_dwStage1ColorOp == y->m_dwStage1ColorOp;
}

static bool HasSkinModifier(CRTModDriver* driver, DWORD key, ModDataProgEquipPow* data,
                            CRTModProgEquipPow*& glow, PerformancePanel::EquipmentKeys::Entry* gear,
                            CRTModEnvMap::Instance& env, bool& reduced)
{
    using namespace PerformancePanel;
    if (!driver) return false;
    for (LList<CRTModSet*>::Type::iterator it = driver->m_activeSets.begin();
         it != driver->m_activeSets.end(); ++it)
    {
        if (!InspectSkinSet(*it, key, data, glow, gear, MsActive, env, reduced)) return true;
    }
    const ModSource origin = glow ? MsActive : MsAnimation;
    for (size_t i = 0; i < driver->m_aniSets.size(); ++i)
    {
        if (!InspectSkinSet(driver->m_aniSets[i], key, data, glow, gear, MsAnimation, env, reduced)) return true;
    }
    if (glow && !glow->IsActive()) glow = NULL;
    if (!glow) return false;
    ModReason why;
    if (!g_instanceStream.equipmentPS) why = MrShader;
    else if (data->m_dwStage0ColorOp != D3DTOP_MODULATE && data->m_dwStage0ColorOp != D3DTOP_MODULATE2X)
        why = MrOp0;
    else if (data->m_dwStage1ColorOp != D3DTOP_ADD) why = MrOp1;
    else if (!data->m_pResource || !static_cast<CPrimTexture*>(data->m_pResource)->m_runtime.GetTexture())
        why = MrTexture;
    else return false;
    if (gear) gear->Reject(1u << McEquipPow, why, origin);
    return true;
}

static bool SameSkinLayout(CRTGeometry* a, CRTGeometry* b, int lod, int otherLod)
{
    if (a == b) return true;
    const bool shared = a->m_materialSet == b->m_materialSet;
    SkinLayoutCache::Cache& cache = SkinLayoutCache::Get();
    // Cross-set and override comparisons depend on live material/texture identity.
    if (!shared || lod != otherLod || !a->m_materialOverrides.empty() || !b->m_materialOverrides.empty())
    {
        ++cache.bypass;
        return CompareSkinSlots(a, b, shared, GetMaterialSlotCount(a));
    }
    if (!a->m_materialCoverageBuilt && !b->m_materialCoverageBuilt)
        return true;
    SkinLayoutCache::Key key;
    key.Init(a, b, a->m_resource, lod, a->m_materialSet, GetMaterialSlotCount(a));
    SkinLayoutCache::Entry* slot;
    if (!cache.Lookup(key, slot))
    {
        const bool equal = CompareSkinSlots(a, b, true, key.count);
        slot->key = key;
        slot->equal = equal;
    }
    return slot->equal;
}

// Group by shared resource and LOD once, then submit each nonempty material range independently.
#include "AnimJobPool.h"
#include "RenderSnapshot.h"

namespace
{
    struct PackedBone { const D3DXMATRIX* source; float values[12]; };
    struct SkinTransformJob
    {
        const SRenderItem* items;
        SInstanceStream::Mesh* transforms;
        BYTE* ok;
        D3DXVECTOR3 negatedLight;
        unsigned count;
        unsigned chunks;
    };

    static AnimJobPool::Pool s_skinJobPool;
    static bool s_skinPoolAttempted = false;

    static void ShutdownSkinJobPool()
    {
        s_skinJobPool.Shutdown();
        PerformancePanel::SkinWorkers() = 0;
    }

    static AnimJobPool::Pool* EnsureSkinJobPool()
    {
        if (!s_skinPoolAttempted)
        {
            s_skinPoolAttempted = true;
            SYSTEM_INFO info;
            GetSystemInfo(&info);
            unsigned workers = info.dwNumberOfProcessors >= 6 ? 2u : (info.dwNumberOfProcessors >= 4 ? 1u : 0u);
            if (workers && s_skinJobPool.Start(workers))
            {
                PerformancePanel::SkinWorkers() = s_skinJobPool.WorkerCount();
                atexit(&ShutdownSkinJobPool);
            }
        }
        return s_skinJobPool.WorkerCount() ? &s_skinJobPool : NULL;
    }

    static void RunSkinTransformSlice(void* context, unsigned slice)
    {
        SkinTransformJob* job = static_cast<SkinTransformJob*>(context);
        const unsigned begin = (job->count * slice) / job->chunks;
        const unsigned end = (job->count * (slice + 1)) / job->chunks;
        for (unsigned i = begin; i < end; ++i)
        {
            CCompoundObj* obj = static_cast<CCompoundObj*>(job->items[i].pModel);
            job->ok[i] = (obj && obj->m_pSkeleton && !job->items[i].pWorldMatrix &&
                FillMeshInstance(job->transforms[i], obj,
                    static_cast<const D3DXMATRIX*>(obj->GetTransform()), job->negatedLight)) ? 1 : 0;
        }
    }
}

void CObjRendererVS::DrawSkinGroups(const SRenderItem* items, unsigned count, DWORD* drawn,
                                    SkinQueue::Coverage (*coverage)[32])
{
    using namespace PerformancePanel;
    const bool profile = MeasuringModel() && Equipment().count != 0;
    memset(coverage, 0, sizeof(*coverage) * count);
    struct Part
    {
        CRTGeometry* geometry;
        int variant;
        IIndexBuffer<unsigned short>* indices;
        CRTModProgEquipPow* glow;
        CRTModEnvMap::Instance env;
        EquipmentKeys::Entry* gear;
        DWORD branch, bit;
        SkinQueue::Coverage* done;
        const LVector<CRTSocket*>::Type* sockets;
        bool grouped, reduced;
        int slot;
        unsigned start, ranges;
        unsigned actor;
        int next;
    };
    enum { Buckets = 2048, MaxParts = 16 * SkinQueue::Capacity };
    // Guarded by RenderObjects. Only [0,total) is valid during this traversal.
    static Part parts[MaxParts];
    // Socket poses stay fixed during this opaque pass. Share packed matrices
    // even when equipment ranges use different index orders. No cross-pass hits.
    static PackedBone packedBones[SkinQueue::Capacity][64];
    unsigned __int64 occupied[SkinQueue::Capacity];
    memset(occupied, 0, count * sizeof(occupied[0]));
    // Within one DrawSkinGroups pass, socket matrices are immutable: verify by
    // pass id + matrix pointer array (4 bytes/bone) instead of copying/comparing
    // 64-byte D3DXMATRIX snapshots (eliminates ~4.8 KB write + compare per pose).
    static unsigned s_skinPassId = 0;
    if (++s_skinPassId == 0) ++s_skinPassId;
    struct LocalPose
    {
        unsigned pass;
        unsigned length;
        const D3DXMATRIX* ptrs[SInstanceStream::MAX_POSE_ROWS/3-1];
        float values[SInstanceStream::MAX_POSE_ROWS*4];
    };
    static LocalPose localPoses[256];
    int heads[Buckets];
    memset(heads, -1, sizeof(heads));
    int total = 0;
    static SInstanceStream::Mesh transforms[SkinQueue::Capacity];
    static SInstanceStream::EnvMesh envTransforms[SkinQueue::Capacity];
    static BYTE transformOk[SkinQueue::Capacity];
    bool envReady[SkinQueue::Capacity];
    memset(envReady, 0, count * sizeof(envReady[0]));
    bool parallelTransforms = false;
    // Only wake worker threads for massive batches (256+ actors).
    // Pre-packing all primary-branch bones regressed transform_ms without lowering model_bones_ms.
    if (count >= 256)
    {
        AnimJobPool::Pool* pool = EnsureSkinJobPool();
        if (pool)
        {
            PerformancePanel::SectionScope transformTime(PerformancePanel::TransformPrep);
            SkinTransformJob job;
            job.items = items;
            job.transforms = transforms;
            job.ok = transformOk;
            job.negatedLight = m_vNegatedLightDirection;
            job.count = count;
            job.chunks = pool->WorkerCount() + 1;
            bool fallback[AnimJobPool::MAX_WORKERS + 1] = {false};
            for (unsigned s = 1; s < job.chunks; ++s)
            {
                if (!pool->Enqueue(&RunSkinTransformSlice, &job, s))
                    fallback[s] = true;
            }
            RunSkinTransformSlice(&job, 0);
            for (unsigned s = 1; s < job.chunks; ++s)
            {
                if (fallback[s])
                    RunSkinTransformSlice(&job, s);
            }
            pool->WaitAll();
            parallelTransforms = true;
        }
    }
    PerformancePanel::SectionScope scanTime(PerformancePanel::Scan);
    for (unsigned i = 0; i < count; ++i)
    {
        CCompoundObj* obj = static_cast<CCompoundObj*>(items[i].pModel);
        if (parallelTransforms)
        {
            if (!transformOk[i])
            {
                if (profile) Equipment().ReachOwner(obj, GearTransform);
                continue;
            }
        }
        else
        {
            PerformancePanel::SectionScope transformTime(PerformancePanel::TransformPrep);
            if (!obj || !obj->m_pSkeleton || items[i].pWorldMatrix ||
                !FillMeshInstance(transforms[i], obj, static_cast<const D3DXMATRIX*>(obj->GetTransform()),
                                  m_vNegatedLightDirection))
            {
                if (profile) Equipment().ReachOwner(obj, GearTransform);
                continue;
            }
            transformTime.End();
        }
        if (profile) Equipment().ReachOwner(obj, GearMissing);
        DWORD bit = 1;
        unsigned ordinal = 0;
        const D3DXMATRIX* objWorld = static_cast<const D3DXMATRIX*>(obj->GetTransform());
        const bool skipFarMod = objWorld && CrowdRender::SkipFarEffects(obj, objWorld->_41, objWorld->_42, objWorld->_43);
        GeometryMap& geometries = GetGeometries(obj);
        for (GeometryMap::iterator it = geometries.begin(); it != geometries.end();
             ++it, bit <<= 1, ++ordinal)
        {
            EquipmentKeys::Entry* gear = profile ? Equipment().Find(obj,it->first) : NULL;
            if (!bit || total == MaxParts)
            {
                if (!profile) break;
                if (gear) gear->Reach(GearLimit);
                continue;
            }
            CRTGeometry* g = it->second;
            if (!profile)
            {
                if (!g || !g->m_field98 || g->m_owner != obj || !g->m_resource || g->m_hasGeometryData)
                    continue;
                CResObject* fastRes = g->m_resource;
                if (fastRes->m_bSkinnedPass != 1 || fastRes->m_dwRenderPasses != CResObject::PASS_MESH ||
                    (fastRes->m_dwFileFlags & CResObject::FILEFLAG_TWO_SIDED) ||
                    !fastRes->m_pVertexBuffer || fastRes->m_pVertexBuffer->GetVertexStride() != 40 ||
                    (unsigned)g->m_materialSet >= CResObject::MATERIALSET_MAXCOUNT ||
                    (unsigned)g->GetIndexBufferVariant() >= CResObject::MATERIALSET_MAXCOUNT)
                    continue;
            }
            // Leave affected coverage clear so the normal pass binds the glow,
            // applies per-material changes and renders the particle palette.
            if (!skipFarMod && !obj->m_paletteModifiers.empty() &&
                obj->m_paletteModifiers.find(it->first) != obj->m_paletteModifiers.end())
            {
                if (gear) gear->Reach(GearCallback);
                continue;
            }
            CRTModProgEquipPow* glow = NULL;
            CRTModEnvMap::Instance env = {0};
            bool reduced = false;
            if (!skipFarMod && HasSkinModifier(obj->m_pModDriver, it->first, g ? g->m_effectData : NULL, glow, gear, env, reduced))
                continue;
            if (profile && (!g || !g->m_field98 || g->m_owner != obj || !g->m_resource || g->m_hasGeometryData))
            {
                if (gear) gear->Reach(GearGeometry);
                continue;
            }
            CResObject* r = g->m_resource;
            if (profile && (r->m_bSkinnedPass != 1 || r->m_dwRenderPasses != CResObject::PASS_MESH ||
                (r->m_dwFileFlags & CResObject::FILEFLAG_TWO_SIDED)))
            {
                if (gear) gear->Reach(GearPass);
                continue;
            }
            const int variant = g->GetIndexBufferVariant();
            if (profile && (!r->m_pVertexBuffer || r->m_pVertexBuffer->GetVertexStride() != 40 ||
                (unsigned)g->m_materialSet >= CResObject::MATERIALSET_MAXCOUNT ||
                (unsigned)variant >= CResObject::MATERIALSET_MAXCOUNT))
            {
                if (gear) gear->Reach(GearLayout);
                continue;
            }
            if (gear)
            {
                gear->Reach(GearUnique);
                Equipment().Observe(gear,r,g->m_materialSet);
            }
            const int materials = GetMaterialSlotCount(g);
            const MaterialSlotVector& slots = GetMaterialSlots(g);
            if (materials <= 0 || (size_t)materials > slots.size()) continue;
            IIndexBuffer<unsigned short>* ib = SkinVariantBuffer(g, variant);
            // One candidate per non-empty material. Each owner has its own
            // ordinal prefix, even when earlier material coverage differs.
            unsigned prefix = 0;
            const int base = total;
            for (int m = 0; m < materials; ++m)
            {
                if (!slots[m].triangleCount) continue;
                unsigned start = prefix;
                if (materials > 1)
                {
                    for (size_t ri = 0; ri < slots[m].ranges.size(); ++ri)
                        if (slots[m].ranges[ri].indexCount) ++prefix;
                    if (prefix == start) continue;
                    if (prefix > 32 || total == MaxParts) { total = base; break; }
                }
                Part& part = parts[total++];
                part.geometry = g;
                part.variant = variant;
                part.indices = ib;
                part.glow = glow;
                part.env = env;
                part.reduced = reduced;
                part.slot = m;
                part.start = start;
                part.gear = gear;
                part.branch = it->first;
                part.bit = bit;
                part.done = &coverage[i][ordinal];
                part.grouped = false;
                part.actor = i;
                // Non-target slots still receive the EnvMap alpha state.
                if (env.mod && env.material >= 0 && env.material != m)
                {
                    part.env.baseOnly = true;
                    part.env.texture = -1;
                    part.env.op = 0;
                    part.env.material = m;
                }
            }
            for (int p = base; p < total; ++p)
            {
                Part& part = parts[p];
                part.ranges = prefix;
                unsigned bucket = (((DWORD_PTR)r >> 4) ^ ((unsigned)part.slot * 2654435761u));
                if (!profile)
                {
                    bucket ^= ((DWORD_PTR)part.indices >> 3) * 2246822519u;
                    bucket ^= (part.glow ? 0x100u : 0u) | (part.env.mod ? 0x200u : 0u) |
                              (part.env.baseOnly ? 0x400u : 0u) | (((unsigned)part.env.op & 0x1Fu) << 11);
                }
                bucket &= (Buckets - 1);
                part.next = heads[bucket];
                heads[bucket] = p;
            }
        }
    }

    scanTime.End();
    // Restore bindings before RenderObjects resumes non-instanced ranges and callbacks.
    SInstanceStream::DrawState state;
    float mode[4] = { GetRenderOption() ? 1.0f : 0.0f, GetRenderMode() ? 1.0f : 0.0f, 0, 0 };
    D3DXMATRIX identity;
    D3DXMatrixIdentity(&identity);
    C_ASSERT(SkinQueue::Capacity >= (int)SInstanceStream::POSE_HEIGHT);
    for (int index = total - 1; index >= 0; --index)
    {
        Part& first = parts[index];
        if (first.next < 0 || first.grouped)
            continue;
        CRTGeometry* g = first.geometry;
        IIndexBuffer<unsigned short>* ib = first.indices;
        Part* group[SInstanceStream::POSE_HEIGHT];
        unsigned members = 0;
        bool missingPalette = false;
        PerformancePanel::SectionScope matching(PerformancePanel::Match);
        for (int k = index; k >= 0 && members < SInstanceStream::POSE_HEIGHT; k = parts[k].next)
        {
            Part& part = parts[k];
            CRTGeometry* other = part.geometry;
            if (part.grouped || part.slot != first.slot || other->m_resource != g->m_resource)
                continue;
            GearDetail mismatch = GdNone;
            if (!first.env.Matches(part.env) || !SameSkinGlow(first.glow, part.glow))
                mismatch = GdEffectMismatch;
            else if (part.indices != ib)
                mismatch = GdIndexMismatch;
            else if (first.ranges ?
                !CompareSkinSlots(g, other, g->m_materialSet == other->m_materialSet, GetMaterialSlotCount(g), first.slot) :
                !SameSkinLayout(g, other, first.variant, part.variant))
                mismatch = GdLayoutMismatch;
            if (mismatch != GdNone)
            {
                if (first.gear) first.gear->Mismatch(mismatch);
                if (part.gear) part.gear->Mismatch(mismatch);
                continue;
            }
            part.grouped = true;
            part.sockets = GetBonePalette(other->m_owner, part.branch);
            if (part.sockets)
                group[members++] = &part;
            else
            {
                missingPalette = true;
                if (part.gear) part.gear->Reach(GearPalette);
            }
        }
        matching.End();
        if (members < 2)
        {
            if (missingPalette && members && group[0]->gear)
                group[0]->gear->Reach(GearPalette);
            continue;
        }
        if (profile)
            for (unsigned k = 0; k < members; ++k)
                if (group[k]->gear) group[k]->gear->Reach(GearMaterial);
        // A shared submission is attributed only when every member is equipment.
        bool equipment = PerformancePanel::MeasuringModel();
        for (unsigned k = 0; equipment && k < members; ++k)
            equipment = PerformancePanel::IsEquipment(items[group[k]->actor].pModel, group[k]->branch);
        PerformancePanel::ModelScope equipmentTime(PerformancePanel::ModelEquipment, equipment);
        IDirect3DVertexBuffer9* vb = g->m_resource->m_pVertexBuffer->GetVertexBuffer();
        const MaterialSlotVector& slots = GetMaterialSlots(g);
        const int materials = GetMaterialSlotCount(g);
        if (!ib || !ib->m_pIB || !vb || materials <= 0 || (size_t)materials > slots.size())
            continue;
        unsigned ordinal = 0;
        // One immutable group, one scratch buffer. Only retain complete single batches.
        const LVector<WORD>::Type* packed = NULL;
        SInstanceStream::Mesh batch[SInstanceStream::POSE_HEIGHT];
        SInstanceStream::EnvMesh envBatch[SInstanceStream::POSE_HEIGHT];
        const CRTModEnvMap::Instance& env = first.env;
        const bool reflection = env.mod && !env.baseOnly;
        Part* selected[SInstanceStream::POSE_HEIGHT];
        if (first.slot < materials)
        {
            const int m = first.slot;
            const SCRTGeometryMaterialSlotElem& slot = slots[m];
            if (!slot.triangleCount)
                continue;
            PerformancePanel::SectionScope materialCheck(PerformancePanel::Match);
            CPrimMtrl* material = FindMaterial(g, m);
            const DWORD flags = material ? material->m_data.dwFlags | MTRL_MODULATE2X : 0;
            const bool envSlot = !env.mod || ((env.material == -1 || env.material == m) &&
                !(flags & 0x10000) && (env.baseOnly || (m_pEnvironmentMatrix && g_instanceStream.EnvReady())));
            bool eligible = false;
            if (envSlot && material)
            {
                SkinLayoutCache::Material* cached;
                if (!SkinLayoutCache::Get().LookupMaterial(flags, cached))
                {
                    cached->flags = flags;
                    cached->eligible = !(flags & (MTRL_TWO_SIDED | MTRL_SELF_LIT_AT_NIGHT |
                        MTRL_SPECULAR | MTRL_KEEP_STATES | MTRL_TEXTURE_STAGE1 | MTRL_TEX_REVERSE)) &&
                        GetMaterialTexCoord(flags) == TEXCOORD_TEXTURE0;
                    cached->valid = true;
                }
                eligible = cached->eligible;
            }
            IDirect3DBaseTexture9* texture = eligible ? g->GetMaterialTexture(m) : NULL;
            materialCheck.End();
            bool bound = false;
            int glowFlags = MTRL_MODULATE2X;
            mode[2] = first.glow ? 1.0f : 0.0f;
            mode[3] = (float)env.op;
            int envFlags = env.material == -1 ? MTRL_MODULATE2X : (int)flags;
            for (size_t r = 0; r < slot.ranges.size(); ++r)
            {
                const SCRTGeometryRangeElem& range = slot.ranges[r];
                if (!range.indexCount)
                    continue;
                const unsigned id = ordinal++;
                if (id >= 32)
                    break;
                if (!texture || range.firstIndex < 0 || range.vertexCount <= 0 ||
                    range.indexCount < 0 || range.indexCount % 3)
                    continue;
                const LVector<WORD>::Type& indices = *GetRangeBones(range);
                if (indices.size() > SInstanceStream::MAX_POSE_ROWS / 3 - 1)
                {
                    if (profile)
                        for (unsigned k = 0; k < members; ++k)
                            if (group[k]->gear) group[k]->gear->Reach(GearBones);
                    continue;
                }
                const unsigned perPose = 3 * ((unsigned)indices.size() + 1);
                const unsigned constantLimit = SInstanceStream::MAX_ROWS / perPose;
                const bool available = g_instanceStream.textureSkinVS && g_instanceStream.poseTexture &&
                    (!reflection || g_instanceStream.envTextureVS);
                bool large = available && (members > constantLimit || PreferPoseTexture());
                if (!large && constantLimit < 2)
                {
                    if (profile)
                        for (unsigned k = 0; k < members; ++k)
                            if (group[k]->gear) group[k]->gear->Reach(GearBones);
                    continue;
                }
                unsigned limit = large ? (unsigned)SInstanceStream::POSE_HEIGHT : constantLimit;
                float* rows = g_instanceStream.poseScratch;
                bool reuse = packed && (*packed == indices);
                packed = NULL;
                unsigned cursor = 0;
                while (cursor + 1 < members && g_instanceStream.enabled)
                {
                    unsigned n = reuse ? members : 0;
                    unsigned hits = 0;
                    if (reuse)
                    {
                        cursor = members;
                        hits = n;
                        if (MeasuringModel()) cpuGroups.ticks[PosePackHits]+=n;
                    }
                    {
                        PerformancePanel::ModelScope packing(PerformancePanel::ModelBones);
                        while (cursor < members && n < limit)
                        {
                        Part* part = group[cursor++];
                        const LVector<CRTSocket*>::Type& bones = *part->sockets;
                        float* pose = rows + n * perPose * 4;
                        const D3DXMATRIX* sources[SInstanceStream::MAX_POSE_ROWS/3-1];
                        unsigned j=0;
                        for (;j<indices.size();++j)
                        {
                            if (indices[j]>=bones.size()) break;
                            CRTSocket* socket=bones[indices[j]];
                            if (!socket || ((socket->m_flags & 2) ? !socket->m_pWorldMatrix : !socket->m_pPose)) break;
                            sources[j]=(socket->m_flags & 2) ? socket->m_pWorldMatrix : &socket->m_pPose[2];
                        }
                        if (j!=indices.size())
                        {
                            if (part->gear) part->gear->Reach(GearBones);
                            continue;
                        }
                        const unsigned key=j ? ((DWORD_PTR)sources[0]>>4) ^ ((DWORD_PTR)sources[j-1]>>2) : 0;
                        LocalPose& local=localPoses[((key+perPose)*2654435761u)>>24];
                        bool same=j && local.pass==s_skinPassId && local.length==j &&
                            !memcmp(local.ptrs,sources,j*sizeof(const D3DXMATRIX*));
                        if (same)
                        {
                            memcpy(pose,local.values,perPose*16);
                            ++hits;
                            if (MeasuringModel()) ++cpuGroups.ticks[PosePackHits];
                        }
                        else
                        {
                            CrowdRender::PackBone(pose, identity);
                            for (j=0;j<indices.size();++j)
                            {
                                const D3DXMATRIX* matrix=sources[j];
                                local.ptrs[j]=matrix;
                                const unsigned cell = ((unsigned)((DWORD_PTR)matrix >> 4) * 2654435761u) >> 26;
                                PackedBone& cached = packedBones[part->actor][cell];
                                const unsigned __int64 mask = 1ui64 << cell;
                                if ((occupied[part->actor] & mask) && cached.source == matrix)
                                    ++BonePalette::Counters().shared;
                                else
                                {
                                    CrowdRender::PackBone(cached.values, *matrix);
                                    cached.source = matrix;
                                    occupied[part->actor] |= mask;
                                }
                                memcpy(pose + (j + 1) * 12, cached.values, sizeof(cached.values));
                            }
                            local.pass=s_skinPassId;
                            local.length=j;
                            memcpy(local.values,pose,perPose*16);
                        }
                        batch[n] = transforms[part->actor];
                        if (part->glow)
                        {
                            const DWORD tint = part->glow->m_dwTextureFactor;
                            batch[n].ambient[0] = ((tint >> 16) & 255) / 255.0f;
                            batch[n].ambient[1] = ((tint >> 8) & 255) / 255.0f;
                            batch[n].ambient[2] = (tint & 255) / 255.0f;
                            batch[n].light[0] = part->glow->m_matScroll._41;
                            batch[n].light[1] = part->glow->m_matScroll._42;
                        }
                        batch[n].ambient[3] = (float)(large ? n : n * perPose);
                        if (reflection)
                        {
                            const unsigned actor = part->actor;
                            SInstanceStream::EnvMesh& target = envTransforms[actor];
                            if (!envReady[actor])
                            {
                                D3DXMATRIX view, sphere;
                                const D3DXMATRIX* world = static_cast<const D3DXMATRIX*>(
                                    static_cast<CCompoundObj*>(items[actor].pModel)->GetTransform());
                                D3DXMatrixMultiply(&view, world, g_GlobalObj.m_pView);
                                D3DXMatrixMultiplyTranspose(&sphere, &view, m_pEnvironmentMatrix);
                                memcpy(target.axisX, &sphere._11, sizeof(target.axisX));
                                memcpy(target.axisY, &sphere._21, sizeof(target.axisY));
                                envReady[actor] = true;
                            }
                            target.transform = batch[n];
                            target.factor = part->env.factor;
                            envBatch[n] = target;
                        }
                        selected[n++] = part;
                        }
                    }
                    if (n < 2)
                    {
                        if (n && selected[0]->gear) selected[0]->gear->Reach(GearBones);
                        break;
                    }
                    if (!bound)
                    {
                        PerformancePanel::ModelScope materialTime(PerformancePanel::ModelMaterial);
                        if (env.mod)
                        {
                            // Reserved04 also sets the exact alpha function/reference and samplers.
                            int hr = env.mod->Reserved04(env.material, 0, &envFlags);
                            if (FAILED(hr) || ((envFlags & MTRL_TEX_SPHERE_MAP) != 0) != reflection)
                            {
                                env.mod->Reserved05(env.material, &envFlags);
                                break;
                            }
                            if (!(envFlags & MTRL_KEEP_STATES))
                            {
                                ApplyMaterialFlags(flags | envFlags);
                                SetMaterialColorConstants(material->m_data.material.Diffuse);
                            }
                            if (reflection) g_RStateMgr.SetTexture(1, texture);
                            else SetMaterialTexture(flags | envFlags, texture);
                        }
                        else if (first.glow)
                        {
                            if (FAILED(first.glow->Reserved04(0, 0, &glowFlags)))
                            {
                                first.glow->Reserved05(0, &glowFlags);
                                break;
                            }
                            g_RStateMgr.SetTexture(1, texture);
                        }
                        else
                        {
                            ApplyMaterialFlags(flags);
                            SetMaterialColorConstants(material->m_data.material.Diffuse);
                            SetMaterialTexture(flags, texture);
                        }
                        g_RStateMgr.FlushRenderStates();
                        const DWORD op = g_RStateMgr.GetCachedTextureStageState(0,D3DTSS_COLOROP);
                        IDirect3DBaseTexture9* tex = g_RStateMgr.m_apTexture[0];
                        state.materialKnown = false;
                        if (g_RStateMgr.m_bTextureEnabled && op != CRStateMgr::kInvalidState &&
                            tex != reinterpret_cast<IDirect3DBaseTexture9*>(-1))
                            state.Material(tex != NULL,op);
                        bound = true;
                    }
                    // In automatic mode small groups use constants unless their
                    // entire palette is already resident. Never upload on that probe.
                    const bool probe = !large && available && g_instanceStream.uploadedCount && hits == n;
                    bool ok=false;
                    if (large && CycleEnabled() && (reflection ? g_instanceStream.envCycleVS : g_instanceStream.cycleVS))
                    {
                        ModelScope sampleTime(ModelBones);
                        static SInstanceStream::CycleRows cycle;
                        cycle.count=n;
                        const unsigned stride=perPose*4;
                        for (unsigned k=0;k<n;++k)
                        {
                            const float* reference=rows+k*stride;
                            float* firstRow=cycle.data+k*stride;
                            cycle.second[k]=k;
                            cycle.time[k]=0;
                            int result=0;
                            const LVector<CRTSocket*>::Type& sockets=*selected[k]->sockets;
                            if (cycle.count<SInstanceStream::POSE_HEIGHT && !indices.empty() && !sockets.empty())
                                result=CyclePose::Sample(selected[k]->geometry->m_owner,&sockets[0],sockets.size(),
                                    &indices[0],indices.size(),reference,firstRow,cycle.data+cycle.count*stride,cycle.time[k]);
                            if (result==1) cycle.second[k]=cycle.count++;
                            else
                            {
                                if (MeasuringModel()) ++cpuGroups.ticks[result<0 ? CycleErrors : CycleRejected];
                                memcpy(firstRow,reference,stride*sizeof(float));
                                cycle.time[k]=0;
                            }
                        }
                        if (cycle.count>n)
                        {
                            ok=g_instanceStream.DrawTextureSkin(g_RStateMgr.m_pDevice,batch,n,mode,vb,ib->m_pIB,
                                range.baseVertex,range.vertexCount,range.firstIndex,range.indexCount/3,
                                rows,perPose,reflection ? envBatch : NULL,&state,true,&cycle);
                            if (MeasuringModel())
                            {
                                if (ok) cpuGroups.ticks[CycleItems]+=cycle.count-n;
                                else ++cpuGroups.ticks[PoseFallback];
                            }
                        }
                    }
                    if (!ok && (large || probe))
                        ok=g_instanceStream.DrawTextureSkin(g_RStateMgr.m_pDevice, batch, n, mode, vb, ib->m_pIB,
                            range.baseVertex, range.vertexCount, range.firstIndex, range.indexCount / 3,
                            rows, perPose, reflection ? envBatch : NULL, &state, large);
                    if (!ok && large)
                    {
                        if (MeasuringModel()) ++cpuGroups.ticks[PoseFallback];
                        if (constantLimit >= 2 && g_instanceStream.enabled)
                        {
                            // A texture group holds all members. No draw has succeeded
                            // for this range yet. Rebuild offsets and split for c32+.
                            large = false;
                            limit = constantLimit;
                            cursor = 0;
                            reuse = false;
                            continue;
                        }
                    }
                    if (!ok && !large)
                        ok = g_instanceStream.Draw(g_RStateMgr.m_pDevice, batch, n, mode, vb, ib->m_pIB,
                            range.baseVertex, range.vertexCount, range.firstIndex, range.indexCount / 3,
                            false, NULL, rows, n * perPose, false, false, reflection ? envBatch : NULL, false, &state);
                    if (!ok)
                    {
                        if (profile)
                            for (unsigned k = 0; k < n; ++k)
                                if (selected[k]->gear) selected[k]->gear->Reach(GearDraw);
                        break;
                    }
                    if (n == members)
                        packed = &indices;
                    for (unsigned s = 0; s < n; ++s)
                    {
                        selected[s]->done->MarkSlot(selected[s]->start, id);
                        if (profile && selected[s]->reduced) ++cpuGroups.ticks[MixedInstances];
                    }
                    if (profile && first.ranges)
                    {
                        ++cpuGroups.ticks[SlotBatches];
                        cpuGroups.ticks[SlotInstances] += n;
                    }
                    ++g_RStateMgr.m_nDrawCallCount;
                    g_RStateMgr.m_nPrimitiveCount += n * (range.indexCount / 3);
                    {
                        RenderSnapshot::DrawCmd cmd;
                        cmd.kind = RenderSnapshot::CMD_SKIN_GROUP;
                        cmd.sortKey = ((DWORD)first.slot << 16) | (n & 0xFFFFu);
                        cmd.branchKey = first.branch;
                        cmd.flags = (reflection ? 1u : 0u) | (large ? 2u : 0u);
                        cmd.owner = g;
                        cmd.resource = vb;
                        memcpy(cmd.world, batch[0].wvp, sizeof(cmd.world));
                        RenderSnapshot::Current().WriteFrame().PushCommand(cmd);
                    }
                }
            }
            if (bound)
            {
                PerformancePanel::ModelScope materialRestore(PerformancePanel::ModelMaterial);
                if (env.mod)
                {
                    if (!(envFlags & MTRL_KEEP_STATES)) RestoreMaterialFlags(flags | envFlags);
                    env.mod->Reserved05(env.material, &envFlags);
                }
                else if (first.glow)
                {
                    first.glow->Reserved05(0, &glowFlags);
                    g_RStateMgr.SetTexture(1, NULL);
                }
                else
                    RestoreMaterialFlags(flags);
            }
        }
        for (unsigned a = 0; a < members; ++a)
        {
            const bool complete = group[a]->done->Complete(group[a]->ranges ? group[a]->ranges : ordinal);
            if (complete)
                drawn[group[a]->actor] |= group[a]->bit;
            if (group[a]->gear && group[a]->done->bits)
                group[a]->gear->Reach(complete ? GearFull : GearPartial);
        }
    }
}

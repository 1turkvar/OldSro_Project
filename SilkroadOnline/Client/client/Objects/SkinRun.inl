// Group by shared resource and LOD once, then submit each nonempty material range independently.
void CObjRendererVS::DrawSkinGroups(const SRenderItem* items, unsigned count, DWORD* drawn,
                                    SkinQueue::Coverage (*coverage)[32])
{
    memset(coverage, 0, sizeof(*coverage) * count);
    struct Part
    {
        CRTGeometry* geometry;
        DWORD branch, bit;
        SkinQueue::Coverage* done;
        const LVector<CRTSocket*>::Type* sockets;
        bool grouped;
        unsigned actor;
        int next;
    };
    enum { Buckets = 128, MaxParts = 256 };
    Part parts[MaxParts];
    int heads[Buckets];
    memset(heads, -1, sizeof(heads));
    int total = 0;
    SInstanceStream::Mesh transforms[SkinQueue::Capacity];
    for (unsigned i = 0; i < count; ++i)
    {
        CCompoundObj* obj = static_cast<CCompoundObj*>(items[i].pModel);
        if (!obj || !obj->m_pSkeleton || items[i].pWorldMatrix ||
            !FillMeshInstance(transforms[i], obj, static_cast<const D3DXMATRIX*>(obj->GetTransform()),
                              m_vNegatedLightDirection))
            continue;
        DWORD bit = 1;
        unsigned ordinal = 0;
        GeometryMap& geometries = GetGeometries(obj);
        for (GeometryMap::iterator it = geometries.begin(); it != geometries.end() && bit && total < MaxParts;
             ++it, bit <<= 1, ++ordinal)
        {
            CRTGeometry* g = it->second;
            if (!g || !g->m_field98 || g->m_owner != obj || !g->m_resource || g->m_hasGeometryData ||
                g->m_materialCoverageBuilt || !g->m_materialOverrides.empty())
                continue;
            CResObject* r = g->m_resource;
            if (r->m_bSkinnedPass != 1 || r->m_dwRenderPasses != CResObject::PASS_MESH ||
                (r->m_dwFileFlags & CResObject::FILEFLAG_TWO_SIDED) ||
                !r->m_pVertexBuffer || r->m_pVertexBuffer->GetVertexStride() != 40 ||
                (unsigned)g->m_materialSet >= CResObject::MATERIALSET_MAXCOUNT ||
                (unsigned)g->GetIndexBufferVariant() >= CResObject::MATERIALSET_MAXCOUNT)
                continue;
            unsigned bucket = ((DWORD_PTR)r >> 4) & (Buckets - 1);
            Part& part = parts[total];
            part.geometry = g;
            part.branch = it->first;
            part.bit = bit;
            part.done = &coverage[i][ordinal];
            part.grouped = false;
            part.actor = i;
            part.next = heads[bucket];
            heads[bucket] = total++;
        }
    }

    const float mode[4] = { GetRenderOption() ? 1.0f : 0.0f, GetRenderMode() ? 1.0f : 0.0f, 0, 0 };
    D3DXMATRIX identity;
    D3DXMatrixIdentity(&identity);
    C_ASSERT(SkinQueue::Capacity == (int)SInstanceStream::POSE_HEIGHT);
    for (int index = total - 1; index >= 0; --index)
    {
        Part& first = parts[index];
        if (first.next < 0 || first.grouped)
            continue;
        CRTGeometry* g = first.geometry;
        const int variant = g->GetIndexBufferVariant();
        Part* group[SkinQueue::Capacity];
        unsigned members = 0;
        for (int k = index; k >= 0 && members < SkinQueue::Capacity; k = parts[k].next)
        {
            Part& part = parts[k];
            CRTGeometry* other = part.geometry;
            if (part.grouped || other->m_resource != g->m_resource ||
                other->m_materialSet != g->m_materialSet || other->GetIndexBufferVariant() != variant)
                continue;
            part.grouped = true;
            part.sockets = GetBonePalette(other->m_owner, part.branch);
            if (part.sockets)
                group[members++] = &part;
        }
        if (members < 2)
            continue;
        IIndexBuffer<unsigned short>* ib = SelectIndexBuffer(g);
        IDirect3DVertexBuffer9* vb = g->m_resource->m_pVertexBuffer->GetVertexBuffer();
        const MaterialSlotVector& slots = GetMaterialSlots(g);
        const int materials = GetMaterialSlotCount(g);
        if (!ib || !ib->m_pIB || !vb || materials <= 0 || (size_t)materials > slots.size())
            continue;
        unsigned ordinal = 0;
        // One immutable group, one scratch buffer. Only retain complete single batches.
        const LVector<WORD>::Type* packed = NULL;
        SInstanceStream::Mesh batch[SkinQueue::Capacity];
        Part* selected[SkinQueue::Capacity];
        for (int m = 0; m < materials && ordinal <= 32; ++m)
        {
            const SCRTGeometryMaterialSlotElem& slot = slots[m];
            if (!slot.triangleCount)
                continue;
            CPrimMtrl* material = FindMaterial(g, m);
            const DWORD flags = material ? material->m_data.dwFlags | MTRL_MODULATE2X : 0;
            const bool eligible = material && !(flags & (MTRL_TWO_SIDED | MTRL_SELF_LIT_AT_NIGHT |
                MTRL_SPECULAR | MTRL_KEEP_STATES | MTRL_TEXTURE_STAGE1 | MTRL_TEX_REVERSE)) &&
                GetMaterialTexCoord(flags) == TEXCOORD_TEXTURE0;
            IDirect3DBaseTexture9* texture = eligible ? g->GetMaterialTexture(m) : NULL;
            bool bound = false;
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
                    continue;
                const unsigned perPose = 3 * ((unsigned)indices.size() + 1);
                const bool large = perPose * 2 > SInstanceStream::MAX_ROWS;
                if (large && !g_instanceStream.textureSkinVS)
                    continue;
                const unsigned limit = large ? (unsigned)SkinQueue::Capacity : SInstanceStream::MAX_ROWS / perPose;
                float* rows = g_instanceStream.poseScratch;
                const bool reuse = packed && (*packed == indices);
                packed = NULL;
                unsigned cursor = 0;
                while (cursor + 1 < members && g_instanceStream.enabled)
                {
                    unsigned n = reuse ? members : 0;
                    if (reuse)
                        cursor = members;
                    while (cursor < members && n < limit)
                    {
                        Part* part = group[cursor++];
                        const LVector<CRTSocket*>::Type& bones = *part->sockets;
                        float* pose = rows + n * perPose * 4;
                        CrowdRender::PackBone(pose, identity);
                        size_t j = 0;
                        for (; j < indices.size(); ++j)
                        {
                            if (indices[j] >= bones.size())
                                break;
                            CRTSocket* socket = bones[indices[j]];
                            if (!socket || ((socket->m_flags & 2) ? !socket->m_pWorldMatrix : !socket->m_pPose))
                                break;
                            const D3DXMATRIX* matrix = (socket->m_flags & 2) ? socket->m_pWorldMatrix : &socket->m_pPose[2];
                            CrowdRender::PackBone(pose + (j + 1) * 12, *matrix);
                        }
                        if (j != indices.size())
                            continue;
                        batch[n] = transforms[part->actor];
                        batch[n].ambient[3] = (float)(large ? n : n * perPose);
                        selected[n++] = part;
                    }
                    if (n < 2)
                        break;
                    if (!bound)
                    {
                        ApplyMaterialFlags(flags);
                        SetMaterialColorConstants(material->m_data.material.Diffuse);
                        SetMaterialTexture(flags, texture);
                        g_RStateMgr.FlushRenderStates();
                        bound = true;
                    }
                    bool ok = large ?
                        g_instanceStream.DrawTextureSkin(g_RStateMgr.m_pDevice, batch, n, mode, vb, ib->m_pIB,
                            range.baseVertex, range.vertexCount, range.firstIndex, range.indexCount / 3, rows, perPose) :
                        g_instanceStream.Draw(g_RStateMgr.m_pDevice, batch, n, mode, vb, ib->m_pIB,
                            range.baseVertex, range.vertexCount, range.firstIndex, range.indexCount / 3,
                            false, NULL, rows, n * perPose);
                    if (!ok)
                        break;
                    if (n == members && CrowdRender::On12Active())
                        packed = &indices;
                    for (unsigned s = 0; s < n; ++s)
                        selected[s]->done->Mark(id);
                    ++g_RStateMgr.m_nDrawCallCount;
                    g_RStateMgr.m_nPrimitiveCount += n * (range.indexCount / 3);
                }
            }
            if (bound)
                RestoreMaterialFlags(flags);
        }
        for (unsigned a = 0; a < members; ++a)
            if (group[a]->done->Complete(ordinal))
                drawn[group[a]->actor] |= group[a]->bit;
    }
}

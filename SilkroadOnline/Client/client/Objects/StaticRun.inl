// Included at the queue boundary in CObjRendererVS.cpp.
namespace
{
    // The same material can have multiple contiguous ranges. Never merge across a
    // base-vertex change, a gap, a lightmap binding, or a bone palette upload.
    void DrawStaticRanges(const SCRTGeometryMaterialSlotElem& slot)
    {
        const LVector<SCRTGeometryRangeElem>::Type& ranges = slot.ranges;
        for (size_t i = 0; i < ranges.size(); )
        {
            const SCRTGeometryRangeElem& first = ranges[i++];
            if (first.indexCount <= 0)
                continue;
            UINT indices = first.indexCount;
            int vertices = first.vertexCount;
            while (i < ranges.size())
            {
                const SCRTGeometryRangeElem& next = ranges[i];
                if (next.baseVertex != first.baseVertex || next.indexCount <= 0 ||
                    indices % 3 || next.indexCount % 3 || next.firstIndex < 0 ||
                    (UINT)next.firstIndex != (UINT)first.firstIndex + indices ||
                    (UINT)next.indexCount > 196605u - (indices < 196605u ? indices : 196605u))
                    break;
                indices += next.indexCount;
                if (next.vertexCount > vertices)
                    vertices = next.vertexCount;
                ++i;
            }
            g_RStateMgr.DrawIndexedPrimitive(D3DPT_TRIANGLELIST, first.baseVertex, 0, vertices,
                                             first.firstIndex, indices / 3);
        }
    }

    CRTGeometry* PlainGeometry(const SRenderItem& item)
    {
        CCompoundObj* obj = static_cast<CCompoundObj*>(item.pModel);
        if (!obj || item.pWorldMatrix || obj->m_emptyType || obj->m_pMixer || obj->m_pSkeleton ||
            obj->m_pModDriver || obj->m_movementEnabled || obj->m_auxiliaryValue || (obj->m_flags & 6) ||
            obj->m_packedColor != 0xFF000000 || !obj->m_pTransform || !obj->GetBehaviorByte() ||
            !obj->m_callbacks.empty() || !obj->m_paletteModifiers.empty() || obj->HasAnyTrailSource() ||
            obj->m_geometry.size() != 1)
            return NULL;
        CRTGeometry* g = obj->m_geometry.begin()->second;
        if (!g || g->m_owner != obj || !g->m_resource || !g->m_field98 || g->m_hasGeometryData ||
            g->m_materialCoverageBuilt || !g->m_materialOverrides.empty())
            return NULL;
        return g;
    }

    // Exact upper-3x3 row-vector transform v * (M_3x3)^-1 without building a full 4x4 inverse.
    bool TransformLightByInverse3x3(D3DXVECTOR3* out, const D3DXVECTOR3& v, const D3DXMATRIX& m)
    {
        const float c00 = m._22 * m._33 - m._23 * m._32;
        const float c01 = m._23 * m._31 - m._21 * m._33;
        const float c02 = m._21 * m._32 - m._22 * m._31;
        const float det = m._11 * c00 + m._12 * c01 + m._13 * c02;
        if (det > -1e-12f && det < 1e-12f)
            return false;
        const float invDet = 1.0f / det;
        const float c10 = m._13 * m._32 - m._12 * m._33;
        const float c11 = m._11 * m._33 - m._13 * m._31;
        const float c12 = m._12 * m._31 - m._11 * m._32;
        const float c20 = m._12 * m._23 - m._13 * m._22;
        const float c21 = m._13 * m._21 - m._11 * m._23;
        const float c22 = m._11 * m._22 - m._12 * m._21;
        out->x = (v.x * c00 + v.y * c01 + v.z * c02) * invDet;
        out->y = (v.x * c10 + v.y * c11 + v.z * c12) * invDet;
        out->z = (v.x * c20 + v.y * c21 + v.z * c22) * invDet;
        return true;
    }
}

// Only single-range opaque meshes can move. Fog commands, callbacks and modified models
// end the window before any state or object transformation is changed.
static CRTGeometry* BatchGeometry(const SRenderItem& item)
{
    CRTGeometry* g = PlainGeometry(item);
    if (!g)
        return 0;
    CResObject* resource = g->m_resource;
    if (resource->m_bSkinnedPass || resource->m_dwRenderPasses != CResObject::PASS_MESH ||
        (resource->m_dwFileFlags & CResObject::FILEFLAG_TWO_SIDED) || !resource->m_pVertexBuffer)
        return 0;
    const int variant = g->GetIndexBufferVariant();
    if ((unsigned)variant >= CResObject::MATERIALSET_MAXCOUNT ||
        (unsigned)g->m_materialSet >= CResObject::MATERIALSET_MAXCOUNT)
        return 0;
    if (GetMaterialSlotCount(g) != 1)
        return 0;
    const MaterialSlotVector& slots = GetMaterialSlots(g);
    if (slots.empty() || !slots[0].triangleCount || slots[0].ranges.size() != 1)
        return 0;
    const SCRTGeometryRangeElem& range = slots[0].ranges[0];
    CPrimMtrl* material = FindMaterial(g, 0);
    if (!material || range.indexCount <= 0 || range.indexCount % 3 || range.firstIndex < 0 ||
        range.vertexCount <= 0)
        return 0;
    const DWORD flags = material->m_data.dwFlags;
    if (flags & (CObjRendererVS::MTRL_KEEP_STATES | CObjRendererVS::MTRL_TEXTURE_STAGE1 |
                 CObjRenderer::MTRL_SPECULAR | CObjRenderer::MTRL_SELF_LIT_AT_NIGHT |
                 CObjRenderer::MTRL_ALPHA_TEST | CObjRenderer::MTRL_TWO_SIDED) ||
        GetMaterialTexCoord(flags) != CObjRendererVS::TEXCOORD_TEXTURE0 ||
        resource->m_pVertexBuffer->GetVertexStride() != 32)
        return NULL;
    return g;
}

static bool OpaqueQueueState()
{
    DWORD blend, write, depth, stencil, alpha;
    return SUCCEEDED(g_RStateMgr.GetRenderState(D3DRS_ALPHABLENDENABLE, &blend)) && !blend &&
           SUCCEEDED(g_RStateMgr.GetRenderState(D3DRS_ZWRITEENABLE, &write)) && write &&
           SUCCEEDED(g_RStateMgr.GetRenderState(D3DRS_ZENABLE, &depth)) && depth &&
           SUCCEEDED(g_RStateMgr.GetRenderState(D3DRS_STENCILENABLE, &stencil)) && !stencil &&
           SUCCEEDED(g_RStateMgr.GetRenderState(D3DRS_ALPHATESTENABLE, &alpha)) && !alpha;
}

static unsigned PrepareWindow(const SRenderItem* items, unsigned count, SRenderItem* output,
                              bool& reordered, DWORD& candidates)
{
    CrowdRender::Key keys[CrowdRender::Window];
    unsigned order[CrowdRender::Window];
    unsigned n = 0;
    for (; n < count && n < CrowdRender::Window; ++n)
    {
        CRTGeometry* g = BatchGeometry(items[n]);
        if (!g)
            break;
        keys[n].resource = g->m_resource;
        keys[n].material = g->m_materialSet;
        keys[n].variant = g->GetIndexBufferVariant();
    }
    reordered = CrowdRender::Group(keys, n, order) && OpaqueQueueState();
    if (reordered)
        for (unsigned i = 0; i < n; ++i)
            output[i] = items[order[i]];
    // Avoid rescanning singletons and rejected items. An unchanged window may continue
    // into the next one, so leave the final two slots eligible at the capacity boundary.
    C_ASSERT(CrowdRender::Window == 32);
    candidates = 0;
    for (unsigned j = 0; j < n; ++j)
    {
        if (j + 2 >= n)
        {
            if (!reordered && n == CrowdRender::Window)
                candidates |= 1u << j;
        }
        else if (reordered ? (keys[order[j]] == keys[order[j+1]] && keys[order[j]] == keys[order[j+2]])
                           : (keys[j] == keys[j+1] && keys[j] == keys[j+2]))
            candidates |= 1u << j;
    }
    return n;
}

static bool FillMeshInstance(SInstanceStream::Mesh& dst, CCompoundObj* obj,
                             const D3DXMATRIX* world, const D3DXVECTOR3& direction)
{
    const D3DXMATRIX& viewMat = *g_GlobalObj.m_pView;
    const float v13 = viewMat._13, v23 = viewMat._23, v33 = viewMat._33, v43 = viewMat._43;
    D3DXVECTOR3 light;
    if (!world || !TransformLightByInverse3x3(&light, direction, *world))
        return false;
    D3DXMATRIX wvp;
    D3DXMatrixMultiplyTranspose(&wvp, world, g_GlobalObj.m_pViewProjection);
    memcpy(dst.wvp, &wvp, sizeof(wvp));
    dst.viewZ[0] = world->_11 * v13 + world->_12 * v23 + world->_13 * v33 + world->_14 * v43;
    dst.viewZ[1] = world->_21 * v13 + world->_22 * v23 + world->_23 * v33 + world->_24 * v43;
    dst.viewZ[2] = world->_31 * v13 + world->_32 * v23 + world->_33 * v33 + world->_34 * v43;
    dst.viewZ[3] = world->_41 * v13 + world->_42 * v23 + world->_43 * v33 + world->_44 * v43;
    dst.light[0] = light.x;
    dst.light[1] = light.y;
    dst.light[2] = light.z;
    dst.light[3] = world->_42;
    const SCompoundVec4& color = obj->m_material.rgba[1];
    dst.ambient[0] = color.x * g_RStateMgr.m_light0Ambient.r;
    dst.ambient[1] = color.y * g_RStateMgr.m_light0Ambient.g;
    dst.ambient[2] = color.z * g_RStateMgr.m_light0Ambient.b;
    dst.ambient[3] = 1.0f;
    return true;
}

unsigned CObjRendererVS::DrawStaticRun(const SRenderItem* items, unsigned count)
{
    CRTGeometry* g = BatchGeometry(items[0]);
    if (!g)
        return 0;
    CResObject* resource = g->m_resource;
    const int variant = g->GetIndexBufferVariant();
    unsigned n = 1;
    for (; n < count && n < SInstanceStream::MAX_ITEMS; ++n)
    {
        CRTGeometry* other = PlainGeometry(items[n]);
        if (!other || other->m_resource != resource || other->m_materialSet != g->m_materialSet ||
            other->GetIndexBufferVariant() != variant)
            break;
    }
    if (n < 3)
        return 0;
    const SCRTGeometryRangeElem& range = GetMaterialSlots(g)[0].ranges[0];
    CPrimMtrl* material = FindMaterial(g, 0);
    const DWORD flags = material->m_data.dwFlags | MTRL_MODULATE2X;
    DWORD blend = TRUE, depthWrite = FALSE;
    g_RStateMgr.GetRenderState(D3DRS_ALPHABLENDENABLE, &blend);
    g_RStateMgr.GetRenderState(D3DRS_ZWRITEENABLE, &depthWrite);
    CVBStatic* vb = resource->m_pVertexBuffer;
    IIndexBuffer<unsigned short>* ib = SelectIndexBuffer(g);
    if (blend || !depthWrite || !ib || !ib->m_pIB || vb->GetVertexStride() != 32 || !vb->GetVertexBuffer())
        return 0;

    SInstanceStream::Mesh batch[SInstanceStream::MAX_ITEMS];
    const D3DXMATRIX* world = NULL;
    for (unsigned i = 0; i < n; ++i)
    {
        CCompoundObj* obj = static_cast<CCompoundObj*>(items[i].pModel);
        world = static_cast<const D3DXMATRIX*>(obj->GetTransform());
        if (!FillMeshInstance(batch[i], obj, world, m_vNegatedLightDirection))
            return 0;
    }

    const float mode[4] = { GetRenderOption() ? 1.0f : 0.0f, GetRenderMode() ? 1.0f : 0.0f, 0, 0 };
    {
        PerformancePanel::ModelScope materialTime(PerformancePanel::ModelMaterial);
        SetMaterialColorConstants(material->m_data.material.Diffuse);
        SetMaterialTexture(flags, g->GetMaterialTexture(0));
        g_RStateMgr.FlushRenderStates();
    }
    const DWORD fogEnable = g_RStateMgr.m_adwRenderState[D3DRS_FOGENABLE];
    const DWORD fogColor = g_RStateMgr.m_adwRenderState[D3DRS_FOGCOLOR];
    const DWORD colorOp = g_RStateMgr.GetCachedTextureStageState(0, D3DTSS_COLOROP);
    IDirect3DBaseTexture9* cachedTex0 = g_RStateMgr.m_apTexture[0];
    const float* meshPsPtr = NULL;
    float meshPsData[8];
    if (fogEnable != CRStateMgr::kInvalidState && fogColor != CRStateMgr::kInvalidState &&
        colorOp != CRStateMgr::kInvalidState &&
        cachedTex0 != reinterpret_cast<IDirect3DBaseTexture9*>(-1))
    {
        meshPsData[0] = ((fogColor >> 16) & 0xFF) / 255.0f;
        meshPsData[1] = ((fogColor >> 8) & 0xFF) / 255.0f;
        meshPsData[2] = (fogColor & 0xFF) / 255.0f;
        meshPsData[3] = fogEnable ? 1.0f : 0.0f;
        meshPsData[4] = cachedTex0 ? 1.0f : 0.0f;
        meshPsData[5] = colorOp == D3DTOP_MODULATE2X ? 2.0f : 1.0f;
        meshPsData[6] = 0.0f;
        meshPsData[7] = 0.0f;
        meshPsPtr = meshPsData;
    }
    if (!g_instanceStream.Draw(g_RStateMgr.m_pDevice, batch, n, mode, vb->GetVertexBuffer(), ib->m_pIB,
                               range.baseVertex, range.vertexCount, range.firstIndex, range.indexCount / 3,
                               false, meshPsPtr))
        return 0;
    ++g_RStateMgr.m_nDrawCallCount;
    g_RStateMgr.m_nPrimitiveCount += n * (range.indexCount / 3);
    g_RStateMgr.m_pTransformCache->matWorld = *world;
    g_RStateMgr.m_pDevice->SetTransform(D3DTS_WORLD, world);
    BindIndexBuffer(NULL);
    EndObjectPass();
    g_RStateMgr.SetRenderState(D3DRS_FOGENABLE, m_dwSavedFogEnable);
    return n;
}

// SIsBig::UpdateWorldBounds builds an axis-aligned box and calls ComputeCorners.
// Animated, modified, and multi-part models keep their existing render path.
static bool FieldObjectVisible(SIsBig* object, const D3DXVECTOR3& eye, bool lod, bool query)
{
    CCompoundObj* model = object->pResource;
    if (FieldVisibility::IntroActive())
    {
        // Include multi-part and overridden scenery. Do not change actor animation LOD.
        if (!model->m_pMixer && !model->m_pSkeleton && !model->m_movementEnabled &&
            model->m_lodIndex != 0)
            model->SetNormalizedLod(0.0f, 0);
        return true;
    }
    if (model->m_emptyType || model->m_pMixer || model->m_pSkeleton || model->m_pModDriver ||
        model->m_movementEnabled || model->m_auxiliaryValue || !model->m_callbacks.empty() ||
        !model->m_paletteModifiers.empty() || model->m_geometry.size() != 1 || model->HasAnyTrailSource())
        return true;
    CRTGeometry* geometry = model->m_geometry.begin()->second;
    if (!geometry || geometry->m_owner != model || !geometry->m_resource ||
        geometry->m_materialCoverageBuilt || geometry->m_hasGeometryData || !geometry->m_materialOverrides.empty())
        return true;
    CResObject* resource = geometry->m_resource;
    if (resource->m_bSkinnedPass || resource->m_dwRenderPasses != CResObject::PASS_MESH)
        return true;

    const float* box = object->worldBox.GetAabb();
    float distance2 = FieldVisibility::DistanceSquared(box, eye);
    const WORD type = resource->GetClassification();
    if (type < 2 || type == 5)
    {
        int level = lod ? FieldVisibility::Level(distance2, model->m_lodIndex) : 0;
        CIBStatic<unsigned short>* base = resource->m_apIndexBuffer[0];
        while (level > 0)
        {
            CIBStatic<unsigned short>* ib = resource->m_apIndexBuffer[level];
            if (base && ib && ib->m_pIB && ib->m_nCapacity && ib->m_nCapacity < base->m_nCapacity &&
                !resource->m_avecBatches[level].empty() &&
                resource->m_avecBatches[level].size() == resource->m_avecBatches[0].size())
                break;
            --level;
        }
        if (model->m_lodIndex != level)
            model->SetNormalizedLod(level * 0.25f, 0);
    }
    if (!query || distance2 < 400.0f * 400.0f || !geometry->m_field98 ||
        !model->m_pTransform || model->m_packedColor != 0xff000000 || (model->m_flags & 6))
        return true;
    if (!FieldVisibility::terrain.Hidden((DWORD)object, box))
        return true;
    ++FieldVisibility::totals.terrainHidden;
    return false;
}

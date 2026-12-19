#include "FieldVisibility.h"
#include "CResObject.h"

namespace FieldVisibility
{
    static bool RadiusSq(const float* lo, const float* hi, float& radiusSq)
    {
        float r2 = 0;
        for (int i=0; i<3; ++i)
        {
            if (!(lo[i] >= -10000 && lo[i] <= hi[i] && hi[i] <= 10000))
                return false;
            float extent = -lo[i] > hi[i] ? -lo[i] : hi[i];
            r2 += extent * extent;
        }
        radiusSq = r2;
        return r2 > 0;
    }

    bool HideActorModel(CIObject* object)
    {
        if (!actors.active || g_bCaptureMode || object == g_pLocalPlayer ||
            actors.frame != g_GlobalObj.GetOption188())
            return false;
        const bool player = object->IsExactKindOf(&g_CICUserRuntimeClass);
        if (!player && !object->IsExactKindOf(&g_CICMonsterRuntimeClass))
            return false;
        PerformancePanel::CpuScope visibility(PerformancePanel::GroupVisibility);
        CICharactor* actor = static_cast<CICharactor*>(object);
        if (!actor->m_dwGID || actor->m_bDrawnByRide || actor->m_bPointLightActive ||
            (g_pCGInterface && g_pCGInterface->m_dwSelectedObjectId == actor->m_dwGID) ||
            actor->GetRideObject() || actor->GetRiderObject() || !actor->m_decoList.empty())
            return false;
        CICUser* user = player ? static_cast<CICUser*>(actor) : NULL;
        if (user && (user->m_pStallModel || user->m_byEquipCooldownSeconds))
            return false;
        CCompoundObj* model = static_cast<CCompoundObj*>(object->GetCompoundObj());
        if (!model || !model->m_pTransform || !model->m_pSkeleton || model->m_emptyType ||
            model->m_movementEnabled || model->m_auxiliaryValue || (model->m_flags & 22) ||
            !model->m_callbacks.empty() || !model->m_paletteModifiers.empty() || model->HasAnyTrailSource())
            return false;
        const float* pos = model->m_pTransform->m + 12;
        const D3DXVECTOR3& eye = g_World.m_camera2.vEye;
        const float dx = pos[0]-eye.x, dy = pos[1]-eye.y, dz = pos[2]-eye.z;
        if (!(dx*dx + dy*dy + dz*dz > 120.0f * 120.0f))
            return false;

        // A compound may omit secondary resources from its cached box. Bound the
        // reach of every attached mesh around the actor, independent of yaw.
        // Compare squared radii inside the loop to avoid per-resource sqrtf calls.
        float bodySq;
        if (!RadiusSq(&object->m_bounds.min.x, &object->m_bounds.max.x, bodySq))
            return false;
        float scale = object->m_fScale;
        if (!(scale > 0 && scale < 100))
            return false;
        if (scale < 1) scale = 1;
        const float scaleSq = scale * scale;
        float reachSq = 0;
        for (LMap<DWORD,CResObject*>::Type::const_iterator it=model->m_resources.begin();
             it!=model->m_resources.end(); ++it)
        {
            const CResObject* resource = it->second;
            float r2;
            if (!resource || !RadiusSq(&resource->m_vBoundMin.x, &resource->m_vBoundMax.x, r2))
                return false;
            r2 *= scaleSq;
            if (it->first == 1)
            {
                if (r2 > bodySq) bodySq = r2;
            }
            else if (r2 > reachSq)
                reachSq = r2;
        }
        const float body = sqrtf(bodySq);
        const float reach = reachSq > 0 ? sqrtf(reachSq) : 0.0f;
        float bounds[6];
        if (!ActorBounds(pos, body, reach, eye, bounds))
            return false;
        ++totals.candidates;
        if (!actors.Hidden(actor->m_dwGID, bounds, (DWORD)object, (DWORD)model))
            return false;
        if (user)
        {
            ++totals.users;
            const CCObjCharacter* character = static_cast<const CCObjCharacter*>(actor->m_pAnimation);
            const CCObjCharacter::EquipVisualMap& visuals = character->m_mapEquipVisuals;
            for (CCObjCharacter::EquipVisualMap::const_iterator v=visuals.begin(); v!=visuals.end(); ++v)
            {
                const CCObjCharacter::SEquipVisual& item = v->second;
                if (item.dwItemId && (model->m_resources.count(item.nResource) ||
                    model->m_resources.count(item.nResource2)))
                    ++totals.equipment;
            }
        }
        else
            ++totals.mobs;
        return true;
    }
}

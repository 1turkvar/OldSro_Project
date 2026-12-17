// Included in ZoeZoeRnd.cpp. Only inspect actors on a rejected application.
namespace
{
    const CSkillData* OverlapActor(CSkillAction* action)
    {
        BYTE* actor = action ? Data_Ptr((BYTE*)action, 0x18) : NULL;
        return actor ? Actor_Skill(actor) : NULL;
    }

    bool ContainsOverlap(DWORD packed, BYTE key)
    {
        return key && ((BYTE)packed == key || (BYTE)(packed >> 8) == key ||
                       (BYTE)(packed >> 16) == key);
    }

    DWORD SecondaryOverlap(const CSkillData* skill)
    {
        const DWORD* value = skill ? SkillData_Ptr(skill, SKILLPTR_ovl2) : NULL;
        return value ? *value : 0;
    }

    void TraceBuffConflict(CGObjChar* caster, CGObjChar* target, const CSkillData* skill,
                           const CSkillData* other, const char* reason, DWORD key)
    {
        CGObj* from = caster ? GObj_Cast(caster) : NULL;
        CGObj* to = target ? GObj_Cast(target) : NULL;
        if (!skill || !from || !from->IsPC())
            return;
        const RefSkill* req = Row(skill);
        const RefSkill* active = other ? Row(other) : NULL;
        GameLog_Write(GLOG_INFO, "BuffOverlap",
            "char=%lu gid=%lu targetGid=%lu rule=%s key=%lu skill=%lu code=%.96s level=%u group=%lu "
            "mask=%06lX ovl2=%06lX activeSkill=%lu activeCode=%.96s activeLevel=%u activeGroup=%lu "
            "activeMask=%06lX activeOvl2=%06lX",
            ((CGObjPC*)caster)->GetCharID(), from->m_dwGameID, to ? to->m_dwGameID : 0UL,
            reason, key, (DWORD)req->ID, req->Basic_Code.c_str(), (unsigned)req->Basic_Level,
            (DWORD)req->GroupID, (DWORD)req->Action_Overlap, SecondaryOverlap(skill),
            active ? (DWORD)active->ID : 0UL, active ? active->Basic_Code.c_str() : "unknown",
            active ? (unsigned)active->Basic_Level : 0U, active ? (DWORD)active->GroupID : 0UL,
            active ? (DWORD)active->Action_Overlap : 0UL, SecondaryOverlap(other));
    }

    void TraceOverlapMask(CGCharSkillBlock* block, CGObjChar* caster,
                          const CSkillData* skill, DWORD mask, bool secondary)
    {
        if (!caster || !GObj_Cast(caster)->IsPC())
            return;
        const CSkillData* cast = OverlapActor(block->m_pCasting);
        // Follow HasOverlap's byte order, exemptions and active-before-casting priority.
        for (int shift = 0; shift < 24; shift += 8)
        {
            const BYTE key = (BYTE)(mask >> shift);
            if (!key || key == 29 || key == 35)
                continue;
            if (block->m_aqwOverlap[key >> 6] & ((unsigned __int64)1 << (key & 63)))
            {
                unsigned matches = 0;
                for (CGCharSkillBlock::ActionList::const_iterator it = block->m_listBuff.begin();
                     it != block->m_listBuff.end() && matches < 4; ++it)
                {
                    const CSkillData* active = OverlapActor(*it);
                    if (active && (ContainsOverlap((DWORD)Row(active)->Action_Overlap, key) ||
                                   ContainsOverlap(SecondaryOverlap(active), key)))
                    {
                        TraceBuffConflict(caster, block->m_pOwner, skill, active,
                                          secondary ? "ovl2.buff" : "action.buff", key);
                        ++matches;
                    }
                }
                if (!matches)
                    TraceBuffConflict(caster, block->m_pOwner, skill, NULL,
                                      secondary ? "ovl2.bitOnly" : "action.bitOnly", key);
                return;
            }
            if (cast && (ContainsOverlap(SkillData_GetOverlap(cast), key) ||
                         ContainsOverlap(SecondaryOverlap(cast), key)))
            {
                TraceBuffConflict(caster, block->m_pOwner, skill, cast,
                                  secondary ? "ovl2.casting" : "action.casting", key);
                return;
            }
        }
    }
}

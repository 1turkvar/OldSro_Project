// Diagnostic only. A timed job ID is category-specific, not always a RefObjID.
static WORD TraceItemOverlap(CGItemExpendable* item, CGObjPC* target, const char* rule,
                             int category, DWORD match = 0, DWORD tag = 0, const char* stream = NULL)
{
    CGObj* obj = GObj_Cast(item);
    DWORD ref = obj->GetRefObjID();
    const char* code = obj->GetCodeName();
    CTimedJobManager* jobs = target && category >= 0 ? target->vf374() : NULL;
    DWORD active = 0;
    if (jobs)
    {
        for (std::set<CTimedJob*>::const_iterator it = jobs->m_setJobs.begin();
             it != jobs->m_setJobs.end(); ++it)
        {
            ITimedJobCommonData* row = *it ? (*it)->GetRecord() : NULL;
            if (!row || row->GetCategory() != category)
                continue;
            DWORD id = (DWORD)row->GetJobID();
            if (category == 11 && id == ref)
                continue;
            if (category == 5 && tag)
            {
                if ((DWORD)row->GetData1() != tag || (DWORD)row->GetData2() != match)
                    continue;
            }
            else if (match && id != match)
                continue;
            active = id;
            break;
        }
    }
    GameLog_Write(GLOG_INFO, "BuffOverlap",
        "error=0x1894 targetGid=%lu item=%lu code=%.96s rule=%s category=%d activeJob=%lu "
        "match=%lu stream=%.96s dropRate=%.4f",
        target ? GObj_Cast(target)->m_dwGameID : 0UL, ref, code ? code : "unknown", rule,
        category, active, match, stream ? stream : "-",
        category == -1 && target ? (double)target->m_fDropRate : 0.0);
    return 0x1894;
}

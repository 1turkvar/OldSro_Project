#include "SR_GameServer/AsyncQuery_SkillManager.h"

#include "SR_GameServer/AsyncQuery_CollectionBook.h"
#include "SR_GameServer/GameExtern.h"
#include "SR_GameServer/GameServerExtern.h"
#include "SR_GameServer/Game.h"
#include "SR_GameServer/GObjPC.h"

#include <strsafe.h>

AQ_JOB_POOL(AQ_SkillManager);

void AQ_SkillManager::ReleaseId()
{
    COverlapJob::ReleaseId();
    m_dwOwnerID = 0;
}

BOOL AQ_SkillManager::Init(CGObjPC* pPC, int nOp, DWORD dwSkillID, DWORD dwValue)
{
    InitOwner();
    m_nType = AQ_TYPE_SKILL_MANAGER;
    m_dwOwnerID = *(DWORD*)((BYTE*)pPC + 0x08);
    m_dwSkillID = dwSkillID;
    m_adwC38[0] = pPC->GetCharID();
    m_adwC38[1] = 0;
    m_nOp = nOp;
    m_dwValue = dwValue;
    if (StringCchPrintfA(m_szQuery, sizeof(m_szQuery), "exec _skill_manage %d, %d, %d, %d", nOp,
                         pPC->GetCharID(), dwSkillID, dwValue))
    {
        BSAssertFail();
        return FALSE;
    }
    return TRUE;
}

bool AQ_SkillManager::Execute()
{
    return AQ_ExecuteQuery28(m_szQuery);
}

static bool FinishSkillJob(AQ_SkillManager* job, BOOL success)
{
    if (!job->m_dwOwnerID)
        return true;
    CGObjChar* owner = CGame::FindObjectByID(job->m_dwOwnerID);
    job->m_dwOwnerID = 0;
    if (!owner)
        return true;
    if (job->m_nOp == 1)
    {
        CGObjPC* pc = static_cast<CGObjPC*>(owner);
        if (!GObj_Cast(owner)->IsPC() || pc->GetCharID() != job->m_adwC38[0])
            return true;
        if (success)
            success = owner->m_SkillBlock.ApplyMasteryRaise(job->m_dwSkillID, job->m_dwValue,
                                                           (int)job->m_adwC38[1]);
        pc->SetAsyncQueryPending(0);
    }
    owner->m_SkillBlock.OnSkillManage(job->m_nOp, success, job->m_dwSkillID, job->m_dwValue);
    return true;
}

bool AQ_SkillManager::OnComplete()
{
    return FinishSkillJob(this, TRUE);
}

bool AQ_SkillManager::OnFail()
{
    return FinishSkillJob(this, FALSE);
}

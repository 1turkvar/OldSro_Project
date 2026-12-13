#include "SR_GameServer/AsyncQuery_MutatedItem.h"
#include "../../GoriExchange.h"

#include "BSLib/DB/Database.h"
#include "ServerCommon/InstanceRecords.h"
#include "ServerCommon/ShardDB.h"
#include "SR_GameServer/AsyncQuery_CharDataLoader.h"
#include "SR_GameServer/GameExtern.h"
#include "SR_GameServer/GameServerExtern.h"
#include "SR_GameServer/GObjChar.h"
#include "SR_GameServer/Game.h"

#include <strsafe.h>
#include "SR_GameServer/GObjPC.h"                // CGObjPC::OnAsyncQueryResult
#include "ServerFramework/ServerDataExtern.h"

AQ_JOB_POOL(AQ_MutatedItem);

AQ_MutatedItem::AQ_MutatedItem()
{
    m_goriState = Ready;
    m_goriGameID = m_goriCharID = m_goriFee = 0;
    m_couponCount = m_rewardSlot = 0;
    m_rewardID = m_rewardSerial = 0;
    m_w50 = 0;
    m_nType = AQ_TYPE_MUTATED_ITEM;
    m_dwJID = 0;
    m_bySlot = 0;
    m_dw54 = 0;
    m_pGachaReward = NULL;
}

void AQ_MutatedItem::ReleaseId()
{
    if (m_pGachaReward)
    {
        GetSingleton_CShardDB()->GetTable(4)->FreeRecord(m_pGachaReward);
        m_pGachaReward = NULL;
    }
    m_goriState = Ready;
    m_goriGameID = m_goriCharID = m_goriFee = 0;
    m_couponCount = m_rewardSlot = 0;
    m_rewardID = m_rewardSerial = 0;
    COverlapJob::ReleaseId();
    m_strQuery.clear();
    m_dwJID = 0;
    m_bySlot = 0;
    m_byFlags = 0;
    m_dw28 = 0;
    m_dw54 = 0;
}

BOOL AQ_MutatedItem::Init(BYTE byFlags, DWORD dwJID, BYTE bySlot, CInstanceItem* pItem,
                          DWORD dw28, WORD w50, DWORD dw54, DWORD dwCharID)
{
    InitOwner();
    if (!(dwCharID && dw28 == Gori::Coupon && !byFlags && !pItem) && !BuildQuery(byFlags, pItem))
        return FALSE;
    m_bySlot = bySlot;
    m_dwJID = dwJID;
    m_byFlags = byFlags;
    m_dw54 = dw54;
    m_dw28 = dw28;
    m_w50 = w50;
    if (dwCharID && (dw28 == Gori::Equipment || dw28 == Gori::Coupon))
    {
        m_goriCharID = dwCharID;
        char sql[1024];
        if (IsGoriList())
        {
            m_choiceCount = 0;
            if (FAILED(StringCchPrintfA(sql, ARRAYSIZE(sql),
                "SELECT TOP (%u) RewardID FROM dbo._GoriChoices WHERE CouponID=%u ORDER BY Position",
                (unsigned int)Gori::MaxChoices, dw54))) return FALSE;
        }
        else if (m_couponCount > 1)
        {
            if (!pItem || dw28 != Gori::Coupon || FAILED(StringCchPrintfA(sql, ARRAYSIZE(sql),
                "EXEC dbo._GoriStack %u,%u,%I64d,%u,%u,%u,%u,%d",
                dwCharID,(unsigned int)bySlot,pItem->ID64,dw54,pItem->RefItemID,
                m_couponCount,m_rewardSlot,pItem->Data))) return FALSE;
        }
        else
        {
            if (!pItem || pItem->MagParamNum > 12) return FALSE;
            const __int64* m = pItem->MagParam;
            if (FAILED(StringCchPrintfA(sql, ARRAYSIZE(sql),
                "EXEC dbo._GoriExchange %u,%u,%I64d,%u,%u,%u,%u,%u,%I64d,%d,%u,"
                "%I64d,%I64d,%I64d,%I64d,%I64d,%I64d,%I64d,%I64d,%I64d,%I64d,%I64d,%I64d; SELECT 1 AS GoriCommitted",
                dwCharID, (unsigned int)bySlot, pItem->ID64, dw54, pItem->RefItemID,
                (unsigned int)(dw28 == Gori::Coupon), m_goriFee, (unsigned int)pItem->OptLevel,
                pItem->Variance, pItem->Data, (unsigned int)pItem->MagParamNum,
                m[0],m[1],m[2],m[3],m[4],m[5],m[6],m[7],m[8],m[9],m[10],m[11])))
                return FALSE;
        }
        m_strQuery.assign(sql);
    }
    else if (m_pGachaReward)
    {
        char szGuard[320];
        if (FAILED(StringCchPrintfA(szGuard, ARRAYSIZE(szGuard),
            " AND REFITEMID = %u AND EXISTS (SELECT 1 FROM _Inventory WHERE CharID = %u "
            "AND Slot = %u AND ItemID = %I64d); "
            "IF @@ROWCOUNT <> 1 RAISERROR('Coupon update failed.',16,1)",
            dw54, dwCharID, (unsigned int)bySlot, pItem->ID64)))
            return FALSE;
        m_strQuery.insert(0, "SET NOCOUNT ON; ");
        m_strQuery.append(szGuard);
    }
    return TRUE;
}

BOOL AQ_MutatedItem::BuildQuery(BYTE byFlags, CInstanceItem* pItem)
{
    char szQuery[0xC00];
    m_strQuery.clear();
    if (!byFlags)
    {
        BSAssertFail();
        return FALSE;
    }
    if (byFlags == MUTATED_ITEM_REFITEMID)
    {
        StringCchPrintfA(szQuery, sizeof(szQuery),
                         "UPDATE _ITEMS SET REFITEMID = %d WHERE ID64 = %I64d",
                         pItem->RefItemID, pItem->ID64);
        m_strQuery.assign(szQuery, strlen(szQuery));
        return m_strQuery.size() != 0;
    }
    if (!pItem->BuildUpdate(m_strQuery, -1) || m_strQuery.size() == 0)
        return FALSE;
    if (byFlags & MUTATED_ITEM_REFITEMID)
    {
        std::string::size_type nPos = m_strQuery.find("SET", 0);
        if (nPos == std::string::npos)
            return FALSE;
        std::string strHead(m_strQuery, 0, nPos + 3);
        std::string strTail(m_strQuery, nPos + 3, std::string::npos);
        StringCchPrintfA(szQuery, sizeof(szQuery), "%s REFITEMID=%d, %s", strHead.c_str(),
                         pItem->RefItemID, strTail.c_str());
        m_strQuery = szQuery;
    }
    return m_strQuery.size() != 0;
}

bool AQ_MutatedItem::Execute()
{
    // The same code as AQ_AvatarSpecial::Execute (one function in the original).
    InterlockedIncrement(&g_lQueryCount);
    if (!g_pShardDB)
        BSAssertFail();
    if (m_goriCharID)
    {
        if (m_goriState != Ready)
            return m_goriState == Confirmed;
        m_choiceCount = 0;
        SQLHSTMT stmt = CDatabase::AllocStmt(g_pShardDB->GetSession(), 0);
        if (!stmt) return false;
        m_goriState = Executing;
        SQLRETURN rc = SQLExecDirect(stmt,(SQLCHAR*)m_strQuery.c_str(),SQL_NTS);
        if (rc == SQL_ERROR && !IsGoriList())
        {
            SQLCHAR state[6], message[256];
            SQLINTEGER native = 0;
            SQLSMALLINT length = 0;
            // Only explicit validation errors from the rolled-back Gori procedures are final.
            if (SQL_SUCCEEDED(SQLGetDiagRecA(SQL_HANDLE_STMT, stmt, 1, state, &native,
                                             message, sizeof(message), &length)) &&
                ((native >= 51000 && native <= 51004) || (native >= 51006 && native <= 51009)))
                m_goriState = Rejected;
        }
        while (SQL_SUCCEEDED(rc))
        {
            rc = SQLFetch(stmt);
            if (!SQL_SUCCEEDED(rc)) break;
            SQLINTEGER length = 0;
            if (m_choiceCount >= Gori::MaxChoices) { rc = SQL_ERROR; break; }
            rc = SQLGetData(stmt,1,SQL_C_SLONG,&m_choices[m_choiceCount],sizeof(DWORD),&length);
            if (!SQL_SUCCEEDED(rc) || length == SQL_NULL_DATA) { rc = SQL_ERROR; break; }
            if (m_couponCount > 1)
            {
                rc = SQLGetData(stmt,2,SQL_C_SBIGINT,&m_rewardID,sizeof(m_rewardID),&length);
                if (!SQL_SUCCEEDED(rc) || length == SQL_NULL_DATA || m_rewardID <= 0) { rc = SQL_ERROR; break; }
                rc = SQLGetData(stmt,3,SQL_C_SBIGINT,&m_rewardSerial,sizeof(m_rewardSerial),&length);
                if (!SQL_SUCCEEDED(rc) || length == SQL_NULL_DATA) { rc = SQL_ERROR; break; }
            }
            ++m_choiceCount;
        }
        bool ok = rc == SQL_NO_DATA && (IsGoriList() || (m_choiceCount == 1 && m_choices[0] == 1));
        if (ok) ok = SQLMoreResults(stmt) == SQL_NO_DATA;
        if (ok)
            m_goriState = Confirmed;
        SQLFreeHandle(SQL_HANDLE_STMT,stmt);
        if (!ok) LogPrintf(0x2000000, "Gori SQL failed CharID=%u Slot=%u Ref=%u", m_goriCharID, m_bySlot, m_dw54);
        return ok;
    }
    int nResult = CDatabase::ExecDirectWithReturnValue(g_pShardDB->GetSession(), 0,
                                                       m_strQuery.c_str(), 1, NULL);
    if ((nResult & ~1) == 0)
        return true;
    LogPrintf(0x2000000, "DB Query Error(%d): %s", nResult, m_strQuery.c_str());
    return false;
}

bool AQ_MutatedItem::OnComplete()
{
    CGObjPC* pPC = CGame::FindPCByJID(m_dwJID);
    if (m_goriCharID && (!pPC || (!IsGoriList() && !m_pGachaReward) || pPC->GetCharID() != m_goriCharID ||
        pPC->m_dwGameID != m_goriGameID))
        return true;
    if (m_goriCharID)
    {
        if (m_goriState != Confirmed)
            return true;
        m_goriState = Finished;
    }
    if (pPC && IsGoriList())
    {
        OnUnpost();
        CMsg* reply = pPC->AllocMsgForPeer(Gori::CouponAck);
        if (!reply)
        {
            pPC->Disconnect(4);
            return true;
        }
        BYTE result = 3, count = (BYTE)m_choiceCount;
        reply->WriteBytes(&result,1);
        reply->WriteBytes(&m_bySlot,1);
        reply->WriteBytes(&m_dw54,4);
        reply->WriteBytes(&count,1);
        if (count) reply->WriteBytes(m_choices,count*sizeof(DWORD));
        pPC->SendMsgToPeer(reply);
    }
    else if (pPC)
        pPC->OnAsyncQueryResult((DWORD)this, TRUE);
    return true;
}

bool AQ_MutatedItem::OnFail()
{
    CGObjPC* pPC = CGame::FindPCByJID(m_dwJID);
    if (m_goriCharID && (!pPC || (!IsGoriList() && !m_pGachaReward) || pPC->GetCharID() != m_goriCharID ||
        pPC->m_dwGameID != m_goriGameID))
        return true;
    if (m_goriCharID)
    {
        if (m_goriState == Finished)
            return true;
        bool reload = !IsGoriList() && (m_goriState == Executing || m_goriState == Confirmed);
        m_goriState = Finished;
        if (reload)
        {
            LogPrintf(0x2000000, "Gori outcome uncertain, reload required CharID=%u slot=%u item=%I64d",
                      m_goriCharID, (unsigned)m_bySlot, m_pGachaReward->ID64);
            pPC->Disconnect(4);
            return true;
        }
    }
    if (pPC && (m_pGachaReward || IsGoriList()))
    {
        OnUnpost();
        pPC->SendError(m_goriCharID ? Gori::ReplyOpcode(m_dw28) : 0xB119, 5);
        if (m_goriCharID) m_goriGameID = 0;
    }
    else if (pPC)
        pPC->OnAsyncQueryResult((DWORD)this, FALSE);
    return true;
}

void AQ_MutatedItem::OnPost()
{
    if (!m_dwJID)
        BSAssertFail();
    CGObjPC* pPC = CGame::FindPCByJID(m_dwJID);
    if (pPC)
        ((CGObjChar*)pPC)->SetAsyncQueryPending(1);
}

void AQ_MutatedItem::OnUnpost()
{
    // sub_465670 (shared with AQ_Trijob).
    CGObjPC* pPC = CGame::FindPCByJID(m_dwJID);
    if (pPC)
        ((CGObjChar*)pPC)->SetAsyncQueryPending(0);
}

#include "SR_GameServer/AsyncQuery_ItemXChanger.h"

#include "BSLib/DB/Database.h"
#include "ServerCommon/InstanceRecords.h"
#include "ServerCommon/ShardDB.h"
#include "SR_GameServer/AsyncQuery_LogWriter.h"
#include "SR_GameServer/AsyncQuery_CharDataLoader.h"
#include "SR_GameServer/InstanceItem.h"
#include "SR_GameServer/FleaMarket.h"
#include "SR_GameServer/GameExtern.h"
#include "SR_GameServer/GameServerExtern.h"
#include "SR_GameServer/GameWorldExtern.h"
#include "SR_GameServer/Transaction.h"
#include "SR_GameServer/TradeMgr.h"
#include "SR_GameServer/FMarketManager.h"
#include "SR_GameServer/GObjChar.h"
#include "SR_GameServer/Game.h"
#include "SR_GameServer/GItem.h"
#include "SR_GameServer/GObjPC.h"

#include <strsafe.h>
#include <string.h>

#include <algorithm>
#include "ServerFramework/ServerDataExtern.h"

// The equipment slots of an inventory (0 .. 12) cannot be traded.
static const BYTE TRADE_FIRST_INVENTORY_SLOT = 0x0D;

// The receiver of the items of side i.
static CGObjChar* FindReceiver(const TRADE_INFO& trade, int i)
{
    return CGame::FindObjectByID(trade.aSide[i == 0].dwID);
}

// The traded item in the receiver's inventory (the exchange is done in memory first).
static CGItem* FindTradedItem(CGObjChar* pReceiver, const trade_item* pEntry)
{
    CPCInventory* pInventory = pReceiver ? ((CGObjPC*)pReceiver)->GetInventory() : NULL;
    return pInventory && pEntry ? Storage_FindItemByDBID(pInventory, pEntry->m_nDBID) : NULL;
}

// The _LogItem row of a traded item (log operations 57 / 58 / 115 / 116).
static void LogTradedItem(BYTE byOperation, CGObjChar* pChar, CGObjChar* pOther,
                          const trade_item* pEntry, CGItem* pItem)
{
    BYTE byTo = pEntry->m_byDestSlot;
    BYTE byFrom = pEntry->m_bySlot;
    CLogBuilder* pBuilder = GetSingleton_CLogBuilder();
    pBuilder->LogItem(pChar, pOther, byOperation, byFrom, byTo, 0, GObj_Cast(pItem)->GetRefObjID(), pItem,
                      NULL, 0);
}

// The SQL statement buffer of Execute (0xC00 characters).
static const size_t XCHANGE_SQL_SIZE = 0xC00;

static bool BuildExchangeTransaction(const TRADE_INFO& trade, const __int64* pnRemainGold,
                                     std::string& strSql)
{
    // Do not adopt or roll back a transaction belonging to another database operation.
    strSql = "IF @@TRANCOUNT <> 0 BEGIN "
             "RAISERROR('Exchange connection already has a transaction.',16,1); RETURN; END; "
             "BEGIN TRY BEGIN TRANSACTION; DECLARE @MoveResult int; ";

    char szSql[XCHANGE_SQL_SIZE];
    for (int i = 0; i < 2; ++i)
    {
        const TRADE_SIDE& side = trade.aSide[i];
        const TRADE_SIDE& other = trade.aSide[1 - i];
        for (TRADE_SIDE::ItemList::const_iterator it = side.listItem.begin();
             it != side.listItem.end(); ++it)
        {
            const trade_item* pEntry = *it;
            if (FAILED(StringCchPrintfA(szSql, XCHANGE_SQL_SIZE,
                       "SET @MoveResult = NULL; "
                       "EXEC @MoveResult = dbo._STRG_MOVEITEM_NEW 38,0,%d,%d,%d,%d,0,%d,0; "
                       "IF @MoveResult IS NULL OR @MoveResult <= 0 OR XACT_STATE() <> 1 "
                       "OR @@TRANCOUNT <> 1 RAISERROR('Exchange item move failed.',16,1); ",
                       side.dwCharID, other.dwCharID, pEntry->m_bySlot, pEntry->m_byDestSlot,
                       pEntry->m_nExchangeItemData)))
                return false;
            strSql += szSql;
        }
        if (side.nGold)
        {
            if (pnRemainGold[i] < 0 ||
                FAILED(StringCchPrintfA(szSql, XCHANGE_SQL_SIZE,
                       "UPDATE dbo._Char SET RemainGold = %I64d WHERE CharID = %d; "
                       "IF @@ROWCOUNT <> 1 RAISERROR('Exchange gold update failed.',16,1); ",
                       pnRemainGold[i], side.dwCharID)))
                return false;
            strSql += szSql;
        }
    }

    strSql += "COMMIT TRANSACTION; END TRY "
              "BEGIN CATCH "
              "IF XACT_STATE() <> 0 ROLLBACK TRANSACTION; "
              "DECLARE @ExchangeError nvarchar(2048); SET @ExchangeError = ERROR_MESSAGE(); "
              "RAISERROR(N'%s',16,1,@ExchangeError); RETURN; END CATCH; "
              "SELECT CAST(1 AS int) AS OldSroExchangeCommitted;";
    return true;
}

static bool ExecuteExchangeTransaction(CDBSessionMgr* pSession, const std::string& strSql)
{
    SQLHSTMT hStmt = CDatabase::AllocStmt(pSession, 0);
    if (!hStmt)
        return false;

    InterlockedIncrement(&g_lQueryCount);
    SQLRETURN nResult = SQLExecDirect(hStmt, (SQLCHAR*)strSql.c_str(), SQL_NTS);
    bool bCommitted = false;
    while (SQL_SUCCEEDED(nResult))
    {
        SQLSMALLINT nColumns = 0;
        nResult = SQLNumResultCols(hStmt, &nColumns);
        if (!SQL_SUCCEEDED(nResult))
            break;
        if (nColumns == 1)
        {
            SQLCHAR szName[64] = { 0 };
            nResult = SQLDescribeCol(hStmt, 1, szName, sizeof(szName), NULL, NULL, NULL, NULL, NULL);
            if (!SQL_SUCCEEDED(nResult))
                break;
            if (strcmp((const char*)szName, "OldSroExchangeCommitted") == 0)
            {
                nResult = SQLFetch(hStmt);
                if (!SQL_SUCCEEDED(nResult))
                    break;
                SQLINTEGER nCommitted = 0;
                SQLINTEGER nIndicator = 0;
                nResult = SQLGetData(hStmt, 1, SQL_C_SLONG, &nCommitted,
                                     sizeof(nCommitted), &nIndicator);
                if (!SQL_SUCCEEDED(nResult))
                    break;
                bCommitted = nIndicator != SQL_NULL_DATA && nCommitted == 1;
            }
        }
        nResult = SQLMoreResults(hStmt);
    }
    if (!SQL_SUCCEEDED(nResult) && nResult != SQL_NO_DATA)
        CDatabase::HandleSQLError(nResult, hStmt, strSql.c_str());
    SQLFreeHandle(SQL_HANDLE_STMT, hStmt);
    return nResult == SQL_NO_DATA && bCommitted;
}

void AQ_ItemXChanger::ReleaseId()
{
    COverlapJob::ReleaseId();
    m_Trade.Reset();
    m_nResult = 0;
    m_anRemainGold[0] = -1;
    m_anRemainGold[1] = -1;
}

BOOL AQ_ItemXChanger::Init(const STORAGE_UPDATE* pUpdate, const TRADE_INFO* pTrade)
{
    InitOwner();
    m_nResult = 0;
    pTrade->CopyTo(&m_Trade);
    if (pUpdate &&
        (m_Trade.nContext == TRADE_CONTEXT_PC_3 || m_Trade.nContext == TRADE_CONTEXT_PC_4))
        m_Update = *pUpdate;

    if ((unsigned int)m_Trade.nContext > TRADE_CONTEXT_PC_4)
    {
        LogPrintf(0x2000000, "unknown trading context usage: %d", m_Trade.nContext);
        return FALSE;
    }

    // TRADE_INFO::HasContent inlined.
    BOOL bGold = FALSE;
    size_t nItems = 0;
    for (int i = 0; i < 2; ++i)
    {
        if (m_Trade.aSide[i].nGold)
            bGold = TRUE;
        nItems += m_Trade.aSide[i].listItem.size();
    }
    if (!bGold && !nItems)
    {
        LogPrintf(0x2000000, "nothing to exchange");
        return FALSE;
    }

    for (int i = 0; i < 2; ++i)
    {
        const TRADE_SIDE& side = m_Trade.aSide[i];
        if (!side.dwCharID)
        {
            LogPrintf(0x2000000, "Char DBID of trading participant is 0");
            BSAssertFail();
            return FALSE;
        }
        CGObjChar* pChar = CGame::FindObjectByID(side.dwID);
        if (!pChar)
        {
            LogPrintf(0x2000000, "can't find trading participant object");
            BSAssertFail();
            return FALSE;
        }
        if (side.nGold)
        {
            if (GObj_Cast(pChar)->IsPC() != 1)
                BSAssertFail();
            if (GObj_Cast(pChar)->IsPC() == 1)
                m_anRemainGold[i] = ((CGObjPC*)pChar)->GetRecord()->RemainGold;
        }
        else
        {
            m_anRemainGold[i] = -1;
        }
    }

    for (int i = 0; i < 2; ++i)
    {
        const TRADE_SIDE& side = m_Trade.aSide[i];
        CGame::FindObjectByID(side.dwID);
        CGObjChar* pReceiver = FindReceiver(m_Trade, i);
        for (TRADE_SIDE::ItemList::const_iterator it = side.listItem.begin();
             it != side.listItem.end(); ++it)
        {
            trade_item* pEntry = *it;
            if (!pReceiver || !pEntry)
                return FALSE;
            bool bEquipSlot;
            if (m_Trade.nContext == TRADE_CONTEXT_PC_3)
                bEquipSlot = pEntry->m_bySlot < TRADE_FIRST_INVENTORY_SLOT;
            else if (m_Trade.nContext == TRADE_CONTEXT_PC_4)
                bEquipSlot = pEntry->m_byDestSlot < TRADE_FIRST_INVENTORY_SLOT;
            else
                bEquipSlot = pEntry->m_bySlot < TRADE_FIRST_INVENTORY_SLOT ||
                             pEntry->m_byDestSlot < TRADE_FIRST_INVENTORY_SLOT;
            if (bEquipSlot)
            {
                BSAssertFail();
                LogPrintf(0x2000000,
                          "[P2P exchange or Flemarket error] can't trade Equiped Item!! "
                          "[from: %d, to: %d]",
                          pEntry->m_bySlot, pEntry->m_byDestSlot);
                return FALSE;
            }

            CGItem* pItem = FindTradedItem(pReceiver, pEntry);
            if (!pItem)
            {
                BSAssertFail();
                LogPrintf(0x2000000,
                          "[P2P exchange or Flemarket error] given Item is NULL "
                          "[%s, from: %d, to: %d]",
                          GObj_Cast((CGObjPC*)pReceiver)->GetCharName(), pEntry->m_bySlot,
                          pEntry->m_byDestSlot);
                return FALSE;
            }
            if (GObj_Cast(pItem)->GetID64() == 0)
            {
                BSAssertFail();
                LogPrintf(0x2000000,
                          "[P2P trade or Flemarket error] given Item DBID is 0 "
                          "[char: %s, item: %s from: %d, to: %d]",
                          GObj_Cast((CGObjPC*)pReceiver)->GetCharName(),
                          GObj_Cast((CGObj*)pItem)->GetCodeName(), pEntry->m_bySlot, pEntry->m_byDestSlot);
                return FALSE;
            }
            if (m_Trade.nContext == TRADE_CONTEXT_EXCHANGE || m_Trade.nContext == TRADE_CONTEXT_FMARKET_BUY)
                pEntry->m_nExchangeItemData = pItem->GetRecord()->Data;
        }
    }

    if (m_Trade.nContext != TRADE_CONTEXT_EXCHANGE && m_Trade.nContext != TRADE_CONTEXT_PC_3 &&
        m_Trade.nContext != TRADE_CONTEXT_PC_4)
        return TRUE;

    for (int i = 0; i < 2; ++i)
    {
        const TRADE_SIDE& side = m_Trade.aSide[i];
        CGObjChar* pGiver = CGame::FindObjectByID(side.dwID);
        CGObjChar* pReceiver = FindReceiver(m_Trade, i);
        if (!pGiver || !pReceiver)
            return FALSE;
        for (TRADE_SIDE::ItemList::const_iterator it = side.listItem.begin();
             it != side.listItem.end(); ++it)
        {
            const trade_item* pEntry = *it;
            CGItem* pItem = FindTradedItem(pReceiver, pEntry);
            if (!pItem)
                return FALSE;
            if (GObj_Cast(pGiver)->IsPC() == 1 && GObj_Cast(pReceiver)->IsPC() == 1)
            {
                LogTradedItem(57, pGiver, pReceiver, pEntry, pItem);
                LogTradedItem(58, pReceiver, pGiver, pEntry, pItem);
            }
            else if (GObj_Cast(pGiver)->IsPC() == 1)
            {
                LogTradedItem(115, pGiver, pReceiver, pEntry, pItem);
            }
            else if (GObj_Cast(pReceiver)->IsPC() == 1)
            {
                LogTradedItem(116, pReceiver, pGiver, pEntry, pItem);
            }
        }
        // Exchange stores each player's net gain. Log both sides once from the payer.
        if (side.nGold < 0)
        {
            if (GObj_Cast(pGiver)->IsPC() != 1 || GObj_Cast(pReceiver)->IsPC() != 1)
                BSAssertFail();
            if (GObj_Cast(pGiver)->IsPC() == 1 && GObj_Cast(pReceiver)->IsPC() == 1)
            {
                GetSingleton_CLogBuilder()->LogItem(pGiver, pReceiver, 59, 0xFE, 0xFE, 0,
                                                    side.nGold, NULL, NULL, 0);
                GetSingleton_CLogBuilder()->LogItem(pReceiver, pGiver, 60, 0xFE, 0xFE, 0,
                                                    side.nGold, NULL, NULL, 0);
            }
        }
    }
    return TRUE;
}

bool AQ_ItemXChanger::Execute()
{
    if (m_Trade.nContext == TRADE_CONTEXT_EXCHANGE || m_Trade.nContext == TRADE_CONTEXT_FMARKET_BUY)
    {
        std::string strSql;
        if (g_pShardDB && BuildExchangeTransaction(m_Trade, m_anRemainGold, strSql)
            && ExecuteExchangeTransaction(g_pShardDB->GetSession(), strSql))
            return true;
        LogPrintf(0x2000000, "Exchange SQL completion could not be confirmed [TradeID: %u]",
                  m_Trade.dwContextID);
        return false;
    }

    char szSql[XCHANGE_SQL_SIZE];
    if (m_nResult)
        BSAssertFail();
    for (int i = 0; i < 2; ++i)
    {
        const TRADE_SIDE& side = m_Trade.aSide[i];
        const TRADE_SIDE& other = m_Trade.aSide[i == 0];
        CGObjChar* pReceiver = CGame::FindObjectByID(other.dwID);
        if (!pReceiver)
        {
            BSAssertFail();
            return false;
        }
        for (TRADE_SIDE::ItemList::const_iterator it = side.listItem.begin();
             it != side.listItem.end(); ++it)
        {
            const trade_item* pEntry = *it;
            // No NULL check: Init found every item.
            CGItem* pItem = FindTradedItem(pReceiver, pEntry);
            if (!pItem || !pItem->m_pRecord)
                return false;
            BYTE byOperation;
            if ((unsigned int)(m_Trade.nContext - TRADE_CONTEXT_PC_3) > 1)
                byOperation = 0x26;
            else
                byOperation = m_Update.m_byOperation;
            const CInstanceItem* pRecord = (CInstanceItem*)pItem->m_pRecord;
            if (StringCchPrintfA(szSql, XCHANGE_SQL_SIZE,
                                 "{?=CALL _STRG_MOVEITEM_NEW (%d, %d, %d, %d, %d, %d, %d, %d, "
                                 "%d)}",
                                 byOperation, 0, side.dwCharID, other.dwCharID, pEntry->m_bySlot,
                                 pEntry->m_byDestSlot, 0, pRecord->Data, 0))
            {
                BSAssertFail();
                return false;
            }
            InterlockedIncrement(&g_lQueryCount);
            if (!g_pShardDB)
                BSAssertFail();
            int nResult = CDatabase::ExecDirectWithReturnValue(g_pShardDB->GetSession(), 0, szSql,
                                                               3, &m_nResult);
            if (nResult & ~1)
            {
                LogPrintf(0x2000000, "DB Query Error(%d): %s", nResult, szSql);
                return false;
            }
            if (*(int*)&m_nResult <= 0)
            {
                LogPrintf(0x2000000, "item exchange stored procedure returns error [%s, ret: %d]",
                          szSql, *(int*)&m_nResult);
                return false;
            }
        }

        if (side.nGold)
        {
            if (m_anRemainGold[i] < 0)
            {
                BSAssertFail();
                LogPrintf(0x2000000,
                          "can't be assigned negative values for remaingold column "
                          "[CharDBID: %d, Gold: %I64d]",
                          side.dwCharID, m_anRemainGold[i]);
            }
            else
            {
                if (StringCchPrintfA(szSql, XCHANGE_SQL_SIZE,
                                     "UPDATE _Char SET RemainGold = %I64d WHERE CharID = %d",
                                     m_anRemainGold[i], side.dwCharID))
                {
                    BSAssertFail();
                    return false;
                }
                InterlockedIncrement(&g_lQueryCount);
                if (!g_pShardDB)
                    BSAssertFail();
                int nResult = CDatabase::ExecDirectWithReturnValue(g_pShardDB->GetSession(), 0,
                                                                   szSql, 0, NULL);
                if (nResult & ~1)
                {
                    LogPrintf(0x2000000, "DB Query Error(%d): %s", nResult, szSql);
                    return false;
                }
            }
        }
    }
    return true;
}

void AQ_ItemXChanger::OnPost()
{
    for (int i = 0; i < 2; ++i)
    {
        CGObjChar* pChar = CGame::FindObjectByID(m_Trade.aSide[i].dwID);
        if (pChar && GObj_Cast(pChar)->IsPC() == 1)
            pChar->SetAsyncQueryPending(1);
    }
}

void AQ_ItemXChanger::OnUnpost()
{
    for (int i = 0; i < 2; ++i)
    {
        CGObjChar* pChar = CGame::FindObjectByID(m_Trade.aSide[i].dwID);
        if (pChar && GObj_Cast(pChar)->IsPC() &&
            pChar->m_dwGameID == m_Trade.aSide[i].dwID)
            pChar->SetAsyncQueryPending(0);
    }
}

bool AQ_ItemXChanger::OnComplete()
{
    OnUnpost();
    switch (m_Trade.nContext)
    {
    case 0:
        if (!g_pTradeMgr)
            BSAssertFail();
        g_pTradeMgr->OnExchanged(m_Trade.dwContextID);
        return true;
    case 1:
        if (!g_pFMarketManager)
            BSAssertFail();
        g_pFMarketManager->OnSold(m_Trade.dwContextID);
        return true;
    case 2:
        if (!g_pFMarketManager)
            BSAssertFail();
        g_pFMarketManager->OnBought(m_Trade.dwContextID);
        return true;
    case 3:
    case 4:
        {
            CGObjChar* pChar = CGame::FindObjectByID(m_Trade.dwContextID);
            if (!pChar)
                return false;
            ((CGObjPC*)pChar)->OnAsyncQueryResult((DWORD)this, TRUE);
            return true;
        }
    default:
        BSAssertFail();
        return true;
    }
}

bool AQ_ItemXChanger::OnFail()
{
    OnUnpost();
    switch (m_Trade.nContext)
    {
    case 0:
        if (!g_pTradeMgr)
            BSAssertFail();
        g_pTradeMgr->CloseTradeSession(0, m_Trade.dwContextID, 0x1811);
        return true;
    case 1:
        if (!g_pFMarketManager)
            BSAssertFail();
        g_pFMarketManager->Close(m_Trade.dwContextID, 0x3C2F);
        return true;
    case 2:
        if (!g_pFMarketManager)
            BSAssertFail();
        g_pFMarketManager->Close(m_Trade.dwContextID, 0x3C48);
        return true;
    case 3:
    case 4:
        {
            CGObjChar* pChar = CGame::FindObjectByID(m_Trade.dwContextID);
            if (!pChar)
                return false;
            ((CGObjPC*)pChar)->OnAsyncQueryResult((DWORD)this, FALSE);
            return true;
        }
    default:
        BSAssertFail();
        return true;
    }
}

#include "SR_GameServer/AsyncQuery_OpenMarket.h"

#include "ServerCommon/ReferenceData.h"            // CReferenceData

#include "BSLib/Util/DateTimeUtil.h"
#include "ServerCommon/InstanceRecords.h"
#include "ServerCommon/RefDataObj.h"
#include "ServerCommon/ShardDB.h"
#include "ServerCommon/TableKeeper.h"
#include "SR_GameServer/AsyncQuery_CharDataLoader.h"
#include "SR_GameServer/InstanceItem.h"
#include "SR_GameServer/GameExtern.h"
#include "SR_GameServer/GameServerExtern.h"
#include "SR_GameServer/GameWorldExtern.h"
#include "SR_GameServer/Transaction.h"
#include "SR_GameServer/OpenMarketMgr.h"
#include "SR_GameServer/GObjChar.h"
#include "SR_GameServer/Game.h"
#include "SR_GameServer/GObjPC.h"

#include <strsafe.h>
#include <limits.h>
#include "ServerFramework/ServerDataExtern.h"

AQ_JOB_POOL(AQ_OpenMarket);

namespace
{

// The statement buffers of the fills and DoWork functions (0xC00 characters).
enum { OPEN_MARKET_SQL_SIZE = 0xC00 };


// The parameters of a DoWork statement (sub_44C350 / sub_44C710): nCount int outputs with
// nValue (the first is the return value of the procedure).
void OpenMarket_PushParams(DBParamList* pParams, int nCount, int nValue)
{
    DB_PARAM param;
    memset(&param, 0, sizeof(param));
    param.nType = DBPARAM_INTEGER;
    param.nIOType = SQL_PARAM_OUTPUT;
    param.nValue = nValue;
    for (int i = 0; i < nCount; ++i)
        pParams->push_back(param);
}

// One statement of a DoWork function on connection 0 with its two error logs: a database error
// and a negative return value (taken over into *pnResult when given). FALSE on either.
BOOL OpenMarket_Exec(const std::string& strQuery, DBParamList* pParams, const char* pszFunc,
                     int nQueryLine, int nProcLine, __int64* pnResult)
{
    if (!g_pShardDB)
        BSAssertFail();
    int nResult = CDatabase::ExecDirectWithParams(g_pShardDB->GetSession(), 0, strQuery.c_str(),
                                                  pParams);
    if (nResult & ~1)
    {
        LogPrintf(0x2000001, "##%s %d## DB Query Error(%d): %s", pszFunc, nQueryLine, nResult,
                  strQuery.c_str());
        return FALSE;
    }
    const DB_PARAM& ret = pParams->front();
    if (ret.nValue < 0)
    {
        if (pnResult)
            *pnResult = ret.llValue;
        LogPrintf(0x2000001, "##%s %d## Stored procedure Error(%d): %s", pszFunc, nProcLine,
                  ret.nValue, strQuery.c_str());
        return FALSE;
    }
    return TRUE;
}

// The second output parameter of a statement.
int OpenMarket_SecondParam(DBParamList* pParams)
{
    DBParamList::iterator it = pParams->begin();
    ++it;
    return it->nValue;
}

// The three tables of the item selects, fetched first (each asserted like GetTable).
struct OPEN_MARKET_ITEM_TABLES
{
    CDBTable*   pItem;      // 4 _ITEMS
    CDBTable*   pBinding;   // 0x33 _BindingOptionWithItem
    CDBTable*   pCOS;       // 7 _CharCOS
};

void OpenMarket_GetItemTables(OPEN_MARKET_ITEM_TABLES* pTables)
{
    if (!g_pShardDB)
        BSAssertFail();
    pTables->pItem = g_pShardDB->GetTable(4);
    if (!g_pShardDB)
        BSAssertFail();
    pTables->pBinding = g_pShardDB->GetTable(0x33);
    if (!g_pShardDB)
        BSAssertFail();
    pTables->pCOS = g_pShardDB->GetTable(7);
}

// The common body of sub_454490 / sub_4548E0 (two copies in the original): the item select
// (bExactlyOne: exactly one row, otherwise at least one), the binding option select, and for a
// summon item (TypeID 3-2-1, sub_44B370) with a COS ID the COS select, into the lists of the
// goods. On failure the lists that hold records are given back and FALSE is returned.
BOOL OpenMarket_SelectGoodsItems(openmarket_goods* pGoods, const OPEN_MARKET_ITEM_TABLES& tables,
                                 const char* pszItemSql, const char* pszBindSql,
                                 BOOL bExactlyOne, const char* pszFunc, const int anLine[3])
{
    char szCOSSql[OPEN_MARKET_SQL_SIZE];
    memset(szCOSSql, 0, sizeof(szCOSSql));
    std::string strQuery(pszItemSql);
    BOOL bFailed = FALSE;
    if (!tables.pItem->SelectCustom(strQuery, 0, &pGoods->m_listItem, 0))
    {
        LogPrintf(0x2000001, "##%s %d## SelectCustomCondition fail! [%s]", pszFunc, anLine[0],
                  strQuery.c_str());
        bFailed = TRUE;
    }
    else if (pGoods->m_listItem.size() == 0 || (bExactlyOne && pGoods->m_listItem.size() > 1))
    {
        bFailed = TRUE;
    }
    else
    {
        strQuery.clear();
        strQuery.assign(pszBindSql);
        if (!tables.pBinding->SelectCustom(strQuery, 0, &pGoods->m_listBindingOption, 0))
        {
            LogPrintf(0x2000001, "##%s %d## SelectCustomCondition fail! [%s]", pszFunc,
                      anLine[1], strQuery.c_str());
            bFailed = TRUE;
        }
        else
        {
            CInstanceItem* pItem = (CInstanceItem*)*pGoods->m_listItem.begin();
            const BYTE* pRefObj = (const BYTE*)((CReferenceData*)((GetSingleton_CGameReferenceData())))->FindRefObj(pItem->RefItemID);
            if (!pRefObj)
                bFailed = TRUE;
            else if (!RefTypeID_Is(*(const WORD*)(pRefObj + 0x80), 0, 3, 2, 1) || !pItem->Data)
                return TRUE;
            else if (StringCchPrintfA(szCOSSql, sizeof(szCOSSql),
                                      "SELECT * FROM _CharCOS WHERE ID = %d", pItem->Data) != S_OK)
                bFailed = TRUE;
            else
            {
                strQuery.clear();
                strQuery.assign(szCOSSql);
                if (tables.pCOS->SelectCustom(strQuery, 0, &pGoods->m_listCOS, 0))
                    return TRUE;
                LogPrintf(0x2000001, "##%s %d## SelectCustomCondition fail! [%s]", pszFunc,
                          anLine[2], strQuery.c_str());
                bFailed = TRUE;
            }
        }
    }
    if (pGoods->m_listItem.size())
        CDBObjectList_DetachAndClear(&pGoods->m_listItem, tables.pItem);
    if (pGoods->m_listBindingOption.size())
        CDBObjectList_DetachAndClear(&pGoods->m_listBindingOption, tables.pBinding);
    if (pGoods->m_listCOS.size())
        CDBObjectList_DetachAndClear(&pGoods->m_listCOS, tables.pCOS);
    return !bFailed;
}

} // namespace

// ---------------------------------------------------------------------------------------------
// Construction and slots

AQ_OpenMarket::AQ_OpenMarket()
{
    m_nType = AQ_TYPE_OPEN_MARKET;
    m_nKind = OPEN_MARKET_OP_NONE;
    m_dwRequesterObjectID = 0;
    m_nResult = 0;
    m_dwSearchArg = 0;
    m_bySelectArg = 0;
    m_dwCharID = 0;
    m_listGoods.clear();
    m_listRecord.clear();
}

AQ_OpenMarket::~AQ_OpenMarket()
{
    AQ_OpenMarket::ReleaseId();
}

void AQ_OpenMarket::ReleaseId()
{
    COverlapJob::ReleaseId();
    if (m_nKind == OPEN_MARKET_OP_INSERT || m_nKind == OPEN_MARKET_OP_RECEIPT ||
        m_nKind == OPEN_MARKET_OP_CANCLE_2 || m_nKind == OPEN_MARKET_OP_CANCLE_3)
    {
        for (GoodsList::iterator it = m_listGoods.begin(); it != m_listGoods.end(); ++it)
        {
            (*it)->Reset();
            OpenMarketGoods_Release(&*it);
        }
    }
    m_dwRequesterObjectID = 0;
    m_dwCharID = 0;
    m_nKind = -1;
    m_nResult = 0;
    m_listGoods.clear();
    m_listRecord.clear();
    m_listQuery.clear();
}

bool AQ_OpenMarket::Execute()
{
    switch (m_nKind)
    {
    case OPEN_MARKET_OP_INSERT:
    case OPEN_MARKET_OP_RECEIPT:
        return DoWorkGoodsTransaction();
    case OPEN_MARKET_OP_CANCLE_2:
    case OPEN_MARKET_OP_CANCLE_3:
        return DoWorkCancle();
    case OPEN_MARKET_OP_SEARCH:
        return DoWorkSearch();
    case OPEN_MARKET_OP_PURCHASE:
        return DoWorkPurchase();
    case OPEN_MARKET_OP_SELECT:
    case OPEN_MARKET_OP_SELECT_ITEMS:
        return DoWorkSelect();
    case OPEN_MARKET_OP_UPDATE:
        return DoWorkUpdate();
    default:
        BSAssertFail();
        return false;
    }
}

bool AQ_OpenMarket::OnComplete()
{
    OnUnpost();
    if (!g_pOpenMarketMgr)
        BSAssertFail();
    g_pOpenMarketMgr->OnQueryDone(this, TRUE);
    return true;
}

bool AQ_OpenMarket::OnFail()
{
    OnUnpost();
    if (!g_pOpenMarketMgr)
        BSAssertFail();
    g_pOpenMarketMgr->OnQueryDone(this, FALSE);
    return true;
}

void AQ_OpenMarket::OnPost()
{
    if (!m_dwCharID)
        return;
    CGObjPC* pPC = CGame::FindPCByCharID(m_dwCharID);
    if (pPC)
        ((CGObjChar*)pPC)->SetAsyncQueryPending(1);
}

void AQ_OpenMarket::OnUnpost()
{
    if (!m_dwCharID)
        return;
    CGObjPC* pPC = CGame::FindPCByCharID(m_dwCharID);
    // All 64 bits of slot 224 are compared with the zero-extended CharID.
    if (pPC && pPC->GetObjectID() == m_dwRequesterObjectID && GObj_Cast((CGObjChar*)pPC)->IsPC() &&
        pPC->GetCharID64() == (__int64)(unsigned __int64)m_dwCharID)
        ((CGObjChar*)pPC)->SetAsyncQueryPending(0);
}

// ---------------------------------------------------------------------------------------------
// Fills

BOOL AQ_OpenMarket::Init(GoodsList* pGoods, int nKind, DWORD dwCharID, DWORD dwArg)
{
    InitOwner();
    m_nKind = nKind;
    m_dwCharID = dwCharID;
    CGObjPC* pPC = CGame::FindPCByCharID(dwCharID);
    if (!pPC)
        return FALSE;
    m_dwRequesterObjectID = pPC->GetObjectID();
    switch (m_nKind)
    {
    case OPEN_MARKET_OP_INSERT:
        return FillInsert(pGoods);
    case OPEN_MARKET_OP_RECEIPT:
        return FillReceipt(pGoods);
    case OPEN_MARKET_OP_CANCLE_2:   // through the thunk sub_453A10
    case OPEN_MARKET_OP_CANCLE_3:
        return FillCancle(pGoods);
    case OPEN_MARKET_OP_SEARCH:
        return FillSearch(pGoods, dwArg);
    case OPEN_MARKET_OP_PURCHASE:
        return FillPurchase(pGoods);
    case OPEN_MARKET_OP_SELECT:
        return FillSelect(pPC);
    case OPEN_MARKET_OP_SELECT_ITEMS:
        return FillSelectItems(pGoods, (BYTE)dwArg);
    case OPEN_MARKET_OP_UPDATE:
        return FillUpdate(pGoods);
    default:
        BSAssertFail();
        return FALSE;
    }
}

BOOL AQ_OpenMarket::FillEach(GoodsList* pGoods, PFN_FORMAT pfnFormat, BOOL bAssert)
{
    char szQuery[OPEN_MARKET_SQL_SIZE];
    memset(szQuery, 0, sizeof(szQuery));
    for (GoodsList::iterator it = pGoods->begin(); it != pGoods->end(); ++it)
    {
        openmarket_goods* p = *it;
        if (!p || (this->*pfnFormat)(p, szQuery) != S_OK)
        {
            if (bAssert)
                BSAssertFail();
            return FALSE;
        }
        m_listGoods.push_back(p);
        m_listQuery.push_back(std::string(szQuery, strlen(szQuery)));
    }
    return TRUE;
}

BOOL AQ_OpenMarket::FillInsert(GoodsList* pGoods)
{
    if (pGoods->empty() || pGoods->size() > 255)
        return FALSE;
    char szQuery[OPEN_MARKET_SQL_SIZE];
    for (GoodsList::const_iterator it = pGoods->begin(); it != pGoods->end(); ++it)
    {
        openmarket_goods* pGoodsEntry = *it;
        if (pGoodsEntry->Deposit < 0 || m_nResult < -_I64_MAX + pGoodsEntry->Deposit ||
            FAILED(FormatInsert(pGoodsEntry, szQuery)))
            return FALSE;
        m_nResult -= pGoodsEntry->Deposit;
        m_listQuery.push_back(szQuery);
    }
    // The job owns the request records even when posting subsequently fails.
    m_listGoods.splice(m_listGoods.end(), *pGoods);
    return TRUE;
}

HRESULT AQ_OpenMarket::FormatInsert(openmarket_goods* p, char* pszQuery)
{
    return StringCchPrintfA(pszQuery, OPEN_MARKET_SQL_SIZE,
                            "IF NOT EXISTS (SELECT 1 FROM dbo._Inventory WITH (UPDLOCK,HOLDLOCK) "
                            "WHERE CharID=%d AND Slot=%d AND ItemID=%I64d) "
                            "RAISERROR('Open Market source item changed.',16,1); "
                            "SELECT @ListingID=MAX(PersnalID) FROM dbo._OpenMarket WITH (UPDLOCK,HOLDLOCK) WHERE JID=%d; "
                            "SET @ListingID=NULL; SET @Result=NULL; "
                            "EXEC @Result=dbo._OpenMarket_Insert %d,@ListingID OUTPUT,%d,%d,%d,%d,%d,%d,%I64d,%I64d,%d,"
                            "'%04d%02d%02d %02d:%02d:%02d','%04d%02d%02d %02d:%02d:%02d',%I64d,%I64d,%I64d,%d; "
                            "IF @Result IS NULL OR @Result<>0 OR @ListingID IS NULL OR @ListingID<0 "
                            "OR XACT_STATE()<>1 OR @@TRANCOUNT<>1 RAISERROR('Open Market listing failed.',16,1); "
                            "INSERT @Done(ListingID) VALUES(@ListingID); ",
                            m_dwCharID, p->m_bySlot, p->ItemID, p->JID, p->JID,
                            m_dwCharID, p->m_bySlot, p->Status, p->RefItemID,
                            p->TidGroupID, p->ItemClass, p->ItemID, p->Serial64, p->SellCnt,
                            p->RegDate.year, p->RegDate.month, p->RegDate.day, p->RegDate.hour,
                            p->RegDate.minute, p->RegDate.second, p->EndDate.year,
                            p->EndDate.month, p->EndDate.day, p->EndDate.hour, p->EndDate.minute,
                            p->EndDate.second, p->Price, p->Deposit, p->SellFee, p->UseCash);
}

BOOL AQ_OpenMarket::FillReceipt(GoodsList* pGoods)
{
    if (pGoods->empty() || pGoods->size() > 255)
        return FALSE;
    char szQuery[OPEN_MARKET_SQL_SIZE];
    for (GoodsList::const_iterator it = pGoods->begin(); it != pGoods->end(); ++it)
    {
        openmarket_goods* p = *it;
        if (!p || FAILED(FormatReceipt(p, szQuery)))
            return FALSE;
        openmarket_goods* pCopy = OpenMarketGoods_Alloc();
        if (!pCopy)
            return FALSE;
        pCopy->Reset();
        pCopy->JID = p->JID;
        pCopy->PersnalID = p->PersnalID;
        pCopy->RefItemID = p->RefItemID;
        pCopy->SellCnt = p->SellCnt;
        pCopy->Price = p->Price;
        pCopy->Deposit = p->Deposit;
        pCopy->SellFee = p->SellFee;
        pCopy->Serial64 = p->Serial64;
        pCopy->ItemID = p->ItemID;
        pCopy->m_bySlot = p->m_bySlot;
        pCopy->m_dwSellerCharID = p->m_dwSellerCharID;
        pCopy->RegDate = p->RegDate;
        pCopy->EndDate = p->EndDate;
        pCopy->UseCash = p->UseCash;
        pCopy->m_strItemText = p->m_strItemText;
        m_listGoods.push_back(pCopy);
        m_listQuery.push_back(szQuery);
        m_nResult += p->Price + p->Deposit - p->SellFee;
    }
    return TRUE;
}

HRESULT AQ_OpenMarket::FormatReceipt(openmarket_goods* p, char* pszQuery)
{
    return StringCchPrintfA(pszQuery, OPEN_MARKET_SQL_SIZE,
                            "UPDATE dbo._OpenMarket SET Status=255,ItemID=0,Price=0,Deposit=0 "
                            "WHERE JID=%d AND PersnalID=%d AND Status=1 AND (ItemID=0 OR ItemID=%I64d) "
                            "AND Serial64=%I64d AND Price=%I64d AND Deposit=%I64d AND SellFee=%I64d; "
                            "IF @@ROWCOUNT<>1 RAISERROR('Open Market receipt unavailable.',16,1); "
                            "INSERT @Done(ListingID) VALUES(%d); ",
                            p->JID, p->PersnalID, p->ItemID, p->Serial64, p->Price, p->Deposit,
                            p->SellFee, p->PersnalID);
}

BOOL AQ_OpenMarket::FillCancle(GoodsList* pGoods)
{
    if (pGoods->empty() || pGoods->size() > 255)
        return FALSE;
    char szQuery[OPEN_MARKET_SQL_SIZE];
    for (GoodsList::const_iterator it = pGoods->begin(); it != pGoods->end(); ++it)
    {
        openmarket_goods* p = *it;
        if (!p || FAILED(FormatCancle(p, szQuery)))
            return FALSE;
        openmarket_goods* pCopy = OpenMarketGoods_Alloc();
        if (!pCopy)
            return FALSE;
        pCopy->Reset();
        pCopy->PersnalID = p->PersnalID;
        pCopy->ItemID = p->ItemID;
        pCopy->m_bySlot = p->m_bySlot;
        m_listGoods.push_back(pCopy);
        m_listQuery.push_back(szQuery);
    }
    return TRUE;
}

HRESULT AQ_OpenMarket::FormatCancle(openmarket_goods* p, char* pszQuery)
{
    return StringCchPrintfA(pszQuery, OPEN_MARKET_SQL_SIZE,
                            "IF NOT EXISTS (SELECT 1 FROM dbo._OpenMarket WITH (UPDLOCK,HOLDLOCK) "
                            "WHERE JID=%d AND PersnalID=%d AND Status=%d AND ItemID=%I64d) "
                            "RAISERROR('Open Market withdrawal unavailable.',16,1); "
                            "IF NOT EXISTS (SELECT 1 FROM dbo._Inventory WITH (UPDLOCK,HOLDLOCK) "
                            "WHERE CharID=%d AND Slot=%d AND ItemID=0) "
                            "RAISERROR('Open Market destination changed.',16,1); "
                            "SET @Result=NULL; EXEC @Result=dbo._OpenMarket_Cancle %d,%d,%d,%d,%d,%I64d; "
                            "IF @Result IS NULL OR @Result<>0 OR XACT_STATE()<>1 OR @@TRANCOUNT<>1 "
                            "RAISERROR('Open Market withdrawal failed.',16,1); "
                            "INSERT @Done(ListingID) VALUES(%d); ",
                            p->JID, p->PersnalID, p->Status, p->ItemID, m_dwCharID, p->m_bySlot,
                            m_dwCharID, p->JID, p->m_bySlot, p->PersnalID, p->Status, p->ItemID, p->PersnalID);
}

BOOL AQ_OpenMarket::FillPurchase(GoodsList* pGoods)
{
    TIMESTAMP_STRUCT now;
    GM_GetLocalTimestamp(&now);
    return FillEach(pGoods, &AQ_OpenMarket::FormatPurchase, TRUE);
}

HRESULT AQ_OpenMarket::FormatPurchase(openmarket_goods* p, char* pszQuery)
{
    return StringCchPrintfA(pszQuery, OPEN_MARKET_SQL_SIZE,
                            "{?=CALL _OpenMarket_Purchase(%d,%d,?,%d,%d,%d,%I64d,%d,"
                            "'%d-%d-%d %d:%d:%d')}",
                            m_dwCharID, p->JID, p->m_bySlot, p->PersnalID, p->Status, p->ItemID,
                            p->SellCnt, p->EndDate.year, p->EndDate.month, p->EndDate.day,
                            p->EndDate.hour, p->EndDate.minute, p->EndDate.second);
}

BOOL AQ_OpenMarket::FillUpdate(GoodsList* pGoods)
{
    return FillEach(pGoods, &AQ_OpenMarket::FormatUpdate, TRUE);
}

HRESULT AQ_OpenMarket::FormatUpdate(openmarket_goods* p, char* pszQuery)
{
    return StringCchPrintfA(pszQuery, OPEN_MARKET_SQL_SIZE,
                            "{?=CALL _OpenMarket_Update(%d,%d,%d,%d,'%d-%d-%d %d:%d:%d')}",
                            m_dwCharID, p->JID, p->PersnalID, p->Status, p->EndDate.year,
                            p->EndDate.month, p->EndDate.day, p->EndDate.hour,
                            p->EndDate.minute, p->EndDate.second);
}

BOOL AQ_OpenMarket::FillSearch(GoodsList* pGoods, DWORD dwArg)
{
    char szQuery[OPEN_MARKET_SQL_SIZE];
    memset(szQuery, 0, sizeof(szQuery));
    HRESULT hr = E_FAIL;
    if (pGoods->size() <= 1)
    {
        TIMESTAMP_STRUCT now;
        GM_GetLocalTimestamp(&now);
        m_dwSearchArg = dwArg;
        openmarket_goods* p = *pGoods->begin();
        if (p->ItemClass)
            hr = StringCchPrintfA(szQuery, sizeof(szQuery),
                                  "SELECT TOP 500 * FROM [dbo].[_OpenMarket] \t\t\t   WHERE "
                                  "TidGroupID=%d AND ItemClass=%d AND Status=%d AND (0 > "
                                  "DATEDIFF(minute, enddate, '%d-%d-%d %d:%d:%d')) \t\t\t   "
                                  "ORDER BY RegDate DESC",
                                  p->TidGroupID, p->ItemClass, 0, now.year, now.month, now.day,
                                  now.hour, now.minute, now.second);
        else
            hr = StringCchPrintfA(szQuery, sizeof(szQuery),
                                  "SELECT TOP 500 * FROM [dbo].[_OpenMarket] \t\t\t   WHERE "
                                  "TidGroupID=%d AND Status=%d AND (0 > DATEDIFF(minute, "
                                  "enddate, '%d-%d-%d %d:%d:%d')) \t\t\t   ORDER BY RegDate DESC",
                                  p->TidGroupID, 0, now.year, now.month, now.day, now.hour,
                                  now.minute, now.second);
        if (hr == S_OK)
        {
            m_listQuery.push_back(std::string(szQuery));
            // A copy of the pointer: the entry of the caller's list keeps it.
            OpenMarketGoods_Release(&p);
            return TRUE;
        }
    }
    BSAssertFail();
    for (GoodsList::iterator it = pGoods->begin(); it != pGoods->end(); ++it)
    {
        if (*it)
            OpenMarketGoods_Release(&*it);
    }
    return FALSE;
}

BOOL AQ_OpenMarket::FillSelect(CGObjPC* pPC)
{
    char szClause[OPEN_MARKET_SQL_SIZE];
    memset(szClause, 0, sizeof(szClause));
    if (StringCchPrintfA(szClause, sizeof(szClause), "WHERE JID=%d AND Status<%d",
                         GObj_Cast(pPC)->GetJID(), 0xFF) != S_OK)
    {
        BSAssertFail();
        return FALSE;
    }
    m_listQuery.push_back(std::string(szClause, strlen(szClause)));
    return TRUE;
}

BOOL AQ_OpenMarket::FillSelectItems(GoodsList* pGoods, BYTE byArg)
{
    m_bySelectArg = byArg;
    if (pGoods->size() == 0 || pGoods->size() > 1)
        return FALSE;
    for (GoodsList::iterator it = pGoods->begin(); it != pGoods->end(); ++it)
        m_listGoods.push_back(*it);
    return TRUE;
}

// ---------------------------------------------------------------------------------------------
// DoWork

bool AQ_OpenMarket::DoWorkGoodsTransaction()
{
    if (!g_pShardDB || m_listQuery.empty() || m_listGoods.size() != m_listQuery.size())
        return false;

    std::string strSql("IF @@TRANCOUNT<>0 BEGIN "
                       "RAISERROR('Open Market connection already has a transaction.',16,1); RETURN; END; "
                       "BEGIN TRY BEGIN TRANSACTION; DECLARE @ListingID int,@Result int; "
                       "DECLARE @Done TABLE (Position int IDENTITY, ListingID int NOT NULL); ");
    for (StringList::const_iterator it = m_listQuery.begin(); it != m_listQuery.end(); ++it)
        strSql += *it;
    if (m_nResult)
    {
        char szGold[OPEN_MARKET_SQL_SIZE];
        if (FAILED(StringCchPrintfA(szGold, sizeof(szGold),
                   "UPDATE dbo._Char SET RemainGold=RemainGold+(%I64d) WHERE CharID=%u "
                   "AND RemainGold >= %I64d; "
                   "IF @@ROWCOUNT<>1 RAISERROR('Open Market gold update failed.',16,1); ",
                   m_nResult, m_dwCharID, m_nResult < 0 ? -m_nResult : 0)))
            return false;
        strSql += szGold;
    }
    strSql += "COMMIT TRANSACTION; END TRY BEGIN CATCH "
              "IF XACT_STATE()<>0 ROLLBACK TRANSACTION; "
              "DECLARE @MarketError nvarchar(2048); SET @MarketError=ERROR_MESSAGE(); "
              "RAISERROR(N'%s',16,1,@MarketError); RETURN; END CATCH; "
              "SELECT ListingID AS OldSroMarketCommitted FROM @Done ORDER BY Position;";

    SQLHSTMT hStmt = CDatabase::AllocStmt(g_pShardDB->GetSession(), 0);
    if (!hStmt)
        return false;
    SQLINTEGER anListingIDs[255];
    size_t nCount = 0;
    InterlockedIncrement(&g_lQueryCount);
    SQLRETURN nResult = SQLExecDirect(hStmt, (SQLCHAR*)strSql.c_str(), SQL_NTS);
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
            if (strcmp((const char*)szName, "OldSroMarketCommitted") == 0)
            {
                while (SQL_SUCCEEDED(nResult = SQLFetch(hStmt)))
                {
                    SQLINTEGER nIndicator = 0;
                    if (nCount == _countof(anListingIDs))
                    {
                        nResult = SQL_ERROR;
                        break;
                    }
                    nResult = SQLGetData(hStmt, 1, SQL_C_SLONG, &anListingIDs[nCount],
                                         sizeof(anListingIDs[nCount]), &nIndicator);
                    if (!SQL_SUCCEEDED(nResult) || nIndicator == SQL_NULL_DATA)
                    {
                        nResult = SQL_ERROR;
                        break;
                    }
                    ++nCount;
                }
                if (nResult != SQL_NO_DATA)
                    break;
            }
        }
        nResult = SQLMoreResults(hStmt);
    }
    if (!SQL_SUCCEEDED(nResult) && nResult != SQL_NO_DATA)
        CDatabase::HandleSQLError(nResult, hStmt, strSql.c_str());
    SQLFreeHandle(SQL_HANDLE_STMT, hStmt);
    if (nResult != SQL_NO_DATA || nCount != m_listGoods.size())
        return false;

    size_t nIndex = 0;
    for (GoodsList::iterator it = m_listGoods.begin(); it != m_listGoods.end(); ++it)
        (*it)->PersnalID = anListingIDs[nIndex++];
    return true;
}

bool AQ_OpenMarket::DoWorkCancle()
{
    if (!DoWorkGoodsTransaction())
        return false;
    for (GoodsList::iterator it = m_listGoods.begin(); it != m_listGoods.end(); ++it)
    {
        if (!SelectItemsWithInventory(*it))
        {
            BSAssertFail();
            return false;
        }
    }
    return true;
}

bool AQ_OpenMarket::DoWorkPurchase()
{
    CGObjPC* pPC = CGame::FindPCByCharID(m_dwCharID);
    if (!pPC)
        return false;
    if (m_listQuery.size() == 0)
    {
        BSAssertFail();
        return false;
    }
    __int64 nTotal = 0;
    GoodsList::iterator itGoods = m_listGoods.begin();
    for (StringList::iterator it = m_listQuery.begin(); it != m_listQuery.end(); ++it, ++itGoods)
    {
        InterlockedIncrement(&g_lQueryCount);
        DBParamList params;
        OpenMarket_PushParams(&params, 2, 0);
        if (!OpenMarket_Exec(*it, &params, "AQ_OpenMarket::DoWorkPurchase", 356, 365,
                             &m_nResult))
            return false;
        (*itGoods)->m_dwSellerCharID = OpenMarket_SecondParam(&params);
        if (!(*itGoods)->m_dwSellerCharID)
        {
            BSAssertFail();
            LogPrintf(0x2000001,
                      "##%s %d## Seller CharName is invalid!! [CharName:%s] [Selected ID:%d",
                      "AQ_OpenMarket::DoWorkPurchase", 377, (*itGoods)->CharName16.c_str(),
                      (*itGoods)->m_dwSellerCharID);
        }
        nTotal += (*itGoods)->Price;
        if (!SelectItemsWithInventory(*itGoods))
        {
            BSAssertFail();
            return false;
        }
    }
    pPC->ChangeGold(-nTotal, 44, 1, 0);
    pPC->ClearRecordDirty(3);
    if (!UpdateGold())
    {
        BSAssertFail();
        return false;
    }
    return true;
}

bool AQ_OpenMarket::DoWorkSearch()
{
    if (!CGame::FindPCByCharID(m_dwCharID))
        return false;
    InterlockedIncrement(&g_lQueryCount);
    if (!g_pShardDB)
        BSAssertFail();
    CDBTable* pTable = g_pShardDB->GetTable(0x38);
    if (!pTable)
    {
        BSAssertFail();
        LogPrintf(0x2000001, "LOADTARGET__OPEN_MARKET_SEARCH Get Table Failed (%d)", 500);
        return false;
    }
    for (StringList::iterator it = m_listQuery.begin(); it != m_listQuery.end(); ++it)
    {
        if (!pTable->SelectCustom(*it, 0, &m_listRecord, 0))
        {
            CDBObjectList_DetachAndClear(&m_listRecord, pTable);
            LogPrintf(0x2000001, "LOADTARGET__OPEN_MARKET_SEARCH Get DB_RECORDS Failed (%d)",
                      516);
            return false;
        }
    }
    return true;
}

bool AQ_OpenMarket::DoWorkSelect()
{
    if (m_nKind != OPEN_MARKET_OP_SELECT)
    {
        if (m_nKind != OPEN_MARKET_OP_SELECT_ITEMS)
        {
            BSAssertFail();
            return false;
        }
        InterlockedIncrement(&g_lQueryCount);
        for (GoodsList::iterator it = m_listGoods.begin(); it != m_listGoods.end(); ++it)
        {
            if (!*it || !SelectItemsWithOMarket(*it))
            {
                BSAssertFail();
                return false;
            }
        }
        return true;
    }
    if (!CGame::FindPCByCharID(m_dwCharID))
        return false;
    InterlockedIncrement(&g_lQueryCount);
    if (!g_pShardDB)
        BSAssertFail();
    CDBTable* pTable = g_pShardDB->GetTable(0x38);
    if (!pTable)
    {
        BSAssertFail();
        LogPrintf(0x2000001, "LOADTARGET__OPEN_MARKET_SELECT Get Table Failed (%d)", 431);
        return false;
    }
    for (StringList::iterator it = m_listQuery.begin(); it != m_listQuery.end(); ++it)
    {
        if (!pTable->SelectWhere(it->c_str(), 0, &m_listRecord, 0))
        {
            CDBObjectList_DetachAndClear(&m_listRecord, pTable);
            LogPrintf(0x2000001, "LOADTARGET__OPEN_MARKET_SELECT Get DB_RECORDS Failed (%d)",
                      447);
            return false;
        }
    }
    return true;
}

bool AQ_OpenMarket::DoWorkUpdate()
{
    if (!CGame::FindPCByCharID(m_dwCharID))
        return false;
    if (m_listQuery.size() == 0)
    {
        BSAssertFail();
        return true;
    }
    GoodsList::iterator itGoods = m_listGoods.begin();
    for (StringList::iterator it = m_listQuery.begin(); it != m_listQuery.end(); ++it, ++itGoods)
    {
        InterlockedIncrement(&g_lQueryCount);
        DBParamList params;
        OpenMarket_PushParams(&params, 1, -1);
        if (!OpenMarket_Exec(*it, &params, "AQ_OpenMarket::DoWorkUpdate", 635, 643, NULL))
            return false;
    }
    return true;
}

// ---------------------------------------------------------------------------------------------
// The item selects and the gold

BOOL AQ_OpenMarket::SelectItemsWithOMarket(openmarket_goods* pGoods)
{
    static const int s_anLine[3] = { 1003, 1037, 1077 };
    char szItemSql[OPEN_MARKET_SQL_SIZE];
    char szBindSql[OPEN_MARKET_SQL_SIZE];
    memset(szItemSql, 0, sizeof(szItemSql));
    memset(szBindSql, 0, sizeof(szBindSql));
    OPEN_MARKET_ITEM_TABLES tables;
    OpenMarket_GetItemTables(&tables);
    if (StringCchPrintfA(szItemSql, sizeof(szItemSql),
                         "SELECT IT.* FROM _OpenMarket OM JOIN _ITEMS IT ON OM.ItemID=IT.ID64 "
                         "\t\t\t\t\t\t\t\t\t\t\t\t\tWHERE OM.JID=%d AND OM.PersnalID=%d",
                         pGoods->JID, pGoods->PersnalID) != S_OK
        || StringCchPrintfA(szBindSql, sizeof(szBindSql),
                            "SELECT BIND.* FROM _OpenMarket OM JOIN _ITEMS IT ON "
                            "OM.ItemID=IT.ID64 \t\t\t\t\t\t\t\t\t\t\t\t\t\t  JOIN "
                            "_BindingOptionWithItem BIND ON IT.ID64=BIND.nItemDBID "
                            "\t\t\t\t\t\t\t\t\t\t\t\t\t\t  WHERE OM.JID=%d AND OM.PersnalID=%d",
                            pGoods->JID, pGoods->PersnalID) != S_OK)
        return FALSE;
    return OpenMarket_SelectGoodsItems(pGoods, tables, szItemSql, szBindSql, FALSE,
                                       "AQ_OpenMarket::_DoWork_Select__Items_With_OMarket",
                                       s_anLine);
}

BOOL AQ_OpenMarket::SelectItemsWithInventory(openmarket_goods* pGoods)
{
    static const int s_anLine[3] = { 1150, 1184, 1224 };
    char szItemSql[OPEN_MARKET_SQL_SIZE];
    char szBindSql[OPEN_MARKET_SQL_SIZE];
    memset(szItemSql, 0, sizeof(szItemSql));
    memset(szBindSql, 0, sizeof(szBindSql));
    OPEN_MARKET_ITEM_TABLES tables;
    OpenMarket_GetItemTables(&tables);
    if (StringCchPrintfA(szItemSql, sizeof(szItemSql),
                         "SELECT IT.* FROM _Inventory INV JOIN _ITEMS IT ON INV.ItemID=IT.ID64 "
                         "\t\t\t\t\t\t\t\t\t\t\t\t\tWHERE INV.CharID=%d AND INV.ItemID=%I64d",
                         m_dwCharID, pGoods->ItemID) != S_OK
        || StringCchPrintfA(szBindSql, sizeof(szBindSql),
                            "SELECT BIND.* FROM _Inventory INV JOIN _ITEMS IT ON "
                            "INV.ItemID=IT.ID64 \t\t\t\t\t\t\t\t\t\t\t\t\t\t  JOIN "
                            "_BindingOptionWithItem BIND ON IT.ID64=BIND.nItemDBID "
                            "\t\t\t\t\t\t\t\t\t\t\t\t\t\t  WHERE INV.CharID=%d AND "
                            "INV.ItemID=%I64d",
                            m_dwCharID, pGoods->ItemID) != S_OK)
        return FALSE;
    return OpenMarket_SelectGoodsItems(pGoods, tables, szItemSql, szBindSql, TRUE,
                                       "AQ_OpenMarket::_DoWork_Select__Items_With_Inventory",
                                       s_anLine);
}

BOOL AQ_OpenMarket::UpdateGold()
{
    CGObjPC* pPC = CGame::FindPCByCharID(m_dwCharID);
    if (!pPC)
        return FALSE;
    char szQuery[OPEN_MARKET_SQL_SIZE];
    memset(szQuery, 0, sizeof(szQuery));
    if (StringCchPrintfA(szQuery, sizeof(szQuery),
                         "UPDATE _Char SET RemainGold = %I64d WHERE CharID = %d",
                         pPC->GetRecord()->RemainGold, m_dwCharID) != S_OK)
    {
        BSAssertFail();
        return FALSE;
    }
    InterlockedIncrement(&g_lQueryCount);
    if (!g_pShardDB)
        BSAssertFail();
    int nResult = CDatabase::ExecDirectWithReturnValue(g_pShardDB->GetSession(), 0, szQuery, 0,
                                                       NULL);
    if (nResult & ~1)
    {
        LogPrintf(0x2000001, "##%s %d## DB Query Error(%d): %s",
                  "AQ_OpenMarket::_DoWork_Update_Gold", 1278, nResult, szQuery);
        return FALSE;
    }
    return TRUE;
}

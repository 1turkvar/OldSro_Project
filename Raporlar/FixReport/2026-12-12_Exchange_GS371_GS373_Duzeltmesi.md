# Exchange — kısmi aktarım ve oturum kapanışı

**Çözüm tarihi** 12 Aralık 2026

**Hatalar** `GS-371`, `GS-373`

**Bileşen** `SR_GameServer`

## Neden ve çözüm

- **`GS-371`** `DealIt`, altını ve eşyaları doğrulama sürerken değiştiriyordu. Bir eşya daha sonra bulunamazsa veya aktarımı reddedilirse önceki değişiklikler kalabiliyordu. İşleyici şimdi iki tarafın bakiyesini ve tüm eşya hareketlerini önceden doğruluyor. Depo işlemi reddedilirse başarıyla taşınan eşyalar ters sırayla kaynak yuvalarına dönüyor. Kaynak yuva bilgisi ve altın yalnızca bütün hareketler başarılı olduğunda kaydediliyor. Bu işlevi ortak kullanan Flea Market aynı denetimden geçer. [GameServer kaynağı](../SilkroadOnline/Server/SR_GameServer/TradeMgr.cpp) · [Flea Market çağrısı](../SilkroadOnline/Server/SR_GameServer/FleaMarket.cpp#L457).
- **`GS-373`** Taraf dışı kapatma isteği hata dönse de takas kaydını siliyordu. İşleyici artık üyeliği silmeden önce doğruluyor. Geçerli kapanışta ilgili iki oyuncunun takas durumu temizleniyor ve kayıt bildirimlerden önce haritadan çıkarılıyor. Bir oyuncu başka bir takas kaydına geçmişse yeni kaydı korunuyor. Veritabanı işini kuyruğa alma hatası da takas kaydının bağlantı kapatma sırasında tekrar kullanılmasını önleyen ortak kapanış yoluna yönlendirildi. [Kapanış sözleşmesi](../SilkroadOnline/Server/SR_GameServer/TradeMgr.h).

## Çözüm kodu

Yardımcı kod üstteki anonim ad alanına aittir. `TradeMgr.cpp` dosyasına `#include <limits.h>` eklendi.

```cpp
const int TRADE_MAX_ITEMS_PER_SIDE = 12;
const int TRADE_FIRST_BAG_SLOT = 13;

bool CanApplyTradeGold(__int64 nBalance, __int64 nDelta)
{
    return nBalance >= 0 && nDelta >= -nBalance && nDelta <= _I64_MAX - nBalance;
}

struct TRADE_ITEM_MOVE
{
    CGStorage* pSource;
    CGStorage* pDestination;
    CGItem* pItem;
    trade_item* pEntry;
    BYTE bySource;
};
```

```cpp
WORD CTradeMgr::Exchange(CGObjPC* pPC)
{
    TRADE_INFO* pTrade = NULL;
    CGObjPC* pOther = NULL;
    BOOL bBoth = FALSE;
    WORD wResult = SetSideStep(pPC, 3, 4, &pTrade, &pOther, &bBoth);
    if (wResult != 1)
        return wResult;
    if (!pTrade)
        return 0x181C;
    if (!bBoth)
        return 1;
    if (!pTrade->VerifyLoadedItemValidity())
        return 0x1841;
    if (((CGObjChar*)pPC)->m_pLifeState[6] != 2)
    {
        LogAbuser("CTradeMgr::Exchange", 538, pPC);
        return 0x1811;
    }
    if (((CGObjChar*)pOther)->m_pLifeState[6] != 2)
    {
        LogAbuser("CTradeMgr::Exchange", 544, pOther);
        return 0x1811;
    }
    if (!pTrade->HasContent())
        return 0x1823;

    // Each player needs the empty inventory slots for the items of the other side, and his
    // gold plus what he gains must not become negative.
    __int64 anGain[2];
    if (pTrade->aSide[0].nGold < 0 || pTrade->aSide[1].nGold < 0)
        return 0x1841;
    for (int i = 0; i < 2; ++i)
    {
        int nOther = i == 0;
        CGObjPC* pSidePC = (CGObjPC*)CGame::FindObjectByID(pTrade->aSide[i].dwID);
        if (!pSidePC || !pSidePC->GetInventory())
            return 0x1841;
        GObj_Cast(pSidePC)->BackupData(0x80, 0);
        unsigned int nEmpty = (unsigned int)((CGStorage*)pSidePC->GetInventory())->CountEmptySlot(13, -1);
        if (nEmpty < pTrade->aSide[nOther].listItem.size())
            return 0x1841;
        __int64 nGain = pTrade->aSide[nOther].nGold - pTrade->aSide[i].nGold;
        if (!CanApplyTradeGold(pSidePC->GetRecord()->RemainGold, nGain))
            return 0x1841;
        anGain[i] = nGain;
    }
    if (!pTrade->AssignReceiverSlots())
    {
        LogPrintf(0x2000000,
                  "Exchange(): exchange bay corrupted! trade session will be terminated!");
        return 0x1841;
    }

    pTrade->aSide[0].nGold = anGain[0];
    pTrade->aSide[1].nGold = anGain[1];
    if (!DealIt(pTrade))
    {
        LogAbuser("CTradeMgr::Exchange", 615, pPC);
        LogAbuser("CTradeMgr::Exchange", 616, pOther);
        return 0x1811;
    }

    pTrade->dwStep = 5;
    AQ_ItemXChanger* pJob = AQ_ItemXChanger::Alloc();
    if (pJob && pJob->Init(NULL, pTrade))
    {
        CTask* pTask = GetSingleton_CMainProcess()->m_apOverlapTask[1];
        if (pTask)
        {
            if (GetSingleton_CMainProcess()->PostJobToTask(pJob, pTask))
                return 1;
            // SendOverlapJob releases the job if the queue rejects it.
        }
        else
        {
            pJob->ReturnToPool();
        }
    }
    else
    {
        if (pJob)
            pJob->ReturnToPool();
        // BUG(GS-354): the failed initialisation is logged as a failed post as well.
        LogPrintf(0x2000000,
                  "Exchange(): Failed To Initialize AQ_ItemXChanger. This trading session will "
                  "be terminated abnormaly! [CharDBIDs: %d, %d]",
                  pTrade->aSide[0].dwCharID, pTrade->aSide[1].dwCharID);
    }
    LogPrintf(0x2000000,
              "Exchange(): failed to post AQ_ItemXChanger. both of participants will be logout! "
              "[CharDBIDs: %d, %d]",
              pTrade->aSide[0].dwCharID, pTrade->aSide[1].dwCharID);
    CloseTradeSession(0, pTrade->dwContextID, 0x1811);
    return 0x1811;
}
```

```cpp
BOOL CTradeMgr::DealIt(TRADE_INFO* pTrade)
{
    CGObjPC* apPC[2];
    CGStorage* apInventory[2];
    for (int i = 0; i < 2; ++i)
    {
        CGObjChar* pChar = CGame::FindObjectByID(pTrade->aSide[i].dwID);
        if (!pChar || !pChar->IsPC())
            return FALSE;
        apPC[i] = static_cast<CGObjPC*>(pChar);
        apInventory[i] = (CGStorage*)apPC[i]->GetInventory();
        if (!apInventory[i] || !apInventory[i]->GetOwner()
            || !CanApplyTradeGold(apPC[i]->GetRecord()->RemainGold, pTrade->aSide[i].nGold))
            return FALSE;
    }
    if (apPC[0] == apPC[1])
        return FALSE;

    // Build the complete move plan before changing either inventory or balance.
    TRADE_ITEM_MOVE aMove[2 * TRADE_MAX_ITEMS_PER_SIDE];
    int nMoves = 0;
    for (int i = 0; i < 2; ++i)
    {
        const TRADE_SIDE& side = pTrade->aSide[i];
        if (side.listItem.size() > TRADE_MAX_ITEMS_PER_SIDE)
            return FALSE;
        CGStorage* pSource = apInventory[i];
        CGStorage* pDestination = apInventory[1 - i];
        const int nFirstMove = nMoves;
        for (TRADE_SIDE::ItemList::const_iterator it = side.listItem.begin();
             it != side.listItem.end(); ++it)
        {
            trade_item* pEntry = *it;
            if (!pEntry || pEntry->m_byDestSlot < TRADE_FIRST_BAG_SLOT
                || pEntry->m_byDestSlot >= pDestination->m_nSize
                || pDestination->GetItem(pEntry->m_byDestSlot))
                return FALSE;
            CPCInventory* pGiverInventory = apPC[i]->GetInventory();
            CGItem* pItem = Storage_FindItemByDBID(pGiverInventory, pEntry->m_nDBID);
            if (!pItem)
                return FALSE;

            // A pet summon item (TypeID 3/2/1/1 or 3/2/1/2, not bionic) whose pet is out.
            WORD wBuffer;
            WORD wTypeID = *GObj_Cast(pItem)->GetTID(&wBuffer);
            if (!(wTypeID & 2) && (wTypeID & 0x1C) == 0x0C && (wTypeID & 0x60) == 0x40
                && (wTypeID & 0x780) == 0x80)
            {
                WORD wTypeID4 = (WORD)(wTypeID >> 11);
                if ((wTypeID4 == 2 || wTypeID4 == 1)
                    && apPC[i]->vf375((DWORD)pItem->GetRecord()->Data))
                {
                    LogFile_AppendTimestampedLine("InteractionAbuser.log",
                                   "%s, %s, %d, Donor CharID:%I64d, Acceptor CharID:%I64d",
                                   "CTradeMgr::DealIt", s_szSourceFile, 844,
                                   apPC[i]->GetCharID64(), apPC[1 - i]->GetCharID64());
                    return FALSE;
                }
            }

            BYTE bySlot = Storage_FindItemSlot(pGiverInventory, pItem);
            if (bySlot < TRADE_FIRST_BAG_SLOT || pSource->GetItem(bySlot) != pItem)
                return FALSE;
            for (int j = nFirstMove; j < nMoves; ++j)
            {
                if (aMove[j].bySource == bySlot
                    || aMove[j].pEntry->m_byDestSlot == pEntry->m_byDestSlot)
                    return FALSE;
            }
            TRADE_ITEM_MOVE& move = aMove[nMoves++];
            move.pSource = pSource;
            move.pDestination = pDestination;
            move.pItem = pItem;
            move.pEntry = pEntry;
            move.bySource = bySlot;
        }
    }

    int nMoved = 0;
    for (; nMoved < nMoves; ++nMoved)
    {
        const TRADE_ITEM_MOVE& move = aMove[nMoved];
        CGItem* pItem = move.pSource->PopItem(move.bySource);
        if (pItem == move.pItem && move.pDestination->PutItem(move.pEntry->m_byDestSlot, pItem))
            continue;

        if (pItem && !move.pSource->PutItem(move.bySource, pItem))
            BSAssertFail();
        while (nMoved > 0)
        {
            const TRADE_ITEM_MOVE& previous = aMove[--nMoved];
            CGItem* pPrevious = previous.pDestination->PopItem(previous.pEntry->m_byDestSlot);
            if (pPrevious != previous.pItem || !previous.pSource->PutItem(previous.bySource, pPrevious))
                BSAssertFail();
        }
        return FALSE;
    }

    for (int i = 0; i < nMoves; ++i)
        aMove[i].pEntry->m_bySlot = aMove[i].bySource;
    for (int i = 0; i < 2; ++i)
    {
        const __int64 nGold = pTrade->aSide[i].nGold;
        if (nGold)
        {
            apPC[i]->ChangeGold(nGold, 0x22, 1, 0);
            apPC[i]->ClearRecordDirty(3);
        }
    }
    return TRUE;
}
```

```cpp
WORD CTradeMgr::CloseTradeSession(DWORD dwObjectID, DWORD dwTradeID, WORD wError)
{
    TradeMap::iterator it = m_mapTrade.find(dwTradeID);
    if (it == m_mapTrade.end())
        return 0x181B;
    TRADE_INFO* pTrade = it->second;
    if (dwObjectID && pTrade->aSide[0].dwID != dwObjectID && pTrade->aSide[1].dwID != dwObjectID)
        return 0x1825;

    const bool bAbnormal = pTrade->dwStep == 5 || wError == 0x1811;
    CGObjPC* apPC[2] = { NULL, NULL };
    for (int i = 0; i < 2; ++i)
    {
        CGObjChar* pChar = CGame::FindObjectByID(pTrade->aSide[i].dwID);
        if (!pChar || !pChar->IsPC())
            continue;
        CGObjPC* pPC = static_cast<CGObjPC*>(pChar);
        if (pPC->m_dwTradeID != dwTradeID)
            continue;
        apPC[i] = pPC;
        pChar->m_pLifeState[6] = 0;
        pPC->SetTradeID(0);
    }
    m_mapTrade.erase(it);

    if (bAbnormal)
    {
        if (wError == 0x1811)
        {
            LogPrintf(0x2000000,
                      "Trading Session Closed Abnormally [reason: SERVER_INTERNAL_ERROR]");
        }
        else
        {
            LogPrintf(0x2000000,
                      "Trading Session Closed Abnormally [reason: %d][state: "
                      "TRADEP2P_STATE_WAIT_FOR_ASYNC_DBQUERY]",
                      (int)wError);
        }
        if (wError == 1)
            BSAssertFail();
        LogPrintf(0x1000000,
                  "CloseTradeSession() \xc8\xa3\xc3\xe2\x89\xe7\xb4\xc2\xb5\xa5 \xc0\xcc\xb9\xcc \xb5"
                  "\xc7\xb5\xc9\xb8\xb1 \xbc\xf6 \xbe\xf8\xb4\xc2 \xbb\xf3\xc5\xc2\xb6\xf3\xbc\xad \xb5"
                  "\xd1\xb4\xd9 \xb2\xf7\xb4\xc2\xb4\xd9");
    }

    for (int i = 0; i < 2; ++i)
    {
        CGObjPC* pPC = apPC[i];
        if (!pPC || CGame::FindObjectByID(pTrade->aSide[i].dwID) != pPC || pPC->m_dwTradeID)
            continue;
        if (bAbnormal)
        {
            pPC->Disconnect(4);
        }
        else
        {
            CMsg* pMsg;
            if (wError == 1)
            {
                pMsg = pPC->AllocClientMsg(0x3087);
            }
            else
            {
                pMsg = pPC->AllocClientMsg(0x3088);
                pMsg->WriteBytes(&wError, 2);
            }
            pPC->SendClientMsg(pMsg);
            LogTradeClosed(pPC, wError, i == 0);
        }
    }
    delete pTrade;
    return bAbnormal ? 0x182A : 1;
}
```

## Derleme ve test

`toolchain\env.cmd` ile VC++ 2005 SP1 ortamı yüklenip `toolchain\ninja\ninja.exe -f build\fast\build.ninja gameserver` çalıştırıldı. 41 adım tamamlandı. Derleme çıkış kodu `0`. Çıktı `build/fast/bin/SR_GameServer.exe`.

`DealIt` ve `CloseTradeSession` gövdeleri doğrudan kaynaktan alınarak taklit envanter ve oyuncularla **18 çevrimdışı C++ senaryosunda** çalıştırıldı. Çift yönlü aktarım, yalnız altın aktarımı, eksik ve yinelenen eşya, aktif pet, dolu veya sınır dışı yuva, bakiye sınırları, yarıda kalan hareketin geri alınması, taraf dışı kapatma, normal kapanış, yeniden giren bağlantı kapatma çağrısı ve başka takasa geçmiş oyuncunun durumu kontrol edildi. Tüm senaryolar geçti.

## SQL kalıcılık düzeltmesi — 12 Aralık 2026

P2P Exchange veritabanı işi iki tarafın eşya hareketlerini ve altın güncellemelerini aynı bağlantıda, tek işlem içinde çalıştırıyor. Eşya prosedürünün başarısız dönüşü, SQL hatası, beklenmeyen transaction durumu veya altın güncellemesinin tam bir satırı etkilememesi rollback yoluna giriyor. GameServer sonucu ancak `COMMIT` sonrasındaki onayı okuyup ODBC sonuçlarını hatasız tamamladığında başarılı sayıyor. Başka bir işin açık transaction’ı varsa Exchange başlamıyor ve o işlem korunuyor. [SQL Server TRY…CATCH kılavuzu](https://learn.microsoft.com/en-us/sql/t-sql/language-elements/try-catch-transact-sql) · [Transaction kılavuzu](https://learn.microsoft.com/en-us/sql/relational-databases/sql-server-transaction-locking-and-row-versioning-guide).

Eşya verisi kayıt işi hazırlanırken işin kendi `trade_item` kopyasına alınıyor. Exchange SQL işçisi bu değer için canlı oyuncu envanterini yeniden okumuyor. Flea Market ve diğer `AQ_ItemXChanger` bağlamları mevcut işleyişini sürdürüyor. Yerel shard kataloğunda `dbo._STRG_MOVEITEM_NEW` prosedürünün iç `BEGIN`/`COMMIT` ve hata durumlarında `ROLLBACK` kullandığı salt okunur doğrulandı.

### SQL çözüm kodu

Aşağıda eklenen başlık, işlem için ayrılan eşya alanı, SQL yardımcıları ve güncellenen iki işleyici yer alıyor.

```cpp
#include <string.h>
```

```cpp
    int         m_nExchangeItemData; // +0C snapshot set by AQ_ItemXChanger::Init for player trades
```

```cpp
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
```

```cpp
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
            if (m_Trade.nContext == TRADE_CONTEXT_EXCHANGE)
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
        for (TRADE_SIDE::ItemList::const_iterator it = side.listItem.begin();
             it != side.listItem.end(); ++it)
        {
            const trade_item* pEntry = *it;
            CGItem* pItem = FindTradedItem(pReceiver, pEntry);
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
        // BUG(GS-200): the gold of a side is logged only when it is negative, never for a
        // real gold transfer.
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
```

```cpp
bool AQ_ItemXChanger::Execute()
{
    if (m_Trade.nContext == TRADE_CONTEXT_EXCHANGE)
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
        CPCInventory* pInventory = ((CGObjPC*)pReceiver)->GetInventory();
        for (TRADE_SIDE::ItemList::const_iterator it = side.listItem.begin();
             it != side.listItem.end(); ++it)
        {
            const trade_item* pEntry = *it;
            // No NULL check: Init found every item.
            CGItem* pItem = Storage_FindItemByDBID(pInventory, pEntry->m_nDBID);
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
```

### SQL testi ve derleme

Kaynakta kullanılan SQL oluşturucu ve ODBC yürütücüsü, VC++ 2005 SP1 ile derlenen test programından yerel SQL Server’a bağlandı. Yalnızca `tempdb` oturumuna ait geçici altın ve eşya tabloları ile aynı iç transaction davranışını taklit eden geçici prosedür kullanıldı. **9 senaryo geçti.**

| Senaryo | Doğrulanan sonuç |
| --- | --- |
| İki yönlü eşya ve altın aktarımı | İki taraftaki eşya ve altın birlikte kaydedildi. |
| İkinci eşya prosedüründen hata dönüşü | Önceki eşya hareketi ve ilk altın güncellemesi geri alındı. |
| İkinci eşya prosedüründe SQL hatası | İki envanter ve iki bakiye önceki değerlerine döndü. |
| İç prosedürün transaction’ı geri alması | Dış işlem başarı onayı vermedi. Eşya ve altın eski değerlerine döndü. |
| Son altın güncellemesinin kısıta takılması | İki eşya hareketi ve ilk altın güncellemesi geri alındı. |
| Son altın güncellemesinde karakter satırının bulunmaması | Önceki kayıtlar birlikte geri alındı. |
| Bağlantıda daha önce açık işlem | Exchange reddedildi. Açık transaction ve içindeki önceki değişiklik korundu. |
| Yalnız altın / yalnız eşya | Her iki işlem türü ayrı ayrı başarılı oldu. |

`toolchain\env.cmd` sonrasında `toolchain\ninja\ninja.exe -f build\fast\build.ninja gameserver` ile 63 adım tamamlandı. Çıkış kodu `0`. İkili `build/fast/bin/SR_GameServer.exe` altında üretildi.

**Canlı test bekliyor.** Gerçek shard kayıtlarına yazılmadı ve ikili dağıtılmadı. Oyunda iki istemciyle normal takas ve hata sonrası yeniden giriş kontrol edilecek. SQL başlamadan önce işin kuyruğa alınamaması ayrı bir bellek durumu yoludur. Bağlantı commit onayı gelmeden kesilirse iş başarısı belirsiz kalabilir. Bu durumda otomatik yeniden deneme eklenmedi.

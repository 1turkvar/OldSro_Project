# Open Market GS-330–GS-333 düzeltmesi

**Çözüm tarihi** 12 Aralık 2026

**Durum** Kaynak düzeltildi, mantık ve yerel SQL Server testleri geçti. Güncel GameServer `BinOut`’a aktarıldı. Canlı test bekliyor.

| Kod | Kaynakta doğrulanan hata | Uygulanan düzeltme |
| --- | --- | --- |
| `GS-330` | Hata işleyicisi, istek sahibi kaybolduğunda boş oyuncu işaretçisi üzerinden işlem yapıyordu. | Mesaj ve varsa istek kayıtları temizleniyor. Oyuncu yoksa işleyici çıkıyor. Asenkron sonuç, isteği gönderen oturumun nesne kimliğiyle eşleştiriliyor. |
| `GS-331` | Eksik ilan kaydı arama ve geri çekme sırasında çökme yaratabiliyordu. Toplu seçim, sonraki kayıt doğrulanmadan önceki kaydı listeden ayırıyordu. | İlan araması boş kayıtları atlıyor. Geri çekme hedefleri topluca doğrulanıyor. İlanlar SQL commit sonrasına kadar oyuncu listesinde kalıyor. |
| `GS-332` | İlan listesi ve istek, aynı kaydı paylaşabiliyordu. Sonraki kayıt başarısız olursa daha önce kaldırılan eşya, kesilen ücret veya eklenen ilan kısmi kalabiliyordu. | İlanlar ve ücret önce hazırlanıyor. SQL’de kaynak yuvanın hâlâ aynı eşyayı taşıdığı doğrulanıyor. Tüm ilanlar, envanterden çıkarma ve ücret tek transaction’da işleniyor. |
| `GS-333` | Tahsilat, tüm ilanlar doğrulanmadan satış durumunu değiştiriyor ve SQL işi tamamlanmadan altını veriyordu. | Satılmış ilanlar ve tutarlar değişiklik yapmadan doğrulanıyor. Güncel SQL durumu ve değerleri eşleşen ilanlar kapatılıyor. Bakiye aynı transaction’da artırılıyor. |

## İşlem ve tekrar koşulları

- İlan verme `_OpenMarket_Insert`, tekli ve toplu geri çekme `_OpenMarket_Cancle` kullanıyor. Yerel shard’da yordamların giriş parametreleri ve dönüş değerleri salt okunur sorguyla kontrol edildi. Tahsilat, `_OpenMarket_Receipt` yordamındaki kapanış alanlarını tek koşullu `UPDATE` ile değiştiriyor. Böylece durum denetimi ile güncelleme aynı SQL ifadesinde yapılıyor.
- Bir kayıt başarısız olursa önceki kayıtlar ve varsa altın işlemi geri alınıyor. GameServer, commit sonrasında gelen `OldSroMarketCommitted` sonuç kümesinde beklediği sayıda ilan kimliği gördüğünde işlemi oyun durumuna uyguluyor. İlan verme için boşalmış kaynak yuva, geri çekme için kapanmış ilan ve tahsilat için ödenmiş ilan tekrarın ikinci kez sonuç üretmesini engelliyor.
- Toplu geri çekme, boş envanter yuvası bulunan ilanları seçme davranışını koruyor. Seçilen grubun tamamı birlikte kaydediliyor.
- Oyuncu oturumu kapanmışsa sonuç yeni oturuma uygulanmıyor. SQL hatasında mevcut bağlantı kapatma yolu kullanılıyor. Commit sonrası yanıt ya da eşya yüklemesi başarısız olursa yeniden girişte kalıcı SQL durumu esas alınıyor. Doğrulanmış bir commit sonucu olmadan otomatik yeniden yürütme yapılmıyor.
- İstemcinin ilan verme `0x7508`, geri çekme `0x7509` ve tahsilat `0x750B` alan sırası korundu. Geri çekmede istemcinin gönderdiği `0` toplu biçimi ile `1` ve ilan kimliği biçimi ayrı doğrulanıyor. [İlan ve geri çekme göndericisi](../SilkroadOnline/Client/client/Windows/CNIFOpenMarketRegistrationWnd.cpp) · [Tahsilat göndericisi](../SilkroadOnline/Client/client/Windows/CNIFOpenMarketBalanceWnd.cpp) · [İstemci yanıtları](../SilkroadOnline/Client/client/Network/CNetProcessThird.cpp)

## Doğrulama

| Test | Sonuç |
| --- | --- |
| GameServer derlemesi | VC++ 2005 SP1 x86 ile başarılı. `toolchain\env.cmd` yüklendikten sonra `toolchain\ninja\ninja.exe -f build\fast\build.ninja gameserver` çalıştırıldı. Çıktı `build\fast\bin\SR_GameServer.exe` altında. |
| 12 çevrimdışı C++ senaryosu | Boş istek sahibi ve ilan kaydı, hata temizliğinin tekrarı, geçersiz ikinci kayıt, yinelenen tahsilat kimliği, tutar taşması ve toplu geri çekmede hedef yuva seçimi geçti. Test, güncel işlev gövdelerini küçük nesne taklitleriyle VC++ 2005 SP1’de çalıştırdı. |
| 12 yerel SQL Server senaryosu | İkinci ilanda yordam hatası ve iç rollback, yetersiz ilan ücreti, eksik veya yinelenen tahsilat kaydı, altın yazma hatası, açık transaction’ın korunması, geri çekmede dolu hedef yuva ve eksik ikinci ilan geçti. |
| Tekrar ve yeniden deneme | Başarılı ilan verme, geri çekme ve tahsilat aynı iş girdileriyle tekrarlandı. İkinci ücret, altın ödemesi veya eşya aktarımı oluşmadı. Üç akışta da rollback’i tetikleyen koşul giderilince aynı iş girdileriyle yeniden deneme başarıyla tamamlandı. |

SQL senaryoları GameServer’ın gerçek C++ SQL üreticisini ve ODBC sonuç işleyicisini kullanır. Yerel SQL Server’da `tempdb` oturumuna özel tablolar ve yordam taklitleri kullanıldı. Shard verileri yalnızca yordam tanımlarını okumak için sorgulandı. Canlı doğrulamada gerçek istemciyle ilan verme, tekli ve toplu geri çekme, satış sonrası tahsilat ve bağlantı kesilmesinin ardından yeniden giriş bekliyor. Geri çekmede bağlı seçenekli eşya ve evcil hayvan eşyası da doğrulanmalı.

### Güncel GameServer ve BinOut aktarımı

12 Aralık 2026, 22:07:32 TRT tarihli x86 GameServer çıktısında Open Market düzeltmeleri doğrulandı. Ninja güncel hedef için bekleyen iş göstermedi. Link girdilerinde `AsyncQuery_OpenMarket.obj`, `OpenMarketAgent.obj` ve `OpenMarketMgr.obj` bulundu. EXE içinde `OldSroMarketCommitted` ile ilan verme, geri çekme, tahsilat ve eksik ilan kaydı denetimlerine ait dizeler bulundu.

`BinOut\Server_Bin\SR_GameServer.exe` kilit denetiminden geçti ve güncel EXE aktarıldı. Aktarım sonrasında iki dosyanın SHA-256 özeti eşleşti.

| Dosya | SHA-256 |
| --- | --- |
| `build\fast\bin\SR_GameServer.exe` | `EECF04C29FE72B36452B1820C059C02769F8CD607AD85FD8BCE86E150E4FBA55` |
| `BinOut\Server_Bin\SR_GameServer.exe` | `EECF04C29FE72B36452B1820C059C02769F8CD607AD85FD8BCE86E150E4FBA55` |

**Canlı test bekliyor.**

## Çözüm kodu

- [OpenMarketAgent.cpp](../SilkroadOnline/Server/SR_GameServer/OpenMarketAgent.cpp) ve [OpenMarketAgent.h](../SilkroadOnline/Server/SR_GameServer/OpenMarketAgent.h) ilan ve tahsilat doğrulaması ile geçici kayıt hazırlığı.
- [OpenMarketMgr.cpp](../SilkroadOnline/Server/SR_GameServer/OpenMarketMgr.cpp) istek biçimi, oturum denetimi ve commit sonrası eşya ile altının uygulanması.
- [AsyncQuery_OpenMarket.cpp](../SilkroadOnline/Server/SR_GameServer/AsyncQuery_OpenMarket.cpp) ve [AsyncQuery_OpenMarket.h](../SilkroadOnline/Server/SR_GameServer/AsyncQuery_OpenMarket.h) SQL transaction’ı, sonuç okuma ve asenkron kayıt sahipliği.

### GS-330 istek temizliği

```cpp
void COpenMarketMgr::OnRequestFailed(CMsg* pMsg, GoodsList* pGoods, WORD wError, WORD wOpcode,
                                     CGObjPC* pPC)
{
    pMsg->SkipRemaining();
    if (pGoods)
    {
        for (GoodsList::iterator it = pGoods->begin(); it != pGoods->end(); ++it)
            OpenMarketGoods_Release(&*it);
        pGoods->clear();
    }
    if (!pPC)
        return;
    if (wError == 2 || wError == 0x7018 || wError == 0x701D)
        pPC->Disconnect(4);
    else
        pPC->SendError(wOpcode, wError);
}
```

### GS-331 ve GS-333 kayıt doğrulaması

```cpp
openmarket_goods* COpenMarketAgent::FindGoods(int nPersnalID)
{
    for (GoodsList::iterator it = m_listGoods.begin(); it != m_listGoods.end(); ++it)
    {
        if (*it && (*it)->PersnalID == nPersnalID)
            return *it;
    }
    return NULL;
}

WORD COpenMarketAgent::PutoutItemOverTime(CGObjPC* pPC, GoodsList* pOut)
{
    // Leave ownership and destination slots unchanged until every selected entry is valid.
    std::vector<GoodsList::iterator> vecGoods;
    std::vector<BYTE> vecSlots;
    BYTE byFrom = 13;
    for (GoodsList::iterator it = m_listGoods.begin(); it != m_listGoods.end(); ++it)
    {
        openmarket_goods* pGoods = *it;
        if (!pGoods)
        {
            LogPrintf(0x2000001, "Open Market goods missing [CharID:%u]", pPC->GetCharID());
            return 2;
        }
        if (pGoods->Status != 2)
            continue;
        if (!IsValidDBValue(pGoods->ItemID))
        {
            DWORD dwJID = GObj_Cast(pPC)->GetJID();
            LogPrintf(0x2000001,
                      "##%s %d## Put out requested item db id is invalid value(%I64d) / "
                      "PersnalID(%d) / status(%d) / JID(%d)",
                      "COpenMarketAgent::PutoutItemOverTime", 486, pGoods->ItemID,
                      pGoods->PersnalID, pGoods->Status, dwJID);
            return 2;
        }
        if (!IsValidDBValue(pGoods->Serial64))
        {
            DWORD dwJID = GObj_Cast(pPC)->GetJID();
            LogPrintf(0x2000001,
                      "##%s %d## Put out requested item serial is invalid value(%I64d) / "
                      "PersnalID(%d) / status(%d) / JID(%d)",
                      "COpenMarketAgent::PutoutItemOverTime", 493, pGoods->Serial64,
                      pGoods->PersnalID, pGoods->Status, dwJID);
            return 2;
        }
        BYTE bySlot = ((CGStorage*)pPC->GetInventory())->FindFirstEmptySlot(byFrom);
        if (bySlot == 0xFF)
            break;
        vecGoods.push_back(it);
        vecSlots.push_back(bySlot);
        byFrom = bySlot + 1;
    }
    for (size_t i = 0; i < vecGoods.size(); ++i)
    {
        (*vecGoods[i])->m_bySlot = vecSlots[i];
        pOut->push_back(*vecGoods[i]);
    }
    return 1;
}

WORD COpenMarketAgent::ReceiptGoods(DWORD dwPersnalID, __int64* pnGold, GoodsList* pOut)
{
    openmarket_goods* pGoods = FindGoods((int)dwPersnalID);
    if (!pGoods || pGoods->Status == 0xFF ||
        std::find(pOut->begin(), pOut->end(), pGoods) != pOut->end())
        return 0x701E;
    if (pGoods->Status != 1 || pGoods->Price <= 0 || pGoods->Deposit < 0 ||
        pGoods->SellFee < 0 || pGoods->Deposit > _I64_MAX - pGoods->Price)
        return 2;
    const __int64 nGold = pGoods->Price + pGoods->Deposit - pGoods->SellFee;
    if (nGold < 0 || nGold > _I64_MAX - *pnGold)
        return 2;
    pOut->push_back(pGoods);
    *pnGold += nGold;
    return 1;
}
```

### GS-332 ilan hazırlığı

```cpp
BOOL COpenMarketAgent::PrepareGoods(CGObjPC* pPC, openmarket_goods* pGoods)
{
    LONG lExtra = 0;
    int nUseCash = 0;
    CTimedJob* pEntry = GObjServiceSet_FindByKind(pPC->vf374(), 11);
    if (pEntry)
    {
        lExtra = pEntry->GetRecord()->GetData2();
        nUseCash = pEntry->GetRecord()->GetJobID();
    }
    pGoods->UseCash = nUseCash;
    if (!g_pOpenMarketMgr)
        BSAssertFail();
    pGoods->SellFee = g_pOpenMarketMgr->CalcSellFee(pPC, pGoods->Price);
    CTimeSpan span(0, 0, 0, lExtra + OPEN_MARKET_SALE_SECONDS);
    CDateTime now = CDateTime::GetCurrent();
    // Both stamps are the inlined sub_47EC50.
    OpenMarket_ToTimestamp(&pGoods->RegDate, &now);
    now += span;
    OpenMarket_ToTimestamp(&pGoods->EndDate, &now);
    pGoods->SetStatus(0);
    return pGoods->SellFee >= 0;
}

BOOL COpenMarketAgent::PutonGoods(GoodsList* pGoods, CGObjPC* pPC)
{
    CGStorage* pInventory = (CGStorage*)pPC->GetInventory();
    for (GoodsList::iterator it = pGoods->begin(); it != pGoods->end(); ++it)
    {
        CGItem* pItem = pInventory->GetItem((*it)->m_bySlot);
        if (!pItem || !pItem->GetRecord())
            return FALSE;
        (*it)->JID = GObj_Cast(pPC)->GetJID();
        (*it)->m_dwSellerCharID = pPC->GetCharID();
        if (!PrepareGoods(pPC, *it))
            return FALSE;
        BOOL bEquipment = GObj_Cast(pItem)->IsEquip() == 1;
        (*it)->ItemID = GObj_Cast(pItem)->GetID64();
        (*it)->Serial64 = pItem->GetSerial();
        (*it)->ItemClass = (BYTE)pItem->GetDegree();
        if (bEquipment)
            pItem->GetText(8, &(*it)->m_strItemText);
    }
    return TRUE;
}
```

### İlan verme, geri çekme ve tahsilat SQL ifadeleri

```cpp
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
```

### Ortak transaction ve commit onayı

```cpp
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
```

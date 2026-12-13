# Gori Magic POP ödül kuponu takası

Bu düzeltme Gori’nin **Exchange Item Exchange Coupon to Item** menüsünü kapsar. Beklenen işlem kazanma ve teselli kuponlarının aynı envanter yuvalarında ödüllere dönüşmesidir. [İnceleme raporu](../BugReport/GameServer/2026-12-12_Gori_Magic_Pop_Kupon_Takasi_Analizi.md)

## Kod ve davranış

- GameServer kuponun ödül referansını, adedini ve parametre yapısını doğrular. Dönüşümü geçici kayıtta hazırlar ve kuyruğa bir kupon gönderir. Geçici kayıt işin mülkiyetindedir. SQL, aynı eşya kimliğini, eski referansı, karakteri ve yuvayı denetler. [Dönüşüm](../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L9712) · [SQL işi](../SilkroadOnline/Server/SR_GameServer/AsyncQuery_MutatedItem.cpp#L44)
- SQL tamamlanınca callback doğru kuponun hâlâ aynı yuvada olduğunu kontrol eder. Ardından ödülü yerleştirir, istemciye envanter güncellemesini gönderir ve sıradaki kupona geçer. SQL hatasında mevcut kupon korunur ve `0xB119` hata yanıtı gönderilir. Daha önce başarıyla tamamlanan kuponlar kullanıcının envanterinde kalır. [Callback](../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L1248)
- İstemci yalnızca referansı değişen kupon için ödül metnini üretir. Metadata eksikse metin atlanır. Tooltip kayıt kontrollerini yapar ve ek parametre çiftleri olan kuponları da gösterir. NPC menüsü istek başlatılamadığında açık kalır. Uygunluk denetimi etkin veya süresiz kupon arar. [Envanter bildirimi](../SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp#L4117) · [Tooltip](../SilkroadOnline/Client/client/Controls/CIFSlotWithHelp.cpp#L4770) · [NPC seçeneği](../SilkroadOnline/Client/client/Windows/CIF_NPCTalk.cpp#L2360)
- `GS-714` kapsamında kullanılmayan ağ mesajı kaldırıldı. `GS-715` yolunda iş başlatma başarısızsa hazırlanan kayıt serbest bırakılıyor ve kuyruk reddinde asenkron meşgul durumu temizleniyor. `GS-592` için log gerçekleşen ödülü yazıyor. `GS-611` için `WIN` ve `LOSE` katalog anahtarları tam eşleşiyor. [NPC çekilişi](../SilkroadOnline/Server/SR_GameServer/GObjNPCNPC.cpp#L417)

## Kaynaktan kod kesitleri

### GameServer kupon doğrulaması ve geçici kayıt

[GObjPC.cpp satır 9720](../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L9720)

```cpp
CGItem* pItem = m_Inventory.GetItem(nSlot);
if (!pItem || !pItem->IsTypeID_3_3_14_2() || pItem->GetRentState() != 1)
    continue;
WORD wTypeID;
GObj_Cast(pItem)->GetTID(&wTypeID);
const CInstanceItem* pCoupon = pItem->GetRecord();
if (pCoupon->MagParamNum < 2 || pCoupon->MagParamNum > 12 || pCoupon->MagParamNum % 2
    || pCoupon->MagParam[0] <= 0 || pCoupon->MagParam[0] > 0x7FFFFFFF
    || pCoupon->MagParam[1] <= 0 || pCoupon->MagParam[1] > 0xFFFF)
    return 5;
RefObjCommon* pRef = ReferenceData_FindRefObj((int)pCoupon->MagParam[0]);
if (!pRef || (pRef->TypeID & 0x1E) != 0x0C
    || InstanceItem_IsTypeID(pRef->TypeID, 3, 14, 2))
    return 5;
CDBTable* pTable = GetSingleton_CShardDB()->GetTable(4);
CInstanceItem* pRecord = (CInstanceItem*)pTable->CreateRecord();
pRecord->CopyColumns(pCoupon);
for (int nGroup = 1; nGroup <= 5; ++nGroup)
    pRecord->ClearDirty(nGroup);
const CDBTableInfo& info = CInstanceItem::s_TableInfo;
DBRecord_SetColumn(pRecord, info, pRecord->RefItemID, (int)(DWORD)pCoupon->MagParam[0], 0);
pRecord->m_pRefObj = pRef;
```

[GObjPC.cpp satır 9825](../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L9825)

```cpp
    const bool bEquipment = InstanceItem_IsTypeID(wRefTypeID, 1) != FALSE;
    if (bEquipment && !CRefDropData::InitItemOptions(pRecord, &mutation))
    {
        pTable->FreeRecord(pRecord);
        return 5;
    }
    const BYTE byFlags = bEquipment ? 0x37
        : InstanceItem_IsTypeID(wRefTypeID, 3) ? 0x2F : 0x27;
    AQ_MutatedItem* pJob = AQ_MutatedItem::Alloc();
    pJob->m_pGachaReward = pRecord;
    if (!pJob->Init(byFlags, GetJID(), (BYTE)nSlot, pRecord, 2, wTypeID,
                    pCoupon->RefItemID, GetCharID()))
    {
        pJob->ReturnToPool();
        return 5;
    }
    if (!GameDBJob_Post(pJob, 1))
    {
        SetAsyncQueryPending(0);
        return 5;
    }
    return 1;
}
return nFirstSlot == 13 ? 0x1809 : 1;
```

### SQL sahiplik kontrolü ve iş temizliği

`GS-714` için `Sub4ED910` içindeki kullanılmayan mesaj tahsisi kaldırıldı. [GObjPC.cpp satır 9825](../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L9825)

```diff
-        // BUG(GS-714): a message of the network engine is taken for every capsule and never
-        // used or released.
-        g_pBSNet->AllocMsg(FALSE);
```

[AsyncQuery_MutatedItem.cpp satır 56](../SilkroadOnline/Server/SR_GameServer/AsyncQuery_MutatedItem.cpp#L56)

```cpp
if (m_pGachaReward)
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
```

[AsyncQuery_MutatedItem.cpp satır 28](../SilkroadOnline/Server/SR_GameServer/AsyncQuery_MutatedItem.cpp#L28)

```cpp
void AQ_MutatedItem::ReleaseId()
{
    if (m_pGachaReward)
    {
        GetSingleton_CShardDB()->GetTable(4)->FreeRecord(m_pGachaReward);
        m_pGachaReward = NULL;
    }
    COverlapJob::ReleaseId();
```

[AsyncQuery_MutatedItem.cpp satır 126](../SilkroadOnline/Server/SR_GameServer/AsyncQuery_MutatedItem.cpp#L126)

```cpp
bool AQ_MutatedItem::OnFail()
{
    CGObjPC* pPC = CGame::FindPCByJID(m_dwJID);
    if (pPC && m_pGachaReward)
    {
        OnUnpost();
        pPC->SendError(0xB119, 5);
    }
    else if (pPC)
        pPC->OnAsyncQueryResult((DWORD)this, FALSE);
    return true;
}
```

[GObjPC.cpp satır 9691](../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L9691)

```cpp
AQ_MutatedItem* pJob = AQ_MutatedItem::Alloc();
if (!pJob->Init(byFlags, GetJID(), bySlot, pRecord, dw28, w50, dw54))
{
    pJob->ReturnToPool();
    return FALSE;
}
if (!GameDBJob_Post(pJob, 1))
{
    SetAsyncQueryPending(0);
    return FALSE;
}
```

### Başarı sonrası envanter güncellemesi

[GObjPC.cpp satır 1248](../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L1248)

```cpp
QUERY_RESULT OnItemMutated(CGObjPC* pPC, AQ_Base* pBase)
{
    AQ_MutatedItem* pJob = static_cast<AQ_MutatedItem*>(pBase);
    CGItem* pItem = pPC->m_Inventory.GetItem(pJob->m_bySlot);
    if (!pItem)
        return QUERY_FAILED;
    CInstanceItem* pRecord = pItem->GetRecord();
    if (pJob->m_pGachaReward)
    {
        if (pRecord->ID64 != pJob->m_pGachaReward->ID64 || !pItem->IsTypeID_3_3_14_2())
            return QUERY_FAILED;
        CInstanceItem* pReward = pJob->m_pGachaReward;
        GOBJ_POSITION pos;
        DWORD dwPlace = *(const DWORD*)pPC->GetWorldID(&pos);
        CGObjChar* pNew = CGObjFactory::CreateNPC(dwPlace, pReward, NULL, NULL, 1);
        if (!pNew)
            return QUERY_FAILED;
        pJob->m_pGachaReward = NULL;
        pPC->m_Inventory.RemoveItem(pJob->m_bySlot);
        pPC->m_Inventory.SetItem(pJob->m_bySlot, (CGItem*)(void*)pNew);
        pPC->SendItemChange(NULL, pJob->m_bySlot, pJob->m_byFlags, 0, 0);
        GetSingleton_CLogBuilder()->LogItem(pPC, NULL, 0x71, pJob->m_bySlot, 0xFF,
                                            (DWORD)pReward->Data, pReward->RefItemID, NULL, NULL, 0);
        pJob->OnUnpost();
        WORD wNext = pPC->Sub4ED910((int)pJob->m_bySlot + 1);
        if (wNext != 1)
            pPC->SendError(0xB119, wNext);
        return QUERY_RETURN;
    }
```

### İstemci ödül bildirimi ve kupon parametreleri

[MsgStreamBuffer.h satır 79](../SilkroadOnline/Client/client/FileSystem/MsgStreamBuffer.h#L79)

```cpp
void SkipRemaining() { ReadBytes(NULL, m_nWritten - m_nRead); }
```

[NetProcessInInterface.cpp satır 4131](../SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp#L4131)

```cpp
CSOItem* pOldItem = bInventory ? pInventory->GetItemAt(nInventorySlot)
                              : pEquipment->GetEquipSlotObject(bySlot);
if ( !pOldItem || !pOldItem->IsValid() || !pOldItem->GetRefObjData() )
{
    pMsg->SkipRemaining();
    return;
}

if ( byMask & ITEM_CHANGE_REF_ID )
{
    DWORD dwRefItemId = 0;
    *pMsg >> dwRefItemId;
    if ( !g_GlobalDataManager.FindItemDataOnDemand(dwRefItemId) )
    {
        pMsg->SkipRemaining();
        return;
    }
    const bool bGachaCoupon = bInventory &&
        STypeID(pOldItem->GetRefObjData()->wTypeBits).IsTypeId_3_3_14_2();
    if ( bGachaCoupon )
    {
        CSOItem::MagicParamMap* pParams = pOldItem->GetMagicParams();
        CSOItem::MagicParamMap::const_iterator prize = pParams->find(0);
        CSOItem::MagicParamMap::const_iterator count = pParams->find(1);
        CItemData* pPrize = prize == pParams->end() ? NULL
            : g_GlobalDataManager.FindItemDataOnDemand((DWORD)prize->second);
        if ( pPrize && pPrize->GetRecord() && (DWORD)prize->second == dwRefItemId
             && count != pParams->end() )
        {
            wchar_t szText[256];
            swprintf_s(szText, 256, g_TextStringManager.GetText(L"UIIT_MSG_GACHA_EXCHANGE")->c_str(),
                       g_TextStringManager.GetText(pPrize->GetRecord()->strNameStrID)->c_str(),
                       (DWORD)count->second);
            g_pCGInterface->ShowSystemMessageByType(0, szText);
        }
    }
```

[NetProcessInInterface.cpp satır 4169](../SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp#L4169)

```cpp
item = *pInventory->GetItemAt(nInventorySlot);
if ( bGachaCoupon )
    item.ClearMagicParams();
item.SetRefItemId(dwRefItemId);
pInventory->RefreshSlot(nInventorySlot, &item);
```

### İstemci tooltip ve NPC menüsü

[CIFSlotWithHelp.cpp satır 4770](../SilkroadOnline/Client/client/Controls/CIFSlotWithHelp.cpp#L4770)

```cpp
void CIFSlotWithHelp::AppendGachaRewardHelp(CIFHelperBubbleWindow* pBubble)
{
    if ( !m_pItem )
        return;
    CSOItem::MagicParamMap* pParams = m_pItem->GetMagicParams();
    CSOItem::MagicParamMap::const_iterator prize = pParams->find(0);
    CSOItem::MagicParamMap::const_iterator count = pParams->find(1);
    if ( prize == pParams->end() || count == pParams->end() )
        return;
    CItemData* pPrize = g_GlobalDataManager.FindItemDataOnDemand((DWORD)prize->second);
    if ( !pPrize || !pPrize->GetRecord() )
        return;
    const DWORD dwCount = (DWORD)count->second;
    wchar_t szLine[512];
    swprintf_s(szLine, 512, Text(L"UIIT_STT_GACHA_WIN_ITEM"), Text(pPrize->GetRecord()->strNameStrID), dwCount);
    pBubble->AddTextLine(LWString(szLine), 0, kColorWhite, 0, 1);
    pBubble->AddTextLine(LWString(kBlankLine), 0, kColorWhite, 0, 1);
}
```

[GachaInventory.cpp satır 19](../SilkroadOnline/Client/client/Gameplay/GachaInventory.cpp#L19)

```cpp
BOOL HasGachaCoinInInventory()
{
    CIFInventory* pInventory = g_pCGInterface->GetMainPopup()->GetInventory();
    const int nCount = pInventory->GetItemListSize();
    for ( int nSlot = 0; nSlot < nCount; ++nSlot )
    {
        CSOItem* pItem = pInventory->GetItemAt(nSlot);
        if ( !pItem || !pItem->IsValid() || !pItem->GetRefObjData() )
            continue;
        const STypeID type(pItem->GetRefObjData()->wTypeBits);
        if ( !type.Bionic() && type.GetTID1() == GACHA_COIN_TID1 && type.GetTID2() == GACHA_COIN_TID2
             && type.GetTID3() == GACHA_COIN_TID3 && type.GetTID4() == GACHA_COIN_TID4 )
        {
            SRentItemRecord* pRent = pItem->GetRentInfo();
            pRent->UpdateState();
            if ( pRent->dwState == SRentItemRecord::RENT_STATE_ACTIVE
                 || pRent->dwState == SRentItemRecord::RENT_STATE_UNLIMITED )
                return TRUE;
        }
    }
    return FALSE;
}
```

[CIF_NPCTalk.cpp satır 2360](../SilkroadOnline/Client/client/Windows/CIF_NPCTalk.cpp#L2360)

```cpp
case OPTION_GACHA_OPERATOR:
    if ( HasGachaCoinInInventory() )
    {
        // A gacha coin: the inventory opens and the operator takes it.
        g_pCGInterface->ShowInventoryPanel();
        if ( BeginNetRequest(OPCODE_GACHA_OPERATOR, FALSE) )
        {
            CMsgStreamBuffer msg(OPCODE_GACHA_OPERATOR);
            msg.BeginWrite();
            msg << dwNpcId;
            msg.BeginRead();
            SendNetMessage(&msg);
            GetNpcWindow()->CloseWindow();
        }
    }
```

### NPC hata dönüşü ve çekiliş kaydı

[GObjNPCNPC.cpp satır 454](../SilkroadOnline/Server/SR_GameServer/GObjNPCNPC.cpp#L454)

```cpp
GetSingleton_CLogBuilder()->LogItem(pPC, NULL, 0x70, bySlot, (BYTE)bWin,
                                    *(const WORD*)(pReward + 0x0E), *(const DWORD*)(pReward + 8), NULL, NULL,
                                    0);
```

[GObjNPCNPC.cpp satır 460](../SilkroadOnline/Server/SR_GameServer/GObjNPCNPC.cpp#L460)

```cpp
WORD CGObjNPCNPC::OnInteraction18Request(CGObjChar* pPC)
{
    if (!HasAvailableInteraction(18))
        return 0x1C0F;
    if (!pPC || !pPC->GetID64())
        return 5;
    return static_cast<CGObjPC*>(pPC)->Sub4ED910();
}
```

[GObjNPCNPC.cpp satır 1204](../SilkroadOnline/Server/SR_GameServer/GObjNPCNPC.cpp#L1204)

```cpp
BOOL RefGachaCode::IsLose() const
{
    return _stricmp(CodeName128.c_str(), "LOSE") == 0;
}

// sub_4CCA10: match the configured win reward key.
BOOL RefGachaCode::IsWin() const
{
    return _stricmp(CodeName128.c_str(), "WIN") == 0;
}
```

## Testler

| Kontrol | Sonuç |
| --- | --- |
| Geçici SQL tabloları | Kazanma ve teselli kuponu aynı eşya kimliğinde ödüle dönüştü. Yuva sahibinin değiştiği durumda güncelleme reddedildi. |
| Canlı test verisi | Onaylı `1TurkVar` karakterinde slot 35’e kazanma kuponu, slot 36’ya teselli kuponu eklendi. Ödüller yerel gacha tablosundaki 1 kılıç ve 50 HP iksiri. |
| Canlı takas | Güncel BinOut istemcisiyle oyun dünyasına 22:18:56’da girildi. Kullanıcının Gori’de takas yapmasının ardından SQL’de `ID64 10059` kazanma kuponu `4014` kılıcına, `ID64 10060` teselli kuponu `9` referanslı 50 HP iksirine dönüşmüştü. Her iki eşya kimliği ve karakter sahipliği korundu. Takas sonrası sorguda eşyalar 38 ve 39. yuvalardaydı. İlk ekleme 35 ve 36. yuvalara yapıldığı için canlı testte dönüşüm anındaki yuvalar ayrıca doğrulanamadı. SQL geçici tablo testi dönüşümün aynı kayda yazıldığını doğruladı. |
| Canlı süreç kontrolü | Takas sonrası istemci ve GameServer çalışıyordu. Windows uygulama günlüğünde iki süreç için yeni olay 1000 kaydı bulunmadı. |
| Client ve GameServer derleme ve BinOut | `build.cmd FAST=1 client gameserver` başarılı. İki EXE'nin BinOut kopyası derleme çıktısıyla SHA-256 düzeyinde eşleşti. Derleme çalışma ağacındaki diğer mevcut kod değişikliklerini de içeriyor. |

### İkinci canlı takas

1TurkVar karakterinde üç yeni teselli kuponu `ID64` ve `Serial64` değerleriyle takas öncesi ve sonrası eşleştirildi. Üç kaydın da ödül referansı beklenen değerle eşleşti ve kupon parametreleri temizlendi.

| Eşya kimliği | SQL’deki ödül | Adet |
| --- | --- | --- |
| `10060` | `ITEM_ETC_HP_SPOTION_01` | 50 |
| `10059` | `ITEM_MALL_REVERSE_RETURN_SCROLL` | 1 |
| `10061` | `ITEM_ETC_ALCHEMY_REINFORCE_RECIPE_SHIELD_B` | 1 |

Takas öncesi ve sonrası SQL örneklerinde envanter yuvaları farklıydı. Dönüşüm anındaki yuva hareketi bu örneklerle doğrulanamadı.

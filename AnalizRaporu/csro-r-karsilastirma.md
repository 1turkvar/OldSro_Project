# CSRO-R ile OldSro_Project kaynak karşılaştırması

13 Aralık 2026 · OldSro_Project çalışma ağacı `041c955` · CSRO-R istemci ve V1.240 sunucu arşivi

**Önce Rondo yetersizlik bildirimleri ve salt okunur ekonomi istatistikleri değerlendirilmeli.** Mevcut hesapların ve sorguların üzerine kurulabilirler. Üç modülde karşılığı en net yeni sosyal özellik mektup engeli. Yeni pet ve ticaret akışları için DB ve içerik çalışması gerekiyor.

| Bölüm | CSRO-R farkı | Bizdeki karşılık | Öncelik ve gerekçe |
|---|---|---|---|
| 1 | Rondo türüne özel yetersizlik mesajı | Miktar hesaplanıyor | Yüksek, dar kapsam |
| 2 | Mektup engel listesi | Mektup ve fısıltı ayrı işleniyor | Yüksek, kullanıcı kontrolü |
| 3 | Ek ekonomi raporları | AQ_Statistics mevcut | Yüksek, önce okuma |
| 4 | Altın dağıtım ayarlarını doğrulama | Toplam altın sorgusu var | Orta, ekonomiyi etkiler |
| 5 | Pet ekipmanı ve tutarlılık | Normal COS çantası var | Orta, eşya sahipliği |
| 6 | Pet evrimi ve seviye aktarımı | COS yaşam döngüsü var | Orta, kalıcı değişiklik |
| 7 | Web deposu, geçmiş ve yenileme | Oyun içi satın alma var | Orta, dış servis gerektirir |
| 8 | Tarif öğrenme ve silme | Dört malzemeli üretim var | Orta, içerik gerekiyor |
| 9 | Parti daveti engelleme | Fısıltı listesi ve parti yanıtları var | Yüksek, v274 ile ortak |
| 10 | Simya oranlarını geri alma, eşya kuralları | Güçlendirme ve bölme var | Orta, DB sözleşmesi gerekli |
| 11 | Hesap mesleği ve yatırım | TriJob var | İsteğe bağlı, klasik tasarımı değiştirir |
| 12 | AgentServer bağımlılığı ve toplu iletim | İletim ve sayaçlar mevcut | İşlev eşitliği ve bağımlılık kontrolü |

**Okuma kılavuzu.** Kod blokları bağlı dosyaların numaralı satırlarından alınmış kesitlerdir. CSRO-R tarafı Ghidra sözde kodu, yerel taraf C++ kaynağıdır. Adresler yalnız ilgili ikiliye aittir. Öneriler ve testler uygulanmadı. Metin bulgusu tek başına canlı özellik kanıtı sayılmadı.

## 1. Rondo yetersizliğini doğru nedenle bildirme

CSRO-R istemcisi aynı işlev içinde iki farklı yetersizlik metni seçiyor.


[SRO_Client/functions/0x7b8e50.c:98–102](../../decompile_sro_client/csro-r/SRO_Client/functions/0x7b8e50.c#L98)

```c
  iVar5 = *(int *)(in_ECX + 0x370);
  local_4 = 0;
  if (iVar5 == 0) {
    iVar5 = FUN_0096d180(L"UIIT_MSG_ENCHANTERR_RONDO1_INSUFFICIENCY");
    if (*(uint *)(iVar5 + 0x18) < 8) {
```


[SRO_Client/functions/0x7b8e50.c:119–122](../../decompile_sro_client/csro-r/SRO_Client/functions/0x7b8e50.c#L119)

```c
  else {
    if (iVar5 == 1) {
      iVar5 = FUN_0096d180(L"UIIT_MSG_ENCHANTERR_RONDO2_INSUFFICIENCY");
      if (*(uint *)(iVar5 + 0x18) < 8) {
```


Bizde `CIFAlchemyProcess::UpdateProcessableCount` malzeme miktarını sınırlar. Ekipman için fiyat üzerinden gereken adedi hesaplar. `SendProcessRequest` boş girişleri ayrıca kontrol eder.


[Client/client/Windows/CIFAlchemyProcess.cpp:199–202](../SilkroadOnline/Client/client/Windows/CIFAlchemyProcess.cpp#L199)

```cpp
            if ( m_dwRemaining < dwPieces * entry.dwPerOp )
                dwPieces = m_dwRemaining / entry.dwPerOp;
            entry.dwUsed = dwPieces;
            m_dwRemaining -= entry.dwPerOp * entry.dwUsed;
```


[Client/client/Windows/CIFAlchemyProcess.cpp:210–217](../SilkroadOnline/Client/client/Windows/CIFAlchemyProcess.cpp#L210)

```cpp
        // One piece when the Rondo 02 stack pays (price / 20000 + 1).
        CSOItem* pPiece = ShownInventoryItem(m_ppSlots[1]);
        if ( pPiece )
        {
            const int nCost = (int)(pPiece->GetRefObjData()->qwPrice / 20000 + 1);
            if ( nCost <= (int)pRondo->GetOverlapCount() )
                m_dwMaxCount = 1;
        }
```


[Client/client/Windows/CIFAlchemyProcess.cpp:353–357](../SilkroadOnline/Client/client/Windows/CIFAlchemyProcess.cpp#L353)

```cpp
    if ( nSlot == SLOT_COUNT )
    {
        ShowText(L"UIIT_MSG_ENCHANTERR_HAVE_NO_DISSOLVABLE_ITEM");
        return;
    }
```


**Öneri.** Boş hedef, yanlış Rondo ve Rondo yetersizliği ayrı sonuçlar olmalı. Hedef varken hesap sıfırsa ilgili yetersizlik metnini göster. `m_bRequestPending` atamasından önce dön. Kısmen karşılanabilen toplu işlemi sıfırla karıştırma. Metinleri Media'da doğrula. Testte hedef yok, masrafın bir eksiği, tam masraf ve iki hedefe yetmeyen yığın denenmeli. Mevcut hesap korunursa sunucuda yeni komut gerekmez.

## 2. Kalıcı mektup engeli

CSRO-R istemcisinde engel yardımı ve ayrı hata yanıtı var. GS `AQ_MemoBlock::Init` içinde ekleme ve silme için ayrı sorgular hazırlıyor. Shard kaydı sahip kimliği ile hedef adını içeriyor.


[SRO_Client/functions/0x647c80.c:60](../../decompile_sro_client/csro-r/SRO_Client/functions/0x647c80.c#L60)

```c
              pwVar3 = L"UIIT_STT_LETTER_BLOCK_HELP";
```


[SRO_Client/functions/0x93ec20.c:115–117](../../decompile_sro_client/csro-r/SRO_Client/functions/0x93ec20.c#L115)

```c
    case 0xa009:
      pwVar5 = L"UIIT_STT_LETTER_BLOCK_ERROR";
      break;
```


[SR_GameServer/functions/0x406250.c:66–68](../../decompile_server_files/csro-r/SR_GameServer/functions/0x406250.c#L66)

```c
    iVar4 = FUN_004074a0("{?=CALL _InsertMemoBlock(%d,\'%s\',%d)}",*(undefined4 *)(unaff_ESI + 0x2c)
                         ,iVar4,0x32);
    if (iVar4 != 0) {
```


[SR_GameServer/functions/0x406250.c:80–81](../../decompile_server_files/csro-r/SR_GameServer/functions/0x406250.c#L80)

```c
    iVar4 = FUN_004074a0("{?=CALL _DeleteMemoBlock(%d,\'%s\')}",*(undefined4 *)(unaff_ESI + 0x2c),
                         iVar4);
```


[SR_ShardManager/functions/0x6e0e10.c:50](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x6e0e10.c#L50)

```c
  FUN_004034f0("_MemoBlock",10);
```


[SR_ShardManager/functions/0x6e0e10.c:67](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x6e0e10.c#L67)

```c
  FUN_004034f0("OwnerID",7);
```


[SR_ShardManager/functions/0x6e0e10.c:95](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x6e0e10.c#L95)

```c
      FUN_004034f0("TargetCharName",0xe);
```


GS `0x406190.c:24–44` sorgu oluşturma ve kuyruğa ekleme hatalarını, `0x406420.c:58–59` DB hatasını, `0x4065b0.c:77–78,106–107` başarısız ekleme ve silmeyi ayırıyor. Prosedürlerin transaction davranışı bilinmiyor.

**Yerel yol.** `CNIFLetter.cpp:562` → `CInterfaceNetSender::SendLetter` (0x7309, alıcı ve metin) → `GObjPC_MsgHandler.cpp:2608,6064–6086` → `CMessengerMgr::RequestSendMemo` → Shard `Messenger.cpp:750–767` → `_Memo_Add`. Yanıt `CNetProcessIn.cpp:225` içinde 0xB309 üzerinden `NetProcessInInterface.cpp:1252` işleyicisine gidiyor.


[Client/client/Core/InterfaceNetSender.cpp:1830–1836](../SilkroadOnline/Client/client/Core/InterfaceNetSender.cpp#L1830)

```cpp
    const LString strNameNarrow = WideToLString(strName);
    if ( !BeginNetRequest(OPCODE_LETTER_SEND, FALSE) )
        return;
    CMsgStreamBuffer msg(OPCODE_LETTER_SEND);
    msg.BeginWrite();
    msg << strNameNarrow << WideToLString(strText);
    Send(msg);
```


[Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp:6071–6073](../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp#L6071)

```cpp
    std::string strName1;
    std::string strName2;
    *pMsg >> strName1 >> strName2;
```


[Server/SR_GameServer/MessengerMgr.cpp:790–800](../SilkroadOnline/Server/SR_GameServer/MessengerMgr.cpp#L790)

```cpp
WORD CMessengerMgr::RequestSendMemo(CGObjPC* pPC, const std::string* pTo,
                                    const std::string* pText)
{
    if (!pPC)
        return 2;
    if (!pTo->size())
        return 3;
    if (!pText->size() || pText->size() > MESSENGER_MAX_TEXT)
        return MESSENGER_ERROR_TEXT_LENGTH;
    return SendJob(pPC, 3, pTo->c_str(), pText->c_str()) ? 1 : 2;
}
```


[Server/SR_ShardManager/Messenger.cpp:359–363](../SilkroadOnline/Server/SR_ShardManager/Messenger.cpp#L359)

```cpp
WORD CMessenger::SendMemo(__int64* pllMemoID, const char* pszText, const char* pszTo)
{
    char szSql[0xC00];
    HRESULT hr = StringCchPrintfA(szSql, 0xC00, "{?=CALL _Memo_Add (?, ?, ?, ?)}");
    if (hr)
```


**Öneri.** Kalıcı kararı alıcı çevrimdışıyken de mektup yazımında uygula. Tekil gönderimle birlikte `Messenger.cpp:836` grup yolunu kontrol et. Değişikliği DB onayından sonra aynı karakter ve oturuma yansıt. `0xa009` CSRO-R istemcisinin hata dalıdır. Yerel paket kodu olarak atanamaz. Yeni işlem düzeni için istemcide engelleme düğmesinin göndericisi ve GS mesaj kaydı izlenmeli.

**Test.** A, B’yi engellesin. B’den doğrudan ve grup mektubu, çevrimdışı gönderim, tekrar engelleme, engeli kaldırma ve DB hata dönüşü denenmeli. C’nin mesajları ve fısıltı tercihleri değişmemeli.

## 3. ShardManager ekonomi raporları

CSRO-R aynı sorgu seçicisinde yüksek artılı eşyalar, mağaza stokları, pet sayısı, sunucular arası Gacha ve altın raporlarını ayırmış.


[SR_ShardManager/functions/0x48dfb0.c:221–222](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x48dfb0.c#L221)

```c
    pcVar8 = "exec _Query_Statistics_ItemsAboveOpt8 \'%s\'";
    break;
```


[SR_ShardManager/functions/0x48dfb0.c:233](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x48dfb0.c#L233)

```c
    pcVar8 = "exec _Query_Statistics_ItemsCountInMall \'%s\'";
```


[SR_ShardManager/functions/0x48dfb0.c:281](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x48dfb0.c#L281)

```c
    pcVar8 = "exec _Query_Statistics_PetCount \'%s\'";
```


[SR_ShardManager/functions/0x48dfb0.c:313](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x48dfb0.c#L313)

```c
    iVar5 = FUN_0040a8e0("exec _QueryServerGoldStatistics \'%s\', \'%s\'",ppppuVar7,ppppuVar6);
```


[SR_ShardManager/functions/0x48dfb0.c:356](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x48dfb0.c#L356)

```c
    pcVar8 = "exec _Query_Statistics_Gacha_AllShard \'%s\'";
```


[SR_ShardManager/functions/0x48dfb0.c:407](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x48dfb0.c#L407)

```c
    iVar5 = FUN_0040a8e0("exec _QueryStatistics_ResultChargeGold \'%s\', \'%s\'",ppppuVar7,ppppuVar6
```


Bizde `AQ_Statistics::ReadRequest` genel altın, seviye, kiralık eşya ve açık pazar gibi sorgular içeriyor. Örneğin CSRO-R `0x48dfb0.c:211–222` içindeki 0x10 seçimi yerel switch'te yok.


[Server/SR_ShardManager/AQStatementJobs.cpp:48–50](../SilkroadOnline/Server/SR_ShardManager/AQStatementJobs.cpp#L48)

```cpp
    case 1:
        hr = StringCchPrintfA(szQuery, 0xC00, "exec _QueryStatics_GoldAmount");
        break;
```


[Server/SR_ShardManager/AQStatementJobs.cpp:123–133](../SilkroadOnline/Server/SR_ShardManager/AQStatementJobs.cpp#L123)

```cpp
        break;
    case 39:
        *pMsg >> strFirst;
        *pMsg >> strSecond;
        hr = StringCchPrintfA(szQuery, 0xC00, "exec _OPEN_MARKET_STATISTIC '%s', '%s'",
                              strFirst.c_str(), strSecond.c_str());
        break;
    default:
        pMsg->SkipRemaining();
        m_byResult = 10;
        return false;
```


**Öneri.** Önce yüksek artılı eşya ve pet sayısını raporla. İstek seçimi, `BuildDescription`, sonuç sütunları ve yönetim ekranı birlikte tanımlanmalı. Prosedür adından +8 dahil mi, hariç mi anlaşılamaz. +7, +8, +9 kayıtları ve boş tarih aralığıyla doğrudan sayım karşılaştırılmalı. Sorgular yük altındayken oyun işlerini geciktirmemeli.

## 4. Altın dağıtım yapılandırması

Shard `CSMShardGoldMgr::_CheckChargeProb` on ağırlığın toplamını 100 ile karşılaştırıyor. Ayarları okuma, değiştirme ve birikmiş miktarı kaydetme ayrı noktalarda görülüyor.


[SR_ShardManager/functions/0x712630.c:19–29](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x712630.c#L19)

```c
  iVar1 = *(int *)(in_EAX + 8);
  if (*(float *)(iVar1 + 0x34) + 0.0 + *(float *)(iVar1 + 0x38) + *(float *)(iVar1 + 0x3c) +
      *(float *)(iVar1 + 0x40) + *(float *)(iVar1 + 0x44) + *(float *)(iVar1 + 0x48) +
      *(float *)(iVar1 + 0x4c) + *(float *)(iVar1 + 0x50) + *(float *)(iVar1 + 0x54) +
      *(float *)(iVar1 + 0x58) == 100.0) {
    return 1;
  }
  FUN_0071e030(0x2000000,"[%s::%s] Max GoldChargeProb is wrong!(not 100 Percent)",
               "C:\\WORK2005\\Source\\SilkroadOnline\\Server\\SR_ShardManager\\SM_ShardGoldMgr.cpp",
               "CSMShardGoldMgr::_CheckChargeProb");
  return 0;
```


[SR_ShardManager/functions/0x49b0d0.c:970](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x49b0d0.c#L970)

```c
                        "select \tManageType, MaximumGold, SupplyGold, ChargeGold, Charge_x1, Charge_x2, Charge_x3, Charge_x5, Charge_x10, Charge_x20, Charge_x30, Charge_x50, Charge_x100, Charge_x1000 from _SupportGoldConfig with(nolock)"
```


[SR_ShardManager/functions/0x49d8c0.c:1946–1949](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x49d8c0.c#L1946)

```c
    iVar10 = FUN_0040a8e0("exec _Update_Gold_Control %d, %I64d, %I64d, %d, %f, %f, %f, %f, %f, %f, %f, %f, %f, %f"
                          ,*(undefined1 *)(in_ECX + 200),*(undefined4 *)(in_ECX + 0xc9),
                          *(undefined4 *)(in_ECX + 0xcd),*(undefined4 *)(in_ECX + 0xd1),
                          *(undefined4 *)(in_ECX + 0xd5),*(undefined4 *)(in_ECX + 0xd9),
```


[SR_ShardManager/functions/0x48cd70.c:48–50](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x48cd70.c#L48)

```c
      FUN_0040a8e0("UPDATE _SupportGoldConfig SET AccumulatedGold = %I64d",
                   *(undefined4 *)(in_ECX + 0xa8),*(undefined4 *)(in_ECX + 0xac),
                   DAT_009232d4 ^ (uint)(local_3484 + -0xc));
```


Yerel `ServerCommon/ShardDB.cpp:33` içinde `_supportgoldconfig` adı var. Bölüm 3'teki altın sorgusu da var. Bu özel yönetici ve güncelleme prosedürünü bulamadım.

**Öneri.** İlk sürümde yalnız geçersiz ayarı raporla. Kayan nokta eşitliğini aynen taşımak yerine ölçeği doğrulanmış tamsayı birimleri kullan. Negatif katsayıyı ayrıca reddet. `UPDATE` metninde satır filtresi görünmüyor. Tek satır varsayımı DB'de doğrulanmadan kullanma. Toplam 99, 100, 101, toplamı 100 olan negatif bileşen, yinelenen kayıt ve başarısız güncelleme test edilmeli.

## 5. Pet ekipmanı ve envanter tutarlılığı

CSRO-R GS petin kendi ekipmanını `NewCOSID` ile okuyor. Kira temizliği, slot, eşya, bağlama ve kiralama sorguları görülüyor. Açılış ve iki yönlü taşıma sırasında ekipman bütünlüğü kontrol ediliyor.


[SR_GameServer/functions/0x44e180.c:64](../../decompile_server_files/csro-r/SR_GameServer/functions/0x44e180.c#L64)

```c
  iVar3 = FUN_004074a0("{?=CALL _DelExpiredRentItemInStorage (%d, %d,\'%s\')}",9,param_2,ppppuVar2);
```


[SR_GameServer/functions/0x44e180.c:107–108](../../decompile_server_files/csro-r/SR_GameServer/functions/0x44e180.c#L107)

```c
    FUN_004074a0("SELECT SLOT FROM _EQUIPINVCOS WHERE NewCOSID = %d AND ItemID <> 0 AND ItemID IS NOT NULL ORDER BY Slot ASC"
                 ,param_2);
```


[SR_GameServer/functions/0x44e8a0.c:33](../../decompile_server_files/csro-r/SR_GameServer/functions/0x44e8a0.c#L33)

```c
    iVar2 = FUN_004074a0("{?=CALL _AddInitialCOSEquip (%d,%s)}",param_2,iVar2);
```


[SR_GameServer/functions/0x4f5340.c:36–43](../../decompile_server_files/csro-r/SR_GameServer/functions/0x4f5340.c#L36)

```c
    if (iVar2 != 0) {
      return 1;
    }
    uVar3 = (**(code **)(*in_ECX + 0x3a4))();
    FUN_00974050(0x2000001,"CheckEquipsetIntegrity() failed while Creating NewPet (COSID : %d)",
                 uVar3);
  }
  return 0;
```


[SR_GameServer/functions/0x55c470.c:215–217](../../decompile_server_files/csro-r/SR_GameServer/functions/0x55c470.c#L215)

```c
    pcVar11 = "CheckEquipsetIntegrity() failed while MOVE_ITEM_PC_NEWPET (COSID : %d)";
LAB_0055c885:
    FUN_00974050(0x2000001,pcVar11,uVar10);
```


[SR_GameServer/functions/0x55c470.c:223–228](../../decompile_server_files/csro-r/SR_GameServer/functions/0x55c470.c#L223)

```c
      if (iVar6 == 0) {
        FUN_004487e0();
        uVar10 = (**(code **)(*piVar5 + 0x3a4))();
        pcVar11 = "CheckEquipsetIntegrity() failed while _ITEM_NEWPET_PC (COSID : %d)";
        goto LAB_0055c885;
      }
```


[SR_ShardManager/functions/0x6a71c0.c:46](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x6a71c0.c#L46)

```c
  FUN_004034f0("_REFDROPCLASSSEL_COSEQUIP",0x19);
```


`0x44e180.c:139,142,145` eşya, bağlama ve kira satırlarını slot sırasıyla çekiyor. Bizde `ShardDB.cpp:33` tablo adına değiniyor. `CharData::LoadStorage` normal COS çantasını okuyor.


[Server/SR_GameServer/AsyncQuery_CharDataLoader.cpp:84–90](../SilkroadOnline/Server/SR_GameServer/AsyncQuery_CharDataLoader.cpp#L84)

```cpp
    // CHAR_STORAGE_COS
    {
        8,
        "SELECT SLOT FROM _INVCOS WHERE COSID=%d AND ItemID<>0 AND ItemID IS NOT NULL ORDER BY "
        "Slot ASC",
        "SELECT IT.* FROM _InvCOS INV JOIN _ITEMS IT ON INV.ItemID=IT.ID64 \t\t\t\t\t\t\t\t\t"
        "\t\t\t\t\t\tWHERE INV.COSID=%d AND INV.ItemID IS NOT NULL AND INV.ItemID<>0 ORDER BY"
```


[Server/SR_GameServer/AsyncQuery_CharDataLoader.cpp:544–549](../SilkroadOnline/Server/SR_GameServer/AsyncQuery_CharDataLoader.cpp#L544)

```cpp
    if ((unsigned int)nKind > CHAR_STORAGE_AVATAR || !s_aStorageLoad[nKind].pszSlot)
    {
        BSAssertFail();
        return FALSE;
    }
    const STORAGE_LOAD_DEF& def = s_aStorageLoad[nKind];
```


**Öneri.** Normal çantadan ayrı sahiplik listesi kullan. GS kontrolü başarısızsa iki tarafta da önceki slotları koru. Kiralık eşya süresi bitimi, petin kapatılması, yeniden giriş ve aynı taşıma sonucunun iki defa gelmesi denenmeli. Aynı eşya kimliği yalnız bir yerde kalmalı. Sorgudaki 9 değeri doğrudan ağ alanına taşınamaz.

## 6. Pet evrimi ve seviye aktarımı

İstemcide büyüme ve seviye aktarımı için ayrı doğrulama metinleri var. GS iki farklı DB çağrısı hazırlıyor. Shard büyüme referansını tanıyor.


[SRO_Client/functions/0x535c70.c:62](../../decompile_sro_client/csro-r/SRO_Client/functions/0x535c70.c#L62)

```c
          pwVar6 = L"UIIT_STT_PET2_GROW_ERR_1";
```


[SRO_Client/functions/0x535a70.c:51–55](../../decompile_sro_client/csro-r/SRO_Client/functions/0x535a70.c#L51)

```c
    cVar3 = FUN_0095e2c0();
    if (cVar3 == '\x04') {
      pwVar8 = L"UIIT_STT_PET2_TRANSFER_LEVEL_ERR_1";
      goto LAB_00535b08;
    }
```


[SR_GameServer/functions/0x44d2f0.c:72–73](../../decompile_server_files/csro-r/SR_GameServer/functions/0x44d2f0.c#L72)

```c
      iVar2 = FUN_004074a0("exec _NewPet_Evolution %d,%I64d,%I64d,%d,%d,%I64d,%d",iStack_c20,param_2
                           ,param_3,param_4,param_5,param_6,param_7,0,0,param_8);
```


[SR_GameServer/functions/0x44d2f0.c:88–89](../../decompile_server_files/csro-r/SR_GameServer/functions/0x44d2f0.c#L88)

```c
      iVar2 = FUN_004074a0("exec _NewPet_LevelMove %d,%I64d,%d,%d,%I64d,%d",iStack_c20,param_2,
                           param_3,param_6,param_7,0,0,param_8);
```


[SR_ShardManager/functions/0x6aef30.c:46](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x6aef30.c#L46)

```c
  FUN_004034f0("_RefObjCharGrow",0xf);
```


Bizde `CGObjPC_COSManager::SpawnLoaded` (249), `PostLoadJob` (427) ve `StoreCOS` (438) mevcut. Bu iki özel işlem taramada yok.


[Server/SR_GameServer/GObjPC_COSManager.cpp:427–434](../SilkroadOnline/Server/SR_GameServer/GObjPC_COSManager.cpp#L427)

```cpp
BOOL CGObjPC_COSManager::PostLoadJob(DWORD dwTarget, DWORD dwSubject)
{
    AQ_COSManipulator* pJob = AQ_COSManipulator::Alloc();
    if (!pJob->Init(dwSubject, COS_OP_LOAD, m_pOwner, dwTarget))
    {
        pJob->ReturnToPool();
        return FALSE;
    }
```


**Öneri.** Kaynak ve hedef peti, sahiplerini ve aktarım eşyasını tek işlem anahtarına bağla. DB'den döndüğünde aynı karakter ve aynı pet kimliklerini tekrar doğrula. Gereken seviyeler, ekipman devri ve deneyim kaybı kuralları bilinmiyor. Aynı petin iki kez seçimi, farklı sahip, oturum değişimi ve tekrarlı sonuç test edilmeli.

## 7. Web mağazası teslimatı ve geçmişi

Shard varsayılan 5000, alt sınır 1000 ve üst sınır 10000 kullanıyor. Kesitte zaman birimi açıkça yazmıyor. GS listeyi sayfa veya 64 bit indeksle soruyor. Geçmiş sorgusu ve kayıt işlemi ayrı.


[SR_ShardManager/functions/0x40cd80.c:279–283](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x40cd80.c#L279)

```c
  if (pcVar14 == (char *)0x0) {
    lVar8 = 5000;
    *(undefined4 *)(param_1 + 0x423a0) = 5000;
    pcVar14 = "Setting Default Search Buy WebItemMall Time: %d";
  }
```


[SR_ShardManager/functions/0x40cd80.c:285–296](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x40cd80.c#L285)

```c
    lVar8 = _atol(pcVar14);
    if (lVar8 < 1000) {
      lVar8 = 1000;
      *(undefined4 *)(param_1 + 0x423a0) = 1000;
      pcVar14 = "Setting Search Buy WebItemMall Time: %d";
    }
    else {
      if (9999 < lVar8) {
        lVar8 = 10000;
      }
      *(long *)(param_1 + 0x423a0) = lVar8;
      pcVar14 = "Setting Search Buy WebItemMall Time: %d";
```


[SR_ShardManager/functions/0x492870.c:50–54](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x492870.c#L50)

```c
  iVar2 = FUN_007363f0("{CALL _UpdateBuyCashItemList_By_WebItemMall (%d)}",
                       **(undefined2 **)(DAT_0093c3f0 + 0x24));
  if (iVar2 < 0) {
    iVar2 = 0x31;
    pcVar4 = "_UpdateBuyCashItemList_By_WebItemMall (%d)";
```


[SR_GameServer/functions/0x444ab0.c:43–50](../../decompile_server_files/csro-r/SR_GameServer/functions/0x444ab0.c#L43)

```c
    if (in_ECX == 1) {
      iVar2 = FUN_004074a0("{CALL _GetWebInventoryItemData_By_ReqPage (%d, %d)}",param_1,param_2);
    }
    else {
      if (in_ECX != 2) goto LAB_00444b7a;
      iVar2 = FUN_004074a0("{CALL _GetWebInventoryItemData_By_ReqIndex (%d, %I64d)}",param_1,param_3
                           ,param_4);
    }
```


[SR_GameServer/functions/0x444740.c:53–54](../../decompile_server_files/csro-r/SR_GameServer/functions/0x444740.c#L53)

```c
    iVar2 = FUN_004074a0("{CALL _GetRecvWebCashItemHistory (%d, %d, %d)}",
                         **(undefined2 **)(DAT_00dad840 + 0x24),*(undefined4 *)(in_ECX + 0x34),
```


[SR_GameServer/functions/0x442540.c:30–31](../../decompile_server_files/csro-r/SR_GameServer/functions/0x442540.c#L30)

```c
  iVar2 = FUN_004074a0("{CALL _AddLogWebCashItem (%d, %d, %I64d, %I64d, %d, %d, %d, %I64d, \'%s\')}"
                       ,*(undefined4 *)(in_ECX + 8),*(undefined1 *)(in_ECX + 0xc),
```


[SRO_Client/functions/0x52b950.c:141](../../decompile_sro_client/csro-r/SRO_Client/functions/0x52b950.c#L141)

```c
    pwVar6 = L"UIIT_STT_BOX_WEBMALL_TOOLTIP";
```


Yerel `AQ_StorageUpdater::BuildBuyCashItem` ve `DoWorkBuyCashItem` oyun içi satın alma yoludur. Web teslimat listesiyle aynı görev sayılmadı.


[Server/SR_GameServer/AsyncQuery_Storage.cpp:1316–1320](../SilkroadOnline/Server/SR_GameServer/AsyncQuery_Storage.cpp#L1316)

```cpp
    if (!GObj_Cast(pItem)->IsCashItem())
    {
        BSAssertFail();
        return FALSE;
    }
```


**Öneri.** Önce salt okunur teslimat geçmişi. Teslimata geçilirse işlem kimliği, kullanıcı, karakter ve verilen eşya seri numarası birlikte kaydedilmeli. Aynı kaydın iki oturumda talep edilmesi, dolu çanta ve kayıt sonrası bağlantı kesilmesi test edilmeli. DB ve web hizmeti sözleşmesi bilinmiyor. Bu kod tek başına teslimat garantisi sağlamıyor.

## 8. Öğrenilen tariflerin karakter bazında saklanması

CSRO-R istemcisi öğrenme onayı gösteriyor. GS aynı sorgu hazırlayıcısında öğrenme ve silme işlemlerini ayırıyor. Shard karakter tarif tablosunu tanıyor.


[SRO_Client/functions/0x93c8a0.c:79](../../decompile_sro_client/csro-r/SRO_Client/functions/0x93c8a0.c#L79)

```c
      iVar5 = FUN_0096d180(L"UIIT_STT_MK_RC_LEARN_CONFIRM");
```


[SR_GameServer/functions/0x465f10.c:82–90](../../decompile_server_files/csro-r/SR_GameServer/functions/0x465f10.c#L82)

```c
  switch(in_ECX) {
  case 1:
  case 2:
  case 5:
    pcVar8 = "{?=CALL _Char_Learn_MK_Recipe( %d, %d ) }";
    break;
  case 3:
    pcVar8 = "{?=CALL _Char_Delete_MK_Recipe( %d, %d ) }";
    break;
```


[SR_ShardManager/functions/0x6d4cc0.c:51](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x6d4cc0.c#L51)

```c
  FUN_004034f0("_CharAlchemy_MK_Recipe",0x16);
```


Yerel `CIFAlchemyProcess::SendProcessRequest` → `SendAlchemyManufacture` → 0x7155 → `GObjPC_MsgHandler.cpp:2614` → `CGObjPC::OnMakeStuffReq`. Başlangıçta mod ve türün ardından adet, eşya sayısı ve slotlar yazılır. Sonuçlar `CNetProcessIn.cpp:229–230` üzerinden `NetProcessInInterface.cpp:4678` içine gelir.


[Client/client/Core/InterfaceNetSender.cpp:1097–1104](../SilkroadOnline/Client/client/Core/InterfaceNetSender.cpp#L1097)

```cpp
    CMsgStreamBuffer msg(OPCODE_ALCHEMY_PROCESS);
    msg.BeginWrite();
    msg << byMode;
    if ( byMode == ALCHEMY_START )
    {
        msg << PROCESS_MANUFACTURING << dwCount << byItemCount;
        for ( int i = 0; i < MANUFACTURING_SLOTS; ++i )
            msg << (BYTE)(pSlots[i].dwSlot + INVENTORY_SLOT_OFFSET);
```


[Server/SR_GameServer/MakeStuff.cpp:750–756](../SilkroadOnline/Server/SR_GameServer/MakeStuff.cpp#L750)

```cpp
    if (pMsg->ReadForwardOnly<BYTE>() == 2)
    {
        if (m_MakeStuff.dw02 != 1)
        {
            BYTE byKind = pMsg->ReadForwardOnly<BYTE>();
            StartMakeStuff(byKind, pMsg);
        }
```


[Server/SR_GameServer/MakeStuff.cpp:687–692](../SilkroadOnline/Server/SR_GameServer/MakeStuff.cpp#L687)

```cpp
WORD CMakeStuff_Compound::Execute()
{
    if (!CheckMaterials())
        return MAKESTUFF_ERR_MATERIAL;
    if (!HasEmptySlot())
        return MAKESTUFF_ERR_INVENTORY_FULL;
```


**Öneri.** Tarif öğrenme yetkisini sunucuda üretimden önce doğrula. Mevcut üretim mesajını değiştirmeden öğrenme ve silme sözleşmesini ayrı çıkar. Sorgu seçimindeki 1, 2, 5 ve 3 ağ komutu olarak kabul edilmemeli. Aynı tarifin tekrarı, yeniden giriş, silinen tarifle üretim ve başarısız kayıtta malzemenin korunması test edilmeli.

## 9. Parti başvurusu engeli

CSRO-R, v274'te de bulunan ek yanıtı doğruluyor. İstemcide 3 engel için seçiliyor. GS'deki 3 ve 4 ise DB işlem türleri.


[SRO_Client/functions/0x9240d0.c:63–69](../../decompile_sro_client/csro-r/SRO_Client/functions/0x9240d0.c#L63)

```c
      else if ((short)param_1 == 2) {
        local_24 = L"UIIT_MSG_PARTYMATCH_JOIN_NOREPLY";
      }
      else {
        if ((short)param_1 != 3) goto LAB_009241ab;
        local_24 = L"UIIT_MSG_PARTYMATCH_BLOCK_JOIN_ERROR";
      }
```


[SR_GameServer/functions/0x45b8d0.c:54–58](../../decompile_server_files/csro-r/SR_GameServer/functions/0x45b8d0.c#L54)

```c
  case 3:
    _strcpy_s(acStack_1808,0xc00,"_BlockedPartyInviter_Add");
    break;
  case 4:
    pcVar5 = "_BlockedPartyInviter_Remove";
```


[SR_ShardManager/functions/0x6da5c0.c:50](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x6da5c0.c#L50)

```c
  FUN_004034f0("_BlockedPartyInviter",0x14);
```


Yerel `InterfaceNetSender.cpp:456` kayıt kimliğini gönderiyor. GS `Party.cpp:2299,2397` üzerinden 0x706D ve Shard `PartyManager.cpp:626` başvuru yolu izlenebilir. 0xB06D yanıtı bir bayt tür ve iki bayt sonuç içerir.


[Server/SR_GameServer/Party.cpp:691–694](../SilkroadOnline/Server/SR_GameServer/Party.cpp#L691)

```cpp
        CMsg* pAnswer = pPC->AllocMsgForPeer(MSG_PARTY_MATCHING_JOIN_ACK);
        pAnswer->WriteBytes(&byKind, 1);
        pAnswer->WriteBytes(&wResult, 2);
        pPC->SendMsgToPeer(pAnswer);
```


[Client/client/Network/NetProcessInInterface.cpp:3684–3690](../SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp#L3684)

```cpp
        else if ( wAnswer == 2 )
        {
            g_pCGInterface->ShowSystemMessageByType(4, g_TextStringManager.GetText(L"UIIT_MSG_PARTYMATCH_JOIN_NOREPLY")->c_str());
        }
        // Refused or unanswered: the auto match goes on with the next party.
        if ( g_pCGInterface->m_autoMatchQueue.bActive && (wAnswer == 0 || wAnswer == 2) )
            ContinueAutoMatch();
```


[Server/SR_GameServer/AsyncQuery_WhisperBlockingJob.cpp:63–68](../SilkroadOnline/Server/SR_GameServer/AsyncQuery_WhisperBlockingJob.cpp#L63)

```cpp
    if (nKind == 1)
        strcpy_s(szProc, sizeof(szProc), "_BlockedWhisperer_Add");
    else if (nKind == 2)
        strcpy_s(szProc, sizeof(szProc), "_BlockedWhisperer_Remove");
    else
        BSAssertFail();     // BUG(GS-204): the uninitialized szProc goes into the statement.
```


**Öneri.** Fısıltı işlem türlerine doğrudan yeni değer göndermeden önce sunucu ve liste saklama işini tamamla. Engelli kullanıcıya ait başvuru iletilmemeli. Otomatik arama sonraki ilana geçmeli. İki karakterle engel, tekrar giriş, engeli kaldırma ve zaman aşımını ayrı dene. CSRO-R ağdaki ekleme ve kaldırma mesajlarının tam düzeni bilinmiyor.

## 10. Simya ayarlarını geri alma ve eşya kuralları

Shard tarafında oranları yükleme, düzenleme ve geri alma var. GS, ekipman yükseltmesini ayrı bir sorguyla yapıyor.


[SR_ShardManager/functions/0x495060.c:40](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x495060.c#L40)

```c
    iVar1 = FUN_0040a8e0("exec _LoadItemUpgradeNReinforceRatio");
```


[SR_ShardManager/functions/0x495270.c:157–158](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x495270.c#L157)

```c
          iVar5 = FUN_0040a8e0("{?=CALL _EditItemUpgradeNReinforceRatio (%d, %d, %d)}",local_3479,
                               uStack_3477,*(undefined4 *)(iVar5 + uVar3 * 6 + 2));
```


[SR_ShardManager/functions/0x495060.c:82–85](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x495060.c#L82)

```c
    if (local_c21 == 3) {
      iVar1 = FUN_0040a8e0("exec _RollbackItemUpgradeNReinforceRatio");
      goto joined_r0x004951c7;
    }
```


[SR_GameServer/functions/0x43f2b0.c:45–46](../../decompile_server_files/csro-r/SR_GameServer/functions/0x43f2b0.c#L45)

```c
      iVar2 = FUN_004074a0("exec _STRG_EQUIP_ITEM_UPGRADE %d, %d, %d, %d",
                           *(undefined4 *)(unaff_ESI + 0x28),param_2,in_CL,param_3);
```


[SRO_Client/functions/0x5c51c0.c:49](../../decompile_sro_client/csro-r/SRO_Client/functions/0x5c51c0.c#L49)

```c
            iVar3 = FUN_0096d180(L"UIIT_MSG_UPGRADE_FAIL_BREAKDOWN");
```


Yerel `CEnchant_Reinforce::GetSuccessRatio` taş ve ek olasılık eşyasına bakıyor. Yönetim geri alma prosedürünü bulamadım.


[Server/SR_GameServer/Enchant_Reinforce.cpp:378–387](../SilkroadOnline/Server/SR_GameServer/Enchant_Reinforce.cpp#L378)

```cpp
int CEnchant_Reinforce::GetSuccessRatio()
{
    int nOptLevel = GetTarget()->GetRecord()->OptLevel;
    int nRatio = GetItemRatio(GetStone(), nOptLevel);
    CGItem* pProb = (CGItem*)GetEntry(3)->dw4;
    if (pProb)
    {
        if (nRatio >= 100)
            return nRatio;
        nRatio += GetItemRatio(pProb, nOptLevel);
```


**Daha düşük kanıt düzeyi.** Shard kayıtlarında aşağıdaki iki tablo adı da var. Hangi eşya kuralında ve hangi öncelikle kullanıldıkları bilinmiyor.


[SR_ShardManager/functions/0x6b7f10.c:46](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x6b7f10.c#L46)

```c
  FUN_004034f0("_RefNonSplitItem",0x10);
```


[SR_ShardManager/functions/0x6b8180.c:46](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x6b8180.c#L46)

```c
  FUN_004034f0("_RefReinforceLimitDegree",0x18);
```


Yerel `GStorage.cpp:373–378` bölmeyi depolama işlemine devrediyor. `Enchant_Reinforce.cpp:193,308–310` mevcut seviye ve derece kontrollerini içeriyor. Ek kurallar için önce Ghidra'da ilgili kayıt yapıcılarının kullanım yerleri ile GS yükleyicisi eşleştirilmeli. Oran güncellemesinde önceki geçerli değer korunmalı. Aynı girdiyle düzenleme öncesi ve geri alma sonrası sonuç eşit olmalı.

## 11. Hesap mesleği, yatırım ve ödül

CSRO-R Shard seçim ve yatırım sorgularını, GS karakter mesleğini ve ödül talebini, istemci yatırım menüsünü içeriyor.


[SRO_Client/functions/0x78ea70.c:189](../../decompile_sro_client/csro-r/SRO_Client/functions/0x78ea70.c#L189)

```c
    pwVar10 = L"UIIT_STT_CONFLICT_INVESTMENT_TRADE";
```


[SR_ShardManager/functions/0x490220.c:43–44](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x490220.c#L43)

```c
    iVar2 = FUN_0040a8e0("{?=CALL _UpdateUserTradeConflictJob (%u, %d)}",
                         *(undefined4 *)(unaff_ESI + 0x6c),*(char *)(unaff_ESI + 0x74));
```


[SR_GameServer/functions/0x44ba80.c:55](../../decompile_server_files/csro-r/SR_GameServer/functions/0x44ba80.c#L55)

```c
      FUN_004074a0("SELECT * FROM _CharTradeConflictJob WHERE CharID = %d ",param_1);
```


[SR_ShardManager/functions/0x475f60.c:42–45](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x475f60.c#L42)

```c
  iVar1 = FUN_007363f0("EXEC _Invest_ConsignmentTrade %d, %d, %d, %d, %d",
                       *(undefined4 *)(in_ECX + 0x54),*(undefined1 *)(in_ECX + 0x74),
                       *(undefined4 *)(in_ECX + 0x58),*(undefined4 *)(in_ECX + 0x5c),
                       *(undefined4 *)(in_ECX + 0x60));
```


[SR_GameServer/functions/0x45ccf0.c:96–97](../../decompile_server_files/csro-r/SR_GameServer/functions/0x45ccf0.c#L96)

```c
  FUN_004074a0("{CALL _GetReward_ConsignmentTrade (%d, %d, ?, ?, ?, ?, ?, ?)}",
               *(undefined4 *)(in_ECX + 0xc34),*(undefined4 *)(in_ECX + 0xc38));
```


Yerel `_CharTrijob` ve `_CharTrijobSafeTrade` kayıtları `ServerCommon/InstanceRecords.cpp:807,832` içinde. Shard geleneksel karakter alanlarını yazıyor.


[Server/SR_ShardManager/AQCharDataQueries.cpp:142–148](../SilkroadOnline/Server/SR_ShardManager/AQCharDataQueries.cpp#L142)

```cpp
    CInstanceCharTrijob* pTrijob = (CInstanceCharTrijob*)listTrijob.front();
    pMsg = m_pResponse;
    pMsg->Write(&pTrijob->JobType, 1);
    pMsg->Write(&pTrijob->Level, 1);
    pMsg->Write(&pTrijob->Exp, 4);
    pMsg->Write(&pTrijob->Contribution, 4);
    pMsg->Write(&pTrijob->Reward, 4);
```


**Öneri.** Klasik meslek sisteminin veri yapısını koru. Yeni sistem istenirse hesap seçimini karakter ilerlemesinden ayır. Yatırım ve ödül için benzersiz işlem kaydı gerekir. DB prosedürlerinin içeriği bilinmiyor. Aynı hesaptaki iki karakter, ödeme sırasında kopma ve tekrar ödül talebiyle çift ödeme olmadığı doğrulanmalı.

## 12. AgentServer incelemesi

**Doğrulanmış bağımlılık farkı.** CSRO-R ikilisinde harici modül yükleme kodu mevcut. Yerel kaynak taramasında aynı DLL adı bulunmadı. Bu işlevin normal başlangıçta çağrıldığı doğrulanmadı. Tek başına çalışma zamanı gereksinimi veya kalite artışı kanıtı sayılmadı.


[AgentServer/functions/0x40e410.c:22–27](../../decompile_server_files/csro-r/AgentServer/functions/0x40e410.c#L22)

```c
  builtin_strncpy(local_18,"XTrap4Server.Dll",0x11);
  DAT_004e35f8 = LoadLibraryA(local_18);
  if (DAT_004e35f8 == (HMODULE)0x0) {
    GetLastError();
    __security_check_cookie(local_4 ^ (uint)local_18);
    return;
```


**Toplu gönderim.** Yerel `CAgentMainProcess` liste ve veri işleyicilerini kaydediyor. İki sürüm de hedef yokken gönderimi bırakıyor. Gönderimden sonra mesaj kimliğini sıfırlıyor. CSRO-R sonunda çağrılan yardımcının tam anlamını yalnız bu kesitten çıkarmak mümkün değil.


[JMX_CommonServers/AgentServer/AgentMainProcess.cpp:269–270](../JMX_CommonServers/AgentServer/AgentMainProcess.cpp#L269)

```cpp
    RegisterHandler(AGENT_MSG_RELAY_MULTI_DATA, &CAgentMainProcess::OnMsg_220E);
    RegisterHandler(AGENT_MSG_RELAY_MULTI_LIST, &CAgentMainProcess::OnMsg_220F);
```


[AgentServer/functions/0x403570.c:40–47](../../decompile_server_files/csro-r/AgentServer/functions/0x403570.c#L40)

```c
  psVar3 = *(short **)(local_c + 0x10);
  if (((*psVar3 == 0) || (*(int *)(psVar3 + 4) == 0)) ||
     (*(int *)(psVar3 + 6) - *(int *)(psVar3 + 4) >> 2 == 0)) {
    FUN_0042c070(0,"RELAY_MSG_TO_CLIENT_MULTI_DATA : realmsgid is null or target is empty",unaff_DI)
    ;
    *(undefined2 *)(param_1 + 0x103c) = *(undefined2 *)(param_1 + 0x103e);
    return;
  }
```


[AgentServer/functions/0x403570.c:60–63](../../decompile_server_files/csro-r/AgentServer/functions/0x403570.c#L60)

```c
    (**(code **)(*DAT_004e3500 + 0x50))(DAT_004e3500,*(undefined4 *)(iVar1 + uVar4 * 4),param_1);
    DAT_004e35ac = DAT_004e35ac + 1;
    DAT_004e35b0 = DAT_004e35b0 + (uint)(ushort)((**(ushort **)(param_1 + 0x1054) & 0x7fff) + 6);
    uVar4 = uVar4 + 1;
```


[AgentServer/functions/0x403570.c:67–70](../../decompile_server_files/csro-r/AgentServer/functions/0x403570.c#L67)

```c
LAB_00403691:
  *psVar3 = 0;
  FUN_00405630();
  return;
```


[JMX_CommonServers/AgentServer/AgentMainProcess.cpp:998–1014](../JMX_CommonServers/AgentServer/AgentMainProcess.cpp#L998)

```cpp
    if (!pBroadcast->wRealMsgID || !pBroadcast->vecTarget.size())
    {
        LogPrintf(0x2000000,
                  "RELAY_MSG_TO_CLIENT_MULTI_DATA : realmsgid is null or target is empty");
        pMsg->SkipRemaining();
        return;
    }
    pMsg->SetOpcode(pBroadcast->wRealMsgID);
    for (int i = 0; i < (int)pBroadcast->vecTarget.size(); ++i)
    {
        g_pBSNet->SendMsg(pBroadcast->vecTarget[i], pMsg);
        ++g_dwAgentMsgSentCount;
        g_dwAgentMsgSentBytes += (WORD)((*pMsg->m_pSize & MSG_SIZE_MASK) + MSG_HEADER_SIZE);
    }
    pBroadcast->wRealMsgID = 0;
    pBroadcast->vecTarget.clear();
}
```


**Sayaçlar.** Dört isim iki sürümde de var. Toplu hedef sayısı ve gönderilen baytları ayrıca yeni bir özellik olarak saymadım.


[AgentServer/functions/0x4015e0.c:29](../../decompile_server_files/csro-r/AgentServer/functions/0x4015e0.c#L29)

```c
  FUN_004342f0(0x3020001,"UserCount",puVar1);
```


[AgentServer/functions/0x4015e0.c:38](../../decompile_server_files/csro-r/AgentServer/functions/0x4015e0.c#L38)

```c
  FUN_004342f0(0x3020002,"TokenCount",puVar1);
```


[AgentServer/functions/0x4015e0.c:47](../../decompile_server_files/csro-r/AgentServer/functions/0x4015e0.c#L47)

```c
  FUN_004342f0(0x3020003,"MsgSentCount",puVar1);
```


[AgentServer/functions/0x4015e0.c:56](../../decompile_server_files/csro-r/AgentServer/functions/0x4015e0.c#L56)

```c
  FUN_004342f0(0x3020004,"MsgSentBytes",puVar1);
```


[JMX_CommonServers/AgentServer/AgentServer.cpp:91–98](../JMX_CommonServers/AgentServer/AgentServer.cpp#L91)

```cpp
    MonitorGraph_AddCounterLocked(AGENT_COUNTER_USER, "UserCount",
                                  NewCounter(CAgentServer::ReadUserCount, 0));
    MonitorGraph_AddCounterLocked(AGENT_COUNTER_TOKEN, "TokenCount",
                                  NewCounter(CAgentServer::ReadTokenCount, 0));
    MonitorGraph_AddCounterLocked(AGENT_COUNTER_MSG_SENT_COUNT, "MsgSentCount",
                                  NewCounter(CAgentServer::ReadMsgSentCounter, 0));
    MonitorGraph_AddCounterLocked(AGENT_COUNTER_MSG_SENT_BYTES, "MsgSentBytes",
                                  NewCounter(CAgentServer::ReadMsgSentCounter, 1));
```


**Karar.** İncelenen AgentServer yollarında yeni bir oyun özelliği için değişiklik önermiyorum. Karşılaştırma testi olarak boş hedef, iki hedef ve sonraki bağımsız gönderimde hedeflerin temizlenmesi ile sayaç farkı izlenebilir. Harici modülün etkinliği için ayrıca başlangıç çağrı zinciri ve çalıştırma kaydı gerekir.

## Kanıt kapsamı ve ek dizin

[CSV karşılaştırma dizini](csro-r-isaretler.csv) · [Önceki v274 karşılaştırması](v274-karsilastirma.md)

| Modül | Yazılmış işlev | Harici | CSV satırı | Hedef SHA-256 |
|---|---:|---:|---:|---|
| SRO_Client | 67391 | 397 | 214 | `4bba69e64e0923467f48c4b2aae44a76216af236708c13f7c22e7c0f904b2f5f` |
| SR_GameServer | 70444 | 279 | 97 | `e1bb18a56035804418e232ed33d5957a9ef8170b220e54b62435c60d78cea1d3` |
| SR_ShardManager | 44599 | 260 | 110 | `d4bcba85e92a81fc35db5963fdd9a2bb7299cb727d41ff34929471830d0709a5` |
| AgentServer | 4895 | 285 | 1 | `67520b892ddfc9f59bf2fd978df9ece118577c2509bb009d91721b585791f5f9` |

**Yöntem.** `C:/Users/semih/Desktop/GitHub/decompile_sro_client/csro-r/SRO_Client` ve `C:/Users/semih/Desktop/GitHub/decompile_server_files/csro-r` altındaki üç sunucunun Ghidra 12.2 dizinleri kullanıldı. 187.329 yazılmış işlev dosyası bulunan dizinlerde metin içeren satırlar tarandı. Seçilen işlevlerin gövdeleri ve yerel karşılıkları ayrıca okundu. Sayılar ve hedef özetleri ilgili `decompile-index.json` kayıtlarından alındı.

Karşılaştırma `SilkroadOnline`, `Common`, `ShareCode`, `JMX_CommonServers`, `JMX_ServerFramework`, `JMX_Library`, `tools` altında 4.042 kaynak, başlık ve SQL dosyasını kapsıyor. AQ sınıfları, seçili SQL ve referans adları, UIIT metinleri, pet sınıfları ve AgentServer bağımlılık adı için büyük/küçük harf duyarsız alt dize araması kullanıldı. CSV her modül ve işaret için bir örnek konum ile taramadaki eşleşen satır sayısını verir.

**Sınır.** 422 çiftin 256'sı önceki v274 CSV'sinde aynı yazımla bulunuyor. 166'sı o dizinde yok. Tarama aileleri farklı ve önceki çalışmada AgentServer yoktu. Bu nedenle son sütun sürüme özgülük kanıtı değildir. Farklı isimli uygulamalar, metin içermeyen kodlar, Media, harici DB prosedürleri ve çalışan hizmetler bu taramayla kesinleştirilemez. İşlevlerin tamamına birebir anlamsal eşleme yapılmadı. Ürün kaynakları değişmedi. Derleme, DB işlemi ve canlı oyun testi yapılmadı.

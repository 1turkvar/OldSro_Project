# v274 ile OldSro_Project karşılaştırması

13 Aralık 2026 · İstemci, SR_GameServer ve SR_ShardManager · Çalışma ağacı, HEAD `dc37fcd` temelinde

**İlk öneri, parti eşleştirmede kalıcı engelleme.** Üç modülde de karşılığı görülebiliyor. Bizim istemci yanıt 3 için geri bildirim vermiyor. Mevcut fısıltı engelleme sorgumuz da yalnızca iki işlem tanıyor. Daha dar kapsamlı bir başlangıç için arkadaş, lonca ve takas isteklerinin ayrı filtrelenmesi değerlendirilebilir.

| Sıra | Fark | Etki | Gereken çalışma |
|---|---|---|---|
| 1 | Parti başvuru engeli | Tekrarlanan istekler, otomatik eşleşme | İstemci, GS, Shard, DB ve Media |
| 2 | Ayrı sosyal filtreler | Genel engel koymadan istek yönetimi | İstemci, metinler, tercih saklama |
| 3 | Oran değişikliği ve geri alma | Simya ayarlarında kontrollü değişiklik | Shard, DB, GS oran hesabı |
| 4 | Meslek verisi doğrulama | Tutarsız veriyi yüklemede yakalama | Ortak referans verisi, Shard |
| 5 | DB sonucunu bekleyen isim değişikliği | Eşya kaybı ve yinelenen işlem riski | GS, DB, istemci |
| 6 | Öğrenilen üretim tarifleri | Malzeme hatalarını erken gösterme | Üç modül, DB, Media |
| 7 | Ayrı ekipman yükseltme işlemi | Kırılma, iptal ve başarı ayrımı | Üç modül, DB, Media |
| 8–11 | Hesap mesleği, ayrı envanter, yatırım ve rota | Yeni oyun sistemi | Birlikte tasarlanmalı, mevcut TriJob korunmalı |

Sıra bir uygulama önerisidir. İlk yedi başlıkta amaç mevcut akışları iyileştirmek. Son dört başlık oyun ekonomisini ve karakter verisini değiştirir. Özellikle klasik sürüm hedefinde otomatik olarak etkinleştirilmemeli.

## 1. Parti eşleştirmede kalıcı engel ve yanıt 3

**Doğrulanmış.** v274 istemcisi ret, cevapsız istek ve engeli ayrı gösteriyor. GameServer'da ekleme ve çıkarma için iki yeni prosedür seçiliyor. Karakter yüklemesinde de ayrı liste var. Shard tarafında karakter kimliği ve engellenen ad alanları kayıtlı.

[VSRO274_Decompile/functions/0x885990.c:60–69](../../decompile_sro_client/VSRO274_Decompile/functions/0x885990.c#L60)

```c
      if ((short)param_1 == 0) {
        local_24 = L"UIIT_MSG_PARTYERR_CREATE_PARTY_REFUSED";
      }
      else if ((short)param_1 == 2) {
        local_24 = L"UIIT_MSG_PARTYMATCH_JOIN_NOREPLY";
      }
      else {
        if ((short)param_1 != 3) goto LAB_00885a6b;
        local_24 = L"UIIT_MSG_PARTYMATCH_BLOCK_JOIN_ERROR";
      }
```

[game274/functions/0x454b30.c:47–61](../../decompile_server_files/game274/functions/0x454b30.c#L47)

```c
  switch(in_ECX) {
  case 1:
    pcVar5 = "_BlockedWhisperer_Add";
    goto LAB_00454be2;
  case 2:
    _strcpy_s(acStack_1808,0xc00,"_BlockedWhisperer_Remove");
    break;
  case 3:
    _strcpy_s(acStack_1808,0xc00,"_BlockedPartyInviter_Add");
    break;
  case 4:
    pcVar5 = "_BlockedPartyInviter_Remove";
LAB_00454be2:
    _strcpy_s(acStack_1808,0xc00,pcVar5);
    break;
```

[game274/functions/0x443bf0.c:318–319](../../decompile_server_files/game274/functions/0x443bf0.c#L318)

```c
          FUN_0094c640(0x2000000,"Fail to SelectRecords of INSTANCE_BLOCKEDPARTYINVITERLIST (%d)",
                       0x3fd);
```

[shar274/functions/0x6bc110.c:50](../../decompile_server_files/shar274/functions/0x6bc110.c#L50)

```c
  FUN_00403740("_BlockedPartyInviter",0x14);
```

[shar274/functions/0x6bc110.c:67](../../decompile_server_files/shar274/functions/0x6bc110.c#L67)

```c
  FUN_00403740("CharID",6);
```

[shar274/functions/0x6bc110.c:95](../../decompile_server_files/shar274/functions/0x6bc110.c#L95)

```c
      FUN_00403740("BlockedName",0xb);
```

**Bizde.** `AQ_WhisperBlockingJob::Init` burada yalnız fısıltı listesini yönetiyor. Bilinmeyen türde yalnızca assert var. Ek türler desteklenene kadar bu daldan hata ile çıkılması uygun. `CNetProcessIn::OnPartyMatchJoinAnswer` otomatik kuyruğu sadece 0 ve 2 için ilerletiyor.

[Server/SR_GameServer/AsyncQuery_WhisperBlockingJob.cpp:62–68](../SilkroadOnline/Server/SR_GameServer/AsyncQuery_WhisperBlockingJob.cpp#L62)

```cpp
    m_nKind = nKind;
    if (nKind == 1)
        strcpy_s(szProc, sizeof(szProc), "_BlockedWhisperer_Add");
    else if (nKind == 2)
        strcpy_s(szProc, sizeof(szProc), "_BlockedWhisperer_Remove");
    else
        BSAssertFail();     // BUG(GS-204): the uninitialized szProc goes into the statement.
```

[Client/client/Network/NetProcessInInterface.cpp:3679–3690](../SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp#L3679)

```cpp
        else if ( wAnswer == 0 )
        {
            g_pCGInterface->ShowSystemMessageByType(
                4, g_TextStringManager.GetText(L"UIIT_MSG_PARTYERR_CREATE_PARTY_REFUSED")->c_str());
        }
        else if ( wAnswer == 2 )
        {
            g_pCGInterface->ShowSystemMessageByType(4, g_TextStringManager.GetText(L"UIIT_MSG_PARTYMATCH_JOIN_NOREPLY")->c_str());
        }
        // Refused or unanswered: the auto match goes on with the next party.
        if ( g_pCGInterface->m_autoMatchQueue.bActive && (wAnswer == 0 || wAnswer == 2) )
            ContinueAutoMatch();
```

**Yerel paket zinciri.** `Core/InterfaceNetSender.cpp:78,456–458` içinde 0x706D ve DWORD kayıt kimliği → `SR_GameServer/Party.cpp:2397–2413` içinde RequestMatchingJoin → `SR_ShardManager/MainProcessRelay.cpp:145` ve `PartyManager.cpp:626` içinde OnPartyMatchJoinRequest. Dönüşte `Party.cpp:77,674–697` ve `Network/CNetProcessIn.cpp:144` 0xB06D için aşağıdaki sırayı doğruluyor.

[Server/SR_GameServer/Party.cpp:691–694](../SilkroadOnline/Server/SR_GameServer/Party.cpp#L691)

```cpp
        CMsg* pAnswer = pPC->AllocMsgForPeer(MSG_PARTY_MATCHING_JOIN_ACK);
        pAnswer->WriteBytes(&byKind, 1);
        pAnswer->WriteBytes(&wResult, 2);
        pPC->SendMsgToPeer(pAnswer);
```

[Client/client/Network/NetProcessInInterface.cpp:3665–3670](../SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp#L3665)

```cpp
    BYTE byResult = 0;
    *pMsg >> byResult;
    if ( byResult == 1 )
    {
        WORD wAnswer = 0;
        *pMsg >> wAnswer;
```

**Öneri.** Engelleme kaydını karaktere bağla. Daveti iletmeden önce listeden kontrol et. Engellenen başvuruda otomatik eşleşmenin sıradaki kayda geçmesini sağla. UI metinleri için `0x63c440.c:657,671,679` ve `0x53d410.c:54` referans alınabilir. **Bilinmiyor:** v274'teki dahili sorgu türleri 3/4 ile istemci yanıtı 3 ayrı değer kümeleri. Bunlardan ağ komutu türetilemez. v274 paket göndericisi ve Shard karar noktası doğrulanmadan protokol değiştirilmemeli.

**Test.** İki karakterle önce engel yokken kabul, sonra ret, zaman aşımı, engel, yeniden giriş ve engel kaldırma. Engelli kayıttan sonra ikinci ilana geçişi ve fısıltı listesinin değişmediğini doğrula.

## 2. Arkadaş, lonca ve takas isteklerini ayrı filtreleme

v274 komut seçimi ve yardım metinlerinde üç bağımsız kategori var. Bizim komut tablosunda genel engel ve fısıltı çiftleri bulunuyor. Genel engellemenin zaten bulunduğu göz önüne alınmalı.

[VSRO274_Decompile/functions/0x7a5ab0.c:68–85](../../decompile_sro_client/VSRO274_Decompile/functions/0x7a5ab0.c#L68)

```c
  case 7:
    pwVar7 = L"UIIT_STT_CHAT_COMMAND_FRIEND_BLOCK";
    break;
  case 8:
    pwVar7 = L"UIIT_STT_CHAT_COMMAND_FRIEND_ADMISSION";
    break;
  case 9:
    pwVar7 = L"UIIT_STT_CHAT_COMMAND_GUILD_BLOCK";
    break;
  case 10:
    pwVar7 = L"UIIT_STT_CHAT_COMMAND_GUILD_ADMISSION";
    break;
  case 0xb:
    pwVar7 = L"UIIT_STT_CHAT_COMMAND_TRADE_BLOCK";
    break;
  case 0xc:
    pwVar7 = L"UIIT_STT_CHAT_COMMAND_TRADE_ADMISSION";
    break;
```

[Client/client/Windows/CIFChatModeViewer.cpp:33–42](../SilkroadOnline/Client/client/Windows/CIFChatModeViewer.cpp#L33)

```cpp
    const wchar_t* const s_aszLineCommand[] =
    {
        L"UIIT_STT_CHAT_COMMAND_FRIEND_INVITE1",
        L"UIIT_STT_CHAT_COMMAND_GUILD_INVITE1",
        L"UIIT_STT_CHAT_COMMAND_BLOCK",
        L"UIIT_STT_CHAT_COMMAND_ADMISSION",
        L"UIIT_STT_CHAT_COMMAND_WHISPER_BLOCK",
        L"UIIT_STT_CHAT_COMMAND_WHISPER_ADMISSION",
    };
    const int LINE_WHISPER = 6;
```

v274 `0x53d410.c:34–54` kategoriye göre yardım seçiyor. `0x53f3b0.c:159`, `0x53f780.c:159`, `0x53fb50.c:159` üç ayrı engelleme mesajı gösteriyor. Bizim `Windows/CIFChatViewer.cpp:999–1015` komut yönlendirmesi ve `Windows/CNIFBlockWnd.cpp:137–149` sekme bağlama noktası.

**Öneri.** Önce tür ve karakter adına göre istemci tercihi tut. Mevcut genel engel önceliğini koru. Menüye yeni satır eklerken 6 numaralı fısıltı satırını kaydırma. v274'te bu üç tercihin sunucuda saklandığı kanıtlanmadı. Testte takası kapatıp aynı kişiden fısıltı ve arkadaş isteğinin geçebildiğini, kaldırınca takasın geri geldiğini kontrol et.

## 3. Simya oranını yükleme, düzenleme ve geri alma

ShardManager üç farklı DB işlemi kullanıyor. GS, temel oran ve sapma kayıtlarını tanıyor. Bizim güçlendirme hesabı taş ve olasılık eşyasına bakıyor, ardından şans katkısı uyguluyor.

[shar274/functions/0x495a10.c:42](../../decompile_server_files/shar274/functions/0x495a10.c#L42)

```c
    iVar1 = FUN_0040a970("exec _LoadItemUpgradeNReinforceRatio");
```

[shar274/functions/0x495c20.c:153–154](../../decompile_server_files/shar274/functions/0x495c20.c#L153)

```c
          iVar4 = FUN_0040a970("{?=CALL _EditItemUpgradeNReinforceRatio (%d, %d, %d)}",local_347b,
                               local_347a,*(undefined4 *)(iVar4 + uVar2 * 6 + 2));
```

[shar274/functions/0x495a10.c:84–87](../../decompile_server_files/shar274/functions/0x495a10.c#L84)

```c
    if (local_c21[0] == 3) {
      iVar1 = FUN_0040a970("exec _RollbackItemUpgradeNReinforceRatio");
      goto joined_r0x00495b7b;
    }
```

[game274/functions/0x8df350.c:46](../../decompile_server_files/game274/functions/0x8df350.c#L46)

```c
  FUN_00402110("_RefItemUpgradeNReinforceRatio",0x1e);
```

[game274/functions/0x9094a0.c:51](../../decompile_server_files/game274/functions/0x9094a0.c#L51)

```c
  FUN_00402110("_OffsetItemUpgradeNReinforceRatio",0x21);
```

[Server/SR_GameServer/Enchant_Reinforce.cpp:378–396](../SilkroadOnline/Server/SR_GameServer/Enchant_Reinforce.cpp#L378)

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
    }
    if (nRatio < 100)
    {
        DWORD dwOut = 0;
        if (ConsumeMagParam(MAGPARAM_LUCK, &dwOut) == 1)
            nRatio += 5;
    }
    return nRatio;
}
```

**Öneri.** Önce salt okunur oran görünümü oluştur. Yönetim değişikliğinde tür, alt tür, eski değer ve yeni değeri kaydet. Başarısız yüklemede mevcut geçerli değerleri koru. `CEnchant_Reinforce::GetItemRatio` (346), `SumSuccessRatio` (497) ve `CEnchant_UpperReinforce` (681–686) birlikte incelenmeli. Oran birimi, toplama sırası ve canlı yenileme mekanizması prosedür adlarından çıkarılamaz. Geri alma çağrısının bulunması tüm güncellemenin atomik olduğunu kanıtlamaz.

**Test.** Aynı eşya ve taşta ayar öncesi, sonrası, geri alma sonrası hesaplanan oranı kaydet. 100 eşiği, şans parametresi tüketimi, ikinci GS ve başarısız DB yüklemesi ayrı denenmeli.

## 4. Meslek referanslarını yüklerken tutarlılık kontrolü

ShardManager seviye sırasını, deneyim değerini, terfi aşamasını ve altın koşulunu denetliyor. Bizdeki karakter sorgusu klasik TriJob kaydını okuyor. Bu yeni referans tabloları ve onlara özel doğrulama zinciri taranan kaynakta bulunmadı.

[shar274/functions/0x4c7490.c:50–60](../../decompile_server_files/shar274/functions/0x4c7490.c#L50)

```c
    if (*(char *)(iVar3 + 1) != cVar4) {
      FUN_006fdca0(0x2000000,"[%s] Invalid Level!! (%u)",
                   "CRefDataManager::_CheckRefTradeConflict_JobLevel",cVar4);
      uVar5 = 0;
    }
    if ((*(int *)(iVar3 + 0xc) < 1) && ((*(int *)(iVar3 + 0xc) < 0 || (*(int *)(iVar3 + 8) == 0))))
    {
      FUN_006fdca0(0x2000000,"[%s] Invalid JobLevel Exp!! (%u)",
                   "CRefDataManager::_CheckRefTradeConflict_JobLevel",cVar4);
      uVar5 = 0;
    }
```

[shar274/functions/0x4c75e0.c:98–103](../../decompile_server_files/shar274/functions/0x4c75e0.c#L98)

```c
        lVar8 = FUN_00757160(iVar7);
        if (lVar8 < 1) {
          pcVar9 = "[%s] Req Gold < 0 !!";
LAB_004c780b:
          FUN_006fdca0(0x2000000,pcVar9,"CRefDataManager::_CheckRefTradeConflict_PromotionReq");
          goto LAB_004c7818;
```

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

**Doğrudan taşınmaması gereken ayrıntı.** `0x4c7490.c:44–50` içinde NULL raporlandıktan sonra aynı adres yeniden okunuyor. `61–69` bölümünde daha büyük terfi değeri görüldüğünde sayaç bir artıyor. Bu, tüm atlamaların reddedildiğini kanıtlamaz.

[shar274/functions/0x4c7490.c:44–50](../../decompile_server_files/shar274/functions/0x4c7490.c#L44)

```c
    iVar3 = *(int *)(iVar2 + 0x10);
    if (iVar3 == 0) {
      FUN_006fdca0(0x2000000,"[%s] pJobLevel is NULL!!",
                   "CRefDataManager::_CheckRefTradeConflict_JobLevel");
      uVar5 = 0;
    }
    if (*(char *)(iVar3 + 1) != cVar4) {
```

**Öneri.** Başlangıçta geçersiz satırı tablo ve anahtarıyla raporla, NULL satırı okumadan çık. Klasik veriye kendi seviye ve son seviye kurallarını uygula. Yeni sistemde boş terfi tablosu, eksik seviye, negatif altın, gerileyen aşama ve NULL satır test edilmeli. GS karşılığı `0x8de990.c:46`, Shard sorguları `0x49bc30.c:907,925`.

## 5. İsim değiştirme eşyasında DB işlemini bekleme

v274 GameServer'da isim değiştirme için özel bir sorgu ve DB işi tamamlandığında sonuca göre ayrılan bir tüketim fonksiyonu var. İstemcide karakter ve lonca adı için iki ayrı metin bulunuyor.

[game274/functions/0x43c070.c:51–53](../../decompile_server_files/game274/functions/0x43c070.c#L51)

```c
    FUN_0094c640(0x2000000,"###%s%s%d### Query empty!!",
                 "D:\\WORK2005\\Source\\SilkroadOnline\\Server\\SR_GameServer\\AQ_ConsumeAfterDBJob.cpp"
                 ,"AQ_ItemForRename::DoWork",0x7c);
```

[game274/functions/0x5089f0.c:34–46](../../decompile_server_files/game274/functions/0x5089f0.c#L34)

```c
  uVar1 = *(uint *)(param_1 + 0x30);
  local_14[0] = (void *)CONCAT31(local_14[0]._1_3_,*(undefined1 *)(param_1 + 0x29));
  if (uVar1 != 1) {
    uVar3 = (**(code **)(*unaff_EBX + 0x27c))(0xb517);
    local_14[0] = (void *)(uVar1 & 0xffff);
    FUN_004049e0(&uStack00000000);
    FUN_004049e0(auStack_18);
    FUN_004049e0(auStack_18 + -1);
    FUN_004049e0(local_14);
    (**(code **)(*unaff_EBX + 0x280))(uVar3);
    ExceptionList = local_14[0];
    return;
  }
```

[game274/functions/0x5089f0.c:56–62](../../decompile_server_files/game274/functions/0x5089f0.c#L56)

```c
    if (*(char *)(param_1 + 0x28) != '\x02') {
      FUN_0094c640(0x2000001,"###%s%s%d### Unknown Job Type!",
                   "D:\\WORK2005\\Source\\SilkroadOnline\\Server\\SR_GameServer\\GObjPC.cpp",
                   "CGObjPC::ItemConsumeAfterDBJobCompleted",0x421d);
      ExceptionList = local_c;
      return;
    }
```

[VSRO274_Decompile/functions/0x63c440.c:353](../../decompile_sro_client/VSRO274_Decompile/functions/0x63c440.c#L353)

```c
    pwVar8 = L"UIIT_MSG_ITEM_CHANGE_NAME";
```

[VSRO274_Decompile/functions/0x63c440.c:363](../../decompile_sro_client/VSRO274_Decompile/functions/0x63c440.c#L363)

```c
    pwVar8 = L"UIIT_MSG_ITEM_CHANGE_GUILD";
```

Bizde asenkron eşya güncelleme altyapısı mevcut. Aşağıdaki örnek genel bir benzerliktir. İsim değiştirme ile aynı işi yaptığını göstermiyor.

[Server/SR_GameServer/AsyncQuery_MutatedItem.cpp:118–124](../SilkroadOnline/Server/SR_GameServer/AsyncQuery_MutatedItem.cpp#L118)

```cpp
bool AQ_MutatedItem::OnComplete()
{
    CGObjPC* pPC = CGame::FindPCByJID(m_dwJID);
    if (pPC)
        pPC->OnAsyncQueryResult((DWORD)this, TRUE);
    return true;
}
```

**Öneri.** İşlem boyunca eşya kimliğini ve karakteri birlikte doğrula. Başarısız sonuçta kilidi bırak. Tekrarlanan tamamlanma bildiriminde ikinci kez tüketme. Ad değişikliği ile tüketimin tek DB işlemi olup olmadığı, iş türlerinin anlamı ve istemci yanıt düzeni bilinmiyor. Başarı, kullanımda olan ad, kopma ve yeniden giriş senaryolarında isim ve eşya sayısı birlikte ölçülmeli.

## 6. Tarif öğrenme ve ayrıntılı malzeme hataları

v274'te öğrenme onayı, seçilmemiş tarif, element uyuşmazlığı ve yanlış malzeme için ayrı metinler var. İki sunucu modülü de tarif, malzeme grubu, sonuç grubu ve NPC mağaza eşlemesi tanıyor.

[VSRO274_Decompile/functions/0x89d480.c:79](../../decompile_sro_client/VSRO274_Decompile/functions/0x89d480.c#L79)

```c
      iVar5 = FUN_008cca50(L"UIIT_STT_MK_RC_LEARN_CONFIRM");
```

[VSRO274_Decompile/functions/0x588820.c:215–219](../../decompile_sro_client/VSRO274_Decompile/functions/0x588820.c#L215)

```c
          if (*(char *)(iVar5 + 0x1d0) == *(char *)(iVar2 + 0x1d0)) {
            iVar2 = FUN_008cca50(L"UIIT_MSG_MK_ERR_ELEMENT_MISMATCH");
            if (*(uint *)(iVar2 + 0x18) < 8) goto LAB_00588d5e;
            iVar2 = *(int *)(iVar2 + 4);
            goto LAB_00588d61;
```

[game274/functions/0x52e740.c:114–117](../../decompile_server_files/game274/functions/0x52e740.c#L114)

```c
          cVar2 = FUN_00460ae0(uVar7,iVar6);
          if (cVar2 == '\0') {
            FUN_0094c640(0x2000000,"_MakeResultItem_By_Recipe Query Init Failed");
          }
```

[game274/functions/0x461240.c:61–62](../../decompile_server_files/game274/functions/0x461240.c#L61)

```c
          FUN_0094c640(0x2000001,"AQ_RecipeUpdater DB Query return ErrorCode(%d) : %s",local_2858[0]
                       ,iVar2);
```

[shar274/functions/0x696ae0.c:46](../../decompile_server_files/shar274/functions/0x696ae0.c#L46)

```c
  FUN_00403740("_RefAlchemy_MK_Recipe",0x15);
```

[game274/functions/0x8de240.c:46](../../decompile_server_files/game274/functions/0x8de240.c#L46)

```c
  FUN_00402110("_RefLearnRecipeByReqType",0x18);
```

Bizde `CMakeStuff_Compound::Execute` zaten malzeme, boş yer ve sonuç üretimini denetliyor. Bu kısım korunabilir.

[Server/SR_GameServer/MakeStuff.cpp:687–695](../SilkroadOnline/Server/SR_GameServer/MakeStuff.cpp#L687)

```cpp
WORD CMakeStuff_Compound::Execute()
{
    if (!CheckMaterials())
        return MAKESTUFF_ERR_MATERIAL;
    if (!HasEmptySlot())
        return MAKESTUFF_ERR_INVENTORY_FULL;
    if (!CreateResult())
        return 2;
    --GetItems(m_pPC).at(0)->dw8;
```

**Öneri.** Önce `MakeStuff.cpp:542,585,646` kontrol, tüketim ve sonuç adımlarında hata nedenlerini ayır. İstemcide `0x596290.c:21` ve `0x588820.c:198,216,248` ayrımını kullan. Tarif öğrenme ise ayrı bir iş. GS `0x8dd610.c`, `0x8dd880.c`, `0x8ddaf0.c` ile Shard `0x696ae0.c`, `0x696d50.c`, `0x696fc0.c` kayıtlarını karşılaştırmadan pencereye sekme eklemek yeterli olmaz. Testte yanlış element, öğrenilmemiş tarif, dolu çanta, tekrar öğrenme ve başarısız üretimde malzeme sayısını kontrol et.

## 7. Ekipman yükseltme, ceza ve sonuç ayrımı

v274'te ayrı eşya yükseltme sorgusu, kırılma mesajı ve ceza tabloları var. Aynı prosedürün uzun parametreli bir çağrısı da `0x43d5d0.c:70` içinde bulunuyor.

[game274/functions/0x43d5d0.c:42–46](../../decompile_server_files/game274/functions/0x43d5d0.c#L42)

```c
  piVar5 = (int *)FUN_00494700(param_1);
  if (piVar5 != (int *)0x0) {
    if (param_2 != 1) {
      iVar2 = FUN_00426a70("exec _STRG_EQUIP_ITEM_UPGRADE %d, %d, %d, %d",
                           *(undefined4 *)(unaff_ESI + 0x28),param_2,in_CL,param_3);
```

[game274/functions/0x43d880.c:77](../../decompile_server_files/game274/functions/0x43d880.c#L77)

```c
    pcVar6 = "AQ_EquipItemUpgradeUpdater DB Query Failed(%d) : %s";
```

[shar274/functions/0x698d00.c:46](../../decompile_server_files/shar274/functions/0x698d00.c#L46)

```c
  FUN_00403740("_RefUpgradeEquipItem",0x14);
```

[shar274/functions/0x698f70.c:46](../../decompile_server_files/shar274/functions/0x698f70.c#L46)

```c
  FUN_00403740("_RefEquipItemPenalty",0x14);
```

[VSRO274_Decompile/functions/0x54a9b0.c:47–50](../../decompile_sro_client/VSRO274_Decompile/functions/0x54a9b0.c#L47)

```c
        if ((param_2 & 0xf) != 0) {
          if ((param_2 & 4) != 0) {
            iVar3 = FUN_008cca50(L"UIIT_MSG_UPGRADE_FAIL_BREAKDOWN");
            if (*(uint *)(iVar3 + 0x18) < 8) {
```

Bizde `ServerCommon/ReferenceData.h:674–732` opt seviyesine bağlı yetenek ve sihirli seçenek kayıtları, `Enchant_Reinforce.cpp:378` güçlendirme hesabı var. Yeni sorgu ile `_RefEquipItemPenaltyBalance` ve `_RefExtraAbilityByEquipItemOptLevel` taramada çıkmadı.

**Öneri.** Mevcut + basma akışından ayrı değerlendir. Sonuç ekranında iptal, hasar/kırılma ve başarı için `0x54a9b0.c:32,49,120` incelenebilir. Yerel sonuç alanının aynı bitleri taşıdığı bilinmiyor. Testte seri numarası, seçenekler, bağlama, süre ve kullanılan malzeme hem başarı hem başarısızlıkta karşılaştırılmalı.

## 8. Hesaba bağlı meslek ve karaktere bağlı ilerleme

Shard, JID üzerinden seçim okuyor ve geçersiz değeri ayırıyor. Tamamlanma anında kullanıcıyı yeniden arıyor. GS ilerlemeyi CharID ile okuyor. İstemci Hunter ve Thief için ayrı metinler kullanıyor.

[shar274/functions/0x42d240.c:26](../../decompile_server_files/shar274/functions/0x42d240.c#L26)

```c
  iVar1 = FUN_0040a970("{?= CALL _GetTradeConflictUserJob (%d)}",*(undefined4 *)(unaff_ESI + 0x78));
```

[shar274/functions/0x4933b0.c:37–44](../../decompile_server_files/shar274/functions/0x4933b0.c#L37)

```c
  if (*(char *)(unaff_ESI + 0x74) == -1) {
    FUN_006fdca0(0x2000001,
                 "AQ_TradeConflictJob - Init() : Invalid Trade Conflict Job Selected!! (JID : %u, Data : %d)"
                 ,*(undefined4 *)(unaff_ESI + 0x6c),0xff);
  }
  else {
    iVar2 = FUN_0040a970("{?=CALL _UpdateUserTradeConflictJob (%u, %d)}",
                         *(undefined4 *)(unaff_ESI + 0x6c),*(char *)(unaff_ESI + 0x74));
```

[shar274/functions/0x4935a0.c:22–27](../../decompile_server_files/shar274/functions/0x4935a0.c#L22)

```c
  iVar1 = FUN_00404350(*(undefined4 *)(in_ECX + 0x6c));
  if (iVar1 == 0) {
    FUN_006fdca0(0x2000001,"AQ_TradeConflictJob Finished. But pUser is NULL!! (JID : %u)",
                 *(undefined4 *)(in_ECX + 0x6c));
    return 0;
  }
```

[game274/functions/0x445b70.c:55](../../decompile_server_files/game274/functions/0x445b70.c#L55)

```c
      FUN_00426a70("SELECT * FROM _CharTradeConflictJob WHERE CharID = %d ",param_1);
```

[VSRO274_Decompile/functions/0x57e840.c:36](../../decompile_sro_client/VSRO274_Decompile/functions/0x57e840.c#L36)

```c
  iVar1 = FUN_008cca50(L"UIIT_STT_CONFLICT_JOB_HUNTER");
```

[VSRO274_Decompile/functions/0x57e840.c:45](../../decompile_sro_client/VSRO274_Decompile/functions/0x57e840.c#L45)

```c
  iVar1 = FUN_008cca50(L"UIIT_STT_CONFLICT_JOB_THIEF");
```

Bizde `ServerCommon/InstanceRecords.cpp:807,832` karakter temelli TriJob ve SafeTrade kayıtları. GS tarafında mevcut yükleme şöyle.

[Server/SR_GameServer/AsyncQuery_CharDataLoader.cpp:907–911](../SilkroadOnline/Server/SR_GameServer/AsyncQuery_CharDataLoader.cpp#L907)

```cpp
            // The trijob record (0x1F).
            InterlockedIncrement(&g_lQueryCount);
            pTable = GetSingleton_CShardDB()->GetTable(0x1F);
            if (!pTable ||
                StringCchPrintfA(szSql, LOAD_SQL_SIZE, "WHERE CharID = %d", m_dwCharID))
```

[Server/SR_GameServer/AsyncQuery_CharDataLoader.cpp:916–921](../SilkroadOnline/Server/SR_GameServer/AsyncQuery_CharDataLoader.cpp#L916)

```cpp
            if (!pTable->SelectWhere(szSql, 1, &listRow, 0) || !listRow.size())
            {
                LogPrintf(0x2000000, pszError, 889);
                return false;
            }
            m_Data.m_pTrijob = TakeSingleRecord(listRow);
```

**Öneri.** Hesap seçimini karakter verisinden ayır. Terfi, sınıf ve itibar alanları için Shard `0x49bc30.c:382` sorgusunu, istemci altın/eşya koşulları için `0x6f5c00.c:354,393,435` dallarını incele. Eski karakterlerin dönüşüm kuralı bilinmiyor. Aynı hesapta iki karakter, eşzamanlı seçim, işlem sırasında çıkış ve eski karakterle tekrar giriş test edilmeli.

## 9. Ticaret çantası ve ticaret ekipmanı

v274 GS iki ayrı depodan slot okuyor. Shard her iki tabloyu tanıyor. Bizde `ServerCommon/ShardDB.cpp:33` içinde çanta adı var. Ancak `CharData::LoadStorage` yalnızca avatar türüne kadar kabul ediyor ve `s_aStorageLoad` içinde bu iki sorgu bulunmuyor.

[game274/functions/0x443380.c:145–155](../../decompile_server_files/game274/functions/0x443380.c#L145)

```c
        case 7:
          FUN_00401ea0();
          uVar4 = FUN_00407e80();
          pcVar5 = 
          "SELECT SLOT FROM _TRADEBAGINVENTORY WHERE CharID=%d AND ItemID>0 ORDER BY Slot ASC";
          break;
        case 8:
          FUN_00401ea0();
          uVar4 = FUN_00407e80();
          pcVar5 = 
          "SELECT SLOT FROM _TRADEEQUIPINVENTORY WHERE CharID=%d AND ItemID>0 ORDER BY Slot ASC";
```

[shar274/functions/0x69e030.c:51](../../decompile_server_files/shar274/functions/0x69e030.c#L51)

```c
  FUN_00403740("_TRADEBAGINVENTORY",0x12);
```

[shar274/functions/0x69e3a0.c:51](../../decompile_server_files/shar274/functions/0x69e3a0.c#L51)

```c
  FUN_00403740("_TRADEEQUIPINVENTORY",0x14);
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

[Server/SR_GameServer/AsyncQuery_CharDataLoader.cpp:577–578](../SilkroadOnline/Server/SR_GameServer/AsyncQuery_CharDataLoader.cpp#L577)

```cpp
    CDBRecordList* pItemList =
        nKind == CHAR_STORAGE_AVATAR ? &m_listAvatarItem : &m_listItem;
```

**Öneri.** Tür sınırını tek başına yükseltme. Slot, eşya, bağlama ve kira sorguları ile hedef listeleri birlikte genişlet. `0x5227d0.c:91` ayrıca meslek ekipmanına özel taş denetimini gösteriyor. 7 ve 8 bu v274 switch'inin değerleri. Paket alanı oldukları doğrulanmadı. Aynı slot indeksinde normal ve meslek eşyası, dolu depo, süresi biten eşya ve tekrar giriş test edilmeli.

## 10. Ticaret yatırımı, yeniden yükleme ve ödül

Shard başlangıcında tutarlılık prosedürü çağrılıyor ve meslek başına son süreç okunuyor. Ayrıca yatırım ve süreç güncelleme işlemleri ayrı. GS önceki ödülü kontrol etmek ve ödülü almak için farklı sorgular hazırlıyor. İstemcide yatırım ve hesaplaşma ayrı menü seçenekleri.

[shar274/functions/0x6f3070.c:67](../../decompile_server_files/shar274/functions/0x6f3070.c#L67)

```c
  FUN_00715f70("EXEC _CheckIntergrityConsignmentTrade");
```

[shar274/functions/0x6f3070.c:84–85](../../decompile_server_files/shar274/functions/0x6f3070.c#L84)

```c
    iVar3 = FUN_00715f70("SELECT TOP 1 * FROM _ConsignmentTrade_Progress WHERE JobType = %d ORDER BY ID DESC"
                         ,iVar4 + 1);
```

[shar274/functions/0x479aa0.c:42–45](../../decompile_server_files/shar274/functions/0x479aa0.c#L42)

```c
  iVar1 = FUN_00715f70("EXEC _Invest_ConsignmentTrade %d, %d, %d, %d, %d",
                       *(undefined4 *)(in_ECX + 0x54),*(undefined1 *)(in_ECX + 0x74),
                       *(undefined4 *)(in_ECX + 0x58),*(undefined4 *)(in_ECX + 0x5c),
                       *(undefined4 *)(in_ECX + 0x60));
```

[game274/functions/0x455c00.c:55–56](../../decompile_server_files/game274/functions/0x455c00.c#L55)

```c
  FUN_00426a70("{CALL _CheckPrevReward_ConsignmentTrade (%d, %d, ?)}",
               *(undefined4 *)(in_ECX + 0xc34),*(undefined4 *)(in_ECX + 0xc38));
```

[game274/functions/0x455fd0.c:96–97](../../decompile_server_files/game274/functions/0x455fd0.c#L96)

```c
  FUN_00426a70("{CALL _GetReward_ConsignmentTrade (%d, %d, ?, ?, ?, ?, ?, ?)}",
               *(undefined4 *)(in_ECX + 0xc34),*(undefined4 *)(in_ECX + 0xc38));
```

[VSRO274_Decompile/functions/0x6fa380.c:183–188](../../decompile_sro_client/VSRO274_Decompile/functions/0x6fa380.c#L183)

```c
  case 0x20:
    pwVar7 = L"UIIT_STT_CONFLICT_INVESTMENT_TRADE";
    break;
  case 0x21:
    pwVar7 = L"UIIT_STT_CONFLICT_CALCULATE_INVESTMENT_TRADE";
    break;
```

Bizim `AQ_TrijobRanking::ReadRequest` (`SR_ShardManager/AQStatementJobs.cpp:228`) sıralama altyapısıdır. `CShardManager::OnLocalDataInitialized` içinde benzer yönetici yükleme örnekleri var.

[Server/SR_ShardManager/ShardManager.cpp:159–166](../SilkroadOnline/Server/SR_ShardManager/ShardManager.cpp#L159)

```cpp
    GetSingleton_CGMLevelManager()->Init();
    GetSingleton_CShardDB();
    GetSingleton_CGuildManager()->Load();
    if (!g_pTrainingCampManager)
        BSAssertFail();
    g_pTrainingCampManager->Load();
    GetSingleton_CAssociationReputationMgr()->LoadAssociations();
    GetSingleton_CMainProcess()->InitGameWorld();
```

**Öneri.** Süreç, yatırım ve ödül kayıtlarını birbirinden ayır. `0x479fc0.c:45,52,59,66` katsayı, rota ve durum kayıtlarını gösteriyor. Prosedür gövdeleri incelenmediğinden iki kez ödeme engeli bilinmiyor. Aynı ödül iki kez talep edildiğinde bakiyeyi yalnız bir defa artırma koşulu koy. Ödeme sırasında kopma, GS ve Shard yeniden başlatma ile iki eşzamanlı talep test edilmeli.

## 11. Devriye rotası ve konum kaydı

v274'te grup ve rota tanımları, konum ekleme/silme çağrıları ve devriye nesnesi üretiminde grup arama kontrolü görülüyor. Bu, yeniden başlatma sonrasında kaldığı noktadan devamın araştırılmasını destekliyor. Tam geri yükleme kanıtlanmadı.

[shar274/functions/0x695660.c:50](../../decompile_server_files/shar274/functions/0x695660.c#L50)

```c
  FUN_00403740("_RefPath_Position",0x11);
```

[shar274/functions/0x6960f0.c:46](../../decompile_server_files/shar274/functions/0x6960f0.c#L46)

```c
  FUN_00403740("_RefPath_Flock",0xe);
```

[game274/functions/0x57ad70.c:82](../../decompile_server_files/game274/functions/0x57ad70.c#L82)

```c
                     "CFlockmemberMoveStorageManager::SpawnMoveStoragePathPatrolObj() : Search Do not existed flock  !"
```

[game274/functions/0x43f350.c:18–20](../../decompile_server_files/game274/functions/0x43f350.c#L18)

```c
  if (*(char *)(in_ECX + 0x28) == '\0') {
    FUN_00426a70("_Insert_PathPositionRememberPathPatrol %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d"
                 ,*(undefined4 *)(in_ECX + 0x2c),*(undefined4 *)(in_ECX + 0x30),
```

[game274/functions/0x43f350.c:29–30](../../decompile_server_files/game274/functions/0x43f350.c#L29)

```c
  FUN_00426a70("_Delete_PathPositionRememberPathPatrol %d, %d",*(undefined4 *)(in_ECX + 0x34),
               *(undefined4 *)(in_ECX + 0x38));
```

Yerel `SR_GameServer/Game.cpp:2411,2455` genel yaratık üretimi için örnek. Eşdeğer grup ve devriye konum kayıtlarını bulamadım. Harita, yol, grup ve işlem kimliğini birlikte doğrula. Silinmiş rota, bölge geçişi, aynı grubun iki kez oluşturulması ve yeniden başlatma sonrası konum test edilmeli.

## Yanlış pozitifler ve sınırlamalar

- **Gold Time.** v274 `0x8a7640.c:125–141` duruma göre ek bildirim seçiyor. Yerelde `Windows/CIFMagicStateBoard.cpp:393–397` duraklatma ve sürdürme arayüzü var. Fark mesaj anahtarında.
- **Depo.** `0x6f6920.c:111` ve `0x6fade0.c:77,166` metinleri farklı. Yerel `CIF_NPCWindow::CreateStorageWindow` zaten sunucu kimliği alıyor (`Windows/CIF_NPCWindow.cpp:211–218`).
- **Koleksiyon defteri ve mağaza.** `SR_ShardManager/AQCharDataQueries.cpp:486` ve `ServerCommon/RefRecords.cpp` içinde ilgili kayıtlar bulundu. İsim eşleşmesi tam davranış eşitliğini de göstermez.

## Kapsam ve yeniden kontrol

| Kök | Ghidra 12.2 yazılmış işlev | Harici | decompile-index.json hedef SHA-256 |
|---|---:|---:|---|
| game274 | 69.002 | 288 | `5193de0a32fc43e7c7d603d615c18305e78f3a7dfb2aa35eabfeb352d2010fd0` |
| shar274 | 42.864 | 264 | `5228bb748eb47976ea6674c6bbbebf140b4cd5d46593fd2f571f6571db702fb9` |
| VSRO274_Decompile | 62.969 | 393 | `790c098ccffe8e6aa0d3d9f1128553a7e6ac69a09e3624952ff6d2542926fbbd` |

Kökler `C:/Users/semih/Desktop/GitHub/decompile_server_files/{game274,shar274}` ve `C:/Users/semih/Desktop/GitHub/decompile_sro_client/VSRO274_Decompile`. Dosya adları ilgili ikilinin adresleridir. Kod alıntıları bağlantıdaki satırlardan aynen alınmıştır. Ghidra çıktısı sözde koddur. Yerel satırlar çalışma ağacına aittir. İnceleme sırasında commit edilmemiş değişiklikler vardı.

[Karşılaştırma dizini](v274-isaretler.csv) 267 modül ve işaret çifti içerir. 174.835 yazılmış işlev dosyasının bulunduğu üç dizinde metin sabiti içeren satırlar tarandı. SQL ve referans adları, AQ sınıfları, UIIT_STT ve UIIT_MSG gibi seçili aileler çıkarıldı. `SilkroadOnline, Common, ShareCode, JMX_CommonServers, JMX_ServerFramework, tools` altındaki 3.803 C/C++ kaynak, başlık ve SQL dosyasında büyük/küçük harf duyarsız alt dize araması yapıldı. Genel yardımcı adları ayıklandı.

CSV'de dosya ve satır örnek konumu, son sütun aynı modülde seçilen metin satırlarının sayısını gösterir. Bir sembolün farklı modüllerde bulunması normaldir. Liste eksik özellik sayısı değildir. Farklı isimle uygulanmış davranışlar, metinsiz kodlar, harici prosedürler ve Media kaynakları bu yöntemle kesinleştirilemez. Öncelikli akışlarda ayrıca işlev gövdeleri karşılaştırıldı. Tüm fonksiyonların birebir anlamsal eşlemesi yapılmadı. Bu çalışma statik analizdir. Kaynak yaması, DB değişikliği, derleme veya oyun testi yapılmadı.

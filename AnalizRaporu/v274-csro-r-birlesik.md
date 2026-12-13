# v274 ve CSRO-R • OldSro için birleşik iyileştirme raporu

13 Aralık 2026 · OldSro_Project `041c955` · Statik kaynak karşılaştırması

**İlk teslim için Rondo yetersizlik bildirimlerini öneriyorum.** Gereken miktarı istemci zaten hesaplıyor. Bu değişiklik mevcut simya penceresine eklenebilir. İlk ortak istemci–sunucu geliştirmesi için **parti başvurusu engeli** en iyi aday. İki sürümde de istemci yanıtı, GameServer sorguları ve ShardManager kaydı görülebiliyor.

v274 raporunun **11 ana başlığının tümü** için CSRO-R'da da en az bir karşılık bulundu. İki raporda ayrı anlatılmış olmaları sürüm farkı olduğunu göstermiyor. Buna karşılık CSRO-R tarafında özellikle mektup engeli, pet ekipmanı, evrim, web deposu ve ekonomi yönetimi için ek kod kanıtı var.

## 1. Uygulama sırası

Sıralama oyuncuya fayda, mevcut kodun yeniden kullanımı, dış bağımlılıklar ve kalıcı veri riski birlikte değerlendirilerek önerildi. Bir aşamadaki bağımsız işler ayrı yayımlanabilir. **Ortak** iki sürümde ilgili kod görüldüğünü, **CSRO-R** bu karşılaştırmada yalnız o sürümde doğrulandığını belirtir.

| Sıra | İyileştirme | Dayanak | OldSro'da başlangıç ve kabul ölçütü |
|---:|---|---|---|
| 1 | Rondo 01 ve 02 için ayrı yetersizlik mesajı | CSRO-R | `CIFAlchemyProcess::UpdateProcessableCount` ve `SendProcessRequest`. Boş hedefi, yanlış türü ve yetersiz miktarı ayır. Eksik miktarda istek çıkmamalı, tam miktarda üretim başlamalı. |
| 2 | Arkadaş, lonca ve takas isteklerini ayrı filtreleme | Ortak | `CIFChatModeViewer`, `CIFChatViewer`, `CNIFBlockWnd`. Takası kapatan oyuncuya fısıltı ve arkadaş isteği ulaşmalı. Genel engel önceliğini korumalı. |
| 3 | Salt okunur ekonomi raporları | CSRO-R | `AQ_Statistics::ReadRequest` ve `BuildDescription`. Önce yüksek artılı eşya ile pet sayısı. +7, +8, +9 örneklerinde doğrudan DB sayımıyla karşılaştır. |
| 4 | Kalıcı parti başvurusu engeli | Ortak | `CPartyManager::OnPartyMatchJoinRequest` ve `CNetProcessIn::OnPartyMatchJoinAnswer`. Engelli istek iletilmemeli, otomatik eşleşme sıradaki ilana geçmeli. |
| 5 | Kalıcı mektup engeli | CSRO-R | `CMessengerMgr::RequestSendMemo`, Shard `CMessenger::SendMemo`. Engeli çevrimdışı alıcı, grup mektubu ve yeniden girişte de denetle. |
| 6 | Referans verisi ve altın dağıtım ayarlarını doğrulama | Ortak meslek kontrolü, CSRO-R altın ayarı | Önce yalnız raporla. NULL satır okunmamalı. Eksik seviye ve hatalı ağırlık reddedilmeli. Mevcut geçerli ayar korunmalı. |
| 7 | İsim değişikliğinde tüketimi DB sonucuna bağlama | Ortak | `AQ_MutatedItem::OnComplete/OnFail` örneğini incele. İsim kullanımda ise eşya kalmalı. Tekrarlı başarılı sonuç yalnız bir tüketim üretmeli. |
| 8 | Simya oranı düzenleme ve geri alma | Ortak | `CEnchant_Reinforce::GetItemRatio/GetSuccessRatio`. Önce mevcut oranı salt okunur göster. Geri alma sonrası tüm GS örnekleri aynı eski değeri üretmeli. |
| 9 | Öğrenilen tarifler ve malzeme hataları | Ortak | `CMakeStuff_Compound::CheckMaterials/Execute`. Önce hata nedenlerini ayır. Sonra karaktere bağlı tarif kaydı ekle. Silinmiş tarif malzeme tüketmemeli. |
| 10 | Ekipman yükseltmede iptal, kırılma ve başarı ayrımı | Ortak | Normal güçlendirme ve yeni yükseltme sonuçlarını ayrı eşleştir. Seri, bağlama, kira ve seçenekler sonuçla tutarlı kalmalı. |
| 11 | Pet ekipmanı ve bütünlük denetimi | CSRO-R | `CharData::LoadStorage` ve `CGObjPC_COSManager`. Çanta ve ekipman listelerini ayır. Kopmada aynı eşya iki yerde görünmemeli. |
| 12 | Pet evrimi ve seviye aktarımı | CSRO-R | Önce 11. Kaynak, hedef, sahip ve tüketilecek eşyayı tek işlemde doğrula. Tekrarlanan yanıt ikinci aktarım üretmemeli. |
| 13 | Web mağazası teslimat geçmişi ve teslimat | CSRO-R | `AQ_StorageUpdater` ile oyun içi satın almayı koru. Önce geçmişi göster. İki oturum aynı teslimatı talep ettiğinde tek seri üretilmeli. |
| 14 | Hesaba bağlı meslek ve ayrı ticaret envanteri | Ortak | Klasik TriJob verisini koruyan isteğe bağlı tasarım. Aynı hesapta iki karakterin ilerlemesi ve normal envanterleri karışmamalı. |
| 15 | Devriye rotası, ticaret yatırımı ve ödül | Ortak | Önce 14. Rota ve süreç kimliğini kalıcılaştır. Yeniden başlatma sonrası aynı grup yeniden oluşmamalı ve tek ödül ödenmeli. |

**Yayın önerisi.** 1–3 mevcut arayüz ve raporlama işlerini iyileştirir. 4–5 için iki karakterli test ortamı ve DB şeması gerekir. 6–10'da yalnız kurulu sistemlere uyan kontroller önce alınmalı. 11–15 yeni içerik, servis veya ekonomi kararı gerektirir. Klasik oyun hedefi korunacaksa 14–15 varsayılan olarak kapalı tutulmalı.

## 2. İki sürümde ortak kodlar

Bağlantılar doğrudan ilgili Ghidra satırına gider. İ = istemci, G = GameServer, S = ShardManager. İlk sütundaki numaralar v274 raporundaki bölümlerdir. Ortaklık aynı veri düzeni, protokol veya hatasız uygulama anlamına gelmez.

| v274 bölümü | v274 kanıtı | CSRO-R kanıtı | Doğrulanan davranış |
|---|---|---|---|
| 1. Parti engeli | [İ 0x885990:68](../../decompile_sro_client/VSRO274_Decompile/functions/0x885990.c#L68) [G 0x454b30:55](../../decompile_server_files/game274/functions/0x454b30.c#L55) [S 0x6bc110:50](../../decompile_server_files/shar274/functions/0x6bc110.c#L50) | [İ 0x9240d0:68](../../decompile_sro_client/csro-r/SRO_Client/functions/0x9240d0.c#L68) [G 0x45b8d0:55](../../decompile_server_files/csro-r/SR_GameServer/functions/0x45b8d0.c#L55) [S 0x6da5c0:50](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x6da5c0.c#L50) | Engelli yanıtı, ayrı prosedür ve kayıt |
| 2. Sosyal filtre | [İ 0x7a5ab0:69](../../decompile_sro_client/VSRO274_Decompile/functions/0x7a5ab0.c#L69) | [İ 0x83ba80:69](../../decompile_sro_client/csro-r/SRO_Client/functions/0x83ba80.c#L69) | Arkadaş, lonca ve takas için altı ayrı komut seçimi |
| 3. Simya oranı | [S 0x495c20:153](../../decompile_server_files/shar274/functions/0x495c20.c#L153) [S 0x495a10:85](../../decompile_server_files/shar274/functions/0x495a10.c#L85) | [S 0x495270:157](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x495270.c#L157) [S 0x495060:83](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x495060.c#L83) | Düzenleme ve geri alma çağrıları |
| 4. Meslek verisi | [S 0x4c7490:44](../../decompile_server_files/shar274/functions/0x4c7490.c#L44) | [S 0x4c93e0:44](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x4c93e0.c#L44) | Seviye ve deneyim tutarlılığı, aynı NULL riski |
| 5. İsim değişikliği | [G 0x43c070:53](../../decompile_server_files/game274/functions/0x43c070.c#L53) [G 0x5089f0:36](../../decompile_server_files/game274/functions/0x5089f0.c#L36) | [G 0x43dd50:53](../../decompile_server_files/csro-r/SR_GameServer/functions/0x43dd50.c#L53) [G 0x517d10:38](../../decompile_server_files/csro-r/SR_GameServer/functions/0x517d10.c#L38) | Özel isim sorgusu ve DB sonucu ayrımı |
| 6. Tarifler | [G 0x460ae0:86](../../decompile_server_files/game274/functions/0x460ae0.c#L86) [İ 0x89d480:79](../../decompile_sro_client/VSRO274_Decompile/functions/0x89d480.c#L79) | [G 0x465f10:86](../../decompile_server_files/csro-r/SR_GameServer/functions/0x465f10.c#L86) [İ 0x93c8a0:79](../../decompile_sro_client/csro-r/SRO_Client/functions/0x93c8a0.c#L79) | Öğrenme ve silme sorguları, öğrenme onayı |
| 7. Yükseltme | [G 0x43d5d0:45](../../decompile_server_files/game274/functions/0x43d5d0.c#L45) [İ 0x54a9b0:49](../../decompile_sro_client/VSRO274_Decompile/functions/0x54a9b0.c#L49) | [G 0x43f2b0:45](../../decompile_server_files/csro-r/SR_GameServer/functions/0x43f2b0.c#L45) [İ 0x5c51c0:49](../../decompile_sro_client/csro-r/SRO_Client/functions/0x5c51c0.c#L49) | Ayrı yükseltme sorgusu ve kırılma mesajı |
| 8. Meslek | [S 0x4933b0:43](../../decompile_server_files/shar274/functions/0x4933b0.c#L43) [G 0x445b70:55](../../decompile_server_files/game274/functions/0x445b70.c#L55) | [S 0x490220:43](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x490220.c#L43) [G 0x44ba80:55](../../decompile_server_files/csro-r/SR_GameServer/functions/0x44ba80.c#L55) | Hesap seçimi ve karakter ilerlemesi |
| 9. Ticaret envanteri | [G 0x443380:149](../../decompile_server_files/game274/functions/0x443380.c#L149) [G 0x443380:155](../../decompile_server_files/game274/functions/0x443380.c#L155) | [G 0x449840:149](../../decompile_server_files/csro-r/SR_GameServer/functions/0x449840.c#L149) [G 0x449840:155](../../decompile_server_files/csro-r/SR_GameServer/functions/0x449840.c#L155) | Ticaret çantası ve ekipman slotları ayrı |
| 10. Yatırım | [S 0x479aa0:42](../../decompile_server_files/shar274/functions/0x479aa0.c#L42) [G 0x455fd0:96](../../decompile_server_files/game274/functions/0x455fd0.c#L96) | [S 0x475f60:42](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x475f60.c#L42) [G 0x45ccf0:96](../../decompile_server_files/csro-r/SR_GameServer/functions/0x45ccf0.c#L96) | Yatırım ve ödül sorguları ayrı |
| 11. Devriye | [G 0x43f350:19](../../decompile_server_files/game274/functions/0x43f350.c#L19) [G 0x43f350:29](../../decompile_server_files/game274/functions/0x43f350.c#L29) | [G 0x441090:19](../../decompile_server_files/csro-r/SR_GameServer/functions/0x441090.c#L19) [G 0x441090:29](../../decompile_server_files/csro-r/SR_GameServer/functions/0x441090.c#L29) | Rota konumunu ekleme ve silme |

**İki raporu birlikte okuyunca değişen sonuç.** Tarif öğrenme ve silme CSRO-R'a özgü görünüyordu. v274 GameServer'da da aynı sorgu seçimi var. İki sürümde 1, 2, 5 öğrenmeye, 3 silmeye gidiyor. Bunlar işlevin iç seçimleri. Ağ komutu olarak kullanılmamalı.

[G 0x460ae0:82](../../decompile_server_files/game274/functions/0x460ae0.c#L82)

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

**Doğrudan taşınmaması gereken kod.** İki ShardManager çıktısında da boş seviye satırı kaydedildikten sonra aynı adres yeniden okunuyor. Aşağıda CSRO-R kesiti var. Yerel doğrulayıcıda hata raporundan sonra satırı işlemeyi bırakmak gerekir.

[S 0x4c93e0:44](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x4c93e0.c#L44)

```c
    iVar3 = *(int *)(iVar2 + 0x10);
    if (iVar3 == 0) {
      FUN_0071e030(0x2000000,"[%s] pJobLevel is NULL!!",
                   "CRefDataManager::_CheckRefTradeConflict_JobLevel");
      uVar5 = 0;
    }
    if (*(char *)(iVar3 + 1) != cVar4) {
      FUN_0071e030(0x2000000,"[%s] Invalid Level!! (%u)",
```

## 3. Sürümler arasında farklı görünen noktalar

### CSRO-R'da ek kanıt bulunan özellikler

| Alan | CSRO-R kaynakları | Kapsam ve sınır |
|---|---|---|
| Rondo | [İ 0x7b8e50:101](../../decompile_sro_client/csro-r/SRO_Client/functions/0x7b8e50.c#L101) [İ 0x7b8e50:121](../../decompile_sro_client/csro-r/SRO_Client/functions/0x7b8e50.c#L121) | İki ayrı yetersizlik metni var. OldSro zaten miktar hesaplıyor. |
| Mektup engeli | [İ 0x93ec20:116](../../decompile_sro_client/csro-r/SRO_Client/functions/0x93ec20.c#L116) [G 0x406250:66](../../decompile_server_files/csro-r/SR_GameServer/functions/0x406250.c#L66) [G 0x406250:80](../../decompile_server_files/csro-r/SR_GameServer/functions/0x406250.c#L80) [S 0x6e0e10:50](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x6e0e10.c#L50) | Engelleme ve kaldırma kayıtları var. 0xa009 istemci hata dalı. |
| Ekonomi | [S 0x48dfb0:221](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x48dfb0.c#L221) [S 0x48dfb0:281](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x48dfb0.c#L281) [S 0x48dfb0:356](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x48dfb0.c#L356) | Yüksek artılı eşya, pet ve sunucular arası Gacha sorguları var. |
| Altın ayarı | [S 0x712630:19](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x712630.c#L19) [S 0x49d8c0:1946](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x49d8c0.c#L1946) [S 0x48cd70:48](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x48cd70.c#L48) | On ağırlık toplamı, ayar ve birikmiş altın yazımı. Satır kapsamı doğrulanmadan yazma etkinleştirilmemeli. |
| Pet ekipmanı | [G 0x449840:161](../../decompile_server_files/csro-r/SR_GameServer/functions/0x449840.c#L161) [G 0x44e180:107](../../decompile_server_files/csro-r/SR_GameServer/functions/0x44e180.c#L107) [G 0x55c470:215](../../decompile_server_files/csro-r/SR_GameServer/functions/0x55c470.c#L215) | Ticaret envanterlerinden sonra pet ekipmanı için ek sorgu ve taşıma kontrolü var. |
| Pet gelişimi | [İ 0x535a70:53](../../decompile_sro_client/csro-r/SRO_Client/functions/0x535a70.c#L53) [G 0x44d2f0:72](../../decompile_server_files/csro-r/SR_GameServer/functions/0x44d2f0.c#L72) [G 0x44d2f0:88](../../decompile_server_files/csro-r/SR_GameServer/functions/0x44d2f0.c#L88) | Evrim ve seviye aktarımı ayrı. DB işlem bütünlüğü bilinmiyor. |
| Web deposu | [S 0x40cd80:279](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x40cd80.c#L279) [S 0x492870:50](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x492870.c#L50) [G 0x444ab0:44](../../decompile_server_files/csro-r/SR_GameServer/functions/0x444ab0.c#L44) [G 0x444740:53](../../decompile_server_files/csro-r/SR_GameServer/functions/0x444740.c#L53) | Yenileme, sayfa/indeks seçimi ve geçmiş. Salt okunur başlangıç uygun. |
| Eşya kuralları | [S 0x6b7f10:46](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x6b7f10.c#L46) [S 0x6b8180:46](../../decompile_server_files/csro-r/SR_ShardManager/functions/0x6b8180.c#L46) | Yalnız `_RefNonSplitItem` ve `_RefReinforceLimitDegree` kayıt adları doğrulandı. Etkin kural sayılmadı. |

### v274'te ek kanıt bulunan noktalar

İki CSV'nin yalnız v274 tarafında kalan 11 benzersiz adı dört gruba ayrılıyor. Bunların çoğu arayüz metni. Tam bir etkinlik sisteminin diğer sürümde bulunmadığı sonucuna varılamaz.

| Grup | v274 kanıtı | Karar |
|---|---|---|
| Meslek uyumsuzluğu mesajları | [İ 0x81b8a0:68](../../decompile_sro_client/VSRO274_Decompile/functions/0x81b8a0.c#L68) [İ 0x820660:47](../../decompile_sro_client/VSRO274_Decompile/functions/0x820660.c#L47) [İ 0x81df30:46](../../decompile_sro_client/VSRO274_Decompile/functions/0x81df30.c#L46) [İ 0x81a6d0:135](../../decompile_sro_client/VSRO274_Decompile/functions/0x81a6d0.c#L135) | Takas, koruyucu, lonca ve parti için ayrı uyarılar. 14. sıradaki meslek sistemi seçilirse değerlendir. |
| Halloween bildirimleri | [İ 0x89f2a0:111](../../decompile_sro_client/VSRO274_Decompile/functions/0x89f2a0.c#L111) [İ 0x89f2a0:128](../../decompile_sro_client/VSRO274_Decompile/functions/0x89f2a0.c#L128) [İ 0x89f2a0:131](../../decompile_sro_client/VSRO274_Decompile/functions/0x89f2a0.c#L131) [İ 0x89f5d0:125](../../decompile_sro_client/VSRO274_Decompile/functions/0x89f5d0.c#L125) | Dört ek mesaj. Hedef seçilmedi mesajı CSRO-R'da da var [İ 0x65e3a0:24](../../decompile_sro_client/csro-r/SRO_Client/functions/0x65e3a0.c#L24). |
| Ücretsiz zindan bileti ve etkinlik lambası | [İ 0x88c8c0:503](../../decompile_sro_client/VSRO274_Decompile/functions/0x88c8c0.c#L503) [İ 0x7fe840:947](../../decompile_sro_client/VSRO274_Decompile/functions/0x7fe840.c#L947) | İki ek metin. Bilet ekleme çağrısı iki GS'de de var [G 0x4b1c20:44](../../decompile_server_files/game274/functions/0x4b1c20.c#L44) [G 0x4bb750:44](../../decompile_server_files/csro-r/SR_GameServer/functions/0x4bb750.c#L44). |
| Etkinlik sorgu adı | [G 0x4591d0:20](../../decompile_server_files/game274/functions/0x4591d0.c#L20) | `AQ_EventDataManager` adı tek başına davranışı belirlemez. Aktif etkinlik ihtiyacı olmadan ertelenmeli. |

### Karşılaştırılamayan veya zaten bulunan işlevler

- **AgentServer** yalnız CSRO-R raporunun kapsamında. [A 0x403570:40](../../decompile_server_files/csro-r/AgentServer/functions/0x403570.c#L40) toplu iletim kontrolü ve [A 0x4015e0:29](../../decompile_server_files/csro-r/AgentServer/functions/0x4015e0.c#L29) sayaç kayıtları OldSro ile örtüşüyor. [A 0x40e410:22](../../decompile_server_files/csro-r/AgentServer/functions/0x40e410.c#L22) harici bağımlılığın varlığını gösteriyor. Etkin olduğu doğrulanmadı. v274 AgentServer incelenmediği için sürüm farkı olarak sayılmadı.
- **Gold Time, başka sunucu deposu ve koleksiyon defteri** için OldSro'da karşılık var. Farklı metinler nedeniyle yeniden geliştirme önerilmedi.

## 4. İlk uygulamada korunacak sözleşmeler

1. **Rondo.** [Mevcut hesap](../SilkroadOnline/Client/client/Windows/CIFAlchemyProcess.cpp#L161) ile [gönderim](../SilkroadOnline/Client/client/Windows/CIFAlchemyProcess.cpp#L343) arasında, bekleme durumuna geçmeden uyar. Kısmi üretimi engelleme. Media metinleri eksikse önce kaynakları tamamla.
2. **Parti.** [Gönderici](../SilkroadOnline/Client/client/Core/InterfaceNetSender.cpp#L456) 0x706D ile DWORD kayıt kimliği gönderiyor. [GS yanıtı](../SilkroadOnline/Server/SR_GameServer/Party.cpp#L691) 0xB06D içinde bir bayt tür ve iki bayt sonuç yazıyor. [İstemci](../SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp#L3663) otomatik kuyruğu 0 ve 2 ile ilerletiyor. Yanıt 3 için sunucudaki kararı ve kuyruk devamını birlikte ekle. DB işlem türleri 3/4 ayrı değerlerdir.
3. **Mektup.** [GS gönderimi](../SilkroadOnline/Server/SR_GameServer/MessengerMgr.cpp#L790) ve [Shard yazımı](../SilkroadOnline/Server/SR_ShardManager/Messenger.cpp#L359) arasında alıcının listesini kontrol et. İstek sahibi çıkıp yeniden girdiyse eski sonucu yeni oturuma uygulama.
4. **Ekonomi ve eşya.** Kaynak ve hedefin ilk durumunu kaydet. Ara adımda başarısızlık, bağlantı kopması ve aynı sonuç bildiriminin yeniden gelmesi ayrı denenmeli. İkinci teslimat veya ödeme oluşmamalı.

## 5. Kaynaklar ve doğrulama sınırı

[v274 raporu](v274-karsilastirma.md) · [CSRO-R raporu](csro-r-karsilastirma.md) · [v274 dizini](v274-isaretler.csv) · [CSRO-R dizini](csro-r-isaretler.csv)

| Ölçü | v274 | CSRO-R |
|---|---:|---:|
| Rapordaki modül sayısı | 3 | 4 |
| CSV'deki modül ve ad çiftleri | 267 | 422 |
| Modül tekrarları çıkarılmış benzersiz ad | 224 | 369 |
| Yalnız ilgili CSV'de yer alan ad | 11 | 156 |

**213 ortak ad** birebir yazım eşleşmesiyle hesaplandı. CSRO-R raporundaki 256 ortak satır aynı adın farklı modüllerdeki tekrarlarını içerir. Bu sayılar özellik adedi değildir. Örneğin v274 CSV'sinde görünmeyen tarif sorgusu doğrudan işlev gövdesinde doğrulandı. Tarama kapsamları farklı olduğu için tek tarafta bulunan işaretler diğer sürümde kesin yokluk göstermez.

Bu çalışma iki raporu, CSV'leri ve seçilen kod yollarını birleştirir. Tam ikili eşdeğerliği, DB prosedür gövdeleri ve Media içerikleri doğrulanmadı. Önerilen testler kabul koşullarıdır. Kaynak kod değişikliği, derleme ve canlı test yapılmadı.

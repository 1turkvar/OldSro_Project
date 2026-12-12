# BR80 ve OldSro klasik pelerin karşılaştırması

12 Aralık 2026 · Kaynak ve Ghidra çıktıları üzerinden statik inceleme

**Sonuç** — Slot 8 üzerinden ekipman değişimi, 10 saniyelik bekleme, sarı çubuğun rengi ve küçülme hızı örtüşüyor. Önceki incelemede açık kalan takma süresi ortak zamanlayıcıdan doğrulandı. Kullanıcı çalışan sürümde temel akışın düzgün göründüğünü bildirdi. İki istemcili canlı test ve paket kaydı bu incelemede yapılmadı.

## Doğrulanan eşleşmeler

| İşlem | BR80 | OldSro |
|---|---|---|
| Pelerin seçimi | İki karakterin de 8. slotu okunuyor. İsim yardımcısı eşya kodunda `VOUCHER_A` ve `VOUCHER_B` arıyor. [Slot](../../../decompile_server_files/br_80/SR_GameServer/functions/0x4620c0.c#L161) · [İsim](../../../decompile_server_files/br_80/SR_GameServer/functions/0x461dc0.c#L37) | Sağ tıklama ekipman isteğini başlatıyor. Oyun sunucusu slot 8'den takımı belirliyor. [İstemci](../../SilkroadOnline/Client/client/Controls/CIFSlotWithHelp.cpp#L3105) · [Sunucu](../../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L919) |
| Bekleme | Takma ve çıkarma aynı zamanlayıcıyı çağırıyor. `0x41200000` tek duyarlıklı kayan nokta olarak `10.0`. İki yol da `0x3041` yayımlayıp `0x189B` döndürüyor. [Takma](../../../decompile_server_files/br_80/SR_GameServer/functions/0x519150.c#L64) · [Çıkarma](../../../decompile_server_files/br_80/SR_GameServer/functions/0x519360.c#L68) · [Zamanlayıcı](../../../decompile_server_files/br_80/SR_GameServer/functions/0x4d6d80.c#L21) | `SendJobSuitChange` taşıma isteğini saklıyor. `SetStateByte13` 10 saniyeyi başlatıyor. Süre sonunda `ApplyJobEquipMove` eşyayı taşıyor. [Başlangıç](../../SilkroadOnline/Server/SR_GameServer/GObjPC_StorageManipulator.cpp#L146) · [Süre](../../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L3077) · [Tamamlama](../../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L10444) |
| Baş üstü çubuk | Renk `0xFFFFEE1F`, her 100 ms için küçülme 0,48 piksel. [Çizim](../../../decompile_sro_client/BR_80/SRO_Client/functions/0x8dcd70.c#L57) | Aynı renk ve hız. 10 saniyede başlangıç genişliği 48 piksel. [Sabitler](../../SilkroadOnline/Client/client/Entity/CICUser.cpp#L85) · [Çizim](../../SilkroadOnline/Client/client/Entity/CICUser.cpp#L371) |
| Ekipman görünümü | İstemci `0xB034`, `0x3038`, `0x3039`, `0x3041`, `0x3042` işleyicilerini kaydediyor. [Tablo](../../../decompile_sro_client/BR_80/SRO_Client/functions/0x7a2900.c#L257) · [Sunucu](../../../decompile_server_files/br_80/SR_GameServer/functions/0x4dfd70.c#L112) | Takma ve çıkarma bildirimleri karakteri ve ekipman önizlemesini güncelliyor. [İstemci](../../SilkroadOnline/Client/client/Network/NetProcessInObject.cpp#L1318) |

## Davranış ve protokol farkları

- **Çift tıklama.** BR80'de bekleyen işlem sırasında depolama işleyicisine ulaşan yeni istek beklemeyi iptal edip `0x180E` döndürüyor. OldSro aynı kaynak ve hedefe tekrarlanan pelerin isteğini yok sayarak çubuğu koruyor. Bu davranışın korunmasını öneriyorum. [BR80](../../../decompile_server_files/br_80/SR_GameServer/functions/0x504af0.c#L118) · [OldSro](../../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp#L2791)
- **İptal paketi.** BR80 `0x3042` gövdesinde GID için tek yazma çağrısı görülüyor. OldSro GID ve bir tür baytı yazıyor. İstemci iki alanı da okuyor. BR80 tablosunda iptal hedefi `LAB_007b3410` olarak görünüyor. Kesin BR80 paket uzunluğu canlı kayıt gerektiriyor. [BR80](../../../decompile_server_files/br_80/SR_GameServer/functions/0x4d6d80.c#L32) · [OldSro yazıcı](../../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L3091) · [Okuyucu](../../SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp#L3316)
- **Takım bildirimi.** OldSro başarılı depolama işleminden sonra değişen takımı `0xB516` ile yayınlıyor ve girişte slot 8'den geri yüklüyor. BR80 istemci, GameServer, AgentServer ve ShardManager C gövdelerinde `0x7516` ve `0xB516` sabitlerine doğrudan eşleşme bulunmadı. Dolaylı çağrılar açık. [Giriş](../../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L4245) · [Yayın](../../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L10581)
- **Renk ve model.** OldSro A–E renklerini sırasıyla `3, 4, 1, 2, 5` takımlarına bağlıyor. ETC 3721–3725 için karakter cinsiyetine göre CH modeli kullanıyor. İstemci farklı renkleri ve sarı–sarı çiftini rakip sayıyor. Sunucunun `CanDamageByAbnormal` kontrolünde parti istisnası var. BR80'in tüm renk ve parti kuralları doğrulanamadı. [Eşleme](../../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L10552) · [Model](../../SilkroadOnline/Client/client/Objects/CObjItem.cpp#L75) · [İstemci](../../SilkroadOnline/Client/client/Entity/CICUser.cpp#L922) · [Sunucu](../../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L7452)

## Canlı kontrolde öncelik

Uzak karakter görüş alanından çıktıktan sonra gelen iptal bildirimi, `GetGidObject` `NULL` döndürdüğünde güvenle atlanır. Bu durumun iki istemciyle canlı doğrulaması bekliyor. [Nesne araması](../../SilkroadOnline/Client/client/Core/CIGIDObject.cpp#L185) · [İptal](../../SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp#L3324)

Ardından sarı–sarı, aynı renk ve farklı renk çiftleriyle parti içinde ve dışında hedef seçimi ile hasar sonucu karşılaştırılmalı. Son olarak pelerin takılıyken yeniden girişte model ve takımın iki oyuncuda da eşleştiği gözlenmeli.

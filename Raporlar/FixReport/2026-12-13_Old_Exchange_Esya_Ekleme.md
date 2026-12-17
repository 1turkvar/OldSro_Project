# Old Exchange eşya ekleme

**Tarih** 13 Aralık 2026.

## Kaynak bulguları ve denenen değişiklikler

- `CIFExchange::DefaultReject` envanterden bırakılan eşyayı mağaza tipi geçici kutu ve otomatik Enter üzerinden gönderiyordu. Eski pencere artık açık oturum, her iki tarafın kilidi, kaynak kontrol türü, envanter yuvası, eşya kimliği ve takas iznini doğrulayıp mevcut `SendItemMovePacket` akışını doğrudan çağırıyor. İstemci `0x7034` için işlem `4` ve kaynak envanter yuvasını yazıyor. GameServer mevcut `StorageOp_TradeAddItem` denetimlerini uyguluyor. [CIFExchange.cpp](../SilkroadOnline/Client/client/Windows/CIFExchange.cpp) · [İşlem biçimi](../SilkroadOnline/Client/client/Gameplay/SItemOperation.cpp) · [GameServer işleyicisi](../SilkroadOnline/Server/SR_GameServer/GObjPC_StorageManipulator.cpp).
- `ifexchange.txt` içindeki `100–111` karşı teklif, `200–211` kendi teklif grubudur. Yerel diziler ve `0x308C` liste ayrımı bu eşlemeye bağlandı. `0x3087` tamamlamasında envantere eklenen eşya karşı listeden, düşülen eşya kendi listeden okunuyor. Envanter sınırı dışındaki yuva kilitlenmiyor. [CIFExchange.h](../SilkroadOnline/Client/client/Windows/CIFExchange.h) · [İstemci ağ işleyicisi](../SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp).
- Compact pencere, modern önizleme ve log süslerini gizliyor. Alt çerçeve genişlikleri eski Media düzeniyle eşlendi. Confirm ve Cancel konumlarına pencerenin ekran başlangıç noktası ekleniyor. [CIFExchange.cpp](../SilkroadOnline/Client/client/Windows/CIFExchange.cpp).
- İlk canlı denemede iki karakterin giriş ve Exchange açılış kayıtları geldi. Fareyle bırakma sonrasında eşya ekleme olayı oluşmadı. Genel eşya taşıma kodu ilk tıklamanın bırakılmasını bekliyordu. Old Exchange için çanta yuvasından sol tuşa basıldığı anda taşıma başlatılıyor. Çanta yuvasında bırakılırsa eşya iki tıklamalı kullanım için imleçte kalıyor. Exchange üzerinde bırakılırsa fare olayının koordinatlarıyla hedef doğrulanıyor. Diğer alanlarda basılı sürükleme iptal ediliyor. [CIFSlotWithHelp.cpp](../SilkroadOnline/Client/client/Controls/CIFSlotWithHelp.cpp).

## Derleme ve dağıtım

- VC++ 2005 SP1 x86 ile `toolchain\ninja\ninja.exe -f build\fast\build.ninja -j 12 client` başarılı. `_i64tow` için mevcut `C4996` uyarısı görüldü.
- `BinOut/Client_Bin/sro_client.exe` ve eşleşen PDB aktarıldı. Basılı sürüklemeyi içeren son istemcinin SHA-256 özeti `C8AA887CC345631034DA2819C7F7C27A1F4546EB74700C090596FEBBE1C16A01`.
- 24 Media yuva kimliği ve iki modun eşya ekleme dalı kaynak düzeyinde doğrulandı. `bOldExchange=false` mevcut mağaza tipi iletişim kutusu yolunu kullanıyor. Yeni mod için canlı test yapılmadı.

## Canlı sonuç

İkinci derlemede iki karakter de giriş yaptı ve Exchange 07:48:58’de açıldı. Kullanıcı alt teklif yuvasının eşyayı yine kabul etmediğini bildirdi. SQL’de eşya ekleme olayı `54` veya eşya aktarım olayları `57/58` oluşmadı. Yüzük (`ID64 24`) 1TurkVar’ın 31. yuvasında kaldı. Takas 07:50:02’de iptal edildi. Kesin kök neden henüz doğrulanmadı ve çalışma [TodoList](../ToDoList.md) dosyasında açık bırakıldı.

## BR80 karşılaştırması ve takip düzeltmesi

- BR80 `0x704D30` envanter türü `0x46` ile eşyanın takas iznini denetler ve `0x5E9380` üzerinden eşya onay akışına geçer. `0x6EA610`, hedef `0x1A` için `0x7034` işlem `4` ve çanta indeksi artı `13` kullanır. `0x7B1820`, `0x308C` listesini oyuncu kimliğine göre ayırır ve kendi listesindeki kaynak çanta yuvalarını kilitler. [Bırakma](../../decompile_sro_client/BR_80/SRO_Client/functions/0x704d30.c#L20) · [İstek](../../decompile_sro_client/BR_80/SRO_Client/functions/0x6ea610.c#L265) · [Liste](../../decompile_sro_client/BR_80/SRO_Client/functions/0x7b1820.c#L31)
- OldSro klasik bırakma hedefini hem basılı sürüklemede hem iki tıklamalı taşımada fare bırakma anında bulur. `CIFExchange::DefaultReject` mevcut izin kontrolünü uygular ve hedefi Exchange alanı olarak gönderir. [Bırakma](../SilkroadOnline/Client/client/Controls/CIFSlotWithHelp.cpp#L5718) · [Teklif](../SilkroadOnline/Client/client/Windows/CIFExchange.cpp#L236)
- `ApplyItemMove`, başarılı `0xB034` işlem `4` yanıtındaki teklif indeksini kullanıp eşyayı kendi tarafına yerleştirir ve kaynak çanta yuvasını kilitler. `0x308C` tam listeyi işlemeye devam eder. İstek kabul edilmeden önce eşya hareketi bekleme kilidi kurulmaz. İstemci logunda `Offer requested` ve `Offer accepted` kayıtları gönderimi ve sonucu ayırır. GameServer işlem biçimi ve takas izni kontrolleri aynıdır. Önceki SQL kaydında isteğin nerede durduğu bilinmiyor. [İstek gönderimi](../SilkroadOnline/Client/client/Windows/CGInterface.cpp#L5223) · [Başarı yanıtı](../SilkroadOnline/Client/client/Network/NetProcessInInner.cpp#L2064)

Takip derlemesi `toolchain\ninja\ninja.exe -f build\fast\build.ninja client` ile tamamlandı. EXE ve PDB BinOut’a kopyalanıp SHA-256 ile doğrulandı. İstemci EXE özeti `9C4519D944267AC5BD5BDA43200BE4370CA01462BC9E314A3DCB24A7D4376D73`. Canlı teklif doğrulaması bekliyor.

## Teklif tanılama kayıtları

08:03:54–08:04:38 arasındaki 12 teklifin gönderim kaydı var. Her isteği `OnItemMoveResult` hata dalındaki genel başarısızlık kaydı izledi. Başarı kaydı oluşmadı. Sayısal hata önceki derlemede loglanmıyordu.

Tanılama derlemesi klasik Exchange oturumu açıkken `0x7034` için işlem, kaynak yuva ve yük boyutunu, `0xB034` için ham sonuç ve hata kodunu, `0x308C` için liste sahibini ve yuvaları kaydeder. Bu ayrım mevcut GameServer ikilisi ile yeniden denemede kullanılabilir.

## 0x182D kök nedeni

08:08:17–08:08:28 arasındaki yedi `0x7034` işlem `4` isteği, `0xB034` sonucunda `0x182D` ile reddedildi. `SetTradeID` oturum açarken ceza düşüşü korumasını envantere uygular. `AddTradeItem` bu ortak kilidi ikinci kez teklif kontrolünde kullanınca ilk eşya da reddediliyordu. [SetTradeID](../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L6919) · [AddTradeItem](../SilkroadOnline/Server/SR_GameServer/TradeMgr.cpp#L931)

BR80 `0x4782A0`, `0x4767E0` ile teklif tarafının eşya kimliklerini tarar. OldSro aynı ret kodunu yalnızca `HasItem` eşleşmesinde döndürür. Takas izni, çanta kapasitesi ve ceza düşüşü koruması mevcut yollardan uygulanır. [BR80 eşya ekleme](../../decompile_server_files/br_80/SR_GameServer/functions/0x4782a0.c#L62) · [BR80 teklif listesi](../../decompile_server_files/br_80/SR_GameServer/functions/0x4767e0.c#L14)

`gameserver` hedefi FAST Ninja ile tamamlandı. BinOut EXE ve PDB özetleri derleme çıktılarıyla eşleşti. Yeni GameServer 08:13:28’de başarılı açılış bildirdi.

## Canlı teklif doğrulaması

08:14:40.277’de `0xB034` işlem `0x04` için `result=1` döndü. İstemci `Offer accepted: inventory=31 offer=0` kaydını yazdı. `0x308C` listesinde `ref=14661` iki tarafta da geçerli göründü. Kullanıcı eşyanın teklif yuvasına eklendiğini doğruladı. Tam takas sonrası SQL sahipliği bu kontrolde incelenmedi.

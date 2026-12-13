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

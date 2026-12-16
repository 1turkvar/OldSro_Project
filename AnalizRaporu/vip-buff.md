# VIP Buff · 16 Aralık 2026

[Kaynak rehberin ilk gönderisi](https://www.srolobby.com/konular/silkroad-online-vip-buff-sistemi.2653/) Silk harcamasına göre altı kademe tarif ediyor. Sayfanın doğrudan açılışı doğrulama ekranı verdi. Arama dizinindeki ilk gönderiyi [SroArena rehberiyle](https://www.sroarena.com/threads/silkroad-online-vip-buff-sistemi-vip-buff-system.278/) karşılaştırdım. Üç aylık devam koşulu hakkındaki yorumlar tutarlı değil. Bu uygulamada SQL Server'ın yerel takvim ayı kullanılır. Ay değişince geçmiş ay hesaba girmez.

| Kademe | Harcanan Silk | İsabet | HP ve MP | İki hasar türü | İki emilim türü | Savuşturma | Hız | Berserk olasılığı |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Iron | 1–99 | – | – | – | – | – | – | – |
| Bronze | 100–299 | %5 | %5 | – | – | – | – | – |
| Silver | 300–999 | %10 | %5 | – | – | – | – | – |
| Gold | 1.000–4.999 | %10 | – | %10 | %5 | – | – | – |
| Platinum | 5.000 ve üstü | %10 | – | %10 | %10 | %10 | %5 | – |
| VIP | Platinum içinde ilk 10 | %10 | – | %20 | %10 | %10 | %10 | %10 |

Yalnız etkin satır uygulanır. Eşit harcamalarda küçük JID önce gelir. Berserk artışı göreli hesaplanır. Örneğin %8 olasılık %8,8 olur. Partinin ortak zarında ek aralıktan yalnız VIP üyeler yararlanır.

## Decompile bulguları

- TRSRO `by_chunk/chunk_0123.c:7816` içindeki `FUN_009e0310` beş sunucu kullanıcı sınıfını metne çeviriyor. Bunları altı harcama kademesine eşlemek için kanıt yok. `chunk_0091.c:7694` süre sınırı uyarısı, `chunk_0132.c:13193` endofvip kaydı, `chunk_0163.c:10114` 0x1C46 uyuşmazlık mesajı içeriyor.
- CSRO-R istemci `0x71e5d0.c` Gift Silk metnini, `0x816590.c:261` premium eşya kategorisini kullanıyor. GameServer `0x55f4e0.c:28` kayıtlı SilkShop arıyor ve başarı halinde satın alma yoluna geçiyor. ShardManager `0x4ab140.c` fiyat verisini denetliyor. Bu parçalar ve AgentServer taraması özgün VIP hesap formülünü, ikonlarını ve paketini doğrulamadı.
- [OldSro ödeme prosedürü](../SilkroadOnline/Server/SilkPayment/Account.sql) bakiyeyi ve satış kaydını aynı işlemde güncelliyor. [Shard ödeme çağrısı](../SilkroadOnline/Server/SilkPayment/Shard.sql) ShardID olarak 0 gönderiyor. Bu nedenle JID bazında yalnız bu shard değerindeki Silk_Own toplanır. Gift, puan ve yüklenen bakiye sayılmaz. Birden fazla gerçek shard aynı 0 değerini kullanırsa bu kayıtlar birbirinden ayrılamaz.

## Uygulama ve test

[Sunucu](../SilkroadOnline/Server/SR_GameServer/VipBuffManager.inl) oyuncu varken 30 saniyede bir tek asenkron sorgu çalıştırır. Son başarılı sonuç 120 saniyeyi aşarsa bonus temizlenir. Karakter, oyun nesnesi ve hesap kimliği kontrol edilir. Parametreler 3–4, 9, 11, 23–24, 128–131, 174–177 aralıklarında ayrı kaynakla uygulanır. [Formulae.cpp](../SilkroadOnline/Server/SR_GameServer/Formulae.cpp) gerçek hasarı hesaplar. Karakter ekranında ham silah değerinin aynı kalması tek başına hata kanıtı değildir.

[Ortak sözleşme](../SilkroadOnline/VipBuff.h) projeye özel 0x36EA mesajı kullanır. Sunucudan istemciye DWORD GID ve BYTE kademe gider. İstemciden kademe isteği alınmaz. [Madalya](../SilkroadOnline/Client/client/Entity/CICUser.cpp) oyuncu adının yanında çizilir. Normal görünümde Iron yalnız madalya, üst kademeler ayrıca ad etiketi alır. [Buff satırı](../SilkroadOnline/Client/client/Windows/CIFMagicStateBoard.cpp) Bronze ve üzerinde cap göstergesinin arkasına madalya ve bonus açıklaması koyar. Ortak görsel yerel honor_medals.ddj dosyasıdır.

- İstemci ve GameServer birlikte güncellenir. Mevcut satış tablosu için GameServer SQL hesabına okuma erişimi gerekir. Yeni tablo veya prosedür gerekmez. [Inspect.sql](../SilkroadOnline/Server/VipBuff/Inspect.sql) salt okunur denetimdir.
- [RequireVipMacro](../SilkroadOnline/VipBuff.h) varsayılan olarak kapalıdır. Mevcut makro erişimini korur. Açılırsa iki hedef tekrar derlenir. Auto-Skill için Gold, Auto-Hunt için Platinum gerekir. Potion etkilenmez.
- Gateway doluluk politikasına ve Item Mall satış yetkilerine dokunulmadı. Rehberdeki öncelikli giriş ve özel katalog bu sürümde yok.
- [VIP testleri](../tools/tests/VipBuff.ps1) gerçek Apply ve paket okuma kodunu taklit nesnelerle çalıştırır. [SQL testi](../tools/tests/VipSales.sql) geçici verilerle ay sınırı, eşitlik, shard, Gift ve JID toplamını denetler. [Görünürlük](../tools/tests/TitleVisibility.ps1) Hwan ve Achievement etkileşimini kapsar.
- Canlı kontrolde Inspect.sql sonucunu GameServer ve istemci VIP loglarıyla karşılaştır. İkinci karakterle görüş alanına girip çık, ışınlan, ünvanı değiştir. Aynı kademede iki yenileme sonrasında değerler artmamalı. Silver → Gold geçişinde HP ve MP bonusu kalkmalı. Etkin kademeyi gerçek para harcamadan sınamak için ayrı test veritabanı kullan.

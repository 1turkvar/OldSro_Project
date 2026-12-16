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

[Ortak sözleşme](../SilkroadOnline/VipBuff.h) projeye özel 0x36EA mesajı kullanır. Sunucudan istemciye DWORD GID ve BYTE kademe gider. İstemciden kademe isteği alınmaz. [Madalya](../SilkroadOnline/Client/client/Entity/CICUser.cpp) oyuncu adının yanında çizilir. Tüm kademelerde isim metnine VIP türü eklenmez. [FormatName](../SilkroadOnline/Client/client/Windows/CIFTitleWnd.cpp) yalnız Achievement biçimini uygular. [Buff satırı](../SilkroadOnline/Client/client/Windows/CIFMagicStateBoard.cpp) Iron ve üzerinde cap göstergesinin arkasına kademe rozeti koyar.

- İstemci ve GameServer birlikte güncellenir. Mevcut satış tablosu için GameServer SQL hesabına okuma erişimi gerekir. Yeni tablo veya prosedür gerekmez. [Inspect.sql](../SilkroadOnline/Server/VipBuff/Inspect.sql) salt okunur denetimdir.
- [RequireVipMacro](../SilkroadOnline/VipBuff.h) varsayılan olarak kapalıdır. Mevcut makro erişimini korur. Açılırsa iki hedef tekrar derlenir. Auto-Skill için Gold, Auto-Hunt için Platinum gerekir. Potion etkilenmez.
- Gateway doluluk politikasına ve Item Mall satış yetkilerine dokunulmadı. Rehberdeki öncelikli giriş ve özel katalog bu sürümde yok.
- [VIP testleri](../tools/tests/VipBuff.ps1) gerçek Apply ve paket okuma kodunu taklit nesnelerle çalıştırır. [SQL testi](../tools/tests/VipSales.sql) geçici verilerle ay sınırı, eşitlik, shard, Gift ve JID toplamını denetler. [Görünürlük](../tools/tests/TitleVisibility.ps1) Hwan ve Achievement etkileşimini kapsar.
- Canlı kontrolde Inspect.sql sonucunu GameServer ve istemci VIP loglarıyla karşılaştır. İkinci karakterle görüş alanına girip çık, ışınlan, ünvanı değiştir. Aynı kademede iki yenileme sonrasında değerler artmamalı. Silver → Gold geçişinde HP ve MP bonusu kalkmalı. Etkin kademeyi gerçek para harcamadan sınamak için ayrı test veritabanı kullan.

## VIP rozet konumu ve DDJ incelemesi

[SROLobby](https://www.srolobby.com/konular/silkroad-online-vip-buff-sistemi.2653/) arama dizinindeki ilk gönderide Iron için ismin yanında ikon tarif ediyor. Görseller doğrudan doğrulanamadı. Rehberden kesin piksel, aktif buff sırası veya dosya adı çıkarılamadı.

- [DrawNameIcons](../SilkroadOnline/Client/client/Entity/CICUser.cpp) normal görünümde adın sağ kenarından 4 piksel sonra 16×16 rozet çizer. İsim bayrağı solda kalır. Meslek görünümünde sağdaki simge mesleğe aittir. İsim gösterimi kapalıysa bu çizim atlanır.
- [SetVipTier](../SilkroadOnline/Client/client/Windows/CIFMagicStateBoard.cpp) Iron ve üstünde aktif buff satırında cap varsa ikinci, yoksa ilk hücreye ikonu koyar. Tür bilgisi ipucunda kalır. İki konum da [VIP ikon tablosunu](../SilkroadOnline/Client/client/VipIcons.h) kullanır.
- Yerel SilkroadCSRO/Media.pk2 dizininde `icon/skill/etc/cimo_vip_1.ddj` ile `cimo_vip_6.ddj` arasında altı dosya var. Her biri 5608 bayt. Aynı adlar TR_SRO/SilkroadTR, Rigid Client v 4.0, SR_Client_274 ve BinOut/Client_Bin Media.pk2 taramasında bulunmadı. Sayısal kademe aşağıda doğrulandı. CSRO isim rozeti için aynı görsellerin kullanıldığı doğrulanmadı.
- `interface/mall/mall_vip_icon.ddj` mağaza dizininde. `interface/ifcommon/com_icon_level_%d.ddj` ise [akademi](../SilkroadOnline/Client/client/Windows/CIFApprenticeShipSlot.cpp) tarafından kullanılıyor. Bu dosyalar VIP buff olarak atanmadı.

### 16 Aralık 2026 · CSRO beceri kayıtları ve yerel ikonlar

SilkroadCSRO/Media.pk2 içinde server_dep/silkroad/textdata/skilldata_40000.txt kayıtları sayısal eşleşmeyi doğruluyor. Metal adları [yerel kademe tablosundan](../SilkroadOnline/VipBuff.h) gelir. CSRO ödül ve bonusları yerel kurallara eşit varsayılmadı.

| ID | CSRO kodu | CSRO skill/etc | Yerel tür | Yerel icon/skill/etc |
|---|---|---|---|---|
|101051|SKILL_CIMO_VIP_LEVEL1|cimo_vip_1.ddj|Iron|os_vip_1.ddj|
|101052|SKILL_CIMO_VIP_LEVEL2|cimo_vip_2.ddj|Bronze|os_vip_2.ddj|
|101053|SKILL_CIMO_VIP_LEVEL3|cimo_vip_3.ddj|Silver|os_vip_3.ddj|
|101054|SKILL_CIMO_VIP_LEVEL4|cimo_vip_4.ddj|Gold|os_vip_4.ddj|
|101055|SKILL_CIMO_VIP_LEVEL5|cimo_vip_5.ddj|Platinum|os_vip_5.ddj|
|101056|SKILL_CIMO_VIP_LEVEL6|cimo_vip_6.ddj|VIP|os_vip_6.ddj|

[VipMedia.cpp](../tools/VipMedia.cpp) özgün 32×32 numaralı kalkanlar oluşturur. VC8 x86 ile /I. /IJMX_Library seçenekleriyle derlenir. Çalışma klasöründe Media.pk2 kopyası VipStage.pk2 olarak bulunmalı. VipMedia.exe GFXFileManager.dll stage yazıp tekrar okur. verify modu yalnız karşılaştırır. Iron iki konumda görünür ve stat vermez.

### Tek VIP bildirimi

[SendToRegion](../SilkroadOnline/Server/SR_GameServer/GObj.cpp) ve [SendToLayerPCs](../SilkroadOnline/Server/SR_GameServer/WorldLayerObjContainer.cpp) üzerinden yapılan yayında karakter de alıcılar arasındadır. [Apply](../SilkroadOnline/Server/SR_GameServer/VipBuffManager.inl) artık aynı değişiklik için ayrıca kişisel paket göndermez. Bölge bağlantısı yoksa veya ilk sonuç sıfırsa kişisel gönderim kullanılır. Görüş alanına sonradan girenlere Notify üzerinden eşitleme korunur.

Canlı testte giriş ve kademe değişimi başına aynı GID için tek 0x36EA beklenir. Sunucuda route=region+owner veya route=self görülmeli. Sabit kademede periyodik kontrol yeni bildirim üretmemeli.

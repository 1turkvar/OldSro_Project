# Rigid ve OldSro ünvan karşılaştırması

16 Aralık 2026 · Rigid Ghidra çıktısı, çıkarılan Media verileri, OldSro kaynakları ve iki yerel SQL veritabanı karşılaştırıldı. Çalışan Rigid oturumundan görüntü veya paket kaydı alınmadı.

## Öncelik 1 · Ünvanın karakter üzerinde kalması

[Rigid 0x9c5a20](../../decompile_rigid/SRO_Client/functions/0x9c5a20.c) başarılı 0xB602 yanıtında nesneyi buluyor. [0xb3dec0](../../decompile_rigid/SRO_Client/functions/0xb3dec0.c) aktif ID'yi karakterde saklıyor. [0xb3f720](../../decompile_rigid/SRO_Client/functions/0xb3f720.c) yerel ve uzak oyuncu için ayrı görünürlük ayarlarını, karakter durumunu ve ünvan referansını kontrol ederek metni üretiyor. [0x676810](../../decompile_rigid/SRO_Client/functions/0x676810.c) iki gösterim ayarının metinlerini içeriyor. Rigid nesne yerleşimi OldSro'ya taşınmamalı.

OldSro [ApplyName](../SilkroadOnline/Client/client/Windows/CIFTitleWnd.cpp) doğrudan SetTitle çağırıyor. Yerel aktif ID pencere önbelleğinde, uzak oyuncunun ID'si [CICUser](../SilkroadOnline/Client/client/Entity/CICUser.cpp) spawn okumasında geçici. [OnHwanMode](../SilkroadOnline/Client/client/Network/NetProcessInObject.cpp) 0x30DF geldiğinde [SetHwanMode](../SilkroadOnline/Client/client/Entity/CICharactor.cpp) aynı metni yeniden yazıyor. [SetTitle](../SilkroadOnline/Client/client/Core/CIGIDObject.cpp) nesne türü 4 dışında metni temizliyor. Bu yollar ünvanı bastırabilir. Son oturumda hangisinin çalıştığını gösteren kayıt yok.

Öneri — Aktif kimliği oyuncu nesnesinin yaşam süresine bağla. Spawn, 0xB602, Hwan güncellemesi, görünürlük ayarı ve bölge değişiminde aynı metin seçim işlevini kullan. Yerel ve uzak görünüm ayarlarını ayrı uygula. Job durumunda Rigid'in durum metni seçimini doğrulamadan mevcut gizleme kuralını kaldırma.

## Öncelik 2 · D penceresi ve veriler

| Alan | Doğrulanan fark | Düzeltme |
|---|---|---|
| Açma | [Rigid 0x884570](../../decompile_rigid/SRO_Client/functions/0x884570.c) mevcut pencerenin görünürlüğünü değiştiriyor. [OldSro](../SilkroadOnline/Client/client/Windows/CGInterface.cpp) kapatırken pencereyi yok ediyor. | Aynı oturumda seçim ve kaydırmayı koru. Karakter değişiminde temizle. |
| Liste | Rigid title_main.2dt içinde 215/217 ve 403/414 kaydırma çubukları, 416 ilerleme göstergesi var. OldSro'da oklar ve sayfa numarası var. Tekerlek yedi satır atlıyor. | Liste ve açıklama kaydırmasını ayır. [0x693fe0](../../decompile_rigid/SRO_Client/functions/0x693fe0.c) ve 416/417 ile tamamlanma göstergesini eşleştir. |
| İçerik | [Üretici](../tools/BuildTitleData.ps1) CodeName sözcüklerini başlığa dönüştürüyor. Japan 03 böyle üretiliyor. Rigid TitleString anahtarı ve başarım metin eşlemesi kullanılmıyor. | Dil anahtarını çöz. Eksik dilde açık bir yedek ad göster. MagicOpt numarası yerine özellik adı ve birim kullan. |
| Etkileşim | [0x691ac0](../../decompile_rigid/SRO_Client/functions/0x691ac0.c) ilk kategori için başarım özeti ve tüm ünvanları ayırıyor. OldSro iki sekmede de tüm satırları listeliyor. Info ve Link yalnız yerel popup açıyor. | Özet görünümünü ayır. Sohbet bağlantısı ve önizlemeyi ayrı test et. Rigid'de üst sıradaki özel Info, Link, Refresh düğmeleri doğrulanmadı. |
| Paket | [0x9c57e0](../../decompile_rigid/SRO_Client/functions/0x9c57e0.c) 0x3601 için 1–4 işlemlerini işler. OldSro yalnız tam liste 4, 0x3612 için yalnız 0 kullanıyor. | Artımlı güncellemeleri sunucu ve istemcide birlikte uygula. 0xB602 ikinci dalının anlamını doğrulamadan hata metnine indirgeme. |

## Öncelik 3 · SQL ve kazanılabilirlik

SILKROAD_R_SHARD içinde 196 ünvan, 126 başarım ve 194 koşul var. Service=1 olan 32 başarım ve 62 koşul yerel veri sayılarıyla aynı. Etkin başarım kimliklerinin tamamı TA.Achievement içinde. Rigid'de 14 başarım ödülü eşlemesi var. 115 MagicOpt tanımında karşılaştırılan ID ve değerler aynı. Bu karşılaştırma canlı stat hesabını kanıtlamaz.

42 av koşulunun yalnız birinde hedef ID aynı. 31 hedef CodeName128 ile yerel ID'ye çevrilmiş. [TitleData.h](../SilkroadOnline/TitleData.h) Rigid numarasını tutuyor. [TitleData.sql](../tools/TitleData.sql) yerel numarayı kullanıyor. Örneğin koşul 26 için Rigid 14839 ve yerel 14997 aynı MOB_TQ_WHITESNAKE kaydı. Yerel 14839 ise ITEM_EU_NECKLACE_01_A_RARE. Sunucunun 14997 sayması doğru. İstemciye yaratığın yerelleştirilmiş adı verilmeli. Test karakterinin seviyesi 17 iken 70 gerektiren Snake Slayer kilitli kalmalı.

91 ve 92 numaralı başarımların 119–128 koşullarında hedef -1. Rigid 42386–42390 için Tigerwoman, Kerberos, Ivy, Uruchi ve Isyutaru zindan varyantlarının yerel karşılığı bulunmuyor. [TA.ApplyEvent](../tools/TitleAchievementSystem.sql) negatif hedefi saymıyor. İki başarım mevcut av akışıyla tamamlanamaz. Normal dünya yaratıklarını otomatik eşleştirmeden önce eşdeğer içerik doğrulanmalı. Styria ve hedef ticareti için TA.RecordResult mevcut, otomatik sonuç üreticisi doğrulanmadı.

## Canlı kabul kontrolü

09.09 girişinde Test_1 görüldü. 09.14 SQL okumasında ActiveID 1, Rev 30, Opt 0. Gold Use 01 için doğrudan bonus beklenmez. Rev senkronizasyonda da artar. [ChangeBonus](../SilkroadOnline/Server/SR_GameServer/TitleAchievementManager.cpp) ve [SendCharStats](../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp) öncesi ve sonrasında gerçek parametreler kaydedilmediğinden önceki takma işlemleri yeniden oluşturulamıyor.

1. Aynı ekipman ve buff durumunda ünvan kapalıyken başlangıç değerlerini al. 1 → 18 → 20 → 21 → 0 sırasını dene. Sırasıyla doğrudan bonus yok, STR +10, maksimum HP +5000, INT +10 ve başlangıç değerleri beklenir. Türetilmiş statları ayrıca karşılaştır.
2. Her geçişte oturum, aktif ID, önceki ve sonraki parametreler, 0x303D ve 0xB602 sonucunu eşleştir. Aynı ünvanı tekrarlayınca bonus birikmemeli.
3. İki istemcide yerel ve uzak isimleri karşılaştır. Işınlanma, yeniden giriş, Hwan ve Job geçişi, ünvan kaldırma ve görünürlük ayarlarını ayrı sına.

## Uygulama ve test notu · 16 Aralık

İstemci [CIFTitleWnd](../SilkroadOnline/Client/client/Windows/CIFTitleWnd.cpp) üzerinden oyuncu nesnesi başına etkin ünvan saklar. CICUser yıkımında kayıt silinir. D ile kapatıldığında seçim korunur. Me ve Other tercihleri çalışma dizinindeki Title.ini dosyasına kaydedilir. Link, sohbet girişine metin ekler. Kullanıcı göndermeden mesaj yollanmaz. Alıcıda satıra tıklanınca yerel referans açılır. Bu bağlantı bir sahiplik kanıtı değildir.

[BuildTitleLabels.ps1](../tools/BuildTitleLabels.ps1) Rigid reftitle, refachievement, refachievementtext ve yerel TA.ConditionDef eşlemelerinden TitleLabels.h üretir. Kaynak dil anahtarı istemci metin tablosunda yoksa yedek ad kullanılır. Yerel zindan hedefleri eklenirse SQL ve etiketler birlikte yeniden üretilmelidir.

GameLog altında Title etiketi char, gid, rev, request, result, old, active, opt, value, STR, INT, MaxHP, MaxMP kaydeder. Client_Bin/Log altında TITLE etiketi local, active, kind, visible kaydeder. visible metnin boş olmadığını gösterir. Hwan metni de dolu olabileceğinden ekranda görünen metin ayrıca kontrol edilmelidir.

Önceki 115 seçenek sonucu yalnızca taklit edilen deponun aralık kontrolünü içeriyordu. [ParamKeeper.cpp](../SilkroadOnline/Server/SR_GameServer/ParamKeeper.cpp) yerel tanımlarında 261 ve 262 yok. MagicOpt 544/545 taşıyan 14–17 numaralı ünvanların parti bonusları atlanır ve loglanır. [TitleBonus.ps1](../tools/tests/TitleBonus.ps1) yerel tanımlarla 111 uygun ve 4 atlanan kayıt bekler. Bu, gerçek savaş hesabını veya oyundaki statları doğrulamaz.

0x3601 işlemleri 1–4 ve 0x3612 işlemleri 0–6 için kesilmiş ve fazla baytlı paketler [TitlePackets.ps1](../tools/tests/TitlePackets.ps1) ile sınanır. Sunucu ilk giriş ve yenilemede tam liste gönderir. Sonraki değişimlerde artımlı bildirim kullanır. 0x3612 işlem 5 ve 6 için ikinci alan koşul kimliği olarak yorumlanır ve tanımlı ilişki aranır. Canlı Rigid paket iziyle teyit edilmelidir. 0xB602 ikinci dalının özel liste anlamı ve özgün sohbet protokolü doğrulanmadı.

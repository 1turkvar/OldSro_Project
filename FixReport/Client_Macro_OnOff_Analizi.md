# Macro On/Off çağrı zincirleri

TRSRO adresleri incelenen decompile sürümüne aittir. OldSro aşağıdaki davranışları kendi Macro sistemiyle yürütür.

## TRSRO

| Aşama | Doğrulanan işlev ve kaynak |
|---|---|
| On/Off tıklaması | `chunk_0159.c:22891` içindeki `0x5A` dalı `FUN_00877af0` ve ardından `FUN_00ece9b0` çağırır. `chunk_0204.c:7121` de aynı işleyiciye gider. |
| İstek öncesi kontrol | `chunk_0191.c:5624`, `FUN_00ece9b0`. Beceri (1) ve Av (2) için kullanılabilirlik ve şehir mesajı kontrol edilir. Av dalında ayrıca `FUN_0113f730(100)`, `FUN_0113f980(100,3000)` ve `FUN_00c7afc0(3000)` bulunur. İksir (0) için atamalar ve mevcut durum boşsa başarısızlık metni gösterilir. Başarılı dallar `FUN_006d77a0` çağırır. |
| Paket isteği | `chunk_0056.c:3850`, `FUN_006d77a0`. `FUN_007b7a20` ile `0x7554` isteğine izin bakılır. `FUN_006cc5d0` ile mesaj oluşturulur, sırasıyla birer bayt `0`, özellik `0/1/2` ve ters çevrilmiş mevcut durum yazılır. `FUN_007b7dd0` çağrısından sonra mesaj temizlenir. |
| Onay ve durum | `chunk_0176.c:8436`, `FUN_00df97c0`. İlk bayt 0 ise özellik baytını ve iki baytlık sonucu okur. Başarı kodu 1 için onaylanan durum baytı okunur. Sırasıyla `DAT_019bf6c8`, `DAT_019bf6f4`, `DAT_019bf702` güncellenir. 1 tipindeki ilk bayt ayrı ayar kaydetme dalıdır. |
| Beceri/Av çalıştırma | Başarılı açma onayında `FUN_007c6620(1/2)` çağrılır. `chunk_0076.c:6690` çalışma nesnesinin hazırlanmasını, `FUN_006cdeb0` kontrolünü ve gerektiğinde `FUN_006ccee0` çağrısını gösterir. `0x20` zamanlayıcısı 100 ms ile kurulur. |
| Beceri/Av durdurma | Başarılı kapatma onayında `FUN_007c6d20(1/2)` çağrılır. `chunk_0076.c:6952` içindeki `FUN_006cce30` ilgili türü durdurur. Her iki tür de pasifse ortak zamanlayıcı kapatılır. Durum işlevleri `chunk_0055.c:6797`, `6829` ve `7514` konumlarında. |
| Simgeler ve kısayol yenileme | Onaydan sonra `FUN_00877af0`, `FUN_00ecf330`, `FUN_0050ba70(0xaf)`, `FUN_00f7a050` çağrılır. `chunk_0191.c:6039` üç durum baytından uygun ON/OFF dokusunu seçer. `chunk_0204.c:6476` kısayol kayıtlarını tarar ve Macro türü `0x5A` için `FUN_00ece500` yoluyla görünümü yeniler. |
| Ayarlar düğmeleri | `chunk_0191.c:5950`, `FUN_00ecf140`. Kaynak satır kimliği `0x15/0x16/0x17` ile seçilir. `FUN_00877b10`, `FUN_00ed3200` ve sanal çağrı üzerinden 1/2/3 ayar sayfası açılır. |

TRSRO İksir onay dalında ayrı bir Beceri/Av zamanlayıcısı başlatıldığı görülmedi. Çalışma sırasında `chunk_0056.c:1086` içindeki `FUN_006d38e0`, İksir durum baytı açıksa `FUN_006d5d50` ve `FUN_006d4910` çağırır. `chunk_0055.c:3256` içindeki ayrı `FUN_006c7370` yolu da aynı İksir durum baytını denetleyip `FUN_006ccff0(0/1)` sonucuna göre `FUN_006d0f10(0/1)` çağırır. Bu alt dalların bütün eşya koşulları ve sunucu tarafındaki `0x7554` uygulaması doğrulanmadı. TRSRO paketinin OldSro karşılığı varsayılmadı.

## OldSro karşılaştırması

| Özellik | OldSro davranışı |
|---|---|
| Otomatik İksir | `OnMenuAction` önce `HasMacroPotionSetup` ile kayıtlı ve etkin bir Karakter veya Pet yuvası arar. `SetMacroPotionPaused` oturumdaki ortak duraklatma durumunu değiştirir. `CAutoPotion::UseConfiguredPotion` ve `UpdatePetPotions` duraklatmayı kontrol eder. Yuva ve eşik ayarları korunur. |
| Beceri | `StartMacro(PAGE_SKILL)` karakter ve saldırı becerisi doğrulamasından sonra `TIMER_MACRO` zamanlayıcısını başlatır. `OnTimer`, menzilde seçili bir canavar varken `TryAttackSkill` çağırır. |
| Otomatik Av | `StartMacro(PAGE_HUNTING)` başlangıç konumu, bölge ve yarıçapı alır. `OnTimer` hedef seçimi, eşya toplama, dönüş, tamir, dirilme ve beceri döngüsünü mevcut ayarlara göre yürütür. |
| Geçiş ve durdurma | Aynı mod tekrar tıklanırsa `OnStop → StopMacro → KillTimer` çalışır. Öbür moda geçiş mevcut zamanlayıcıyı kullanır. Yeni mod başlangıç doğrulamasından geçemezse mevcut mod çalışmaya devam eder. |
| Pencere ve simge | Önceki kod, Beceri/Av açarken `SelectPage` çağırıyordu. On/Off artık çalışma durumunu değiştirir. Ayarları açan yol Ayarlar düğmeleridir. `RefreshMenuIcons` durumu seçer, hata ve sonuç metni ilgili düğmeye ipucu olarak bağlanır. |

OldSro Beceri ve Av için tek etkin mod ve 750 ms döngü kullanır. İksir duraklatması oturumla sınırlıdır. Bu değişiklik ağ protokolüne yeni paket eklemez.

## Medya ve basılı durum

Karakter ve Pet kaydırıcılarında klasik istemcinin `IFAutoPotionSlot.txt` kaynağındaki `interface\recovery\re_selectbar.ddj` rayı kullanılır. Ok ve tutamaç dokuları `CIFAutoPotionSlot.cpp` ile aynı aileden gelir. Kaydet ve İptal normal dört durumlu düğme yolunu kullanır. Statik tab ve On/Off dokuları `CNIFMacroButton` üzerinden yalnızca basılıyken koyulaştırılır.

Macro metinleri `CTextStringManager` üzerinden okunur. [Media anahtarları ve yedek metinler](Client_Macro_Media_Text.md).

- [OldSro Macro penceresi](../SilkroadOnline/Client/client/Windows/CNIFMacroWnd.cpp)
- [OldSro AutoPotion ve Pet işlemleri](../SilkroadOnline/Client/client/Gameplay/AutoPotion.cpp)
- [Klasik iksir kontrolleri](../SilkroadOnline/Client/client/Windows/CIFAutoPotionSlot.cpp)

Canlı oyunda üç On/Off düğmesine basıldığında ayar sayfasının açılmaması, durum simgelerinin değişmesi, üç ayar sayfasında basma efekti, eşik kaydırma ve eklenen Media metin anahtarları doğrulanmalıdır.

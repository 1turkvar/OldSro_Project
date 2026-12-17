# SRO Macro işlev karşılaştırması

12 Aralık 2026 · Onay öncesi kaynak incelemesi

OldSro’da üç anahtar, ayrı Saldırı/Buff sıraları ve süreli dönüş mevcut. En önemli fark, anahtarın ne zaman açık sayıldığıdır. TRSRO isteği gönderiyor ve gelen yanıtla durumu kesinleştiriyor. OldSro önkoşullar geçince yerel durumu değiştiriyor. Bu yüzden aynı simge, iki istemcide farklı bir işlem aşamasını gösterebilir.

Karşılaştırma OldSro çalışma ağacını esas alır. İnceleme anında son derlemenin SHA-256 özeti `5D9D4A34…484F89F9`, standart BinOut istemcisinin özeti `BAC46C5A…1B0D305AC` idi. Özellikle T testi yapılırken bu sürüm farkı dikkate alınmalı. Oyun içi karşılaştırma ve ağ kaydı yapılmadı.

## İşlev ve kanıt tablosu

TRSRO satırları verilen decompile klasörünün `by_chunk` altındadır. OldSro için aksi belirtilmedikçe kaynak [CNIFMacroWnd.cpp](../SilkroadOnline/Client/client/Windows/CNIFMacroWnd.cpp) dosyasıdır.

| İşlev | TRSRO bulgusu | OldSro karşılığı ve etkisi |
|---|---|---|
| Aç/kapat ve hata | `chunk_0191.c:5624` özellik ve yer kontrollerini yapar. `chunk_0056.c:3901` ve devamı durum isteğini gönderir. `chunk_0176.c:8513` ve devamı yanıt üzerine üç ayrı bayrağı günceller. | `OnMenuAction`, `StartMacro`, `StopMode` ve iksir duraklatma yolu yereldir. Başlatma reddi, geciken yanıt ve yeniden bağlanma için aynı davranış kanıtlanmadı. Taranan OldSro istemci ve GameServer kaynaklarında bu Macro isteğine ait doğrudan `0x7554` kaydı bulunmadı. |
| Ortak zamanlayıcı | `chunk_0076.c:6726` ortak zamanlayıcıyı 100 ms ile kurar. Eylemlerin ayrıca bekleme süreleri vardır. | OldSro 750 ms aralık kullanır. İki mod bağımsızdır ve son mod kapanınca zamanlayıcı durur. Yalnızca süreyi 100 ms yapmak eşya ve beceri deneme sıklığını da değiştirir. |
| Pencere ve kontroller | Ana menü ve ayarlar ayrı pencere olarak aranır. Beceri ve av sayfaları ayar alanına bağlanır. | OldSro dosyalardan konum ve dokuları okur, seçili kontrolleri ortak `CNIFMacroWnd` altında oluşturur. Aynı dosya adları aynı odak, kaydırma, sürükleme veya kapanış davranışını garanti etmez. [Yükleyici ve kontrol eşlemeleri](Client_Macro_2DT_Envanter.md) |
| Karakter ve Pet iksirleri | `chunk_0056.c:1094` iksir bayrağıyla iki yürütme çağrısını koşullandırır. `chunk_0191.c:7430` ve `:7481` eşik ve eşya bırakma yollarını içerir. | OldSro karakterde HP, MP ve tedavi, pette HP, besleme, tedavi, diriltme ve çağırma ayarlarına sahiptir. Her pet türü ve durum için tetikleme, eşya filtreleri ve bekleme sürelerinin eşdeğerliği açık kalıyor. [OldSro iksir uygulaması](../SilkroadOnline/Client/client/Gameplay/AutoPotion.cpp) |
| Beceri sırası ve ekipman | `chunk_0191.c:3992` iki listeyi işler. `chunk_0056.c:3542` kayıtta becerilerin konum ve kimliklerini, ayrıca dört ekipman alanını taşır. | OldSro karakter adına iki adet 24 yuvalık sıra saklar. Silah/kalkan takılı eşyanın önizlemesidir. İki sekme için ayrı ekipman ataması ve kullanım öncesi ekipman geçişi OldSro’da eksiktir. TRSRO’daki dört alanın çalışma sırasında hangi koşulda eşya değiştirdiği ayrıca izlenmelidir. [Sıra kayıt analizi](Client_Macro_Beceri_Siralari.md) |
| Buff ve saldırı | `chunk_0176.c:8516` ve `:8527` Beceri ve Av için ayrı durumları doğrular. Liste yürütme indisleri de ayrıdır. | Kullanıcının istediği akış kaynakta mevcut. Beceri tek başına karaktere buff uygular. Av açıkken hedef ve saldırı sırası çalışır. `TryNextSkill` yerel çağrıdan sonra sırayı ilerletir. TRSRO ile aynı başarısız kullanım ve tekrar deneme sırası doğrulanmadı. |
| Av alanı ve hedef | `FUN_006d0b30` merkezde kalma dalını ve 30/50/70/100 m için 300/500/700/1000 dünya birimini içerir. | OldSro 10 m adımlarla 10–100 m sunar. Ortak seçeneklerin ölçeği uyuşur. Yerinde av seçeneği eksiktir. OldSro aynı bölgede, başlangıç merkezi içindeki uygun canavarları yatay mesafeyle değerlendirir. Hedef önceliği ve engelli arazide yeniden seçim için TRSRO eşdeğerliği doğrulanmadı. [OldSro hedef araması](../SilkroadOnline/Client/client/Entity/CICMonster.cpp) |
| Berserk ve Energy of Life | `chunk_0055.c:3077` etkin etki üzerinden yeniden dolum, `:3120` envanterden eşya kullanımı bildirir. `FUN_006ce040` dört Energy of Life kodunu tanır. | OldSro beş kürede Berserk kullanabilir. `TryEnergyOfLife` uygun parşömen ve bekleme süresini denetler, denemeleri en az 15 saniye arayla yapar. TRSRO’nun etkin etkiden yeniden dolum dalının karşılığı bulunmadı. |
| Ölüm ve dirilme | `chunk_0055.c:9520` çevresi parşömen ve bekleme denetimi yapar. `:8291` ve `:8297` parşömen eksikliği ve ölüm için şehre dönüş nedenlerini ayırır. | OldSro kapalı, parşömen kullan ve dirilmeyi bekle seçeneklerini sunar. `ProcessDeath` parşömen bulunmadığında avı durdurur. Şehirde dirilme ve parşömen yokken uygulanacak dönüş dalı eksiktir. |
| Şehre dönüş | `FUN_006d0f10` dönüş eşyasını ve bekleme süresini denetler. `chunk_0055.c:9615` ve devamında HP, MP, dayanıklılık, eksik çekiç ve süre aşımı ayrı nedenlerdir. Media açıklaması düşük iksir adedinden söz eder. | OldSro 1/3/5/10 saat sunar. İksir denetimi, daha önce bulunan HP/MP eşyasının tamamen tükenmesini izler. Düşük adet eşiği uygulanmaz. TRSRO’nun tam sınır karşılaştırması ve hangi yığınları topladığı yürütme kodunda doğrulanmadan eşik sabitlenmemeli. |
| Tamir ve toplama | `chunk_0055.c:9478` çevresinde çekiç kullanımından sonra 5000 ms bekleme, çekiç yoksa dönüş yolu görülür. `chunk_0191.c:1313` toplama seçeneğini doğrular. | OldSro %10 dayanıklılıkta çekiç veya şehre dönüş uygular. Çekiç modunda çekiç yoksa durur, doğrulama için 8 saniye bekler. `ProcessPickup` sahiplik ve boş yer filtreleriyle istek gönderir. TRSRO toplama önceliği, mesafesi ve başarısız isteğin tekrarı henüz eşlenmedi. |
| T, kapanış ve profil | Üç özellik için ayrı durum kanıtlandı. T, Esc, ana çarpı ve yeniden girişin her birinde hangi durumların korunacağı bu incelemede kesinleşmedi. | Güncel kaynakta T yalnızca paneli gizler. `CloseWindow` iki modu durdurur. Beceri ve Av ayarları ayrı yerel INI dosyalarındadır. Bunlar TRSRO için doğrulanmış kalıcılık kuralları olarak alınmamalıdır. |

## Onaya sunulan uygulama sırası

1. **Durum ve kayıt.** Üç anahtar için açma, reddedilme, kapatma, sayfa değiştirme ve yeniden giriş geçişlerini iki istemcide kaydet. OldSro sunucu uyumluluğunu ayrı doğrula. Sunucu değişikliği gerektiren maddeleri istemci düzenlemelerinden ayrı onaya sun.
2. **İksir ve beceriler.** Karakter/Pet eşya filtrelerini ve eşik sınırlarını karşılaştır. Saldırı ve Buff sekmelerinin ekipman atamalarını, etkin buff varken davranışı ve reddedilen beceride sıradaki konumu doğrula.
3. **Av.** Yerinde avı, düşük iksir sayımını, Energy of Life yeniden dolumunu, şehirde dirilmeyi ve çekiç eksikliğinde dönüşü tamamla. Her eylemin bekleme ve başarısızlık yolunu ayrı test et.
4. **Arayüz ve kabul.** Aynı çözünürlükte her sekmenin kontrol konumunu, odak ve basma durumunu, kaydırmayı, sürükle-bırakı ve kısayolları karşılaştır. İki istemcide aynı karakter koşullarıyla ilk eylem, sunucu sonucu ve sonraki eylemi kaydet. Sonuçları doğrulanmış fark, giderilmiş fark ve açık soru olarak işle.

Bu inceleme kaynak düzeyindedir. Görsel ve çalışma zamanı birebirliği için karşılıklı oyun içi kabul testi bekleniyor.

## 12 Aralık 2026 — Birinci aşamanın istemci uygulaması

Yukarıdaki tablo düzenleme öncesi durumu kaydeder. TRSRO `chunk_0191.c` içindeki `FUN_00ece9b0`, iki mod açıkken Beceri anahtarını ve ikisi kapalıyken Av anahtarını reddeder. Av anahtarında 3000 ms süre denetimi vardır. `chunk_0056.c` içindeki `FUN_006d6f30`, iksir ayarlarını tek blok olarak gönderir. Aç/kapat isteğinin sonucu `chunk_0176.c:8513` ve devamında işlenir.

| İşlem | Güncel OldSro davranışı |
|---|---|
| İksir | Oturuma kapalı başlar. Kaydet, anahtarı açmaz. Etkin ve atanmış karakter veya pet yuvası açmaya izin verir. Açıkken tüm seçimler temizlense de anahtar kapatılabilir. |
| Beceri | Kayıtlı buff veya saldırı sırası ile açılır. Tek başına açıkken yalnızca buff sırası yürütülür. Sadece saldırı kaydı olan karakter Av açılana kadar bekler. |
| Av | Beceri açıkken kayıtlı saldırı sırasıyla başlar. Açılış merkezi ve yarıçapı başlangıçta alınır. Av kapanınca Beceri çalışmayı sürdürür. 3 saniyelik bekleme elle yapılan Av geçişlerine uygulanır. Oturum kapanışı ve zorunlu durdurma bu süreyi beklemez. |
| Pencere | T, Esc, ana menü çarpısı ve Ctrl+Shift+F7 ile paneli gizlemek çalışma bayraklarını korur. Arayüzün oturum kapanış yolu iki modu durdurur. |
| Kayıt | İksir sayfasındaki Kaydet, Karakter ve Pet sekmelerini birlikte doğrular ve karakter adına tek INI değeri yazar. Eski iki bölüm okunabilir. Beceri ve Av başlatılırken son kaydedilen ayarlar kullanılır. |

Uygulama kaynakları: [Macro penceresi](../SilkroadOnline/Client/client/Windows/CNIFMacroWnd.cpp), [iksir profili](../SilkroadOnline/Client/client/Gameplay/AutoPotion.cpp), [pencere ve oturum yolları](../SilkroadOnline/Client/client/Windows/CGInterface.cpp).

VC++ testlerinde gerçek geçiş fonksiyonları sahte oyuncu ve zamanlayıcıyla çalıştırıldı. Reddedilen başlatma, tek zamanlayıcı, iki anahtarın birlikte açık kalması, 3000 ms sınırı ve zorunlu durdurma geçti. İksir kayıt fonksiyonları geçici Windows INI dosyasıyla eski kayıt, iki sekmeyi birlikte yazıp okuma, karakter değişimi ve başarısız kayıt senaryolarını geçti.

`build.cmd FAST=1 client` başarılı. Derleme ve `BinOut/Client_Bin/sro_client.exe` SHA-256 değeri `A9C1EB00C3CC8AD06EEA0A2790E999D75DC4E6089DC79385BA16D4F54DAC0CC6`.

Oyun içi kabul bekleniyor. TRSRO konum denetiminin OldSro karşılığı, sunucu onayı ve sunucudan oturum durumu yükleme açık kalıyor. OldSro bu sürümde yerel kayıt kullanır. Sunucu protokolünün uygulanması ayrı onay gerektirir.

## 12 Aralık 2026 — GameServer bağlantısı

İksir, Beceri ve Av anahtarları artık GameServer yanıtıyla değişir. İlk Macro açılışında istemci sunucudan karakter profilini ve oturumun üç çalışma bayrağını alır. Sunucuda henüz kayıt yoksa mevcut istemci ayarları ilk profili oluşturur. Sonraki açılışlarda sunucudaki kayıt kullanılır. Yeni karakter oturumunda anahtarlar kapalı başlar.

| İşlem | Paket ve sonuç |
|---|---|
| Aç/kapat | TRSRO'da görülen `0x7554` isteği işlem, özellik ve istenen durum baytlarını taşır. `0xB554` yanıtı işlem, özellik, iki baytlık sonuç ve başarılıysa durum içerir. İstemci eşleşen olumlu yanıtı alınca yerel yürütmeyi değiştirir. |
| Kaydet | İksir, iki beceri sırası ve av seçenekleri ayrı kayıt istekleridir. Başarı yanıtı TRSRO biçiminde işlem, özellik ve sonuç içerir. İstemci onayı alınca gönderdiği ayar kopyasını uygular. |
| Profil aktarımı | Ayar gövdesi OldSro'nun envanter kimliklerini, iki adet 24 yuvalı sırayı ve dokuz av alanını taşıyan sürümlü bir yapıdır. Tam profil eşitlemesi OldSro'ya özgü bir işlemdir. Bu iki yürütülebilir dosya birlikte kullanılmalıdır. |

Tek GameServer kurulumunda kalıcı konum, sunucu EXE'sinin yanındaki `MacroProfiles/<CharID>.v1` dosyasıdır. Karakter kimliği sunucudaki oyuncu nesnesinden alınır. Yazma önce geçici dosyada tamamlanır. Hedef dosya değiştirilemezse eski kayıt korunur ve Kaydet reddedilir. Birden fazla fiziksel GameServer dizini arasında profil çoğaltması uygulanmadı.

Geçici bir Windows dizininde gerçek GameServer işleyicisi, paket tamponu ve oyuncu nesnesi için test karşılıklarıyla yürütüldü. Üç özelliğin kaydı, durum bağımlılıkları, kısıtlı durumda başlatma reddi, karakter ayrımı, yeniden açılış, bozuk uzunluk ve yazma hatası kontrol edildi. AgentServer ile açık oyun oturumunda uçtan uca test bekliyor. TRSRO'nun tüm konum kuralları ve ayar gövdelerinin bayt düzeyinde eşdeğerliği doğrulanmadı.

[Ortak paket tanımı](../Common/SroMacro.h) · [İstemci istek ve yanıtları](../SilkroadOnline/Client/client/Windows/CNIFMacroWnd.cpp) · [GameServer kayıt ve durum işleyicisi](../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp)

İstemci yanıt işleyicisi ayrıca geçici testte çalıştırıldı. Eşleşmeyen aç/kapat yanıtı ve başka karaktere ait bekleyen işlem uygulanmadı. Reddedilen Kaydet eski değeri korudu, olumlu yanıt gönderilmiş ayar kopyasını uyguladı.

`build.cmd FAST=1 client gameserver` başarılı. BinOut kopyalarının SHA-256 değerleri derleme çıktılarıyla eşleşti.

| Hedef | SHA-256 |
|---|---|
| `Client_Bin/sro_client.exe` | `5EA3790002F9BC44BF48F9327DAE5C5E7899131880EE377E9DFF30DD0BBEA4EA` |
| `Server_Bin/SR_GameServer.exe` | `129B132FE8550D37C2EE367F5B3EF00B87DAF5E81B65A71B51FE196F03C79171` |

## Beceri sırası — İstemcide istek reddi

Kullanıcı GameServer entegrasyonunun oyunda çalıştığını doğruladı. Bu sürüm `ec29d98` commit'inde kaydedildi.

Geliştirmenin ilk adımında beceri göndericisi, isteğin gönderim yoluna alındığını çağırana bildirir. İstemci hedef, beceri veya bekleyen paket kontrolünde isteği reddederse Macro başka bir uygun yuva arar. Hiçbir istek gönderilemezse sıra konumu korunur. Eylem bayrağı da ancak istek gönderime uygunsa kurulur. Sunucu kabulü ve sunucu reddinden sonraki sıra davranışı ayrı doğrulama gerektirir. [Beceri göndericisi](../SilkroadOnline/Client/client/Core/InterfaceNetSender.cpp) · [Macro sırası](../SilkroadOnline/Client/client/Windows/CNIFMacroWnd.cpp)

## Sağ alt MessageSystem bildirimleri

`SetMacroStatus` önceden ayar sayfasının durum metnini ve anahtarın araç ipucunu güncelliyordu. Bu yol sağ alttaki `CIFSystemMessage` penceresine satır eklemiyordu. İstemci artık açma, kapatma, kaydetme ve sunucu reddi gibi bildirimleri mevcut sistem mesajı arabirimine gönderiyor. Her av çevriminde yenilenen hedef arama ve bekleme durumları Macro durum alanında kalıyor. [Macro durum işleyicisi](../SilkroadOnline/Client/client/Windows/CNIFMacroWnd.cpp) · [Sistem mesajı arabirimi](../SilkroadOnline/Client/client/Windows/CGInterface.cpp)

## Yeniden girişte iksir ve beyaz av okları

GameServer iksir anahtarının durumunu karakter profilinin sonundaki bir baytta saklar. Eski 296 baytlık kayıtlar okunur ve iksir ilk seferde kapalı kabul edilir. İstemci profil eşitlemesini oyuna girişte, Macro paneli gizliyken başlatır. Beceri ve Auto Hunt oturum açıldığında kapalı başlar. Geçici profil testi eski kaydı, iksirin açık ve kapalı olarak yeniden yüklenmesini ve diğer ayarları kaydederken iksir durumunun korunmasını doğruladı.

Av başlarken açılır liste okları kilitlenir. Düğme devre dışı çizime geçtiğinde boş doku nedeniyle ok beyaz görünüyordu. Macro listeleri normal ok dokusunu devre dışı çizime de atar. Bu doğrulama ekran görüntüsündeki beyaz liste kutularını kapsar. Canlı oyun testi bekliyor. [Macro kontrolleri](../SilkroadOnline/Client/client/Windows/CNIFMacroWnd.cpp) · [GameServer profil kaydı](../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp)

Yalnızca Av yarıçapı listesi, oluşturulduktan sonra `.2dt` ölçüleriyle yeniden boyutlandırılıyordu. `CNIFComboBox::SetExtentAlias` normal ok dokusunu yeniden yüklerken devre dışı doku atamasını geçersiz kılıyordu. Macro, yarıçap okunun devre dışı dokusunu son yerleşimden hemen sonra yeniden atar. [Yarıçap yerleşimi](../SilkroadOnline/Client/client/Windows/CNIFMacroWnd.cpp) · [Liste boyutlandırması](../SilkroadOnline/Client/client/Windows/CNIFComboBox.cpp)

# Minimap altında MacroBot denetimi

TRSRO'da `CIFMacroSystemGuide` kendi pencere sınıfı olarak oluşturuluyor. Oluşturma işlevi `icon\etc\mecro_0.ddj` dokusunu yüklüyor. Tıklama işleyicisi üç durum bayrağını kontrol edip Macro arayüzünün görünürlüğüne göre işlem yapıyor. [Oluşturma](../../decompile_sro_client/trsro_sro_client/by_class/CIFMacroSystemGuide.c#L178) · [Tıklama](../../decompile_sro_client/trsro_sro_client/by_class/CIFMacroSystemGuide.c#L798)

OldSro'da saat kadranı, `CAlramGuideMgrWnd` içindeki 40 × 40 piksellik bir rehber kontrolü olarak çiziliyor. Rehber yöneticisi çözünürlük değişiminde satırı yeniden yerleştiriyor. Kadranın rengi etkin Macro durumundan okunuyor. [Rehber denetimi](../SilkroadOnline/Client/client/Windows/CAlramGuideMgrWnd.cpp)

Saat simgesine tıklamak Macro menüsünü açar. Av çalışırken saatten menüye dönülebilir. Auto Hunt satırındaki Ayarlar düğmesi av sayfasını, Av/Dur düğmesi mevcut av zamanlayıcısını yönetir. Geçerli beceri yoksa ayarlar ve doğrulama mesajı görünür. [Pencereyi açma](../SilkroadOnline/Client/client/Windows/CGInterface.cpp) · [Kaynak okuma ve av kontrolü](../SilkroadOnline/Client/client/Windows/CNIFMacroWnd.cpp)

### Media.pk2 kaynakları

İstemci kayıtları etkin Media.pk2 içindeki `res_ui` dizininden okur. Uyarlanan kontrolleri OldSro pencere sınıfları oluşturur. Her dosyada kayıt sayısı, dosya boyutu ve gereken üst kontrol/alt kontrol kimlikleri denetlenir.

| Dosya | OldSro'da kullanılan kayıtlar |
| --- | --- |
| macro_start.2dt | Kök 90. Satırlar 21–23, seçenek düğmeleri 8, etiketler 6. Av satırının 10 numaralı yuvası başlatma/durdurma düğmesine yer sağlar. |
| macro_1.2dt | Kök 240. Sekmeler 5–7, panel 2 ve alt düğme alanları 3–4. OldSro av sayfasında alt alanlara Başlat ve Durdur bağlanır. |
| macro_1_time.2dt | Aynı ana pencerenin ek 240/12 metin alanı olan sürümü. Alan varsa OldSro durum mesajını burada gösterir. Standart ana dosya yoksa bu sürüm ana yerleşim için de okunur. TRSRO'nun bu sürümü seçme koşulu doğrulanmadı. |
| macro_2.2dt | Kök 215. Saldırı ve buff sekmeleri 243 ve 244, öğrenilen becerilerin alanı 42 ve kullanım sırası 49. Çerçeveler 242, 32 ve 33. |
| macro_3.2dt | Av sayfasının kökü 47. Av alanı etiketi ve seçicisi 57/20/23 ve 57/20/51. Üst satır kimliği 57, aynı kimliği kullanan beş etiketten av alanını seçer. |

### Auto Skills ve kaynak doğrulaması

İstemci menü, ayarlar, iksir, beceri ve av bölümlerinin çerçeve ve zeminlerini kaynak kayıtlarındaki tür, konum, boyut ve doku yollarıyla oluşturur. Ana pencere ve etkileşimler OldSro sınıflarında yönetilir. Kaynaklardaki desteklenen kayıtlar kullanılır. [Pencere oluşturma](../SilkroadOnline/Client/client/Windows/CNIFMacroWnd.cpp)

Sol bölümde öğrenilmiş saldırılar ve karaktere uygulanabilen süreli buff becerileri sayfa başına 24 simgeyle listelenir. Sağ bölüm 16 yuvalık ortak kullanım sırasıdır. Sürükleyip bırakmak ekler veya taşır, sağ tık kaldırır. Seçim aynı pencere ve karakter oturumu boyunca tutulur. Auto Hunt en az bir saldırı ister. Bir canavar seçildiğinde kullanılabilir becerileri sırayla dener, etkin buff'ları ve henüz hazır olmayan becerileri atlar. Buff için hedef karakterin kendisidir. Sıra, eylem çağrısının ardından ilerler. [Beceri eylemi](../SilkroadOnline/Client/client/Core/InterfaceNetSender.cpp)

12 Aralık 2026 kontrolünde istemcinin GFXFileManager.dll kütüphanesi ile BinOut/Client_Bin/Media.pk2 arşivinden okunan beş dosya çıkarılmış kopyalarla bayt düzeyinde eşleşti. 35 yerleşim kaydı tekil olarak eşlendi, 26 çerçeve ve zemin dokusu açıldı. Canlı çizim ve fare etkileşimi bu arşiv kontrolünde sınanmadı. İstemci, yükleme sonuçlarını ve beceri ızgaralarının oluşturulmasını OutputDebugStringA üzerinden bildirir.

Menü veya ana yerleşim okunamazsa mevcut kod tabanlı Macro penceresi açılır. Canlı kontrolde saatten menüyü aç, Auto Hunt ayarlarını seç ve geçerli bir beceriyle avı başlat. Saatten menüye dönerken avın sürmesini, Dur düğmesinden sonra kadranın altın rengine dönmesini ve kapatma sonrasında zamanlayıcının durmasını kontrol et.

### Auto Hunt

Av alanı başlangıç konumunu merkez alır. Yarıçap 10–100 oyun birimidir. Alan veya bölge değiştiğinde av durur. Altı seçim başlangıçta kapalıdır. [Av döngüsü](../SilkroadOnline/Client/client/Windows/CNIFMacroWnd.cpp)

| Kaynak satırı | Seçim | Tetikleyici ve sonuç |
| --- | --- | --- |
| 58/20/52 | Berserk | Geçerli canavar hedefinde beş küreyle bir kullanım denenir. Gösterge düşüp yeniden dolduğunda tekrar kullanılabilir. |
| 59/20/53 | Dirilme | Ölüm penceresi açılınca dirilme parşömeni kullanımı istenir. Aynı bölgede ve alan içinde dirilince av sürer. Parşömen yoksa veya 15 saniyede dirilme gerçekleşmezse av durur. |
| 60/20/54 | Çanta dolunca dönüş | Boş yuva kalmadığında av durur. Normal dönüş parşömeni varsa bir kez kullanımı istenir. |
| 61/20/55 | Tamir | Takılı ve tamir edilebilir bir eşyanın dayanıklılığı %10 veya altına indiğinde bir tamir çekici kullanımı istenir. Çekiç yoksa veya 8 saniyede dayanıklılık düzelmezse av durur. |
| 59/40/44 | İksir bitince dönüş | Avda mevcut olduğu gözlenen HP veya MP iksirleri tükenince av durur ve normal dönüş parşömeni varsa kullanımı istenir. Ortak iksir iki gruba da sayılır. |
| 60/40/44 | Otomatik toplama | Yeni hedef seçiminden önce çantada yer varsa alandaki en yakın uygun eşya aranır. Oyuncuya, gruba ait veya serbest eşyalar için normal toplama işlemi kullanılır. Son istenen eşya 10 saniye atlanır. |

İstemci aynı eşya ve toplama yollarını kullanır. Dönüş isteğinde av sonlanır. [İstemci işlemleri](../SilkroadOnline/Client/client/Windows/CGInterface.cpp) · [Eşya seçimi](../SilkroadOnline/Client/client/Gameplay/NearestItemSearch.cpp) · [Sunucu eşya işlemleri](../SilkroadOnline/Server/SR_GameServer/GItemExpendable.cpp)

Kaynak kontrolünde altı seçeneğin etiket ve kontrol kayıtları doğrulandı. Canlı oyunda alan sınırı, beş kürede tek Berserk isteği, sahiplik, son iksir ve çantanın dolması ayrı ayrı denenmeli. Parşömen ve çekiç kullanımını hem mevcut hem eksik durumda kontrol et.

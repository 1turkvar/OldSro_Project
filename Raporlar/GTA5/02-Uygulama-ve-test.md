# Uygulama sırası ve doğrulama

[Özet](README.md) · [Kaynak kanıtları](01-Kaynak-analizi.md)

Aşağıdaki sayılar başlangıç deneyleri ve kabul önerileridir. Ölçülen performans sonucu yok. Önce aynı çalıştırılabilir dosyada ayrı anahtarlarla eski ve yeni davranış karşılaştırılmalı. Mevcut kullanıcı ayarları korunmalı.

## A. Önce süreleri ayır

1. **Kare kaydı.** CGFXMainFrame üzerinde güncelleme, gölge ön geçişi, 3D, 2D, Present ve iki sunum arasını yüksek çözünürlüklü CPU sayacıyla ayrı ölç. İç içe ölçümlerde yansıma zaten dünya süresine dahildir. Kapsayıcı ve yalnız o aşamaya ait süreleri ayrı göster.
2. **GPU kaydı.** Destek sorgusundan sonra D3D9 TIMESTAMP, TIMESTAMPFREQ ve TIMESTAMPDISJOINT sonuçlarını birkaç kare sonra oku. Geçersiz aralığı at. Sonucu beklemek için ana döngüyü durdurma. Desteksiz kartta CPU ölçümünü koru ve GPU alanını boş bırak. [Microsoft profil çıkarma rehberi](https://learn.microsoft.com/en-us/windows/win32/direct3d9/accurately-profiling-direct3d-api-calls).
3. **Sayaçlar.** Ana sahne, gölge, su, efekt ve UI için çizim çağrısı, üçgen, durum değişimi, doku bağlama, shader sabiti, sorgu sayısı ve bekleme süresi. CRStateMgr önbelleğinden dönenleri gerçek aygıt çağrısından ayır. Doğrudan aygıt çağrılarını da say. Yükleyicide kuyruk yaşı, okunan bayt, oluşturma süresi, iptal ve başarısız tahsis sayısı olsun. Kare başına diske yazma yerine sınırlı halka tampon kullan.
4. **Dış kontrol.** [PresentMon](https://github.com/GameTechDev/PresentMon/blob/main/README-CaptureApplication.md) ile sunum aralıklarını karşılaştır. GPU Busy gibi sayaçlar sürücü ve kayıt yolunda varsa kullan. Present süresi tek başına GPU çizim süresi vermez. [Radeon GPU Profiler](https://gpuopen.com/rgp/) D3D12/Vulkan deneyine ayrılabilir.

**Ölçüm düzeni.** Aynı çözünürlük, sürücü profili, kamera rotası, hava, saat, karakter yoğunluğu ve görünür efektlerle 30 sn ısınma ardından 90 sn kayıt. Her koşulu üç kez, sıralamayı değiştirerek tekrarla. Soğuk bölge yüklemesini ayrı ölç. A ve B koşularının p50, p95 ve p99 kare sürelerini, en kötü kareyi ve 33,3 ms üstü kare sayısını yaz. Tekrarlardaki değişkenlik kazançtan büyükse kararı ertele. Ağ değişkenliğini azaltmak için sahnedeki görünür karakter ve efekt sayısını da kaydet.

| Deney | Değişken | Sonuç nasıl okunur? |
|---|---|---|
| Aynı pazarda 1080p → 720p | Piksel sayısı yaklaşık %56 azalır | Kare süresi aynı kalıyorsa önce sınırlandırıcı, CPU çizim ve beklemelere bak. GPU süresi de düşüyorsa piksel maliyetini ayır. |
| Sabit kamera, aynı efekt döngüsü | Sorgu açık ve gecikmeli | 500 ms eşiğiyle çakışan CPU sıçramalarını, p99'u ve yanlış görünürlükleri karşılaştır. |
| Kalabalık meydan | Basit ve ayrıntılı gölge | Ön geçiş CPU/GPU süresi, dolu slot ve yüzey kopyası sayısı. |
| Su kıyısı, hızlı dönüş | Yansıma kapalı, mevcut, azaltılmış LOD | İkinci sahne çizim sayısı ve su kenarında eksik siluet. |
| Eğik taş yol, ileri hareket | AF ve mip bias | Görüntüde titreşim, keskinlik, doku sınırları ve GPU maliyeti. |
| Gece, yoğun büyü, açık envanter | Glow ve AA ayrı ayrı | Ortalama parlaklık, taşan ışık, yazı netliği ve efekt izi. |
| Şehirler arası geçiş ve çıkış | Soğuk ve sıcak yükleme | Sanal adres alanındaki en büyük boş blok, özel bayt, geç teslim ve kapanış hatası. |

**Karar örneği.** Performans değişikliği için hedef sahnenin p99 süresinde en az %10 iyileşme ve diğer sahnelerde %3'ten fazla kalıcı gerileme olmaması önerilir. Görsel özellik için kullanıcı tercihine göre ayrı bütçe koy. Örneğin 60 FPS profilinde ek 1 ms ancak toplam bütçeye sığıyorsa kabul edilsin. Tanılama çalışmasında VSync ve limit durumunu kaydet. Gerçek kullanım testinde kullanıcının sunum ayarlarını geri uygula.

## B. Mevcut D3D9 yolunda bağımsız değişiklikler

### 1. Parçacık sorgusu

- CVisibleChecker ve CObjRenderer arasında anlık liste üstüne sonuç yazma sözleşmesi değişmeli. Gönderilen her sorguya parçacık kimliği, yaşam nesli, aygıt nesli ve kare numarası bağla. Ham CEffectParticle işaretçisini sonraki kareye taşıma. Güvenilir kimlik yoksa önce kayıt ve silme sırasında geçersizleşen bir tanıtıcı oluştur.
- İlk deneyde 500 ms test eşiğini koru. Sınırlı havuzda bekleyen sorguyu yeniden kullanma. Eski sonuç için kare başına tek GetData çağrısı yap. S_OK durumunda piksel sayısını uygula. S_FALSE durumunda son geçerli alfayı koru. Hata, havuz doluluğu veya süresi geçmiş sonuçta ana çizimi bekletme. İlk örnekte efektin normal görünürlük varsayımını kullan.
- Sorgu sonucu gelene kadar mevcut alfa ilerlemesi sürsün. Bölge, kamera sıçraması, parçacık silinmesi, aygıt kaybı ve yeniden yaratmada eski sonuçları at. Eski sorguları aygıt ömrüne göre serbest bırak. Havuz sürekli doluyorsa sorgu başlatma sayısını karelere dağıt.
- **Kabul** sonuç bekleme döngüsü kalmamalı. Duvar arkasına geçen efekt kalıcı görünmemeli. Hızla silinip yeniden yaratılan efekt öncekinin alfasını almamalı. Sorgular desteklenmediğinde oyun çizimi sürmeli.

### 2. Zemin netliği ve renk

- UI tarafında CIFOption_Video ve CNIFOption kayıtlarının yükleme, uygulama ve saklama yolunu izle. Mevcut 8 ve 11 etiketlerini yeni enum değeri sayma. İlk deneyde kayıt biçimini değiştirmeden geçici seçenek kullan.
- D3DCAPS9 TextureFilterCaps içinde MINFANISOTROPIC ve MaxAnisotropy kontrolü yap. İstenen değeri sınıra kırp. Mip zinciri olan zemin renk dokusunda MINFILTER anisotropic, MAGFILTER linear, MIPFILTER linear dene. Uygun değilse eski filtreyi koru. [D3D9 AF belgesi](https://learn.microsoft.com/en-us/windows/win32/direct3d9/anisotropic-texture-filtering).
- SWorld içindeki gerçek doku bağlama noktasını izle. İki arazi dalında renk ve maske aşamaları değişebilir. Maskeler, ışık haritası, su, font ve UI kapsam dışında kalsın. CRStateMgr üzerinden durumları geri yükle. Reset sonrası tercihi yeniden uygula.
- Renkli doku ile veri dokusunu sınıflandırmadan toplu gamma dönüşümü yapma. İlk görsel yenilik olarak yakın taş ve toprakta ayrıntı dokusu dene. Normal haritası olmayan içerikte eğik ışığı yapay parlamayla telafi etme.

### 3. Gölge atlası ve su

**Atlas deneyi.** Mevcut 10 slotu koru. Örneğin 512² A8R8G8B8 içinde 4×4 adet 128² hücre kullan. Hücre başına 2 piksel kenar payıyla 124² kullanılabilir. Bir kez hedefi bağla, temizle, her silueti kendi viewport'una çiz ve decal UV'lerini hücrenin iç bölgesine dönüştür. Komşu hücre sızıntısını eğimli arazide kontrol et. Atlası aynı anda hem örnekleme hem hedef olarak bağlama. Başarısız oluşturma veya BeginScene durumunda hedef, derinlik, viewport ve render state geri gelsin. Eski basit gölgeye dön.

**İkinci adım.** Güncellemeyi görünürlük ve mesafeye göre dağıt. Model, poz, ışık yönü veya yer değişince ilgili hücreyi geçersiz kıl. Düşük güneşte kayan ayak gölgesini ve slot değişiminde başka karakterin siluetinin kalmasını kontrol et. Gerçek dünya gölgesi için daha sonra iki kademeli derinlik haritası, texel hizalama, eğime bağlı bias ve PCF dene. Mevcut siluet ve yeni gölge aynı yüzeyi iki kez karartmamalı.

**Su deneyi.** Önce 512² sabitken uzak küçük nesneleri ayrı yansıma listesinden çıkar. Ardından 256² ve 512² karşılaştır. Düşük kamera hareketinde güncelleme aralığını iki kareye çıkarmayı ayrı dene. Kamera kesmesi, ışınlanma, su düzlemi ve bölge değişiminde hemen yenile. Yüksek kalite için bakış açısına bağlı yansıma ve iki ölçekli normal haritası eklenebilir. Hedef veya derinlik bağlanamazsa mevcut düz su yoluna dön. Parçacık, clip plane, kamera, viewport ve hedef durumlarını tüm çıkışlarda geri al.

### 4. Toplu çizim ve doku yükleme

İlk aşamada toplu çizime uygun opak aralıkları say. Kazanç üst sınırı her grup için nesne sayısı eksi bir çağrının toplamıdır, her alt mesh ve geçiş ayrı sayılır. Kısa gruplarda tampon yükleme maliyeti kazancı silebilir. VS 3.0 destekli indeksli D3D9 denemesinde geometri ve örnek dönüşümlerini ayrı akışta tut. Çıkışta iki akışın frekansını 1'e geri al, bildirimi ve shader durumunu düzelt. Desteksiz malzemede eski çizime dön. [Microsoft geometri örnekleme kılavuzu](https://learn.microsoft.com/en-us/windows/desktop/direct3d9/efficiently-drawing-multiple-instances-of-geometry).

Doku yüklemede önce ölç. İşçi okuma ve çözmeyi, çizim sahibi sınırlı yüklemeyi üstlenirse kuyruktaki veri boyutuna da tavan koy. Aksi halde x86 alanı ham görüntülerle dolar. İstek kimliği, kaynak nesli ve aygıt nesli teslimde eşleşmeli. İptal edilen işin verisini tek sahip bırakmalı. Aygıta erişen diğer işçiler de denetlenmeden MULTITHREADED kaldırılmamalı.

### 5. Glow, FXAA ve bellek hesabı

İlk sürümde mevcut renk karakterini koru. Sabit 512 koordinatlarını, örnekleme adımlarını ve viewport'u gerçek hedef boyutundan türet. Çeyrek genişlik ve yükseklikte iki geçici hedef dene. Çok parlak efektler için yumuşak eşik kullan. FXAA'yı dünya renk çıktısına uygula. UI, isimler, sohbet ve imlecin hangi aşamada çizildiğini yakalamayla doğrula. Glow kapalıyken FXAA'nın ayrı renk kaynağı gerekir.

| Tek örnekli ham maliyet | 1920×1080 | 2560×1440 | 3840×2160 |
|---|---:|---:|---:|
| Tek RGBA8 | 7,91 MiB | 14,06 MiB | 31,64 MiB |
| Mevcut renk + iki adet 512² RGBA8 | 9,91 MiB | 16,06 MiB | 33,64 MiB |
| Renk + iki çeyrek boyutlu RGBA8 | 8,90 MiB | 15,82 MiB | 35,60 MiB |
| Örnek modern set, RGBA16F renk + D32 derinlik + RG16F hareket | 31,64 MiB | 56,25 MiB | 126,56 MiB |

Türetilmiş değerler genişlik × yükseklik × bayt/piksel ÷ 1.048.576 ile hesaplandı. Hizalama, zincir tamponları, geçmiş kare, sürücü kopyaları ve MSAA hariç. **4K'da çeyrek boyutlu çift hedef mevcut çiftten daha pahalıdır.** Bellek öncelikliyse örneğin 640×360 üst sınırıyla en-boy oranını koru. [D3D9 kaynak ömrü](https://learn.microsoft.com/en-us/windows/win32/direct3d9/managing-resources) gereği DEFAULT hedeflerin ve yüzey referanslarının Reset öncesinde bırakıldığını denetle.

## C. Modern GPU için geçiş kararı

| Yol | İlk ispat | Devam koşulu |
|---|---|---|
| D3D9 x86 / VC8 | Beklemesiz sorgu, AF, atlas, opak gruplama | Hedef sahnelerde kalite ve kare bütçesi tutuyorsa bu yolu koru. |
| D3D11 deney modülü | Bir bölge, bir animasyonlu model ve bir UI paneli | Aynı kamera, sis, alfa, font ve renk eşdeğerliği. Cihaz kaybı ve yeniden boyutlandırma testi. |
| x64 ve D3D12 | Aynı sahnenin bağımsız prototipi | Gerçek gereksinim adres alanı, açık komut yönetimi veya belirli modern özelliklerse maliyeti karşılaştır. |

**Geçiş sınırı.** VC8 istemciyi C++03 olarak tut. Deney için güncel SDK ile ayrı derlenen x86 modülde sürümlü C arayüzü, sabit genişlikte alanlar, açık çağrı kuralı, boyut kontrolü ve opak kaynak tanıtıcıları kullan. Modüller arasında STL, CRT tahsisi veya C++ sınıf düzeni paylaşma. Aynı süreçte x86 istemci x64 DLL yükleyemez. x64 deneyi için bağımsız sahne oynatıcı ya da tüm bağımlılıkların taşınması gerekir. Ağ ve disk biçimlerini pointer boyutundan ayır. Tam ekran görüntüsünü her kare CPU üzerinden iki API arasında kopyalamak karşılaştırmayı bozar.

**D3D11 seçilirse** önce sabit işlevli texture-stage, fog, alpha-test, FVF ve dönüştürülmüş UI köşelerini shader eşdeğerlerine çevir. D3D9 yarım piksel uyarlamasını yeni yola körlemesine taşıma. Tek sunum sahibi, tek immediate context sahibi ve ayrı hazırlık işleri kullan. Flip model, yeniden boyutlandırma, VSync ve destekliyse değişken yenileme testi ekle. MSAA'yı ayrı hedefte çöz. [Microsoft iş parçacığı modeli](https://learn.microsoft.com/en-us/windows/win32/direct3d11/overviews-direct3d-11-render-multi-thread-intro) ve [DXGI sunum modeli](https://learn.microsoft.com/en-us/windows/win32/direct3ddxgi/for-best-performance--use-dxgi-flip-model).

**Işık ve malzemeler.** Önce az ışıklı ileri çizim, sonra çok sayıda büyü ışığı ölçülürse ekran karolarına ışık listesi üreten Forward+ dene. Saydam efektlerin ışık kapsamını opak derinlikle yanlış eleme. SSAO için örneklenebilir derinlik, tutarlı normal ve kenar koruyan filtre gerekir. İç mekânda çift kararmayı kontrol et. Lineer ışık, pozlama ve ton eşleme oturmadan HDR ekran çıkışını açma. SDR referansı ve UI beyaz seviyesi ayrı korunmalı.

**Bütçe.** Destekli DXGI yolunda yerel bellek kullanımını ve işletim sisteminin bildirdiği bütçeyi izle. Örnek politika olarak %85 üstünde uzak mip yüklemesini yavaşlat, %75 altına inince sürdür. Histerezis sürekli yükle/boşalt döngüsünü azaltır. [DXGI bellek bütçesi](https://learn.microsoft.com/en-us/windows/win32/api/dxgi1_4/ns-dxgi1_4-dxgi_query_video_memory_info).

### Hangi yeni GPU özelliği ne zaman değerli?

| Özellik | OldSro uygulaması ve sınırlama |
|---|---|
| Compute ve indirect draw | Çok sayıda aynı statik modelde önce CPU listesiyle eşdeğerlik kur. GPU elemesi, görünür indeks listesi ve dolaylı çağrı daha sonra. Bir kare önceki derinlik kullanılırsa kamera kesmesinde eleme atlanmalı. |
| VRS | Yalnız piksel maliyeti yüksekse geniş ve düşük ayrıntılı zemin veya sis üzerinde dene. UI, ince yazı, alfa kesimli yaprak ve isim etiketlerini tam hızda tut. |
| Mesh shader | Çevrimdışı geometri kümeleri ve yeni veri yolu gerektirir. Tekrar oranı yüksek küçük nesnelerde önce instancing sonucuna bak. |
| Sampler feedback | Büyük harita dokularında gerçekten okunan mip seviyelerini izlemek için aday. DDJ içeriğinin parçalı okunabilirliği ve sayfa yönetimi önce doğrulanmalı. |
| DXR | Önce tek iç mekânda seçili yansıma deneyi. Animasyonlu kalabalıkta hızlandırma yapısı güncellemesi ve gürültü giderme maliyetini ayrıca ölç. Düz su için mevcut düzlemsel yansıma kontrol grubudur. |

D3D12'de özellikleri model adına göre açma. CheckFeatureSupport ile OPTIONS5, OPTIONS6, OPTIONS7 ve shader modelini sorgula. Desteksiz işlevler için klasik çizim, tam çözünürlük ve mevcut yansıma korunmalı. [DirectX 12 Ultimate özellikleri](https://devblogs.microsoft.com/directx/announcing-directx-12-ultimate/) ve [özellik sorguları](https://learn.microsoft.com/en-us/windows/desktop/api/d3d12/ne-d3d12-d3d12_feature).

### FSR, XeSS, DLSS ve kare üretimi

1. Önce yerel çözünürlükte zamanlama yap. GPU süresi çözünürlükle belirgin düşüyorsa ölçekleme adayıdır. Pazar CPU ile sınırlıysa iç çözünürlüğü düşürmek nesne gönderimini hızlandırmaz.
2. Ortak zamansal girişleri üret. UI'sız renk, derinlik, kamera jitter değeri, önceki ve güncel kamera/nesne dönüşümleri, animasyon için önceki kemik pozu ve hareket vektörleri gerekir. Ölçek, işaret, derinlik yönü ve jitter sözleşmesini seçilen SDK'ya uyarla. Işınlanma, kamera kesmesi ve geçersiz geçmişte birikimi sıfırla. Parçacıklar için desteklenen reaktif maskeyi dene.
3. RX 6650 XT için ilk karşılaştırma yerel görüntü ve desteklenen bir FSR yolu olsun. Hangi SDK sürümünün hangi algoritmayı açtığını çalışırken doğrula. Intel XeSS ve NVIDIA DLSS ayrı sağlayıcılar olarak sınanmalı. Yerel AMD kart NVIDIA DLSS doğrulaması sağlamaz. Seçilen dağıtımın API, işlemci mimarisi, sürücü ve lisans koşulları entegrasyon öncesi doğrulanmalı.
4. Kare üretimini son aşamaya bırak. Gerçek çizilen kare hızını, sunulan kare hızını ve giriş gecikmesini ayrı raporla. Kaydırılan sohbet, hızlı dönen kamera, parti isimleri ve saydam büyülerde iz kalması kabul edilmemeli. Simülasyon ve ağ güncellemesi üretilen karelere bağlanmamalı.

Kaynaklar için [AMD FSR girişleri ve reaktif maske](https://gpuopen.com/manuals/fidelityfx_sdk/techniques/super-resolution-upscaler/), [AMD güncel yükseltme seçenekleri](https://gpuopen.com/amd-fsr-upscaling/), [Intel XeSS rehberi](https://www.intel.com/content/www/us/en/developer/articles/guide/xe-super-sampling-developer-guide.html) ve [NVIDIA DLSS](https://developer.nvidia.com/rtx/dlss) incelendi.

## D. Yayına geçiş kontrolü

- Her yama için `build.cmd FAST=1 client` ile x86 derleme, eski ayar dosyasıyla açılış, özellik kapalıyken referans görüntü ve açıkken karşılaştırma.
- Alt+Tab, pencere/tam ekran, çözünürlük değişimi, aygıt kaybı, tahsis hatası, karakter seçimi, bölge boşaltma ve normal çıkış. Kayıp aygıttan kalan sorgu veya yüzey bulunmamalı.
- Aynı rotada en az bir düşük kapasiteli sistem ve hedef AMD sisteminde sınama. NVIDIA ve Intel yolları yalnız ilgili donanım sonuçlarıyla doğrulanmalı.
- Hatalı özellik tek başına kapanabilmeli. Başlangıçta yeni hedef oluşturulamazsa önceki çalışan yol korunmalı. Sonuç kaydına sürüm, aygıt, sürücü, çözünürlük, seçenekler, sahne ve ölçüm dağılımını ekle.

# Çizim mimarisinin karşılaştırması

[Özet](README.md) · [Deney planı](02-Uygulama-ve-test.md)

İnceleme yerel kaynaklardaki seçili PC çizim yollarını izler. GTA ağacında konsol, geliştirme ve farklı kalite dalları birlikte bulunuyor. Bir fonksiyonun varlığı her platformda etkin olduğunu göstermez. Bu ağacın güncel perakende GTA V Enhanced sürümüyle eşleşmesi bilinmiyor. Aşağıdaki konumlar doğrulanmış kaynak bulgularıdır. Yorum ve öneriler ayrı belirtilmiştir.

| Kısaltma | Kök |
|---|---|
| G | `C:\Users\semih\Desktop\gtavsp\GTAV Source\src\dev_ng\game` |
| R | G altında `renderer` |
| B | `C:\Users\semih\Desktop\gtavsp\GTAV Source\src\dev_ng\rage\base\src\grcore` |
| C | `SilkroadOnline/Client/client` |
| W | `SilkroadOnline/Client/Landscape/MapEngine` |

## 1. Aygıt ve kare sınırları

**GTA V.** B/device_d3d11.cpp:1308–1438 özellik düzeyleri ve bağdaştırıcı seçenekleriyle aygıt, sunum zinciri ve bağlam oluşturuyor. Seçilen düzeyi ayrıca işliyor. B/rendertarget_d3d11.cpp:1106–1122 çok örnekli hedefin çözümünü ayırıyor. B/stateblock.cpp:1661–1696 derinlik ve stencil durumunu tanıtıcıyla yönetiyor. Bu ayrım, ekran çözünürlüğü, örnekleme ve geçiş durumlarını birbirinden bağımsız değiştirmeye imkân verir.

**OldSro.** C/Engine_3D/CGFXVideo3d.cpp:66–68,146–177 üzerinde MIXED_VP ayarları, Direct3DCreate9 ve Initialize3DEnvironment görülüyor. C/Renderer/CD3DApplication.cpp:661–688,843–866 sunum parametrelerini ayarlardan kuruyor, aygıtı D3DCREATE_MULTITHREADED ile açıyor. C/Engine_3D/CGFXVideo3d.cpp:275–279,369–417 kayıp aygıt ve ekran modu akışı için önemli. Pencere modu değişiminde aygıt parametrelerinin sabit kaldığı yol mevcut. Sırf ayar değerinden gerçek VSync veya MSAA sonucu çıkarılamaz.

**Oyun içi ana akış** aşağıdaki sırada doğrulandı.

| Aşama | Kaynak ve davranış |
|---|---|
| Güncelleme | C/Core/CGFXMainFrame.cpp:205–227 oyun ve çizim zamanlayıcılarını ayrı kontrol ediyor. 293'teki Sleep pasif pencere dalında. |
| Gölge hazırlığı | C/Core/CGFXMainFrame.cpp:297 ve .h:54 üzerindeki 0x805, C/Scenes/CPSMission.cpp:74,299–303 ile eşleşiyor. Gölge hedefleri ana BeginScene öncesinde hazırlanıyor. |
| Dünya | C/Core/CGFXMainFrame.cpp:298–301 → C/Scenes/CPSMission.cpp:307–312 yükleme kontrolü → C/World/CGWorld.cpp:145–148 → W/SWorld.cpp:3060–3094. |
| Görüntü | SWorld::Draw filtreleri kuruyor, glow yakalamayı başlatıyor, gökyüzü renklerini güncelliyor, DrawWorldScene ve ApplyGlow çağırıyor. Koşullu güneş parlaması daha sonra geliyor. |
| Arayüz ve sunum | C/Core/CGFXMainFrame.cpp:302–308 ile C/Core/CGame.cpp:635–643. 2D hazırlık, süreç arayüzü, kök pencereler, overlay, EndScene ve Present. |

**Sonuç.** GPU ölçümünü yalnız ana BeginScene içine koymak gölge maliyetini dışarıda bırakır. Son görüntü filtresi tüm dünyayı kapsayacaksa güneş parlaması sonrasına, 2D mesajından önceye yerleşmeli. C/Scenes/CPSTitle.cpp:251, CPSCharacterSelect.cpp:546 ve iki CPSCharacterCreate sınıfı da Draw çağırdığı için giriş ekranı regresyon kapsamındadır.

## 2. Sahne taraması ve çizim listeleri

**GTA V.** R/Renderer.cpp:566–577 aşama yöneticisini ve sahne taramasını başlatıyor. 847–912 arasında taranan aşamanın gölge, G-buffer, ayna veya hata ayıklama listesi olduğu ayrıştırılıyor. 1605–1627 görünürlük listeleriyle aşama bitleri eşleniyor. R/PostScan.cpp:1261,1465–1536 dış mekân görünürlüğü, LOD sıralama değeri ve ekrandaki sınırlama işlemlerini gösteriyor. Ana kamera için görünmeyen bir nesne yansımada veya gölgede gerekli olabilir.

**OldSro.** W/SWorld.cpp:2678–2796 yönlendirilmiş kutuyu görüş hacmine karşı sınıyor, geçiş durumunu ve yükseklik kuyruğunu kullanıyor. 2650–2675 ana sahne ve yansıma kuyruklarını ayırıyor. C/Objects/CObjRenderer.cpp:282–286 RenderItems çağrısını RenderObjects'a geçiriyor.

**Önemli sınır.** C/Objects/CObjRendererVS.cpp:890–924 sırasıyla sis değiştiren özel nesne, callback, hareket ve nesne ışığı kararları içeriyor. Tüm listeyi doku adına göre sıralamak sonraki modelin sisini veya ışığını değiştirebilir. Önce nesne başına yan etkileri belirle. Sadece aynı sis ve ışık alanında kalan, callback içermeyen opak nesneleri grupla. Alfa geçişini, seçili nesne vurgusunu ve ekipman efektlerini ayrı tut.

## 3. Tekrarlı geometri ve animasyon

**GTA V.** R/Entities/InstancedEntityRenderer.cpp:97–109,230–267 modelin LOD bilgisini, toplu çizim işaretlerini ve örnek tamponu kurulumunu ayırıyor. R/RenderListBuilder.cpp:1676–1815 gölge nesneleri için örneklemeli çizim modunu açıp kapatıyor. B/device_d3d11.cpp:3721–3730 GPU tamponundan dolaylı çizim komutu alabiliyor. Bu çağrının varlığı bütün sahnenin GPU tarafından elendiğini kanıtlamaz.

**OldSro.** C/Core/CGlobalObj.cpp:100–114 otomatik seçimde VS sürümü, sabit sayısı ve aygıt türüne bakıyor. C/Objects/CObjRendererVS.cpp:348–362,450,540–555 donanım ve yazılım dalları, matris sabitleri ve önbellekli geçiş içeriyor. C/Objects/CObjRenderer.cpp:141–164 tampon kurulumu da bu karara bağlı. Karakterlerin tamamının CPU üzerinde işlendiği varsayımı desteklenmiyor. C/Renderer/CVBDynamic.cpp:71–96 zaten NOOVERWRITE ve sarımda DISCARD kullanıyor.

**Aktarım.** İlk örnekler aynı mesh, alt mesh, malzeme, LOD ve çizim durumunu paylaşan taş, sütun ve çitler olmalı. Karakterlerde önce kemik sabiti yükleme sayısı, animasyon güncelleme süresi ve ekipman başına çizim sayısı ölçülmeli. Uzak karakterlerin yalnız görsel poz güncellemesini seyrekleştirmek denenebilir. Hedefleme, hareket, olay ve hasar zamanlaması aynı kalmalı.

## 4. Görünürlük sonucunun zamanı

**GTA V.** R/OcclusionQueries.cpp:48–70,506–512,589–617,640–650 okuma ve yazma indekslerini döndürüyor, gönderilme durumunu kontrol ediyor ve sonuç için ayrılmış piksel sayısını yayımlıyor. B/device_d3d11.cpp:6460–6472 içindeki okuma bir kez GetData çağırıyor. S_OK gelmezse false dönüyor. Bu bulgu incelenen sorgu yoluna aittir.

**OldSro.** C/Objects/CObjRenderer.h:36 ve .cpp:473–527 üzerinde 500 ms eşiği aşılınca uygun parçacıklar ve test noktaları eş sırayla toplanıyor. C/Core/CVisibleChecker.cpp:46–48,74–87,117–126 tek sorgu üzerinde her nokta için çizim yapıp S_FALSE sürdükçe D3DGETDATA_FLUSH ile bekliyor. Sonuç noktanın x alanı üzerinden görünürlük alfasına gidiyor. Bu, genel dünya nesnelerinin elenmesinden ayrı bir yol.

**Türetilmiş risk.** N uygun noktada N sonuç bekleme noktası oluşur. Sürücü gecikirse ana iş parçacığı yeni çizim gönderemez. Gerçek gecikme ve sorgu sayısı bilinmiyor. [Microsoft sorgu durumları](https://learn.microsoft.com/en-us/windows/win32/direct3d9/queries) uyarınca hazır olmayan sonuçla sıfır piksel farklı durumlardır. Yalnız FLUSH bayrağını kaldırıp döngüyü bırakmak da doğru çözüm olmaz.

## 5. Işık, gölge ve derinlik

**GTA V.** R/Deferred/GBuffer.cpp:191–232,472–533 derinliği ve farklı renk hedeflerini yönetiyor. R/RenderPhases/RenderPhaseDefLight.cpp:1021,1097,1536–1616 opak geometri, kenar işaretleme, ortam/yön ışığı, bitki, uzak ışıklar ve sahne ışıklarını ayrı komutlarla işliyor. R/Lights/TiledLighting.cpp:400–415,525,627–711 ekran karoları ve çizim tamponlarını yönetiyor. R/SSAO.cpp:3073–3077,3338–3388,3523 alternatif hesaplama, derinlik küçültme, iki yönde kenar koruyan filtre ve zamansal seçenek içeriyor. Her dalın aynı anda çalıştığı varsayılmadı.

R/RenderPhases/RenderPhaseCascadeShadows.cpp:1747–1787,10703–10710,11632–11758 kamera aralığı, bölme ağırlığı, kademeli gölge pencereleri ve parçacık listelerini ayrı ele alıyor. Yakın alana daha çok örnek ayırmak ve uzak gölge üreticilerini azaltmak buradan alınabilecek fikirler.

**OldSro.** W/SWorld.h:75 üst sınırı 10 slot olarak tanımlıyor. W/SWorld.cpp:3411,3922–3963,3970–4079,4802–4810 uzaklık anahtarı sınırı 3000, basit izdüşüm ve ayrıntılı siluet yollarını gösteriyor. Anahtarı metreye dönüştürmek için yeterli kanıt yok. Ayrıntılı dalda 96² ortak hedefe her uygun model için ayrı BeginScene/EndScene uygulanıyor. D3DXLoadSurfaceFromSurface ile 32² yönetilen slot dokusuna filtreli aktarım yapılıyor. Sonra siluet araziye yansıtılıyor.

**Sonuç.** Sadece 96² hedefi büyütmek son dokunun 32² sınırını korur. Slot kopyası ve sahne geçişleri ölçülmeli. Sürücünün veriyi hangi bellek yolundan aktardığı bilinmiyor. Önce renk atlasıyla mevcut görünümü iyileştir. Gerçek yönlü gölge için ışık uzayı derinliği ve alıcı malzemeler ayrıca gerekir. Çok ışıklı sahne ölçülmeden tam G-buffer maliyetini üstlenmek için gerekçe yok.

## 6. Arazi, su ve ekran efektleri

**Arazi.** G/shader_source/Terrain/terrain_uber_4lyr.fx:2–19 normal haritası, teğet ve uzaklığa bağlı renk harmanlama seçenekleri içeriyor. W/SWorld.cpp:1119–1122,1186–1224,1281,1492–1497,3077 farklı aşamalarda sampler rolleri ve mip davranışını değiştiriyor. Arazi bias değeri -0.5. C/Core/CGame.cpp:199–204,619 ve C/Core/CRStateMgr.h:78–85 sıfırlama ve önbellek açısından önemli. Global AF ayarı sonraki doğrusal yazımlarla ezilebilir. Normal haritası için önce UV, teğet yönü ve sanatçı kaynaklarını denetle. Eksik malzemelerde mevcut renk yolu kalmalı.

**Su.** R/RenderPhases/RenderPhaseWaterReflection.cpp:178–181,3153–3181 yansıma için nesne sınıfına özgü LOD ve alfa elemesi barındırıyor. G/shader_source/Water/water.fx:149–192 normal üretimini, water_common.fxh:966–993 bakış açısına bağlı yansıma ağırlığını gösteriyor. W/SWorld.cpp:1458–1471,2984–3055,4863–4873 mevcut 512² hedefe kırpma düzlemi ve aynalanmış kamera ile DrawWorldScene çağırıyor. Parçacıklar geçici kapanıyor. Esas deney yansımadaki nesne sayısını azaltmak. Hedefi küçültmek CPU çizim sayısını tek başına azaltmaz.

**Parlama ve AA.** R/PostProcessFX.cpp:10510–10558,10764–10767,11560–11578 farklı ölçeklerde bloom hedefleri ve FXAA yolu içeriyor. W/SWorld.cpp:3158–3278,4771–4795 tam boy A8R8G8B8 görüntü, iki 512² hedef, eşik, yatay ve dikey bulanıklaştırma kullanıyor. Dörtgen koordinatları da sabit boyuta bağlı. W/SWorld.cpp:1040 ışık ölçeğini glow seçeneğine göre değiştiriyor. Glow açık/kapalı görsel karşılaştırmasında parlaklık değişimini ayrıca kaydet. C/Windows/CIFOption_Video.cpp:75–80 ve CNIFOption.cpp:718–728 mevcut seçenek etiketlerini gösteriyor. Etiket varlığı AF veya modern bloom uygulamasını doğrulamaz.

## 7. Bellek ve kaynak ömrü

G/streaming/populationstreaming.cpp:536–567,1720,5537–5541 karakter ve araç modelleri için ana bellek ve video belleği bütçelerini ayırıyor. OldSro karşılığı bölge, karakter, ekipman, parçacık ve arayüz sınıflarına ayrı sayaç koymak. İlk azaltılacaklar uzak bölgenin yüksek mip seviyeleri ve görünmeyen kozmetik kaynaklar olmalı.

C/Scenes/CTextureLoadingManager.cpp:27–56,242–320,345–385 çalışan iş parçacığının kuyruk aldığını, D3DX üzerinden doku oluşturduğunu ve teslimden önce kayıt/yükleme kontrolü yaptığını gösteriyor. [D3DCREATE_MULTITHREADED kilit maliyeti](https://learn.microsoft.com/en-us/windows/win32/direct3d9/d3dcreate) ölçülebilir. Çalışan iş parçacıkları aygıta erişirken bu bayrağı kaldırmak risklidir. C/Core/CGame.cpp:592–631 kayıp, geri yükleme ve silme akışını yönetiyor. [Önceki kapanış hatası](../knowledge/client-shutdown-region-cache.md) nedeniyle her yeni kaynak için bölge boşaltma, kuyruk iptali ve yönetici ömrü birlikte test edilmeli.

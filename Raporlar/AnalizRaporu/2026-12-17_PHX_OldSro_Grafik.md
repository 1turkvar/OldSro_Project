# PHX ve OldSro grafik karşılaştırması

17 Aralık 2026 · OldSro çalışma ağacı, HEAD `6b7aed6` ve yerel değişiklikler dahil

**En belirgin fark su, gökyüzü ve parçacıklarda.** PHX, dalga yüksekliğini zaman içinde hesaplıyor, gökyüzü için üç tablo ve üç boyutlu bulut gürültüsü hazırlıyor. Parçacık shader’ı sahne derinliğini okuyabiliyor. OldSro’da aynalanmış kamera, kaplama tabanlı su, renkli gök kubbe ve hareketli bulut katmanı var. İki istemci arasında FPS veya görüntü kalitesi sıralaması yapacak canlı ölçüm yok.

## Kapsam ve kanıt

`../decompile phx_client/Decompile Code/decompile-index.json` içinde 290 kaydın 271’i C çıktısı, 18’i harici, biri başarısız. 260 C dosyası uyarı veya bozuk komut kalıbıyla eşleşti. Bu sayı tek başına kullanılamaz işlev sayısı değildir. UPX girişindeki `functions/0x1419e9bf0.c` grafik motorunu açıklamıyor.

Orijinal x64 `phx_client.exe` çalıştırılmadı. UPX 5.3.1 ile ayrı kopya açıldı. Ghidra 12.2 ile dokuz adres bölgesi hedefli çözümlendi. Shader metinleri ve RIP göreli başvurular ayrıca incelendi. [93 adres kaydı](2026-12-17_PHX_Grafik_Kanit.csv) açılmış kopyaya aittir. CSV’deki adresler onaltılık. `PdataStartVA` Windows unwind aralığı başlangıcıdır, bölünmüş kodda gerçek fonksiyon girişi olmayabilir. `LeaVA` başvuru komutu, `TextVA` metin adresidir. Aşağıdaki dosya konumları ise VA değildir.

| Kopya | SHA-256 |
|---|---|
| Orijinal | `E1C9CF914A67F365EE35707DB4C3C8F0BD0EEF4BF21C68600D1CB7454B2F7195` |
| Açılmış | `4592D5EF57E7ADCD51C2C990A8159353008380443A82C7F2BE542D2E455E4A72` |

Kod ve shader hesabı ilgili işlemin bulunduğunu gösterir. Shader kaydı yükleme desteğini, `UIIT_PX_VID_*` metni yalnız seçenek adını gösterir. Varsayılan ayarlar, bir sahnede hangi geçişlerin çalıştığı ve tam PHX çizim sırası bilinmiyor. OldSro yolları `SilkroadOnline/Client/` altındadır. Aşağıda `MapEngine`, `Landscape/MapEngine` dizinini ifade eder.

## 1. Kare üretimi ve grafik aygıtı

- **PHX** — `0x14021DEA0` GPU ve bgfx sonuçlarını kontrol ediyor, `0x14024BC10` üzerinden shader hazırlığını çağırıyor. Başarısızlıkta desteklenmeyen arka uç için hata yolu var. `0x140221180` içinde arka tampon boyutu ve çizim sayısı raporlanıyor. `vs_ff`, `fs_ff`, `vs_d3d9`, `fs_d3d9` birlikte kayıtlı. Eski malzeme ve shader davranışlarını taşıyan bir uyumluluk katmanı olduğu çıkarılabilir. Bunlar aktif aygıtın D3D9 olduğunu kanıtlamaz.
- **OldSro** — `client/Renderer/GraphicsBackend.h:10–14` D3D9, deneysel D3D9On12 ve deneysel Native D3D11 seçeneklerini ayırıyor. `MapEngine/SWorld.cpp:2527 DrawOutdoorWorld` kamera matrislerini kuruyor, araziyi, görünür nesneleri ve mesafe sıralı nesneleri işliyor. D3D11 kaydı su öncesinde boşaltılıyor. Ana geçiş yansımalı veya düz suyu seçiyor. Yansıma geçişi tekrar su çizmiyor.
- **Sonuç** — OldSro’da mevcut sahne sırasını koruyarak D3D11 tarafına yeni geçiş eklenebilir. PHX’teki shader kayıt sırasını doğrudan kare sırası olarak kullanmak hatalı olur.

## 2. Arazi, kaplama ve malzeme

| Konu | PHX | OldSro |
|---|---|---|
| Zemin | `UIIT_PX_VID_SURFACE_DETAIL`, `TESSELLATION`, `GROUND_SNOW`, `RAIN_PUDDLES` seçenek adları var. Arazi katmanı birleştirme algoritması ve üçgen artışı doğrulanmadı. | `SWorld.cpp:1310 RenderTerrainPasses` blok dönüşümünü kuruyor. Katmanın alfa atlası ve karo gruplarına ait dokular kullanılıyor. Aynı karo dokusu tekrar bağlanmıyor. |
| Model | `0x14094B770` aralığında `NORMALBUMP_WEIGHT`, `NOWEIGHT`, `LIGHTMAP`, yerel ışık ve gölge varyantları var. | `client/Objects/CObjRendererVS.cpp:358–376` lightmap için UV düzeni ve shader tanımlarını belirliyor. Her modelin iki motorda aynı normal haritasını kullandığı doğrulanmadı. |
| Doku | DDJ yolları, `UIIT_PX_VID_ANISO` ve `TEXTURE_SHARP` mevcut. Gerçek filtre katsayısı, mip üretimi ve akış bütçesi bilinmiyor. | `client/FileSystem/CDDJFile.cpp:99` mip seviyelerini kopyalıyor. `NativeGraphics/Layers11.inl:15–57` BGRA ve BC1/2/3 ile mip ve hacim dokularını işliyor. |
| Filtre | PHX için 16× varsayımı yapılamaz. | `NativeGraphics/WorldResources.inl:67–78` 16× anizotropik filtreyi deniyor, oluşturamazsa doğrusal filtreye dönüyor. `WorldRender.inl:105` canlı, özel shader kullanmayan Material2D ile sınırlı. `FramePasses.inl:124` bulutlarda aynı örnekleyiciyi seçiyor. Su kendi örnekleyicisini kullanıyor. |

Önce eğik yolda, uzaktaki yazılı tabelada ve yaprak kenarında mip geçişleri ölçülmeli. Her materyale keskinlik eklemek uzakta titreşimi artırabilir. PHX’in daha yüksek çözünürlüklü kaplama kullandığına dair kanıt bulunmadı.

## 3. Su yüzeyi ve yansıma

**PHX.** `0x14024C1BE` ve `0x14024C1D1` dalga adımı ve etki ekleme shader’larına başvuruyor. `0x14023B1FA` dalga hedefi oluşturulamadığında kullanılan hata metnine gidiyor. Açılmış dosyada `0x100A043` çevresindeki GLSL’den türetilen sade hesap aşağıdadır.

```text
eğrilik = sol + sağ + üst + alt − 4 × merkez
yeniHız = (hız + katsayı × eğrilik) × hızSönümü
yeniYükseklik = (merkez + yeniHız) × yükseklikSönümü
```

Sönüm kenara uzaklıkla değişiyor. Mutlak hız ve yükseklik toplamı yaklaşık 0,0002 altındaysa ikisi sıfırlanıyor. `0xFE4DCA` çevresinde SSR shader’ı `s_ripple` dokusunu iki eksende ±1/256 UV adımıyla okuyup farkı yüzey eğimine katıyor. Bu adım tek başına hedef çözünürlüğünü ispatlamaz. `fs_hiz`, `fs_ssr`, `fs_shore` kayıtlı. Dalga kaynağının ayak, binek veya yağmur olaylarından hangileri olduğu bilinmiyor.

**OldSro.** `SWorld.cpp:1516,2914,3110,5084–5107` düz suyu ve aynalanmış kamerayı ayrı yönetiyor. Normal hedef 512², D3D9On12 ve WaterOn12 açıkken 640² deneniyor. Hedef çifti kurulamazsa mevcut geçerli çift korunuyor veya 512² deneniyor. `WorldPost.inl:15` kamera, projeksiyon, bölge, su seviyesi ve su altı durumu aynıysa normalde bir, geliştirilmiş yolda üç kare yaşına kadar ve en fazla 40 ms yeniden kullanım sağlıyor.

`NativeGraphics/Water.hlsl` yansımayı projeksiyonla örnekliyor. Moda göre maske, renk, doku ve döndürülmüş bump sapması kullanıyor. `LivePasses.inl:33–75` uyumlu parçaları en çok 32’li grupluyor. İncelenen yolda PHX’teki gibi önceki yükseklik ve hızı taşıyan alan bulunmadı. Aynalı kamera ekran dışında kalan nesneleri de yansıtabilir. SSR yalnız ekranda bulunan veriyi kullandığından mevcut yansımayı tamamen kaldırmak görüntü kaybına yol açabilir.

## 4. Gökyüzü ve atmosfer

**PHX.** `0x140245180` üç eksende 64’er adım ve hücre başına dört bayt yazıyor. `0x1402455B0` dokuyu `sky_cloud_noise_3d` olarak adlandırıyor. Ham veri 1 MiB. `0x14024635F/378/391` aynı adres bölgesinde geçirgenlik, çoklu saçılma ve görüş tablolarına başvuruyor. Üç hedef kontrol ediliyor, başarısızlıkta temizleme yolu var. `fs_skylut_t/ms/view`, `fs_sky`, `fs_sun`, `fs_flare` kayıtları ve `0x10B04AB` konumunda hacim örneklemesi var. Tek başına bu veri tam hacimsel bulut ışın yürütmesini kanıtlamaz.

**OldSro.** `MapEngine/SAtmosphere.cpp:189,412,493,539` gök kubbe geometrisini, ufuk ve tepe renklerini, gök ve bulut çizimlerini ayırıyor. `client/Renderer/NativeDraw.inl` ve `NativeGraphics/Primitive.hlsl` renk, kayan bulut UV’si ve sis davranışını taşıyor. İncelenen gökyüzü yolunda üç atmosfer tablosu bulunmadı. İlk uyarlamada mevcut saat ve bölge renkleri korunmalı. Güneş açısı veya hava değiştiğinde tablolar yenilenmeli.

## 5. Efektler, gölge ve son işlem

- **Parçacıklar.** PHX `0x14024D637` ile `u_soft` kaydına başvuruyor. `0x10335FE` çevresinde sahne derinliği okunuyor, dönüştürülmüş derinlik ile parçacık uzaklığı farkı geçiş mesafesine bölünüp 0–1 aralığına sıkıştırılıyor. Karışım moduna göre RGB veya alfa azalıyor. OldSro `client/Effects/CEFRenderSystem.cpp:91–183` geometriyi topluyor ve D3D11’de `LiveScene::Primitive9` yolunu deniyor. `client/Core/CScreenDistortion.cpp:100` ekranı deformasyona uğratıyor. İncelenen shader’larda yüzey kesişimini bu şekilde yumuşatan derinlik hesabı bulunmadı.
- **Gölge.** OldSro `SWorld.cpp:3925,4102,4148` izdüşüm, decal ve gölge hedeflerini yönetiyor. PHX `0x140260D00` aralığında Vulkan hızlandırma yapısı işlevlerini arıyor. `vkCreateAccelerationStructureKHR` başvurusu ve RT seçenekleri var. Canlı RT gölgesi, zorunlu Vulkan kullanımı ve performansı doğrulanmadı.
- **Son işlem.** OldSro `MapEngine/WorldPost.hlsl` ve `WorldPost.inl` parlak alan seçimi, bulanıklaştırma, birleştirme ve FXAA içeriyor. PHX’te FXAA ve bloom yanında üç SMAA aşaması, AO, AO birleştirme, ton eşleme, sis ve ışık huzmesi shader kayıtları var. Bu kayıtlar aynı anda çalıştıklarını göstermez. Ton eşleme adı HDR monitör çıkışını doğrulamaz.

## 6. Uyarlama ve test önceliği

| Sıra | Değişiklik önerisi | Kabul kontrolü |
|---|---|---|
| 1 | D3D11’de opak sahne derinliğini okunur hale getirip önce duman ve tozda yumuşak kesişim uygula. | Duvar ve zeminde sert kesik kaybolmalı. Eklemeli parıltı, su, UI ve yansıma etkilenmemeli. MSAA ve hedef yenileme sınanmalı. |
| 2 | Suya iki dönüşümlü yükseklik ve hız dokusu ekle. Dalga eğimini mevcut bump sapmasına kat. SSR’yi ayrıca dene. | Sakin su, kıyı, binek geçişi, kamera dönüşü ve bölge atlaması sınanmalı. Eski dalga yeni bölgeye taşınmamalı. |
| 3 | Gökyüzü tablolarını ve bulut gürültüsünü ayrı kalite seçeneği olarak uygula. | Şafak, öğle, gece, sis ve su yansımasında ufuk rengi ve güneş yönü uyuşmalı. |
| 4 | Malzeme bazlı filtre denemesi, ardından SMAA ve AO için ayrı açma kapama testleri yap. | Yol titreşimi, yaprak kenarı, karakter çevresinde hale ve UI netliği kontrol edilmeli. |
| 5 | RT ve tessellation öncesinde GPU sürelerini ve donanım desteğini ölç. | Destek yokken mevcut çizim sürmeli. Sadece seçenek adından uygulama kararı verilmemeli. |

Aynı çözünürlük, kamera rotası, saat ve kalabalıkla ısınma sonrası üçer 60 saniyelik kayıt önerilir. CPU ve GPU kare süresi, p95/p99, geçiş başına çizim sayısı, hedef belleği ve eş kare görüntüleri birlikte karşılaştırılmalı. PHX çalıştırılmadı. OldSro kaynak kodu ve BinOut değişmedi. Bu çalışma statik analizdir.

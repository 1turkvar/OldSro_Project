# OldSro grafik iyileştirme raporu

15 Aralık 2026 · Çalışma ağacı 6dc3395 ve yerel değişiklikler · Kaynak incelemesi

**İlk prototip için önerim, parçacık görünürlük sorgularını beklemeden işlemek ve araziye seçilebilir anizotropik filtre eklemek.** İlk değişiklik kare süresindeki sıçramaları, ikincisi eğik açıdaki yol ve zemin bulanıklığını hedefler. Ayrı anahtarlarla sınanmalı. Sonraki adaylar gölge atlası, su yansımasının maliyeti ve opak nesnelerin toplu çizimi.

- [GTA V ve OldSro kaynak karşılaştırması](01-Kaynak-analizi.md) iki motorun çizim aşamalarını, dosya ve satır kanıtlarını, aktarılabilecek tasarımları içerir.
- [Uygulama ve ölçüm planı](02-Uygulama-ve-test.md) ilk yamaların sınırlarını, modern GPU seçeneklerini, kabul ölçütlerini ve geri dönüş yollarını içerir.

## Hangi sorunda nereden başlanmalı?

| Gözlenen belirti | Doğrulanmış mekanizma | İlk deney | Karar ölçütü |
|---|---|---|---|
| Yoğun efektte aralıklı takılma | Belirli parçacıklar için 500 ms eşik ve nokta başına bekleme | Sorgu süresi ve test sayısını aynı karede izle | Sıçramalar eşleşiyorsa gecikmeli sonuç |
| Pazarda düşük FPS | VS yolunda nesne döngüsü, nesneye özel durum ve callback | Çözünürlüğü düşür, çizim sayısı ve CPU süresini karşılaştır | CPU çizim yükü yüksekse opak gruplama |
| Eğik zeminde bulanıklık veya titreşim | Doğrusal filtre ve -0.5 mip bias | Aynı kamera rotasında 4×/8×/16× AF ve sıfır bias | Hareket halinde daha az titreşim ve okunaklı doku |
| Karakter gölgelerinde pikselleşme | 96×96 ara hedef, 32×32 son doku | Aynı slot sayısıyla atlas karşılaştırması | Siluet kalitesi, CPU kopya süresi ve GPU süresi |
| Su kıyısında düşüş | Aynalanmış ikinci dünya çizimi | Yansıma açık/kapalı, her geçişte ayrı nesne sayısı | Darboğaza göre LOD veya hedef boyutu |
| Yüksek çözünürlükte parlama ve bellek baskısı | Tam boy renk hedefi, iki sabit 512² hedef | En-boy oranını koruyan küçük hedefler | GPU süresi, bellek ve parlama genişliği |

Belirtiler test senaryosudur. Bu makinede gözlenmiş arızalar veya ölçülmüş kazançlar olarak okunmamalı.

## Yerel sınırlar ve karar

Windows ekran bağdaştırıcısı sınıfı kayıtlarında **AMD Radeon RX 6650 XT**, sürücü **32.0.21045.29003** görüldü. [AMD ürün bilgisi](https://www.amd.com/en/products/graphics/desktops/radeon/6000-series/amd-radeon-rx-6650-xt.html) bu modeli 8 GB olarak listeliyor. Etkin oyun bağdaştırıcısı ve o anki kullanılabilir bütçe bilinmiyor. Başlangıçta D3D9 AdapterOrdinal, GetAdapterIdentifier, aygıt türü, VS/PS sürümü, MaxAnisotropy, çözünürlük ve PresentInterval birlikte kaydedilmeli.

Yerel `BinOut/Client_Bin/sro_client.exe` PE başlığında Machine = 0x014C, Characteristics = 0x0103. 0x0020 biti kapalı. SHA-256 değeri `B2C7A96F57D680D61EA72BC95DE610C9926CB012CCAB9115DC152C57198DBC81`. Bu dosyanın incelenen kaynaklarla aynı derleme olduğu doğrulanmadı.

**Türetilmiş sınır** mevcut dosyada kullanıcı sanal adres alanı 2 GiB. Ekran kartı belleği bu alanı genişletmez. Parçalanma nedeniyle tek parça tahsis daha erken başarısız olabilir. 64 bit Windows üzerinde ayrı bir /LARGEADDRESSAWARE denemesi için önce işaretli pointer dönüşümleri, üst bit bayrakları, havuzlar ve üçüncü taraf DLL'ler denetlenmeli. Bu değişiklik grafik yamasından bağımsız sınanmalı. [PE bayrakları](https://learn.microsoft.com/en-gb/windows/win32/debug/pe-format) ve [Windows bellek sınırları](https://learn.microsoft.com/en-us/windows/win32/memory/memory-limits-for-Windows-releases).

**Hedef** seçilen yenileme hızında kararlı kare süresi ve daha iyi görüntü. 60 FPS için 16,67 ms, 120 FPS için 8,33 ms, 144 FPS için 6,94 ms bütçe var. VSync, kare sınırlaması veya ana iş parçacığı beklemesi varken GPU'nun boş zamanı olabilir. Yüksek GPU kullanım yüzdesi tek başına başarı ölçütü olamaz.

**Mimari karar önerisi** mevcut x86/VC8 istemcide D3D9 iyileştirmelerini teslim edilebilir küçük adımlara ayır. Modern yol için önce tek sahnede D3D11 eşdeğerliğini dene. Hedef doğrudan DXR, mesh shader veya D3D12 odaklı bir yükseltici ise D3D11'in tamamını taşımadan ayrı x64/D3D12 fizibilitesine geç. İki tam motoru paralel sürdürme maliyetini üstlenmeden önce ölçüm yap.

Bu teslim yalnızca analiz ve proje hafızasıdır. Oyun kodu, grafik ayarları ve çalıştırılabilir dosya değişmedi. Derleme, canlı FPS ölçümü, görüntü karşılaştırması ve sürücü uyumluluk testi yapılmadı.

# OldSro • Windows x64 istemci geçiş planı

16 Aralık 2026 • Taslak • İlk teslim hedefi Windows AMD64 üzerinde çalışan yerel oyun istemcisi

**Önce mevcut DirectX 9 görüntüsünü ve oyun davranışını x64 üzerinde koru.** İlk teslim, mevcut sunucuyla giriş yapan, karakter seçen, dünyayı çizen, bölge değiştiren ve temiz kapanan istemcidir. İkinci teslim, bu istemcinin kalabalık bölgelerde ölçülmüş ve paketlenmiş sürümüdür. DX11 ve DX12 ayrı karar aşamalarıdır. Sunucu süreçleri ile launcher ilk aşamada x86 kalır.

Bu klasör planı içerir. Aşağıdaki x64 hedefleri, klasörler ve test araçları **öneridir**. Bugün çalıştırılabilen komutlar ayrıca belirtilmiştir. Bir aşamayı tamamlamak için ilgili kanıtı sakla. Derleme başarısı tek başına oynanabilirlik kanıtı sayılmaz.

## 1. Bugünkü durum ve kararlar

| Konu | Depoda görülen durum | x64 kararı |
|---|---|---|
| Derleme | [build.cmd](../build.cmd), [targets.py](../targets.py) ve [gen_ninja.py](../tools/gen_ninja.py) ile VC++ 2005 SP1, Ninja, x86 | x86 yolunu koru. Aynı kaynak listesinden bağımsız AMD64 hedefi üret. |
| Bellek | İncelenen BinOut/Client_Bin/sro_client.exe PE başlığı Machine 0x014C, Characteristics 0x0103, LAA biti kapalı. targets.py içinde /LARGEADDRESSAWARE açıkça GameServer bağlantısına verilmiş. | Mevcut istemcinin 2 GiB kullanıcı adres alanını başlangıç kabul et. Bu değer süreç RAM tüketimi veya VRAM miktarı değildir. [Microsoft bellek sınırları](https://learn.microsoft.com/en-us/windows/win32/memory/memory-limits-for-windows-releases) |
| Grafik | [CD3DApplication.cpp](../SilkroadOnline/Client/client/Renderer/CD3DApplication.cpp) ve [CGFXVideo3d.cpp](../SilkroadOnline/Client/client/Engine_3D/CGFXVideo3d.cpp) D3D9 cihazı, Reset ve Present akışını yönetiyor. | D3D9 x64 ile başla. İlk karşılaştırmada çözünürlük ve sunum aralığını değiştirme. |
| Parçacıklar | [CVisibleChecker.cpp](../SilkroadOnline/Client/client/Core/CVisibleChecker.cpp) satır 49 GetData çağrısında bayrak 0. Geciken sorgular için mevcut asenkron yol var. | Bekleme döngüsü ekleme. Kimlik, süre aşımı ve cihaz kaybını yeniden sına. |
| Gölge | [SWorld.cpp](../SilkroadOnline/Client/Landscape/MapEngine/SWorld.cpp) satır 3501 ayrıntılı hedef çözünürlüğü 128. Mevcut yol on ayrı 128×128 hedef kullanıyor. | Önce bu çıktıyı koru. Atlas ve güneş için kademeli gölgeyi ayrı ölç. |
| Su | Aynı dosyada DrawReflectionTexture ve satır 6272 yansıma mesafesi 0,75 katsayılı. Uygun koşullarda 512×512 hedef bir sonraki çizimde en çok 40 ms içinde tekrar kullanılabiliyor. | İkinci çizimin kalan maliyetini ölç. Kamera hareketi ve görünürlükle güncelleme aralığını sınırla. |
| Zemin | SWorld.cpp satır 1301–1307 renk örnekleyicisinde yetenek sınırına göre en çok 16× AF kullanılıyor. | AF durumunun diğer geçişlere sızmadığını doğrula. |
| Kalabalık | [InstanceStream.h](../SilkroadOnline/Client/client/Renderer/InstanceStream.h) ve [CrowdRender.h](../SilkroadOnline/Client/client/Renderer/CrowdRender.h) mevcut. Statik, iskeletli ve yazı çiziminde toplama yolları var. | Örnek verisinin GPU düzenini sabit tut. Nesne adreslerini CPU tarafında tam genişlikte koru. |
| Efektler | [WorldPost.hlsl](../SilkroadOnline/Client/Landscape/MapEngine/WorldPost.hlsl) ve [mevcut grafik notu](../knowledge/client-graphics.md) bloom ve FXAA yolunu belgeliyor. | Bloom ve FXAA eşdeğerliğini test et. SSAO için önce güvenilir derinlik verisi sağla. |

**Kapsam ölçüsü.** SilkroadOnline/Client/client altındaki .cpp, .h ve .inl uzantılı 2.314 dosyada metin taraması 7.959 C_ASSERT satırı ve 28 GetWindowLong/SetWindowLong ailesi satırı buldu. Yorumlar ve etkin olmayan dallar dahil olabilir. Bu sayılar derleme hatası sayısı değildir. Ortak JMX_Library, Common, MapEngine ve üçüncü taraf kodları ayrıca incelenecek. Satır numaraları bu envanterin tarihine aittir.

## 2. Teslim sırası

| Sıra | Çıktı | Sonraki aşamaya geçiş |
|---|---|---|
| A • 01–03 | x86 referansı, envanter, bağımsız x64 derleme denemesi | Küçük AMD64 uygulaması çalışıyor, x86 dağıtımı değişmiyor. |
| B • 04–07 | Bellek altyapısı, dosya yöneticisi, Windows ve ağ uyumu | x64 modülleri aynı veriyi okuyor, arayüz ve paket testleri geçiyor. |
| C • 08–10 | İlk x64 D3D9 istemci | Başlangıçtan dünyaya girişe ve kapanışa kadar çalışıyor. |
| D • 11–13 | Ölçüm, dayanıklılık ve pilot paket | Karşılaştırılabilir günlükler ve denenmiş x86 geri dönüşü var. |
| E • 14–16 | Grafik iyileştirmeleri ve yeni API kararı | Her özellik ayrı maliyet ve görüntü kanıtıyla açılıyor. |

**Önerilen dizin düzeni.** Kaynaklar mevcut yerlerinde kalır. İkinci bir istemci kaynak ağacı oluşturma. x64 altında plan ve gözden geçirilebilir raporlar, build altında geçici nesneler, BinOut altında bağımsız çalıştırma dizini tut.

- x64/reports/ altında bağımlılık matrisi, yerleşim karşılaştırması, paket test özeti ve performans sonuçları.
- build/x64/debug ve build/x64/release altında ayrı Ninja grafikleri, OBJ, LIB, EXE, DLL, PDB ve manifestler.
- BinOut/Client_Bin_x64 içinde çalıştırılabilir dosya adı sro_client.exe, yerel GFXFileManager.dll ve gerekli x64 çalışma zamanı dosyaları. Ayrı klasör, aynı adlı x86 DLL ile çakışmayı engeller.
- Ham günlükleri, bellek dökümlerini, hesap bilgilerini ve oyun veri paketlerini kaynak kontrolüne ekleme. Raporda anonimleştirilmiş sonuç ve derleme kimliği kullan.

## A • Referans ve bağımsız araç zinciri

### 01 — x86 referansını dondur

1. Kaynak revizyonunu, yerel değişiklikleri, derleyici sürümünü, GPU sürücüsünü, ekran modunu, içerik sürümünü ve grafik ayarlarını kaydet. FAST ile üretim sürümünü ayrı tut. Aynı sürümde test edilecek karakter ve kamera rotasını belirle.
2. Mevcut komutları proje kökünde, açık istemcinin dağıtım dosyalarını kilitlemediği bir zamanda çalıştır. Standart derleme BinOut eşitlemesi yapar. Önce dağıtım EXE ve DLL dosyalarının SHA256 değerlerini kaydet.
3. Giriş, karakter seçimi, sakin bölge, kalabalık şehir, su kenarı, yoğun efekt ve bölge geçişinden referans ekran görüntüsü ile [PERF] kayıtları al. Bellek için özel ayrılmış bayt, çalışma kümesi, sanal alan ve en büyük boş aralığı ayrı ölç.
4. Başlangıçta görülen mevcut hata ve uyarıları listele. x64 karşılaştırmasında yalnız yeni farkları geçiş kusuru olarak sınıflandır.

~~~bat
build.cmd FAST=1 client
tools\tests\instancing.cmd
tools\tests\world_post.cmd
~~~

**Bittiğinde** aynı kaynak ve ayarlarla ikinci kez üretilebilen x86 paketi ile bir ölçüm tablosu bulunmalı. Canlı ölçüm alınamadıysa eksik alanları boş bırak. Bu eksik, araç zinciri denemesini engellemez fakat performans kabulünü engeller.

### 02 — İstemci bağımlılıklarını çıkar ve LAA seçeneğini ayır

1. [targets.py](../targets.py) içindeki CL_OBJS, LN_ZLIB, CL_DXLIBS, CL_SYSLIBS, kaynak dosyası ve manifest girdilerini izle. Her bağımlılık için kaynak yolu, statik/dinamik kullanım, x86 ve x64 durumu, CRT seçimi, sahibi ve doğrulama komutunu tabloya geçir.
2. EXE ve DLL üzerinde dumpbin /headers, /dependents ve /imports sonuçlarını karşılaştır. LoadLibrary ve GetProcAddress ile açılan modülleri kaynakta bul. Oyun çalışırken yüklenen modüllerin gerçek yolunu ve mimarisini de kaydet. Statik ithalat listesi tek başına yeterli olmaz.
3. Launcher ayrı bir süreçte kalabilir. İstemci içine yüklenen yerel DLL'ler AMD64 olmalı. x86 yardımcı programları gerekiyorsa sürümlü ve sabit genişlikli süreçler arası veri kullan. [Windows süreç uyumluluğu](https://learn.microsoft.com/en-us/windows/win32/winprog64/process-interoperability)
4. LAA incelemesini isteğe bağlı x86 deneyi olarak yap. Yalnız ayrı bir hedefte /LARGEADDRESSAWARE ile bağla ve PE bayrağını yeniden oku. 64 bit Windows üzerinde 2 GiB üstündeki geçerli adreslerde işaret biti kontrollerini, havuzları ve kaynak yüklemeyi sına. Başarısız olursa deney paketini devreden çıkar. LAA x64 geçişinin ön koşulu değildir.

**Çıktı** x64/reports/dependencies.md. Kaynağı veya AMD64 karşılığı bulunamayan zorunlu DLL için karar alınmadan tam paket hazır sayılmaz.

### 03 — x64 derleme yolunu izole et

1. [toolchain/env.cmd](../toolchain/env.cmd) VC8 yollarını, [toolchain/local.cmd](../toolchain/local.cmd) DXSDK_LIB için x86 dizinini seçiyor. VC8 paketinde görülen tek derleyici VC/bin/cl.exe. Makinede ayrıca Visual Studio 18 Community altında MSVC 14.52.37025 Hostx64/x64/cl.exe ve Windows Kits 10.0.26100.0 um/x64/ddraw.lib bulundu. Bunlar dosya varlığı kanıtıdır. Proje uyumu küçük bir derleme ile doğrulanmalı.
2. x64 için ayrı bir ortam betiği tasarla. Kurulu araçları keşfet, doğrulanan sürümleri kaydet ve eksikse anlaşılır hata ver. x86 ortamını devralmadan yeni süreçte AMD64 hedef ortamını aç. İlk prototipte C++03 uyumlu ortak kaynakları koru. Derleyiciye özel farkları küçük uyumluluk dosyalarına sınırla.
3. İlk denemede bir konsol programı derle. _WIN64 tanımını, sizeof(void*) ve sizeof(size_t) değerlerinin 8, sizeof(DWORD) değerinin 4 olduğunu derleme zamanında doğrula. Win32 pencere, D3D9 cihazı, basit üçgen, Present ve temiz kapanışı gerçek cihazda sına.
4. Önerilen girişler build.cmd ARCH=x64 client64 ve build.cmd ARCH=x64 gfxfilemanager64. Bunlar bugün mevcut komutlar değildir. Önce build.cmd, targets.py ve tools/gen_ninja.py seçeneklerini birlikte genişlet. Mimari verilmezse mevcut x86 davranışı aynen sürsün. Çıktı, bağımlılık önbelleği ve eşitleme listeleri mimari başına ayrılmalı.
5. targets.py içindeki ddraw.lib araması um/x86 yoluna sabitlenmiş. x64 için um/x64 seçimini açık yap. toolchain/dxsdk/Lib/x64 altındaki d3d9.lib, d3dx9.lib, dsound.lib ve dxguid.lib üyelerini doğrula. Eski DX90 başlıklarıyla uyumu, GUID tanımlarının tekilleştiğini ve D3DX çalışma zamanı ithalatını ayrıca dene.
6. Debug ve Release için ayrı nesneler üret. İlk hata ayıklamada sembolleri koru. Release ölçümünde optimizasyonları eşleştir. x64'e özgü /MACHINE:X64, CRT ve SDK ayarlarını yalnız yeni hedefe geçir. Yanlış mimarili bir LIB ile negatif test yap.

**Geçiş ölçütü** deneme PE dosyası AMD64 0x8664 ve PE32+ olmalı. x86 dosyalarının hash değerleri değişmemeli. x64 denemesi x86 DLL ile açılmamalı. Eksik SDK durumunda sistem x86 dizinine sessizce dönmemeli.

## B • Bellek, dosyalar ve iletişim

### 04 — Yapı yerleşimlerini sınıflandır ve havuzları taşı

1. [ClientStl/xmemory](../JMX_Library/BSLib/ClientStl/xmemory) standart kütüphanenin ayırıcısını değiştiriyor. Modern MSVC'nin özel STL başlıklarına bu dosyayı doğrudan bindirme. x86 include sırasını koru. x64 deneyinde önce standart ayırıcıyla küçük bir program derle, sonra özel havuz gereken kapları açık ayırıcılarla bağla. std::allocator_nonthread kullanımlarını ayrı listele.
2. [PoolAlloc.h](../JMX_Library/BSLib/PoolAlloc.h) içinde ALIGN değeri 8. Serbest liste düğümünün boyutunu, blok başlığından sonraki ilk adresi, adım genişliğini ve her türün hizalama ihtiyacını ölç. Sadece sabiti değiştirmek yetersiz olabilir. Bellek büyüklüğü hesaplarını size_t ile yap. Çarpım ve toplama öncesi taşma denetimi koy.
3. C_ASSERT kayıtlarını aşağıdaki üç gruba ayır. Her değişiklik için tür adı, eski kontrol, x64 ölçümü, dış tüketici ve karar bilgisini x64/reports/layouts.md içinde tut. Önce altyapı, sonra bundan türeyen sınıfları derle. Toplu olarak assert kapatma veya tüm projeye pack(1) verme.

| Sınıf | Örnek | Uygulanacak kontrol |
|---|---|---|
| Sürece özel | Sanal işlevli sınıf, STL kabı, pencere, cihaz, bağlı liste | x86 kontrolünü koru. x64 için derleyici yerleşimini ölç. Kullanılan alanlara hedefli kontrol ekle. |
| Dış veri | Paket, PK2 kaydı, ayar dosyası, GPU vertex akışı | Bayt sayısı, sırası ve biçimi korunur. Gerekirse sabit genişlikli aktarım türü ve açık dönüştürücü yaz. |
| Karışık | Ham okunan ve çalışma zamanında işaretçi eklenen kayıt | Disk/ağ kaydı ile çalışma nesnesini ayır. Önce sınır ve sürüm kontrolü yap, sonra nesneyi oluştur. |

4. DWORD, LONG, int ve unsigned alanlarına aktarılan adresleri, işaretçiden üretilen sıralama anahtarlarını, pointer farklarını ve biçim dizelerini tara. Adreslerde UINT_PTR, LONG_PTR veya ilgili Windows türünü, boyutlarda size_t, farklarda ptrdiff_t, adres günlüklerinde %p kullan. DWORD alanını otomatik olarak büyütme. [Microsoft işaretçi kuralları](https://learn.microsoft.com/en-us/windows/win32/winprog64/rules-for-using-pointers)
5. Aynı düşük 32 bite sahip farklı 64 bit anahtarlarla eşitlik ve sıralama testi yap. Gerçek tahsislerde 4 GiB üstü geçerli adres elde edildiğini kayıtla doğrula. Üretilmiş sayısal test anahtarını bellek adresi gibi kullanma. Küçük/büyük blok, tekrarlı ayırma, çok iş parçacığı, tahsis hatası ve çift serbest bırakma kontrollerini çalıştır.

**Geçiş ölçütü** x86 doğrulamaları geçiyor, x64 çalıştırmasında adres kesilmesi ve hizalama hatası görülmüyor, her tahsis kendi sahibinde bırakılıyor. Yeni C4302, C4311, C4312 ve C4267 tanıları kaynağında sınıflandırılmış olmalı.

### 05 — GFXFileManager ve içerik okuma yolunu çalıştır

1. [GFXFileManager.def](../JMX_Library/gfx/GFXFileManager/GFXFileManager.def) dışa aktarımlarını koru. GFXDllCreateObject, GFXDllReleaseObject ve GFXFMInfo için isimleri ve 1–3 sıra numaralarını iki DLL'in dumpbin /exports sonuçlarında karşılaştır.
2. [AutoFileManager.cpp](../JMX_Library/GFXFileManager/AutoFileManager.cpp) yükleyicisini ve IFileManager arayüzünü birlikte denetle. Çağrı imzaları, nesne ömrü, tampon sahipliği, sürüm kontrolü ve DLL kapanış sırasını yaz. Bir modülün ayırdığı belleği başka CRT üzerinden serbest bırakma. Paylaşılan bölümde ham adres veya mimariye bağımlı kayıt bulunuyorsa süreçler arası ortak biçimi ayır.
3. Önce küçük bir x64 okuyucu ile düz dosya ve arşivden aynı örnekleri aç. Metin, doku, iskelet, animasyon, ses ve bölge dosyaları için x86 ile bayt sayısı ve SHA256 karşılaştır. Disk konumu genişlese bile mevcut arşiv alanlarını dosya formatına göre yorumla.
4. Eksik arşiv, hatalı uzunluk, kesik kayıt, bulunamayan DLL ve yarıda kalan yüklemeyi sına. Hatadan sonra yeniden dosya açılabilmeli. Testleri içerik kopyasında, özgün arşivleri değiştirmeden yürüt.

**Geçiş ölçütü** iki okuyucunun geçerli içerikteki sonuçları birebir aynı. Hatalı içerik kontrollü reddediliyor. DLL bırakılmadan önce tüm dosya nesneleri kapanıyor.

### 06 — Windows mesajlarını, başlangıcı ve hata raporlarını taşı

1. [Core/client.cpp](../SilkroadOnline/Client/client/Core/client.cpp) satır 187 ve devamındaki WinMain akışını izleyerek Startup, MsgHooker_Startup, InitInstance, Initialize ve ProcessFrame girişlerini ayrı günlüklerle doğrula. Başarısız başlangıç ve normal çıkışta temizlenen nesneleri eşleştir.
2. [CGWndBase.cpp](../SilkroadOnline/Client/client/Windows/CGWndBase.cpp) satır 290 içindeki OnWndMessage, x86 özel gövdeli ve ret 4 kullanıyor. x86 dalını koru. x64 için çağıranları ve sanal imzayı doğrulayıp aynı void davranışını normal C++ gövdesiyle sağla. Ortak kütüphanelerdeki diğer assembly ve özel çağrı kurallarını da tara. [Microsoft x64 kuralları](https://learn.microsoft.com/en-us/cpp/build/x64-software-conventions?view=msvc-170)
3. [CIFEdit.cpp](../SilkroadOnline/Client/client/Controls/CIFEdit.cpp) satır 243–245 içindeki this ve WNDPROC dönüşümlerini önceliklendir. İşaretçi saklayan yerlerde SetWindowLongPtr/GetWindowLongPtr, GWLP_USERDATA ve GWLP_WNDPROC kullan. Stil bayraklarını ayrıca değerlendir. Pencere yok edilirken eski yordamı geri yükle.
4. WPARAM, LPARAM, LRESULT, zamanlayıcı kimlikleri, mesaj haritaları ve callback imzalarını uçtan uca incele. Mesaj kuyruğunda taşınan adresin hedef pencere kapandığında geçersiz kalmasını engelle. Sohbet, IME, metin girişi, odağı kaybetme ve pencereyi yeniden açmayı dene.
5. [ClientLog.cpp](../SilkroadOnline/Client/client/Core/ClientLog.cpp) satır 321 ve devamı x86 CONTEXT alanlarına bağlı. Mimariye göre kayıtları ayır. x64 üzerinde Rip/Rsp ve ilgili kayıtları tam genişlikte yaz. EXE ile eşleşen PDB üzerinden deneme uygulamasındaki kontrollü hata kaydını çözümle.

**Geçiş ölçütü** pencere oluşturuluyor, giriş ve kapanış mesajları işleniyor, yeniden başlatmada eski pencere referansı kalmıyor. Hata günlüğü 64 bit adresleri kaybetmiyor.

### 07 — Ağ paketlerini ve kalıcı veriyi sabit tut

1. targets.py istemci tarafında SRO_CLIENT seçiyor. JMX_FRAMEWORK_2011 tanımını değiştirerek yerleşim hatası çözmeye çalışma. BSNet, BSLib, Common/Framework ve istemci ağ sınıflarını aynı x64 yapılandırmasında derle.
2. [InterfaceNetSender.cpp](../SilkroadOnline/Client/client/Core/InterfaceNetSender.cpp) ile [NetProcessInInterface.cpp](../SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp) üzerinden her örnek işlemin yönünü belirle. İlgili sunucu işleyicisinde alan sırasını ve uzunluğunu karşılaştır. Ağ geçidi ve oyun sunucusu mesajlarını doğru süreçle eşleştir.
3. Giriş, karakter seçimi, çevrede oyuncu belirmesi, hareket, ekipman, sohbet ve bölge geçişi için kişisel veri içermeyen örnekler oluştur. Aynı girdinin şifreleme öncesi paket gövdesini ve çözülmüş alanlarını iki mimaride karşılaştır. Oturuma bağlı zaman ve sıra değerlerini sabit test girdisiyle üret.
4. sizeof(size_t), sizeof(void*), STL nesne boyutu veya sınıfın tamamıyla yazılan alanları format tanımı üzerinden düzelt. SOCKET, HANDLE, OVERLAPPED ve tamamlanma anahtarı süreç içi değerlerdir. Bunları ağdaki nesne kimlikleriyle karıştırma.
5. Kısa paket, taşan adet, kopma, yeniden bağlanma ve eski oturuma ait gecikmiş tamamlanmayı dene. İptal edilen işlerin tamponlarını son tamamlanmadan önce bırakma. Ayar ve kısayol dosyalarını kopya üzerinde x86 → x64 → x86 sırasıyla aç.

**Geçiş ölçütü** protokolde istemci mimarisi kaynaklı bayt farkı yok. Mevcut sunucunun değiştirilmesine gerek kalmadan geçerli işlemler kabul ediliyor. Bozuk veri güvenli biçimde reddediliyor.

## C • İlk oynanabilir x64 sürüm

### 08 — Tam istemciyi bağla ve giriş ekranına ulaş

1. zlib, libogg, libvorbis ve JPEG kaynaklarını AMD64 olarak yeniden derle. LN_ZLIB mevcut launcher nesnelerini paylaşıyor. x64 hedefinde aynı kaynaklardan bağımsız OBJ üret. Sıkıştırma açma, ses akışı ve ekran görüntüsü testleriyle doğrula.
2. Önce altyapı, sonra motor, sahneler ve arayüz gruplarını derle. İlk kök hatayı düzeltip etkilenen grubu yeniden üret. Bir başlıktaki hatadan türeyen binlerce tanıyı bağımsız iş olarak sayma. Dosya bazında x86 ve x64 sonuçlarını kaydet.
3. targets.py satır 622 çevresindeki doğrudan nesne bağlama davranışını koru. Sadece sro_client.lib bağlamak, başvurulmayan statik mesaj haritalarının ve çalışma zamanı sınıf kayıtlarının çıkarılmasına yol açabilir. Kayıt sayısını ve örnek pencere fabrikalarını iki mimaride karşılaştır.
4. İkon, kaynak, dil, manifest ve çalışma dizinini denetle. İstemciyi test ortamındaki normal başlatma akışıyla aç. Günlükte mimari, içerik kökü, oluşturulan cihaz, ilk kare ve ilk etkileşimli ekranı ayrı işaretle. Kimlik bilgisi yazma.

**Geçiş ölçütü** EXE ve zorunlu DLL'ler aynı mimaride. Giriş ekranı çiziliyor, klavye ve fare çalışıyor. Yanlış veya eksik bağımlılık anlaşılır hata veriyor. Normal kapanıştan sonra süreç sonlanıyor.

### 09 — D3D9 x64 görüntü ve cihaz yaşam döngüsünü doğrula

1. [CGFXMainFrame.cpp](../SilkroadOnline/Client/client/Core/CGFXMainFrame.cpp) RenderProcess içinde ön çizim, BeginScene, dünya, 2D, EndScene ve Present sırasını izle. Gölge hazırlığı ana BeginScene öncesinde çalışabildiğinden ölçüm sınırını değiştirme.
2. CPU nesnelerinin büyümesini GPU tamponlarına taşımamak için vertex tanımı, stride, indeks biçimi, örnek akışı, kemik paleti ve sabit register yüklemelerini tek tek karşılaştır. Boyutu D3D9 UINT alanına dönüştürmeden önce üst sınırı doğrula. Aynı materyalli ve çok materyalli ekipmanları ayrı dene.
3. Mevcut [instancing testi](../tools/tests/instancing.cpp) ve [görüntü efekti testi](../tools/tests/world_post.cpp) için AMD64 derleme eşleri hazırla. Mevcut .cmd dosyalarını x64 sonucu olarak raporlama. Piksel farkı, çizim sayısı, sorgu sonlanması ve geri dönüş yolunu kaydet.
4. Pencere ve tam ekranda Alt+Tab, çözünürlük değişimi, cihaz kaybı ve Reset senaryolarını tekrarla. DEFAULT havuzundaki hedefler, sorgular, fontlar ve örnek tamponları bırakılıp yeniden oluşturulmalı. Başarısız Reset sonrasında çizime erken dönülmemeli.
5. [PresentPolicy.h](../SilkroadOnline/Client/client/Renderer/PresentPolicy.h) üzerinden varsayılan, sync ve extra seçeneklerini ayrı koşul olarak çalıştır. Panelde okunan aralık ve BB sayısını günlükle eşleştir. İlk mimari karşılaştırmasına başka sunum seçeneğini karıştırma.

**Geçiş ölçütü** kayıp geometri, ters renk, bozuk yazı veya donmuş gölge görülmüyor. Yeniden oluşturma sonrası doğru hedefe çizim sürüyor. Desteklenmeyen GPU özelliği önceki uyumlu yola dönüyor.

### 10 — Oyun dünyasına giriş ve işlev testi

| Sıra | Deneme | Beklenen sonuç ve hata halinde ilk bakılacak yer |
|---|---|---|
| 1 | Mevcut test sunucusunda oturum aç, karakter seç | Ekran sırası ve alanlar aynı. Hata varsa paket boyutu, oturum ve UI mesajları. |
| 2 | Sakin bölgeye gir, yürü, kamerayı döndür | Harita parçaları ve animasyonlar yüklenir. Hata varsa arşiv kaydı, kaynak ömrü ve matris dizisi. |
| 3 | Kalabalık şehirde farklı ekipman ve isimleri gözle | Kaybolan gövde, karışan ekipman veya yazı yok. Hata varsa sıralama anahtarı, palet, örnek grubu ve LOD. |
| 4 | Çanta, sohbet, harita ve ayar ekranlarını açıp kapat | Seçimler doğru nesneye gider. İşaretçi saklayan kontrol ve callback ömrünü incele. |
| 5 | Su kenarına geç, efekt ve sesleri gözle, ekran görüntüsü al | Yansıma, bloom, ses akışı ve JPEG çıktısı geçerli. Önce render hedefi, ses arabelleği ve kodlayıcı boyutlarına bak. |
| 6 | Bölge değiştir, bağlantıyı kesip yeniden bağlan, oyundan çık | Eski iş yeni oturumda çalışmaz. Kaynaklar, bölge önbelleği, iş parçacıkları ve DLL sırası kontrol edilir. |

**İlk oynanabilir sürüm** ancak altı senaryo da x64 üzerinde gerçek test oturumunda tamamlanınca işaretlenir. Her hataya kaynak revizyonu, yeniden üretim adımları, beklenen/gözlenen sonuç ve ilgili günlük zamanı ekle.

## D • Performans, dayanıklılık ve dağıtım

### 11 — Kalabalık bölgede darboğazı ölç

1. Aynı GPU, sürücü, sunucu, çözünürlük, grafik kalitesi, VSync, kamera ve mümkün olduğunca yakın oyuncu sayısıyla çalış. Önerilen protokol her sahnede 30 saniye ısınma, 60 saniye kayıt, en az üç tekrar. x86 ve x64 sırasını dönüşümlü kullan.
2. Ctrl+F11 ile kayıt aç. Normal sahne ve kalabalık bölgeyi ayrı kaydet. Ctrl+Shift+F11 ile aynı mimari içinde instancing açık/kapalı deneyini çalıştır. İki mimari arasındaki farkla instancing farkını ayrı raporla. Oyuncu sayısı belirgin değişirse koşuyu tekrarla.
3. [Analyze-Performance.ps1](../tools/Analyze-Performance.ps1) için her sürümün kendi dosyasını -Path ile seç. Aşağıdaki PowerShell örneği mevcut x86 kayıtları içindir. x64 paketi oluşunca dizini Client_Bin_x64 olarak değiştir. Bölünmüş günlükleri aynı oturumla ilişkilendir.

~~~powershell
$log = Get-ChildItem .\BinOut\Client_Bin\Log -Filter 'sro_client_*.log' |
    Sort-Object LastWriteTime -Descending | Select-Object -First 1
if ($log) { .\tools\Analyze-Performance.ps1 -Path $log.FullName }
~~~

4. [PerformanceLog.h](../SilkroadOnline/Client/client/Renderer/PerformanceLog.h) yarım saniyelik özetler üretir. FPS, CPU, GPU, Present, draw, draw3d, oyuncu, örnek sayısı ve en yüksek kare süresini birlikte oku. GPU verisi NA ise sıfır varsayma. Ana iş parçacığı ve GPU örtüşebildiği için süreleri toplayarak kare süresi üretme.
5. Gerçek kare p95/p99 hesabı için ayrı bir test kipinde kare sürelerini bellekte topla ve koşu bitince kaydet. Yarım saniyelik ortalamalardan tek kare yüzdelikleri çıkarılamaz. Her karede eşzamanlı disk yazımı ölçümü bozabilir.

| Belirti | Doğrulama deneyi | Sonraki karar |
|---|---|---|
| CPU ve draw birlikte yükseliyor | Sabit kamerada instancing A/B, animasyon ve sıralama sürelerini ayrı ölç | Çizim gönderimi, iskelet güncellemesi veya sıralamadan hangisi düşüyorsa onu hedefle. |
| GPU süresi kareye yaklaşıyor | Tek tek çözünürlük, gölge, su ve post efektlerini azalt | En fazla GPU süresi kazandıran geçişi profille. |
| Present yüksek, GPU düşük | Aynı sahnede sync ile varsayılanı, pencere ile tam ekranı ayır | Sürücü, senkronizasyon veya kuyruk etkisini doğrula. |
| Ortalama iyi, ani takılmalar var | En kötü kare çevresinde yükleme, tahsis, disk ve bölge değişim zamanlarını eşleştir | Kaynak akışı ve bellek basıncını incele. |

**Önerilen kabul eşiği** aynı koşullardaki tekrarlarda ortanca FPS kaybı %5'i, kare p95 artışı %10'u aşarsa incelemeye al. Bunlar proje için önerilen eşiklerdir. Ölçüm oynaklığı bu farkları aşıyorsa daha çok tekrar yap. x64 geçişinin tek başına FPS artışı sağlayacağı varsayılmamalı.

### 12 — Bellek baskısı ve uzun oturum

1. Giriş, ilk dünya, kalabalık şehir, bölge değişimi ve aynı noktaya dönüşte bellek ve açık tanıtıcı sayılarını kaydet. İşaretçi ve STL büyümesinin getirdiği sabit maliyeti her tur artan tüketimden ayır.
2. Önerilen dayanıklılık deneyi iki saatlik oturum, 20 bölge geçişi ve 20 Alt+Tab döngüsüdür. Boşta ve kalabalık yükte ayrı örnek al. İlk turlardaki önbellek ısınmasını sonraki turlarla karıştırma.
3. Bellek kısıtlı testte tahsis hatası, eksik doku, dolu örnek tamponu ve iptal edilen yüklemeyi denetle. [Bölge önbelleği kapanış notunu](../knowledge/client-shutdown-region-cache.md) izleyerek çıkışta doku ve cihaz bırakma sırasını karşılaştır.

**Geçiş ölçütü** tekrarlarla açıklanamayan sürekli artış, kapanış çökmesi veya eski oturum kaynağı yok. Çok bellek tüketen x64 durumunda havuz ve önbellek bütçelerini ölçerek ayarla.

### 13 — Pilot paket ve geri dönüş

1. Önce ayrı test dizininde x64 EXE, DLL, manifest ve bağımlılık listesini doğrula. PDB'leri sürüm kimliğiyle geliştirici arşivinde tut. Temiz makinede geliştirme bilgisayarının PATH değişkenlerine bağımlılık kalmadığını test et.
2. Launcher'da isteğe bağlı mimari seçimini ayrı değişiklik olarak tasarla. Çalışma dizini, güncelleme hedefi, süreç adı, tek örnek kilidi ve ayar dosyası davranışını doğrula. Geçiş boyunca x86 seçimi erişilebilir kalsın.
3. Başarısız başlatma, yanlış DLL ve kesintili güncelleme testlerini bağımsız paket kopyasında yap. Hata kaydını sakla. Önceki x86 çalıştırma yoluna dön ve aynı karakterle tekrar giriş yap. Ayar şeması değişmişse önce yedek kopyayı geri yükle.
4. Pilot raporunda kaynağı, araç zincirini, paket özetlerini, bilinen sorunları ve karar sahibini kaydet. Veri bozulması, oturum uyumsuzluğu veya tekrarlanabilir çökme varsa dağıtımı durdur.

**Teslim** doğrulanmış x64 paket, x86 geri dönüş paketi, bağımlılık listesi ve canlı test raporu. Yeni grafik API çalışması bundan bağımsız bir geliştirme kolunda yürütülür.

## E • Grafik yol haritası

### 14 — D3D9 iyileştirmelerini ölçüme göre sırala

Her özelliği tek başına açılıp kapatılabilir tut. Önce 11. adımdaki darboğazı seç, sonra ilgili satırdaki deneyi uygula. Test başına yalnız bir değişken değiştir. Özellik geri alındığında önceki görüntü ve render durumu geri gelmeli.

| İş paketi | Uygulama sırası | Doğrulama ve geri dönüş |
|---|---|---|
| Parçacıklar | Mevcut sorgu havuzunda bekleyen, dolu ve zaman aşımına uğrayan sorguları say. Sonuçları kimlik ve kare yaşıyla eşleştir. Yeni aygıtta eski sorguları bırak. | Duvar arkasında görünürlük, hızlı kamera ve yoğun efekt testi yap. Sonuç gecikirse sınırlı süre son geçerli değeri kullan. GPU için döngüde bekleme. |
| Gölge atlası | Önce mevcut nesne gölgelerini tek hedefte ayrı dikdörtgenlere yerleştir. Her bölüm için viewport, kenar payı ve UV dönüşümünü hesapla. Geçiş sayısını ve bellek maliyetini ölç. | Komşu gölgeden sızma, yüzeyde titreme ve yanlış hedef temizlemeyi dene. Tahsis başarısızsa mevcut ayrı hedeflere dön. |
| Kademeli güneş gölgesi | Atlas çalıştıktan sonra yönlü ışık için kamera görüşünü yakın ve uzak dilimlere ayır. Dilim matrislerini kararlı hale getir. Uzak dilimi daha seyrek güncellemeyi dene. | Kamera hareketinde çizgi ve gölge sıçramasını ölç. Uzak gölge pahalıysa dilim ve çözünürlük sayısını düşür. |
| Su | Yansıma için görünen su alanını, kamera farkını ve sahne değişimini kaydet. Ayrı nesne LOD'u ve çözünürlük kademelerini dene. Hızlı hareket, su seviyesi ve bölge değişiminde önbelleği geçersiz kıl. | Kıyı, su altı ve hareketli karakterleri karşılaştır. Eski yansıma kalıyorsa mevcut 40 ms sınırına dön. |
| Zemin | 4×, 8× ve 16× seçeneklerini kart desteğiyle sınırla. Yalnız uygun zemin renk dokusuna uygula. Geçiş sonunda örnekleyici durumunu geri yükle. | Eğik kamera ile uzak dokuyu ve GPU süresini karşılaştır. Desteksiz kartta önceki filtreyi koru. |
| Kalabalık | Önce CPU'da animasyon, görünürlük, malzeme sıralaması ve draw gönderimini ayrı ölç. Aynı mesh, malzeme, iskelet paleti ve geçişe sahip grupları topla. Şeffaf nesnelerin sırasını koru. | Çok materyalli ekipman, farklı pozlar, palet sınırı ve dolu tamponu dene. Uygun olmayan öğeyi normal çizime gönder. |
| Bloom ve FXAA | HDR veya renk alanı değişikliğini ilk x64 tesliminden ayır. Mevcut shader ile referans al. Farklı çözünürlüklerde küçültme zincirini ve FXAA maliyetini dene. UI yazılarını efekt dışında tut. | Parlak efekt, karanlık alan, MSAA ve ekran boyutu değişimini karşılaştır. Shader üretilemezse desteklenen eski yolu seç. |
| SSAO | Önce yüzey derinliğinin örneklenebildiğini kanıtla. Ek derinlik geçişi gerekiyorsa maliyetini dahil et. Yarım çözünürlük, kenar koruyan bulanıklaştırma ve kalite ayarı dene. | Saydam su, ince geometri ve kamera yakınında hale testi yap. Derinlik güvenilir değilse özelliği kapalı tut ve DX11 aşamasına taşı. |

**Çıkış şartı** her çalışma için aynı sahneye ait önce/sonra görüntüsü, CPU ve GPU farkı, draw sayısı, bellek farkı ve geri dönüş sonucu raporlanmış olmalı.

### 15 — DirectX 11 prototipi ve geçiş

1. D3D9 çağrılarını cihaz, kaynak, çizim ve sunum olarak sınıflandır. Oyun mantığındaki çıplak cihaz işaretçilerini listele. İlk sınırı dar tut. Pencere, tampon, doku, shader, çizim ve Present işlemlerini kapsayan arayüzün ilk uygulaması mevcut D3D9 yolunu kullansın.
2. x64 üzerinde ayrı DX11 denemesinde cihazı ve sunum zincirini oluştur. Aynı kamera ile tek dokulu nesne, zemin ve arayüz çiz. Kaynak yaşam süresini, pencere boyutu değişimini ve cihaz yeniden oluşturmayı başarısızlık senaryolarıyla sına.
3. Sabit işlevli D3D9 durumlarını belirgin shader ve durum nesnelerine dönüştür. Matris yönü, ekran koordinatları, derinlik karşılaştırması, alfa, sis ve renk uzayı farkları için referans görseller kullan. Yeni shader çıktılarını eski D3D9 başlıklarından ayrı üret.
4. Sırasıyla statik dünya, iskelet ve ekipman, parçacıklar, gölgeler, su, post efektleri ve UI'ı taşı. Her geçişten sonra aynı veriyle iki görüntü al. Eksik özelliklerin listesini sakla. Parçalı prototipi varsayılan istemciye bağlama.
5. Donanım özelliklerini açılışta denetle. Destek yoksa anlamlı günlükle D3D9'a dön. DX11 yolunun tamamı için 09–13 adımlarını tekrar et.

**Karar** görüntü ve oynanış eşdeğerliği, cihaz kurtarma ve kalabalık ölçümleri geçerse DX11 pilot seçeneği sun. D3D9 geri dönüşünü koru.

### 16 — DirectX 12 için devam veya durdurma kararı

1. DX11 profilinde çizim gönderimi gerçekten CPU süresine hâkimse aynı kalabalık rotasının küçük bir bölümünü DX12 ile dene. Oyun mantığı, animasyon veya içerik yüklemesi baskınsa önce o maliyeti düzelt.
2. Prototipte kare başına komut belleği, yükleme alanı ve tanımlayıcı ömrünü tanımla. GPU tamamlanması izlenmeden kullanılan kaynakları yeniden yazma. Kaynak durum geçişlerini ve yükleme sırasında beklemeyi kaydet.
3. Aynı içerik, kalite ve sunum koşulunda DX11 ile CPU gönderim süresi, GPU süresi, p95, bellek ve cihaz kurtarma davranışını karşılaştır. Elde edilen kazancı bakım ve test yüküyle birlikte değerlendirmeye yaz.

**Karar** ölçülebilir ve tekrarlanabilir fayda yoksa DX11 ile devam et. DX12 prototipinin tamamlanması x64 istemci teslimini engellemez.

## İlk uygulama oturumunun kontrol listesi

- [ ] 01 • x86 sürümü, araçlar, hash değerleri ve referans sahneler kaydedildi.
- [ ] 02 • İçe aktarılan ve dinamik yüklenen bağımlılıklar sınıflandırıldı.
- [ ] 03 • İzole x64 araç zinciriyle D3D9 denemesi açıldı ve kapandı.
- [ ] 04 • İlk C_ASSERT envanteri ve adres kesilmesi örnekleri çıkarıldı.
- [ ] 05 • Küçük dosya okuyucusu iki mimaride aynı içerik özetini üretti.

İlk oturum bu sırayla ilerler. Bir madde doğrulanmadıysa sonraki oturum için komutu, ilk hatayı, kaynak satırını ve beklenen sonucu kaydet.

## Her aşama için kayıt şablonu

| Alan | Doldurulacak bilgi |
|---|---|
| Kimlik | Tarih, aşama numarası, kaynak revizyonu, mimari, yapılandırma |
| Girdi | Bağımlılık sürümleri, içerik, ayarlar, sahne ve tekrar sayısı |
| İşlem | Çalıştırılan komut, değiştirilen dosyalar, denenen hata yolu |
| Kanıt | Derleme çıkışı, test sonucu, ölçüm tablosu, ilgili görsel ve anonim günlük zamanı |
| Karar | Geçti, başarısız veya doğrulanmadı. İlk engel ve geri dönüş sonucu |
| Devir | Bir sonraki somut işlem ve onu doğrulayacak koşul |

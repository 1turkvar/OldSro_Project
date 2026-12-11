# İstemci hata analizi · 11 Aralık 2026

İncelenen kaynak `main` dalındaki `3236e9a` çalışma kopyasıdır. [İstemci kataloğundaki](Client_Bugs_CL.md) 66 kaydın işaret ettiği kaynak dosyaları tarandı. 65 kaydın belirtilen dosyalarından en az birinde ilgili `BUG(...)` etiketi bulunuyor. Etiket, o davranışın bugün sürdüğünü tek başına göstermiyor. Aşağıdaki durumlar işlev gövdeleri üzerinden kontrol edildi. Tabloda ayrıca önceki proje raporundan taşınan ses bulguları ve bir yeni ses bulgusu yer alıyor.

## Öncelikli açık bulgular

| Öncelik | Kayıt | Güncel kaynakta doğrulanan davranış |
|---|---|---|
| Yüksek | `CL-2127` — takas | İlk boş yuva araması sonuç vermediğinde diziye geçersiz indisle erişilebiliyor. Ayrı olarak `HasOffer()`, eşyasız ve eşit miktarda altın içeren teklifleri boş sayıyor. [Yuva seçimi](../../SilkroadOnline/Client/client/Windows/CIFExchange.cpp#L623) · [Teklif kontrolü](../../SilkroadOnline/Client/client/Windows/CIFExchange.cpp#L211) |
| Yüksek | `CL-0982` — pencere güncelleme | Görünür bir temel `CGWnd` nesnesi faz dağıtımını kendisi üzerinde tekrar çağırıyor. Türetilmiş bir uygulama çağrıyı sonlandırmazsa yığın taşabilir. Gizli dalda başlatılmamış dönüş değeri var. [Faz dağıtımı](../../SilkroadOnline/Client/client/Windows/CGWnd.cpp#L94) |
| Yüksek | `CL-1974` — şahin efekti | `CIDPHawk::OnCreate()`, model işaretçisi üzerinde doğrulamadan çağrı yapıyor. Modeli olmayan yaratım yolunda istemci çökebilir. [OnCreate](../../SilkroadOnline/Client/client/Core/CIDPHawk.cpp#L120) |
| Yüksek | `CL-002` / `CL-003` — log penceresi | Tekli kapanış pencerenin nesnesi silindikten sonra pencere tanıtıcısına tekrar erişiyor. Toplu kapanış, kapanırken silinen harita düğümünün iterator'ını ilerletiyor. [Tekli kapanış](../../JMX_Library/gfx/gfxmainframe/LogViewer.cpp#L81) · [Toplu kapanış](../../JMX_Library/gfx/gfxmainframe/LogViewerMgr.cpp#L141) |
| Yüksek | `CL-2154` — Item Mall sepeti | Sonraki ürün için puan bakiyesinin tamamı kullanıldığında `m_llRemainingPoints` sıfırlanmıyor. İstemci başka bir ürün isteğinde aynı kalan puanı tekrar kullanabiliyor. Sunucunun işleme ve bakiye sonucu canlı ortamda doğrulanmadı. [Sepet akışı](../../SilkroadOnline/Client/client/Windows/CIFNewItemMallMessageBox.cpp#L551) |
| Orta | `CL-0985` — çizim durumu | `BeginRendering()`, D3D işlemlerinden bazıları başarısızken başarı döndürebiliyor. `EndRendering()` hata aldığında önceki hedefleri geri yüklemeden ve geçici referansları bırakmadan çıkıyor. Portre ve grup arayüzleri bu akışı kullanıyor. [Çizim akışı](../../SilkroadOnline/Client/client/Renderer/CBufRender.cpp#L69) · [Portre çağrısı](../../SilkroadOnline/Client/client/Windows/CIFPlayerMiniInfo.cpp#L853) |
| Orta | `LD-002` — eş kaydı kaldırma | `CPeerTable::Remove()` hem dolu hem boş kayıtlar için erken dönüyor. Geçerli kayıt kaldırılmıyor ve kullanım sayacı düşmüyor. Kaynak derleme tanımında hem başlatıcıda hem istemci tarafında yer alıyor. [Remove](../../Common/Framework/PeerTable.cpp#L58) · [Başlatıcı listesi](../../targets.py#L1473) · [İstemci kaynağı](../../targets.py#L2611) |

## DirectSound

- **Takılma.** `CPrimSound::RestoreBuffer()` sıfır dışı dönüşleri sınır koymadan yeniden deniyor. Kalıcı bir DirectSound hatası çağrıyı sonlandırmayabiliyor. [RestoreBuffer](../../SilkroadOnline/Client/client/Audio/CPrimSound.cpp#L666)
- **Başarısız kurtarmadan sonra oynatma.** `Play()` kurtarma ve tampon doldurma sonuçlarını `< 0` ile kontrol ediyor. Bu yardımcılar başarısızlıkta `0` döndürüyor. Bu durumda akış kanal sıfırlama ve oynatma aşamasına ilerleyebiliyor. [Play](../../SilkroadOnline/Client/client/Audio/CPrimSound.cpp#L212) · [Doldurma dönüşü](../../SilkroadOnline/Client/client/Audio/CPrimSound.cpp#L585)
- **Yeni bulgu — döngülü tamponun kayıp sanılması.** `Play()` durumun `0x04` biti set olduğunda hemen çıkıyor. Projedeki DirectSound başlığı bu biti `DSBSTATUS_LOOPING`, tampon kaybını ise `DSBSTATUS_BUFFERLOST = 0x02` olarak tanımlıyor. Seçilen tamponda döngü biti varsa yeniden başlatma veya kurtarma akışı atlanıyor. [Durum testi](../../SilkroadOnline/Client/client/Audio/CPrimSound.cpp#L197) · [DirectSound başlığı](../../ThirdParty/DirectX/DX90/Include/dsound.h#L2076)

İlk iki bulgu [proje hata raporunda](../2026-12-11_Proje_Hata_Raporu.md#ses-dongusu) da kayıtlı. Üç dal aynı oynatma yolunu etkilediği için hata ve yeniden başlatma davranışı birlikte doğrulanmalı.

## Katalogda güncellenmesi gereken kayıtlar

| Kayıt | Güncel kanıt |
|---|---|
| `CL-1906` | `577ceaa` ile tip 3'ün aralık dışı türü artık sayısal tür değerini işaretçi olarak döndürmüyor. Dal `g_poolCompSimple.New()` çağırıyor. [ResourceMgr](../../SilkroadOnline/Client/client/Resources/ResourceMgr.cpp#L382) |
| `CL-2061` | Script işlev adı bulunamadığında `GetScriptFunctionName()` boş `LWString()` döndürüyor. Eski davranışın açıklaması kaynakta `BUG` etiketiyle duruyor. [CGScript](../../SilkroadOnline/Client/client/Core/CGScript.cpp#L4930) |
| `CL-2207` | `ClearObjects()` silme sonrasında `erase()` dönüşündeki iterator'ı kullanıyor. Geçersiz iterator ilerletmesini tarif eden etiket tarihsel. [CEScript](../../SilkroadOnline/Client/client/Effects/CEScript.cpp#L106) |

## Port notlarının güncel durumu

- `CEFController` başlığı, `0x14` nesne boyutu ve dört alan ofseti için derleme zamanı kontrolleri içeriyor. Port, yedi sanal slotu bildiriyor. [CEFController.h](../../SilkroadOnline/Client/client/Effects/CEFController.h#L23)
- `InstPool` nesne başlangıcını `__alignof(T)` ile hesaplıyor. `SRO_CLIENT` dalı havuz öğesinin toplam boyutunu sekize yuvarlıyor. [InstPool.h](../../JMX_Library/EngineCommon/InstPool.h#L28)
- `CObjChild` gerçek bir `LList<STimerEntry>::Type` tutuyor. `m_timers` alanının `0x14` konumu derleme zamanı kontrolüyle kayıtlı. [CObjChild.h](../../SilkroadOnline/Client/client/Objects/CObjChild.h#L105)
- `CIFOption::OnButton50Clicked()` beş sayfanın somut `ResetDefaults()` metotlarını çağırıyor. Video, ses, kamera, giriş ve oyun metotlarının gövdeleri kaynakta mevcut. [CIFOption.cpp](../../SilkroadOnline/Client/client/Windows/CIFOption.cpp#L338)

## Doğrulama durumu

İlk inceleme kaynak taramasıydı. Katalogdaki diğer kayıtlar için kaynak konumu ve etiket kontrolü yapıldı. Aşağıdaki tablo daha sonra uygulanan düzeltmeleri ve doğrulama durumunu kaydeder.

## Öncelikli bulguların düzeltme takibi

| Kayıt | Uygulanan düzeltme | İşlevsel kontrol |
|---|---|---|
| `CL-2127` | Takas yuvasına erişimden önce indis denetlenir. İki tarafın altın teklifleri bağımsız değerlendirilir. | Dolu takas sırası ve iki tarafın eşit altın koyduğu normal takas canlı oyunda doğrulanacak. |
| `CL-0982` | Aynı pencereye faz dağıtımı sırasında yeniden giriş durdurulur. Gizli pencere belirli bir sonuç döndürür. Alt sınıfların çizim çağrısı korunur. | Temel pencere, alt pencere ve açılır pencere çizimi canlı oyunda doğrulanacak. |
| `CL-1974` | Şahin model olmadan oluşturulabilir. Model çağrıları güvenli biçimde atlanır ve bağlı görsel efekt hareketle birlikte güncellenir. | Modelli ve modelsiz efektlerin görünümü ile beceri animasyonu canlı oyunda doğrulanacak. |
| `CL-002` / `CL-003` | Pencere kapatma sonrası nesneye erişim kaldırıldı. Toplu kapanışta sonraki kayıt anahtarla yeniden bulunur. | Tekli ve toplu log penceresi kapanışları uygulamada doğrulanacak. |
| `CL-2154` | İlk ve sonraki ürünlerin harcadığı puan kalan bakiyeden düşülür. Sepet bittiğinde geçici bakiye temizlenir. | Çok ürünlü sepetin istemci ve sunucu bakiye sonucu canlı oyunda doğrulanacak. |
| `CL-0985` | Çizim hatasında önceki hedef ve derinlik durumu geri yüklenmeye çalışılır. Geçici referanslar hata yollarında da bırakılır. | Portre ve grup önizlemesi, grafik aygıtı durumu değişirken doğrulanacak. |
| `LD-002` | Dolu eş yuvası kaldırılır ve havuz sayaçları güncellenir. | VC++ 2005 SP1 ile derlenen yerel kontrolde dolu, boş, sınır dışı ve tekrar kullanılan yuvalar geçti. |

`build.cmd FAST=1 client launcher` başarılı. Son kaynak değişiklikleriyle istemci yeniden bağlandı. Canlı oyun testi yapılmadı.

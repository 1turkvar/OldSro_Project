# İstemci öncelikli hata düzeltmeleri

**Kayıt tarihi** 2026-12-12

**Modüller** `sro_client.exe`, `Silkroad.exe` ve ortak istemci kodu

## Uygulanan düzeltmeler

| Kayıt | Sorun ve düzeltme | Uygulamada doğrulanacak davranış |
|---|---|---|
| `CL-2127` | Takas listesinde kullanılabilir yuva yokken indeks kontrolü eklenerek geçersiz dizi erişimi önlendi. Eşit miktarda altın içeren teklifler artık boş sayılmıyor. [Yuva güncelleme](../SilkroadOnline/Client/client/Windows/CIFExchange.cpp#L622) · [Teklif kontrolü](../SilkroadOnline/Client/client/Windows/CIFExchange.cpp#L211) | Dolu takas listesinde yuva güncellemesi ve iki tarafın eşit altın koyduğu takas. |
| `CL-0982` | Aynı pencereye faz dağıtımı sırasında yeniden giriş engellendi. Gizli pencere belirli bir sonuç döndürüyor ve türetilmiş sınıfların çizim çağrıları korunuyor. [Pencere fazları](../SilkroadOnline/Client/client/Windows/CGWndBase.cpp#L250) | Temel, alt ve açılır pencerelerin görünürlük ve çizim davranışı. |
| `CL-1974` | Şahin efekti model olmadan oluşturulabiliyor. Model gerektiren animasyon çağrıları atlanıyor ve bağlı görsel efekt hareketle güncelleniyor. [Şahin nesnesi](../SilkroadOnline/Client/client/Core/CIDPHawk.cpp#L121) · [Efekt aktarımı](../SilkroadOnline/Client/client/Entity/CIDecoSkill.cpp#L222) | Modelli ve modelsiz şahin efektlerinin hareketi ve beceri animasyonu. |
| `CL-002` / `CL-003` | Tekli kapanışta silinmiş log penceresi nesnesine erişim kaldırıldı. Toplu kapanışta sonraki kayıt anahtarla yeniden bulunuyor. [Tekli kapanış](../JMX_Library/gfx/gfxmainframe/LogViewer.cpp#L81) · [Toplu kapanış](../JMX_Library/gfx/gfxmainframe/LogViewerMgr.cpp#L141) | Bir log penceresini kapatma ve birden fazla pencereyi topluca kapatma. |
| `CL-2154` | İlk ve sonraki ürünlerde kullanılan puan sepetin kalan bakiyesinden düşülüyor. Sepet tamamlandığında geçici bakiye sıfırlanıyor. [İlk ürün](../SilkroadOnline/Client/client/Windows/CIFNewItemMallMessageBox.cpp#L496) · [Sonraki ürün](../SilkroadOnline/Client/client/Windows/CIFNewItemMallMessageBox.cpp#L543) | Çok ürünlü sepetin istemci ve sunucu bakiye sonucu. |
| `CL-0985` | Ekran dışı çizim hazırlığı veya kapanışı başarısız olduğunda önceki çizim hedefi ve derinlik yüzeyi geri yüklenmeye çalışılıyor. Geçici yüzey referansları hata yollarında da bırakılıyor. [Çizim akışı](../SilkroadOnline/Client/client/Renderer/CBufRender.cpp#L61) | Grafik aygıtı durum değişikliğinde portre ve grup önizlemelerinin yeniden çizilmesi. |
| `LD-002` | Dolu eş yuvası kaldırılıyor, giriş havuza dönüyor ve kullanım sayaçları güncelleniyor. [Eş tablosu](../Common/Framework/PeerTable.cpp#L58) | Yerel testte dolu, boş, sınır dışı ve yeniden kullanılan yuvalar geçti. |

## Çözümün uygulanışı

### CL-2127 · Takas yuvası ve altın teklifi

`SetSlotItem()`, otomatik yuva seçiminde ilk boş yuvayı arıyor. Aramadan sonra kaynak eşya, yuva indeksi ve yuva kontrolü doğrulanmadan diziye erişilmiyor. Uygun yuva bulunamazsa işlem mevcut listeye dokunmadan bitiyor. `HasOffer()` önce eşya yuvalarını tarıyor, ardından taraflardan herhangi birinin altın teklifi olup olmadığını bağımsız kontrol ediyor. [Yuva güncelleme](../SilkroadOnline/Client/client/Windows/CIFExchange.cpp#L622) · [Teklif kontrolü](../SilkroadOnline/Client/client/Windows/CIFExchange.cpp#L211)

### CL-0982 · Pencere faz dağıtımı

`CGWndBase::DispatchPhases()`, her iş parçacığında faz dağıtımı süren pencereleri tutuyor. Bir pencere bu dağıtım sürerken yeniden çağrılırsa iç çağrı `0` döndürüyor. Dış çağrı türetilmiş sınıfın sanal çizim çağrısını koruyup orta ve son fazlara devam ediyor. Görünürlük veya faz koşulu sağlanmadığında başlangıç değeri belirsiz bir sonuç yerine `0` dönüyor. [Faz dağıtımı](../SilkroadOnline/Client/client/Windows/CGWndBase.cpp#L245) · [CGWnd giriş noktası](../SilkroadOnline/Client/client/Windows/CGWnd.cpp#L92)

### CL-1974 · Modelsiz şahin efekti

`AttachHawk()`, şahin nesnesi başarıyla oluşturulduğunda görsel efektin sahipliğini ona aktarıyor. `OnCreate()`, model varsa animasyon geri çağrısını ve başlangıç yönünü kuruyor. Modelsiz durumda uçuş ve görsel efekt devam ediyor. Saldırı animasyonunun bitiş olayını beklemek yerine şahin, havada bekleme durumuna geçiyor. [Efekt aktarımı](../SilkroadOnline/Client/client/Entity/CIDecoSkill.cpp#L222) · [Oluşturma ve uçuş durumu](../SilkroadOnline/Client/client/Core/CIDPHawk.cpp#L121)

### CL-002 / CL-003 · Log penceresi kapanışı

`Close()` pencereyi `DestroyWindow()` ile kapatıp doğrudan onun sonucunu döndürüyor. Eşzamanlı gelen `WM_DESTROY`, pencerenin kullanıcı verisini temizledikten sonra nesnenin yöneticiden kaldırılmasını sağlıyor. `CloseAll()` kapanan kaydın anahtarını saklıyor ve bir sonraki kaydı `upper_bound()` ile buluyor. Bir pencere kapanamazsa kalan pencereleri deniyor ve toplu işlemin başarısız olduğunu bildiriyor. [Tekli kapanış](../JMX_Library/gfx/gfxmainframe/LogViewer.cpp#L81) · [WM_DESTROY](../JMX_Library/gfx/gfxmainframe/LogViewer.cpp#L206) · [Toplu kapanış](../JMX_Library/gfx/gfxmainframe/LogViewerMgr.cpp#L141)

### CL-2154 · Sepet puan bakiyesi

İlk ürün, seçilen puan ile ürün fiyatından küçük olanı kullanıyor ve farkı `m_llRemainingPoints` alanına yazıyor. Sonraki her ürün aynı hesabı kalan puan üzerinden yapıp kullandığı miktarı bakiyeden düşüyor. `EndBasketPurchase()` geçici bakiyeyi sıfırlıyor. [İlk ürün](../SilkroadOnline/Client/client/Windows/CIFNewItemMallMessageBox.cpp#L531) · [Sonraki ürün](../SilkroadOnline/Client/client/Windows/CIFNewItemMallMessageBox.cpp#L552) · [Sepet kapanışı](../SilkroadOnline/Client/client/Windows/CIFNewItemMallMessageBox.cpp#L566)

### CL-0985 · Çizim durumu ve yüzey referansları

`BeginRendering()` önce mevcut çizim hedefini ve derinlik yüzeyini saklıyor, ardından geçici hedeflerin bağlanması ve yeni sahnenin açılması için Direct3D dönüşlerini kontrol ediyor. Hedef değiştirme başladıktan sonra bir hata oluşursa `RestoreRenderState()` eski hedefleri geri yüklemeyi ve gerekirse önceki sahneyi sürdürmeyi deniyor. `EndRendering()` sahne kapanışı hata döndürse bile aynı temizleme yolunu çağırıyor. Bu yol geçici referansları serbest bırakıp çizim durumunu sıfırlıyor. [Çizim başlangıcı](../SilkroadOnline/Client/client/Renderer/CBufRender.cpp#L61) · [Kapanış ve geri yükleme](../SilkroadOnline/Client/client/Renderer/CBufRender.cpp#L101)

### LD-002 · Eş tablosundan kayıt kaldırma

`CPeerTable::Remove()` önce yuva sınırını ve kaydın varlığını denetliyor. Dolu yuvada kayıt temizlenip havuzun boş kuyruğuna dönüyor, yuva işaretçisi sıfırlanıyor ve tablo ile havuzun kullanım sayaçları birer azalıyor. Böylece aynı yuva daha sonra yeniden kullanılabiliyor. [Kayıt kaldırma](../Common/Framework/PeerTable.cpp#L58)

## Doğrulama

- `build.cmd FAST=1 client launcher` başarılı. Son kaynak değişiklikleriyle istemci yeniden bağlandı.
- Eş tablosu testi VC++ 2005 SP1 ile derlenip çalıştırıldı.
- Canlı oyun testi yapılmadı. Kalan işlevsel kontroller tabloda belirtilmiştir.

[İstemci hata analizi](../BugReport/Client/2026-12-11_Istemci_Hata_Analizi.md)

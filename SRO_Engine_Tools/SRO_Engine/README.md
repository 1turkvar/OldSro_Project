# SRO_Engine | OldSro harita editörü

Proje kökünde çalıştırın.

```cmd
SRO_Engine_Tools\SRO_Engine\build.cmd test
SRO_Engine_Tools\SRO_Engine\build\SRO_Engine.exe
```

Win32 x86 uygulaması depo içindeki VC++ 2005 SP1 ve Ninja ile derlenir. DirectX SDK June 2010 başlıkları ve x86 kitaplıkları toolchain\dxsdk üzerinden kullanılır. Çalıştırmak için D3D9 sürücüsü ve D3DX9_43.dll gerekir. Uygulamayı build klasöründe tutun. Otomatik kaynak BinOut\Client_Bin\Map.pk2 ve yanındaki Data.pk2 dosyasıdır. Ctrl+O ile başka Map.pk2 seçilebilir. PK2 dosyaları salt okunur açılır.

## 3B Editör

Başlangıç bölgesi varsa 25000 (168 / 97), yoksa ilk arazi kaydıdır. Merkez ve bulunan sekiz komşusu çizilir. Düzenleme merkezle sınırlıdır. Bölgeler sayfasında renkli hücreye tıklayın veya Region ID yazıp Enter tuşuna basın. Önceki ve Sonraki, boş ID’leri atlar.

| Kontrol | İşlem |
|---|---|
| Sağ tuşla sürükle | Kamerayı döndür |
| Orta tuşla sürükle veya WASD | Odağı arazi üzerinde taşı |
| Tekerlek, Home | Yakınlaştır, başlangıç görünümüne dön |
| Arazi ve sol sürükleme | Yükselt, alçalt, yumuşat veya ilk tıklamanın yüksekliğine düzleştir |
| Ctrl + sol tıklama | Zeminden DDJ dokusu örnekle |
| Doku boya | Oklarla kaplama seç, sol tuşla boya. Doku ölçeği korunur |
| Nesne | Modeli tıkla. Yeşil işaretlenen nesneyi X/Y/Z yönünde 5 birim taşı veya 5° döndür |
| Nesneler | Modelleri göster veya gizle |
| Ctrl+Z, Ctrl+Y | 64 işleme kadar geri al ve yinele |
| Ctrl+S | Aktif bölgenin düzenlenmiş verisini dışarı kaydet |

2B Map Editör yükseklik, ızgara ve doku ID incelemesini korur. Bu sayfada tekerlek fırça yarıçapını değiştirir. Her iki sayfa aynı belgeyi kullanır.

## Çıktı ve sınırlar

Export\<arşiv yolu özeti>\Map\<Z>\<X>.m arazi verisidir. Nesne konumu veya dönüşü değiştiğinde aynı dizine .o2 yazılır. Klasörü aç düğmesi çıktıyı gösterir. Mevcut çıktı açılışta tercih edilir. PK2’den geri yükle, iki veri kümesini kaynak arşivden belgeye alır. Önceki dosyaları korumak için aynı arşiv yolundaki sürümü değiştirmeden önce Export klasörünü ayırın.

Geçici dosyalar yazılıp karşılaştırılır. Önceki dosyalar için .bak oluşturulur. İkinci yazma hatasında nesne dosyası geri alınmaya çalışılır. İki dosya arasında elektrik kesintisi veya geri alma hatası için tam işlem garantisi yoktur. Dosyaları aynı anda birden fazla editörde açmayın. Kayıt hatasında .bak dosyalarını ve izinleri kontrol edin.

Arazi JMXVMAPM1000 biçimindedir. Dış kenardaki noktalar korunur. İç eğimler için normal tablosunda en yakın yön seçilir. Nesneler JMXVMAPO1001 yerleşimlerinden gelir. Aynı anahtarlı kayıtlar geçerli dosyada birlikte güncellenir. Kimlik ve hücre dizilimini korumak için nesne 320 × 320 birimlik hücresini terk edemez. Komşu dosyalardaki referanslar ve NavMesh otomatik güncellenmez. BSR kaynakları değişmez.

3B sayfa sabit mesh ve yüzeyleri gösterir. İstemcinin su, parçacık, animasyon, dinamik gölge ve hava geçişleri uygulanmaz. Arazi kaplamaları üçgen köşelerinin ağırlıklarıyla karıştırılır. Bazı meydan zeminleri modeldir. İstemcinin gizlediği arazi bloklarına 3B fırça uygulanmaz. Çıktıyı oyuna eklemeden önce test kopyasında çarpışma, yürüyüş ve komşu bölge geçişini doğrulayın.

Testler gerçek ekran sürücüsüyle gizli bir pencerede çalışır. Test arşivi OldSro Client_Bin sürümüdür. Sonuç build\test.log, görseller build\page1.bmp ile page7.bmp arasındadır.

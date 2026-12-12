# Eski dünya haritasından Downhang mağarasına geçiş

Media'nın `worldmap_localinfo.txt` dosyasında dünya haritasındaki Downhang mağara simgesinin hedefi `2001`. `worldmap_mapinfo.txt` bu kimliği dört katlı mağaranın ilk katıyla eşler. Eski `CIFWorldMap::OnMapButtonUp`, `1000` üzerindeki bağlantıları atlıyordu. Yeni `CNIFWorldMap::OnMapButtonUp`, `2000` üzerindeki bağlantıları `SelectDungeonMap` ile açar.

Eski harita mağara bağlantısında yeni görüntüleyiciyi açar. Hedef mağara verisi veya pencere bulunamazsa eski harita ekranda kalır. Başarılı geçişte eski pencere gizlenir. Pencerelerin farklı kontrol kimlikleri vardır. Esc ve dünya haritası kısayolu açık mağara penceresini kapatır. Sıradan bölge bağlantıları ve hedef seçim modu eski haritanın kendi akışını kullanır.

[Eski harita tıklaması](../SilkroadOnline/Client/client/Windows/CIFWorldMap.cpp) · [Pencere geçişi](../SilkroadOnline/Client/client/Windows/CGInterface.cpp) · [Mağara çizimi ve kat seçimi](../SilkroadOnline/Client/client/Windows/CNIFWorldMap.cpp)

## Mağara görünümünde eski arayüz

Önceki geçiş mağarayı yeni World Map penceresinde açtığı için düğmeler değişiyordu. Güncel istemcide `CIFWorldMap` mağara karolarını, harita simgelerini ve kat seçimini kendi penceresinde gösteriyor. Kat seçimi klasik `CIFVerticalSpinCtrl` kullanır. Mevcut dünya görünümüne dönme düğmesi ve harita sürükleme yolu mağarada da çalışır. Yeni World Map ile aynı kat verileri kullanılır. Kale haritasının dayandığı eski sınıf boyutu ve alan ofsetleri korunur. [Eski harita uygulaması](../SilkroadOnline/Client/client/Windows/CIFWorldMap.cpp)

`build.cmd FAST=1 client` başarılı. `BinOut/Client_Bin/sro_client.exe` derleme çıktısıyla SHA-256 düzeyinde eşleşti. Çıkarılmış Media ağacında Downhang simgesi, dört kat kaydı ve 36 harita dokusu doğrulandı. Canlı oyunda simge tıklama ve kat değiştirme testi bekliyor.

## Eski haritanın arka planı

Eski harita doğrudan `CGWnd::CreateWnd` ile oluşturulduğunda `CInterfaceResource` yükleyicisinin çerçeve dokusu ve `VirtualHook40` adımları atlanıyordu. İkinci adım, harita ve kenar dörtgenlerinin derinlik değerlerini, dünya karolarını ve işaret dokularını hazırlar. Bu eksik başlangıçta bölge simgeleri çizilirken harita zemini bozuk görünebilir. Eski pencere artık ekrana açılmadan önce `GDR_WORLDMAP` kaydındaki 652 × 424 boyut ve çerçeve dokusuyla kuruluyor, ardından harita kaynakları hazırlanıyor. [Pencere kurulumu](../SilkroadOnline/Client/client/Windows/CGInterface.cpp) · [Harita kaynak kurulumu](../SilkroadOnline/Client/client/Windows/CIFWorldMap.cpp) · [Kaynak yükleyici](../SilkroadOnline/Client/client/Resources/CInterfaceResource.cpp)

## Yeni pencereye ulaşan mağara tıklaması

Ekran görüntüsünün alındığı oturumun başlangıç kaydı klasik seçimi (map=1) doğruluyor. O oturumda tıklamayı alan nesne kaydedilmemiş. CNIFWorldMap kendi görünürlük ve mağara tıklama işleyicilerinde bu tercihi kontrol etmiyordu. Klasik modda yeni dünya haritasının gösterilmesi engellendi. Tıklama yine bu nesneye ulaşırsa hedef kat klasik pencereye iletilir. Kontrol yalnızca dünya haritası sınıfına uygulanır. [Görünürlük ve tıklama](../SilkroadOnline/Client/client/Windows/CNIFWorldMap.cpp).

## Mağara ipucu ve katlar

Mağara simgesi kendi bölge adını gösterir. Kat seçici otomatik hareket düğmesiyle çakışmaz. Katlar kayıt koleksiyonunda aranır, başlık yerelleştirilmiş bölge veya oda adını ve katı gösterir. Canlı oyun doğrulaması bekliyor.

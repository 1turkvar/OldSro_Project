# Kalabalık kontrolü ve D3D9On12 görüntü kalitesi

16 Aralık 2026 • Uygulama ve canlı ölçüm planı

## Önceki ölçümün sınırı

[Önceki karşılaştırmada](2026-12-16_D3D9_D3D9On12.md) benzer çizim sayılı yaklaşık 14 saniyelik kesitlerde D3D9On12 için 138,43 FPS, D3D9 için 104,62 FPS ölçüldü. CPU süresi 9,142 ms'den 5,946 ms'ye indi. Present 0,308 ms'den 1,147 ms'ye çıktı. Kalabalık bayrağı kapalıydı. Ayrıca eski oyuncu sayacı güvenilir değildi.

## 1. Yeni sayaçlar

[Panel](../SilkroadOnline/Client/client/Core/PerformancePanel.inl) önceki kareden kalan sayıyı yeni kare sonunda çıkarıyordu. [SWorld](../SilkroadOnline/Client/Landscape/MapEngine/SWorld.cpp) arada dış dünya sayacını sıfırlıyordu. Ardışık iki karede 80 kullanıcı çizildiğinde sonuç 0 olabiliyor, sayı azaldığında işaretsiz çıkarma taşabiliyordu. Yeni sürümde sayaç ana çizim başında sıfırlanıyor. İç mekân da bu başlangıcı kullanıyor. Yansıma sonunda ana sahnenin değeri geri yükleniyor.

| Alan | Anlamı |
|---|---|
| Oyuncu / players | Görünürlük kontrolünü geçen CICUser::Render çağrılarının kare ortalaması. Benzersiz hesap sayısı değildir. |
| Karakter / characters | CClassLink<CICharactor> listesindeki canlı karakter sayısının ortalaması. Kamera dışında kalanlar ve kullanıcı dışı karakterler dahil olabilir. |
| Kalabalık / crowd_frames | Motor bayrağının açık olduğu kare sayısı. Eşik 100 yüklü karakter. Güncelleme zamanlaması nedeniyle anlık değerler kısa süre farklı olabilir. |
| Su / water_size | Hedefin bir kenar uzunluğu. 0 hedef ayrılmadığını gösterir. |
| Su satırında soldaki / sağdaki sayı | Ölçüm aralığındaki yansıma çizimi / önbellekten kullanım. Günlükte reflections / reused olarak geçer. |
| renderer, size | Etkin aygıt ve arka tampon genişlik × yükseklik bilgisi. |

[Analiz aracı](../tools/Analyze-Performance.ps1) açık günlüğü paylaşarak okur. Eski players değerini NA gösterir. Grafik yolu, çözünürlük, sunum aralığı, tampon sayısı ve su boyutu farklıysa örnekleri ayrı gruplar. Karışık kalabalık aralıklarını, ısınma ve kısmi ölçümleri dışarıda tutar.

## 2. D3D9On12 su profili

Su yansıması oyun ayarından açıkken [WorldPost.inl](../SilkroadOnline/Client/Landscape/MapEngine/WorldPost.inl) ve SWorld aşağıdaki kuralları uygular. D3D9On12 arayüzü gerçek cihazda doğrulanır.

| Özellik | D3D9 veya WaterOn12=0 | D3D9On12 ve WaterOn12=1 |
|---|---:|---:|
| Renk ve derinlik | 512×512 | 640×640 |
| Hedef başına piksel | 262.144 | 409.600 |
| Tek çizimden sonraki kullanım | En çok 1 kare | En çok 3 kare |
| En uzun yaş | 40 ms | 40 ms |
| Sabit 10 ms kare aralığıyla 120 karelik karar testi | 60 çizim | 30 çizim |

Çözünürlük her eksende %25, piksel sayısı %56,25 artar. A8R8G8B8 ve D16 için teorik ek alan 864 KiB. Sürücü hizalaması hariçtir. Sabit kamera örneğinde toplam hedef pikseli %21,875 azalır. Bu hesap GPU süresi veya FPS ölçümü değildir.

Kamera matrisi, projeksiyon, bölge, su seviyesi veya su altı durumu değişirse önbellek kullanılmaz. Sabit kamerada hareket eden nesnelerin yansıması 40 ms geriden gelebilir. Sürekli kamera hareketinde büyük hedef daha pahalı olabilir. Yeni renk ve derinlik yüzeyleri birlikte oluşturulamazsa çalışan çift korunur. İlk büyük tahsis başarısızsa 512 hedefi denenir. Hedef yoksa sade su yolu kullanılır.

## 3. Canlı kontrol

1. Kalabalık bir şehirde su görünmeyen sabit noktayı seç. Ctrl+F11 üzerinde oyuncu çizimlerini, karakter sayısını ve kalabalık bayrağını izle. Kamerayı döndürünce çizilen oyuncu sayısı değişirken yüklü karakter sayısı aynı kalabilir.
2. İki grafik yolunda aynı rota, kalite, saat, çözünürlük ve sunum ayarlarını kullan. 30 saniye ısınmadan sonra 60 saniye kaydet. Sırayı değiştirerek üçer koşu yap. Ctrl+Shift+F11 ayrıca instancing durumunu değiştirdiği için ayrı dene.
3. Su testi için D3D9On12 sabit kalsın. EXE yanındaki Setting\Graphics.ini dosyasında [Graphics] bölümünde WaterOn12=0 eski, WaterOn12=1 yeni yolu seçer. Anahtar yokken yeni profil açıktır. Her karşılaştırmada yeniden başlat. Diğer ayarları koru.
4. Aynı kıyıda 60 saniye sabit kamera ve 60 saniye hareketli kamera ölç. Karşı kıyıdaki ince çizgileri, karakter yansımalarını, su altına geçişi, Alt+Tab ve çözünürlük değişimini karşılaştır. Gecikme veya hareketli sahnede tekrarlanabilir kayıp varsa WaterOn12=0 ile geri dön.
5. Proje kökünden .\tools\Analyze-Performance.ps1 çalıştır. Oturumları -Path ile seç. Kalabalık karşılaştırmasında crowd grubunu ve benzer players, characters, draw değerlerini kullan. Yeniden kullanım oranı reused / (reflections + reused). Payda 0 ise su karşılaştırması yapılamaz.

## 4. Ölçüme göre sonraki çalışmalar

| Belirti | Sonraki deney | Kalite kontrolü |
|---|---|---|
| CPU süresi karakter sayısıyla artıyor | Animasyon, model gönderimi ve isim etiketlerini ayrı zamanla. Ardından instancing A/B dene. | Yakın oyuncu, seçili hedef, binek ve saldırı pozları |
| GPU süresi suya bakarken artıyor | Yansıma maliyetini ayrı ölç. Hareketli ve sabit kamerada 512 ve 640 hedeflerini karşılaştır. | Titreşim, keskinlik ve gecikme |
| Gölge geçişleri CPU sınırına neden oluyor | Mevcut on ayrı hedefle atlas prototipini aynı karakterlerle karşılaştır. | Gölge taşması, uzaklık geçişi ve cihaz kaybı |
| Present yükseliyor | Aynı ekran modu ve VSync ile sunum süresi dağılımını karşılaştır. | Gecikme, yırtılma ve takılma |

Atlas, yeni animasyon kademeleri ve otomatik çözünürlük geçişi henüz uygulanmadı.

## 5. Doğrulama

RX 6650 XT'de tools\tests\world_post.cmd ve tools\tests\instancing.cmd hem parametresiz hem --on12 ile geçti. Hedef boyutları Reset öncesi ve sonrası doğrulandı. 99/100/101 eşiği, yansıma sayacı izolasyonu, sabit kullanıcı sayısı, kamera değişimi, süre aşımı ve efekt piksel testleri geçti. Panel örnekleri yapay veridir. Kamera karar testi tam dünya çizimini ölçmez. FAST istemci bağlandı ve dağıtılan EXE/PDB özetleri eşleşti.

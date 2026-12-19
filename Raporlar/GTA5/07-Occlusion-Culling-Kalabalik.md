# GPU örtülme analizi · D3D9 · 17 Aralık 2026

**Yeni Ctrl + Shift + F11 testi pencere odağı kaybolunca kesildi.** Karakter sorguları incelenen kalabalık bölümde hiçbir oyuncu, mob veya ekipman çizimini elemedi. Harita nesneleri kısmen elendi. Örtülmeye ait net FPS ve CPU model farkı bu testle ölçülemedi.

## Son kısayol kaydı

[22:05:45 oturumu](../../BinOut/Client_Bin/Log/sro_client_20261217_220545.log#L1064) D3D9, 1920 × 1080. 1064. satırda ısınma, 1065. satırda 22:09:35,657 anında `Window De-Activate`, 1068. satırda `kind=partial mode=on` var. [Panel](../../SilkroadOnline/Client/client/Core/PerformancePanel.inl#L102) oyun odağı kaybolunca testi kesiyor. 22:10:01,620’de pencere yeniden etkinleşmiş. Kapalı faz ve bu denemeye ait özet oluşmamış.

| Son kısmi ölçüm | Sonuç |
|---|---:|
| Örnek | 12 kare, 336,40 ms |
| Kayıtlı karakter / oyuncu çizimi | 205 / 108 |
| FPS | 35,67 |
| Draw call / 3B draw call | 5.267,08 / 3.831,08 |
| CPU model / görünürlük | 10,552 / 1,578 ms |
| Aday / karakter sorgusu | 69 / 5,67 |
| Elenen oyuncu / mob / ekipman | 0 / 0 / 0 |

22:10:24’e kadar yeni kayıtta en yüksek pencere ortalaması 213,88 karakter. 208–209. satırlardaki tamamlanmış A/B özetleri 10,99 ve 14,04 karakterle alınmış. Bu nedenle 300 karakterlik ölçüm olarak kullanılmadı. 305 karakterli eski test aşağıda ayrı gösterildi.

## Yeni sürümde 108 oyuncu çiziminin sabit kaldığı bölüm

[22.05 kaydında](../../BinOut/Client_Bin/Log/sro_client_20261217_220545.log#L845) 845–969. satırları seçtim. 22:07:42,700–22:08:46,545 pencere bitişleri arasındaki 125 tam canlı pencere 64,372 saniye ve 2.251 kare içeriyor. Tüm karelerde kalabalık modu açık. Pencere başına ortalama karakter sayısı 206–213,88 aralığında. [Karakter sayacı](../../SilkroadOnline/Client/client/Core/PerformancePanel.inl#L152) kayıtlı karakterleri, [oyuncu sayacı](../../SilkroadOnline/Client/client/Entity/CICUser.cpp#L374) görünürlük kontrolünden geçen kullanıcı çizimlerini sayıyor. Bu ikisi arasındaki fark örtülme sayısını vermez.

| Ölçüm | Kare ortalaması |
|---|---:|
| FPS | 34,97 |
| Draw call / 3B draw call | 5.460,36 / 4.113,04 |
| CPU / GPU / Present | 28,279 / 6,626 / 0,299 ms |
| CPU model / görünürlük | 10,962 / 1,610 ms |
| Model içindeki ekipman payı | 7,122 ms |
| Karakter adayı / GPU sorgusu | 68,95 / 4,34 |
| Elenen oyuncu / mob / ekipman | 0 / 0 / 0 |
| Harita sorgusu / elenen harita nesnesi | 1,34 / 0,92 |

FPS toplam kare sayısının toplam süreye bölünmesiyle, diğer değerler kare veya geçerli örnek sayısına göre ağırlıklandırılarak hesaplandı. Özet ve geçiş satırları tekrar sayılmadı. 125 pencerenin tamamında sınır CPU. Model süresi CPU süresinin %38,8’ini, ekipman model süresinin %65,0’ını oluşturuyor. Ekipman süresi model süresine dahildir.

Bu bölümde yaklaşık 9.762 karakter sorgusu ve sıfır karakter elemesi var. [Her sorgu](../../SilkroadOnline/Client/client/Renderer/FieldVisibility.h#L191) bir kutu çiziyor ve [toplam çağrı sayısına](../../SilkroadOnline/Client/Landscape/MapEngine/SWorld.cpp#L2524) ekleniyor. Karakter sorguları yaklaşık **+4,34 draw/kare** getirdi, toplamın %0,08’i. Karakter modeli gönderimi atlanmadığından bu yoldan model tasarrufu gözlenmedi. Haritada elenen nesnelerin draw maliyeti değişken. Görünürlük süresi frustum ve diğer kontrolleri de içerdiğinden tamamı GPU sorgularına yüklenemez.

## Kısayolun ölçtüğü fark

[PerformancePanel.inl](../../SilkroadOnline/Client/client/Core/PerformancePanel.inl#L139) A/B sırasında `g_instanceStream.paused` değerini değiştiriyor. [SWorld.cpp](../../SilkroadOnline/Client/Landscape/MapEngine/SWorld.cpp#L2518) karakter ve harita sorgularını bu anahtardan bağımsız çalıştırıyor. İki bölüm arasındaki fark, tek başına örtülmenin kazancını vermez. `saved` alanı iskelet, statik model ve yazı instancing tasarruf tahminidir.

Önceki [11.52 kaydının](../../BinOut/Client_Bin/Log/sro_client_20261217_115200.log#L1013) 1013–1014. satırlarında 305 karakter, 194 oyuncu çizimi ve D3D9 var. Instancing açıkken 25,39 FPS, 7.501,27 draw/kare ve 16,651 ms model süresi, kapalıyken 25,08 FPS, 7.605,66 draw/kare ve 16,924 ms ölçüldü. Bu eski sürümde eleme sayaçları yok. Sahne ve sürüm farkından dolayı bu sayılar yeni ölçümün kontrol grubu olarak kullanılamaz.

## Etkiyi ayıracak deney

Aynı sürüm, sahne, kamera, oyuncu dağılımı ve sabit instancing ayarıyla yalnızca karakter sorgularını ve eleme kararını birlikte açıp kapatan ayrı bir A/B anahtarı gerekir. Harita sorguları sabit kalmalı. Sorgu havuzunu geçişte temizleyip ısınmayı dışarıda bırakmak, açık alan ve tepe arkasında ayrı ayrı en az üç A/B ve B/A tekrarı yapmak gerekir. FPS, toplam draw, CPU model ve görünürlük süreleri birlikte değerlendirilmeli. Kamera dönüşü ve ekipman değişiminde kaybolan modeller ayrıca kontrol edilmeli.

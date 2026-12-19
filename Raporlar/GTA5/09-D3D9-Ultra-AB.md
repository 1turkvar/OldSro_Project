# D3D9 Ultra kalabalık sahne ölçümü • 17 Aralık 2026

**İki A/B testi tamamlandı. Çalışan Release sürümü son CPU yamasını içermiyor.** Bu oturumda örtülme açıkken FPS %3,43 yükseldi. Instancing 65,13 çağrı azalttı ve FPS yaklaşık aynı kaldı. İki sonuç da tek koşuya ait.

## Sürüm ve ölçüm denetimi

22.29.48 oturumuyla aynı saniyede başlayan sro_client işleminin ana modül boyutu 12.029.952 bayt ve giriş noktası RVA değeri 8.039.631. İkisi de Release ile eşleşiyor. FAST değerleri 12.218.368 ve 8.191.869. BinOut/Client_Bin/sro_client.exe ve build/bin/sro_client.exe SHA256 değeri 83B397D9E9B8BD08E7BCD18C3E0F2ACBF27EE615C8C9BCF92F008B8596B1EA4A. Önceden kopyalanan FAST sürümünün SHA256 değeri A5105A9E72E1CAD2313E58C5600BA45294B911CC98F2D12E391E3C67E3DD41EC.

Release bağlantısı 22.28.35’te bitti. build/.ninja_log ve build/obj altındaki CObjRendererVS, CGFontTexture, CObjRenderer ve SWorld nesneleri 22.12–22.20 aralığında derlenmiş. SkinRun.inl, FieldVisibility.h ve InstanceShaders.h değişiklikleri 22.22–22.23 aralığında. Yeni GlyphPixel bayt kodu yalnızca hazırlanan FAST dosyasında bulundu. BinOut'un ne zaman değiştiği bilinmiyor.

D3D9, 1920×1080, VSync kapalı. Ultra ve 300 karakter bilgisi kullanıcı beyanı. Dört fazın tamamında log ortalaması 191 oyuncu ve 402 karakter. Sayaçlar oluşturulan test karakteri sayısını doğrudan ölçmüyor. Her faz yaklaşık 10 saniye. Toplam 982 karenin tamamında CPU grupları ve 980 karede GPU süresi var. Bütün fazlarda limit=CPU. Süreler ms/kare. Ekipman süresi materyal, kemik ve çizimle örtüşür. Farklar sağ sütun eksi sol sütun, yüzdeler soldaki değere göre. Yuvarlanmış özetler nedeniyle ham log farklarında küçük sapmalar olabilir.

## 1. Ctrl+Shift+F9 • örtülme

Instancing iki fazda da açık. Açık 254, kapalı 246 kare. off_clean=1 ve actor_queries_seen=1.

| Ölçüm | Kapalı | Açık | Fark | Değişim |
|---|---:|---:|---:|---:|
| FPS | 24,52 | 25,36 | +0,84 | +3,43% |
| CPU | 40,430 | 39,096 | -1,334 | -3,30% |
| GPU | 16,607 | 15,815 | -0,792 | -4,77% |
| Present | 0,333 | 0,313 | -0,020 | -6,01% |
| Draw/kare | 7275,29 | 7244,95 | -30,34 | -0,42% |
| 3D draw/kare | 5778,37 | 5760,95 | -17,42 | -0,30% |
| Model | 18,013 | 17,127 | -0,886 | -4,92% |
| Ekipman | 12,444 | 11,948 | -0,496 | -3,99% |
| Materyal | 2,047 | 1,918 | -0,129 | -6,30% |
| Kemik | 1,424 | 1,343 | -0,081 | -5,69% |
| Model draw | 9,657 | 9,240 | -0,417 | -4,32% |
| İsim | 4,199 | 4,076 | -0,123 | -2,93% |
| Görünürlük | 1,465 | 1,898 | +0,433 | +29,56% |
| Efekt | 4,896 | 4,588 | -0,308 | -6,29% |
| Arayüz | 3,046 | 2,916 | -0,130 | -4,27% |

Açıkken karede 105 aday, 6,61 karakter sorgusu, 0 oyuncu, 0 mob ve 0 ekipman elemesi var. Haritada 0,58 sorgu ve 2,75 eleme var. Sonuçlar birden çok kare kullanılabiliyor. 30,34 toplam çağrı farkının 17,42’si 3D. Görünürlük maliyeti 0,433 ms arttı. FPS farkını karakter elemesine bağlayamayız.

## 2. Ctrl+Shift+F11 • instancing

Örtülme iki fazda da açık. Her faz 241 kare.

| Ölçüm | Kapalı | Açık | Fark | Değişim |
|---|---:|---:|---:|---:|
| FPS | 24,08 | 24,03 | -0,05 | -0,21% |
| CPU | 41,192 | 41,260 | +0,068 | +0,17% |
| GPU | 17,378 | 17,321 | -0,057 | -0,33% |
| Present | 0,322 | 0,329 | +0,007 | +2,17% |
| Draw/kare | 7339,84 | 7274,71 | -65,13 | -0,89% |
| 3D draw/kare | 5825,84 | 5760,71 | -65,13 | -1,12% |
| Model | 17,753 | 17,601 | -0,152 | -0,86% |
| Ekipman | 12,252 | 12,283 | +0,031 | +0,25% |
| Materyal | 1,976 | 1,982 | +0,006 | +0,30% |
| Kemik | 1,404 | 1,382 | -0,022 | -1,57% |
| Model draw | 9,522 | 9,536 | +0,014 | +0,15% |
| İsim | 4,124 | 4,118 | -0,006 | -0,15% |
| Görünürlük | 1,955 | 1,915 | -0,040 | -2,05% |
| Efekt | 4,607 | 4,806 | +0,199 | +4,32% |
| Arayüz | 4,021 | 4,019 | -0,002 | -0,05% |

3D çağrılar 65,13 azaldı. Ekipman CPU süresi 0,031 ms arttı. Aktif GPU parçacıkları 0’dan 1.530,61’e çıktı. Dolayısıyla bu test ekipman instancing etkisini tek başına ölçmüyor. İki özellik de açıkken F9 ve F11 ortalamaları 25,36 ve 24,03 FPS. Arayüz 2,916 ve 4,019 ms. Bu değişkenlik her iki A/B farkından daha büyük.

## 3. Önceki örtülme testiyle karşılaştırma

| Ölçüm | 22.20 açık | 22.29 açık | Fark | Değişim |
|---|---:|---:|---:|---:|
| FPS | 20,63 | 25,36 | +4,73 | +22,93% |
| CPU | 48,066 | 39,096 | -8,970 | -18,66% |
| GPU | 20,113 | 15,815 | -4,298 | -21,37% |
| Present | 0,380 | 0,313 | -0,067 | -17,63% |
| Draw/kare | 7254,32 | 7244,95 | -9,37 | -0,13% |
| 3D draw/kare | 5758,41 | 5760,95 | +2,54 | +0,04% |
| Model | 21,624 | 17,127 | -4,497 | -20,80% |
| Ekipman | 15,150 | 11,948 | -3,202 | -21,14% |
| Materyal | 2,581 | 1,918 | -0,663 | -25,69% |
| Kemik | 1,768 | 1,343 | -0,425 | -24,04% |
| Model draw | 11,526 | 9,240 | -2,286 | -19,83% |
| İsim | 4,844 | 4,076 | -0,768 | -15,85% |
| Görünürlük | 2,236 | 1,898 | -0,338 | -15,12% |
| Efekt | 5,291 | 4,588 | -0,703 | -13,29% |
| Arayüz | 3,729 | 2,916 | -0,813 | -21,80% |

| Ölçüm | 22.20 kapalı | 22.29 kapalı | Fark | Değişim |
|---|---:|---:|---:|---:|
| FPS | 23,16 | 24,52 | +1,36 | +5,87% |
| CPU | 42,809 | 40,430 | -2,379 | -5,56% |
| GPU | 18,163 | 16,607 | -1,556 | -8,57% |
| Present | 0,357 | 0,333 | -0,024 | -6,72% |
| Draw/kare | 7405,98 | 7275,29 | -130,69 | -1,76% |
| 3D draw/kare | 5780,70 | 5778,37 | -2,33 | -0,04% |
| Model | 19,321 | 18,013 | -1,308 | -6,77% |
| Ekipman | 13,348 | 12,444 | -0,904 | -6,77% |
| Materyal | 2,211 | 2,047 | -0,164 | -7,42% |
| Kemik | 1,559 | 1,424 | -0,135 | -8,66% |
| Model draw | 10,309 | 9,657 | -0,652 | -6,32% |
| İsim | 4,324 | 4,199 | -0,125 | -2,89% |
| Görünürlük | 1,592 | 1,465 | -0,127 | -7,98% |
| Efekt | 4,597 | 4,896 | +0,299 | +6,50% |
| Arayüz | 3,656 | 3,046 | -0,610 | -16,68% |

Önceki koşuda açık faz kapalıya göre %10,90 daha yavaştı. Yeni koşuda fark yön değiştirdi. Önceki açık fazda 196 oyuncu, 403 karakter ve 580,05 GPU parçacığı vardı. Yeni fazda 191, 402 ve 1.530,59. Önceki ölçüm sırasında derleme de çalışıyordu. Özellikle 3D çağrıların açık fazlar arasında 2,54 artması, FPS yükselişini daha az model çizimine bağlamayı desteklemiyor.

## 4. Önceki instancing testiyle karşılaştırma

| Ölçüm | 11.52 açık | 22.29 açık | Fark | Değişim |
|---|---:|---:|---:|---:|
| FPS | 25,39 | 24,03 | -1,36 | -5,36% |
| CPU | 39,047 | 41,260 | +2,213 | +5,67% |
| GPU | 17,724 | 17,321 | -0,403 | -2,27% |
| Present | 0,326 | 0,329 | +0,003 | +0,92% |
| Draw/kare | 7501,27 | 7274,71 | -226,56 | -3,02% |
| 3D draw/kare | 6050,27 | 5760,71 | -289,56 | -4,79% |
| Model | 16,651 | 17,601 | +0,950 | +5,71% |
| İsim | 4,886 | 4,118 | -0,768 | -15,72% |
| Görünürlük | 1,194 | 1,915 | +0,721 | +60,39% |
| Efekt | 4,124 | 4,806 | +0,682 | +16,54% |
| Arayüz | 3,816 | 4,019 | +0,203 | +5,32% |

| Ölçüm | 11.52 kapalı | 22.29 kapalı | Fark | Değişim |
|---|---:|---:|---:|---:|
| FPS | 25,08 | 24,08 | -1,00 | -3,99% |
| CPU | 39,535 | 41,192 | +1,657 | +4,19% |
| GPU | 18,808 | 17,378 | -1,430 | -7,60% |
| Present | 0,322 | 0,322 | 0,000 | 0,00% |
| Draw/kare | 7605,66 | 7339,84 | -265,82 | -3,50% |
| 3D draw/kare | 6154,66 | 5825,84 | -328,82 | -5,34% |
| Model | 16,924 | 17,753 | +0,829 | +4,90% |
| İsim | 4,818 | 4,124 | -0,694 | -14,40% |
| Görünürlük | 1,191 | 1,955 | +0,764 | +64,15% |
| Efekt | 4,133 | 4,607 | +0,474 | +11,47% |
| Arayüz | 3,810 | 4,021 | +0,211 | +5,54% |

Eski testte açık faz 104,39 çağrı azaltıp 0,31 FPS kazandırmıştı. 194 oyuncu ve 305 karakter vardı. Bu eski kayıtta örtülme durumu ve model alt grupları yok. Yalnızca tarihsel karşılaştırma yapılabilir.

## Sonuç ve sonraki ölçüm

Öncelik ekipman. F9 açık fazında modelin yaklaşık %70’i ekipmana ait. GPU 15,815 ms ve Present 0,313 ms iken CPU 39,096 ms. Yeni yamayı değerlendirmek için aynı yapılandırmada eski ve yeni derlemelerin kimliğini açılışta doğrula. Sabit kamera ve aynı karakter yükünde derleme çalışmazken en az üç tekrar al. Harita ve karakter sorgularını ayrı değerlendir. İsim süresi için eşit etiket sayısını, ekipman için gruba giren parça ve çizim sayısını izle.

## Kaynaklar

- [Yeni oturum](../../BinOut/Client_Bin/Log/sro_client_20261217_222948.log) satır 1191–1193 ve 1245–1246.
- [Önceki örtülme](../../BinOut/Client_Bin/Log/sro_client_20261217_222051.log) satır 1276–1278. Oyuncu sayısı değişen ilk koşu dışarıda bırakıldı.
- [Önceki instancing](../../BinOut/Client_Bin/Log/sro_client_20261217_115200.log) satır 1013–1014.
- [Ölçüm kodu](../../SilkroadOnline/Client/client/Renderer/PerformanceLog.h) ve [CPU değişiklikleri](08-CPU-Kalabalik.md).


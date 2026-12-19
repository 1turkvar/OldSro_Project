# D3D9 ekipman ve isim çizimi • 18 Aralık 2026

[08.04.46 oturumunda](../../BinOut/Client_Bin/Log/sro_client_20261218_080446.log) ekipman instancing çalışıyor. Net FPS kazancı doğrulanmadı. İnceleme sırasında BinOut EXE özeti yeni Release ile eşleşti.

## Test geçerliliği

967–968. satırlarda ilk testin açık fazı 926 karede ortalama 6,42 oyuncu ve 92,45 FPS. Yalnız 33 kare kalabalık modunda. Kapalı faz 284 karenin tamamında kalabalık, 153 oyuncu ve 28,38 FPS. Paneldeki +%225,7 farklı yüklerden kaynaklanan bir karşılaştırma. İkinci testin kaydedilen açık ölçümü 1731–1733. satırlarda 21 kare ve 1,31 saniye. Kapalı faz veya özet yok.

## Oyuncu sayısı eşleşen bölümler

| Ölçüm | Kapalı, satır 968 | Açık canlı, 971–1618 |
|---|---:|---:|
| Oyuncu / karakter | 153 / 303 | 153 / 303 |
| Süre ve kare | 10,01 sn, 284 | 23,72 sn, 643 |
| FPS | 28,38 | 27,11 |
| CPU ms | 34,88 | 36,56 |
| GPU ms | 12,20 | 11,45 |
| Draw/kare | 5.903,68 | 5.308,36 |
| Model ms | 14,52 | 13,76 |
| Ekipman ms | 9,99 | 9,40 |
| İsim ms | 2,85 | 4,89 |
| Arayüz ms | 5,06 | 5,78 |

Açık bölümde çağrı sayısı %10,08 ve model süresi 0,76 ms daha düşük. İsim ve arayüz toplamı 2,75 ms daha yüksek. İlk 9,93 saniyelik açık bölümde de 26,68 FPS ve 4,95 ms isim süresi ölçüldü. Bunlar ardışık gözlemler. Panel içeriği, efektler ve iş yükü değişebilir. Instancing anahtarı hem isimleri hem parçacıkları hem modelleri etkiliyor. Fark ekipmana tek başına atfedilemez.

## Daha yoğun sahne

1647–1706. satırlarda ilk yükleme geçişinden sonra ve odak kaybından önce 60 tam pencere, 487 kare, 31,70 saniye. 327 oyuncu ve 603 karakter. 15,36 FPS, CPU 64,73 ms, GPU 34,05 ms, Present 0,33 ms, 8.816 çağrı. Bütün pencereler CPU sınırlı. Model 27,89 ms, bunun içinde ekipman 20,08 ms. İsimler 10,77 ms. Karakter sorguları kare başına 3,47 iken elenen oyuncu, mob ve ekipman sıfır.

| Kare başına parça | 153 oyuncu | 327 oyuncu |
|---|---:|---:|
| Toplam | 2.234 | 4.457 |
| Gönderilmeyen | 1.094 | 2.027 |
| Denenen | 1.140 | 2.430 |
| Tam katılım | 36 (%3,16) | 90,09 (%3,71) |
| Kısmi | 0 | 0 |
| Modifier / parlama | 883 | 1.927 |
| Parçacık paleti | 37 | 84 |
| Ortak mesh eşi yok | 149,41 | 232,55 |
| Materyal / aralık | 22,59 | 72,36 |
| Düzen uyuşmazlığı | 4 | 16 |
| Bağlam | 8 | 8 |

Önceki [07.48.07 oturumunda](../../BinOut/Client_Bin/Log/sro_client_20261218_074807.log) 166 oyuncuda 1.228 deneme ve sıfır katılım vardı. Yeni durumda 327 oyuncuda denemelerin %79,30’u modifier veya parlama nedeniyle normal çizime gidiyor. [SkinRun.inl](../../SilkroadOnline/Client/client/Objects/SkinRun.inl) aynı sayaçta iki durumu birleştiriyor. Sonraki ölçümde parlama, aktif modifier ve animasyon modifier ayrılmalı. İsimlerde atlas geçişleri, GPU gönderimleri ve tekli çizime dönüşler ölçülmeli. Beyaz dikdörtgenler yeni ekran görüntüsünde görünmüyor.

FPS toplam kare / toplam saniye, CPU ve sayaçlar kare ağırlıklı, GPU geçerli GPU örneği ağırlıklı hesaplandı. [Sayaç açıklamaları](10-Ekipman-Instancing-Sayaclari.md). Kontrollü tekrar için karakterleri testten önce oluştur, sayı sabitlenince Ctrl+Shift+F11 tuşlarına bir kez bas. 22 saniye boyunca kamerayı, odağı ve karakter sayısını koru.

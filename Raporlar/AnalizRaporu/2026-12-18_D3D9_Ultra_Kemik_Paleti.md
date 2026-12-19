# D3D9 Ultra • 300 karakter • 18 Aralık 2026

**Güncel sonuç 26,76 FPS.** Kalabalık bölümün 151 ölçüm penceresinin tamamında istemci CPU sınırı bildirdi. Önceki kayda göre FPS %8,2 düştü ve CPU süresi 3,06 ms arttı. Çizilen oyuncu sayısı da 157’den 190’a çıktı (+%21). Bu kayıtlar kemik paleti değişikliğinin tek başına etkisini ölçmüyor.

## Canlı çizim karşılaştırması

| Kare başına ölçüm | 22.09 oturumu | 22.51 oturumu | 23.01 oturumu |
|---|---:|---:|---:|
| Kare | 830 | 3.073 | 2.091 |
| Çizilen oyuncu | 161 | 157 | 190 |
| Karakter sayacı | 311,1 | 313,2 | 305,6 |
| FPS | 25,92 | 29,15 | 26,76 |
| CPU (ms) | 38,108 | 33,928 | 36,991 |
| GPU (ms) | 9,874 | 9,605 | 10,683 |
| Present (ms) | 0,404 | 0,347 | 0,346 |
| Model (ms) | 16,028 | 13,527 | 15,170 |
| Ekipman payı (ms) | 10,413 | 8,905 | 9,903 |
| Model çizim çağrıları (ms) | 7,797 | 6,884 | 7,373 |
| Kemik (ms) | 1,452 | 1,169 | 1,622 |
| Materyal (ms) | 1,778 | 1,438 | 1,575 |
| Animasyon (ms) | 2,021 | 1,781 | 1,955 |
| Efekt (ms) | 3,588 | 2,853 | 3,703 |
| Arayüz (ms) | 6,113 | 6,297 | 6,918 |
| İsim (ms) | 2,039 | 1,741 | 1,615 |
| Toplam draw call | 4.092 | 4.165 | 4.264 |
| 3D draw call | 3.329 | 3.395 | 3.490 |
| Tam gruplanan ekipman | 280 | 282 | 430 |

CPU artışının en büyük kalemleri model (+1,64 ms), efekt (+0,85 ms) ve arayüz (+0,62 ms). Ekipman modelin içindedir ve çizim, kemik, materyal süreleriyle örtüşür. GPU ile CPU süreleri de toplanmaz. 22.09 oturumuna göre FPS %3,3 daha yüksek, CPU 1,12 ms daha kısa.

## A/B kaydının sınırı

23.05.44’te players=301 görülen iki pencere de var (2141–2145). Yalnız 29 kare ve 1,045 saniye boyunca 27,75 FPS, CPU 35,51 ms, model 17,14 ms ve kemik 2,72 ms ölçüldü. İsim süresi 0,27 ms ve tam gruplanan ekipman 1.310 olduğundan sahne yükü de farklı. Bu kısa bölümü ana ortalamaya katmadım.

23.02.15 özetindeki açık bölümde 742 karenin yalnızca 55’i kalabalıktı. Ortalama 15,01 oyuncu ve 74 FPS görüldü. Kapalı bölümde 258 karenin tamamı kalabalıktı ve 190 oyuncu çizildi. Bu özetten kazanç hesaplanamaz. İkinci denemede yalnız 10 karelik kısmi açık kayıt var.

Yakın yük karşılaştırması için kapalı ölçümün hemen ardından gelen 19 tam canlı pencere seçildi. İkisinde de 190 oyuncu ve 2.261 ekipman kaydı var. Bu, aynı oturumda yaklaşık karşılaştırmadır. İki tarafta da yeni palet kodu çalışır.

| Ölçüm | Kapalı (10,03 sn) | Açık (9,84 sn) |
|---|---:|---:|
| FPS | 25,74 | 26,41 |
| CPU (ms) | 38,512 | 37,495 |
| Model (ms) | 16,264 | 15,479 |
| İsim (ms) | 3,249 | 1,681 |
| Kemik (ms) | 1,430 | 1,652 |
| GPU (ms) | 10,290 | 10,694 |
| Draw call | 6.920 | 4.256 |

Draw call %38,5 azaldı, FPS yaklaşık %2,6 yükseldi. CPU yalnız 1,02 ms kısaldı. Instancing birden fazla çizim grubunu etkiliyor.

## Palet sayaçları ve sonraki ölçüm

Güncel 2.091 karede kare başına 6.626 matris yeniden kullanımı, 1.204 sabit yazımı, 199 tamamen atlanan yazım ve 20.201 atlanan float4 satırı kaydedildi. Poz dokusu ortalama 3 kez yüklendi, hiç atlanmadı. Sayaçlar kodun çalıştığını gösteriyor. Satır sayısı önceki sürüme karşı ölçülen net tasarruf değildir. Kemik süresi 22.51’e göre 0,453 ms arttı.

Önce sabit kamerada aynı ekipman ve oyuncularla, instancing açık kalırken yalnız palet önbelleğini açıp kapatan bir test yapılmalı. Kalabalık yüklenmeden başlayan ölçümler dışlanmalı. En büyük CPU hedefi model çizimi (15,17 ms içinde 7,37 ms çizim çağrıları), ardından arayüz (6,92 ms). 30 FPS için mevcut 37,37 ms kare süresinin yaklaşık 4,04 ms kısalması gerekir.

## Kaynak ve yöntem

BinOut/Client_Bin/Log altında sro_client_20261218_220947.log (945–1098), sro_client_20261218_225116.log (955–1581), sro_client_20261218_230105.log (1036–1487, 23.02.17–23.03.34). A/B özetleri 1025 ve 1028, yakın açık örnek 1036–1090. Satır aralıklarında yalnız tam live pencereleri, tabloda belirtilen sabit players değeri, characters ≥ 300, tüm kareler kalabalık, D3D9 1920×1080, VSync kapalı, instancing ve occlusion açık, su 1024 seçildi. Ultra bilgisi kullanıcı beyanıdır. FPS toplam kare / toplam saniye, süreler ilgili örnek sayısıyla ağırlıklı ortalamadır. players kaynağı Core/PerformancePanel.inl içindeki CICUser::s_nRenderCount değeridir.

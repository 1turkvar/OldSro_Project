# South-Karakoram · D3D9On12 Ultra

17 Aralık 2026 · 1920 × 1080 · VSync kapalı · 1024 su hedefi · 0 yansıma çizimi

**Bu sahnede D3D9On12 önerilir.** İki kayıtta instancing açıkken fark +12,20 FPS (%47,6). Kamera konumu ve oyuncu sayıları değiştiği için bu farkın tamamını grafik yoluna bağlayamayız. Her iki oturumda da ana iş parçacığı sınırlayıcı görünüyor.

| Ölçü | D3D9 açık | D3D9On12 açık | D3D9On12 kapalı |
|---|---:|---:|---:|
| Instancing ölçüm süresi | 9,744 sn | 10,010 sn | 10,009 sn |
| Kare / GPU örneği | 250 / 250 | 379 / 379 | 381 / 379 |
| FPS | 25,66 | 37,86 | 38,07 |
| Kare süresi (ms) | 38,98 | 26,41 | 26,27 |
| En uzun kare (ms) | 43,86 | 33,57 | 33,79 |
| CPU (ms) | 38,64 | 25,30 | 25,16 |
| GPU (ms) | 17,25 | 6,74 | 6,77 |
| Present (ms) | 0,32 | 1,10 | 1,10 |
| Draw call / kare | 7.362 | 7.945 | 8.044 |
| 3B draw call / kare | 5.988 | 6.504 | 6.603 |
| Oyuncu çizimi / kare | 194 | 218 | 218 |
| Karakter sayacı | 308,48 | 304 | 304 |
| Tasarruf sayacı / kare | 200 | 100 | 0 |

## Karar

- D3D9On12 ile ana iş parçacığında yaklaşık 13,34 ms azalma, Present'te 0,78 ms artış var. GPU ve CPU paralel çalışır. GPU zaman damgaları kullanım yüzdesini vermez.
- D3D9On12 içinde instancing yaklaşık 100 çağrı azaltıyor. Açıkken 0,21 FPS daha düşük sonuç tek tekrarda anlamlı bir kayıp göstermiyor. Sırf bu ölçümle instancing kapatılmamalı.
- 60 FPS için ortalama kareden 9,74 ms kazanmak gerekiyor. Önce animasyon, ekipman, isim çizimi ve sürücüye çizim gönderme sürelerini ayrı ölçmek uygun. Bu kayıtta hangi işlevin baskın olduğu bilinmiyor.
- Aynı karakter dağılımı, kamera ve ışıkta her iki renderer için üçer tam tekrar önerilir. Ctrl+Shift+F11 seçili renderer içinde instancing'i karşılaştırır.

## Kaynak ve yöntem

BinOut/Client_Bin/Log/sro_client_20261217_113622.log içinde 11:36:24.447 satırı D3D9On12 etkinliğini doğruluyor. 11:37:28.133 tarihli iki PERF summary kullanıldı. Sonraki eksik tekrar, live ve ısınma pencereleri dışarıda bırakıldı. Grafik profili SROptionSet.dat içinde seçili yapılandırma 0, anahtar 501, değer 5. [D3D9 kaydı](04-D3D9-Ultra-Kalabalik.md) için 113410 oturumundaki 19 açık pencere kullanıldı. Önceki kapalı aşama eksik olduğu için tabloya alınmadı. [Ölçüm kodu](../../SilkroadOnline/Client/client/Core/PerformancePanel.inl).

# D3D9 Ultra • South-Karakoram kalabalık testi

17 Aralık 2026 · 11:35 · 1920 × 1080 · VSync kapalı

**Başlıca sınır ana iş parçacığının kare süresi.** Instancing açıkken 38,98 ms kare süresinin 38,64 ms’si CPU ölçümünde geçiyor. GPU ölçümü 17,25 ms, Present 0,32 ms. CPU ve GPU paralel ilerlediği için süreler toplanmaz. CPU sayacı sürücü çağrılarında geçirilen süreyi de kapsar. Bu kayıt GPU kullanım yüzdesi veya tek tek fonksiyonların maliyetini vermiyor.

## Ölçüm

Yerel kaynak BinOut/Client_Bin/Log/sro_client_20261217_113410.log içindeki PERF kayıtları. D3D9 ve water_size=1024 logda doğrulandı. SROptionSet.dat seçili profil 0 için 501 anahtarı 5 (Ultra). Ekrandaki bölge South-Karakoram. Oyuncu sayısı ana sahnedeki çizim çağrılarının ortalaması, sunucudaki benzersiz oyuncu sayısı değildir.

| Ölçü | Instancing açık | Kapalı |
|---|---:|---:|
| Kullanılan süre | 9,744 sn | 4,436 sn |
| Kare / GPU örneği | 250 / 250 | 108 / 107 |
| FPS | 25,66 | 24,35 |
| Kare ortalaması | 38,98 ms | 41,07 ms |
| En uzun kare | 43,86 ms | 68,70 ms |
| Ana iş parçacığı | 38,64 ms | 40,68 ms |
| GPU | 17,25 ms | 18,91 ms |
| Present | 0,32 ms | 0,33 ms |
| Çizim çağrısı/kare | 7.362 | 7.563 |
| 3B çizim/kare | 5.988 | 6.189 |
| Oyuncu/kare | 194 | 194 |
| Karakter/kare | 308,48 | 307,02 |
| Instancing sayacında tasarruf/kare | 200 | 0 |

FPS toplam kare/süre, süreler ilgili örnek sayısı, çizimler kare sayısı ile ağırlıklandırıldı. Sadece on/off satırları kullanıldı. Son 8 karelik partial off dahil. Isınma, geçiş ve live hariç. 28 ölçüm satırının tümü CPU olarak sınıflandırıldı. Yansıma sayacı her iki aşamada sıfır. Bu sahnede 1024 su hedefinin çizim maliyeti ölçülmedi.

## Yorum ve öncelik

Ctrl+Shift+F11 aynı grafik profilinde GPU instancing durumunu değiştirir. High karşılaştırması yapılmadı. Kapalı aşama 11:35:26.020'de erken sona erdi, summary yok. Neden logda belirtilmiyor. Açık aşamaya göre kapalı aşamada daha uzun tekil kareler var. Gözlenen +1,31 FPS (yaklaşık %5,4) kesin kazanç sayılmamalı. İlk sekizer tam pencere de benzer yönde, 25,75 ve 24,22 FPS.

1. Instancing açık kalsın. Çizim tasarrufu toplamın yaklaşık %2,6’sı. 30 FPS için ortalama kareden yaklaşık 5,64 ms kazanmak gerekiyor.
2. Önce ana iş parçacığında animasyon ve kemik güncellemesi, ekipman ve materyal çizimi, isim etiketleri ve arayüz için ayrı sayaçlar eklenmeli. Yaklaşık 1.374 çağrı 3B sayaç dışında kalıyor. Bunların tamamını isimlere bağlamak için veri yok.
3. Aynı kamera ve yükte Ctrl+Shift+F11'e bir kez basıp sonuç görünene kadar en az 22 saniye pencereyi etkin tutarak üç tekrar alınmalı. High maliyetini ayırmak için aynı koşullarda High ile de tekrarlanmalı.

Ölçüm kodu [panel](../../SilkroadOnline/Client/client/Core/PerformancePanel.inl), [aşamalar](../../SilkroadOnline/Client/client/Renderer/PerformancePanel.h), [log](../../SilkroadOnline/Client/client/Renderer/PerformanceLog.h). [Ultra uygulama raporu](03-D3D9-Ultra.md).

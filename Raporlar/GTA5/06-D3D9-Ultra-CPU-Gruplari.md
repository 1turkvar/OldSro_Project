# South-Karakoram · CPU süreleri · 17 Aralık 2026

**Öncelik model çizimi.** Instancing açıkken ana iş parçacığındaki 39,05 ms sürenin 16,65 ms’si (%42,6) ortak model yolunda, 4,89 ms’si (%12,5) isim ve bağlı etiketlerde geçiyor. Animasyonun ölçülen kısmı 2,18 ms (%5,6).

## Kayıt seçimi

BinOut/Client_Bin/Log/sro_client_20261217_115200.log içinde 11:52:06.407 satırında requested=D3D9 active=D3D9. Çözünürlük 1920 × 1080, VSync kapalı, su hedefi 1024, kayıtlı profil 5 (Ultra). Her iki aşamada 194 oyuncu çizimi ve 305 karakter. 11:53:50.787 zamanlı iki summary satırı tam testi içeriyor. Ekrandaki 23,1 FPS ve 42,73 ms CPU, 11:54:19.154 zamanlı 12 karelik pencereyle eşleşiyor. İkinci test kapanışta yarım kaldığı için ortalamalara katılmadı.

| Ölçüm | Instancing açık | Kapalı |
|---|---:|---:|
| Süre (sn) | 10,005 | 10,008 |
| Kare / CPU grup örneği | 254 / 254 | 251 / 251 |
| FPS | 25,39 | 25,08 |
| Kare (ms) | 39,390 | 39,873 |
| CPU (ms) | 39,047 | 39,535 |
| GPU (ms) | 17,724 | 18,808 |
| Present (ms) | 0,326 | 0,322 |
| Draw call / kare | 7.501 | 7.606 |
| 3B draw call / kare | 6.050 | 6.155 |

| CPU grubu (ms/kare) | Açık | Kapalı |
|---|---:|---:|
| Model | 16,651 | 16,924 |
| İsim | 4,886 | 4,818 |
| Efekt | 4,124 | 4,133 |
| Arayüz | 3,816 | 3,810 |
| Animasyon | 2,182 | 2,195 |
| Dünya | 2,113 | 2,189 |
| Karakter | 1,996 | 1,942 |
| Gölge | 1,607 | 1,841 |
| Görünürlük | 1,194 | 1,191 |
| Güncelleme | 0,444 | 0,457 |
| Diğer | 0,033 | 0,034 |
| Su | 0,002 | 0,002 |

## Adım 2 için karar

- Önce [ortak model yolunda](../../SilkroadOnline/Client/client/Objects/CObjRendererVS.cpp) gruplama, kemik yükleme, materyal değişimi ve draw gönderimini ayrı ölç. Model sayacı statik ve iskeletli modelleri kapsıyor. Ekipmanların tek başına payı bilinmiyor. Sürücü çağrılarında geçen süre de dahil.
- [İsim çizimi](../../SilkroadOnline/Client/client/Entity/CICharactor.cpp) unvan, durum ve sohbeti de kapsıyor. [D3D9On12 için eklenen çizim sırası](../../SilkroadOnline/Client/Landscape/MapEngine/SWorld.cpp) bu D3D9 oturumunda devreye girmedi. Görsel doğrulama açık.
- 30 FPS için kareden 6,06 ms kazanmak gerekiyor. Ölçülen animasyon süresinin tamamı ortadan kalksa bile tek başına yetmez. Instancing farkı +0,31 FPS, tek tekrarda küçük. GPU ve CPU süreleri toplanmaz.

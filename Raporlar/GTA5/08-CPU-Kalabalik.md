# Kalabalık sahnelerde CPU maliyeti

17 Aralık 2026 • D3D9 ve D3D9On12

## Önceki sürümün canlı ölçümü

BinOut/Client_Bin/Log/sro_client_20261217_222051.log içindeki D3D9, 1920×1080, test=occlusion, run=3 özeti. Instancing her iki fazda açık. İlk denemede oyuncu sayısı değiştiği için run=1 karşılaştırmaya alınmadı.

| Kare ortalaması | Örtülme açık | Kapalı |
|---|---:|---:|
| Oyuncu | 196 | 196 |
| Karakter | 403,00 | 402,28 |
| FPS | 20,63 | 23,16 |
| Çizim çağrısı | 7.254,32 | 7.405,98 |
| CPU model (ms) | 21,624 | 19,321 |
| Ekipman (ms) | 15,150 | 13,348 |
| Materyal (ms) | 2,581 | 2,211 |
| Model çizim çağrıları (ms) | 11,526 | 10,309 |
| İsimler (ms) | 4,844 | 4,324 |
| Karakter sorgusu | 7,29 | 0 |
| Elenen oyuncu ve mob | 0 | 0 |
| Elenen harita nesnesi | 2,74 | 0 |

Ekipman, açık fazdaki model süresinin yaklaşık %70'ini kapsıyor. Materyal ve çizim süreleri ekipmanla örtüşüyor. Toplanmamalı. Açık fazda 151,66 daha az çağrıya rağmen FPS %10,898 düşük. Fazlar ardışık ve aynı dönemde başka derleme işlemleri çalışıyordu. Tek koşudan nedensellik çıkarılamaz.

## Uygulanan adımlar

1. SkinRun.inl aynı kaynak, materyal seti ve LOD için özel parça kapsamını, indeks aralıklarını, kemik listelerini ve varsa doku değişikliklerini karşılaştırır. Ayrışan parçalar birleştirilmez. Önceki karakter kuyruğu ve shader uygunluk kontrolleri sürer.
2. Sabit yazmaçlara tek seferde sığmayan gruplar destek varsa kemik dokusunu kullanır. Tam grup ve eşleşen kemik sırası için paket yeniden kullanılır. CObjRendererVS.cpp kısmen çizilmiş geometride tamamlanmış materyal slotlarını atlar.
3. FieldVisibility.h görünür sonuçtan sonra aralığı 2×, tekrarda 4× yapar. Sabit karakterde 16 → 32 → 64, haritada 12 → 24 → 48 kare. Gizli sonuçların geçerliliği uzamaz. Değişen kutu, kimlik veya kamera eski kararı kullanmaz. Sonradan gizlenen sabit nesne daha geç elenebilir.
4. CGFontTexture.cpp, GlyphRun.inl ve Instance.hlsl uygun etiketin arka planını ve harflerini aynı pakette gönderir. Farklı isimlerin çizim sırası korunur. Atlas veya kapasite sınırında ek çağrı olabilir. Altı çizili metin eski yolu kullanır.

## Kontrol

RX 6650 XT üzerinde iki grafik yolunda tools/tests/instancing.cpp ile Reset, 16 poz ve 2 materyal, isim arka planı ve harf piksel karşılaştırması geçti. tools/tests/field_visibility.inl kısa ömürlü test havuzunda 6 ve 12 kare aralıklarını ve hareketten sonra erken sorguyu doğruladı. Gerçek ekipman eşleşme oranı ve yeni FPS henüz ölçülmedi.

Aynı harita, çözünürlük, oyuncu sayısı ve kamera ile derleme çalışmazken üçer tekrar yap. Ctrl+Shift+F9 ile örtülme, Ctrl+Shift+F11 ile instancing etkisini ayrı kaydet. Her kayıtta kamera ve pencere odağını 22 saniye koru. Eski ve yeni istemcide aynı koşullarda medyan FPS, CPU model, ekipman, materyal, draw, actor_queries ve cpu_names_ms değerlerini karşılaştır. Ekipman değişimi, gizli parçalar, seçili hedef, isim gölgesi ve Türkçe karakterleri gözle denetle.

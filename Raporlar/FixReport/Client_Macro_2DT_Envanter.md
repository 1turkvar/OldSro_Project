# Macro 2DT düzeni ve envanterden iksir kullanımı

## TRSRO yükleme zinciri

| Kaynak | Doğrulanan davranış |
|---|---|
| `by_chunk/chunk_0176.c:8767` | Ana menü `0x5A` ve ayar penceresi `0xF0` aranıyor. İlgili pencere bulunmazsa `macro_start.2dt` veya `macro_1.2dt` yükleniyor. |
| `by_chunk/chunk_0014.c:326` | `FUN_0050bb50` dosya yolunu ve üst pencereyi `FUN_00558b20` işlevine aktarıyor. Dönen kontrol listesi üzerinden kayıtları işleyip ilk pencereyi döndürüyor. |
| `by_chunk/chunk_0021.c:7019` | `FUN_00558b20`, yukarıdaki çağrının yönlendiği dosya işleme işlevi. |
| `by_chunk/chunk_0191.c:8672` | Ayar penceresi `0x5F` alt alanını buluyor. `macro_2.2dt` ve `macro_3.2dt` pencerelerini bu alanın konumuna taşıyor ve başlangıçta gizliyor. |
| `by_chunk/chunk_0191.c:7430` | `CNIFMacroAutoPotionWnd` karakter ve pet satırlarındaki eşik değerlerini okuyup ilgili alt kontrolleri güncelliyor. |
| `by_chunk/chunk_0191.c:7481` | `CNIFMacroAutoPotionSlot` eşya bırakma yolunda kaynak türünü `0x46` ile karşılaştırıyor. Ardından eşya bilgisi üzerinden koşullu doğrulama yapıyor. |
| `by_chunk/chunk_0146.c:3735` | Minimap altındaki Macro girişinin `icon\etc\mecro_0.ddj` dokusu ayrı yükleniyor. |

TRSRO adresleri bu döküme aittir. OldSro eşya kabulünü kendi envanter ve eşya türleri üzerinden doğrular.

## OldSro düzeni ve olay eşlemesi

`CNIFMacroWnd.cpp` önce `Media.pk2` içindeki düzen dosyasını açar, kayıt sayısıyla dosya uzunluğunu karşılaştırır ve ilgili kayıtları üst kontrol, bir üst grup ve kontrol kimliğiyle arar. `macro_1.2dt` 87 adet 0x3D0 baytlık kayıt içerir. İlk dört bayt kayıt sayısıdır. Yedek dosya `macro_1_time.2dt` aynı bağlama için kontrol edildi.

| Bölüm | Dosyadaki kayıtlar |
|---|---|
| Karakter ve Pet sekmeleri | 95 altında 14 ve 15 |
| Karakter HP ve MP | 71 altında 103 ve 104 |
| Karakter tedavi | 105 altında 61 |
| Pet HP ve açlık | 72 altında 103 ve 104 |
| Pet tedavi, diriltme ve çağırma | 105 altında 80, 81 ve 82 |
| Eşya çerçevesi, simge, onay kutusu ve eşik | Satır içinde sırasıyla 16, 17, 22 ve 23 |
| Kaydet ve İptal | 240 altında 3 ve 4 |

Pet sayfası editör koordinatlarında ayar penceresinin dışındadır. Yerleşim, 72 numaralı sayfanın başlangıcından 71 numaralı sayfanın başlangıcına taşınır. Eşya simgesi kayıtları, istemcinin mevcut bırakma çağrısına yanıt veren kontrole bağlandı. Kaydırıcı, dosyadaki boyutu kullanır ve OldSro için sade bir çizgi ile fareyle sürüklenen tutamaç çizer.

## Eşya seçimi ve kayıt

- Bırakılan nesne mevcut karakterin çanta kontrolüne ve gerçek çanta yuvasına ait olmalı. HP, MP, tedavi ve pet yuvaları kendi eşya türlerini kabul eder.
- Ayarlar referans eşya kimliğiyle kaydedilir. Eşya taşınırsa veya aynı türde başka bir yığın açılırsa çanta yeniden taranır. Kullanımdan önce eşya türü tekrar kontrol edilir.
- Karakter eşikleri ve pet tercihleri `Setting\MacroPet.ini` içinde karakter adına göre saklanır. Yeni karakter iksir düzeni kaydedildiğinde Macro, envanter kullanımına geçer. Eski pet kayıtlarının eşikleri okunabilir ve eşya yuvaları boş açılır.
- Karakter iksirleri mevcut HP, MP ve durum tetikleyicilerini kullanır. Envanter ataması devredeyken dolu HP veya MP için iksir isteği gönderilmez. Pet diriltme ve çağırma, eşleşen birden fazla savaş peti varsa seçim yapmaz.

Canlı oyunda çantadan uygun ve uygunsuz eşya bırakma, eşya taşındıktan sonra kullanım, Kaydet/İptal ve yeniden giriş doğrulanmalıdır.

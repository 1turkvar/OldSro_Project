# Otomatik İksir görünüm farkları

## Ekran görüntüleri ve kaynak karşılığı

| Gözlenen fark | Doğrulanan neden |
|---|---|
| Referansta tek üst sekme, OldSro'da üç üst sekme | OldSro her ayar açılışında üç sekmeyi görünür yapıyor. TRSRO'nun `chunk_0191.c:8965` çevresinde 5, 6 ve 7 numaralı kontroller ayrı aranıyor. Ekran görüntüsündeki iki sekmenin hangi koşulla gizlendiği bu incelemede doğrulanmadı. |
| Referansta açıklama ve TRSRO metin düzeni, OldSro'da ortalanmış Türkçe yönerge | TRSRO `chunk_0191.c:7275` çevresinde kontrol 11 üzerinden Karakter ve Pet açıklamaları için farklı metin anahtarları kullanıyor. OldSro `RefreshPotionPage()` içinde envanterden sürükleme davranışına uygun Türkçe metin atıyor. |
| Referansta eşik kutusu ve dokulu ray, OldSro'da sağa kaymış yüzde ve geniş satır yüzeyi | Çıkarılmış `macro_1.2dt` içinde Karakter HP/MP satırlarında 23 numara tür 19 seçim çubuğu, 47 numara `pt_figure.ddj` zeminidir. Pet açlık satırında yüzde zemini 46 numaradır. Önceki OldSro kodu bu konumları okuyup kendi `CNIFSliderCtrl` ve düz yüzde etiketini oluşturuyordu. Karakter satırlarının geniş arka planı ayrıca `opt_key2_long.ddj` ile çiziliyordu. |
| Referansta sağda dikey kaydırma çubuğu | Çıkarılmış `macro_1.2dt` içindeki 95/21 kaydı tür 13 kaydırma kontrolüdür. OldSro bu kontrolü bağlamıyor ve desteklediği satırları aynı sayfaya sığdırıyor. |
| Referansta boş yuvalar ve sıfır değerleri, OldSro'da seçili eşya ve 51/50 | OldSro ekranında yüklenen ayar ve eşya seçimi görülüyor. TRSRO'da `FUN_00ed0b40` eşik değerlerini ilgili kontrollerden okuyor, `FUN_00ed0db0` bırakılan eşyanın kaynak türünü ve eşya koşullarını denetliyor. Referans görüntüdeki sıfırların hangi başlangıç verisinden geldiği doğrulanmadı. |

TRSRO'nun `macro_1.2dt` yükleme çağrısı `chunk_0176.c:8775` satırında bulunur. Yerleşim kayıtları ile çalışma anındaki kontrol davranışı farklı kaynaklardadır. Çıkarılmış .2dt dosyasının her ekran görüntüsündeki TRSRO sürümüyle birebir aynı olduğu varsayılmadı.

## OldSro değişikliği

Karakter satırlarındaki geniş arka plan şeritleri kaldırıldı. Karakter ve Pet eşikleri ayrı, sağa hizalı yüzde kutularında gösteriliyor. HP, MP ve açlık kaydırıcıları kendi renkleriyle doluyor. Kaydırıcının alanı mevcut .2dt kaydından geliyor. Mevcut eşya bırakma, kaydetme ve Karakter/Pet geçişi aynı kontrol kimliklerini kullanıyor.

## Beş ekranın yeniden incelenmesi

| Ekran | Kaynak ve sonuç |
|---|---|
| İksir ve Pet | TRSRO `chunk_0191.c:7275` civarında Karakter/Pet açıklamalarını ayrı metin anahtarlarıyla seçiyor. Çıkarılmış `macro_1.2dt` dört eşik için 23 numaralı tür 19 kaydı kullanıyor. OldSro'nun önceki çiziminde 336 × 24 rayın dokusundaki oklarla bağımsız tıklanabilir oklar üst üste çıkıyordu. Rayın orta bölümü artık ayrı çiziliyor. |
| Saldırı ve Buff | TRSRO `CNIFMacroAutoSkillWnd` gövdesi `chunk_0191.c:3555` konumunda 17 ve 18 numaralı kontrolleri farklı dallarda işliyor. Çıkarılmış `macro_2.2dt` bu iki önizleme alanını ayrı kaydediyor. OldSro daha önce ekipman penceresindeki simgeyi kopyalıyordu. `CIFEquipment.cpp:625` iki elli silahın resmini boş kalkan yuvasında da gösterebiliyor. Macro önizlemesi artık gerçek eşya kaydını doğruluyor ve kalkan alanına sadece kalkan simgesi koyuyor. |
| Otomatik Av | TRSRO `chunk_0191.c:1307` çevresinde dönüş, toplama, dirilme, Berserk ve tamir metinlerini ayrı anahtarlardan okuyor. OldSro'nun bağladığı sağ sütun seçenekleri iksir bitince dönüş ve otomatik toplama. `macro_3.2dt` içinde bunlar 59 ve 60 satırlarının 40/44 kayıtları. Karşılığı bulunmayan üç satır zemini kaldırıldı. |

Son sürüm klasik iksir rayının orta kesitini kullanır. Önceki renkli dolgu artık kullanılmaz. Saldırı ve Buff öğrenilmiş beceri listelerini filtreler. OldSro iki sekmede aynı kullanım sırasını gösterir. TRSRO'daki sıraların tüm saklama ve çalıştırma ayrımları bu incelemede doğrulanmadı.

### Yerel kaynaklar

- `C:/Users/semih/Desktop/GitHub/decompile_sro_client/trsro_sro_client/by_chunk/chunk_0176.c`
- `C:/Users/semih/Desktop/GitHub/decompile_sro_client/trsro_sro_client/by_chunk/chunk_0191.c`
- [OldSro Macro penceresi](../SilkroadOnline/Client/client/Windows/CNIFMacroWnd.cpp)
- [Yerleşim ve eşya akışı raporu](Client_Macro_2DT_Envanter.md)

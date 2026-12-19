# Ekipmanların GPU Instancing grubuna katılımı

18 Aralık 2026 • D3D9 ve D3D9On12

## Ölçüm

Ctrl+F11 panelindeki EKİPMAN bölümünde kare ortalaması, tam ve kısmi başarı, devre dışı, gönderilmemiş parça, ret toplamı ve en sık üç ret nedeni gösterilir. Ctrl+Shift+F11 ile 1 saniye ısınma ve 10 saniye ölçümden oluşan iki faz çalışır. Kamerayı ve pencere odağını 22 saniye koru. Sonuç ekranında (A) işaretli ekipman değerleri açık fazın ortalamasıdır. Ctrl+Shift+F9 örtülme testi kendi ekranını kullanır.

BinOut/Client_Bin/Log/sro_client_*.log içinde aynı run numarasıyla kind=summary test=instancing ve mode=on/off satırlarını karşılaştır. gear_full satırın son alanıdır. gear_incomplete_frames sıfırdan büyükse ölçümde kapasite aşılmıştır. Geçiş pencerelerini ve eksik ölçümleri karar için kullanma.

## Sayım kuralı

CICUser::Render, oyuncunun nResource ve nResource2 anahtarlarını kaydeder. Her karede aynı model ve bağlantı anahtarı tek kez sayılır. Bir eşya iki ayrı parça üretebilir. Gövde ve mob geometrisi kendi başına ekipman sayılmaz. Birden çok geçiş veya materyal aralığı varsa en ileri aşamadaki sonuç kalır. Tam başarı kısmi başarıya, kısmi başarı hatalara üstün gelir. Aynı aşamadaki birden fazla engelden yalnızca sınıflandırmada öncelikli olan görünür.

- gear_total kayıtlı benzersiz parça sayısının kare ortalamasıdır. Birim draw call değildir.
- Denenen parça = gear_total − gear_unsubmitted − gear_off.
- Ret = denenen − gear_full − gear_partial.
- Katılım oranı = (gear_full + gear_partial) / denenen. Payda sıfırsa oran hesaplanmaz. Yuvarlama küçük farklar üretebilir.
- gear_incomplete_frames hariç bütün gear_ değerleri kare ortalamasıdır. Üst sınır kare başına 16.384 kayıt. Aynı oyuncunun bütün parçaları, karakterin tamamını etkileyen bir ret nedeni alabilir.

## Log alanları

| Alan | Yorum |
|---|---|
| gear_unsubmitted | Kayıtlı anahtar toplama noktasına ulaşmadı. Görünürlük ve erken dönüşler buna yol açabilir. |
| gear_off | Instancing etkin değil veya A/B testinde durduruldu. |
| gear_crowd | Kalabalık modu devre dışı. |
| gear_context | Shader, yazılım skinning, yakalama, varlık türü veya kuyruk bağlamı uyumsuz. |
| gear_light | Karakterde noktasal ışık etkin. |
| gear_ride | Binek veya binici bağlantısı var. |
| gear_deco | Karakterin dekor listesi dolu. |
| gear_stall | Tezgâh modeli veya ekipman bekleme süresi var. |
| gear_busy | Önceki çizim kuyruğu henüz boş değil. |
| gear_model | İskelet, dönüşüm, boş model, davranış veya hareket koşulu sağlanmadı. |
| gear_flags | Yardımcı model değeri veya özel çizim bayrakları etkin. |
| gear_color | Modelin paketli rengi beklenen varsayılan değerden farklı. |
| gear_trail | İz efekti kaynağı var. |
| gear_callback | Bu geometri anahtarına bağlı parçacık paleti var. Bağımsız parçacık geri çağrıları model sonunda çalışır. |
| gear_modifier | Parçanın kendi parlaması veya anahtarıyla eşleşen aktif/animasyon değiştiricisi var. |
| gear_queue | Kuyruğa alındı, izlenen gruplama yolundan sonraki sonuç gelmedi. |
| gear_solo | Karakter kuyruğu tek modelle çizime gönderildi. |
| gear_state | Kuyruk boyutu, ışık, shader veya opak çizim durumu grup geçişine uygun değil. |
| gear_transform | İskelet, dünya matrisi veya örnek dönüşüm hazırlığı başarısız. |
| gear_missing | Model gruplamaya girdi ancak bağlantı anahtarı geometri haritasında bulunmadı. |
| gear_limit | Model başına 32 geometri veya grup başına 256 parça sınırı. |
| gear_geometry | Görünürlük, sahip, kaynak veya özel geometri verisi uygun değil. |
| gear_pass | İskeletli tek mesh geçişi koşulu sağlanmadı veya çift taraflı kaynak. |
| gear_layout | Vertex buffer, 40 baytlık adım, materyal seti veya indeks varyantı uygun değil. |
| gear_unique | Bu gönderim grubunda kullanılabilir ortak kaynak eşi bulunmadı. |
| gear_mismatch | Aynı kaynak bulundu ancak materyal seti, LOD, doku veya aralık düzeni uyuşmadı. |
| gear_palette | Kemik paleti eksik veya palet eksikliğinden geçerli eş kalmadı. |
| gear_material | Grup oluştu ancak tampon, materyal, doku veya aralık kontrollerinden sonra başarılı çizim çıkmadı. |
| gear_bones | Kemik kapasitesi, doku shader desteği, soket veya poz paketleme engeli. |
| gear_draw | GPU toplu çizim çağrısı başarısız döndü. |
| gear_partial | En az bir aralık toplu çizildi. Kalan aralıklar normal çizim yolunda. |
| gear_full | Parçanın tüm dolu aralıkları toplu çizildi. |

## Modifier retlerini okuma

Ctrl+F11 panelinde MOD / kare altında etkin küme ve animasyon kümesi sayıları, en sık üç sınıf ve en sık ret nedeni görünür. A/B sonuç ekranı A fazını gösterir. Ayrıntılar aynı ölçümün [PERF] satırından sonra [PERF_MOD] etiketiyle yazılır. Satırları kind, mode, test, run, renderer ve frames ile eşleştir. A/B özetlerinde iki faz da yazılır. Diğer pencerelerde ret yoksa ayrıntı satırı atlanır.

Her karede model ve ekipman anahtarı başına ilk engelleyen küme kaydedilir. Aynı anahtar daha ileri bir aşamaya ulaşırsa modifier toplamından düşer. Bu nedenle sayılar ilk engelleyen kontrolü gösterir. Sonraki efektlerin tamamını taramaz. incomplete sıfırdan büyükse eksik kareler vardır.

| Alan | Okuma |
|---|---|
| cls_* | Tek tip içeren küme ilgili sınıfa, farklı tipler içeren küme mixed alanına girer. Tanımlanamayan tip unknown olarak görünür. |
| has_* | Karma kümeler dahil, o tipi içeren anahtar sayısı. Aynı anahtarda iki tip varsa ikisine de eklenir. Bu sütunlar toplanmaz. |
| src_active, src_animation, src_unknown | Engelleyen kontrolün kaynağı. |
| why_invalid, why_multiple, why_foreign | Geçersiz küme veya öğe, çoklu modifier, standart EquipPow dışı tip. |
| why_no_data, why_binding, why_context, why_descriptor | Eksik parlama verisi, uyuşmayan veri bağlantısı, eksik çalışma bağlamı, uyumsuz sınıf veya geçiş türü. |
| why_shader, why_op0, why_op1, why_texture | Eksik shader, desteklenmeyen birinci veya ikinci renk işlemi, eksik doku. |

cls_*, src_* ve why_* gruplarının her biri kendi içinde toplandığında yuvarlama farkı dışında gear_modifier değerini verir. Sınıf ve neden ayrı dağılımlardır. En sık nedenin en sık sınıfa ait olduğu bu iki sayıdan çıkarılamaz. [Efekt sınıflarının eşlemesi](../../SilkroadOnline/Client/client/Effects/CFxModManager.cpp) FreeRuntimeModifier ve CreateRuntimeModifier içinde bulunur.

## Karar

gear_solo baskınsa önce kuyruk boşaltma sıklığına, gear_unique baskınsa aynı kaynağı kullanan parçaların aynı grupta buluşmasına bak. gear_mismatch yüksekse LOD ve materyal uyumunu incele. gear_modifier ağırlıktaysa efektli parçaların materyallerini incele. gear_trail karakterin tümünü koruyan bir koşuldur. gear_missing yüksekse önce bağlantı anahtarlarını doğrula. Sayaçları model_equipment_ms, cpu_model_ms, model_draw_ms ve draw3d ile birlikte değerlendir. Instancing testi parçacık ve yazı çizimini de değiştirir.

## Kaynak ve doğrulama

- [Kayıt ve tekilleştirme](../../SilkroadOnline/Client/client/Renderer/ModelEquipment.h), [karakter kuyruğu](../../SilkroadOnline/Client/client/Entity/CICharactor.cpp), [gruplama](../../SilkroadOnline/Client/client/Objects/SkinRun.inl).
- [Panel](../../SilkroadOnline/Client/client/Core/PerformancePanel.inl), [log](../../SilkroadOnline/Client/client/Renderer/PerformanceLog.h), [test](../../tools/tests/instancing.cpp).

18 Aralık 07.48 oturumundaki eski sürümde 1.228 reddin 890 tanesi gear_modifier, 330 tanesi gear_callback ve 8 tanesi gear_context idi. Yeni sürümde ilk iki kategori yalnız ilgili parçada değerlendirilir. Daha önce bu kontrolleri geçemeyen parçalar şimdi gear_unique veya gear_mismatch gibi sonraki aşamalara ulaşabilir. Karşılaştırmada gear_full, gear_partial ve model_equipment_ms değerlerini birlikte kullan. Başarılı gruplama için aynı kuyrukta en az iki uyumlu parça gerekir.

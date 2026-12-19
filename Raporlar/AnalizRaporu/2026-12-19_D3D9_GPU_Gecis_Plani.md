# D3D9 ve D3D9On12 için GPU geçiş planı

19 Aralık 2026 · West-Karakoram · D3D9 · 1920×1080 · Instancing açık

## Karar

Önce isim çizimindeki artışı ve model hazırlığını ayır. İlk GPU deneyi, aynı ekipman grubundaki birden fazla çizimin aynı poz verisini tekrar kullanması olsun. Tam iskeleti GPU üzerinde hesaplamaya geçmeden önce ölçülebilir bir kazanç ve görsel eşdeğerlik aranacak.

## Canlı ölçüm

BinOut/Client_Bin/Log altında sro_client_20261219_091530.log satır 993–1601, 09:16:39–09:18:38 arasındaki 173 oyunculu 196 tam live penceresi. 4.173 kare, toplam 100,597 saniye, ortalama 309,1 karakter. Isınma, test, eksik pencereler ve diğer oyuncu sayıları dışarıda. FPS toplam kare / toplam süre, süreler ve sayaçlar örnek sayısıyla ağırlıklı. Önceki sro_client_20261219_084542.log satır 2610–3919, 179 oyuncu, 9.859 kare. Kamera, oyuncular ve ekipman dağılımı eşleşmiyor. Sürüm farkı tek başına ölçülmedi. Ultra profili logdan doğrulanmadı.

| Ölçüm | Aşama 5 | Aşama 6 |
|---|---:|---:|
| FPS | 44,00 | 41,48 |
| Kare ms | 22,73 | 24,11 |
| CPU ms | 21,752 | 22,576 |
| GPU ms | 5,435 | 6,819 |
| Present ms | 0,946 | 1,505 |
| Model ms | 9,235 | 9,562 |
| Ekipman payı ms | 5,477 | 5,909 |
| Kemik ms | 1,669 | 1,511 |
| Model draw ms | 2,091 | 2,300 |
| İsim ms | 0,250 | 1,229 |
| Arayüz ms | 3,352 | 3,201 |
| Draw / 3D | 4072 / 3219 | 4564 / 3727 |
| Ekipman tam / toplam | 458 / 2227 | 262 / 2248 |
| Kemik sabiti yükleme / kare | 1096 | 1219 |
| Poz dokusu yükleme / kare | 3,99 | 0 |

196 pencerenin tamamında CPU sınırı görüldü. GPU süresi donanım kullanım yüzdesini vermez. 60 FPS için 24,11 ms yerine 16,67 ms gerekir. Kemik ve animasyon toplamı 3,06 ms. İkisini tamamen sıfırlamak bile tek başına 7,44 ms farkı kapatamaz. Ekipman süresi modelin içinde. Modelin 9,562 ms süresi materyal 1,563, kemik 1,511, draw 2,300 ve kalan 4,187 ms olarak ayrılıyor. GPU ve CPU süreleri örtüşebilir.

Son instancing testi run=2 sırasında 1580. satırda pencere odağı kayboldu. ON tam penceresi 37,67 FPS. OFF ve özet yok. Ekrandaki değer bu ana uyuyor. Instancing kazancı hesaplanamaz.

## Uygulama sırası

1. **Ölçümü ayır.** Objects/CObjRendererVS.cpp ve Objects/SkinRun.inl içinde kalan model süresini aday arama, malzeme uyumu, dönüşüm, durum geri yükleme ve callback sürelerine böl. Entity/CICharactor.cpp GroupNames içinde metin hazırlama, atlas güncelleme ve çizim gönderimini ölç. 951 gear_unsubmitted kaydını görünmez, özel geçiş ve gerçekten sıraya ulaşmamış olarak ayır. Bunları çizim tasarrufu sayma. Renderer/PerformanceLog.h ve Core/PerformancePanel.inl üzerinden kare başına süre, adet ve etkin yolu kaydet. Önceki palet yazıcısıyla yeni yazıcıyı aynı sahnede ayrı bir anahtarla karşılaştır.

2. **Ekipman gruplarını büyüt.** Renderer/ModelEquipment.h ve Objects/SkinRun.inl üzerinden aynı mesh ve materyal setine sahip adayları kare içinde aynı opak geçişte birleştir. 195 PERF_MOD penceresinde kare başına 224,2 aynı set adayı, 133,5 tekil kayıt var. Eşleşen set tek başına yeterli değil. İndeks aralığı, LOD, shader, doku, alfa testi, kemik sırası ve derinlik durumunu doğrula. 160,4 efekt ve 90,7 indeks uyuşmazlığını ayrı izle. 198,3 karma modifier kaydında yalnız bağımsız temel geometriyi grupla. Geometri değiştiren DyVertex, callback ve sıralı saydam geçişleri güvenli yolda bırak. Önce opak grubu çiz, sonra bağımlı parlamaları özgün sırada işle. Kabul için model süresi ve 3D çizim sayısı birlikte düşmeli.

3. **GPU poz dokusunu yeniden kullan.** Renderer/InstanceStream.h ve Renderer/Instance.hlsl içinde PoseRow ve tex2Dlod mevcut. Sabit yol 216 satır, mevcut doku 256×16, poz sınırı 228 satır. Sıfır yükleme tek başına arıza kanıtı değil. Önce seçilen yol, yüklenen bayt, kilit süresi ve tekrar sayısını ekle. Aynı aktör, poz sürümü, kemik dizilimi ve geçiş için poz satırını bir kez yazıp uyumlu ekipmanlara satır kimliği ver. Sayfa dolunca önce bekleyen çizimleri gönder. GPU'nun kullandığı veriyi ezme. Cihaz kaybı, Reset, farklı poz, desteklenmeyen format veya kilit hatasında eski sabit yolunu koru. Küçük gruplarda sabitlerle karşılaştır. Bu adım palet aktarımını azaltır, hiyerarşiyi hâlâ CPU hesaplar.

4. **Uzak karakterlerde GPU animasyon deneyi.** Engine_3D/CAniMixer.cpp ve CRTBone.cpp üzerinden yalnız tek döngülü, fizik ve özel bağlantı ihtiyacı olmayan uzak modelleri seç. Klip ve iskelet başına önceden örneklenmiş skin matrislerini dokuda sakla. GPU iki zaman örneğini okuyup ağırlıkları uygulasın. Son matrisler arasındaki doğrusal geçiş quaternion interpolasyonundan sapabilir. Omuz, bilek ve silah uçlarının ekran hatasını CPU referansıyla ölç. Sapma varsa örnek sıklığını artır veya mevcut yola dön. Yakın karakter, katmanlı geçiş, saç/kumaş fiziği ve dinamik eklerde CPU yolunu koru. Olaylar, oyun mantığı, çarpışma ve gereken soket zincirleri CPU'da kalır. GPU sonucunu CPU'ya geri okuma. CPU pozu gerçekten atlanabilen aktör sayısını kaydet.

5. **İsim, arayüz ve efektler.** İsim yerleşimi sabitse glif verisini sakla, yalnız ekran konumu ve renk güncelle. Atlas ve kırpma alanı uyumlu ardışık arayüz öğelerini tek dinamik tamponda gönder. Türkçe harfler, isim arka planı, z sırası ve saydamlık korunmalı. 195 ayrıntılı pencerede yaklaşık 650 CPU quad/kare görüldü. Bağımsız billboard hareketini ve renk değişimini başlangıç verisi ile zamandan vertex shader'da üret. Çarpışma ve oyun olayları CPU'da kalır. Aynı örnekte aktör ve ekipman elemesi sıfır olduğundan görünürlük sorgularını artırma.

## Doğrulama

Her adımı ayrı çalıştır. D3D9 ve D3D9On12 HW/MIX için tools/tests/instancing.cpp, cihaz sıfırlama, alfa, EnvMap, gölge, silah, isim ve kıyafet kontrollerini tekrarla. Canlı testte 300 aynı karakter, aynı ekipman, sabit kamera, çözünürlük, Ultra ve VSync ayarı kullan. Üç eşleştirilmiş açık/kapalı tekrar yap. Pencere odağını koru. Ctrl+Shift+F11 mevcut instancing yolunu karşılaştırır. Yeni özelliklerin tekil etkisi için ayrı anahtar gerekir. Her iki özet ve karşılaştırılabilir görünür karakter sayıları olmadan sonuç çıkarma.

Önerilen kabul ölçütü üç eşleştirilmiş tekrarda ortanca kare süresinin düşmesi, görüntü hatası oluşmaması ve tekil karelerden ölçülen p95 süresinin bozulmaması. Mevcut pencere ortalamaları tekil kare p95 değerini vermez. Önce kare süreleri histogramı ekle. 60 FPS bir hedeftir, ölçülmüş sonuç değildir.

## Aşama 7 uygulaması ve canlı kontrol

Ctrl+F10 paneli doğrudan detay sayfasında açar. Panel açıksa genel sayfayla detay sayfası arasında geçer. Ctrl+Shift+F10 eski ve yeni kemik paleti yazıcısını değiştirir. Etkin instancing veya görünürlük testi sırasında değiştirme isteği işlenmez. Ctrl+F11 ile panel kapatılınca yeni yazıcıya dönülür.

1. D3D9 Ultra, sabit çözünürlük ve kamerayla aynı 300 karakteri görüntüle. Yükleme bitince Ctrl+F10 ile yeni palette 30 saniye kayıt al.
2. Ctrl+Shift+F10 ile eski palete geç. Aynı sahnede 30 saniye daha bekle. Ctrl+Shift+F10 ile yeniye dön. Üç eşleştirilmiş tekrar yap. Ctrl+F11 ile paneli kapat. D3D9On12 için ayrı tekrarla.
3. Proje kökünde PowerShell ile .\tools\Analyze-Performance.ps1 -Details | Format-List çalıştır. İsteğe bağlı -Path parametresi belirli bir logu seçer.

PERF_DETAIL aynı PERF penceresinin ayrıntısıdır. Betik tam pencereleri palette=packed ve palette=legacy olarak ayırır. Eski veya eşleşmeyen kayıtlar unknown görünür. ValidFrames ile Frames farklıysa grup ortalamaları yalnız geçerli örnekleri kapsar.

| Alan | Yorum |
|---|---|
| scan | SkinRun aday taraması ve liste hazırlığı |
| match | Gruplama uyumu, indeks, efekt ve materyal seçimi |
| transform | Örnek dönüşümleri ile ana modelin ışık ve dönüşüm sabitleri |
| restore | EndObjectPass içindeki shader ve vertex işleme durumları |
| callback | Çizim öncesi, sonrası ve ekli nesne çağrıları |
| name_prepare | İsim grubunda atlas ve gönderim dışında kalan süre, projeksiyon ve yerleşim dahil |
| name_atlas | İsim çizimi sırasında RenderGlyphToTexture çalışması |
| name_submit | Toplu glif gönderimi ve doğrudan yazı, arka plan ve alt çizgi gönderimleri |
| gear_hidden | Gizli, etkin olmayan, görüş alanı veya görünürlük testiyle elenen kayıtlar |
| gear_special | Binek tarafından çizilmek üzere ayrılan veya yakalama geçişinde atlanan kayıtlar |
| gear_no_queue | Kuyruk aşamasına ulaşmayan ve yukarıdaki iki nedenle açıklanamayan kayıtlar |

_ms kare başına CPU süresi, _n ölçüm bölgesine kare başına giriş sayısıdır. Beş model detayı model_rest_ms içindedir. Kapsama girmeyen süreyi betik model_unclassified_ms alanında gösterir. İsim detayları cpu_names_ms toplamını böler. Ekipman alt kategorileri yalnız son durumu gear_unsubmitted olan kayıtlardır. Sonradan kuyrukta görülen bir kayıt bu üç sayaca girmez.

Önce model_bones_ms, cpu_model_ms ve FPS değerlerini aynı görünür oyuncu ve draw call yükünde karşılaştır. Ayrıntılı sayaçların kendi CPU maliyeti vardır.

## Aşama 8 · Ekipmanların materyal bazında gruplanması

### Aşama 7 ölçümü

Kaynak BinOut/Client_Bin/Log/sro_client_20261219_093445.log. D3D9, 1920×1080, VSync kapalı. Satır 1476–1483, instancing run=1. Her iki bölümde 165 oyuncu, 455 kare ve 455 geçerli CPU örneği var. Eski palet yazıcısı iki bölümde de etkin. Karakter sayacı açıkken 310, kapalıyken ortalama 307,42. Test isimleri, statik modelleri ve iskeletli çizimleri birlikte etkiler.

| Ölçüm | Instancing kapalı | Instancing açık |
|---|---:|---:|
| FPS | 45,417 | 45,499 |
| CPU ms | 21,144 | 21,106 |
| GPU ms | 5,479 | 5,850 |
| Present ms | 0,853 | 0,848 |
| Çizim çağrısı | 6.317,77 | 3.937,85 |
| 3D çizim çağrısı | 4.913,61 | 3.214,41 |
| Model ms | 8,521 | 8,664 |
| Ekipman payı ms | 5,516 | 5,155 |
| İsim ms | 1,460 | 1,149 |

Çizim çağrısı %37,7 azaldı. CPU farkı yalnız 0,038 ms. Ekipman ve isim süreleri düşükken toplam model süresi 0,143 ms daha yüksek. Bu tek ölçüm kalıcı FPS artışını kanıtlamıyor. Aday tarama 0,477 ms, eşleşme 0,102 ms. Kalan model süresinin tümünü eşleşmeye bağlamak doğru olmaz. 1.019 gönderilmemiş ekipmanın tamamı görünürlük sınıfında. Bunları çizim tasarrufuna eklemiyoruz.

Açık bölümde 334 tam gruplanmış ekipman, 252 eşleşmemiş kayıt var. 146 kayıt aynı mesh ve materyal setinde başka aday bulmuş. Bu adayların aynı anda aynı geçişte olduğu doğrulanmadı. 228 uyuşmazlığın 126'sı efekt, 102'si indeks kaynaklı. 232 modifier reddinin 170'i karma, 62'si DyVertex. 139 kayıt materyal aşamasında kalmış.

Ayrı canlı palet karşılaştırmasında yalnız 165 oyunculu tam live pencereleri kullanıldı. Yeni yazıcı satır 1002–1203 içinde 1.208 karede 48,53 FPS ve 1,403 ms kemik süresi verdi. Eski yazıcı satır 1208–1659 içinde test bölümleri hariç 1.547 karede 45,91 FPS ve 1,552 ms verdi. Yeni yazıcıda kemik süresi %9,6 daha düşük. Arayüz süreleri de 1,752 ve 2,659 ms olduğundan FPS farkı yalnız palete atfedilemez.

### Uygulama

- Objects/SkinRun.inl aynı opak çizim geçişinde kaynak ve materyal sırasına göre adayları birleştirir. Tek materyalde mevcut düzen önbelleği korunur. Çok materyalde yalnız eşleşen bölümün doku, indeks aralığı, vertex ve kemik sırası karşılaştırılır. Ayrı indeks tamponlarına sahip farklı LOD kayıtları birleştirilmez.
- Her ekipmanın boş olmayan aralıkları kendi sırasıyla izlenir. Başarılı GPU gönderiminden sonra ilgili bit işaretlenir. Eksik bölüm normal yoldan çizilir. Çok materyalde 32 aralık veya aday kapasitesi aşılırsa o geometrinin geçici kayıtları kuyruğa eklenmez.
- Pasif ekipman parlaması, yalnız doğrulanmış bağ ve tür için atlanır. Etkin nesne parlaması 0x10000 bayrağını kurduğunda materyal EnvMap çağrıları zaten etkisizdir. Hedef dışındaki EnvMap materyallerinde alfa ayarı korunur. Etkin nesne düzeyinde çakışan efektler, DyVertex ve belirsiz kombinasyonlar eski yolda kalır.
- Ctrl+F10 ve PERF_DETAIL içindeki slot_batches çok materyalli toplu gönderimleri, slot_instances bu gönderimlerdeki örnekleri, mixed_instances sadeleştirilen karma efektli örnekleri kare başına sayar. Bir ekipman birden çok aralıkta sayılabilir. Bu değerler tekil ekipman veya net çizim kazancı değildir.

### Test kapsamı

D3D9 ve D3D9On12 üzerinde HW ve MIX testleri geçti. Alfa 0/1/255, EnvMap, parlama, aralık maskesi ve Reset sınandı. Ayrı çevrimdışı testlerde üretim kodundan alınan seçim mantığı sahte kaynaklarla sınandı. 10.000 sentetik materyal taramasında boş aralıklar, taşma ve aralık eşlemesi denetlendi. Dört test logunda yeni sayaçların analiz betiğine geçtiği doğrulandı.

Canlı testte önceki sahneyle aynı ekipman ve kamerayı kullan. Ctrl+F10 ile yeni paleti kontrol et. Ctrl+Shift+F11 ile ölçüm bitene kadar odağı koru. Önceki A/B deneyiyle aynı palet için ayrı bir tekrarda Ctrl+Shift+F10 ile eski paleti seç. Ekipman ve model CPU süresi, draw3d, gear_full, gear_partial, slot_batches ve mixed_instances birlikte değerlendirilmeli. Ek materyal taramasının CPU maliyetini ve birden fazla slotta yeniden hazırlanan kemikleri de kontrol et. Yakın ve uzak LOD geçişlerinde kayıp parça, çift çizim, saydam kenar, silah parlaması ve yansıma gözle kontrol edilmeli.

## Aşama 9 · GPU poz dokusu

Objects/SkinRun.inl aynı çizim geçişinde aktör, soket dizisi ve kemik sırası eşleşirse paketlenmiş pozu tekrar kullanır. Renderer/InstanceStream.h dört adet 256×16 kayan noktalı doku sayfasına kadar kullanır. Her satır bir poz taşır. Matris baytları birebir eşleşen pozlar aynı satırı kullanır. Grup tek sayfada bulunursa sırası değişse de tekrar yüklenmez. Aksi halde farklı pozlar tek sayfaya birlikte yazılır. Küçük gruplarda otomatik seçim sabitleri veya hazır sayfayı kullanır. Doku başarısız olursa uygun alt gruplar sabitlerle, kalanlar normal yolla çizilir. İskelet hiyerarşisi ve interpolasyon CPU üzerinde kalır.

### Ölçüm

Ctrl+F10 ile ayrıntıları aç. Sabit kamerada 30 saniye auto kaydet. Ctrl+Shift+F8 ile küçük gruplarda da dokuyu tercih eden texture modunu 30 saniye ölç. Diğer A/B testlerini kapalı tut. Ctrl+F11 ile paneli kapat. tools/Analyze-Performance.ps1 -Details sonuçlarını aynı oyuncu yoğunluğunda PoseMode bazında karşılaştır.

PERF_DETAIL içinde pose_const_draw ve pose_tex_draw çizimleri, pose_pack_hits CPU paketleme isabetlerini, pose_rows_reused tekrar kullanılan satırları, pose_fallback geri dönüşleri gösterir. pose_bytes ve pose_const_bytes mantıksal veri miktarıdır. pose_lock_ms ile birlikte model CPU, GPU ve kare süresini karşılaştır. Yeni yükleme maliyeti yüksekse auto modunu koru.

### Doğrulama

tools/tests/instancing.cpp D3D9 ve D3D9On12 için HW ve MIX modlarında piksel, sıra değişimi, tekrarlı poz, sayfa yenileme ve Reset testlerini geçti. Dört test günlüğünde mod ayrımı ve sayaçlar doğrulandı. Çevrimdışı hata testinde LockRect, geçersiz stride, boş veri, UnlockRect ve 4560 grup bölme durumu geçti. Canlı FPS farkı henüz ölçülmedi.


## Aşama 10 · Uzak modellerde GPU animasyon deneyi

### Uygulama ve sınırlar

- Engine_3D/CAniMixer.cpp uygulanan tek döngünün gerçek anahtar aralığını saklar. Atlanan karelerde ilerleyen saat yerine son uygulanmış pozu kullanır. Kaynak, oynatıcı, tam ağırlık, LOD 2 ve üzeri, kare atlama izni ve tek katman aranır. Dönüş müdahalesi, iz, dış bağlantı, ölçek, eksik bağ ve geçersiz zincir mevcut poza döner.
- Renderer/CyclePose.h üzerinden çağrılan örnekleyici aralığı 16 parçaya ayırır. Komşu iki zaman örneğinin yerel dönüşümlerini quaternion interpolasyonu ile hazırlar. Paylaşılan 2048 girişli önbellek iki anahtarı, alt aralığı ve iki ebeveyn matrisini doğrular. Hiyerarşi ve ters bağ matrisleri CPU üzerinde hesaplanır. Olaylar, çarpışma, soketler ve fizik CPU yolunu korur.
- Renderer/Instance.hlsl ve InstanceStream.h içindeki iki yeni vs_3_0 varyantı son iki skin matrisini zaman ağırlığıyla GPU üzerinde harmanlar. EnvMap ve normal materyal desteklenir. Aynı grupta uygun olmayan örnekler tek satıra yönlendirilir. 16 satır dolduğunda ek zaman örneği alınmaz. Doku veya shader hatasında normal poz dokusu ve sabit palet yolu korunur.
- Her katsayı için CPU referansından izin verilen mutlak sapma doğrusal bölümde 0,00005 ve ötelemede 0,005 model birimidir. Bunlar piksel sınırı değildir. Ağırlık, shader girişinde temsil edilebilen hassasiyete yuvarlanır. Bu aşamada tam CPU pozunun atlandığı aktör sayısı sıfırdır. Referans denetimi ve örnek hazırlığı ek CPU maliyeti yaratabilir. Deney varsayılan olarak kapalıdır.
- Objects/SkinRun.inl önceki geçişte aktör ve soket listesi kimliğine bağlıydı. Artık sıralı matrislerin tüm baytlarını doğrulayıp aynı veriyi kareler arasında kullanabilir. Doğrudan ardışık materyal tekrarları da pose_pack_hits içinde sayılır. Önceki sıfırın tek nedeni canlı ölçüm olmadan belirlenemez.

### Oyunda ölçüm

Ctrl+F10 ayrıntı panelinde aynı kamera, çözünürlük ve görünür oyuncu yoğunluğunda en az 30 saniye auto ölç. Ctrl+Shift+F8 bir kez texture, ikinci kez cycle (panelde anim), üçüncü kez auto seçer. Her mod değişiminde ilk birkaç saniyeyi ayrı değerlendir. Ctrl+F11 ile paneli kapatınca auto geri gelir. Instancing veya occlusion A/B çalışırken mod değişmez. Ctrl+Shift+F10 ayrı palet deneyi içindir.

tools/Analyze-Performance.ps1 -Details içinde önce texture ve cycle karşılaştırılır. Böylece küçük gruplarda dokuya geçişin etkisi ayrılır. Ardından varsayılan auto ile karşılaştırılır. Karar için FPS, cpu_model_ms, model_bones_ms, cpu_anim_ms, GPU, pose_bytes ve pose_lock_ms birlikte okunmalıdır. Tek bir ekran görüntüsü yeterli değildir.

| PERF_DETAIL alanı | Kare başına anlamı |
|---|---|
| cycle_items | İki örnekle başarıyla çizilen model parçaları, tekil oyuncu sayısı değildir |
| cycle_rejected | Uygunluk, hareket veya kapasite nedeniyle tek pozu koruyan örnekler |
| cycle_error | CPU matris sınırını aşan örnekler |
| cycle_cache | Ebeveyn ve anahtar doğrulamasından geçen zincir önbelleği isabetleri |

### Doğrulama

tools/tests/instancing.cpp ile D3D9 ve D3D9On12 üzerinde HW ve MIX modlarında ara zaman, uç değerler, karma gruplar, geçersiz satır, EnvMap, alfa ve Reset testleri geçti. Dört test logunda üç mod ve sayaç değerleri ayrıştırıldı. Çevrimdışı üretim kodu testi sahte iskelette 16 alt aralığı, hiyerarşiyi ve geri dönüşleri doğruladı. Ayrı test 75 kemikli paletin orta matrisinde değişim, yeniden sıralama ve geçersiz soket kontrolünü geçti. Gerçek oyun modellerinde omuz, bilek, silah ucu sapması ve FPS kazancı henüz ölçülmedi.

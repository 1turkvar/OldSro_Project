# TRSRO Macro penceresi uyarlama planı

**Tarih** 2026-12-12  
**Hedef** OldSro_Project içinde, mevcut istemci arayüzüyle uyumlu bir Macro penceresi. İlk teslimat pencere yaşam döngüsü ve mevcut otomatik iksir desteğidir. Otomatik beceri ve av, kendi sunucumuzdaki yetki ve oyun kuralları doğrulandıkça eklenir.

## TRSRO çıktısından doğrulananlar

| Parça | Kaynak kanıtı |
|---|---|
| Ana pencere | `CNIFMacroWnd` içindeki `FUN_00ed32f0` seçilen sayfaya göre başlığı ve açıklamayı değiştirip üç alt sayfadan birini gösteriyor. Bu binary’de sayfa değerleri `1` iksir, `2` beceri, `3` av anlamına geliyor. [Sayfa seçimi](../../../decompile_sro_client/trsro_sro_client/by_chunk/chunk_0191.c#L8940) |
| Menü ve alt pencereler | Sınıf dizininde `CNIFMacroMenuWnd`, `CNIFMacroMenuSlot`, `CNIFMacroAutoPotionWnd`, `CNIFMacroAutoPotionSlot`, `CNIFMacroAutoSkillWnd` ve `CNIFMacroAutoHunting` ayrı ayrı kayıtlı. `CIFMacroSystemGuide` da ayrı bir sınıf. [Menü ve sayfalar](../../../decompile_sro_client/trsro_sro_client/classes_index.csv#L897) · [Rehber sınıfı](../../../decompile_sro_client/trsro_sro_client/classes_index.csv#L411) |
| Yerleşim yükleme | `FUN_00df9b60` içindeki yolda `res_ui\macro_start.2dt` ve `res_ui\macro_1.2dt` yükleniyor. Yüklemeden önce TRSRO arayüz kayıtları sırasıyla `0x5A` ve `0xF0` üzerinden aranıyor. Bunlar kaynak build’e ait kayıt numaralarıdır. [Yükleme çağrıları](../../../decompile_sro_client/trsro_sro_client/by_chunk/chunk_0176.c#L8763) |
| Beceri sayfası | `FUN_00ecae10` iki nesne alıyor, boş veya aynı nesneyle gelen işlemi erken sonlandırıyor ve tür bazında dallanıyor. Bu, beceri yuvaları için doğrulama yapılacak başlıca aday işlevdir. [Beceri sayfası işleyicisi](../../../decompile_sro_client/trsro_sro_client/by_chunk/chunk_0191.c#L3555) |
| Av sayfası | Metin anahtarlarında av alanı, otomatik toplama, şehre dönüş, onarım ve dirilme seçenekleri görülüyor. Bunların hangi koşullarda çalıştığı ayrıca izlenmeli. [Av ayarları](../../../decompile_sro_client/trsro_sro_client/by_chunk/chunk_0191.c#L1307) |
| Ağ sınırı | TRSRO `FUN_00a78fe0` içinde `0x3555` için bir baytlık değer yazılıyor ve `SR_SRO_MACRO_CONFIG_NOTIFY` metni loglanıyor. OldSro istemci/sunucu kaynaklarında yapılan sembol ve opcode taramasında buna karşılık gelen Macro işleyicisi bulunmadı. Bu gönderim bütün Macro ağ sözleşmesini açıklamıyor. [TRSRO gönderim izi](../../../decompile_sro_client/trsro_sro_client/by_chunk/chunk_0131.c#L6569) |

**Bilinmiyor.** TRSRO’nun esas açma kısayolu, iki `.2dt` dosyasının kayıt içerikleri, beceri yuvalarının kesin sayısı ve tür dağılımı, ayarların kalıcılık biçimi, av çalışma durumları ve ağdaki cevap eşleşmeleri. Verilen decompile ağacında `.2dt` dosya içerikleri bulunmadı. Ghidra’da `macro_start.2dt` ve `macro_1.2dt` string xref’lerinden yükleyen ve açan çağrıları izleyip kontrol ID’lerini çözümlenen yerleşim kayıtlarıyla eşleştirmek gerekir. Beceri sayfasında `FUN_00ecae10` çağıranları, av sayfasında ayarları kullanan okuma noktaları ayrı ayrı etiketlenmeli.

## Uygulama sırası

### 1. Davranış ve yerleşim envanterini çıkar

TRSRO’nun ana pencere, menü, sayfa seçimi, kaydetme ve kapatma çağrılarını bir tabloya işle. Her kontrol için sınıf, yerleşim kaydı, mesaj işleyicisi ve okuduğu/yazdığı ayarı kaydet. Kaynak dosyası içeriği doğrulanabiliyorsa kontrol etiketlerini bu kayıtlardan çıkar. Doğrulanamayan TRSRO alanlarını OldSro’da işlevsel bir kontrole bağlama.

**Geçiş ölçütü** Açma, üç sayfa arasında geçiş ve kapatma için kaynak izi var. Beceri ve av seçeneklerinin doğrulama durumları tabloda belirtilmiş.

### 2. OldSro arayüzüne pencere iskeletini bağla

Mevcut NIF altyapısından `CNIFMainFrame`, `CNIFWnd` ve `CNIFSlot` bileşenlerini kullan. OldSro stilinde özgün bir yerleşim, metin anahtarları ve kontrol ID’leri tanımla. ID tahsisinden önce `CGInterface` kontrol ve kısayol kayıtlarını, hedef istemci kaynak paketindeki yerleşimleri tara. Ana giriş için bir arayüz düğmesi kullan. Kısayolu çakışma kontrolünden sonra bağla.

Runtime sınıf kaydını ve `BEGIN_MSGMAP` girişlerini pencereye ekle. Oyun içi yükleme için `CNInterfaceResource::LoadInterfaceFile()` kullan. Sahipliği `CNIFMainFrame` kapanış akışıyla eşleştir. Pencere kapanırken kayıt yaşam döngüsünü ve kaynak yokken erken çıkışı denetle. Yeni C++03 kaynaklarını `targets.py` içindeki istemci listesine ekle. [NIF kaynak yükleyici](../../SilkroadOnline/Client/client/Resources/CNInterfaceResource.cpp#L163) · [NIF pencere kaydı](../../SilkroadOnline/Client/client/Windows/CNIFMainFrame.cpp#L11) · [İstemci hedefi](../../targets.py#L1552)

**Geçiş ölçütü** Pencere tekrar tekrar açılıp kapanıyor. Aynı anda tek örnek var. Sekme geçişi ve ESC çalışıyor. Eksik yerleşim istemciyi düşürmüyor.

### 3. Otomatik iksiri mevcut yöneticiye bağla

`CGInterface::ToggleAutoPotionWnd()` ve `CIFAutoPotion::OnApply()` akışlarını örnek al. Macro sekmesi `CAutoPotion` üzerinden HP, MP ve tedavi seçeneklerini okuyup düzenlesin. Uygula, İptal ve yeniden açma aynı ayar kaynağını kullansın. Manager, timer ve karakter ayarı için mevcut tek sahipli akışı koru. İstemcinin `0x7158` ayar gönderimini mevcut `SR_GameServer` işleyicisiyle doğrula. [Pencerenin açılışı](../../SilkroadOnline/Client/client/Windows/CGInterface.cpp#L2628) · [Uygula akışı](../../SilkroadOnline/Client/client/Windows/CIFAutoPotion.cpp#L267) · [İstemci ayar gönderimi](../../SilkroadOnline/Client/client/Gameplay/AutoPotion.cpp#L249) · [Sunucu işleyicisi](../../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp#L5893)

**Geçiş ölçütü** Eski pencere ve Macro sekmesi aynı değerleri gösteriyor. Yeniden girişten sonra ayarlar doğru geliyor ve her iksir türü için tek zamanlayıcı akışı çalışıyor.

### 4. Beceri ayarlarını ekle, sonra yürütmeyi bağla

Sürükle-bırak, kaldırma, sıralama ve yinelenen beceri denetimlerini önce pencere üzerinde tamamla. Ayarlarda öğrenilmiş beceri kimliğini sakla ve karakter değişince kimlikleri tekrar doğrula. Yürütmeyi mevcut istemci beceri eylemine bağlamadan önce hedef, menzil, MP ve bekleme süresinin sunucu tarafında uygulanışını doğrula. Sunucu reddi veya geçersiz beceri, sürmekte olan eylem durumunu tutarlı şekilde sonlandırmalı.

**Geçiş ölçütü** Geçerli beceri yuvası düzenlenip saklanabiliyor. Öğrenilmemiş beceri ve boş yuva çalıştırılmıyor. Normal oynanıştaki sunucu kontrolleri korunuyor.

### 5. Avı dar bir akışla başlat

İlk sürümde yalnızca el ile başlatma/durdurma, başlangıç konumuna bağlı av alanı ve izinli hedef seçimini uygula. Oturum başına tek çalışma durumu tut. Durdurma, ölüm, bölge geçişi, ışınlanma veya bağlantı kopması mevcut görevi temizlesin. Toplama, onarım, dönüş ve dirilme seçeneklerini kendi oyun kuralları ve sunucu eylemleri tek tek doğrulandıktan sonra bağla. [Mevcut hedef seçimi](../../SilkroadOnline/Client/client/Windows/CGInterface.cpp#L3772)

**Geçiş ölçütü** Başlat ve Durdur tekrar çalıştırıldığında durum tutarlı kalıyor. Bölge değişiminde ve oturum kapanışında sırada bekleyen otomatik eylem kalmıyor.

### 6. Ağ sözleşmesini ve sürüm kapısını doğrula

İstemci ve sunucu arasında yeni iletişim gerekli olursa özellik desteğini oturum açılışında belirle. Paket değişikliğini `InterfaceNetSender.cpp`, `NetProcessInInterface.cpp` ve `SR_GameServer` işleyicisinde birlikte incele. Opcode, alan boyu, sıra ve hata yanıtını iki uçtan doğrula. Eski istemci/sunucu birleşiminde desteklenmeyen seçenekler işlem başlatmasın. [İstemci gönderici](../../SilkroadOnline/Client/client/Core/InterfaceNetSender.cpp) · [İstemci alıcı](../../SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp)

**Geçiş ölçütü** Desteklenen kurulum özelliği açabiliyor. Desteklenmeyen kurulumun giriş ve normal oynanış akışı çalışıyor. Hatalı ayarlar sunucu tarafından reddediliyor.

### 7. Derle ve oyun içinde kabul kontrolünü yap

Her istemci teslimatında `build.cmd FAST=1 client` çalıştır. Ağ sözleşmesi değişen teslimatlarda `build.cmd FAST=1 client gameserver` çalıştır. Önce pencere yaşam döngüsünü, sonra karakter değişiminde ayarların yüklenmesini ve son olarak etkinleştirilen her otomasyonun durma koşullarını test et.

**İlk teslimatın kapsamı** Macro penceresi, üç sayfanın gezinmesi, çalışan otomatik iksir sayfası. Beceri ve avın çalışma kontrolleri ilgili aşama doğrulanana kadar pasif kalır.

## İlk uygulama

- Oyun içinde `Ctrl+Shift+F7` Macro penceresini açar ve kapatır. Pencere `Esc` ve başlık düğmesiyle de kapanır. Oturum kapanışında gizlenir. [İstemci giriş noktası](../../SilkroadOnline/Client/client/Windows/CGInterface.cpp)
- İksir sayfası HP, MP ve tedavi ayarlarını mevcut `CAutoPotion` yöneticisinden okur. `Uygula` değişen ayarları mevcut kayıt akışına gönderir. `Ayrıntılı ayarlar` mevcut iksir penceresini açar. Kısayol seçimi, mevcut yükleyicinin saklayabildiği `1–40` aralığına göre doğrulanır. [Macro penceresi](../../SilkroadOnline/Client/client/Windows/CNIFMacroWnd.cpp) · [İksir yöneticisi](../../SilkroadOnline/Client/client/Gameplay/AutoPotion.h)
- **Otomatik Beceri** sayfası en çok dört hızlı çubuk kısayolunu sıra ile deniyor. Yuva, karakterin öğrendiği ve canavarı hedefleyebilen bir saldırı becerisi içermeli. Bekleme süresi ve sabit MP maliyeti istemcide kontrol ediliyor. Beceri çağrısı, oyunun normal eylem yolundan seçili canavara gidiyor. [Beceri seçimi ve yürütme](../../SilkroadOnline/Client/client/Windows/CNIFMacroWnd.cpp)
- **Otomatik Av** sayfası aynı beceri listesini kullanıyor. Oyuncunun başlatma noktasını ve bölgesini kaydediyor. Alan içinde mevcut geçerli hedefi koruyor, yoksa en yakın uygun canavarı seçiyor. Alan dışına çıkınca veya bölge, karakter kimliği ya da canlılık durumu değişince zamanlayıcı duruyor. Sayfa değişimi ve pencereyi kapatma da çalışmayı durduruyor. [Canavar seçimi](../../SilkroadOnline/Client/client/Entity/CICMonster.cpp#L201)
- Avın ilk sürümü hedef seçimi ve beceri döngüsünü kapsıyor. Otomatik toplama, şehre dönüş, onarım ve dirilme seçenekleri bu akışa henüz bağlı değil. Beceri kısayolu ve av alanı seçimleri pencere açık tutulan istemci oturumunda saklanıyor.

İlk pencere sürümü kullanıcı tarafından oyun içinde açıldı. Genişletilmiş sürümde canlı kontrol için hızlı çubuğa bir canavar saldırı becerisi koyup numarasını Macro’ya gir. Beceri sayfasında bir canavar seçerek çalıştır. Av sayfasında hedef seçimini, yarıçap sınırını ve Durdur sonrasında yeni istek oluşmadığını doğrula.

Genişletilmiş sürüm `build.cmd FAST=1 client` ile derlendi. `BinOut/Client_Bin/sro_client.exe` dosyası derleme çıktısıyla SHA-256 düzeyinde eşleşti. Yeni beceri ve av akışları canlı oyunda test edilmedi.

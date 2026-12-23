# SRO_Client.exe_unpacked — Pencere ve oynanış mimarisi

23 Aralık 2026 · IDA / Hex-Rays 9.3 statik incelemesi · OldSro karşılaştırması

**Ana bulgu** — Dünya arayüzü iki aşamada hazırlanıyor. CPSMission ana arayüzü ve gelen mesaj işleyicisini oluşturuyor. CGInterface klasik kontrolleri kuruyor. Sonraki aşamada ayrı bir işlev modern panelleri kimlikle buluyor veya yüklüyor. Bazı paneller ağ yanıtı geldiğinde tekrar kontrol ediliyor. Bu nedenle bir pencerenin sınıfını ya da görselini taşımak tek başına çalışmasını sağlamaz.

**En önemli oynanış bulgusu** — Karakter verisi beklenirken normal mesajlar işleyiciye ulaşmadan tüketilebiliyor. Ayrıca Title ve Achievement için OldSro tek giriş işlevi kullanıyor, incelenen istemci üç ayrı işlev kullanıyor. Aradaki farkları araştırırken ilk kontrol noktaları bunlar.

## 1. Veri ve güven sınırı

Klasör [SRO_Client.exe_unpacked](C:/Users/semih/Desktop/SRO_Client.exe_unpacked) bir IDA dışa aktarımı. Kaynak olarak metadata.txt, _DONE.txt, 00_FULL_ENGINE_REPORT.json, 03_RTTI_AND_CLASSES/class_methods_index.json, functions.csv ve 05_DECOMPILED_PSEUDOCODE/full_pseudocode.c kullanıldı. İstemci çalıştırılmadı. Arşivdeki .i64 dosyası değiştirilmedi.

| Ölçü | Bulgular |
|---|---|
| Hedef | PE32+ x64, Visual C++, taban 0x140000000, giriş RVA 0x00DEB0E0 |
| Hedef SHA-256 | 5159bca0b11056be3431906f0245c9bf696c27cf7d461d2b682bd0d6c5e6c212 |
| Kod kapsamı | Birleşik C çıktısında 78.593 işlev başlığı sayıldı. Dışa aktarım aracı 21 assembly yedeği bildiriyor. |
| Türler | 1.694 RTTI sınıfı, 2.486 sanal tablo. Geniş sınıf dizininde 1.902 kayıt var. |
| Sürüm | Kaynak yolunda SAILOR-2027, arayüzde guild_sailor_union, mesajlarda SAILOR_PASS, bazı sınıflarda 2026 var. Tam yayın sürümü ve resmî ürün adı bilinmiyor. |
| Adresler | Aşağıdaki 0x14… değerleri bu arşivin sanal adresleri. SHA-256 değeri dışa aktarım bilgisinden okundu. Orijinal EXE yeniden hashlenmedi. |

**Okuma yöntemi** — Sınıf tablosu, işlev gövdesi, metin ve doğrudan çağrı birlikte değerlendirildi. “Aday” ifadesi OldSro adından veya davranış örüntüsünden çıkarım yapıldığını gösterir. Hex-Rays yerel değişken adları ve prototipleri kesin C++ bildirimleri değildir. Özellikle x64 işaretçilerin int gibi gösterildiği çağrılar var. Buradaki ofset ve sanal tablo sıraları x86 OldSro’ya kopyalanmamalı.

### Aranabilir ekler

- [Pencere sınıfları](2026-12-23_SRO_Unpacked_Pencereler.csv) — 605 CIF/CNIF RTTI kaydı. Taban listesi, tür adresi, sanal tablolar, sınıfa etiketli slot 10 ve OldSro dosya adı karşılığı.
- [Arayüz kaynakları](2026-12-23_SRO_Unpacked_Kaynaklar.csv) — 209 TXT ve 120 2DT olmak üzere 329 farklı yol için 385 işlev–kaynak çifti. 214 TXT ve 171 2DT başvurusu. ID sütunu yalnız hemen önceki satırda açık sorgu görüldüğünde dolu.
- [Gelen mesajlar](2026-12-23_SRO_Unpacked_Mesajlar.csv) — 287 anahtar ve hedef. OldSro sütunu sayısal eşleştirme. Satır sayısı başlık dahil, karmaşıklık ölçüsü değil.

## 2. Pencere oluşumu

### 2.1 Dünya sahnesinin açılması

| Sıra | İşlev | Doğrulanan işlem |
|---|---|---|
| 1 | 0x140DC36C0 CPSMission__vfunc_10 | CPSMission::OnCreate günlüğü, 424 baytlık nesne için ayırma, 0x140BCC000 çağrısı, sonucun +392 alanına yazılması ve 0x140BC99D0 ile kayıt. |
| 2 | 0x140BCC000 | Nesneye CNetProcessIn sanal tablosunu atıyor. Böylece +392 alanının gelen mesaj işleyicisi olduğu doğrulanıyor. |
| 3 | 0x140DC36C0 | resinfo/psmission.txt yükleniyor. +312 alanı 2 oluyor. qword_141829DE0 boşsa 0x140F1CDB0, sınıf tanımı 0x14174D8D0 ve 0xFFFFFF ile çağrılıyor. |
| 4 | 0x140855010 ve 0x140855440 | CGInterface ilk sanal işlevi aynı sınıf tanımını döndürüyor. Kurucu gövdesi CGInterface tablolarını yazıp qword_141829DE0 değerini bu nesneye bağlıyor. |
| 5 | 0x140856B50 CGInterface__vfunc_10 | resinfo/ginterface.txt belge yükleyicisine gidiyor. +1064 kaynak yöneticisi, +1080 belge alanı olarak kullanılıyor. Ana popup bulunamazsa “Main Popup Window is not made” kontrolü var. |
| 6 | 0x140DC3EE0 → 0x140DC3BD0 → 0x140858010 | +316 ve +317 durum baytlarıyla koşullu hazırlık. Son işlev ana arayüz işaretçisiyle çağrılıyor, ardından +312 alanı 7 oluyor. Bu değerlerin enum isimleri bilinmiyor. |
| 7 | 0x140DC3A80 | Ayrılma sırasında nesne koleksiyonu boşaltılıyor ve sanal bırakma çağrıları görülüyor. Yeni oturumda önceki nesne adresini tutmak riskli. |

OldSro karşılıkları [CPSMission.cpp](../../SilkroadOnline/Client/client/Scenes/CPSMission.cpp) satır 503 ve 559, [CGInterface.cpp](../../SilkroadOnline/Client/client/Windows/CGInterface.cpp) satır 1744 ve InitializeGameWindows. Aynı görev paylaşımı iki projede de mevcut. İlk açılışta kayıp, ikinci açılışta görünen bir panel için hem oluşturma anını hem veri yanıtı anını kaydetmek gerekir.

**Sahne yenileme sırasında neden iki aşama var?** 0x3055 için 0x140BCC420 iki bayt okuyor, OnResetClient günlüğünü yazıyor ve sırasıyla 0x140862A10, 0x140859FB0, 0x140DC2C40 ve 0x140C09110 işlevlerini çağırıyor. 0x140DC2C40, +320 kaynak yöneticisini kullanıp +316 konumuna 16 bit 1 yazıyor. Little-endian düzende bu, +316 baytını 1 ve +317 baytını 0 yapıyor. 0x140DC3660 ise +317 baytını 1 yapıyor. 0x140DC3EE0, +316 etkinse hazırlık işlevini çağırıyor. 0x140DC3BD0, +317 dalında +316 değerini sıfırlıyor ve 0x140858010 üzerinden panel kurulumuna ulaşıyor. 0x140DC3660 çağrısını hangi dış olayın tetiklediği kesinleştirilmedi.

Bu iki bayt arayüz hazırlığını izlemek için yararlı. Bölüm 3.1’deki +384 alanı mesaj kabulünü yönetiyor. 0x3055 ve 0x34B5 farklı kayıtlar. İkisinin de adında reset geçmesi aynı durum değişikliğini yaptıklarını göstermiyor.

### 2.2 Sınıf ağacı ve kaynak tipleri

| Aile | Örnek taban zinciri | Kullanım |
|---|---|---|
| Klasik | CGWnd → CIFWnd → CIFTileWnd → CIFFrame → CIFMainFrame | CIFMainPopup, CIFExchange ve CIFStallNetwork |
| Klasik alt panel | CGWnd → CIFWnd → CIFInventory / CIFSkill / CIFSlot | Ana pencere içine bağlanan kontroller |
| Modern | CGWnd → CNIFWnd → CNIFTileWnd → CNIFFrame → CNIFMainFrame | CNIFTitleWnd, CNIFMacroWnd, CNIFAuction2026, CNIFStallNetwork |
| Sahne | CGWnd → CProcess → CPSilkroad → CPSMission | Sahne, ana arayüz ve mesaj yönlendirme |

314 CIF ve 291 CNIF kaydından sırasıyla 310 ve 290 tanesinin RTTI taban listesinde CGWnd var. **600 pencere kökenli tür** sayıldı. Bu sayıya düğme, satır, sekme, slot ve yardımcı paneller de dahil. 605 kaydın 410’unda OldSro client altında aynı isimde .cpp veya .h bulundu. Diğer 195 kayıt için özellik eksikliği sonucuna varılamaz. Örneğin OldSro ünvan panelini CIFTitleWnd adıyla gerçekleştiriyor.

CGInterface için 0x1414473E0 ve 0x141447578 iki ayrı tablo. Kurucuda ikinci tablo +184 konumuna yazılıyor. 0x14086CAD4 bu farkı çıkarıp asıl işleve yöneliyor. CSV’deki sanal kayıt sayıları birden çok tabloyu kapsayabilir. Her sınıfın 10. kaydını otomatik olarak OnCreate ilan etmek güvenilir olmaz.

### 2.3 Klasik TXT akışı

1. 0x140BAA8D0 belgeyi arıyor, bulunan kaydı döndürebiliyor. Yeni belge yolunda CIFTDocument, ImageWidth, ImageHeight, Speed ve EnableStopTimer gibi alanlar görülüyor.
2. 0x140BA2BC0 bölüm verisini dolaşıyor ve 0x140F1CDB0 ile nesne oluşturuyor. Dosya okunmuş olsa bile kontrollerin yapıldığı bu adım eksik kalabilir.
3. 0x140BA2AB0 ya da satır içine açılmış ağaç aramasıyla alt kontroller bulunuyor. CGInterface oluşturulurken 35, 42, 270, 161, 410, 420, 421, 97, 103, 104 ve 40 sorgulanıyor. Bunların hepsine sadece numaradan kontrol adı atanmadı.
4. Her pencere kendi kaynak tabanını kullanabiliyor. Örneğin CIFInventory 10 ve 11’i tabana ekliyor. Bu yerel anahtarları NIF ana pencere kimlikleriyle karıştırmamak gerekiyor.

| İşlev | Belge ve davranış |
|---|---|
| 0x140A4F5B0 CIFMainPopup | ifmainpopup.txt. Party, Quest, Skill ve Action geçiş metinleri, yerel 10–13 anahtarları görülüyor. |
| 0x140A17ED0 CIFInventory | ifinventory.txt. Belge sonrası iki kontrol aranıyor. İkinci arama başarısızsa ilgili alan sıfırlanıyor ve işlev yine 1 dönebiliyor. Başarı dönüşü tüm kontrollerin oluştuğunu kanıtlamaz. |
| 0x140AEADA0 CIFSkill | ifskill.txt yükleniyor. SkillBoard, SkillMastery, SkillPracticeBox ve SkillSlot RTTI kayıtları ayrıca mevcut. |
| 0x1409E1A00 CIFExchange | ifexchange.txt. 11, 12, 13 yerel anahtarları ve 12 sınırıyla iki ayrı döngü var. İki tarafın alanlarına karşılık gelmesi kuvvetli çıkarım. |
| 0x140B367D0 CIFStallNetwork | ifstallnetwork.txt, üç 0x140BA2BC0 çağrısı, WARENETWORK_SCAN_SELECT, SCAN_END ve SCAN_TOOLTIP metinleri var. |

### 2.4 Modern 2DT akışı ve pencere kimlikleri

0x140858010 içinde 0x141041C60 kimlikle sorgu, 0x141041E20 dosya yükleme davranışı gösteriyor. İkinci işlev 0x14106D790’a gidiyor. Birçok panelde sorgu sonucu boşsa oluşturma gerçekleşiyor. Bu, pencere zaten varken yeniden yüklenmesini önleyen bir kontrol. Görünürlüğün ayrıca yönetilmesi gerekiyor.

| ID | Kaynak | Gözlem |
|---|---|---|
| 76 | questlist.2dt | Görev listesi. questminilist.2dt de ayrı kaynak. |
| 90 | macro_start_2.2dt | Yüklemeden sonra 90 tekrar sorgulanıyor. |
| 150 | stallnetwork.2dt | 0x140881230 içinde yükleme ve 150 üzerinden işlem. Aynı gövdede klasik taban +33 aranıyor. |
| 175 | nifundermenubar_title.2dt | Alt menüdeki ünvan erişimi. Ana ünvan paneli 750. |
| 176 | guild_sailor_union.2dt | Lonca ve birlik girişi. guild_intro.2dt, guild_gp.2dt ve guild_tooltip_info.2dt ayrı. |
| 190 ve 759 | open_market_main.2dt ve silk_open_market_main.2dt | Ayrı pazar kökleri. Arama, kayıt, onay ve bakiye sınıfları iki ailede de mevcut. |
| 221 | making_recipe_treeview.2dt | Üretim tarifi ağacı. |
| 750, 751, 752 | title_main.2dt, title_infopopup.2dt, title_linkpopup.2dt | Ana panel, bilgi ve bağlantı pencereleri. 0x14088B870 üçü için bağımsız eksik pencere kontrolü yapıyor. |
| 1290 | auction_main.2dt | Açık artırma ana paneli. |
| 1294, 1295, 1296 | auction_bid.2dt, auction_sell.2dt, auction_confirm.2dt | Teklif, satış ve onay ayrı pencerelerde. |
| 1297, 1299, 1300 | auction_sold.2dt, auction_notice.2dt, auction_wanted.2dt | Satılanlar, bildirim ve arananlar. Aradaki diğer kimliklere isim verilmedi. |

### 2.5 Giriş, odak ve kapatma

- 0x140860CE0 CGInterface__vfunc_17 olay nesnesinin +8 alanını okuyor. 512 ve 513 tabanlı dallar, +36 ve +40 koordinatları ile fark hesabı var. Bu, fare hareketi ve düğme olaylarıyla uyumlu. 16 için de ayrı dal mevcut. Buradan ESC tuşu eşlemesi çıkarılamaz.
- 0x140860560 CGInterface__vfunc_28 içinde UIIT_STT_UNIT ve UIIT_MSG_DROP_WARNING_1/2 metinleri var. Bırakma onayı için incelenecek nokta. Envanter ve takas pencerelerinde de slot 28 gövdeleri var, bunların tümü birebir aynı işi yapıyor varsayılmamalı.
- 0x140855310 bir tablo adresini döndürüyor. OldSro’da CGInterface.cpp satır 224–225, OnKeyDown satır 8409 ve OnEscapeCloseWnds satır 9300 somut karşılaştırma noktaları. İncelenen x64 istemcide D, F ve ESC için kesin eylem eşlemesi doğrulanmadı. Klavye tablosu, aktif metin kutusu, modal pencere ve en üst penceredeki kapatma işleyicisi birlikte incelenmeli.

## 3. Gameplay — oynanış ve mesaj işleme

### 3.1 Sahne durumuna göre mesaj kabulü

0x140DC42D0 CPSMission__vfunc_06 gelen mesaj nesnesinin +40 alanından 16 bit anahtar okuyor. +384 alanı karakter verisini bekleme durumu gibi davranıyor. Aşağıdaki özet C++ imzası değil, dalların davranışıdır.

| Olay | Davranış |
|---|---|
| 0x34B5 SR_RESET_CLIENT | Bekleme alanını 1 yapıp ortak dağıtıma geçiyor. Kayıt hedefi 0x140BCC270. |
| 0x34A5 SR_MYCHARACTER_DATA | Bekliyorsa alanı 0 yapıyor. Beklemiyorsa ayrı sanal çağrıdan sonra mesaj okuma konumunu sona alıp 0 dönüyor. Kayıt hedefi 0x140C04770. |
| 0xB05A SR_TELEPORT_ACK | Özel dalda kaydediliyor, genel bekleme engeline takılmadan dağıtıma ilerliyor. Hedef 0x140BED8C0. |
| Diğer mesajlar | Bekleme açıksa “Wait My Char Data” günlüğü, okuma konumunu sona alma ve 1 dönüşü var. Bu dalda normal işleyici çağrılmıyor. |
| Normal dağıtım | +392 işleyicisinden anahtar aranıyor. Eşleşen kaydın +24 alanındaki fonksiyon mesajla çağrılıyor. |

0x140BC99D0 kayıt işlevi 0x1408AD240 yardımcısını 287 kez kullanıyor. Son çağrı return içinde, bir başka kayıt açık tür dönüşümü içeriyor. İkisi de CSV’ye dahil. 0x1407760C0 uzunlukla okuma yapıyor, konumu ve kalan alanı denetliyor, kırık tampon için hata metni var. Aşağıdaki genişlikler gözlenen çağrılara aittir. Koşullu alanlar, alt işlevler ve değişken uzunluklar nedeniyle birer tam paket tarifi değildir.

### 3.2 Karakterin oluşturulması, hareket ve can bilgisi

| Anahtar | Hedef | Kanıt ve yorum |
|---|---|---|
| 0x3015 | 0x140C07720 → 0x140C05020 | Tekil spawn sarmalayıcısı ikinci parametreyi 1 veriyor. Alt işlev dört bayt okuyup 0x1408A0780 üzerinden referans arıyor. −1 ve −2 özel dalları bulunuyor. Bütün varlıklar aynı türmüş gibi okunmamalı. |
| 0x3017 / 0x3019 / 0x3018 | 0x140C09980 / 0x140C09B30 / 0x140C09B60 | OldSro karşılıkları toplu spawn başlangıcı, veri ve bitiş. 0x3019 hedefi kayıt tablosunda var, bağımsız C işlev başlığı bulunamadı. |
| 0x3016 | 0x140C07730 | OldSro OnObjectDespawn eşleşmesi. 0x14092B320 içinde CICPlayer::OnRelease() izi var. Bunların doğrudan birbirini çağırdığı iddia edilmiyor. |
| 0xB021 | 0x140C01ED0 | Dört baytlık kimlikle qword_1418F3920 içinde arama, eksik nesnede çıkış ve bir baytlık hareket dalı. İlgili dalda yerel nesnenin +200 alanındaki işaretli 16 bit değere göre okuma genişliği 2 veya 4 oluyor. |
| 0xB023 | 0x140C023F0 | Ayrı durma işleyicisi adayı. 4, 2 ve 14 baytlık okuma çağrıları var. |
| 0x3057 | 0x140C0AC60 | İlk 4 ve 2 bayttan sonra hareketle aynı nesne ağacında kimlik aranıyor. OldSro OnHealthManaUpdate eşleşmesi. |

**Tekil ve toplu güncellemenin birleştiği yer** — 0x140C09B60, bir baytlık türden sonra iki bayt okuyor. Tür 1 dalındaki döngü 0x140C05020 işlevini ikinci parametre 0 ile çağırıyor. Tekil 0x3015 yolunda aynı parametre 1. Tür 2 dalındaki döngü 0x140C07730 işlevini çağırıyor. Tek karakter doğru görünüp kalabalıkta kayboluyorsa önce ara tamponu, sayı alanını ve ikinci parametreye bağlı dalları kontrol etmek gerekir.

RTTI ilişkisi CIObject → CIGIDObject → CICharactor → CICUser → CICPlayer. Bu zincir, ağdaki nesne kimliği, karakter durumu ve yerel oyuncu ayrımını takip etmek için kullanışlı. Hedef kaybolduğunda önce nesnenin hâlâ kayıtlı olup olmadığına, sonra pencerenin güncellenmesine bakılmalı. Hareket karşılaştırmasında açık arazi ve farklı bölge biçimleri ayrı denenmeli.

### 3.3 Hedef, beceri, NPC ve eşya

- **Hedef ve beceri** — 0xB03C → 0x140C0A070, OldSro OnTargetRequestError adayı. 0xB070 → 0x140BFF3B0 bir bayt okuyor. Değer 1 değilse iki bayt daha okuyup 0x140863B40 ile ana arayüze yönlendiriyor ve okuma konumunu sona alıyor. 0xB071 → 0x140C000D0 ve 0x30D1 → 0x140C02AC0 farklı işlevler. Beceri sonucunu, animasyon başlangıcını ve devam güncellemesini aynı olay olarak saymak hatalı olur.
- **NPC** — 0xB045 → 0x140BE44D0 içinde birden fazla onay ve eşya türüne özel metin var. UIIT_MSG_STRGERR_CANT_SWAP_JOBITEM ve UIIT_MSG_TRANS_MONSTER_CONFIRMATION örnekleri görülüyor. Her NPC seçimi doğrudan mağaza açmıyor. Gori ücretinin veya ödül tablosunun bu işlevde olduğu doğrulanmadı.
- **Eşya taşıma** — 0xB034 → 0x140BD4CC0 önce bir bayt okuyor ve arayüzdeki bir durum bayrağını temizliyor. Sonraki çok sayıda dalda alt işlevlere gidiyor. Pencere içindeki sürüklemenin tamamlanması ile sonuç mesajının gelmesi ayrı izlenmeli.
- **Eşya kullanma** — 0xB04C → 0x140BD2D20 çoklu alt tür ayrımı ve onay metinleri içeriyor. 0x305C → 0x140BD4560 ayrı etki mesajı adayı. Kullanım sonucu ile karakter üzerindeki etkiyi aynı anda geldiği varsayımıyla test etmemek gerekir.
- **Mesaj göstergesi** — 0xB025 → 0x140BD11A0 sohbet yanıtı adayı. 0xB310 → 0x140BF8610 içinde UIIT_MSG_CHATWND_MESSAGE_FILTER ve 177 sorgusu var. 0xB311 ile 0xB312 de 177’ye başvuruyor.

### 3.4 Oyuncular arası Exchange

Klasik CIFExchange pencere oluşturma gövdesi ile mesaj işleyicileri farklı yerlerde. Akış aşağıda işlevsel olarak gruplandı. Mesaj adları aynı numaralı OldSro kayıtlarından geliyor. Bir satırın diğerini zorunlu olarak tetiklediği anlamına gelmez.

| Evre | Anahtar ve adres | İncelenecek durum |
|---|---|---|
| Davet ve başlangıç | 0x3085 → 0x140BEC270, 0xB081 → 0x140BEAFA0 | Başlangıç işlevinde bir bayt ve farklı dallarda 4/2 baytlık okumalar. |
| Teklif | 0x3089 → 0x140BEC550, 0x308C → 0x140BEC690 | İkinci işlev 4 ve 1 bayt okuyup ilk değeri dword_1418288E8 ile karşılaştırıyor. Hangi tarafın slotları güncellenecek sorusu için temel kontrol. |
| Kilitler | 0x3086 → 0x140BEC990, 0xB082 → 0x140BEC310 | Yerel ve karşı taraf kilitleri için ayrı kayıtlar. |
| Onay ve kapanış | 0xB083 → 0x140BEC380, 0xB084 → 0x140BEC4E0 | Onay, pencere kapanışı ve eşyanın gerçekten aktarılması ayrı gözlemlenmeli. |
| Tamamlanma | 0x3087 → 0x140BECBB0 | UIIT_MSG_EXCHANGE_END ve UIIT_MSG_STGRERR_ITEM_EXCHANGE_SUCCEED görülüyor. |
| Hata | 0x3088 → 0x140BED490 | UIIT_STT_STRGERR_ITEM_EXCHANGE_FAILED hatası ayrı işleniyor. |

**Pencereye bağlanan somut yol** — 0x140BEAFA0 ilk bayt 1 ise dört bayt okuyup nesne arıyor ve 0x14087DC70 üzerinden arayüz kontrolüne ulaşıyor. İlk bayt 2 ise iki baytlık hata bilgisini 0x140863B40 üzerinden iletiyor. 0x14087DC70 arayüzün +1120 alanındaki tabana 26 ekliyor. Tamamlama işlevi 0x140BECBB0 hem bu yardımcıyı hem taban +25 kullanan 0x14087DBC0 işlevini çağırıyor. Buradaki 25 ve 26 ana arayüzün yerel kontrol anahtarları. Takas penceresinin içindeki 11–13 numaralarıyla aynı kapsamda değiller.

**Slot boş kalırsa** önce yerel seçimin gönderime ulaştığını, sonra sunucunun yanıtını, ardından teklif tarafı ile gerçek kontrol indeksinin uyumunu doğrulayın. 12 sınırına sahip döngüler, her sunucu sürümünün 12 eşya kabul ettiğini göstermez. Sunucu envanter kaydı bu arşivde yok.

### 3.5 Stall, Stall Network, Open Market ve Auction

Dört farklı akış görülüyor. Oyuncu tezgâhı için 0xB0B1 açma, 0xB0B2 kapama, 0xB0B4 satın alma ve 0xB0BA güncelleme adayı kayıtları var. Satın alma hedefi 0x140BDC790. Bunlar açık artırma işleyicisi sayılmamalı.

0x140881230, klasik görünümde kullanılan taban +33 kontrolü ile modern stallnetwork.2dt ve 150 yollarını aynı gövdede barındırıyor. 0x140862A10 bu işleve 0 parametresiyle ulaşıyor. Bu bulgu F tuşu doğrudan 150 açıyor demek için yeterli değil. [OldSro CGInterface.cpp](../../SilkroadOnline/Client/client/Windows/CGInterface.cpp) satır 3484 ve iki ayrı CIFStallNetwork/CNIFStallNetwork sınıfı birlikte incelenmeli.

Açık artırmada CNIFAuction2026 altında Browse, My, Offer, Sold, Notice, Wanted ve teklif/satış onay sınıfları var. 1290 ve yardımcı paneller yükleniyor. Bu istikrarlı bir arayüz kanıtı. Teklif taşması, süre dolumu, ürün teslimi ve para iadesi için sunucu işlemleri ayrıca doğrulanmalı. Hedefteki 0xB699 işlevi 1282 sorguluyor. Bunu yalnızca numara yakınlığıyla Auction olarak adlandırmak doğru olmaz.

### 3.6 Ünvan ve başarım

| Anahtar | Hedef | Gövde bulgusu |
|---|---|---|
| 0x3601 | 0x140C0FA40 | 750 sorgusu, ilk bayta göre dallanma, 4 ve 1 baytlık okumalar. Bazı yollarda 0x14088B870 çağrılıyor. |
| 0xB602 | 0x140C0FED0 | Bir bayt sonrası koşullu 4, 4, 1, 1 okumaları ve 750 erişimi. |
| 0x3612 | 0x140C10200 | İlk baytla 0–6 alt işlem ayrımı. 0 dalında listeler ve 4/8 bayt çiftleri, 1 dalında 4 ve 8, 2 dalında 4 ve 750 erişimi, 3 dalında 4 ve 751 erişimi. 8 baytlık değerin birimi doğrulanmadı. |

OldSro [CNetProcessIn.cpp](../../SilkroadOnline/Client/client/Network/CNetProcessIn.cpp) satır 98–101 bu üç anahtarı OnTitleAchievementAnswer’a bağlıyor. [CIFTitleWnd.cpp](../../SilkroadOnline/Client/client/Windows/CIFTitleWnd.cpp) satır 398’de klasik CIFMainFrame üzerinden başlıyor. Hedefte CNIFTitleWnd, Title ve Achievement sayfaları, satır, kategori ve popup sınıfları var. Aynı ortak işleyici korunabilir, ancak üç mesajın okuma dallarını ayrı sınamak gerekir. Hwan metni, karakter üstü renk, MagicOpt ve kalıcı SQL durumu için bu inceleme eşitlik kanıtı sunmuyor.

### 3.7 İlave oynanış sistemleri

| Sistem | Doğrulanan iz | Açık kalan nokta |
|---|---|---|
| Macro | 0x140858010 başlangıç ve simya kaynaklarına, 0x140CD5EF0 macro_2_party, macro_3_lure, macro_4, macro_5 dosyalarına başvuruyor. AutoHunting, AutoPotion, AutoSkill, PetFilter, LureMap2026 ve LureSkillSlot2026 RTTI kayıtları var. | Kullanım kısıtları ve ayar kalıcılığı. OldSro CNIFMacroWnd.cpp:1650 karşılaştırılabilir. |
| Lonca ve Union Party | 0x3104, 0x3649 ve 0xB646 işleyicilerinde 176 sorgusu. 0xB597, 0xB59A ve 0xB598 işleyicilerinde 710 ile UNION_PARTY davet metni birlikte görülüyor. | Yetki kontrolü, GP muhasebesi ve birlik kapasitesi. |
| Sailor Pass | 0x3685 → 0x140BFD710, bir ve sekiz bayt okuyor. SAILOR_PASS_LEVEL_UP, GET_EXP ve LOST_EXP metinleri var. | Sezon verisi, satın alma, ödül verme ve SQL. |
| Koleksiyon | nifcollectionwnd.2dt ve 0x140C6E530 içinde nifcollectionitemstory.2dt ile nifcollectionmsgbox.2dt. | Tamamlama ölçütü ve ödüller. |
| Kale, izleme ve ölüm özeti | 0x14088AD60 fortress_war_score.2dt kullanıyor. CIFDeathRecap2026, CIFSpectateList2026 ve CIFSpectateLeave2026 sınıfları mevcut. | Hangi etkinlikte etkin oldukları ve ilgili mesajlar. |

## 4. OldSro ile karşılaştırma ve öncelik

Karşılaştırılan yerel çalışma ağacının HEAD değeri 9f28870. OldSro CNetProcessIn.cpp içindeki açık biçimli 224 farklı sayısal kayıtla hedefin 287 kaydı karşılaştırıldı. 221 ortak, hedefte 66 ve yerel listede 3 tek taraflı anahtar bulundu. Yerel üç kayıt 0xB550, 0x30D4, 0xB590. Bunlar yalnız karşılaştırılan tabloların farkı. Diğer dağıtıcılar, farklı opcode karşılıkları ve derleme seçenekleri bu sayılara dahil değil. 66 yeni özellik sonucu çıkarılamaz.

| Öncelik | İnceleme veya uyarlama | Kabul ölçütü |
|---|---|---|
| 1 | CPSMission durum kontrolü ve CGInterface pencere sahipliği | İlk giriş, teleport ve karakter değiştirmede eksik ya da çift panel olmamalı. Karakter verisi öncesi mesajların durumu izlenmeli. |
| 2 | Title ve Achievement için üç yanıt dalı ve 750–752 yaşam döngüsü | Yanıt pencereden önce ve sonra geldiğinde aynı liste oluşmalı. Bilgi ve bağlantı pencereleri ana panel kapanınca doğru durumda kalmalı. |
| 3 | Inventory ve Exchange slot bağları | İki karakterle teklif, geri alma, kilit, iptal ve tamamlanmada iki pencere ve iki envanter uyuşmalı. |
| 4 | Klasik ve modern Stall Network | Görünüm başına tek aktif pencere. F, ESC, metin kutusu odağı ve boş sonuçtan tekrar arama denenmeli. |
| 5 | Guild, Macro, Collection, Auction ve Sailor Pass | Önce ilgili 2DT ve metinler, sonra gerçek yanıt örnekleri ve sunucu otoritesi karşılaştırılmalı. |

### Kapsam ve tekrar doğrulama

- CSV’ler tüm arşiv üzerinden çıkarıldı. Derin işlev incelemesi seçilmiş pencere ve oynanış yollarına uygulandı. 78.593 işlevin her biri elle incelenmedi.
- 0x3019, 0x3048 ve 0x34B4 için kayıt hedefi var, ayrı sözde kod başlığı yok. 0x3076, 0x30A6 ve 0x0FFD aynı nullsub_8 hedefinde. Bunlar tam işlev doğrulaması sayılmadı.
- Kaynak yolları gövdelerdeki açık resinfo ve res_ui dizelerinden alındı. Dinamik oluşturulan yollar kapsam dışı. 2DT dosyalarının kendisi, çizim sırası, koordinatlar ve piksel eşitliği doğrulanmadı.
- Yeniden inceleme için CSV’deki işlev adresini full_pseudocode.c içinde sıfırla tamamlanmış EA başlığında arayın. Örneğin 0x140DC36C0 için 0x0000000140DC36C0. Sanal çağrıları sınıf tablosuyla, alan genişliklerini assembly ile doğrulayın. Yerel karşılaştırmada [InterfaceNetSender.cpp](../../SilkroadOnline/Client/client/Core/InterfaceNetSender.cpp) ve [NetProcessInInterface.cpp](../../SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp) gönderim ve yanıt taraflarıdır.
- Bu teslim analiz ve dizinlerden oluşuyor. İstemci, sunucu, SQL ve BinOut değiştirilmedi. Derleme veya canlı oturum testi yapılmadı.


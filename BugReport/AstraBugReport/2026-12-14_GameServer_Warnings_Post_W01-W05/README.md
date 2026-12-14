# GameServer · W01–W05 sonrası kalan uyarılar · 14 Aralık 2026

**İlk iş W06 olmalı.** Ekipman ayrıştırmada sonuçları ekleyen, rondoları düşen ve kaynak ekipmanı silen işlemler ayrı ayrı başarısız olabiliyor. W02 SQL düzeltmesi malzeme ayrıştırmasını kapsıyor. Aynı korumayı ekipman ayrıştırması için doğrulayamadım. İkinci sırada reçeteli üretim, üçüncü sırada beceri kuyruğu var.

[Uyarı envanteri](Warnings.csv) · [Önceki inceleme](../2026-12-13_GameServer_Warnings/README.md) · [W01–W05](../../../FixReport/2026-12-13_GameServer_W01-W05.md) · [W02 SQL](../../../FixReport/2026-12-14_W02_Material_SQL.md)

## Öncelik ve kanıt

| Sıra | Öncelik | Açık risk | Tanının katkısı |
|---|---|---|---|
| W06 | P1 | Ekipman ayrıştırmada kısmi kayıt | C4100 ve C4244 çevresindeki çağrı zinciri |
| W07 | P1 | Reçeteli üretimde kontrol edilen ve tüketilen yığın farklı olabiliyor | C4100 ile işaretlenen slot sözleşmesi |
| W08 | P1 | Kullanılamayan beceriye yürütme aşamasında erişim (GS-513) | C4100 işleyicisinde ikinci sorgu |
| W09 | P2 | Ekipman derecesi ve yığın sınırları doğrulanmıyor | W06 yolunun tablo ve döngü incelemesi |
| W10 | P2 | Boş parametre listesinde sıfıra göre mod (GS-811) | W07 yolunda sonuç üretimi |
| W11 | P2 | Anlık beceride yürütme hatası kaybolabiliyor | C4100 ile doğrudan ilişkili hata çıkışı |

P1, önce ele alınması gereken envanter tutarlılığı ve geçersiz nesne erişimi risklerini gösterir. P2 için özel referans verisi veya istemci sözleşmesi doğrulanmalı. Bunlar altı ayrı derleyici tanısı değildir. **W11** kullanılmayan hata parametresiyle doğrudan bağlantılı. Diğerleri uyarının bulunduğu işlevden çağırana ve sonuç işlemlerine kadar izlenerek bulundu. Kaynakta görülen dallar doğrulandı. Gerçekleşme sıklığı, canlı veri ve oyuncu etkisi bilinmiyor.

Aşağıdaki kısa kaynak yolları `SilkroadOnline/Server/SR_GameServer/` altındadır.

### W06 · Ekipman ayrıştırmada çıktı ve maliyet ayrı kaydediliyor

- **Giriş.** `Object/GObjPC_MsgHandler.cpp:2388–2391,2622` → `MakeStuff_ResolveEquip.cpp:622–676`. C4100 satır 577’deki iki parametreye, C4244 satır 655’teki hata kodu seçimine ait. `CheckItem` sonucu 1 dışında reddediliyor. Eski avatar geçişi GS-813 yeniden açılmadı.
- **Kaynak kanıtı.** `Execute:555–572` kapasite kontrolünden sonra `AddResult` çağırıyor. `AddResult:502–537` birden fazla çıktıyı sırayla ekleyebiliyor. Başarı günlüğü de rondo ve ekipman silinmeden yazılıyor. `ConsumeRondo:538–553` önce rondoları (`DeleteRondo:151–182`), sonra ekipmanı siliyor. Sonraki hata önceki başarılı adımları burada geri almıyor.
- **Kayıt sınırı.** `GObjPC.cpp:9126–9173,9264–9277` eklenen tek öğeyi yönetiyor. `DelItem_EXT:9355–9435` tam yığını kaldırıyor veya adedi düşürüyor. Kısmi azaltmada `pSaver->Init` başarısızsa sonuç 1 kalabiliyor ve iş NULL oluyor. `AsyncQuery.cpp:82–114` boş sorgu listesinde başarısız dönebiliyor. Bu durumun gerçek veride oluştuğu doğrulanmadı. Ortak işlem ve önceki çıktıları geri alma garantisi görünmüyor.
- **Öneri.** W02’deki malzeme ayrıştırma işleminden ayrı olarak ekipman, rondolar ve tüm çıktıları tek planda doğrula. Rastgele sonucu bir kez üret. Kalıcı kayıt tamamlanınca aynı oturuma tek kez uygula ve başarı günlüğünü o aşamaya taşı. Paylaşılan `DelItem_EXT` için boş kayıt davranışını diğer çağıranlarla birlikte sınamadan değiştirme.
- **Kabul.** Her çıktı, kısmi ve tam rondo, ekipman silme ve kayıt hatası sonrasında ilk envanter korunmalı. Tekrar girişte SQL ve bellek aynı olmalı. Başarı ve yinelenen sonuç toplam bir işlem üretmeli.

### W07 · Reçeteli üretimde seçim ve tüketim ayrışıyor

- **Giriş.** `Object/GObjPC_MsgHandler.cpp:2621` → `MakeStuff.cpp:696–778`. `CheckItem:658–672` tür ve sırayı denetliyor. C4100 verilen slotu kullanmadığını gösteriyor. Slot `AddEntry:126–136` içinde saklanıyor. Tek başına bu uyarı kayıp kanıtı değil.
- **Doğrulanmış fark.** `CheckMaterials:510–529` kodu eşleşen ancak sayısı yetersiz yığını geçiyor. `ConsumeMaterials:551–576` ilk kod eşleşmesinde duruyor. `GObjPC.cpp:9360–9368` talebi mevcut stokla sınırlayıp kontrol modunda başarı döndürüyor. Bu nedenle yeterli bulunan yığın ile gerçekten eksiltilen yığın aynı olmak zorunda değil. Dört gereksinim için ortak kalan miktar hesabı da yok.
- **Etki.** `MakeStuff.cpp:615–632,635–643` ürünü önce ekliyor. Malzemeler ve reçete 578–590’da ayrı siliniyor. Ara hatada önceki değişiklikleri dengeleyen ortak işlem görünmüyor. Aynı türün ayrı yığınlarda bulunma sıklığı bilinmiyor.
- **Öneri ve kabul.** Slot, eşya kimliği ve miktarı bir defa seç. Gereksinimleri aynı kalan stoktan düş. Bu planı ürün ve reçeteyle birlikte kaydet. Farklı yığın sıralarında aynı toplam tüketimi, yetersiz stokta sıfır değişikliği ve ara hata sonrası tam geri almayı doğrula.

### W08 · Beceri kuyruğunda ikinci sorgu boş dönebiliyor

- `GObjChar_2.cpp:672` → `GCharAutoCommandActor.cpp:596–620,669,1155,1270–1306`. İlk istek geçerli beceri gerektiriyor. Yürütme anındaki `HasSkill:752–756` öğrenilmiş kayıt varlığını denetliyor. `ZoeZoeRnd.cpp:6287–6300` içindeki `FindUsableSkill` ise kaydın durumuna da bakıyor ve NULL dönebiliyor.
- Zincir dışındaki ikinci sorgudan sonra NULL koruması yok. `SkillExt:44–46` veya başarılı `PushCast` sonrası `SkillRow(pSkill)->Basic_ChainCode` geçersiz erişim riski taşıyor. Ön kontrollerin tüm durum değişikliklerini engellediği gösterilemedi. GS-513 kaynakta işaretli, canlı çökme doğrulanmadı.
- **Öneri ve kabul.** Kullanılabilirlik sorgusundan hemen sonra başarısızlığı sonlandır. Kuyrukta beklerken pasifleşen veya silinen beceride cast başlatılmamalı. Geçerli ve zincirli becerilerin akışı korunmalı.

### W09 · Ekipman tablosu ve yığın döngüsü

- `OpenMarketAgent.cpp:95–103` ekipman derecesini ItemClass üzerinden hesaplıyor. `../ServerCommon/RefDataObj.cpp:402–409` sıfır değeri için uyarı gösteriyor. `MakeStuff_ResolveEquip.cpp:408–447` iki adet 12 elemanlı tabloyu derece eksi bir ile okuyor. 190–194 ve 291–294’teki metin tablosu da 1–12 bekliyor. Yerel aralık kontrolü yok.
- `AddElement:302–317` pozitif sonuç miktarında ilerlemek için pozitif MaxStack gerektiriyor. Sıfır kapasitede ekleme başarılı görünürse kalan miktar azalmıyor. `HasRoomForResult:364–398` toplamı BYTE ile sayıyor. 256 artışta sarma mümkün. Canlı tabloda bu koşullar gösterilmedi.
- **Öneri ve kabul.** Referans yüklemede ve hesap öncesi derece ile kapasiteyi doğrula. Geniş sayaç kullan, kapasite aşılınca dur. 0, 1, 12, 13 derecelerini ve sıfır kapasiteyi dene. Desteklenmeyen değerleri sessizce 12’ye sabitleme.

### W10 · Üretimde boş rastgele seçim

- `MakeStuff.cpp:612–614,676–690` iki sonuç türünde sıfır olmayan parametre baytlarını topluyor. Dördü de sıfırsa vektör boş ve mod işleminin böleni sıfır. `MakeStuff_ResolveEquip.cpp:595–617` benzer seçimde boşluğu kontrol ediyor. GS-811 kaynakta duruyor. Etkilenen canlı reçete bulunduğu söylenemez.
- **Öneri ve kabul.** Boş aday listesini eşya oluşturmadan önce kontrollü hata olarak ele al. Geçerli sıfır anlamı varsa önce veri sözleşmesini doğrula. Boş, tek ve çok adayda envanteri ve rastgele seçim davranışını karşılaştır.

### W11 · Anlık beceri yürütme sonucu kayboluyor

- `GCharAutoCommandActor.cpp:1155` C4100 `pwError`. `RunInstant:480–500` başlangıç hatasını işliyor, yürütme çağrısının BOOL sonucunu yok sayıyor. `HandleSkill:1270–1304` başarısız çıkabiliyor. `Push:502–510` sıfırla başlatılmış hata kodunu döndürüyor. `OnRequest:669–678` bu durumda kabul yanıtına gidebiliyor.
- **Belirsizlik.** Kabul yanıtı yalnızca komutun alındığını ifade ediyor olabilir. Alt işlevlerden ayrı hata bildirimi de mümkün. İstemci sözleşmesini doğrulamadan her FALSE için ikinci hata gönderme.
- **Öneri ve kabul.** Kabul, iptal ve yürütme hatasını ayır. Tek sahiplik kuralı belirle. Anlık yolda `Push` komutu bırakıyor, hata dönerse çağıran tekrar bırakmayı deniyor. `AutoCommand_Free:294–307` kullanım bayrağını denetlediği için çift havuz iadesi doğrulanmadı. Başlangıç hatası, yürütme reddi, buff kapatma ve başarıda yanıt sırası ile tek havuz iadesini izle.

## Ölçüm ve kapsam

- 14 Aralık 2026, Türkiye saati 08.06. Git tabanı `73074d8`. Commit dışı değişiklikleri de içeren yerel çalışma ağacı. VC++ 2005 SP1 x86, `tools/gen_ninja.py SAFETY=strict` manifestinin çıktı yolu `build/gs-warn-post730` olarak ayrıldı. `toolchain\ninja\ninja.exe -f build\gs-warn-post730\build.ninja gameserver` 490 derleme ve bir bağlantı adımını tamamladı. Ardından değişen ItemChest.cpp ve GObjPC.cpp yeniden derlendi ve bağlantı geçti. İki çıkış kodu 0. Son kontrol `ninja: no work to do.`
- /Od /RTC1 /GS /W4 ve /we4172 /we4700 /we4715 /we4789 etkin. C4172, C4700, C4701, C4715, C4789 ve C4150 görülmedi. Derleme sırasında değişen iki birimin önceki blokları güncel bloklarla değiştirildi. Başlık tekrarları da bu şekilde tek derleme üzerinden sayıldı.
- 159 dosyada **50.662 uyarı satırı**, dosya/satır/kod bazında 729 konum, mesaj dahil **1.090 farklı tanı** var. Yalnızca SR_GameServer altındaki kaynaklarda 47.582 satır ve 995 farklı tanı bulunuyor. CSV’de Count tekrar sayısını, Review izlenen kod yolunu gösterir. Boş Review alanı güvenlik garantisi vermez. Tüm tanılar sınıflandırıldı, seçilen yollar elle izlendi.
- Önceki 1.092 kayıttan W01–W05’in altı tanısı düştü. Satır kaymalarını yok sayıp dosya/kod/mesaj tekrar sayılarını karşılaştırınca dört C4244 eklendi. `Game.cpp:958` yanıt sabitleri 0xB550 ve 0xB551, `ConsignmentMgr.cpp:152` işaretleri 12–14, `ItemChest.cpp:351,362` SQL sütunları 1–15 ve 1–5. `SilkroadOnline/ItemChestProtocol.h:8` ve `SilkroadOnline/ConsignmentTrade.h:5` değerleri doğruluyor. Bu dört dönüşümde veri kaybı gösterilmedi.
- Yerel günlüklerin SHA-256 değerleri, sırasıyla `full.log` ve `refresh.log` için `dc5be07a7e4be0211ae14a122c1addaa66b3dff0c23cc9a67c5d953e8c6ec66e` ve `077657c69e918358901a48ce240a2f447efc833bba5542832c47adb606c246b7`.

| Kod | Ham | Farklı | Değerlendirme |
|---|---:|---:|---|
| C4100 | 47.466 | 942 | Parametreler. Özellikle hata çıkışı, slot ve görev imzaları incelendi. |
| C4201 | 1.677 | 10 | Adsız yapı ve union. Bellek düzenini koru. |
| C4127 | 1.045 | 33 | Sabit koşullar. Şablon ve makro tekrarları var. |
| C4244 | 385 | 30 | Daraltmalar. Yeni dört kayıt yukarıda değerlendirildi. |
| C4996 | 37 | 37 | Lua bağımlılığı. API uyarısı tek başına taşma kanıtı değil. |
| C4706 | 18 | 8 | Koşul içinde atama. İncelenen yerlerde hatalı karşılaştırma kanıtı yok. |
| C4995 | 9 | 9 | Araç zinciri başlıkları. |
| C4661 | 6 | 6 | Şablon tanım görünürlüğü. Bağlantı başarılı. |
| C4389 | 5 | 5 | İşaret farkı. Tür maskeleri, kupon adedi ve bağışçı kimliği. Doğrudan bozuk sonuç doğrulanmadı. |
| C4189 | 4 | 4 | Kullanılmayan yerel değişkenler. Başlatıcı yan etkilerini kontrol et. |
| C4505 | 3 | 3 | Kullanılmayan yerel işlevler. |
| C4510 | 3 | 1 | STL düğümü kurucusu. |
| C4610 | 3 | 1 | Aynı düğümün kurulabilirliği. |
| C4702 | 1 | 1 | GObjCOS.cpp içindeki erişilemeyen dönüş. |

### Öncelik listesine alınmayan örnekler

- GS-512 için `GCharAutoCommandActor.cpp:732–745,1104–1116` iki ayrı hedef alanını kullanıyor. Normal okuma `sTargetHitResult.cpp:170–190` içinde ikisini aynı kimlikle dolduruyor. Ayrışma veya hedef kaybı kanıtlanmadığı için doğrulanmış çökme sayılmadı.
- `MakeStuff_ResolveEquip.cpp:221` kurucu B dizisinin yalnız ikinci elemanını sıfırlıyor. Ancak başarılı hesapta 443’te iki eleman da yazılıyor. Bu yolda başlatılmamış okuma gösterilmedi.
- `GItemExpendable.cpp:689,752,759,2468` süre uzatma yolunda kullanılmayan miktar parametresinin başlangıç değeri bir. Yanlış tüketim doğrulanmadı.

**Sınır.** Bu çalışma derleme ve statik kaynak incelemesidir. Önerilen hata enjeksiyonu, SQL ve oyun testleri çalıştırılmadı. Üretim kodu ile BinOut değiştirilmedi.

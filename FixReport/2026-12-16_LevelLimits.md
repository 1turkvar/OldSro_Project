# SR_Config · Level & Mastery Limits

16 Aralık 2026 · VC++ 2005 SP1 x86 · Yerel tek shard · Canlı test bekliyor

Varsayılan karakter ve pet tavanı 110 kaldı. Özel profil yüklenmedikçe tek dal karakter seviyesine bağlıdır. İstemcide ilk ustalık gereksinimi için 110 filtresi ve ustalık ekranındaki 120 teknik sınırı devam eder. Sunucuda mevcut beceriler silinmez. Öğrenme denetimi kullanma, pasif etki veya iade yolunda çalışmaz.

[41 dosyanın çözüm kodu](LevelLimits.patch) · [SQL kurulumu](LevelLimits.sql) · [Kaynak envanteri ve kararlar](../AnalizRaporu/SR_Config_Level_Cap_Plani.md) · [Ortak profil](../SilkroadOnline/Server/ServerCommon/LevelLimits.h) · [Dosya ve kilit](../SilkroadOnline/Server/ServerCommon/LevelProfileFile.h)

Yamanın tabanı `eea9b98`. Ortak dosyalarda görev öncesi kopyalarla ayrılan değişiklikler korundu. Üç dosyada yalnızca yama bağlamı bu tabana uyarlandı. Diğer çalışma ağacı değişiklikleri yamaya eklenmedi. Derleme çalışma ağacındaki mevcut kaynakları da içerir.

## Üretim SQL kurulumu ve doğrulama

16 Aralık 2026, 12:27:21 Türkiye saati · 1TurkVar / SRO_VT_SHARD · Uyumluluk düzeyi 100

[LevelLimits.sql](LevelLimits.sql) SHA-256 `116CA1D0755FF9F7AE8B4734CA2A29BE958CF21A64112C6249F7A674D2F52983`. Kurulum öncesinde iki nesne de yoktu. 1–110 aralığında pozitif Exp_C ve negatif olmayan Exp_M içeren 110 farklı seviye bulundu. İki SQL bölümü tek dış işlemde çalıştırıldı. Varsayılanlar, prosedür çağrısı ve grup ataması doğrulandıktan sonra işlem kaydedildi.

- Yeni bağlantıda dbo._LevelLimitsHistory tek kayıt döndürdü. Sürüm 0, SavedUTC 2026-12-16 09:27:21.8008356. 22 alanın tamamı başlangıç değerleriyle eşleşti. Player, Mastery, Skill ve Pet 110. Çin toplamı 330, Avrupa toplamı min(240, 2 × seviye), 110 seviyede 220.
- SMC okuma çağrısı `EXEC dbo._LevelLimits @Mode=0` başarılı oldu. Referans kontrol değeri 554479746. Sınır üstü karakter, mastery, COS, meslek ve lonca sayıları sıfır. 550 beceri referansı 110 üzerinde gereksinim taşıyor. Bu sayı öğrenilmiş beceri sayısı değildir.
- [Hesap yetkisi sorgusu](2026-12-16_SR_Config.md) tek atama döndürdü. SMC_Plugin_SR_Config izin numarası 71, Grup 1 (server developer). Diğer gruplarda atama yok. SR_Config.cpp ayrıca oturum, eklenti izni ve bySecurityGroup==1 koşullarını denetliyor. SRO_VT_ACCOUNT değiştirilmedi.
- SQL nesnelerinde doğrudan GRANT sayısı 0. SMC grupları ile Windows SQL izinleri ayrı denetlenir. Mevcut yönetici ve rol yetkileri değişmedi. Doğrulama kurulumun Windows hesabıyla yapıldı.
- Server_Bin ve Client_Bin altında LevelLimits.dat bulunmadı. Varsayılan dosyasız çalışma korunuyor. Publish, servis yeniden başlatma ve oyun verisi değişikliği yapılmadı. Canlı kabulde Grup 1 oturumuyla Query ve diğer grupta erişim reddi kontrol edilmeli.

## İşletim ve geri dönüş

1. Önce izole ortama aynı derlemeden GameServer, ShardManager, istemci, SR_Config ve SR_UserEdit yerleştirilir. Her iki sunucu aynı Server_Bin klasöründe olmalıdır. Farklı makineler veya ayrı klasörler için dağıtık kilit yoktur.
2. SQL yöneticisi SRO_VT_SHARD seçerek [LevelLimits.sql](LevelLimits.sql) çalıştırır. İlk sürüm 0. Yeni tabloya genel yazma yetkisi verilmez. İlgili Windows hesabına yalnız dbo._LevelLimits için EXECUTE ve yayınlama klasörü için gerekli dosya yetkisi gerekir. Var olan SMC_Plugin_SR_Config izni, giriş oturumu ve bySecurityGroup=1 ayrıca kontrol edilir. SQL geçmişi Windows oturumunu ORIGINAL_LOGIN(), UTC zamanı, veritabanı adı ve sürümle kaydeder. Önceki değerler önceki tam satırda bulunur.
3. SMC → SR_Config → Level & Mastery Limits → Query. SQL kurulmamışsa yayınlanan değerler salt okunur gösterilir. Stage tek alanı taslağa taşır. Save all bütün değişiklikleri ve etkilenen kayıt sayılarını gösterir. Onaydan sonra yalnız SQL geçmişi değişir. Query veya Clear kaydedilmemiş taslağı bırakır.
4. Her iki sunucu kapalıyken Publish seçilir. Sürüm, referans özeti ve önizleme sayıları yeniden kontrol edilir. Geçici dosya diske yazılır, aynı dizinde atomik ad değişimi ve tekrar okuma yapılır. Hata durumunda SQL taslağı yeniden yayınlanabilir. Bir önceki çalışan dosya ve dağıtım seti ayrıca yedeklenmelidir. Uygulama açıkken iki sunucu LevelLimits.lock dosyasını paylaşır. Yayıncı tek başına erişim alamazsa işlem durur. Bu mekanizma yalnız yeni derlemelerin ortak klasöründe geçerlidir.
5. Server_Bin/LevelLimits.dat dosyasının aynısı istemci EXE yanına dağıtılır. Sunucular yeniden başlatılır, LevelLimits revision, player ve digest kayıtları karşılaştırılır. SMC Published alanı dosyayı gösterir. Çalışan süreçlerin telemetrisi değildir. El ile dosya değiştirilmemelidir.
6. Geri dönüşte eski değerler tekrar Stage ile girilir, yeni sürüm olarak kaydedilip yayınlanır. Karakter veya tarihsel MaxLevel tavanı geçiyorsa işlem durur. Mevcut seviyeler, beceriler, üyelikler ve eşyalar otomatik düşürülmez. Kayıtlar incelenmeden eski dosya zorla geri konmamalıdır. SQL geçmişini silmek gerekmez.

## Sınırlar ve uygulama noktaları

| Alan | Varsayılan | Karar |
|---|---|---|
| PlayerLevelCap | 110 | 1–120. GObjPC.cpp her EXP adımında sonraki kaydı denetler, tavan Exp_C−1. SP ve ölüm hesapları bağımsız. 140 teknik sınır. |
| MasteryLevelCap, SkillLearnCap | 110, 110 | Skill ≤ Mastery ≤ Player. Özel tavanlarda ZoeZoeRnd.cpp iki dolu kimliği ayrı denetler. Tek dal artışı +1 ve karakter sınırına bağlı. Maliyet kaydı yoksa iş kuyruğuna ve SP değişimine geçilmez. |
| ChineseMasteryTotal, EuropeanMasteryTotal, EuropeanFactor | 330, 240, 2 | Çin 1–360. Avrupa min(toplam, seviye × katsayı), toplam 1–240, katsayı 1–3. Ülke 2 için yeni toplam kuralı yok. |
| PetLevelCap | 110 | 1–110 ve Player altında veya eşit. GObjCOS_Pet.cpp içinde sahip ve sonraki referans zinciri korunur. Tüm COS kayıtlarının sayısı yalnız önizlemedir. |
| JobLevelCap, GuildLevelCap | 7, 5 | 1–7 ve 4–5. Meslek veri sınırı ve lonca posta bağımlılıkları korunur. GP, maliyet ve üye dizileri ölçeklenmez. |
| PartyMinLevel, GuildCreateMinLevel, JobJoinMinLevel | 5, 20, 20 | Parti ve lonca 1–120. Meslek 20–120. Ücret tabanı 20 sabit. İlan aralığı 1 ≤ alt ≤ üst ≤ Player. Üç ShardManager kayıt yolu kontrol edilir. |
| StudentGraduation, AssistantGraduation / founder | 40, 60 | 31–119 ve 32–120. Öğrenci eşiği yardımcıdan küçük. Kurucu ve yardımcı eşiği ortak. Kendi mezuniyeti ile üye mezun etme karşılaştırmaları ayrı tutuldu. |
| PvpMinLevel, DeathPenaltyAbove, FreeReviveThrough | 20, 10, 10 | 1–120. İki taraflı PvP, ölüm cezası ve tarihsel seviyeye göre ücretsiz dirilme bağımsız. |
| TeleportUpperThreshold, TeleportLowerThreshold | 20, 10 | 1–120, alt ≤ üst. Bağlantıya özgü veri koşulları korunur. |
| BattleArenaMinLevel, FlagWorldMinLevel, AssociationMinLevel | 20, 20, 105 | İlk ikisi 20–120, sonuncusu 1–120. Katılım kontrolü etkinlik grubunun ayrıca oyuncuyu kabul edeceği anlamına gelmez. |

Ek içerik satırları salt okunur. Akademi şerefi, lonca postası, yük hesabı, COS tür kuralları, özel görevler, eşya ve kapı verileri otomatik değiştirilmez. Karakter tavanının üzerindeki katılım koşulları yeni karakterler için erişilemez kalabilir. Association için ek uyarı vardır.

SR_UserEdit ve ShardManager varsayılan profilde eski yönetici üst sınırı 140'ı korur. Özel profilde hem CurLevel hem MaxLevel oyuncu tavanına tabidir. Sayısal olarak tutarsız CurLevel > MaxLevel reddedilir. Önceki envanterdeki tutarsız karakter satırına veri düzeltmesi yapılmadı.

## Protokol ve veri

- 0x34A6 aynı tek BYTE ile biter. Yeni opcode yok. Beceri dizini kurulmadan önce yerel profil okunur. Özel profilde 0x7001 karakter isminin ardından üç DWORD taşır. Sıra Format 0x314D4C53, revision, digest. AgentServer sona JID ekler. ShardManager JID çıkarıp adı okuduktan sonra tam 12 baytı doğrular. Varsayılanda ek bayt gönderilmez. Uyumsuz özel profil girişten önce reddedilir. Hızlı giriş de sunucunun okuduğu dar karakter dizisini gönderir.
- SQL, GS ve istemci 1..Player için seviye sırası, pozitif Exp_C ve negatif olmayan Exp_M üzerinde aynı sayısal kontrolü kullanır. Özet uyumluluk kontrolüdür, kimlik doğrulama sağlamaz. Kurallar sunucuda uygulanır. SM aynı yayın dosyasını okur. Eksik dosya eski profil, bozuk dosya sunucuda başlangıç reddi ve istemcide giriş engeli anlamına gelir. Eski çalışan süreç yeniden yükleme yapmaz.
- 120 yalnız test adayıdır. Yerel SRO_VT_SHARD üzerinde 1–120 aralığında 120 satır ve Exp_M 1–27050 salt okunur sorguyla görüldü. Dağıtılmış istemci medyası ve etkin beceri içeriği canlı doğrulanmadı.

## Çevrimdışı doğrulama

- [VC8 testi](../tools/tests/LevelLimits.cpp) ve [LocalDB yürütücüsü](../tools/tests/LevelLimits.ps1) geçti. 22 alanın altı, üstü, negatif ve INT_MAX değerleri, varsayılan profil, ayrık beceri tavanı, 109/110/120 Avrupa toplamları, Çin sınırı, ilan aralığı, profil sürümü ve yük boyutu, kilit paylaşımı, tekrar yayınlama ve bozuk dosya sınandı.
- LocalDB uyumluluk 100. Geçici veritabanında iki kurulum, gerçek ODBC koduyla önizleme, 120 kaydı, tekrar kayıt, özet karşılaştırması, eski sürüm, kısmi veri, tavan üstü karakter, geçersiz referans, tetikleyiciyle ara hata, geçmiş sayısı ve tekrar deneme geçti. Geçici veritabanı kaldırıldı. Aynı sürümü kaydeden iki SQL oturumundan ikincisi ilk işlemin bitmesini bekledi ve eski sürüm hatası aldı. İlk değer korundu. Yetkisiz SQL kullanıcısının prosedür çağrısı reddedildi. Yalnız EXECUTE verildiğinde okuma başarılı oldu, geçmiş tablosuna doğrudan yazma reddedildi. İki gerçek SMC oturumu açılmadı.
- [EXP testi](../tools/tests/LevelLimitsExp.py) üretim kaynaklarından iki pozitif EXP döngüsünü alır ve VC8 ile derler. 11 senaryo geçti. 108 ve 50 EXP üzerine 400 ödülde 110 ve 99 EXP, uygulanan 249. Eksik sonraki satırda 108 ve 99 EXP, uygulanan 49. 64 bit EXP ve pet sahibi, pet tavanı, kırık zincir de geçti. Tam oyun nesneleri, ölüm, SP kalıcılığı ve tekrar giriş çevrimdışı taklit edilmedi.
- Kaynak yaması için `git apply --cached --reverse --check FixReport/LevelLimits.patch` geçti.

## Canlı kabul bekliyor

Grup 1 ve yetkisiz SMC oturumları, iki operatör, eski ve yeni istemci, değiştirilmiş profil, yeniden giriş, ölüm ve SP, beceri öğrenme ve iade, pet çağırma, parti ilanı, ırk toplamları ve giriş eşikleri izole shard üzerinde kontrol edilmeli. Üretim SQL kurulumu tamamlandı. Özel profil yayınlanmadı. Canlı oyun ve SMC ekran testleri bekliyor.

## Derleme ve BinOut doğrulaması

Beş hedef x86 FAST ve Release olarak bağlandı. İlk FAST denemesinde yanlışlıkla takma ad yoluna da giren seviye kontrolü kaldırıldı. İlk Release bağlantısından sonra otomatik kopya WinError 32 ile durdu. Son derlemeler doğrudan Ninja ile yapıldı. İki yapılandırmada da son kuru çalışma `ninja: no work to do.` verdi. Derleme uyarıları arasında libvorbis C4244 ve NetProcessInInterface.cpp C4996 var.

```bat
build.cmd FAST=1 gameserver shard client smc_srconfig smc_useredit
build.cmd gameserver shard client smc_srconfig smc_useredit
call toolchain\env.cmd
toolchain\ninja\ninja.exe -f build\fast\build.ninja gameserver shard client smc_srconfig smc_useredit
toolchain\ninja\ninja.exe -f build\build.ninja gameserver shard client smc_srconfig smc_useredit
```

build.cmd otomatik BinOut eşitlemesi yapar. Son kontrolde kilidi kalkmış iki sunucu ile iki eklentinin önceki ara çıktıları build/limits-backup-20261216121905 altında saklandı. Bu dört hedef ve sembolleri Release ile eşitlendi. Eşzamanlı başka bir çalışma BinOut istemcisini ve PDB'sini değiştirdi. Üzerlerine yazılmadı. İstemcinin Release çıktısı build/bin altındadır. Aşağıdaki özetler son dosya okumasına aittir.

| Dosya | BinOut ile eşleşen yapı | SHA-256 |
|---|---|---|
| SR_GameServer.exe | Release | CF220197AA893D8AA56467DC446F623B7D21727CD822898C6A95AE6704082A26 |
| SR_GameServer.pdb | Release | 60DDEF623175FC576D55AA319F547516443300EB8954EA6EEF03E813CBC60DA3 |
| SR_ShardManager.exe | Release | 55E5E6BA8AD2476C52F68B2FA9D64FFE298CB3F45404047A4CB791DAD7787A74 |
| SR_ShardManager.pdb | Release | E70B35D5274E4316BD9E6C9065C1A639E21E14394F186A653748FC2B91E94EEB |
| sro_client.exe | FAST | D2BE55F41576D40890D00D2D7ECAB51C89FADB0BE428130F1ED1F460F715E3B2 |
| sro_client.exe | Release, ayrı çıktı | FBD34E8ACA7730C71471339EECB7B85BA220678F748C2CEBE3737CE513D431C3 |
| sro_client.pdb | FAST | 6EF2A8BB2226DED192BD91DCB5EB2C782D90B5E855B1684050D4E01B3FA7EB72 |
| sro_client.pdb | Release, ayrı çıktı | B3EE3007079257CA68C8E72EA8F49C6176C112CDE8429A5AC3EE05C0607411F7 |
| SMPlugins/SR_Config.dll | Release | 8B74E969A950632E5A808A25628B3584C02664348D54F5E354CDC0D9B1CC1A6F |
| SMPlugins/SR_Config.pdb | Release | 766D1887B5197F11CAF7E71E2FFFDF896EF5CC98D0295E66CA302EB260F58D57 |
| SMPlugins/SR_UserEdit.dll | Release | FD7D47156A378EF84AD8E73BDEA109482DC11DEA700F5A7265A2235EE97342FD |
| SMPlugins/SR_UserEdit.pdb | Release | 6A2AE0CC037BDB5FA3AF124D8D4EC5B376C21BEC56C3008C7D3240C025FA081A |


## 16 Aralık 2026 · Save all engel listesi ve SQL hataları

[Çözüm kodları · 08d4d2e üzerine yedi dosyalık yama](LevelLimits_SaveAll.patch) · [Güncel prosedür](LevelLimits.sql) · [ODBC testi](../tools/tests/LevelLimits.cpp) · [LocalDB testi](../tools/tests/LevelLimits.ps1)

Önceki kurulum ve dosya özetleri tarihsel kayıttır. Bu güncellemede yalnız SR_Config ve mevcut prosedür değişti. Oyun sunucularını veya istemciyi yeniden derlemek gerekmedi.

### Kullanım ve hata ayrımı

- Grup 1 ve SMC_Plugin_SR_Config kontrolünden sonra Save all veya Publish önce mod 1 ile etkiyi okur. Pozitif karakter sayısında onay penceresi açılmaz. Taslak korunur. Profil yazılmaz ve dosya yayınlanmaz.
- Pencere CharID, CharName16, CurLevel, MaxLevel, Deleted ve aşım nedenini gösterir. 50 satırlık sayfalar CharID sırasındadır. Sonraki sayfa için bir ek satır okunur. Silinmiş kayıtlar da mevcut SQL kuralına dahildir. Liste o anki veriyi okur. Sayfa geçişinde profil sürümü değişirse sorgu reddedilir.
- Öngörülen engelde ekranda 51005 kuralı belirtilir. SQL hatası oluşturmak amacıyla yazma çağrısı yapılmaz. Onaydan sonra yeni bir engel çıkarsa mod 2 ve 3 aynı kuralı tekrar kontrol eder. SQL hatasında SQLGetDiagRecW ile işlem aşaması, SQLSTATE, yerel hata numarası ve sürücü açıklaması alınır. Dosya kilidi ve yazma hataları ayrıca gösterilir.
- _LevelLimits mod 4 sadece engelleyici karakterlerin beş alanını okur. Doğrudan _Char erişim izni eklenmedi. Prosedürü çalıştırabilen SQL hesapları bu modu da çağırabilir. SMC grup denetimi eklenti tarafındadır. Adlar ve kimlikler rapora ve dosya loglarına aktarılmadı.

### Uygulama ve doğrulama

Kurulu prosedürün önceki gövdesi 08d4d2e ile karşılaştırıldı. SRO_VT_SHARD üzerinde yalnız ALTER PROCEDURE uygulandı ve işlem içinde doğrulandı. Kurulum betiğinin yeni SHA-256 özeti `2300A7454CD4EED7EFFC7603D6DF350FE0C8953DBA2D515A9320EF909F4A9D18`. Bağımsız x86 ODBC okumasında mod 0, 1 ve 4 sonucu sürüm 0, mevcut tavan 110, öneri 60, önizleme ve liste birer karakter. Üretim karakterlerine ve profil geçmişine yazılmadı.

VC++ 2005 SP1 ile `smc_srconfig` hedefi build/fast/build.ninja ve build/build.ninja üzerinden başarıyla derlendi. Kilitsiz DLL ve PDB önce build/SRConfigBackup-20261216130148 dizinine yedeklendi. Release ile BinOut/SMC_Bin/SMPlugins aynı SHA-256 değerlerini verdi.

| Dosya | SHA-256 |
|---|---|
| SR_Config.dll | DB92524A1F277DE4A08DD8014A36C10EF24FB53E730FF0EF689A2EAE470A661C |
| SR_Config.pdb | A42CB003DB18F6B72F0F8E728A8A8949C9382B2DE376092DBD7F63D684021D83 |

LocalDB uyumluluk 100 ve gerçek VC8 ODBC koduyla 52 yapay karakterden 51 engel, 50+1 sayfalama, tam sınır, tarihsel aşım, mevcut aşım, çift aşım, 64 karakterlik ad, boş liste, 51002, 51005 ve hata sonrası tekrar okuma geçti. EXECUTE yetkisiyle liste okunurken tabloya doğrudan erişim reddedildi. Önceki kayıt, geri alma ve eşzamanlı oturum testleri de geçti. Yama ters uygulama kontrolü başarılı.

**Canlı SMC ekran testi bekliyor.** Yeni oturumda dört alanı 60 yapıp Save all ile listeyi açın. Kapatınca taslağın korunduğunu kontrol edin. Listeyi görmek için Publish gerekmez. Geri dönüş gerekirse önce eski eklentiyi yedekten geri yükleyin. Eski prosedür için 08d4d2e sürümündeki LevelLimits.sql dosyasının yalnız ALTER PROCEDURE bölümünü kullanın.

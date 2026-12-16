# Başarım ve ünvan sistemi • Rigid, CSRO-R ve OldSro
16 Aralık 2026 · Statik inceleme · OldSro çalışma kopyası, henüz commit edilmemiş Title dosyaları dahil

**Sonuç** — D ile açılan birleşik sistemin doğrulanmış referansı Rigid. CSRO-R’de incelediğim kısayol tablosu daha kısa. OldSro’da D ile açılan özel bir pencere ve sunucuda bellekte tutulan beş tanım var. Oyun olayları, kalıcılık, diğer oyunculara görünüm ve kaynak tabanlı arayüz tamamlanmadan 1:1 eşdeğerlik yok.

Adres bağlantıları iki decompile deposundaki Ghidra çıktısına gider. C = CSRO-R istemci, R = Rigid istemci, G = Rigid GameServer, S = Rigid ShardManager, CG = CSRO-R GameServer. Adresler yalnız ilgili derleme için geçerli. İstemci ve üç sunucu modülünde isim ve metin taraması yapıldı. AgentServer’da ayrı bir Title işleyicisi doğrulanmadı. Dolaylı çağrılar ve Ghidra’nın çıkaramadığı işlevler nedeniyle arama sonucu tek başına yokluk kanıtı sayılmadı.

## 1. D tuşunun izlediği yol

| Sürüm | Kaynak kanıtı | Sonuç |
|---|---|---|
| CSRO-R | [C 0x808580](../../decompile_csro-r/csro-r/SRO_Client/functions/0x808580.c) 0x22 kayıt bekliyor. [C 0x808fb0](../../decompile_csro-r/csro-r/SRO_Client/functions/0x808fb0.c) döngüsü 0x22 sınırında duruyor, son komut 0x8021. | 34 kayıt var. Rigid'in 35. kaydı burada bulunmuyor. |
| Rigid | [R 0x8748d0](../../decompile_rigid/SRO_Client/functions/0x8748d0.c) iki tabloyu 0x23 ile başlatıyor. [R 0x85d430](../../decompile_rigid/SRO_Client/functions/0x85d430.c) satır 51, param_1[0x22] = 0x44. [R 0x85dff0](../../decompile_rigid/SRO_Client/functions/0x85dff0.c) indeks 0x22 için 0x8022 döndürüyor. | Varsayılan tuş D. 0x8022 yerel komut, ağ opcode’u değil. |
| Rigid | [R 0x867500](../../decompile_rigid/SRO_Client/functions/0x867500.c) satır 352 → [R 0x884570](../../decompile_rigid/SRO_Client/functions/0x884570.c) → pencere 0x2EE. | Pencere varsa görünürlüğü tersine çeviriyor. [R 0x69d0e0](../../decompile_rigid/SRO_Client/functions/0x69d0e0.c) ayrıca pencereyi gösterip öne getiriyor. |
| OldSro | [CGInterface.cpp](../SilkroadOnline/Client/client/Windows/CGInterface.cpp) satır 720, 8346, 8364 ve 8463. | bAchievementTitleSystem açıkken D doğrudan yakalanıyor. Tekrar, oyuncu, UI engeli ve sohbet odağı denetleniyor. Normal kısayol çevirisinden önce dönüyor. |

[CGInterface.h](../SilkroadOnline/Client/client/Windows/CGInterface.h) satır 835’te ana dizi 33 elemanlı. Rigid’in 34 indeksine doğrudan yazmak sınırı aşar. FillDefaultHotkeyVKs, LoadControlSettings, iki tuş dizisi, seçeneklerin kaydı ve TranslateHotkeyToCommand birlikte ele alınmalı. Eski ayar dosyaları için varsayılan atama korunmalı. 0x21 Rigid’de ayrı bir eylem. Eksik kaydı atlayarak tabloyu kaydırmamak gerekir.

## 2. Pencere ve veri kaynakları

[R 0x86ffe0](../../decompile_rigid/SRO_Client/functions/0x86ffe0.c) satır 948 ve [R 0x9c57e0](../../decompile_rigid/SRO_Client/functions/0x9c57e0.c) alt işlem 4, [R 0x8844f0](../../decompile_rigid/SRO_Client/functions/0x8844f0.c) üzerinden eksik pencereleri yüklüyor. [R 0x6914a0](../../decompile_rigid/SRO_Client/functions/0x6914a0.c) ana CNIFTitleWnd sınıfını doğruluyor.

| ID | Rigid kaynağı | İşlev |
|---|---|---|
| 0x2EE | res_ui\title_main.2dt | Başarım ve ünvan ana penceresi |
| 0x2EF | res_ui\title_infopopup.2dt | CNIFTitleWnd_InfoPopup [R 0x694820](../../decompile_rigid/SRO_Client/functions/0x694820.c) |
| 0x2F0 | res_ui\title_linkpopup.2dt | CNIFTitleWnd_LinkPopup [R 0x6948e0](../../decompile_rigid/SRO_Client/functions/0x6948e0.c) |

- [R 0x691ac0](../../decompile_rigid/SRO_Client/functions/0x691ac0.c) kontrol 0x83–0x87 için UIIT_STT_TITLE_CATEGORY_0–4, 0x88 için başarım özeti ve 0x89 için tümü metni seçiyor. [R 0x6926a0](../../decompile_rigid/SRO_Client/functions/0x6926a0.c) ve [R 0x698170](../../decompile_rigid/SRO_Client/functions/0x698170.c) içinde all, quest, unique, match, event ikonları var. Gri durumlar [R 0x6926a0](../../decompile_rigid/SRO_Client/functions/0x6926a0.c) içinde. Bunlar beş ana sekme olduğu anlamına gelmiyor.
- [R 0x691ce0](../../decompile_rigid/SRO_Client/functions/0x691ce0.c) ve [R 0x691e50](../../decompile_rigid/SRO_Client/functions/0x691e50.c) başarım bölümü ve satırı. [R 0x692130](../../decompile_rigid/SRO_Client/functions/0x692130.c) ödül, [R 0x6926a0](../../decompile_rigid/SRO_Client/functions/0x6926a0.c) mümkün/imkânsız, [R 0x692ee0](../../decompile_rigid/SRO_Client/functions/0x692ee0.c) koşullar, [R 0x693fe0](../../decompile_rigid/SRO_Client/functions/0x693fe0.c) tamamlanma oranı. [R 0x699930](../../decompile_rigid/SRO_Client/functions/0x699930.c) ayrıca koşul metinleri oluşturuyor.
- [R 0x6955f0](../../decompile_rigid/SRO_Client/functions/0x6955f0.c) ünvan satırı. [R 0x694ef0](../../decompile_rigid/SRO_Client/functions/0x694ef0.c) bilinmeyen ünvan, [R 0x696230](../../decompile_rigid/SRO_Client/functions/0x696230.c) ünvansız görünüm, [R 0x696410](../../decompile_rigid/SRO_Client/functions/0x696410.c) kullanım süresi, [R 0x696900](../../decompile_rigid/SRO_Client/functions/0x696900.c) özellik metni. [R 0x676810](../../decompile_rigid/SRO_Client/functions/0x676810.c) kendi karakteri ve diğer oyuncular için ayrı gösterim metinleri içeriyor.
- [R 0x943aa0](../../decompile_rigid/SRO_Client/functions/0x943aa0.c) yükleyicisinde textdata altında reftitle.txt, refmagicoptbytitle.txt, refachievement.txt, refachievementcondition.txt, refachievementconditionitem.txt, refachievementconditionlevel.txt, refachievementconditionmonster.txt, refachievementrewardtitle.txt ve refachievementtext.txt bulunuyor.
- CSRO-R [C 0x8df920](../../decompile_csro-r/csro-r/SRO_Client/functions/0x8df920.c) satır 716 hwanleveldata.txt yüklüyor. [CG 0x5d1640](../../decompile_csro-r/SR_GameServer/functions/0x5d1640.c) görev başarım sayacı, [CG 0x912480](../../decompile_csro-r/SR_GameServer/functions/0x912480.c) AchievementCount alanı. Bu bulgular Rigid’in ayrı ünvan koleksiyonunu kanıtlamıyor. OldSro [CICharactor.cpp](../SilkroadOnline/Client/client/Entity/CICharactor.cpp) satır 2274 SetHwanMode → GetHwanTitle yolu da mevcut. Yeni DWORD ünvan kimliğini BYTE Hwan alanına sıkıştırmamak gerekir.

OldSro [CIFTitleWnd.h](../SilkroadOnline/Client/client/Windows/CIFTitleWnd.h) ve [CIFTitleWnd.cpp](../SilkroadOnline/Client/client/Windows/CIFTitleWnd.cpp) içinde 0x7A30 kimlikli 380×330 pencere, altı ünvan düğmesi ve altı başarım metni oluşturuluyor. OnCreate her oluşturuluşta RequestSync gönderiyor. CloseWindow ana nesneyi yok eden ToggleTitleWnd(false) yoluna gidiyor. Altı satır sonrası için kaydırma yok. Kategori, koşul ayrıntısı, özet, süre ve iki popup bu sınıfta yok. Metinler doğrudan C++ içinde. Rigid’de ana pencere görünürlüğü değişiyor ve veri pencere kapalıyken de alınabiliyor.

## 3. Paket sözleşmesi

[R 0x97b520](../../decompile_rigid/SRO_Client/functions/0x97b520.c) gelen işleyicileri kaydediyor. Boyutlar bayt cinsinden. Alanların okuma sırası doğrulandı. Yorumlanan alan adları çağrı yerlerinden türetildi.

| Yön ve opcode | Veri | Kanıt |
|---|---|---|
| İstemci → GS 0x7602 | BYTE 1, DWORD TitleID. Çıkarma için ID 0. | [R 0x695d60](../../decompile_rigid/SRO_Client/functions/0x695d60.c) ve [R 0x695e40](../../decompile_rigid/SRO_Client/functions/0x695e40.c) |
| GS → istemci 0x3601 | BYTE işlem. 1 ve 3 için DWORD ID, BYTE süre bayrağı, bayrak 1 ise DWORD saniye. 2 için DWORD kaldırılan ID. 4 için DWORD adet ve tekrarlanan ID, bayrak, isteğe bağlı saniye. | [R 0x9c57e0](../../decompile_rigid/SRO_Client/functions/0x9c57e0.c) ve [R 0x6e3ca0](../../decompile_rigid/SRO_Client/functions/0x6e3ca0.c). Saniye 1000 ile çarpılıyor. |
| GS → istemci 0xB602 | İlk BYTE 1 ise DWORD nesne kimliği ve DWORD aktif ünvan. Nesne bulunup görünümü yenileniyor. İlk BYTE 2 ve ikinci BYTE 1 ise BYTE adet ve DWORD listesi okunuyor. İkinci dalın tüm anlamı belirsiz. | [R 0x9c5a20](../../decompile_rigid/SRO_Client/functions/0x9c5a20.c), [G 0x5b9c70](../../decompile_rigid/SR_GameServer/functions/0x5b9c70.c) |
| GS → istemci 0x3612 | BYTE işlem, aşağıdaki başarımlar | [R 0x9c9580](../../decompile_rigid/SRO_Client/functions/0x9c9580.c), [G 0x5b9c10](../../decompile_rigid/SR_GameServer/functions/0x5b9c10.c), [G 0x82e0f0](../../decompile_rigid/SR_GameServer/functions/0x82e0f0.c) |

0x3601 işlem 2 aktif ünvanı kaldırıyorsa karakter metnini de temizliyor. [G 0x5b9c70](../../decompile_rigid/SR_GameServer/functions/0x5b9c70.c) ilk liste ile aktif görünümü ayrı gönderiyor. [G 0x4bf4c0](../../decompile_rigid/SR_GameServer/functions/0x4bf4c0.c) kayıtları yazarken etkinlik ve süreyi denetliyor. [G 0x4adbd0](../../decompile_rigid/SR_GameServer/functions/0x4adbd0.c) ve [S 0x5b9d10](../../decompile_rigid/SR_ShardManager/functions/0x5b9d10.c) içinde de 0x7602 var. Bunlar WORD 2 okuyan ayrı dallar. İstemcinin BYTE 1 isteğini bu dallara bağlamak için yeterli kanıt yok. Tam sunucu yönlendirmesi paket iziyle doğrulanmalı.

### 0x3612 alt işlemleri

| Kod | Okunan alanlar | Gözlenen davranış |
|---|---|---|
| 0 | BYTE adet → her kayıtta DWORD başarım, BYTE durum, BYTE koşul sayısı → her koşulda DWORD kimlik, 8 bayt değer | İlk liste ve koşul ilişkisini oluşturuyor. |
| 1 | DWORD koşul, 8 bayt değer | Koşuldan bağlı başarıma gidip değeri güncelliyor. |
| 2, 3, 4 | DWORD kimlik | [R 0x47b080](../../decompile_rigid/SRO_Client/functions/0x47b080.c) fonksiyonuna sırasıyla 1, 2, 3 durumlarını iletiyor. Başlama ve tamamlama bildirim anahtarları mevcut. |
| 5, 6 | BYTE adet, her satırda iki DWORD | Toplu değişiklikler. İki alanın tüm iş anlamları doğrulanmadı. |

[R 0x692ee0](../../decompile_rigid/SRO_Client/functions/0x692ee0.c) ve [R 0x699930](../../decompile_rigid/SRO_Client/functions/0x699930.c) içinde görülen koşul metinleri aşağıda. Liste yalnız doğrulanan UI türlerini içerir.

| Tür | Koşul |
|---|---|
| 00, 01 | Altın kazanma ve harcama |
| 03, 04, 05, 06 | Kod veya TypeID ile eşya edinme ve kullanma |
| 08, 09 | Karakter ve meslek seviyesi |
| 10, 11 | Canavar kodu veya nadirliği ile av |
| 17, 19, 20 | Battle Arena, Styria ve kale galibiyeti |
| 21, 22 | Yatırım ve hedef ticareti başarısı |

OldSro [TitleAchievementCommon.h](../SilkroadOnline/TitleAchievementCommon.h) özel 0x7592/0xB592 kullanıyor. [GObjChar_2.cpp](../SilkroadOnline/Server/SR_GameServer/GObjChar_2.cpp) satır 111 ve 480 isteği alıyor. [CNetProcessIn.cpp](../SilkroadOnline/Client/client/Network/CNetProcessIn.cpp) satır 91 ve [NetProcessInInterface.cpp](../SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp) satır 5622 cevabı iletiyor. Eylem 1 tam liste, 2 tak/çıkar, 3 ilerleme. Liste başına üst sınır 64. Tek DWORD ilerleme ve hedef var. Ayrı koşul listesi ve 64 bit değer yok. Takma yanıtı sadece isteği yapan pencerenin önbelleğini değiştiriyor. Ret sebepleri tek mesajda birleşiyor. Salt opcode değiştirmek paketleri uyumsuz bırakır.

## 4. GameServer ve SQL

- [G 0x4c03a0](../../decompile_rigid/SR_GameServer/functions/0x4c03a0.c) oyuncu ünvan yöneticisini kuruyor. [G 0x4bfb10](../../decompile_rigid/SR_GameServer/functions/0x4bfb10.c) referans ve tekrar sahiplik kontrolü yapıyor. [G 0x4bfc00](../../decompile_rigid/SR_GameServer/functions/0x4bfc00.c) süre güncelleme ve silme, [G 0x4bf620](../../decompile_rigid/SR_GameServer/functions/0x4bf620.c) → [G 0x4bd670](../../decompile_rigid/SR_GameServer/functions/0x4bd670.c) aktif ünvanın MagicOpt etkisiyle ilgili. [G 0xae0600](../../decompile_rigid/SR_GameServer/functions/0xae0600.c) tablosu _RefMagicOptByTitle. Gerçek bonus miktarları veri satırları olmadan belirlenemez.
- [G 0xae0320](../../decompile_rigid/SR_GameServer/functions/0xae0320.c) ve [S 0x93f030](../../decompile_rigid/SR_ShardManager/functions/0x93f030.c) _RefTitle kaydı. [G 0xb1f140](../../decompile_rigid/SR_GameServer/functions/0xb1f140.c) ve [S 0x97bcc0](../../decompile_rigid/SR_ShardManager/functions/0x97bcc0.c) _CharTitle. GameServer alanları CharID, TitleID, LimitTime ve Enable. [G 0x51bde0](../../decompile_rigid/SR_GameServer/functions/0x51bde0.c) içindeki 0, 1, 2 dalları sırasıyla _InsertCharTitle, _UpdateCharTitle, _DeleteCharTitle çağırıyor. [G 0x51b8e0](../../decompile_rigid/SR_GameServer/functions/0x51b8e0.c) asenkron sonuç ve başarısızlık yolunu içeriyor.
- [G 0xae1180](../../decompile_rigid/SR_GameServer/functions/0xae1180.c), [G 0xae1460](../../decompile_rigid/SR_GameServer/functions/0xae1460.c), [G 0xae1740](../../decompile_rigid/SR_GameServer/functions/0xae1740.c), [G 0xae1a20](../../decompile_rigid/SR_GameServer/functions/0xae1a20.c), [G 0xae1d00](../../decompile_rigid/SR_GameServer/functions/0xae1d00.c) ve [G 0xae1fe0](../../decompile_rigid/SR_GameServer/functions/0xae1fe0.c) başarım, koşul, eşya, seviye, canavar ve ödül ünvanı referansları. [S 0x72ff80](../../decompile_rigid/SR_ShardManager/functions/0x72ff80.c) eksik ödül ünvanı için hata kaydı üretiyor. [S 0x5a0960](../../decompile_rigid/SR_ShardManager/functions/0x5a0960.c) girişte başarım verisinin gönderilememesi durumunu tanımlıyor.
- [G 0x4f3b50](../../decompile_rigid/SR_GameServer/functions/0x4f3b50.c) → [G 0x4f1460](../../decompile_rigid/SR_GameServer/functions/0x4f1460.c) girişte _Achievement_LoadAchievement ve _Achievement_LoadAchievementCondtion çağırıyor. **Condtion** yazımı çıktıda aynen böyle. [G 0x82dcf0](../../decompile_rigid/SR_GameServer/functions/0x82dcf0.c) _Achievement_PlayingData son parametresini %I64u ile yazıyor. [G 0x82df80](../../decompile_rigid/SR_GameServer/functions/0x82df80.c) _Achievement_Impossible, [G 0x831670](../../decompile_rigid/SR_GameServer/functions/0x831670.c) _Achievement_CharLevelUP ve [G 0x8317d0](../../decompile_rigid/SR_GameServer/functions/0x8317d0.c) _Achievement_UnregisterTradeConflictJob çağırıyor. EXE çıktısı SQL prosedürlerinin gövdelerini göstermiyor.

### OldSro’da çalışmayı engelleyen farklar

[TitleAchievementManager.cpp](../SilkroadOnline/Server/SR_GameServer/TitleAchievementManager.cpp) ve [SQL taslağı](../tools/TitleAchievementSystem.sql) ayrı incelendi.

1. LoadDefaultDefs beş ünvan ve beş başarımı sabit tanımlıyor. İlk girişte Gezgin kazanılmış ve aktif sayılıyor. Seviye 1/60, 50/500 av ve 10 simya başarısı örnek hedefler. TypeQuest enum’da var, bu listede görev tanımı yok.
2. EnsurePlayerState GetGameID() ile süreç içi harita kullanıyor. Karakter bazlı SQL yükleme/kaydetme ve haritadan çıkış temizliği bu yöneticide bulunmuyor. Süreç yeniden başlayınca bellek durumu kaybolur. Oyun kimliği yeniden kullanılırsa eski durumun başka oturuma taşınma riski ayrıca sınanmalı.
3. AddProgress tanımı var, taranan GameServer kaynaklarında onu çağıran oyun olayı yok. Sadece pencere açmak av veya seviye ilerlemesi üretmez. DWORD toplama sınır kontrolünden önce yapılıyor.
4. EquipTitle kimlik ve sahiplik denetimi yapıyor. Aktif değeri belleğe yazıyor. GetActiveTitleId için dış çağrı bulunmadı. Yakındaki oyunculara yayın, sonradan görüşe girme, MagicOpt geri alma ve süre sonu bağlantıları eksik.
5. SQL taslağında IsActive ve UnlockedAt var. Rigid LimitTime ve Enable bekliyor. Aynı adlı tabloya CREATE IF NOT EXISTS uygulamak mevcut şemayı dönüştürmez. Veritabanı üzerinde değişiklik yapılmadı.

## 5. Uygulama sırası ve kabul ölçütleri

| Öncelik | Değişiklik | Doğrulama |
|---|---|---|
| P0 | Rigid veri satırlarını ve UI kaynaklarını karşılaştır. SQL şemasını mevcut satırları koruyan sürümlü geçişle hazırla. | Tüm ödül ID’leri çözümlenir. Süreli ve süresiz kayıtlar yeniden girişte korunur. |
| P0 | CharID ve oturum doğrulaması, asenkron kayıt, tekil ödül, 64 bit koşul sayacı. | Aynı sonuç iki kez gelince tek ünvan. SQL hatasında sahte başarı yok. Karakter değişince önceki durum taşınmaz. |
| P0 | Gerçek av, seviye, eşya, ticaret ve etkinlik sonuçlarını bağla. | Yanlış mob sayılmaz. İki koşullu başarım son koşulda bir kez tamamlanır. 2³² üstü değer kaybolmaz. |
| P1 | İstemci ve sunucu paketlerini birlikte değiştir. Aktif görünümü spawn, yakındaki oyuncular ve stat hesaplarıyla bağla. | İki istemcide tak/çıkar, bölge değişimi, süre bitimi ve tekrar giriş aynı sonucu verir. Bonus bir kez uygulanır ve geri alınır. |
| P1 | D komutunu normal kısayol sistemine taşı. Ana görünüm, kategori, süre, bilgi ve bağlantı pencerelerini ayrı denetle. | D aç/kapat, sohbet, tuş tekrarı, yeniden atama, ESC, X, alt menü, yedinci satır ve pencere kapalıyken gelen paket sınanır. |
| P2 | Aynı çözünürlükte referans ve OldSro ekranlarını ve paket sıralarını karşılaştır. | Konum, ikon, çeviri, kilitli durum, ilerleme oranı ve hata metinleri kayıt altına alınır. |

**Sınır** — Bu inceleme kaynak karşılaştırmasıdır. Rigid’in 2DT dosya içerikleri, sunucudaki gerçek ödül satırları, SQL gövdeleri ve canlı paket kaydı doğrulanmadı. Bu yüzden piksel eşitliği, tam durum anlamları ve oyun davranışı için 1:1 sonucu verilemez. Kaynak kod, çalıştırılabilir dosya ve SQL değiştirilmedi.
## 16 Aralık 2026 test sürümü

Yukarıdaki karşılaştırma eski prototipi anlatıyor. Yeni sürümde D komutu 0x8022, istek 0x7602 ve cevaplar 0x3601, 0x3612, 0xB602. OldSro'ya özel liste isteği BYTE 0. Uzak oyuncunun spawn verisinde HwanLevel sonrasında DWORD ünvan var. İki EXE birlikte kullanılmalı.

- [SQL](../tools/TitleAchievementSystem.sql) SRO_VT_SHARD içinde TA şemasını kullanıyor. [Üretici](../tools/BuildTitleData.ps1) Media textdata dizininden 196 ünvan, 32 başarım, 62 koşul, 14 ödül, 115 seçenek kaydı üretir. Kurulum SILKROAD_R_SHARD üzerindeki CodeName128 eşleştirmesine bağlı. Beş bulunamayan canavar için on koşulun Target değeri -1.
- [Pencere](../SilkroadOnline/Client/client/Windows/CIFTitleWnd.cpp) 467×366, iki sekme, yedi satır. 48 DDJ ve üç 2DT arşive aktarıldı. CIF denetimleri kullanılıyor. Orijinal 2DT sınıfları, bağımsız iki popup, tüm çeviriler ve kaydırma davranışı birebir değil. Adlar kod adından üretildi.
- [Sunucu](../SilkroadOnline/Server/SR_GameServer/TitleAchievementManager.cpp) CharID ve oturum denetimiyle asenkron SQL kullanır. Altın, iksir, seviye, av, Battle Arena ve ödenmiş kervan yatırımı bağlı. Styria, kale zaferi ve hedef ticareti olayları bağlı değil. MagicOpt bilgisi gösterilir, karakter değerlerine uygulanmaz. Her olayda tam liste gönderimi yük testine ihtiyaç duyuyor.
- [SQL testleri](../tools/TestTitle.sql) ve [VC8 paket testleri](../tools/tests/TitlePackets.ps1) geçti. Canlı testte D, ESC, sohbet, 20 HP iksiri, seviye 70 ve üzeri ROC zaferi, ünvan 6 tak/çıkar, ikinci oyuncunun görüşüne girme ve yeniden giriş kontrol edilmeli. Test karakterlerine ödül eklenmedi.
## 16 Aralık 2026 · İkinci test sürümü

[TitleAchievementManager.cpp](../SilkroadOnline/Server/SR_GameServer/TitleAchievementManager.cpp) ChangeBonus eski anahtarı ve dirençleri kaldırıp yeni seçeneği uygular. Rigid GameServer 0x4bd670 ve yerel GItemEquip::ApplyMagicOptParam eşleştirmeleri kullanıldı. 544 ve 545 için 261/262 parametreleri yazılır, parti hasarı hesabının bunları kullandığı doğrulanmadı. [Test](../tools/tests/TitleBonus.ps1) gerçek ChangeBonus gövdesini taklit edilen parametre deposuyla çalıştırır. 115 seçenek ve 196 geçiş geçti. Oyun içi hasar ve değerler ayrıca ölçülmeli.

Kale bitişi SiegeFortressCommon.cpp QUERY_SIEGE_FINISHED dalında savaş kaydı bulunan, çevrimiçi ve kazanan loncadaki karakterlere bağlı. [TA.RecordResult](../tools/TitleAchievementSystem.sql) çağrısı için @Kind=19 Styria galibiyeti, @Kind=22 tamamlanmış hedef ticareti, @EventID kaynağın kalıcı sonuç numarası, @CharID karakter kimliği. Aynı üçlü ikinci kez ilerletmez. Üretici modüller yerel kaynakta bulunamadı. D penceresindeki Refresh veya yeniden giriş sonucu okur. [TestTitle.sql](../tools/TestTitle.sql) seviye 20 durumunu yalnız geri alınan test işleminde hazırlar.

[CIFTitleWnd](../SilkroadOnline/Client/client/Windows/CIFTitleWnd.cpp) üzerindeki Info ve Link düğmeleri 751 ve 752 kimlikli alt pencereleri açar. Ölçüler ve dokular Rigid kaynaklarından, denetimler yerel CIF ailesinden. Orijinal CNIF etkileşimleri ve görünüm birebir doğrulanmadı. ESC önce popup'ı kapatır. Yedek build/title-review/before-20261216081433. Canlı test bekliyor.

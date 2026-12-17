# Feautures v2 · 14 Aralık 2026 yeniden inceleme

## 07.24 son kontrolü

Önceki taramadan sonra [yerel uyarlamanın kurulumu](../FixReport/2026-12-14_Features_v2.md) tamamlanmış. Salt okunur kontrolde ItemChest.Attendance, RollClaim, RollReward ve RollBook mevcut. Çiçek kodu sayısı 20, 44100–44119 aralığındaki kayıt sayısı 20. Aktif Media.pk2 SHA-256 değeri de kurulum raporundaki `3F346D1527BC7F64EAA915FF0BCFAAE9D68150A2DE8882152829D358F99CFB7A` ile eşleşiyor. Aşağıdaki eski eksik kayıt tespitleri ve CSV kurulum öncesi incelemeye aittir. Dış paketin orijinal ID çakışmaları geçerlidir. Canlı kabul bekliyor.

## Aynı gün 07.04 sonrası kaynak kontrolü

İlk taramadan sonra çalışma ağacına yerel uyarlamalar eklendi. Aşağıdaki paket incelemesi harici sürüme aittir. İstemcide CNetProcessIn.cpp artık 0xB550, GameServer tarafında Object/GObjPC_MsgHandler.cpp 0x7550 için işleyici içeriyor. [ItemChest.cpp](../SilkroadOnline/Server/SR_GameServer/ItemChest.cpp) içindeki AQ_RollBook, [RollBook.sql](../SilkroadOnline/Server/ItemChest/RollBook.sql) içindeki ItemChest.RollBook yordamını çağırıyor. Bu sorguda ödül sandığa ItemChest.Deposit üzerinden aktarılıyor.

[Flowers.sql](../SilkroadOnline/Server/ItemChest/Flowers.sql) paketle çakışan kimlikleri kullanmamak için sırasıyla 44100–44119, 21650–21664, 20800–20804, 33850–33854, 1050–1054 ve 46200–46204 aralıklarını denetliyor. ZoeZoeRnd.cpp içinde IsSummonFlower koşulları mevcut. Bu değişiklikler başka bir çalışmada yapıldı.

Saat 07.04 sonrasındaki salt okunur kontrolde yerel SRO_VT_SHARD üzerinde ItemChest.RollBook, Attendance, RollClaim ve RollReward bulunmadı. Çiçek kodu sayısı ve 44100–44119 aralığındaki kayıt sayısı sıfırdı. Kodun derlenmesi ile kurulum ayrı doğrulanmalı. Bu inceleme kapsamında SQL veya PK2 kurulumu yapılmadı.

## İlk paket taraması

**Öneri:** Mevcut Item Chest uyarlamasını koru. RollBook'u önce yerel karşılığı olan ödüllerle bağla. Summon Flowers için istemci ve SQL kimliklerini birlikte yeniden eşleştir. Hazır birleşik yamayı veya paket SQL dosyalarını doğrudan uygulama.

[Dosya eşleşmeleri ve SHA-256](./2026-12-14_Feautures_v2_Yeniden_Inceleme.csv) · [Önceki inceleme](2026-12-13_Feautures_v2_Incelemesi.md) · [Yerel Item Chest](../FixReport/2026-12-13_Item_Chest_Uyarlamasi.md)

## Son incelemeden beri değişenler

`C:\Users\semih\Desktop\Feautures v2` içinde üç açılmış klasör ve bir birleşik yama var. Önceki incelemeden kalan 17 belge, kurulum/kaldırma betiği, tekil yama ve örnek kaynak dosyasının SHA-256 değerleri eşleşti. Üç tekil yama ve birleşik yama için `git apply --check` çıkış kodu 1. Örneğin istemcide CGInterface.cpp ve CAlramGuideMgrWnd.cpp Windows alt dizininde. Ayrıca projeye yerel Item Chest uygulanmış durumda.

| Paket | Klasördeki dosya | PK2 ile aynı dosya | Sonuç |
| --- | ---: | ---: | --- |
| Attendance RollBook | 154 | 130 Media | Arayüz kaynakları mevcut. Ödül ve kayıt yolu uyarlanmalı. |
| Item Chest | 101 | 71 Media | Yerel sürüm kendi SQL ve protokol sözleşmesine sahip. |
| Summon Flowers | 106 | 10 Data, 30 Media, 42 Particles | Açılmış klasör eski 142 dosyalık ZIP'ten 36 dosya daha az içeriyor. Aktif istemcide model bağımlılıkları bulundu. |

İstemcinin GFXFileManager.dll dosyasıyla BinOut/Client_Bin arşivleri okuma kipinde açıldı. Dokuz metin ekleme parçası hariç **283 paket girdisinin tamamı** içerik olarak eşleşti. RollBook ve Item Chest arasında 21 ortak yol var. Tekil arşiv yolu sayısı 262. CSV'de `same` iki dosyanın birebir eşleşmesi, `found` dış pakette karşılaştırılacak kopyası olmayan bağımlılığın arşivde bulunması anlamına gelir. Karşılaştırma oyun içinde görsel doğrulama sağlamaz.

## 1. Item Chest

- Yerel [protokol](../SilkroadOnline/ItemChestProtocol.h) ve paket aynı 0x7551 / 0xB551 çiftini kullanıyor. Yerel Purchase işlemi 4, sipariş anahtarı 16 bayt, satır uzunluğu 13 bayt. Paket cevap 4 değerini CHEST_ACK_GM_RESULT olarak tanımlıyor. Aynı opcode'lar tek başına sürümlerin birbirine bağlanmasına yeterli değil.
- [Mevcut SQL](../SilkroadOnline/Server/ItemChest/Install.sql) ve yerel SRO_VT_SHARD şemasında ItemChest.Purchase, Entry, Deposit, RequestClaim ve DeliverPending doğrulandı. Ödüller için PackageID 0, üç maliyet 0 ve sunucunun ürettiği kalıcı RequestID kullanılabilir. Yerel teslim girişte yapılıyor. Paket ise dbo._ItemChest tablosu ve ItemChestMgr kullanıyor.
- İlk kontrol Ctrl+J, uygun F10 alımı, tek kesinti, dolu çanta ve yeniden giriş sonrası tek teslim olmalı. Bu incelemede oyun açılmadı ve satın alma yapılmadı.

## 2. RollBook

Yerel şemada dbo._RefRollBook, _RefRollBook_PayItemList, _RollBook_UserRollData, _RollBook_UserEventData, _RollBook_UserClaimLog ve dbo._ItemChest yok. Paket INSTALL_ROLLBOOK_SRO_VT_SHARD.sql satır 10–18 yalnız hak talebi günlüğünü oluşturuyor. Satır 26–27 iki referans tablosunu topluca temizliyor. Satır 262–274 hak talebi kaydını ve doğrudan dbo._ItemChest yazımını içeriyor. RollBookMgr.cpp satır 539 paket yöneticisinin SendSync işlevine bağlı.

| Ödül | Referans ID | Adet | MaxStack |
| --- | ---: | ---: | ---: |
| Resurrection 100P | 3783 | 3 | 50 |
| Reverse Return | 3795 | 5 | 50 |
| Damage Increase 20P | 3767 | 3 | 50 |
| Global Chatting | 3851 | 5 | 50 |
| Silver Time Service 1D | 3878 | 1 | 1 |

Bu beş kayıt etkin, TypeID1/2 değerleri 3/3 ve adetleri ItemChest.Deposit koşullarına uyuyor. Kalan beş ITEM_DAILYLOGIN_SUMMON_FLOWER_01–05 kodu bulunmadı. Tam ödül listesiyle doğrudan kurulum uygun değil.

**Uyarlama önerisi.** Paket 0x7550 / 0xB550 mesajlarını kullanıyor. Mevcut istemci ve GameServer tarafında bu işleyiciler doğrulanmadı. Hesap, yıl, ay ve etkinlik kimliği için tekil hak kaydıyla sandık yazımını aynı işlemde tut. Tekrar denemede aynı sipariş anahtarını kullan. Yalnızca 1–5 ödülleriyle başlangıç yapılacaksa diğer etkinlikleri istemci ve sunucuda birlikte kapat. Aynı gün tekrar, ay geçişi, eşzamanlı talep, dolu sandık ve yeniden giriş sınanmalı.

## 3. Summon Flowers

Açılmış Data klasöründe yalnızca 10 BSR var. Paket README dosyası 46 Data girdisi belirtiyor. On BSR içinden okunan 21 ayrı model, animasyon, materyal, iskelet ve ses yoluna, ayrıca materyallerdeki 10 dokuya mevcut Data.pk2 üzerinden erişildi. Bir göreli doku adı materyalin bulunduğu dizinde doğrulandı. Eski ZIP'e göre eksik 36 dosyanın tamamının aynı sürüm olduğu doğrulanamadı.

| Tablo | Paket aralığı | Dolu |
| --- | --- | ---: |
| _RefObjCommon | 41800–41819 | 20/20 |
| _RefObjItem | 21333–21347 | 15/15 |
| _RefObjChar | 18891–18895 | 5/5 |
| _RefSkillGroup | 1011–1015 | 5/5 |
| _RefSkill | 33788–33792 | 5/5 |
| Tab_RefTactics | 43861–43865 | 0/5 |

İstemci Media.pk2 ana listelerindeki 9 ItemData, 9 CharacterData ve 7 SkillData dosyası okundu. Bu 25 dosyada SUMMON_FLOWER kodu bulunmadı. ItemData_45000 içinde 41800–41819 mevcut avatar eşyalarına ayrılmış. SkillData_35000 içinde 33788–33792 mevcut GM becerileriyle ve 1011–1015 gruplarıyla eşleşiyor. Bu dosya yerel arşivde okunabilir UTF-16 halinde. Paket dosya adındaki şifreleme talimatı bu sürümde doğrudan izlenmemeli.

TextData_Object içinde 15 ve TextData_Equip&Skill içinde 5 paket çeviri anahtarı zaten bulunuyor. Tam satırlar farklı. Mevcut çevirilerin üstüne toplu ekleme yapılmamalı. İncelenen effectsound.txt ve skilleffect.txt dosyalarında SUMMON_FLOWER belirteci bulunmadı.

**Uyarlama önerisi.** Kullanılabilir referansları kurulum anında tekrar kontrol et. Eşya, karakter, beceri ve grup kimliklerini tek eşleme üzerinden SQL ve istemciye uygula. Önce tek çiçek türü için görünüm, süre bitimi ve grup etkisini doğrula. Tüm türler hazır olduğunda RollBook çiçek ödüllerini aç.

## Kapsam

Yalnızca paket ve proje okuması, yama uygulanabilirlik kontrolü, salt okunur SQL sorguları ve PK2 karşılaştırması yapıldı. Harici klasör, oyun arşivleri ve veritabanı değiştirilmedi. Bu inceleme GameServer Release aktarımından ayrıdır.

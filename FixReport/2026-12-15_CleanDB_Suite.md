# Clean DB · Altı betiğin birlikte çalışması · 15 Aralık 2026

Altı dosya BinOut/Clean DB içinde güncellendi. Tam sıfırlama için [ortak çalıştırıcı](2026-12-15_CleanDB_Suite_Run.ps1) kullanılır. **Tüm adımlar birlikte çalıştırılırsa hesaplar, karakterler, eşyalar, bekleyen ItemChest teslimatları, etkin kervan kayıtları, kale sahiplikleri ve seçili günlükler silinir.** Yalnız bakım yapmak için 1 veya 2 ayrı çalıştırılabilir. Bu incelemede oyun veritabanları yalnız katalog ve veri sayımı için okundu. Canlı sıfırlama veya canlı yedekleme yapılmadı.

## Sıra ve görevler

| Sıra | Dosya | Gerekçe |
|---|---|---|
| 1 | [2 · Fortress Fix (All)](2026-12-15_CleanDB_Suite_2.sql) | Eksik etkin 1, 3, 6 kalelerini başlatır. Var olanları korur. Sahipsiz yapı veya eksik referans varsa sıfırlamadan önce durur. |
| 2 | [3 · Fortress Fix](2026-12-15_CleanDB_Suite_3.sql) | Geçici yapıları ve sahiplik bilgilerini loncalar kaldırılmadan temizler. Kirli okuma kaldırıldı. |
| 3 | [6 · SHARD](2026-12-15_CleanDB_Suite_6.sql) | Önce bağlı satırlar, ardından karakter, eşya, hesap ve lonca kayıtları. Honor bağlarını ve güncelleme tarihini temizler. |
| 4 | [1 · Honor Fix](2026-12-15_CleanDB_Suite_1.sql) | Boşalan sıralamada 1–50 arasındaki eksik yuvaları tamamlar. Toplu işlem sırasında yeniden hesaplama çağırmaz. |
| 5 | [4 · ACCOUNT](2026-12-15_CleanDB_Suite_4.sql) | SHARD ilişkilerini tekrar kontrol eder. 19 tabloyu temizler, TB_User en son gelir. |
| 6 | [5 · LOG](2026-12-15_CleanDB_Suite_5.sql) | Altı günlük tablosunu ortak işlemin son adımında temizler. |

Dosya numaraları korunmuştur. Numaraya göre elle çalıştırmak ortak geri alma sağlamaz. 4 daha önce çalıştırılırsa SHARD sahiplik kontrolü durdurur. Eski 6, ItemChest kayıtlarını bıraktığından yalnız sırayı değiştirmek de yeterli değildi.

## Düzeltmeler

- SHARD adımında ItemChest.RollClaim ve Entry, Purchase öncesine alındı. Attendance da temizlenir. CT.Payout, Investment, Convoy ve Round bağımlılık sırasına alındı. _FleaMarketNetwork, _OldTrijob, _CharInstanceWorldData, _ExchangeItem_Payment_Data, _RentItemInfo, _FlagWorld_EventParticipants ve _TrijobRanking4WEB eklendi.
- _CharQuest ve _GuildChest gibi bağımlı kayıtlar üst kayıtlardan önce temizlenir. Lonca ve ittifak döngüsü Ally1–8 sıfırlanarak çözülür. Sıfır kimlikli özel satırlar korunur. Zorla kimlik sıfırlama ve TRUNCATE kaldırıldı. FK kapatılmaz.
- _TrainingCampHonorRankUpdateDate temizlenir. _TRAINING_CAMP_STARTUP_HONOR_UPDATE_NEEDED bu tablo boşsa yeniden hesaplama ihtiyacı bildirir. Önceki satın alma makbuzları, tamamlanmış lonca bağışları, CT.Audit, ayarlar, rotalar, ödül tanımları ve sıfırlama listesi dışındaki arşivler korunur. Geçmiş kayıtlar silinen kimliklere işaret edebilir. Açık lonca bağışı, eski hesap veya bakiye bağlantısı işlemi engeller. Yeni kimlikler eski kayıtlara denk gelmesin diye sayaçlar geri alınmaz.
- 3 ve 6 tek başına çalıştırıldığında 4 ve 5 gibi onaysız önizleme yapar. Ayrı çalıştırma onayları sunucu adını da içerir. 3 için RESET_FORTRESS, 6 için RESET_ENTIRE_SHARD öneki ve iki nokta sonrasında ServerName kullanılır. 6 tek başına da kale sahipliğini sıfırlar. Toplu modda bu işi 3 yapar. Eski SSMS sekmeleri güncellenmez. Disk kopyalarını yeniden açın.
- Tek bağlantıda uygulama kilidi alınır. Yedeklerden önce ve sonra ilgili üç katalogdaki diğer kullanıcı oturumları kontrol edilir. Üç COPY_ONLY yedeği ortak bir kimlikle ayrı dosyalara yazılır ve CHECKSUM ile VERIFYONLY uygulanır. Ardından tek SERIALIZABLE dış işlem başlar. Her adım kendi tek kullanımlık oturum değerini tüketir. İç COMMIT işlemleri tek başına kalıcı olmaz. Bir hata veya beklenmeyen işlem derinliği tüm değişiklikleri geri aldırır.
- Katalog oturum denetimi dışarıdan yeni bağlantıyı kesin olarak engellemez. Yedekler ardışık alınır. Onaylı bakım öncesinde oyun servislerini ve diğer yazıcıları durdurun. Yedek dizini ve işlem günlüğü için yeterli boş alan gerekir. Üç veritabanı aynı SQL Server örneğinde olmalıdır.

## Kullanım

Aşağıdaki komutlar sırasıyla dosyaları kontrol eder, silmeden önizleme yapar ve ayrı LocalDB testini başlatır.

```powershell
& ./FixReport/2026-12-15_CleanDB_Suite_Install.ps1
& ./FixReport/2026-12-15_CleanDB_Suite_Run.ps1 -Server '.'
& ./FixReport/2026-12-15_CleanDB_Suite_Test.ps1
```

Tam sıfırlama yalnız -Approval parametresi RESET_ALL öneki, iki nokta ve önizlemede görülen tam ServerName ile birebir eşleştiğinde başlar. Bu onay tekrar kullanılabilir bir komut satırı parametresidir. Oturum içindeki adım izinleri tek kullanımlıktır. Onaylı komutu otomatik başlangıç işine kaydetmeyin. Üç yedek yolu çıktıdan saklanmalıdır. Kalıcı işlemden sonra geri dönüş için aynı kümenin üç yedeğini ayrı veritabanlarına geri yükleyip ilişkileri doğrulayın.

[Kurulum betiği](2026-12-15_CleanDB_Suite_Install.ps1) -Install ile önceki korumalı 1–6 dosyalarını build/CleanDB_Suite_20261215 altında yedekler. -Restore yalnız SQL dosyalarını bu önceki sürüme döndürür. Derleme temizliğinden önce dosya yedeklerini koruyun. BinOut Git dışındadır. Önceki ayrı kurulum betikleri bu sürümün üzerine uygulanmamalıdır.

## LocalDB sonuçları

[Test](2026-12-15_CleanDB_Suite_Test.ps1), [sentetik şemayı](2026-12-15_CleanDB_Suite_Fixture.sql) SQL Server 2025 LocalDB 17.0.4025.3 üzerinde benzersiz boş bir örnekte oluşturdu. Son turda kurulu altı dosya FixReport ile karşılaştırıldı ve ortak çalıştırıcı bu dosyaları okudu. Test şeması [envanterdeki](2026-12-15_SQL_FK_Constraint.csv) 50 ilgili FK'yi ve 18 yapı nesne tipini modeller. Tüm canlı sütunları, 96 FK'nin tamamını, üretim hacmini veya oyun sunucusunu modellemez.

| Senaryo | Sonuç |
|---|---|
| Onaysız önizleme, yanlış onay ve erken ACCOUNT | Silme olmadı. Erken ACCOUNT 56405 ile durdu. |
| Açık ikinci SHARD oturumu | 56703 ile yedek öncesinde durdu. |
| Mevcut kalede 2 tekrarlandı | Sahip, vergi ve yapılar korundu. |
| Son adımda _LogServerEvent eksik | 56402 alındı. İlk beş adımın değişiklikleri geri alındı. 94 yapı, iki Honor satırı, kullanıcı, ItemChest, CT, hesap ve mevcut LOG kaydı kontrol edildi. |
| Başarılı tam tur | 50 güvenilir FK, 50 boş Honor sırası, 3 kale, 93 kalıcı yapı, 6 ödül. Sıfır kimlikleri, CT ayarları, ödül ve makbuz örnekleri korundu. |
| Gerçek yedekten dönüş | Üç .bak, RecoveredSHARD, RecoveredACCOUNT ve RecoveredLOG adlarına geri yüklendi. Başlangıç kayıtları doğrulandı. |
| Yeni onayla ikinci tam tur | Aynı son durum kontrolleri geçti. Geçici örnek kaldırıldı. |
| Kurulum tekrarı ve dosya geri dönüşü | Ayrı klasörde altı özgün dosya SHA-256 ile eşleşti. |

## BinOut SHA-256

| No | Özet |
|---|---|
| 1 | 58A7680736F4ED68FBC3394509FE48758E9946946E110BE8170D32BCCD09107C |
| 2 | 3BA41CE96EB426AEA25734E61553A4E74F5F27786F9B8FA268BBC97BC325BBFA |
| 3 | C5F175F12E36AB29BBC46F08E85141BC2506259C2B2E65AA26AFF6F708DA13E8 |
| 4 | 68FA8FE8BEEDD333182CE243395DD6E7C70F5366AD04263B522A6448A2260539 |
| 5 | DEC843D5B776D428D3318823B4A7D706E02DA14E758D76FFA7797A82811F428D |
| 6 | 3483C89D002B3FEB306556E634FFE18EA5628C7C76A3A121DEAD5D06DBE2FFD9 |

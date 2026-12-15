# SQL tablo temizliği · 15 Aralık 2026

Yerel SQL Server'da SHAR adı bulunmadı. SHARD, LOG ve ACCOUNT çevrimiçiydi. Önceki SQL düzeltmeleri ve testleri 97db437 ile kaydedildi.

| Veritabanı | Önce | Boş | Sonra | Kaldırılan dbo tabloları |
|---|---:|---:|---:|---|
| SRO_VT_SHARD | 229 | 49 | 228 | test_item_TNET |
| SRO_VT_ACCOUNT | 49 | 30 | 46 | tmp, _BlockedUser_bak, Test_HN |
| SRO_VT_LOG | 8 | 4 | 8 | Yok |

## Karar dayanağı

[Tarama](2026-12-15_SQL_Tarama.sql) kullanıcı tablolarının bölüm satır sayılarını, FK, tetikleyici, indeks, izin ve DMV kullanım sayaçlarını denetledi. Erişilebilen çevrimiçi kataloglardan modül ve eş adlar ile SQL Agent adımlarından toplam 2479 metin okundu. Seçili isimler metin içinde de arandı. Dört tabloda katalog bağı, FK, tetikleyici, indeks veya DMV kullanımı görülmedi. msdb içindeki tmp bir alt sorgu takma adıydı. Proje kaynak ve SQL taramasında kullanım bulunmadı. Harici istemciler ve parçalı dinamik SQL tamamen dışlanamaz. DMV sayaçları sınırlı bir dönemi gösterir.

- ACCOUNT'ta 2007'de 75 saniye arayla oluşturulmuş iki boş kopya, _BlockedUser ile aynı altı alanı taşıyordu. Test_HN 2006 tarihli boş aktarım tablosuydu. Ana _BlockedUser korundu.
- SHARD'da 2009 tarihli test_item_TNET iki sütunlu test listesiydi. 29 satırın tamamı, sırası ve tekrarlarıyla [geri yükleme betiğinde](2026-12-15_SQL_Temizlik.sql) saklandı. Item_Quay_TNET farklı bir liste ve 24 satırı duruyor. _UserBalance_Nhat için harici bakiye kullanımını dışlayacak kanıt yok. _UserOld adı _HLP_RemoveForeignkey içinde geçiyor.
- LOG'da __StatisticsGoldIncrementData__ bağımlılığı var. SHARD yordamı _CalcCharWithdrawSkill_n_Mastery içinde _TempWithdraw veritabanı belirtilmeden kullanılıyor. Bu ifade LOG tablosuna doğrudan bağlandığını kanıtlamıyor. İsim çözümlemesi ayrıca incelenmeli. Kalan boş olay günlükleri korundu.

## Uygulama ve test

İlk Check derlemesindeki SQL 468 ve 457 hataları metin yerine sayısal mod kullanılarak giderildi. Check ile silme ve yeniden oluşturma geri alındı. Sırasıyla tmp, Test_HN, _BlockedUser_bak ve test_item_TNET sayıları 0, 0, 0, 29 olarak doğrulandı. Apply tek işlemde tamamlandı. Hedef isimler üç katalogda da yok. SHARD bölge bağları 54 kaldı.

Restore ayrıca dış işlem içinde çalıştırıldı. 29 id ve eşya kodu ikili karşılaştırmayı geçti. ACCOUNT sütun sayıları 6, 8, 6 ve iki özgün public SELECT izni doğrulandı. Dış ROLLBACK sonrasında dört OBJECT_ID NULL ve işlem sayısı 0 çıktı. Tam veritabanı yedeği alınmadı. Geri yükleme yeni nesne kimlikleri üretir. Apply özgün kimliklere bağlıdır.

Gerekirse yalnızca dört tabloyu proje kökünden birlikte geri yüklemek için aşağıdaki komut kullanılır. Önce iki eski public SELECT iznini gözden geçirin.

```powershell
sqlcmd -S . -E -b -f 65001 -i FixReport/2026-12-15_SQL_Temizlik.sql -v Mode=Restore
```

SQL dışı derleme veya canlı oyun testi yapılmadı. Hesap engelleme, eşya teslimi ve beceri iadesi akışlarında SQL hataları izlenmeli.

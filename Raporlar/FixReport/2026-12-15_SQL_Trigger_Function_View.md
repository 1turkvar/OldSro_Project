# Trigger, function ve view incelemesi · 15 Aralık 2026

Yerel SQL Server'da bir geçersiz görünüm kaldırıldı. Tetikleyici veya fonksiyon silinmedi. [Başlangıç envanteri](2026-12-15_SQL_Trigger_Function_View.csv) nesne bazında izinleri, bağımlılıkları, kaynak eşleşmelerini ve özgün SHA-256 özetlerini içerir.

| Katalog | Tetikleyici | Fonksiyon | Görünüm önce → sonra | Son toplam |
|---|---:|---:|---:|---:|
| SRO_VT_ACCOUNT | 1 | 8 | 1 → 0 | 9 |
| SRO_VT_SHARD | 0 | 10 | 2 → 2 | 12 |
| SRO_VT_LOG | 0 | 0 | 0 → 0 | 0 |

## Kaldırılan görünüm

SRO_VT_ACCOUNT.dbo.VIEW1, yalnız 23 Mart 2008 için SK_PackageItemSaleLog satırlarını topluyor. Tanımın 4. satırında başvurulan dbo.SK_PackageItem mevcut değildi. SELECT TOP (0) aşamasında SQL Server 208 ve 4413 hatalarını verdi. Gelen katalog bağı, kaynak, ikili, eş ad, iş adımı veya plan kılavuzu eşleşmesi bulunmadı. public SELECT izni vardı. Bu izin tek başına aktif kullanım kanıtı sayılmadı. dbo.SK_PackageItemSaleLog nesnesi 1406628054 kimliğiyle korundu.

## Korunan nesneler

- ACCOUNT.dbo.trgPaygate_Trans_Log etkin bir AFTER INSERT tetikleyicisi. tb_paygate_trans üzerinde otomatik çalışır. inserted ve tb_partnerInfo kullanıyor. [Kurulum tanımı](../SilkroadOnline/Server/PaymentTriggers/Account.sql) ve [test betiği](../SilkroadOnline/Server/PaymentTriggers/Test.ps1) mevcut. Bu incelemede ödeme işlemi başlatılmadı.
- CGI.checkAuthUserPass ve CGI.checkAuthUserPass1 farklı hesap tablolarına bakıyor. İlkini CGI_WebRefundSilk ve CGI_SubtractSilk_VAS kullanıyor. İkincisinin harici çağrısı doğrulanamadı. getSilkGift, getSilkOwn ve getSilkPoint ayrı bakiye sütunları döndürüyor. getUserJID ile getSilkOwn dört ödeme yordamına bağlı.
- dbo.make_ip ve dbo.split_ip ters yönlü dönüşüm yapıyor. 192.0.2.255 için gidiş dönüş testi aynı adresi verdi. Doğrudan SQL istemcilerinin kullanımı bilinmiyor.
- SHARD'da FN_ItemDropCommandFromString ve FN_ItemGroupTypeFromString, _InsertRefCustomizingReservedItemDropForMonster tarafından kullanılıyor. Boolean, Weapon, Param1, Race, SkillActivity ve SkillMastery dönüştürücülerinin çağıranı _InsertRefSkill.
- CalcWithdrwaGold_Skill_n_Mastery özgün yazımıyla SHARD'da iki, LOG'da bir yordam tarafından kullanılıyor. LOG nesne sayısı sıfır olsa da bu çapraz bağımlılık korunmalı.
- _CharacterCOS için _GetEngagedCOSID ve SR_ShardManager.exe eşleşti. _GoriChoices için _GoriExchange, _GoriStack ve SR_GameServer.exe eşleşti. TimItemOnChar için gelen çağrı görülmedi. Envanter, karakter, eşya ve referans tablolarını birleştiren geçerli rapor görünümü public SELECT izni taşıyor. Harici raporlama ihtimali nedeniyle korundu.

## Denetim ve sonuç

[Katalog taraması](2026-12-15_SQL_Trigger_Function_View_Tarama.sql) kullanıcı nesnelerini ve veritabanı düzeyindeki DDL tetikleyicilerini kapsıyor. Üç katalogda DDL tetikleyicisi yok. Nesne başlığı, yorum ve boşluklar normalleştirilerek yapılan aynı katalog içi karşılaştırmada eş gövde bulunmadı. Diğer veritabanlarından gelen bağlar, modül metinleri, eş adlar, üç Agent adımı, 4223 proje dosyası ve 19 sunucu ikilisi tarandı. Metin eşleşmeleri yürütme sayısı değildir. Query Store üç DB'de kapalı. Parçalı dinamik SQL ve dış istemciler tamamen gözlenemiyor.

Check işlemi, kaldırma ve yeniden oluşturma sonrasında geri alındı. Apply tek görünümü kaldırdı. Probe gerçek geri yükleme dalını çalıştırıp geri aldı. Üç sütunun adı, tipi ve null kabulü, iki SET ayarı, özgün tanım özeti, public SELECT ve MS_DiagramPane1 ile MS_DiagramPaneCount doğrulandı. Son kontrolde VIEW1 ve yardımcı nesne yoktu. Kalan 21 nesnenin kimliği, tanım özeti, ANSI_NULLS ve QUOTED_IDENTIFIER ayarları ile tetikleyicinin etkinliği değişmedi. sys.dm_sql_referenced_entities sorgusu bu nesnelerde tamamlandı. SHARD görünümlerinin TOP (0) kontrolleri geçti.

## Geri yükleme

[SQL betiği](2026-12-15_SQL_Trigger_Function_View.sql) özgün tanımı ve tasarım metnini satır sonlarını koruyacak şekilde UTF-16LE hex olarak içerir. Proje kökünde aşağıdaki komut yalnızca eski görünümün geri getirilmesi gerektiğinde kullanılmalı.

```powershell
sqlcmd -S . -E -b -f 65001 -i FixReport/2026-12-15_SQL_Trigger_Function_View.sql -v Mode=Restore
```

**Restore, eski ve çalışmayan görünümü public SELECT izniyle geri getirir.** Kaynak tablo eksik olduğundan betik işlem içinde aynı adla sıfır satırlık bir yardımcı görünüm oluşturur, VIEW1 tanımını bağlar ve yardımcı görünümü işlem bitmeden kaldırır. Mevcut bir kaynak nesnesinin üzerine yazmaz. Yeni nesne kimliği atanır. Eksik kaynak verileri geri gelmez. Tam DB yedeği alınmadı. C++ değişikliği veya canlı oyun testi yapılmadı. Harici raporlama araçlarında VIEW1 başvuruları izlenmeli.

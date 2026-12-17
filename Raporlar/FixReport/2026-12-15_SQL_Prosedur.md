# Stored procedure incelemesi · 15 Aralık 2026

Yerel SQL Server üzerinde altı yordam tek işlemde kaldırıldı. [453 satırlık başlangıç envanteri](2026-12-15_SQL_Prosedur.csv) ile [kontrol, uygulama ve geri yükleme kodu](2026-12-15_SQL_Prosedur.sql) bu rapora eşlik ediyor.

| Veritabanı | Önce | Proje dosyalarında adı geçen | Gelen katalog bağı olan | Kaldırılan | Sonra |
|---|---:|---:|---:|---:|---:|
| SRO_VT_ACCOUNT | 65 | 29 | 6 | 1 | 64 |
| SRO_VT_LOG | 15 | 5 | 4 | 0 | 15 |
| SRO_VT_SHARD | 373 | 209 | 77 | 5 | 368 |

## Silme kararları

Altı hedefte dışarıdan gelen katalog bağı, doğrulanmış modül çağrısı, SQL Agent adımı, kaynak kullanımı, önbellekte yürütme, özel nesne izni, imza veya genişletilmiş özellik bulunmadı. Hedeflere ait giden çağrılar ve tablolar korundu.

| Veritabanı | Kaldırılan | Dayanak |
|---|---|---|
| ACCOUNT | dbo._GetSilkDataForGameServer_bak | dbo._GetSilkDataForGameServer ile aynı normalleştirilmiş gövde. CertificationServer ve SHARD asıl adı kullanıyor. |
| SHARD | dbo._GET_REMAIN_SILK_bak | dbo._GET_REMAIN_SILK ile aynı normalleştirilmiş gövde. ACCOUNT ana yordamını çağırıyor. |
| SHARD | dbo._ReportCharLastLogout | dbo._QueryStatics_CharLastLogout ile aynı parametreler ve gövde. [AQStatementJobs.cpp satır 58](../SilkroadOnline/Server/SR_ShardManager/AQStatementJobs.cpp#L58) ve SR_ShardManager.exe ikinci adı kullanıyor. Diğer iki shard kataloğundaki ilk ad yalnızca kendi CREATE başlığında geçiyor. |
| SHARD | nhatnh.SP_Test | _Inventory üzerinden ilk 10 satırı okuyan test sorgusu. |
| SHARD | nhatnh.NHAT_TEST | 14–45 aralığında boş envanter yuvası arayan test yordamı. |
| SHARD | nhatnh._InsertRefItem_Nhat_Test | Deneme eşya ekleme kodu. _FindRefObjCommonID, _InsertRefObjCommon ve iki referans tablosuna giden bağları var. Ana _InsertRefItem korundu. |

## Korunanlar ve sınırlar

- Aynı DB içinde ad, yorum ve gereksiz boşluklar çıkarılarak, metin sabitleri korunarak beş gövde çifti bulundu. İki Silk yedeğinin ANSI_NULLS ve QUOTED_IDENTIFIER değerleri asıllarından farklı. Gövde benzerliği tek başına davranış eşitliği kanıtlamıyor.
- ACCOUNT üzerinde pg_ChangePassL1 ile pg_AdminChangePassL1 ve pg_ResetPassL1 ile sp_ChangePassword1 eşleşti. Yönetim ve web istemcilerinin hangi adı kullandığı doğrulanamadı. İkinci çiftin ANSI_NULLS ayarı da farklı. Dört giriş korundu.
- LOG üzerinde eşleşen çift yok. _LogEventItem_Copy_dwData_To_Gold işlem türlerine göre _Update_LogEventItem çağıran bakım yordamı. Silinmedi.
- SHARD üzerinde _FillTestClientData, _ExchangeTestClientData çağırıyor. nhatnh altındaki iki _STRG_BUY_CASHITEM yordamı eşya yazıyor ve ayrı parametreleri var. Dış kullanım bilinmiyor.
- Çevrimiçi yerel kataloglarda metin ve sys.sql_expression_dependencies, eş adlar, kuyruklar, üç Agent adımı, 4218 proje dosyası ve adaylar için 19 sunucu ikilisi tarandı. Metin sütunu diğer DB'lerde aynı adı taşıyan tanımları da içerir. Kaynak eşleşmeleri çağrı sayısı değildir. Query Store üç DB'de kapalı. NA önbellek satırı bulunmadığını gösterir. Dış uygulamalar, parçalı dinamik SQL ve dönemsel işler kesin dışlanamaz.

## Doğrulama ve geri dönüş

İlk provada _ReportCharLastLogout için QUOTED_IDENTIFIER farkı yakalandı ve işlem geri alındı. Her tanım için ayar iç sorguda ayrıca uygulandı. NHAT_TEST adının _InsertRefItem_Nhat_Test içinde yanlış eşleşmesi tam ad kontrolüyle giderildi. Son Check ve Apply geçti. Restore ayrıca COMMIT yerine ROLLBACK kullanılan kopyada geçti. Altı CREATE tanımının şema adı eklenmiş biçiminin SHA-256 değerleri ve iki SET ayarı doğrulandı. Son sorguda diğer 447 yordamın kimlikleri, tanım özetleri ve iki SET ayarı başlangıçla eşleşti.

Geri dönüş gerekirse proje kökünden yalnızca aşağıdaki komutu çalıştırın.

```powershell
sqlcmd -S . -E -b -f 65001 -i FixReport/2026-12-15_SQL_Prosedur.sql -v Mode=Restore
```

Altı tanım Türkçe ve Korece metinlerde kodlama kaybını önlemek için UTF-16LE hex olarak betiğe gömülü. Restore yeni nesne kimlikleri üretir. Aynı isim varsa işlem durur ve geri alınır. Check ve Apply özgün kimlikleri gerektirir. Tam DB yedeği alınmadı. C++ değişikliği yok. Canlı oyunda Silk bakiyesi, ShardManager çıkış raporu ve dış yönetim araçlarında SQL 2812 hatası izlenmeli.

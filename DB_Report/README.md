# OldSro SQL Server incelemesi

14 Aralık 2026 · Yerel SQL Server 16.0.1230.4 · Katalog 08:21 · Oyun verisi sayımları 08:23 · 14 veritabanı

**İlk iki düzeltme** eski Silk satın alma çağrılarının işlem bütünlüğü ve hızlı çubuk kayıtlarının 120. yuvaya tamamlanması. Her ikisinde de mevcut SQL ile sunucu kodu arasında doğrudan uyumsuzluk var. Canlı para veya eşya kaybı tespit edilmiş değil.

[Filtrelenebilir nesne envanteri](Envanter.csv) · [SQL hata ve uyarıları](Baglama.md) · [Fazlalık adayları](Fazlaliklar.md) · [349 yabancı anahtar testi](FK.csv)

## Kapsam

1171 tablo, 1616 saklı prosedür ve 8 tetikleyici. Toplam **2795** ayrı nesne. Her satırda nesnenin en yüksek önceliği sayıldı. Bağlantılar veritabanı ve türe özel incelemeleri açar.

| Veritabanı | Tablo | SP | TR | P1 | P2 | P3 | İzle | Ayrıntılar |
|---|---:|---:|---:|---:|---:|---:|---:|---|
| master | 0 | 1 | 0 | 0 | 0 | 1 | 0 | [Prosedür (1)](master_P.md) |
| tempdb | 0 | 0 | 0 | 0 | 0 | 0 | 0 | — |
| model | 0 | 0 | 0 | 0 | 0 | 0 | 0 | — |
| msdb | 0 | 0 | 0 | 0 | 0 | 0 | 0 | — |
| DWDiagnostics | 12 | 3 | 0 | 0 | 1 | 11 | 3 | [Tablo (12)](DWDiagnostics_U.md) · [Prosedür (3)](DWDiagnostics_P.md) |
| DWConfiguration | 8 | 3 | 0 | 0 | 0 | 1 | 10 | [Tablo (8)](DWConfiguration_U.md) · [Prosedür (3)](DWConfiguration_P.md) |
| DWQueue | 2 | 13 | 0 | 0 | 0 | 5 | 10 | [Tablo (2)](DWQueue_U.md) · [Prosedür (13)](DWQueue_P.md) |
| PYS_WebFormDB | 63 | 0 | 0 | 0 | 1 | 28 | 34 | [Tablo (63)](PYS_WebFormDB_U.md) |
| SRO_CERTIFICATION | 9 | 12 | 0 | 0 | 0 | 13 | 8 | [Tablo (9)](SRO_CERTIFICATION_U.md) · [Prosedür (12)](SRO_CERTIFICATION_P.md) |
| SRO_VT_ACCOUNT | 51 | 65 | 1 | 2 | 10 | 76 | 29 | [Tablo (51)](SRO_VT_ACCOUNT_U.md) · [Prosedür (65)](SRO_VT_ACCOUNT_P.md) · [Tetikleyici (1)](SRO_VT_ACCOUNT_TR.md) |
| SRO_VT_LOG | 8 | 15 | 0 | 0 | 0 | 16 | 7 | [Tablo (8)](SRO_VT_LOG_U.md) · [Prosedür (15)](SRO_VT_LOG_P.md) |
| SRO_VT_SHARD | 227 | 370 | 0 | 5 | 46 | 374 | 172 | [Tablo (227)](SRO_VT_SHARD_U.md) · [Prosedür (370)](SRO_VT_SHARD_P.md) |
| SR_R_Shard1 | 331 | 505 | 0 | 0 | 88 | 536 | 212 | [Tablo (331)](SR_R_Shard1_U.md) · [Prosedür (505)](SR_R_Shard1_P.md) |
| SILKROAD_R_SHARD | 460 | 629 | 7 | 0 | 95 | 749 | 252 | [Tablo (460)](SILKROAD_R_SHARD_U.md) · [Prosedür (629)](SILKROAD_R_SHARD_P.md) · [Tetikleyici (7)](SILKROAD_R_SHARD_TR.md) |
| **Toplam** | 1171 | 1616 | 8 | 7 | 241 | 1810 | 737 | |

P1 ödeme, veri bütünlüğü veya doğrudan uygulama yolu nedeniyle önce incelenmeli. P2 bağlama, kısıt veya işleyiş riski. P3 ölçüm ve bakım adayı. İzle, taranan kurallarda ek bulgu çıkmadığı anlamına gelir. Öncelik hata sayısı değildir.

## P1 kanıt dizini

- [`SRO_VT_ACCOUNT.dbo._ConsumeSilkByGameServer`](SRO_VT_ACCOUNT_P.md#o414624520) — L77–153 · Farklı bakiye türleri ayrı yazılıyor. Çağıran işlem açmazsa kısmi tahsilat riski var. İki eski çağrı imzayı karşılamıyor.
- [`SRO_VT_ACCOUNT.dbo.trgPaygate_Trans_Log`](SRO_VT_ACCOUNT_TR.md#o523148909) — L6 · inserted tek değişken grubuna indirgeniyor. Çoklu ödeme eksik işlenebilir. Hesap bazında sırala, bakiye ve hareketleri tek işlemde topluca güncelle.
- [`SRO_VT_SHARD.dbo._ClientConfig`](SRO_VT_SHARD_U.md#o743673697) — ConfigType 1 için 51 satır var. 51–120 aralığı boş. Ana rapordaki geçişi uygula.
- [`SRO_VT_SHARD.dbo._AddNewClientConfig`](SRO_VT_SHARD_P.md#o985158655) — L11 · 51 sınırı 120. yuvayı dışlıyor. Mevcut kayıtları da tamamla.
- [`SRO_VT_SHARD.dbo._GetEngagedCOSID`](SRO_VT_SHARD_P.md#o2002106173) — ShardManager hedef 4 çağrısında olmayan EngagedCOS alanını okuyor. Etkin COS kaynağını oyun oturumuyla doğrula.
- [`SRO_VT_SHARD.dbo._STRG_BUY_CASHITEM_EQUIP_NORMAL`](SRO_VT_SHARD_P.md#o1385160080) — L61 · Sekiz zorunlu parametreden dördü gönderiliyor. Eşya onayı ödemeden önce. Ana rapordaki atomik işlem testini uygula.
- [`SRO_VT_SHARD.dbo._STRG_BUY_CASHITEM_EXP`](SRO_VT_SHARD_P.md#o1401160137) — L60 · Sekiz zorunlu parametreden dördü gönderiliyor. Eşya onayı ödemeden önce. Ana rapordaki atomik işlem testini uygula.

## Düzeltme sırası ve kabul testleri

### 1. Silk ödemesi ile eşya teslimi

GameServer tarafında `SilkroadOnline/Server/SR_GameServer/AsyncQuery_Storage.cpp` L1337 ve L1357 iki eski satın alma prosedürünü çağırıyor. SHARD tarafında `_STRG_BUY_CASHITEM_EXP` L57/60 ve `_STRG_BUY_CASHITEM_EQUIP_NORMAL` L58/61 sırasıyla COMMIT ve ödeme çağrısı. ACCOUNT tarafındaki `_ConsumeSilkByGameServer` sekiz parametreli. İlk dört argümandan sonra zorunlu `@ShardID`, `@CharID`, `@PackageItemID`, `@IP` eksik. Kaynak tanımı ve sys.parameters sayısı eşleşti. İşlem dışarıdan sarılmadığında telafi amaçlı silme başarısızlık veya bağlantı kesilmesi durumunda atomiklik sağlamaz.

- Önce gerçek paket ve oturum bilgilerinin kaynağını doğrula. Çağrı imzalarını birlikte güncelle. Ödeme ile eşya yazımını tek işlemde tut. Bakiye türlerini birlikte denetle. Hata dönüşü ve SQL istisnası için aynı geri alma yolunu kullan. Tekrar isteklerini kalıcı işlem kimliğiyle ayır.
- Karşılaştırma için `ItemChest.Deposit` L63–79 sekiz argümanı işlem içinde gönderiyor. Bu prosedür eski satın alma yolundan ayrı. `_UPDATE_COST` L77 de sekiz değer gönderiyor.
- İzole kopyada yetersiz bakiye, ikinci bakiye türünde hata, iki eşzamanlı istek ve yanıt kaybı sonrası tekrar denenmeli. Başarıda tek tahsilat ve tek teslim, hatada iki tarafta da sıfır değişiklik beklenir.

### 2. Hızlı çubuk kalıcılığı

`dbo._AddNewChar` → `dbo._AddNewClientConfig` → `dbo._ClientConfig`. Üst sınır 51 ve karşılaştırma CNT &lt; 51. Silinmemiş pozitif kimlikli 1 karakterin 1 tanesinde 0–120 dizisi eksik. ConfigType 1 toplam 51 kayıt, gözlenen aralık 0–50. 51–120 içinde 0 kayıt var. `_RefDummySlot` 0–120 arasında 121 ayrı değer içeriyor.

`SilkroadOnline/Client/client/Windows/CIFExtQuickSlotSecond.cpp` L62 son grubu 81'den başlatıyor. `SilkroadOnline/Server/SR_GameServer/PCClientConfig.cpp` L94–106 listeyi SQL kayıtlarından oluşturuyor, L266–279 liste boyutuna eşit veya daha büyük sıra numarasını reddediyor.

Yeni karakter üst sınırını 121 yap. Sıfırıncı kaydı koru. Mevcut karakterler için yalnızca eksik ConfigType 1 satırlarını ekle. Sıralı yüklemeyi kontrol et. Geçişi iki kez çalıştırınca ilave kayıt oluşmamalı. 41, 51, 81 ve 120 için kayıt, çıkış ve yeniden giriş kontrolü yap.

### 3. Çok satırlı tetikleyiciler

`SRO_VT_ACCOUNT.dbo.trgPaygate_Trans_Log` L6 birden fazla inserted satırını tek değişken grubuna atıyor. Sonraki yazımlar yalnızca seçilen hareketi işliyor. Bakiye ayrıca okunup güncellendiğinden eşzamanlı işlemlerde önceki ve sonraki bakiye günlüğünü de karşılaştır. İncelemede tb_paygate_trans boştu. Geçmiş kayıp sonucuna varılamaz.

Aynı hesapta iki hareket ve farklı hesaplarda birer hareketi tek INSERT ile dene. Her hareketin öncesi ve sonrası deterministik sırada hesaplanmalı. Hesap başına toplam net değişim hareket toplamına eşit olmalı. R sürümündeki yedi UPDATE tetikleyicisi için tek ifadede eşiği geçen iki kayıt ve geçmeyen bir kayıt kullan. Tam iki günlük satırı beklenir. Yerel SRO_VT_SHARD üzerinde bu yedi tetikleyici yok.

### 4. COS ve yönetim araçları

`SilkroadOnline/Server/SR_ShardManager/AQCharDataQueries.cpp` L197–202 hedef 4 için `AQDBLoaders.cpp` L92–94 üzerinden `_GetEngagedCOSID` çağırıyor. L11'deki `_Char.EngagedCOS` mevcut değil. SQL 207 doğrulandı. `_ClearAllStaleCharacters` L79 da aynı sütuna başvuruyor. Etkin peti güvenilir oturum kaynağıyla eşleştir. Rastgele ilk peti seçme. Petsiz, tek etkin ve birden fazla sahip olunan pet durumlarını ayrı dene.

`_FindRefShopTab` L7 TabID bekliyor, mevcut tabloda ID var. `_InsertQuotation` L23 için _RefShop.NPCID yok. Tabloya eski sütunları geri eklemeden önce güncel mağaza ilişkilerini doğrula. `_InsertRefItem` L220 ve diğer 213 hatalarında hedef liste ve değerleri canlı şemayla eşleştir.

### 5. Harmanlama ve bağımlılıklar

Sunucu Turkish_CI_AS, SRO_VT_SHARD SQL_Latin1_General_CP1_CI_AS. Doğrudan karşılaştırmada I/i ilkinde farklı, ikincisinde eşit. `_SMC_EDIT_ITEM` L37 @ItemID bildiriyor, L81 @itemID kullanıyor. Doğrudan SHARD oturumunda da SQL 137 alındı. `_SMC_ADD_ITEM` L44 ve L256 benzer. Önce değişkenleri bildirimleriyle birebir eşleştir. Her 137 için nedeni ayrı doğrula. Sunucu harmanlamasını topluca değiştirme.

## SQL denetim özeti

- 69 modülde belirli bağlama hatası raporlandı. SQL 137 değişken 43, 207 sütun 12, 213 değer listesi 12, 8101 kimlik 1, 1018 ipucu 1. Ayrıca 102 modülde yalnızca 2020 uyarısı var. Bu tek başına çalışma hatasını kanıtlamaz. SQL Server ilk bildirimi esas alındı.
- SRO_VT_SHARD içinde 24 belirli hata ve 16 eksik bağımlılık uyarısı var. 68 modül tüm veritabanları genelinde yerelde görünmeyen veritabanı adlarına başvuruyor. Örneğin Log_DB ve SILKROAD_DESIGN. R sürümü, DW ve web veritabanları OldSro canlı çağrısı sayılmadı.
- 349 FK için NULL içermeyen çocuk anahtarlar üst kayıtla karşılaştırıldı. **Yetim satır bulunmadı.** 47 FK ve bir CHECK güven veya etkinlik bakımından işaretli. SILKROAD_R_SHARD.dbo._RefRentItem üzerinde 1, 2, 3 dışında RentType sayısı sıfır. Uygun bakım penceresinde doğrulamayı tekrar çalıştırıp güven işaretini geri kazandırmayı değerlendir.
- 510 tabloda PK yok, 426 tablo boş. 179 FK için öncü sütunları karşılayan filtresiz indeks tespit edilmedi. Tümü için otomatik indeks ekleme. Önce sık sorguların planını ve yazma maliyetini karşılaştır.
- 17 grup içinde 41 prosedür eşleşti. Örneğin _GET_REMAIN_SILK ve _GET_REMAIN_SILK_bak. SR_R_Shard1.dbo._RefShopObject için iki benzer tekil indeks var. Otomatik silme önerilmiyor.

## Oyun verisi üzerinde salt okunur sayımlar

| Ölçüm | Sonuç |
|---|---:|
| _Inventory içinde _Items karşılığı olmayan pozitif eşya | 0 |
| Envanter, avatar, bağlı depo, kişisel ve lonca deposunda birden çok konumda görünen pozitif ItemID | 0 |
| _Items içinde _RefObjCommon karşılığı olmayan pozitif eşya | 0 |
| Karakteri olmayan pozitif _Inventory / _User bağlantısı | 0 / 0 |
| ItemChest.Entry içinde satın alma kaydı eksik | 0 |
| Teslim tarihi olup alıcı veya eşya eksik ya da bekleme alanı dolu | 0 |
| Bekleyen ItemChest teslimi | 5 |
| Negatif satın alma bedeli / negatif SK_Silk bakiyesi olan satır | 0 / 0 |

Bekleyen beş teslim tek başına arıza kanıtı değildir. Teslim sonrası aynı istek kimliklerini tekrar karşılaştır. Bu inceleme sırasında oyun işlemi yapılmadı.

## Yöntem ve sınırlar

- sys.all_objects ve sys.triggers çıktısındaki kullanıcı nesneleri sys.objects sayımlarıyla karşılaştırıldı. Microsoft sistem nesneleri kapsam dışında. Veritabanı DDL ve sunucu tetikleyicisi bulunmadı. Prosedür ve tetikleyici tanımlarının tümü okunabildi.
- sys.sql_modules üzerinde yorumları ve sabit metinleri ayıran statik tarama, sys.sql_expression_dependencies ve her modül için sys.dm_sql_referenced_entities kullanıldı. Modüller çalıştırılmadı. Derin çağrı incelemesi öncelikli yollarla sınırlı. DML sayıları anahtar sözcük sıklığıdır. Dinamik SQL, tetikleyici başlıkları ve iç içe yorumlar sonucu etkileyebilir. Statik başvuranlar uygulama çağrılarını kapsamaz.
- Satır sayısı ve kullanılan KiB sys.dm_db_partition_stats tahmini. İndeks O/Y, sys.dm_db_index_usage_stats okuma ve güncelleme sayaçları. Soru işareti kayıt yok anlamında. SQL başlangıcı 2026-12-13T06:45:52. Sayaçlar temizlenebilir. Katalog ve sayımlar ayrı sorgularla alındı, tek anlık görüntü garantisi yok.
- Salt okunur inceleme. Şema, veri, indeks, prosedür, tetikleyici ve oyun dosyaları değiştirilmedi. Her nesne için statik kontrol yapıldı. Canlı işlem, yük, kesinti ve eşzamanlılık testleri yapılmadı. Rapor ham hesap verisi veya modül gövdesi içermez.

# Dış anahtarlar ve veri bütünlüğü · 15 Aralık 2026

SHARD'da altı etkin dış anahtarın mevcut satırları doğrulandı. Bir mükerrer UNIQUE kısıtı kaldırıldı. Veri satırı silinmedi veya güncellenmedi. ACCOUNT ve LOG yalnızca okundu.

| Veritabanı | FK | PK | UNIQUE önce → sonra | CHECK | DEFAULT | Toplam önce → sonra |
|---|---:|---:|---:|---:|---:|---:|
| SRO_VT_SHARD | 96 | 148 | 24 → 23 | 25 | 428 | 721 → 720 |
| SRO_VT_ACCOUNT | 0 | 25 | 0 | 0 | 25 | 50 |
| SRO_VT_LOG | 0 | 2 | 0 | 0 | 4 | 6 |
| Toplam | 96 | 175 | 24 → 23 | 25 | 457 | 777 → 776 |

[Başlangıç ve sonuç envanterindeki](2026-12-15_SQL_FK_Constraint.csv) 779 satır, 777 kısıt ile ayrıca denetlenen iki bağımsız tekil indeksi içerir. UX satırlarında oid, tablo içindeki indeks kimliğinin negatifidir. DEFAULT satırlarında violations uygulanmaz. Kaldırılan kısıtın afterId alanı NA, afterName değeri korunan indeksin adıdır.

## Uygulanan değişiklikler

dbo._RefRewardPolicyToSellPackageItem üzerinde PK__RefRewardPolicyToSellPackageItem anahtarı (RefPackageItemCodeName, FourCC, Country) birleşimini zaten tekil tutuyor. IX__RefRewardPolicyToSellPackageItem kısıtı aynı üç sütunu (Country, RefPackageItemCodeName, FourCC) sırasıyla yeniden denetliyordu. Hiçbir FK bu UNIQUE anahtarına bağlı değildi. Tam metin bağı, genişletilmiş özellik, plan kılavuzu, zorlanmış plan ve adı kullanan SQL modülü veya Agent adımı bulunmadı. Proje kaynak taraması ve 19 sunucu ikilisinde isim eşleşmesi yoktu.

İndekste dört kullanıcı taraması görüldü. Country ayrıca _RefShopObject.ID dış anahtarının çocuk sütunu. Bu erişim yolunu korumak için aynı ad, sıra, PRIMARY dosya grubu ve FILLFACTOR 90 ile normal nonclustered indeks oluşturuldu. PK yerinde kaldı. İndeks sayısı azalmadı. Harici araçlar UNIQUE üst verisine bağlıysa veya bu sırayla yeni FK oluşturulacaksa yeniden değerlendirilmesi gerekir. Hız artışı ölçülmedi.

Aşağıdaki FK'ler yeni yazmaları denetliyordu. SQL Server eski satırları doğrulanmış saymıyordu. WITH CHECK CHECK CONSTRAINT işlemi her birini taradı ve is_not_trusted değerini 1'den 0'a çevirdi.

| Dış anahtar | Kaynak → hedef |
|---|---|
| FK__GuildChest_Guild | _GuildChest.GuildID → _Guild.ID |
| FK__CharTrijob__Char | _CharTrijob.CharID → _Char.CharID |
| FK__SiegeFortressRequest__Guild | _SiegeFortressRequest.GuildID → _Guild.ID |
| FK__TrainingCampMember__TrainingCamp | _TrainingCampMember.CampID → _TrainingCamp.ID |
| FK__TrainingCampMember__Char | _TrainingCampMember.CharID → _Char.CharID |
| FK__TrainingCampSubMentorHonorPoint__Char | _TrainingCampSubMentorHonorPoint.CharID → _Char.CharID |

## Kanıt ve kapsam

- [Katalog taraması](2026-12-15_SQL_FK_Constraint_Tarama.sql) öncesinde ve sonrasında 96 FK üzerinde sıralı sütun eşlemesi ve NOT EXISTS ile sıfır yetim kayıt bulundu. 99 sütun çifti içinde CT.Payout, ItemChest.Entry ve ItemChest.RollClaim birleşik anahtar kullanıyor. Herhangi bir bileşeni NULL olan satırlar SQL Server FK davranışına göre hariç tutuldu. FK karşılaştırmasında hedef, silme ve güncelleme eylemleri ile replikasyon ayarları dikkate alındı. Mükerrer FK yoktu.
- PK, UQ ve bağımsız tekil indekslerin sütun gruplarında yinelenen kayıt bulunmadı. 25 CHECK ifadesinde ihlal yoktu. 457 DEFAULT tanımı bağlı oldukları tablo ve sütunla karşılaştırıldı. Aynı varsayılan değerin farklı sütunlarda bulunması silme gerekçesi sayılmadı. Son kontrolde devre dışı veya güvenilmeyen kısıt yoktu.
- [Ek sorgular](2026-12-15_SQL_FK_Constraint_Iliski.sql) ile üç katalogda DBCC CHECKCONSTRAINTS ihlal döndürmedi. [23 mantıksal ilişkide](2026-12-15_SQL_FK_Constraint_Iliski.csv) pozitif kimlikler için eşleşmeyen kayıt çıkmadı. Sıfır ve negatif özel değerler bu ek kontrolden hariç. Altı depolama tablosunda aynı pozitif ItemID birden fazla yuvada görünmedi. LOG geçmişi ileride silinen karakterlere işaret edebileceğinden yeni FK eklenmedi.
- İlk ve son ölçüm arasında dbo._SiegeFortress yeniden oluşturulmuş görünüyor. SQL Server oluşturma zamanı 22.50.07. Yedi DEFAULT ve bir PK adı ile kimlikleri değişti. Sütunları ve varsayılan ifadeleri aynıydı. EXTERNAL_RECREATE satırları bu farkı gösterir. Nedeni belirlenmedi. Düzeltme betiği bu tabloya yazmıyor. Üç FortressID de _RefSiegeFortress.FortressID ile eşleşti. Taramalar ayrı anlarda yapıldı ve tek bir anlık görüntü oluşturmuyor.

## Uygulama ve geri yükleme

[Çözüm betiği](2026-12-15_SQL_FK_Constraint.sql) Check ile iki yönü tek işlemde deneyip geri aldı. Apply başarıyla tamamlandı. Ardından Probe ile eski UNIQUE ve altı FK'nin eski güven durumu geri oluşturuldu, doğrulandı ve prova geri alındı. Gerçek tabloda Country için FORCESEEK derlenip çalıştı. [Geçici tablo testi](2026-12-15_SQL_FK_Constraint_Test.sql) aynı üçlüde 2627 hatasını, farklı üçlülerin kabulünü, Country aramasını, birleşik anahtarda tek yetim satırı ve NULL davranışını doğruladı.

Gerekirse proje kökünde önce Probe çalıştırılır. Restore satırı yalnız eski durum istendiğinde kullanılmalıdır.

```powershell
sqlcmd -S . -E -b -f 65001 -i FixReport/2026-12-15_SQL_FK_Constraint.sql -v Mode=Probe
sqlcmd -S . -E -b -f 65001 -i FixReport/2026-12-15_SQL_FK_Constraint.sql -v Mode=Restore
```

Restore tek işlemde normal indeksi eski UNIQUE kısıtına dönüştürür. Altı FK işlem sonunda etkin fakat yeniden güvenilmeyen durumda kalır. Eski nesne kimliği ve kullanım sayaçları geri gelmez. Betik beklenmeyen başlangıç durumunda durur. Tam DB yedeği alınmadı. C++ değişikliği yapılmadı. Canlı oyunda paket satışları, lonca deposu, kale başvurusu, meslek ve akademi işlemleri sınanmadı.

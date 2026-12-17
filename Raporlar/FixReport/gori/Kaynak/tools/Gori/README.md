# Gori oyun testi

[Ortak ayarlar](../../SilkroadOnline/GoriExchange.h) değiştiğinde `build.cmd FAST=1 client gameserver` çalıştırılır. İki taraf aynı ayarlarla derlenmelidir.

| Ayar | Varsayılan | Anlamı |
|---|---|---|
| EquipmentPricePercent | 150 | Kaynak Price × yüzde / 100, küsurat atılır. 15 eski oran, 0 ücretsiz. DWORD sınırını aşan tutar reddedilir. |
| ApplyRigidRules | true | false olduğunda mevcut OptLevel, Variance, Data ve MagParam korunur. |
| RollPlus | true | Yalnız ham +0 için 0–5 arası yeni değer. |
| RollWhite | true | Hedefin White oranları ve Data alanı yerel ItemVariance_Init ile üretilir. |
| RollBlue | true | Mevcut Blue silinir, yerel AddMagicOptions yeni seçenek vermeyebilir. |

## SQL

- [Install.sql](Install.sql) boş kural tablosu, seçim görünümü, işlem prosedürü ve ödeme günlüğünü kurar. Her iki pencere için gereklidir.
- [DeployTest.sql](DeployTest.sql) test shard'ında kurulumla birlikte [örnek eşlemeyi](Example.sql) açar. Depo kökünde `sqlcmd -S . -E -C -b -d SRO_VT_SHARD -i tools/Gori/DeployTest.sql` çalıştırılır.
- Ödül değişikliği için dbo._GoriReward tablosundaki CouponID, Position (1–9), RewardID ve Enabled düzenlenir. Yeniden derleme gerekmez. Mevcut 24857 eşlemesini kapatmak için `UPDATE dbo._GoriReward SET Enabled=0 WHERE CouponID=24857` yeterlidir.
- Her onay yalnızca bir kupon tüketir. Son kupon aynı yuvada dönüşür. Öncekiler ayrı bir boş yuva gerektirir. 0x7591 isteklerinin sonunda beklenen adet WORD olarak gönderilir. Eski istemciyle karıştırılmamalıdır. WIN/LOSE kupon akışı ayrıdır. Projeye özel paket ve SQL şeması kullanılır.

## Kontrol

1. Gori → Exchange equipment. Envanterden normal bir silahı bırak. Hedefi seç, başlangıç Gold ve özellikleri kaydet. Fiyat 5.185.000 ise tutar 7.777.500 olmalı. Yetersiz Gold ile değişiklik olmamalı. +7 aynı kalmalı. White ve Blue yeni üretimde tesadüfen aynı çıkabilir.
2. Gori → Exchange item. Tek bir ITEM_ETC_E090429_ROC_COUPON (24857) bırak. 5772 yüzük, 5808 küpe, 5844 kolye görünmeli. Birini seç. Altın değişmeden aynı slota seçilen tek ödül gelmeli. İptalde kupon kalmalı.
3. Yeniden girişten sonra envanteri ve aşağıdaki kayıtları karşılaştır.

```sql
SELECT TOP (10) * FROM dbo._GoriPayment ORDER BY PaymentID DESC;
SELECT * FROM dbo._GoriChoices WHERE CouponID=24857 ORDER BY Position;
```

[RulesTest.cpp](RulesTest.cpp) ortak kuralları sınar. [Test.sql](Test.sql) depo kökünden `sqlcmd -S . -E -C -b -d tempdb -i tools/Gori/Test.sql` ile geçici örnek kayıtları kullanır ve geri alır.

## Yığınlı kuponlar

[Install.sql](Install.sql) ardından [StackRewards.sql](StackRewards.sql) çalıştırılır. Kurulumda önceki ROC ödülleri korunur. Her eşleşme etkin olduğu sürece ilgili kupona sahip bütün karakterler yararlanabilir.

| Kupon | D11 Rare Avrupa ödülü | Seçenek |
|---|---|---|
| 5889 Blue Dragon | Silah | 9 |
| 5890 Phoenix | Kadın Heavy Armor | 6 |
| 5891 White Tiger | Yüzük, küpe, kolye | 3 |
| 5892 Turtle | Kalkan | 1 |

Üçlü yığını her işlemde tekrar bırak. Adet 3 → 2 → 1 şeklinde azalmalı, son seçim aynı yuvaya gelmeli. Gold değişmemeli. Dolu envanterde yığın bölünmemeli. Yeniden girişte adet ve ödülleri karşılaştır.

[StackTest.sql](StackTest.sql) geçici eşya üreticisiyle eski adet, dolu slot ve üretim hatasını sınar. Depo kökünde sqlcmd -S . -E -C -b -d tempdb -i tools/Gori/StackTest.sql ile çalıştırılır.

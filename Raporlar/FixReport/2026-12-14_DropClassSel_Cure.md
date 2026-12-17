# Cure düşürme grupları · SQL 213

14 Aralık 2026 · [DB_Report](../DB_Report/Baglama.md) · Yalnız SRO_VT_SHARD.dbo._InsertRefDropClassSel_Cure güncellendi. Tablo, oyun verileri ve GameServer kodu değişmedi.

[SQL kodu](../SilkroadOnline/Server/DropClassCure/Insert.sql) · [Kurucu](../SilkroadOnline/Server/DropClassCure/Install.ps1) · [Testler](../SilkroadOnline/Server/DropClassCure/Verify.sql)

## Hata ve düzeltme

Sütun bağımlılıkları sorgulandığında 11. satırda SQL 213 ve ardından SQL 2020 tekrarlandı. Sütun listesi olmayan INSERT yedi değer gönderiyordu. Tablo MonLevel ve 14 real olasılık grubundan oluşuyor. [ShardDB.cpp](../SilkroadOnline/Server/ServerCommon/ShardDB.cpp) satır 229 kayıt yuvasını 0x2D olarak tanımlıyor. [RefDataDrop.cpp](../SilkroadOnline/Server/ServerCommon/RefDataDrop.cpp) bu yuvada 14 olasılığı sırayla okuyor ve seviye anahtarını tekil olarak ekliyor.

İlk yedi parametrenin adları, tipleri ve sırası korundu. ProbGroup7–14 isteğe bağlı ve tablo varsayılanlarıyla uyumlu olarak 0. Eski çağrılar çalışmaya devam eder. Gerçek düşürme oranları değiştirilmedi.

```sql
INSERT dbo._RefDropClassSel_Cure
    (MonLevel, ProbGroup1, ProbGroup2, ProbGroup3, ProbGroup4, ProbGroup5, ProbGroup6,
     ProbGroup7, ProbGroup8, ProbGroup9, ProbGroup10, ProbGroup11, ProbGroup12, ProbGroup13, ProbGroup14)
SELECT @MonLevel, @ProbGroup1, @ProbGroup2, @ProbGroup3, @ProbGroup4, @ProbGroup5, @ProbGroup6,
       @ProbGroup7, @ProbGroup8, @ProbGroup9, @ProbGroup10, @ProbGroup11, @ProbGroup12, @ProbGroup13, @ProbGroup14
WHERE NOT EXISTS (SELECT 1 FROM dbo._RefDropClassSel_Cure WITH(UPDLOCK,HOLDLOCK)
                  WHERE MonLevel=@MonLevel);
IF @@ROWCOUNT=0 THROW 51801,'Cure drop level already exists',1;
```

Aynı seviyeyi yeniden ekleme girişimi 51801 döndürür. Var olan oranlar korunur. Tabloda tekil indeks yok. Doğrudan tabloya yazan başka araçlar bu korumayı atlayabilir.

## Test sonuçları

SRO_VT_SHARD içinde geçici şemaya boş tablo ve yordam kopyalandı. Test işlemi her çalıştırmada geri alındı. İlk deneme, kalıcı kurulum ve kurulum sonrası tekrar kontrolü geçti.

| Senaryo | Sonuç |
|---|---|
| Eski çağrı ile 1–180 seviyeleri | 180/180 ilk altı grup eşleşti, son sekiz grup sıfır |
| On dört ayrı değer | Her değer kendi sütununda |
| Yalnız ProbGroup14 adlı ek parametresi | 0,125 kaydedildi, ProbGroup13 sıfır |
| Tekrar ve açık NULL | 51801 ve 515 alındı. Ek satır yok, dış işlem yazılabilir kaldı |
| Yeni bağlantı | 15 sütun çözüldü, SQL 213 tekrarlanmadı. Geçici şema kalmadı |

Asıl tablo önce ve sonra 180 farklı seviyede 180 satır içeriyordu. MonLevel sıralı JSON SHA-256 değeri iki okumada da `BFF9DBCD71AC76E31E67F1377BB7746C57165962BBDF2E3713E1DC80A45BF937`. İki eşzamanlı yazar ve canlı oyun düşürme testi yapılmadı.

## Kurulum ve geri dönüş

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File SilkroadOnline/Server/DropClassCure/Install.ps1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File SilkroadOnline/Server/DropClassCure/Install.ps1 -Apply
```

İlk komut deneme, ikincisi kalıcı kurulum içindir. Kurucu tanımın sürümünü doğrular. Aynı sürümü tekrar yazmaz. Özgün yordam yerel `build/DropClassCure-0bb5d9b9cd9f4ab69884ae914e5253b1/_InsertRefDropClassSel_Cure.sql` dosyasına yedeklendi. Geri dönüş için yedek başlığı ALTER PROCEDURE dbo._InsertRefDropClassSel_Cure olarak değiştirilip uygulanabilir. Bu durumda SQL 213 geri gelir.

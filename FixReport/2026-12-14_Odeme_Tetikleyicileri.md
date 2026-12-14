# Çok satırlı Paygate ve Silk işlemleri

14 Aralık 2026 · [Paygate bulgusu](../DB_Report/SRO_VT_ACCOUNT_TR.md) · [Silk günlük bulgusu](../DB_Report/SILKROAD_R_SHARD_TR.md#o1878401861)

Yerel SQL Server'da iki tetikleyici güncellendi. Paygate hareketleri artık hesap ve hareket bazında işleniyor. R sürümünde eksik Silk günlük tablosu oluşturuldu. Altı altın, pazar ve lonca tetikleyicisi kapsam dışında kaldı.

## Paygate

[Account.sql — tam kod](../SilkroadOnline/Server/PaymentTriggers/Account.sql)

Eski dbo.trgPaygate_Trans_Log L6, inserted kümesinden tek bir değişken grubuna değer atıyordu. Aynı hesaba 20 ve 30 yatırıldığında 100 olan başlangıç bakiyesi 150 yerine tek hareket kadar artıyordu. Birden çok hesabı etkileyen bir INSERT için diğer hesapların günlüğü de eksik kalabiliyordu.

Yeni tetikleyici her ortağın başlangıç bakiyesini UPDLOCK ve HOLDLOCK ile okur. ChargeMoney pozitif, PurchaseSilk negatif değişim üretir. Başka işlem türleri önceki davranışa uygun olarak hesaplamaya katılmaz. Her hesap için trans_ID sırası kullanılır. Bu sıra banka olay zamanı veya iki SQL oturumu arasında küresel işlem sırası garantisi vermez.

```sql
SELECT trans_ID,account_id,delta,
       balance+SUM(delta) OVER(PARTITION BY account_id ORDER BY trans_ID ROWS UNBOUNDED PRECEDING) AS closing,
       MAX(trans_ID) OVER(PARTITION BY account_id) AS lastID
FROM movements
```

Her satırın beforeMoney değeri kapanıştan o hareketin farkı çıkarılarak hesaplanır. Partner bakiyesi yalnızca son satırdan bir kez güncellenir. Ara değerler bigint ile hesaplanır. Bir satırda bile int sınırı aşılırsa, sonraki satır bunu dengeleyecek olsa da tüm ifade reddedilir.

**Uyumluluk kararları**

- Hesap yoksa, bakiye NULL ise veya tanınan harekette tutar NULL ya da negatifse tüm ifade hata döndürür. Negatif kapanış bakiyesine ilişkin yeni bir iş kuralı eklenmedi.
- Pozitif PG_TransID aynı hesap, banka ve işlem türüyle yeniden gelirse SQL 51833 döner. Bu bileşik kimlik yerel şemadan seçildi. Banka sağlayıcısının kimlik sözleşmesi doğrulanmadı. Farklı banka, hesap veya işlem türü ayrı kabul edilir. NULL ve sıfır kimlikli tekrarları ayırt etmek mümkün değil. order_no tek başına tekil sayılmadı.
- IX_Paygate_PartnerReference indeksi hesap ve sağlayıcı kimliği aramalarını destekler. Tetikleyici, çağıran işlemin içinde kalır. Bir toplu isteğin hatalı satırı diğer satırları da geri alır.

## R sürümü Silk günlüğü

[SilkAudit.sql — tam kod](../SilkroadOnline/Server/PaymentTriggers/SilkAudit.sql)

SILKROAD_R_SHARD.dbo._SK_SILK_TR_U L15 tek bir JID seçiyordu. Ayrıca dbo._LogEventSilk eksikti. Eski tanımda günlüğe yazılması gereken bir artış SQL 208 üretti. Yeni tablo olay numarası, UTC zamanı, JID ve önceki/sonraki bakiyeyi tutar. Kaynak tetikleyici yalnızca JID ve iki bakiye alanını tanımladığı için olay numarası ve zaman alanları bu düzeltmede eklendi.

```sql
INSERT dbo._LogEventSilk(JID,BeforeSilk,AfterSilk)
SELECT i.JID,d.silk_own,i.silk_own
FROM inserted i JOIN deleted d ON d.JID=i.JID
WHERE i.silk_own>d.silk_own
  AND CONVERT(bigint,i.silk_own)-d.silk_own NOT IN (30,50,100,200,300,400,500,700,1000,1500,2000);
```

Özgün 11 istisna korundu. Azalış, değişmeyen bakiye ve yalnızca hediye alanına yapılan güncelleme günlük üretmez. JID kümesini ve silk_own alanını birlikte değiştiren güncellemeler reddedilir. Bu tablo ve tetikleyici R sürümüne aittir. OldSro ACCOUNT içindeki SK_Silk ödeme prosedürü değiştirilmedi.

## Test ve kurulum

[Test.ps1](../SilkroadOnline/Server/PaymentTriggers/Test.ps1) · [Install.ps1](../SilkroadOnline/Server/PaymentTriggers/Install.ps1)

```powershell
pwsh -NoProfile -File SilkroadOnline/Server/PaymentTriggers/Test.ps1
pwsh -NoProfile -File SilkroadOnline/Server/PaymentTriggers/Install.ps1
```

Test, geçici ve bağımsız katalogda sentetik veriler kullanır. Kurulum komutu yerel iki veritabanına yazar. Eski davranış testleri yalnızca doğrulanmış yerel yedekler bulunduğunda çalışır.

| Senaryo | Gözlenen sonuç |
|---|---|
| Özgün tetikleyiciler | Tek hareket etkisi ve eksik tablo hatası tekrarlandı. |
| İki hesap, tek INSERT | A 100 → 120 → 150 → 60 ve B 500 → 460 → 467. Her hareketin iki bakiye alanı eşleşti. |
| Tek kayıt, boş ifade ve diğer tür | Tek yükleme doğru işlendi. Boş sonuç ve tanınmayan tür bakiye değiştirmedi. |
| Geçersiz tutar, eksik hesap, NULL bakiye, taşma | Önceki geçerli satır dahil tüm ekleme reddedildi. |
| Aynı grup içinde ve ikinci istekte tekrar | İki denemede de 51833 alındı. İkinci tahsilat olmadı. |
| İki ayrı SQL bağlantısı | İkinci işlem ilkini bekledi. 0 → 9 → 10 → 6 → 8 zinciri doğrulandı. |
| 1.000 satırlık ekleme | 8 → 1008. Bir önceki kapanışla sonraki açılış arasında fark yok. |
| Beş Silk hesabı | Üç beklenen olay, üç doğru JID ve bakiye çifti. Büyük farkta int taşması yok. |
| 11 istisna ve JID değişimi | Fazladan günlük yok. Birlikte kimlik değişiminde 51841. |
| Dış işlem geri alma | Paygate hareketleri ve Silk günlükleri geri alındı. |

İlk yerel kurulumda SQL Server'ın ALTER başlığını CREATE biçiminde saklaması doğrulamayı durdurdu ve işlem geri alındı. Başlık ile satır sonları normalleştirildi. Gövde karşılaştırması ve bağımlılık denetimi geçince iki değişiklik tek işlemde onaylandı. Ayrı bağlantıda iki tetikleyici ve indeks etkin, ödeme hareketi ve Silk günlüğü sayıları sıfır, geçici katalog sayısı sıfır.

Eski tanımlar Git dışındaki `build/PaymentTriggers-20261214` klasöründe veritabanı adıyla saklandı. Geri dönüşte yedekleri ALTER başlığıyla kendi veritabanlarında uygulamak gerekir. Günlük verilerini silmeyin. Eski R tetikleyicisinin hedef tabloya bağımlılığı devam eder.

SQL dışında uygulama değişmedi. Derleme gerekmedi. Gerçek ödeme sağlayıcısından işlem gönderilmedi. Canlı doğrulamada ilk kontrol pozitif PG_TransID kapsamı ve birden çok hesabı eşzamanlı güncelleyen işlem gruplarıdır.

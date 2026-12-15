# _InsertRefItem · SQL 213 ve eşya tanımı

14 Aralık 2026 · [DB_Report](../DB_Report/Baglama.md) · Yerel SRO_VT_SHARD.dbo._InsertRefItem güncellendi. ACCOUNT ve LOG değişmedi. C++ veya tablo şeması değişikliği gerekmedi.

## Hata

Özgün yordamın 220. satırında SQL 213, ardından bağımlılık çözümlemesinde 2020 tekrarlandı. _RefObjItem tablosunun 105 sütunundan ID otomatik üretiliyor. Eski INSERT 104 yazılabilir sütuna liste belirtmeden 74 değer veriyordu. Eksik 30 değer Param7–20, Desc7_128–Desc20_128, MaxMagicOptCount ve ChildItemCount.

## Uygulanan kod

[Tam SQL](../SilkroadOnline/Server/RefItem/InsertRefItem.sql) · [Kurulum ve doğrulama](../SilkroadOnline/Server/RefItem/Install.ps1) · [Test senaryoları](../SilkroadOnline/Server/RefItem/Verify.sql)

- INSERT açıkça 104 sütun ve 104 değer kullanıyor. İlk 129 parametrenin sırası, adı, veri tipi, uzunluğu, hassasiyeti, ölçeği ve çıkış niteliği SQL kataloğundan karşılaştırıldı. Sona 30 isteğe bağlı parametre eklendi.
- Yeni kayıtta belirtilmeyen ek parametreler için -1, açıklamalar için xxx, iki sayaç için 0 kullanılıyor. Bunlar ITEM_ETC_HP_POTION_01 örneğiyle uyumlu başlangıç değerleri. Farklı nitelikler taşıyan eşyalar kendi değerlerini göndermeli. Güncellemede NULL mevcut değeri koruyor.
- Eski yordam SetID değerini her seferinde sıfırlıyordu. Geçerli set kodu _RefSetItemGroup üzerinden çözülüyor. NULL, boş, xxx veya 0 güncellemede seti koruyor, yeni kayıtta 0 üretiyor. Tanımsız set kodu reddediliyor.
- Kayıp detay, başka tür nesne, paylaşılan bağlantı ve belirsiz kod yazmayı durduruyor. Nesne ve detay aynı işlemde yazılıyor. _InsertRefObjCommon değişmedi. Başarıda 0 dönüyor, hata SQL istisnası olarak iletiliyor.

```sql
SET @link=CONVERT(int,SCOPE_IDENTITY());
IF ISNULL(@link,0)<=0 THROW 51406,'Missing item identity',1;
```

Gerçek alt yordamın test kopyasında CHECK ihlali SQL 547 üretince ilk test işlem seviyesinin arttığını gösterdi. Alt yordam BEGIN TRANSACTION sonrasında COMMIT'e ulaşamıyordu. Geri alma noktasına dönüş verileri geri alıyor ancak işlem seviyesini azaltmıyor. Dış işlem yazılabilir durumdaysa yalnızca açık kalan ek seviye dengeleniyor.

```sql
IF @depth=0 AND XACT_STATE()<>0 ROLLBACK TRANSACTION;
ELSE IF @depth>0 AND XACT_STATE()=1
BEGIN
    ROLLBACK TRANSACTION WriteRefItem;
    IF @@TRANCOUNT=@depth+1 COMMIT TRANSACTION;
END;
THROW;
```

XACT_STATE() = -1 olduğunda dış işlemin tamamını çağıran geri almalı.

## Test sonuçları

SRO_VT_SHARD içinde geçici şemada iki boş tablo kopyası, set verileri ve iki yardımcı yordamın kopyası kullanıldı. Gerçek eşya tablolarına test kaydı yazılmadı.

| Kontrol | Gözlenen |
|---|---|
| Eski 129 argümanlı çağrı | HP iksiri örneğinin 104 alanı eşleşti |
| Ek alanlarla ekleme, güncelleme, iki eski çağrı | Yeni satır eklendi. Güncellenen kaydın 30 alanı, seti ve bağlantısı korundu. Tekrar kayıt oluşmadı |
| Hatalı tür, bilinmeyen set, desteklenmeyen olay, kayıp detay, ortak bağlantı, mevcut farklı tür | Altı hata doğru kodlarla reddedildi |
| İkinci tabloda SQL 547 ve yardımcı yordamdan -1 | İki durumda da detay geri alındı. Dış işlem yazılabilir ve başlangıç seviyesinde kaldı |
| Yeni bağlantı ve tekrarlı kurucu | 159 parametre, dört bağımlılık, _RefObjItem için 105 sütun çözüldü. SQL 213 tekrarlanmadı. Geçici şema kalmadı |

| Tablo | Önce ve sonra satır | IDENT_CURRENT | CHECKSUM_AGG(BINARY_CHECKSUM(*)) |
|---|---:|---:|---:|
| _RefObjItem | 21630 | 21664 | 43396156 |
| _RefObjCommon | 38025 | 44119 | -1352714082 |

Kontrol toplamı kriptografik doğrulama sağlamaz. Harici yönetim aracı, iki eşzamanlı yazıcı ve canlı oyun denenmedi.

## Tekrar ve geri dönüş

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File SilkroadOnline/Server/RefItem/Install.ps1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File SilkroadOnline/Server/RefItem/Install.ps1 -Apply
```

İlk komut işlem sonunda geri alır. İkinci komut özgün sürümün SHA-256 değerini kontrol ederek uygular. Yüklü tanım zaten aynıysa yeniden yazılmaz. SQL Server'ın sakladığı CREATE başlığı karşılaştırma sırasında normalleştirilir. Yerel özgün tanım `build/RefItem-c8c4ae25470d4913b4ae58249d633408/_InsertRefItem.sql` altında. Geri dönüşte özgün CREATE başlığını ALTER PROCEDURE dbo._InsertRefItem olarak değiştirip uygulamak eski 213 hatasını da geri getirir.

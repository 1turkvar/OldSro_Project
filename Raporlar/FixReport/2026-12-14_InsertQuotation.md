# _InsertQuotation mağaza ve stok uyarlaması

14 Aralık 2026 · [DB_Report bölüm 4](../DB_Report/README.md) · Yalnızca SRO_VT_SHARD.dbo._InsertQuotation güncellendi. ACCOUNT ve LOG değişmedi.

## Neden ve çözüm

Eski yordam _RefShop.NPCID okuyor, _ItemQuotation içinde bulunmayan beş sütuna yazıyor ve INSERT sırasında 12 değer gönderiyordu. Bugünkü tabloda kimlik sütunu dışında dokuz alan var. [Yeni yordam](../SilkroadOnline/Server/Quotation/InsertQuotation.sql) on bir parametrenin adını, sırasını ve türünü korur.

Mağaza kodundan _RefShop → _RefMappingShopGroup → _RefShopGroup.RefNPCCodeName → _RefObjCommon.ID zinciri izlenir. İki bağlantıda da Country eşleştirilir. Etkin tek mağaza ve tek NPC gerekir. Örneğin STORE_CH_SPECIAL, NPC_CH_SPECIAL üzerinden 2010 değerine bağlanır. STORE_KT_ARMOR gibi birden fazla NPC bulunan mağazalarda rastgele seçim yapılmaz. NPC tipi 1/2/2, etkin ticaret eşyası tipi 3/3/8 ve pozitif fiyat koşulu yerel 492 satırla uyumlu.

| Eski girdi | Güncel karşılık |
|---|---|
| OptimumStock | BaseStockAmount ve yalnızca yeni kayıtta CurStockAmount |
| ConsumeAmount | FluctuateAmount |
| BaseQuot, Quot_LB, Quot_UB, Service | Aynı adlı alanlar |
| SADR, Quot_Rate, ProfitFactor | İmza uyumu için kabul edilir. Güncel şemada saklanmaz ve hesaplamaya katılmaz. |

ConsumeAmount eşlemesi [GameServer stok azaltma ve fiyat hesabından](../SilkroadOnline/Server/SR_GameServer/GObjNPCNPC.cpp) türetildi. Eski araçların bu girdiye hangi değerleri gönderdiği doğrulanmadı. GameServer 531–550 aralığında FluctuateAmount ile bölme yapıyor, 677–679 aralığında aynı miktarı stoktan düşüyor. [Kayıt tanımı](../SilkroadOnline/Server/ServerCommon/InstanceRecords.cpp) yeni alanları doğruluyor.

```sql
SELECT @id=ID,@stock=CurStockAmount FROM dbo._ItemQuotation WITH(UPDLOCK,HOLDLOCK)
WHERE AssocNPC=@npc AND RefItemID=@item;
IF @@ROWCOUNT>1 THROW 51205,'Duplicate quotation',1;
```

Mevcut stok yeni limitlere sığmazsa işlem reddedilir. Eski yordam gibi stoğu her güncellemede başlangıç değerine çekmek canlı stoğu değiştirecekti. Yeni kayıtta sütunlar açıkça belirtilir. Başarıda 0 döner, hatada SQL istisnası yükselir. Yordam kendi işlemini açmışsa kendisi sonlandırır. Dış işlemde geri alma noktası kullanır. XACT_STATE() = -1 olursa dış işlemi çağıran geri almalıdır. Tabloda yalnız ID için benzersiz indeks var. Aynı anahtara eşzamanlı erişim için kullanılan kilitler tarama sırasında başka satırlarda beklemeye yol açabilir.

## Test ve kurulum

[Kurucu](../SilkroadOnline/Server/Quotation/Install.ps1) özgün yordamın SHA-256 değerini kontrol eder. [Testler](../SilkroadOnline/Server/Quotation/Verify.sql) aynı katalogda geçici şemaya kopyalanan verilerle çalışır. İlk deneme geri alındı. İkinci çalıştırmada test şeması yine geri alındı ve yordam değişikliği kalıcılaştırıldı.

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File SilkroadOnline/Server/Quotation/Install.ps1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File SilkroadOnline/Server/Quotation/Install.ps1 -Apply
```

| Test | Gözlenen |
|---|---|
| 13 NPC ve 41 eşya, 418 açık ve 74 kapalı fiyat | 492 kayıt yeniden işlendi. İki yönlü EXCEPT farkı boş |
| Yeni fiyat, ardından iki aynı güncelleme | İlk stok 50000, mevcut stok 49000 korundu. Tek satır kaldı |
| Eksik veya belirsiz mağaza, yanlış tür, eksik eşya | Yazma reddedildi |
| Sıfır adım, ters fiyat sınırı, stok uyumsuzluğu, geçersiz alt stok sınırı, mükerrer çift | Beklenen istisnalar alındı |
| Kurulum sonrası yeni bağlantı, gerçek yordam, dış işlem ve ROLLBACK | NPC 2010, eşya 2151, mevcut stok 42499, temel stok 50000, adım 250. Dış işlem açık kaldı |
| Kalıcı veriler | Önce ve sonra 492 satır, toplam stok 21800298. ID sıralı JSON SHA-256 eşleşti. Geçici şema kalmadı |
| Bağımlılıklar | Beş tablo ve 11 parametre doğrulandı |

Veri özeti `B1C35166445D7385659975CBF0473611431F2A608A68E6847FB5D48C23FBD521`. Yerel özgün tanım `build/Quotation-bbf2454c3d1142839287e711b493891d/_InsertQuotation.sql` altında. Geri dönüş için özgün CREATE başlığı ALTER PROCEDURE dbo._InsertQuotation olarak değiştirilerek uygulanabilir. Bu işlem eski hatayı geri getirir.

SQL değişikliği için C++ derlemesi gerekmedi. Eşzamanlı iki yazıcı, harici yönetim aracı ve canlı oyun fiyat ekranı denenmedi.

# Greenbook günlük reset ve SQL hata kayıtları — 22 Aralık 2026

[Dump incelemesi](../AnalizRaporu/2026-12-22_Desktop_Dump.md) · [Önceki sayaç düzeltmesi](2026-12-12_Greenbook_Sayac_ve_Reset.md)

## Neden ve değişiklik

Eski zamanlayıcı SQL yazımının sonucunu beklemeden bellek saatini güncelliyor, kullanıcı sürelerini sıfırlıyor ve shard'lara bildirim gönderiyordu. Sorgu başarısız olursa yeniden açılışta önceki günün kaydı okunabiliyordu. FarmManager bağlantısındaki gün kontrolü zamanlayıcının kendi içinde yoktu.

- [GlobalManagerMainProcess.cpp](../../JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.cpp#L903) bağlantı ve gece yarısı tetiklerinde aynı yerel gün sınırını kullanıyor. Bekleyen bir iş varsa yeni iş açılmıyor. Hata dönüşünde zamanlayıcı kaldırılmıyor, tekrar periyodu 60 saniye. 120 saniye yanıt alınmazsa eski isteğin yerine yenisi deneniyor. Aynı veya geç kalan yanıt tekrar uygulanmıyor.
- [GlobalManagerJobs.cpp](../../JMX_CommonServers/GlobalManager/GlobalManagerJobs.cpp#L631) SQL işlemi içinde tek satırlık işaret tablosunu kilitliyor. Boşsa ilk satırı ekliyor. Önceki günün kaydını güncelliyor. Bugünkü veya ileri tarihli kayıt korunuyor. Yerel gün başlangıcı GlobalManager saatinden hesaplanıyor. Tablo şeması değişmedi.
- [GlobalManager.cpp](../../JMX_CommonServers/GlobalManager/GlobalManager.cpp#L147) açılışta yükleme başarısızlığını açıkça bildiriyor. [ContentUser.cpp](../../JMX_CommonServers/GlobalManager/ContentUser.cpp#L191) kullanıcı çıkışındaki iş tahsisi ve kuyruk hatalarını kaydediyor. GlobalManagerJobs.h ve GlobalManagerMainProcess.h güncellendi. Sınıf boyutları ve 0x231F paket biçimi korundu.

### Uygulanan SQL kararının özeti

```sql
SELECT @last=ISNULL(MAX(LatestResetTime),0)
FROM dbo._WriteOutResetPlayTime WITH (TABLOCKX,HOLDLOCK);
IF @last < @day BEGIN
    UPDATE dbo._WriteOutResetPlayTime SET LatestResetTime=@now;
    IF @@ROWCOUNT=0 INSERT dbo._WriteOutResetPlayTime(LatestResetTime) VALUES(@now);
    SET @last=@now;
END ELSE SET @last=-@last;
```

Bu bölüm üretimde TRY/CATCH ve transaction içinde çalışır. Sonuç COMMIT sonrasında okunur. Pozitif değer yeni reset, negatif değer önceden kaydedilmiş gün anlamına gelir. Eksi işareti yalnız sorgu sonucunda kullanılır. Sadece doğrulanmış yeni kayıt için ResetPlayTimes ve shard bildirimi çalışır.

## Tanılama

GlobalManager logunda `[Greenbook]` aranır. `reset SQL failed` satırında tablo, işlem, bağlantı sırası, istek zamanı, CDBQuery sonucu ve dönen değer bulunur. SQL Server'ın yerel hata kodu için aynı zamandaki ODBC hata kaydıyla karşılaştırılmalı. `reset job failed` iş durumu ve zaman aşımını gösterir. `reset committed` ve `reset already recorded` farklı sonuçlardır. Çıkış hatasında JID, kayıt zamanı ve SQL hatasında süre yer alır. İleti tahsisi veya aktarımı başarısızsa shard manager kimliği loglanır.

## Test ve teslim

`python tools/tests/GreenbookClaim.py` geçti. [VC8 ve ODBC testi](../../tools/tests/GreenbookClaim.py) üretim fonksiyonlarını kaynaklardan çıkarır. [SQL testi](../../tools/tests/GreenbookClaim.ps1) üretilen sorguyu benzersiz geçici tabloya yönlendirir.

| Koşul | Gözlenen sonuç |
|---|---|
| Tahsis, kuyruk ve SQL hata dönüşü | Sayaç ve bildirim değişmedi. SQL hatası loglandı. Yeniden deneme bir reset üretti. |
| Tekrarlı tetik, aynı gün işaretini tekrar yükleme, mükerrer yanıt | İkinci bildirim oluşmadı. Süreç ve ağ test nesneleriyle sınandı. |
| Kayıp yanıt, geç gelen eski gün yanıtı, gün değişimi | Eski yanıt uygulanmadı. Yeni gün bir defa işlendi. |
| Gerçek x86 ODBC Driver 17 ve SQL_C_BINARY | 4 baytlık ilk ve tekrarlı sonuç doğru işaretle okundu. |
| İki SQL bağlantısı, boş tablo | Tek satır, bir pozitif ve bir negatif sonuç. |
| SQL CHECK hatası 547 | İşlem geri alındı. Açık işlem sayısı sıfır, eski kayıt korundu. Tekrar deneme başarılı. Eski istek yeni günü ezmedi. |

SRO_VT_ACCOUNT kalıcı tablosunda önce ve sonra bir satır, MAX(LatestResetTime) 1797828001. Hesaplar ve server.cfg değiştirilmedi. `build.cmd FAST=1 global` başarılı. BinOut/Server_Bin SHA-256 kontrolü eşleşti.

- GlobalManager.exe `D38C9168D9E61568EF4002B3A9B822A286AB6ACDCA01CCCF29BE155B7A081E06`
- GlobalManager.pdb `F3A988900462375A713F57752E45BCDCC68AB202EBF849D353DEFABFA6611C8E`

**Sınır** — SQL onayından sonra süreç kapanırsa veya bildirim kaybolursa aynı günü tekrar dağıtmak engellenir. Bu durumda bir shard bildirimi kaçırabilir. Kalıcı bildirim kuyruğu eklenmedi. Canlı karakterle gece yarısı, FarmManager yeniden bağlantısı ve aynı gün gerçek süreç yeniden başlatması henüz sınanmadı.

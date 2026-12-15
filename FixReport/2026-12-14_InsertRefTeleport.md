# _InsertRefTeleport · SQL 213

14 Aralık 2026 · [DB_Report](../DB_Report/Baglama.md) · Yalnızca SRO_VT_SHARD.dbo._InsertRefTeleport değiştirildi. ACCOUNT ve LOG değişmedi.

[SQL kodu](../SilkroadOnline/Server/RefTeleport/Insert.sql) · [Kurulum](../SilkroadOnline/Server/RefTeleport/Install.ps1) · [Testler](../SilkroadOnline/Server/RefTeleport/Verify.sql)

## Hata ve çözüm

Özgün yordamın 67. satırında sütun bağımlılıkları çözümlenirken SQL 213 ve ardından 2020 tekrarlandı. _RefTeleport tablosunda ID otomatik üretiliyor. Kalan 15 sütuna eski yordam 13 değer gönderiyordu. Eksik alanlar AssocRefObjCodeName128 ve FixedService idi.

```sql
INSERT dbo._RefTeleport
    (Service,CodeName128,AssocRefObjCodeName128,AssocRefObjID,ZoneName128,
     GenRegionID,GenPos_X,GenPos_Y,GenPos_Z,GenAreaRadius,CanBeResurrectPos,
     CanGotoResurrectPos,GenWorldID,BindInteractionMask,FixedService)
VALUES
    (@Service,@CodeName128,@AssocObjCodeName,@obj,@ZoneName128,
     @GenRegionID,@GenPos_X,@GenPos_Y,@GenPos_Z,@GenAreaRadius,@CanBeResurrectPos,
     @CanGotoResurrectPos,@world,@BindInteractionMask,ISNULL(@FixedService,0));
```

- İlk 13 parametrenin adları, sırası, tipleri ve uzunlukları korundu. İsteğe bağlı 14. parametre FixedService eklenirken yeni kayıtta varsayılan 0 kullanıldı. Güncellemede verilmezse mevcut değer korunur. 30 kayıtta değer 1.
- [GameServer yükleyicisi](../SilkroadOnline/Server/ServerCommon/RefDataTeleport.cpp) satır 285–327 etkin nesneye tek pTeleport bağlar. Önceki yordam nesne kimliğini çözmeden mükerrer kayıt arıyordu. Artık kod ve kimlik birlikte yazılır. xxx ve 0 bağlantısız kaydı gösterir. Aynı nesneye ikinci etkin kapı bağlanamaz.
- Dünya ve nesne kodları tek bir geçerli kayda çözülmelidir. SQL smallint ile oyun WORD alanı arasında 32768–65535 değerleri için 65536 çıkarılır. Aralık dışı değerler reddedilir. Aynı kapı kodu güncellendiğinde ID korunur.
- Yordam kendi işlemini veya dış işlemde bir geri alma noktası kullanır. Hatalar SQL istisnası olarak iletilir. Dış işlem yazılamaz durumdaysa geri alma çağırana aittir.

## Test sonuçları

Aynı katalogda geçici şema, gerçek tablo yapısının boş kopyası ve nesne ile dünya referanslarının kopyaları kullanıldı. Deneme, kalıcı kurulum ve yeniden çalıştırma geçti. Test şeması her defasında geri alındı.

| Kontrol | Gözlenen |
|---|---|
| 241 kaydı oluşturup eski çağrıyla güncelleme | 241/241 kayıt, 15 yazılabilir alan eşleşti |
| Nesne bağlantısı değişimi ve tekrar | 2094 → 2095, kod ve ID tutarlı. Kapı kimliği ve FixedService korundu |
| Bağlantıyı kaldırma ve açık ayar değişikliği | xxx, 0 ve FixedService 0 |
| Bölge dönüşümü | 32769 → -32767, 65535 → -1 |
| Eksik dünya, eksik nesne, ikinci etkin bağlantı, iki bölge sınırı ihlali, NULL bölge adı | Altı hata beklendiği gibi reddedildi. Dış işlem kullanılabilir kaldı |
| Yeni SQL bağlantısı | 16 hedef sütun çözüldü, 14 parametre, geçici şema sayısı 0 |

Asıl tabloda önce ve sonra 241 satır, 241 farklı kapı kodu, IDENT_CURRENT 241. ID sıralı JSON SHA-256 iki okumada aynı kaldı. `3E1B4909C9945B3172BA2422E9F49225056823BBD2B70F7D97188EE5A735AC39`

## Ayrı veri bulgusu

11 kaydın GenRegionID değeri _RefRegion içinde yok. ID 7, 34 ve 168–170 için değer 0. ID 200–205 için sırasıyla 28115, 28371, 28116, 27860, 28120, 28120. Bu kayıtların özel geçiş davranışı doğrulanmadı. Yordam bölgenin 16 bit aralığını denetler. Mevcut özel kapıları dışlamamak için bölge tablosunda eşleşme zorunluluğu eklenmedi. Koordinatlar ve kayıtlar değiştirilmedi. Canlı geçiş, harici yönetim aracı ve eşzamanlı yazma testi yapılmadı. C++ derlemesi gerekmedi.

## Tekrar ve geri dönüş

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File SilkroadOnline/Server/RefTeleport/Install.ps1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File SilkroadOnline/Server/RefTeleport/Install.ps1 -Apply
```

İlk komut geri alınan deneme, ikincisi kalıcı kurulum içindir. Kurucu özgün yordam özetini kontrol eder ve kurulu sürümü tekrar yazmaz. Yerel yedek `build/RefTeleport-d71eadf4a7f046b1b5e8fce7c1689e94/_InsertRefTeleport.sql` dosyasında. Geri dönüşte CREATE PROCEDURE yerine ALTER PROCEDURE kullanılması gerekir. Eski sürüm SQL 213 hatasını da geri getirir.

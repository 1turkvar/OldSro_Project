# Canavara özel eşya düşürme · SQL 213

14 Aralık 2026 · [DB_Report](../DB_Report/Baglama.md) · Yalnız SRO_VT_SHARD.dbo._InsertRefMonster_AssignedItemDrop güncellendi. ACCOUNT ve LOG değişmedi.

[SQL kodu](../SilkroadOnline/Server/MonsterDrop/Insert.sql) · [Kurulum](../SilkroadOnline/Server/MonsterDrop/Install.ps1) · [Testler](../SilkroadOnline/Server/MonsterDrop/Verify.sql)

## Hata ve çözüm

Sütun bağımlılıkları sorgusunda 191. satırda SQL 213 ve ardından SQL 2020 tekrarlandı. Eski INSERT 26 sütuna liste vermeden 25 değer gönderiyordu. Eksik son alan RentCodeName varchar(129) NOT NULL. Tablonun varsayılanı xxx. [GameServer ortak yükleyicisi](../SilkroadOnline/Server/ServerCommon/RefDataDrop.cpp) satır 469–535 arasında yedi temel alanı, dokuz seçenek ve değer çiftini, en son kira kodunu okuyor. xxx için kira nesnesi oluşturmuyor.

INSERT artık 26 sütunu açıkça eşliyor. Yeni satırda kira kodu xxx. Güncellemede mevcut kira koduna dokunulmuyor. _InsertRefChar çağrısının 35 parametresi korundu. Çağıranın 11 gönderdiği DropGroupType eski yordamda 0 olarak yazılıyordu. Yerel 991 kayıt da 0 kullandığı için davranış korundu.

Eski eşya sorgusunun NULL kontrolü yanlışlıkla canavar kimliğini sınadığı için bulunamayan eşya yazma aşamasına ulaşabiliyordu. Yeni kontrol aşağıdaki gibi.

```sql
SELECT @item=ID FROM dbo._RefObjCommon
WHERE CodeName128=@ItemCodeName AND Service<>0 AND TypeID1=3;
IF @@ROWCOUNT<>1 OR ISNULL(@item,0)<1 RETURN -2;
```

Canavar ve eşya aynı kodla birden çok geçerli nesneye bağlanıyorsa işlem reddedilir. Seçenek adı ve seviyesi birlikte çözülür. xxx boş seçenek anlamına gelir. Canavar ve eşya çiftine ait kayıt sayısı işlem içinde UPDLOCK ve HOLDLOCK ile denetlenir. Tek kayıt güncellenir, yoksa eklenir. Birden fazla eşleşme -4 döndürür. Dış işlem yazılabilir durumda kaldıysa hata halinde yalnız yordamın değişiklikleri geri alınır. Dış işlem sürdürülemez durumdaysa istisna çağırana iletilir.

## Testler

Aynı katalogda geçici şemada boş hedef tablo, gerçek nesne referanslarının kopyası ve dokuz sentetik seçenek kullanıldı. Üretim tablosuna test satırı yazılmadı. İlk deneme geri alındı. Sonraki çalıştırmada SQL uygulandı ve kurulum sonrası tekrar denemesi geçti.

| Senaryo | Sonuç |
|---|---|
| Eski çağrı biçiminde 991 kayıt | 26 alan üzerinden karşılaştırma geçti |
| Service 0 | Satır eklenmedi |
| Geçersiz canavar, eşya, dokuzuncu seçenek | Sırasıyla -1, -2, -3 |
| NULL oran ve mükerrer çift | -4, dış işlem korunuyor |
| Dokuz farklı seçenek, güncelleme ve tekrar | Değerler doğru sırada, aynı çift için tek satır. Sentetik kira kodu korundu |
| Yeni bağlantı | 35 parametre, 26 hedef sütun, geçici şema sayısı 0. SQL 213 tekrarlanmadı |

Önce ve sonra 991 satır. Sıralı JSON SHA-256 aynı kaldı. `395108BD829D27695A1733756328DE699843EC68B328AEFCE1CDE5C883471E6E`

Canlı oyunda düşürme, eşzamanlı iki yazıcı ve GameServer'ın gerçek büyü seçeneği uyumluluk denetimi sınanmadı. C++ değişikliği ve derleme gerekmedi.

## Tekrar ve geri dönüş

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File SilkroadOnline/Server/MonsterDrop/Install.ps1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File SilkroadOnline/Server/MonsterDrop/Install.ps1 -Apply
```

İlk komut denemeyi geri alır. İkinci komut özgün sürümün özetini kontrol eder ve değişikliği uygular. Aynı sürüm tekrar yazılmaz. Özgün tanım yerel `build/MonsterDrop-3299a19fb82a4b93a950793e6f977f0e/_InsertRefMonster_AssignedItemDrop.sql` dosyasındadır. Geri dönüşte CREATE PROCEDURE yerine ALTER PROCEDURE kullanılmalıdır. Eski sürüm SQL 213 hatasını da geri getirir.

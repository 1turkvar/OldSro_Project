# W02 · Malzeme ayrıştırmada tek SQL işlemi · 14 Aralık 2026

## 14 Aralık 2026 · GameServer Release doğrulaması

**Release EXE ana BinOut’a aktarıldı. SHA-256 özetleri eşleşti. Canlı test bekliyor.**

07.43’te x86 VC++ 2005 Release bağlantısı tamamlandı (5.935.104 bayt). Önceki derlemeden sonra değişen `ItemChest.cpp`, `GObjPC_MsgHandler.cpp` ve `Game.cpp` yeniden derlendi. `toolchain\ninja\ninja.exe -f build\build.ninja gameserver` 4/4 adımda çıkış kodu 0 ile tamamlandı. Bağlantı seçenekleri `/RELEASE /LTCG /INCREMENTAL:NO`. Sonraki kontrolde `ninja: no work to do.` alındı. Yerel günlük `build/w02-release-transfer.log`.

- W01–W05 ile W02 SQL yamaları 10 güncel kaynak dosyasının geçici kopyalarından ters sırada kaldırılabildi. Kaynakların özetleri bağlantı öncesi ve sonrasında eşleşti. Çalışma ağacındaki diğer değişiklikler de bu sürümde bulunuyor.
- AISquadManager, MakeStuff, QuestGameServer, Enchant_Reinforce, ZoeZoeRnd, GObjPC ve Object/GObjPC_MsgHandler nesneleri /O2 /GL /MT /GS ile derlendi ve aynı bağlantı listesinde doğrulandı. Ninja bağımlılıklarında AISquad.h, AISquadManager.h, MakeStuff.h, ResolveMaterialJob.inl ve ResolveMaterialSQL.h mevcut. EXE içinde AQ_ResolveMaterial, iki _NoTX yordam adı ve işlem kontrol metinleri doğrulandı.
- 07.54 kontrolü (Türkiye saati). Özel erişim kontrolünden sonra yalnızca EXE değiştirildi. Önceki EXE yedeği `build/W02-Release-Backup-20261214-075412/SR_GameServer.exe`. Yedek özeti eski hedefle eşleşti. Aktarım sonrası iki dosya yeniden okundu. BinOut PDB dosyasına dokunulmadı.

| Dosya | SHA-256 |
| --- | --- |
| `build/bin/SR_GameServer.exe` | `9C054D8E401A8B719B12EDC417C99E631055A00159ABF577A3A71252C251E54A` |
| `BinOut/Server_Bin/SR_GameServer.exe` | `9C054D8E401A8B719B12EDC417C99E631055A00159ABF577A3A71252C251E54A` |

Aşağıdaki strict sonuçları önceki aşamaya aittir.


[Çözüm kodları ve regresyon testi değişiklikleri](2026-12-14_W02_Material_SQL.patch) · [Geçici SQL testi](2026-12-14_W02_Material_SQL_test.py) · [Sonuç ve oturum testleri](2026-12-14_W02_Material_SQL_callback_test.py) · [Güncel W01–W05 testi](2026-12-13_GameServer_W01-W05_test.py)

**Sonuç.** Dört malzeme çıktısı, kaynak yığını ve gerekli rondolar her ayrıştırma adımında tek SQL işlemiyle kaydediliyor. Denenen dokuz hata halinde iki geçici tablonun tüm satırları başlangıçla aynı kaldı. Çoklu istekte her kaynak eşya ayrı bir adımdır. Önceden başarıyla tamamlanan adımlar sonraki hatada geri çevrilmez.

## Kök neden ve kapsam

Eski MakeStuff.cpp içindeki AddMaterials, AddItem_EXT üzerinden yeni yığınları ayrı AQ_StorageUpdater işlerine gönderiyordu. Var olan yığınların miktarı doğrudan değişiyordu. Kaynak ve tam rondo silme DelItem_EXT ile, kısmi rondo tüketimi ayrı AQ_CharDataSaver üzerinden yürüyordu. İkinci yazma hatasından sonra ilk başarılı yazmayı geri alacak ortak bir SQL işlemi yoktu.

Değişiklikler SilkroadOnline/Server/SR_GameServer altında. Ortak AddItem_EXT ve DelItem_EXT davranışı, diğer simya işlemleri, ağ paket alanları ve oyuncu sınıfı yerleşimi değiştirilmedi.

| Dosya | Uygulama |
| --- | --- |
| MakeStuff.cpp ve MakeStuff.h | Malzeme çözme yolunda eski ayrı yazmalar kaldırıldı. İlk adım ve devam adımı SQL yanıtını bekliyor. Mevcut durum alanları kullanılıyor. |
| ResolveMaterialJob.inl | Tek AQ_ResolveMaterial işi, yuva planı, sonuç doğrulama, bellek ve istemci güncellemeleri. |
| ResolveMaterialSQL.h | Tek batch üretimi, yuva kilitleri, beklenen değerler, yordam sonuçları, commit ve rollback. |
| GObjPC.cpp ve Object/GObjPC_MsgHandler.cpp | Bekleyen adımın iptali sonuç dönene kadar erteleniyor. Ekipman çözme aynı durum alanını kullanırken ikinci işlem başlatılmıyor. |

## Kayıt sözleşmesi

1. Kaynak kimliği, stok, rondo ve yer kontrolü yapılır. Dört malzeme için birleştirme veya boş yuva planlanır. Aynı yuva tek değişiklik taşır. İşçi iş parçacığı oyuncu işaretçisini kullanmaz. Sıfır çıktılı özel tarif reddedilir. Yerel SRO_VT_SHARD referans sorgusunda aktif 821 adet 3/3/11/4 tarifinde dört parametrenin minimumları 1 bulundu.
2. SQL başka bir açık işleme katılmaz. SET seçenekleri dinamik EXEC kapsamında kalır. UPDLOCK ve HOLDLOCK ile karakter, yuva, eşya kimliği, seri, referans ve miktar kontrol edilir. Hedef boş değilse veya bellekteki miktar SQL'den farklıysa işlem reddedilir. Bu durumda eski kaydın üzerine yazılmaz.
3. Yerel SRO_VT_SHARD yordam tanımlarından doğrulanan dbo._STRG_ADD_EXPENDABLE_NoTX işlem 14 ile yeni ID ve seri döndürür. dbo._STRG_DEL_ITEM_NoTX ilk parametre 1 ile karakter envanterinden siler. Var olan malzeme ve kalan rondo miktarları beklenen eski miktar şartıyla güncellenir. Yordam sonucu, satır sayısı ve işlem durumu denetlenir. Herhangi bir hata CATCH yolunda geri alınır.
4. Başarı işareti -1 yalnız COMMIT sonrasında döner. -2 geri alınmış işlemdir. Yeni yuvaların ID ve seri sonuçları eksiksiz alınmadan başarı uygulanmaz. Yanıt kaybı veya zaman aşımında commit durumu bilinmeyebilir. Bu durumda kör tekrar yapılmaz, oyuncu bağlantısı yeniden yükleme için kapatılır.
5. Karakter, oyun nesnesi, JID, iş kimliği ve envanter yeniden doğrulanır. Yeni nesneler yuvaya konmadan önce hazırlanır. Geri alınmış işlemde Publish çağrılmaz. Başarıda mevcut envanter bildirimleri ve 0xB155 sonucu gönderilir. Aynı sonuç iki kez uygulanmaz. İptal, yürüyen SQL adımını yarıda bırakmaz ve sonraki adımı durdurur.

## Doğrulama

- VC++ 2005 SP1 x86 ile `build.cmd SAFETY=strict gameserver` çıkış kodu 0. `build/w02sql-strict.log` içinde 12/12 bağlantı tamamlandı. Ninja son kontrolünde bekleyen iş yoktu. Başka uyarılar devam ediyor.
- `build/safety-strict/bin/SR_GameServer.exe` SHA-256 özeti `62784CAAD6EBDA0C7E8C6CF2146ED10FB6602B88EFC2301C2D6DE64D7E57559C`.
- SQL testi VC8 ile gerçek Build işlevini derler. SQL Server tempdb oturumundaki geçici tablolar ve geçici yordamlar kullanılır. Kalıcı oyun tablolarına yazılmaz. Yordam imzaları ve davranışları benzetilir. Canlı yordamların tüm yan etkileri bu testin kapsamında değildir.
- Dört çıktı için iki yeni yığın ve iki birleştirme, bir kaynak silme, bir tam rondo silme ve bir kısmi tüketim sınandı. Yedi yazmanın **her birinden sonra** hata üretildi. Ayrıca ekleme ve silme yordamları yazdıktan sonra başarısız sonuç döndürdü. Her denemede envanter ve eşya tabloları iki yönlü EXCEPT ile karşılaştırıldı. Açık işlem sayısı ve XACT_STATE ayrı denetlendi. Dokuz denemenin tümünde eski durum korundu.
- Başarıda yeni miktarlar 4 ve 8, birleşen yığınlar 2 → 7 ve 2 → 9 oldu. Kaynak ile tam rondo kalktı. Kısmi rondo 9 → 6 oldu. Aynı planın ikinci çalıştırılması reddedildi ve başarılı durum değişmedi.
- ReadResult ve Finish bloklarıyla eksik, mükerrer veya farklı yuva, yanlış oturum ve iş, iptal, son adım ve belirsiz sonuç dahil 12 senaryo /Od /RTC1 ve /O2 altında geçti. ODBC, oyuncu ve Publish bağımlılıkları bu testte benzetildi.
- W01–W05 regresyonu yeni yuva planını kullanacak şekilde güncellendi. Her iki kipte 71.168 kontrol geçti. Önceki sayımdaki doğrudan ekleme çağrıları kaldırıldığı için test sayısı değişti. Yama görev başlangıcındaki dosyalarla karşılaştırıldı ve ters uygulama kontrolü geçti.

```bat
call toolchain\env.cmd
build\fast\python-embed-3.13.5\python.exe -I FixReport\2026-12-14_W02_Material_SQL_test.py
build\fast\python-embed-3.13.5\python.exe -I FixReport\2026-12-14_W02_Material_SQL_callback_test.py
build\fast\python-embed-3.13.5\python.exe -I FixReport\2026-12-13_GameServer_W01-W05_test.py
```

## Canlı test bekliyor

İlk kontrolde tekli ve çoklu ayrıştırma, dolu envanter, kısmi yığın, beklerken iptal, bağlantı kaybı ve tekrar girişteki envanter ile SQL karşılaştırılmalı. Gerçek shard yordam izinleri, yan etkileri ve paketlerin istemciye varış sırası canlıda doğrulanmadı.

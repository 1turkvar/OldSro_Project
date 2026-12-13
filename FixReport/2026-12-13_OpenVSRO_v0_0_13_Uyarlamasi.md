# OpenVSRO v0.0.13 uyarlaması

**Tarih** 13 Aralık 2026. **OldSro tabanı** `31c03c4` ve görev başlangıcındaki çalışma ağacı. **Upstream** `v0.0.12` (`438cdc70`) → `v0.0.13` (`2a0c19ed`). [Sürüm farkı](https://github.com/OpenVSRO/OpenVSRO/compare/v0.0.12...v0.0.13) · [İlk karşılaştırma](../BugReport/2026-12-13_OpenVSRO_v0_0_13_Karsilastirma.md).

## Kapsam ve yöntem

288 commit’in iki etiket arasındaki net farkını, her dosyada v0.0.12 içeriğini ortak taban kullanarak OldSro çalışma ağacına uyguladım. Ardından çakışan kodu yerel çağırıcılarla karşılaştırdım. İstemcide `CPrim` ve `IModData` yerel `Core/` dizinine eşlendi. Upstream `CoolTime.h` karşılığı `TJ_PenaltyKeeper.h`, `GameWorldLayer` davranışı yerel `EventArg` ve `GameWorld` üzerinden işlendi.

| 444 kaynak yolu | Durum |
| --- | ---: |
| v0.0.13 ile aynı içerik | 167 |
| OldSro’daki çağrı veya dosya yapısına uyarlanan | 269 |
| Karşılığı başka yerel dosyalarda bulunan | 3 |
| VC++ 14.43 `DIFF=1` karşılaştırma kipine ait | 5 |

`DIFF=1`, ayrı bir 2026 istemci ikilisiyle fonksiyon karşılaştırması için eklenen derleme kipi. OldSro’nun x86 VC++ 2005 SP1 derleme yolu kullanıldı. Resmî OpenVSRO ZIP’leri önceki incelemede indirilen kaynak ve ikili karşılaştırma dosyaları olarak kaldı. [Upstream DIFF kipi](https://github.com/OpenVSRO/OpenVSRO/commit/7e736d7b).

## Çakışmalarda verilen kararlar

| Alan | Uygulanan davranış |
| --- | --- |
| Exchange ve Flea Market | OldSro’nun sınırları belirli taşıma planı, bakiye aralığı kontrolü, ters sırada geri alma ve bildirimden önce oturumu ayırma davranışları korundu. v0.0.13’ün tam eşya kimliği ve kayıt doğrulaması, alıcının envanterinden görev eşyası bildirimi ve eşya kilidini temizleme davranışı eklendi. Başarısız taşıma, teklif tutarını geri yükler. [TradeMgr.cpp](../SilkroadOnline/Server/SR_GameServer/TradeMgr.cpp) · [AsyncQuery_ItemXChanger.cpp](../SilkroadOnline/Server/SR_GameServer/AsyncQuery_ItemXChanger.cpp) |
| Open Market | OldSro’nun toplu işlem ve başarısız kuyruk/SQL işleminde geri alma mantığı korundu. Aynı işlevdeki upstream rezervasyon temizliği bu yerel akış tarafından karşılanıyor. [OpenMarketMgr.cpp](../SilkroadOnline/Server/SR_GameServer/OpenMarketMgr.cpp) · [GS-330–GS-333](2026-12-12_Open_Market_GS330_GS333_Duzeltmesi.md) |
| Gori ve pet | Yerel kupon takasının SQL sonrası bildirim ve metadata temizliği korundu. Gacha logu sonuçta verilen eşyanın ID ve miktarını kullanıyor. Parti toplama alıcısı ancak yaşam, dünya ve mesafe kontrolleri geçilince atanıyor. Oyuncu ve pet EXP’sinde yerel seviye sınırı ile yalnızca uygulanmış EXP’yi bildiren akış korundu. [GObjNPCNPC.cpp](../SilkroadOnline/Server/SR_GameServer/GObjNPCNPC.cpp) · [GObjCOS_Pet.cpp](../SilkroadOnline/Server/SR_GameServer/GObjCOS_Pet.cpp) |
| Greenbook | Agent giriş token’ında yerel `DWORD` süre alanı korundu ve uzak oturum adresi kontrolü eklendi. GlobalManager günlük ziyaretçi kümesi güncellenirken yerel çıkış süre önbelleğinin temizliği de çalışıyor. [AgentMainProcess.cpp](../JMX_CommonServers/AgentServer/AgentMainProcess.cpp) · [ContentUser.cpp](../JMX_CommonServers/GlobalManager/ContentUser.cpp) |
| İçerik ve oturum | ShardManager karakter oluşturma sonucunu bir kez bildiriyor ve kullanılmayan istek verisini bırakıyor. Silk geçmişinde oturum ve relay bileti eşleştirmesi, tekrar eden istek ve zaman aşımı temizliği uygulandı. Dünya değişkeni kapsamı ve arşiv okuma kontrolleri yerel sınıf düzenine bağlandı. [MainProcessUser.cpp](../SilkroadOnline/Server/SR_ShardManager/MainProcessUser.cpp) · [OneByOneProcessor.cpp](../SilkroadOnline/Server/SR_ShardManager/OneByOneProcessor.cpp) · [EventArg.cpp](../SilkroadOnline/Server/SR_GameServer/EventArg.cpp) |
| Dünya türü doğrulaması | `CGameWorld::Slot10`, desteklenmeyen türde yerel `0` sonucunu koruyor. `BSAssertFail()` dönüş değeri debugger durumuna bağlı olduğundan işlev sonucuna taşınmadı. [GameWorld.cpp](../SilkroadOnline/Server/SR_GameServer/GameWorld.cpp) |

Diğer uyarlamalar arasında Launcher kaydırma oku, AgentServer çoklu oturum gönderimi, GFX ve NavMesh kısa okuma denetimleri, BSNet oturum ve kaynak ömrü, dosya aktarımı, Gateway sorguları, DownloadServer oturum sayımı, görev dönüş değerleri ve SMC pencere/mesaj akışları yer alıyor. Upstream düzeltmenin kapsamını kontrol etmek için kaldırılan `BUG(...)` işaretlerini eşleşen yerel dosyalarda tekrar aradım. `GS-877` yerelde iki ayrı davranış için kullanılıyor. Sürüm bu kimlikle lonca kasası altın alanını düzeltiyor. Kamp relay opcode’u aynı etiketin değişiklik kapsamına girmiyor.

## Doğrulama

- VC++ 2005 SP1 x86 derlemesinde `client launcher gfxfilemanager gameserver servers smc_all` hedefleri geçti. Derleme araçları `toolchain/env.cmd` ile açıldı. Python `PATH` üzerinde bulunamadığı için `tools/gen_ninja.py --build FAST=1 client launcher gfxfilemanager gameserver servers smc_all` proje içindeki gömülü Python ile çalıştırıldı. Çıktılar `build/fast/bin/` altında.
- Arşiv regresyon testi yeni `GFXFileManager.dll` ve GameServer’ın `JArchiveFm.obj` çıktısıyla çalıştırıldı. Açılmamış arşiv, tampon kapasitesi, tampon sınırındaki yeniden dolum, eksik okuma, dosya sonu ve eski çağırıcılar için sıfır değer davranışı geçti.
- `git diff --check` hata vermedi. Birleştirme işaretleri için kaynak taraması temizdi.

## BinOut ve canlı doğrulama

- Client, Launcher, iki çalışma klasöründeki `GFXFileManager.dll` ve sunucu ikilileri son derleme çıktısıyla karşılaştırıldı. 14 hedef yolun SHA-256 değeri eşleşti.
- Yerel CertificationServer, GlobalManager, MachineManager, DownloadServer, GatewayServer, FarmManager, ShardManager, GameServer ve AgentServer başlatıldı. 07:27:32’de GameServer başlangıcını tamamladı. `Invalid Region` satırlarındaki kayıt kimlikleri önceki açılışla da eşleşti.
- **Karakter girişi geçti.** `1TurkVar` için `_LogEventChar` giriş olayı `4` 07:29:09’da kaydedildi. Oyuna giriş ve NPC etkileşimi canlı Gori işlemiyle de doğrulandı.
- **Gori teselli kuponu takası geçti.** 30 ve 33. yuvalardaki iki teselli kuponu 07:30:11’de dönüştü. `_LogEventItem` işlemi `113`, sırasıyla `3795` ve `3783` ödül referanslarını bildirdi. `_Inventory` ve `_Items` eşleşmesinde iki kayıt da yuvasını, eşya kimliğini ve seri numarasını korudu. Ödüller bir Reverse Return Scroll ve bir %100 Resurrection Scroll. Kupon parametre sayısı ve ilk iki parametre her iki kayıtta da sıfırlandı. Bu oturumda kazanma kuponu örneği oluşmadı.
- **Exchange altın aktarımı geçti.** `1TurkVar` ile `Vatan_TR` işlemi 07:32:49’da onayladı. Altın `38.443.383 → 38.442.272` ve `4.384.134 → 4.385.245` oldu. Toplam bakiye korundu. `_LogEventItem` içinde `59`/`60` olay çifti ve her iki tarafın başarılı kapanış olayı `53` görüldü. `Gold` kolonundaki işaret iki log kaydında da gönderenin net farkını gösteriyor. Alıcının gerçek artışı `_Char.RemainGold` üzerinden doğrulandı.
- **Exchange eşya aktarımı ertelendi.** İkinci Exchange iki tarafta açıldı. Kullanıcı, süren Old Exchange çalışması nedeniyle pencereye eşya ekleyemediğini bildirdi. SQL’de karakterler arasında eşya sahipliği değişimi görülmedi. Eşya aktarımı Old Exchange düzeltmesinden sonra tekrar sınanacak.
- **Greenbook ertelendi.** `server.cfg` içinde `GreenBook 0` doğrulandı. SQL hesabında başlangıç ve canlı oturumdaki kontrol `14.206` saniyeydi. Etkin sayaç ve tekrar giriş testi kullanıcı isteğiyle daha sonraya bırakıldı.
- **Commit kapsamı.** Kullanıcı, eşya aktarımı ve etkin Greenbook doğrulamasını sonraya bırakarak çalışma ağacındaki değişikliklerin commit’e alınmasını istedi. Old Exchange’in son canlı denemesi [ayrı raporda](2026-12-13_Old_Exchange_Esya_Ekleme.md) kayıtlı.

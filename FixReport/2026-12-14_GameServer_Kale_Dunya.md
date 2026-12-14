# GameServer · Kale dünya eşleşmesi · 14 Aralık 2026

[24 dump’ın incelemesi](../BugReport/GameServer/2026-12-14_Kale_Dunya_Dump.md) · [Tam çözüm kodu](2026-12-14_GameServer_Kale_Dunya.patch) · [VC8 test betiği](2026-12-14_GameServer_Kale_Dunya_test.py)

Dünya bağlantısı eksik kaleler için lonca bilgisini yazarken oluşan assert zinciri kaldırıldı. Hangi kayıtların eşleşmediği GameServer başlarken loglanıyor. Veritabanındaki gerçek kale kimliği henüz bilinmiyor. Hatalı veya eksik referanslara otomatik dünya atanmadı.

## Neden ve uygulama

Dünya kimliği 0 olan kayıtta katman 1 ile oluşturulan anahtar 0x00010000 idi. Eski kod Slot41, Slot42, Slot44 ve Slot45 sorgularının her birinde FindWorld ve IsSiegeWorld üzerinden iki assert üretiyordu. Üç girişte toplam 24 dump oluşmuştu.

- [EventArg.cpp](../SilkroadOnline/Server/SR_GameServer/EventArg.cpp) içinde CGameWorldMgr::Initialize, dünya türünü, kimliğini, kale kodunu, bölge bağını ve kale nesnesini kontrol ediyor. Eşleşmede mevcut SetFortress, SetWorldAndServer ve ResetTimers sırası devam ediyor. Geçersiz türü kuşatma dünyasına dönüştürmüyor. Tüm dünya kayıtları eklendikten sonra kale listesi bir kez denetleniyor.
- [FortressWorld.h](../SilkroadOnline/Server/SR_GameServer/FortressWorld.h) ve EventArg.cpp içindeki FortressWorldForGuild gerçek dünya anahtarını haritada arıyor. Kimlik 0 veya 0xFFFF ise, kayıt eksikse, dünya kuşatma türünde değilse ya da ters bağlantı başka kaleye gidiyorsa NULL dönüyor. Harita eleman sayısından büyük ama mevcut kimlikler destekleniyor. Nesne sahipliği değişmiyor.
- [SiegeFortressCommon.cpp](../SilkroadOnline/Server/SR_GameServer/SiegeFortressCommon.cpp) içinde WriteGuildInfo tek arama yapıyor. Geçerli dünyada aynı sanal işlevleri çağırıyor. Eşleşme yoksa iki kez BYTE(1) ve DWORD(0) yazıyor. [İstemci okuyucusu](../SilkroadOnline/Client/client/Network/CNetProcessSecond.cpp) her bayrak 1 olduğunda bir DWORD okuyor. Kale sayısı, lonca bilgisi, sahiplik ve başvuru hesabı aynı kalıyor. Genel FindWorld, assert, dump ve kuşatmaya giriş kuralları değiştirilmedi.

## Log nasıl okunur

GameServer dizinindeki `GameLog/SR_GameServer_*.log` dosyasında `FortressWorld` etiketini ara. Mevcut GameLog ayarına uyulur. GameLog.ini içinde Enabled kapalıysa bu kayıtlar yazılmaz. Kayıtlar her dünya yüklemesinde üretilir. Oyuncu girişinde tekrarlanmaz.

| Olay | Alanlar ve anlamı |
|---|---|
| binding_failed | WorldID, WorldCode, ConfigGroup, REF_SIEGE_FORTRESS, REF_REGION_BIND_ASSOC_SERVER, AssocServer ve GameServer ile aday dünya ve başarısız adım görülür. Kod çözülemediyse FortressID 0 olabilir. |
| unmatched | Yüklenen kale listesinden gerçek FortressID, mevcutsa CodeName128, Name, Service, WorldID ve GameServer yazılır. fallback=zero_timers lonca paketinde iki sıfır değer kullanılacağını gösterir. |

Önce unmatched içindeki FortressID ve CodeName128 değerlerine bak. Aday dünya varsa binding_failed satırındaki kale kodu veya ID ile karşılaştır. Bir dünyada kale parametresi tamamen yoksa iki satırın ilişkisi yalnız isim benzerliğiyle kesinleştirilemez.

- missing_fortress_config veya unknown_fortress_code durumunda dünya yapılandırma grubunu ve kale referans kodunu kontrol et.
- missing_area_config veya area_not_bound durumunda bölge adını ve sunucu eşlemesini kontrol et.
- missing_fortress_instance, missing_reference veya null_instance durumunda kale örneği ile referans listesini karşılaştır.
- invalid_world_id, not_siege_world, unbound veya world_link_mismatch durumunda aktif dünya kimliği, türü, iki yönlü bağlantısı ve kalenin bilerek kapatılıp kapatılmadığını doğrula.

## Doğrulama

```bat
call toolchain\env.cmd
build\fast\python-embed-3.13.5\python.exe -I tools\gen_ninja.py SAFETY=strict
toolchain\ninja\ninja.exe -f build\safety-strict\build.ninja gameserver
build\fast\python-embed-3.13.5\python.exe -I FixReport\2026-12-14_GameServer_Kale_Dunya_test.py
```

- VC++ 2005 SP1 x86 strict artımlı derleme 26/26 adım, çıkış 0. Günlük `build/fortress-world-strict.log` içinde 1.525 uyarı satırı var. İki değişen CPP için yeni doğrudan tanı görülmedi. Ninja takip kontrolü `no work to do`.
- Strict EXE SHA-256 `C719D4675A01822A9B5B7A5038D1D73EA6AE31B9159D15B0A22D2199E228A108`. Her iki log şablonu ve etiket EXE içinde doğrulandı.
- Test betiği üretimdeki eşleme, denetim ve paket bölümlerini geçici C++ programına alıyor. Dünya, kale, akış ve log bağımlılıkları test nesneleri. /Od /RTC1 ve /O2 geçti. Üç tekrarda beklenen 10 bayt ve sıfır ek log doğrulandı. Dört geçerli bayrak birleşiminde değerler bayt bayt eşleşti. Eksik yönetici, bulunamayan dünya, boş nesne, 0xFFFF, normal dünya, başka kale, seyrek ID, eksik alan ve geçerli bağlantı sınandı. Başarılı bağlantıda zamanlayıcı bir kez başlatıldı.
- Yama `5fbe804` tabanındaki geçici kopyalara uygulandı. İki CPP ve yeni başlık çalışma ağacıyla eşleşti. Yama SHA-256 `0EE148197831CB44688B50D2C4ACDB348F0146F55EFE1338C4ABE3F772AC51DC`.

## Release ve ana BinOut · 14 Aralık 2026

**Kale düzeltmesi Release içinde doğrulandı. Ana BinOut EXE güncellendi. SHA-256 eşleşti. Canlı test bekliyor.**

- Varsayılan Release profili için `tools/gen_ninja.py` ve `toolchain\ninja\ninja.exe -f build\build.ninja gameserver` kullanıldı. Yerel günlük `build/fortress-release.log`. Derleme 290/290 adımda çıkış kodu 0 ile tamamlandı. Son kontrolde `ninja: no work to do.` alındı.
- Üç kaynak dosyası çözüm yamasıyla eşleşti. EventArg.cpp ve SiegeFortressCommon.cpp 98. ve 109. adımlarda /O2 /GL /MT /GS ile derlendi. İki nesnenin de FortressWorld.h bağımlılığı ve aynı /RELEASE /LTCG /INCREMENTAL:NO bağlantısında bulunduğu doğrulandı. EXE içinde FortressWorld, binding_failed, unmatched, area_not_bound, world_link_mismatch ve zero_timers kayıtları bulundu. VC8 testleri /Od /RTC1 ve /O2 altında yeniden geçti.
- Türkiye saatiyle 20.15.55 itibarıyla hedef kilitsizdi. Sadece EXE değiştirildi. Boyut 5.943.296 bayt. Aktarım sonrası her iki dosyadan özetler yeniden hesaplandı.

| Dosya | SHA-256 |
|---|---|
| `build/bin/SR_GameServer.exe` | `3E059793E1F325DC23ACDC5E95DAF1243D55B4ADD2F03C617DF0603D3004BC6E` |
| `BinOut/Server_Bin/SR_GameServer.exe` | `3E059793E1F325DC23ACDC5E95DAF1243D55B4ADD2F03C617DF0603D3004BC6E` |
| Önceki FAST EXE yedeği `build/Fortress-Release-Backup-20261214-201554/SR_GameServer.exe` | `558D7460924611A25BF5FAA955AAF0F8D4F18DE2ACE37F35C02261E3D52044ED` |

BinOut PDB değiştirilmedi. Bu Release için dump incelemesinde eşleşen `build/bin/SR_GameServer.pdb` kullanılmalı. Sunucu başlatılmadı. Başlangıçta FortressWorld logundan kale kimliği, tekrarlı girişlerde yeni dump oluşumu ve geçerli kalelerin kuşatma süreleri kontrol edilmeli.

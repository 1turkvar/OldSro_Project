# SR_GameServer — Kapalı Bölge (`_RefRegionBindAssocServer`) Kaynaklı TriggeredActor Assert Dump Düzeltmesi

**Tarih:** 2026-12-19  
**Modül:** `SR_GameServer`  
**İlgili Dosya:** `SilkroadOnline/Server/SR_GameServer/TriggeredActor.cpp`  
**İncelenen Dump Dosyaları:** `SR_GameServer_[2026-12-19 15-30-01]_1.dmp`, `_2.dmp`, `_3.dmp`

---

## 1. Sorun Özeti

`_RefRegionBindAssocServer` tablosunda `AssocServer = 0` olarak kapatılmış bir haritaya/bölgeye ait `CTriggeredActor` (`MobShower` / `PortalMaker`) tetiklendiğinde, `SR_GameServer` tek bir olay için art arda üç `BSAssertFail()` minidump dosyası üretiyordu.

---

## 2. Kök Neden Analizi

1. `CRefRow::ReadRegion` (`SilkroadOnline/Server/ServerCommon/RefDataTeleport.cpp:202-205`), `_RefRegion` satırlarını yüklerken `ContinentName` için `FindAssocServerByAreaName` çağırır; `AssocServer == 0` döndüğünde bölge `CReferenceData::m_mapRegion` haritasına eklenmez.
2. Oyun çalışırken bir `CGameWorldLayer::Slot06` güncellemesi (`EventArg.cpp:851`) üzerinden `CTriggeredWaveSpawner::CTriggerData::Load` (`TriggeredActor.cpp:1594`) çağrıldığında `TriggerData_IsKnownRegion(m_wRegionID)` yalnızca `m_mapRegion` haritasını kontrol eder.
3. Bölge kapalı olduğu için `TriggerData_IsKnownRegion` `FALSE` döner ve şu 3 ardışık assert tetiklenir:
   - `CTriggeredWaveSpawner::CTriggerData::Load` (`TriggeredActor.cpp:1596`) -> `BSAssertFail()` (`_1.dmp`)
   - `CTriggeredActor::Trigger` (`TriggeredActor.cpp:917`) -> `Initialize()` `0` döndüğü için `BSAssertFail()` + `m_dw94 = 4` (`_2.dmp`)
   - `CTriggeredActor::Trigger` (`TriggeredActor.cpp:926`) -> `m_dw94 != 1` kontrolünde `BSAssertFail()` (`_3.dmp`)

---

## 3. Uygulanan Çözüm

`SilkroadOnline/Server/SR_GameServer/TriggeredActor.cpp` içinde:

1. **`CTriggeredWaveSpawner::CTriggerData::Load` ve `CTriggeredPortalMaker::CTriggerData::Load`:**
   - `TriggerData_IsKnownRegion(m_wRegionID)` (ve portal hedefi için `m_wTargetRegionID`) kontrolü `Pos_X` / `DestPos_X` parametre varlığı kontrolünden ayrıldı.
   - Bölge `m_mapRegion` içinde yoksa `BSAssertFail()` ile dump üretmek yerine `GameLog_WriteOnceKey(GLOG_TRIGGER, ...)` ile tek seferlik uyarı logu yazılıp `return 0;` ile güvenli çıkış yapıldı.
2. **`CTriggeredActor::Trigger`:**
   - `!m_dw94 && !Initialize()` başarısız olduğunda `BSAssertFail()` yerine `GameLog_WriteOnceKey(GLOG_TRIGGER, ...)` ile loglanıp `m_dw94 = 4; return;` yapıldı; böylece aynı çağrı içinde `m_dw94 != 1` assert zinciri de önlendi.

---

## 4. Doğrulama

- **Derleme:** `.\build.cmd FAST=1 gameserver` komutu ile `493/493` adım hatasız derlendi ve `build\fast\bin\SR_GameServer.exe` linklendi.
- **Canlı Test Kontrol Listesi:**
  - `_RefRegionBindAssocServer` üzerinde `AssocServer = 0` olan haritalarda event/trigger tetiklendiğinde `Dump\` klasörüne yeni `.dmp` yazılmadığının doğrulanması.
  - `GameLog` dosyasında yalnızca bir kez `TRIGGER` uyarı satırının (`unknown region=...` ve `Initialize failed`) kaydedildiğinin kontrol edilmesi.

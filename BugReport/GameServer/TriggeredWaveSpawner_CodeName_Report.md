# SR_GameServer — `CTriggeredWaveSpawner` Eksik `CodeName` Çökme Raporu

## 1. Özet

- **Hedef İkili:** `SR_GameServer.exe` (`BinOut\Server_Bin`)
- **İncelenen Dump:** `BinOut\Server_Bin\Dump\SR_GameServer_[2026-12-10 20-30-01]_1.dmp`
- **Semboller:** `BinOut\Server_Bin\SR_GameServer.pdb` ile çözüldü
- **İstisna:** `0xE06D7363` (C++ Exception / `_CxxThrowException`), `TID=13664`, `Addr=0x7671D6B4` (`KERNELBASE.dll`)
- **Durum:** İstemci/kod tarafındaki çökme koruması (`TriggeredActor.cpp`) ve `GameLog` takibi uygulanıp `build.cmd FAST=1 gameserver` ile derlendi (`exit code 0`); eksik `CodeName` kaydının veritabanında/tetikleyici verisinde tespiti için canlı sunucu testi bekleniyor.

---

## 2. Dump Çağrı Yığını (PDB ile Doğrulanmış)

```text
KERNELBASE.dll!0x7671d6b4
  <- SR_GameServer.exe!_CxxThrowException+0x46 [throw.cpp:161]
  <- SR_GameServer.exe!BSAssertFail+0x6e [JMX_Library/BSLib/BSDebug.cpp:362]
  <- SR_GameServer.exe!CTriggeredWaveSpawner::CTriggerData::Load+0xb7 [SilkroadOnline/Server/SR_GameServer/TriggeredActor.cpp:1555]
  <- SR_GameServer.exe!CTriggeredWaveSpawner::AddWaveData+0xda [SilkroadOnline/Server/SR_GameServer/TriggeredActor.cpp:1713]
  <- SR_GameServer.exe!TriggeredActor_InitializeSteps<CTriggeredMsgSender>+0x9b [TriggeredActor.cpp:1612]
  <- SR_GameServer.exe!CTriggeredWaveSpawner::Initialize+0x10 [TriggeredActor.cpp:1720]
  <- SR_GameServer.exe!CTriggeredActor::Trigger+0x17 [TriggeredActor.cpp:894]
  <- SR_GameServer.exe!CTriggeredActorMgr::Trigger+0x83 / +0xcd [TriggeredActor.cpp:1106, 1115]
  <- SR_GameServer.exe!CTriggeredActorMgr::Update+0xa9 [TriggeredActor.cpp:1053]
  <- SR_GameServer.exe!CGameWorldLayer::Slot06+0xd8 / +0x18f [SilkroadOnline/Server/SR_GameServer/EventArg.cpp:847, 863]
```

---

## 3. Kök Neden

1. `CTriggeredWaveSpawner::Initialize()` (`TriggeredActor.cpp:1718-1721`) çalıştığında `"MobShower"` adımları `CTriggeredWaveSpawner::AddWaveData()` (`TriggeredActor.cpp:1699-1715`) üzerinden yüklenir.
2. `AddWaveData()` içindeki `CheckRefObjCodeName(*pStep->FindParam("CodeName"))` kontrolü geçmesine rağmen, `CTriggeredWaveSpawner::CTriggerData::Load()` (`TriggeredActor.cpp:1549-1557`) içinde:
   ```cpp
   const BYTE* pRefObj = GameReferenceData_FindObjByCodeName(GetSingleton_CGameReferenceData(),
                                                             *m_pStep->FindParam("CodeName"));
   if (!pRefObj)
   {
       LogPrintf(0x2000000, "CTriggerData(CTriggeredWaveSpawner): Reference data not exists! %s",
                 m_pStep->FindParam("CodeName")->c_str());
       BSAssertFail();
       return 0;
   }
   ```
   `GameReferenceData_FindObjByCodeName(...)` çağrısı `NULL` döndürdüğünde (ilgili `CodeName` `_RefObjCommon` içinde yoksa veya devre dışıysa), kod `BSAssertFail()` çağırarak `_CxxThrowException` (`0xE06D7363`) fırlatıyor ve `SR_GameServer.exe`'yi çökertiyordu.
3. Ek olarak `AddWaveData()` (`TriggeredActor.cpp:1711-1713`), `pData->Load()` dönüş değerini kontrol etmeden `m_queueData.push_back(pData)` yapıyordu; bu da başarısız yüklemede `m_dwRefObjID == 0` olan yarım kalmış bir nesnenin kuyruğa girmesine yol açıyordu.
4. `20:30:01` çökme anındaki `FatalLog` kaydı `23:09` yeniden başlatması sonrasında dosyada yer almadığı için hangi `CodeName` değerinin eksik olduğu eski logdan okunamadı.

---

## 4. Uygulanan Çözüm

1. **`TriggeredActor.cpp` Çökme Koruması:**
   - `CTriggeredWaveSpawner::CTriggerData::Load()` içinde `pRefObj == NULL` durumunda `BSAssertFail()` kaldırıldı; bunun yerine `LogPrintf(0x2000000, ...)` ve `GameLog_WriteOnceKey(GLOG_TRIGGER, m_pStep, "TRIGGER", "CTriggeredWaveSpawner missing _RefObjCommon CodeName=%s", pszCodeName)` ile kayıt düşülüp `return 0;` yapılıyor.
   - `CTriggeredWaveSpawner::AddWaveData()` içinde `if (!pData->Load()) { delete pData; return 0; }` kontrolü eklendi; geçersiz adım bellek sızıntısı ve boş nesne olmadan güvenli biçimde atlanıyor.
2. **`GameLog` Takibi (`GameLog.h` / `GameLog.cpp`):**
   - `SR_GameServer` çalışma dizininde `GameLog\SR_GameServer_YYYYMMDD_HHMMSS.log` dosyasına yazan, thread-safe, 32 MB dosya bölmeli, `GameLog.ini` destekli log sistemi eklendi.

---

## 5. Canlı Sunucuda Yapılacaklar

1. `build\fast\bin\SR_GameServer.exe` (ve `SR_GameServer.pdb`) dosyasını `BinOut\Server_Bin` içine kopyalayın (`build_binout.bat` veya manuel kopya).
2. Aynı tetikleyici/zindan adımı çalıştığında `GameLog\SR_GameServer_*.log` içinde `[TRIG] CTriggeredWaveSpawner missing _RefObjCommon CodeName=<AD>` satırını okuyun.
3. Loglanan `<AD>` değerini veritabanındaki `_RefObjCommon` (`Service = 1` ve `CodeName128 = '<AD>'`) ile tetikleyici/event verisi arasında eşleştirip eksik kaydı tamamlayın.

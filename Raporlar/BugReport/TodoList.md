# OldSro_Project — Çalışma Özeti ve TodoList

Bu belge, proje genelinde şu ana kadar tamamlanan işleri, derleme/commit durumlarını ve canlı test bekleyen maddeleri özetler.

---

## 1. Tamamlanan İşler (Kod, Analiz ve Decompile)

### A. İstemci (`sro_client.exe`) — Eski Arayüzler (`OldWnd` & `CUIWindowSwitch`)
- [x] **Decompile Referansları:** `v188` (`v188_Client_Decompile`) ve `ECSRO` (`ECSRO_Client_Decompile`) istemcileri Ghidra + REA ile decompile edilip analiz edildi.
- [x] **Eski Arayüz Anahtarları ve Düzeltmeler (`29689ad`, `56de0f1`):**
  - `CUIWindowSwitch` üzerinden Old Alchemy (arka plan, paket/artı basma akışı), Old Item Mall (`F10` satın alma, çerçeve, ESC kapatma), Old UnderBar (slot/auto-attack kilidi ve `2b40ae4` ile Auto Potion uyumu), Old Tooltip, Old Combat Log, Old Exchange, Old Skill Name, Old Target ve Old Login uyarlandı.

### B. İstemci (`sro_client.exe`) — Hata Ayıklama, Dump ve Render Düzeltmeleri
- [x] **İstemci Bug Raporu ve Dump Düzeltmeleri (`e985f1d`, `9f29276`):**
  - P0/P1/P2 hataları giderildi, `CStreamingMusicPlayer` null buffer çökmesi ve `CGInterface.cpp` null kontrolleri düzeltildi.
- [x] **Gelişmiş `ClientLog` Sistemi (`2b40ae4`):**
  - `Log\sro_client_YYYYMMDD_HHMMSS.log` çıktısı veren, kategorili (`INFO`, `WARN`, `ERR`, `NET`, `UI`, `RENDER`, `AUDIO`, `ASSET`), `ClientLog.ini` destekli ve `ClientLog_WriteOnceKey` tekrar önleyicili log altyapısı eklendi.
- [x] **Samarkand Kırmızı/Mavi Pot Şişesi Render Hatası (`a758145`):**
  - `ClientLog` ile `SamarKand_buil_33` (`samarkand_potion_etc01.bsr`, `id=40`) materyalinde `src=15, dst=15, aref=148, afunc=4` bozuk `ModDataMtrl` değerleri tespit edildi.
  - `SilkroadOnline/Client/client/Core/CRTModMtrl.cpp` içinde `bCorruptMtrlState` (`state19 >= 14 || state20 >= 14`) durumunda `ALPHAFUNC = D3DCMP_GREATEREQUAL`, `ALPHAREF = mesh->state24` (`148`) uygulanıp bozuk blend (`fogBlock`) atlanarak siyah 4x4 bloklar/titreme ve şeffaf-boş görünüm düzeltildi.
- [x] **High Grafik Ayarlarında Su Yansıması / Yeşil-Düz Renk Hatası (`a758145`):**
  - `SilkroadOnline/Client/Landscape/MapEngine/SWorld.cpp` içinde:
    - `D3DFMT_V8U8` bump dokusu için `D3DTOP_BUMPENVMAPLUMINANCE` yerine `D3DTOP_BUMPENVMAP` kullanıldı.
    - `DrawReflectionTexture` hedef temizlemesi (`D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER`, `m_dwFogColorSqrt`) ve `m_pReflectionDepth` (`D3DMULTISAMPLE_NONE`) düzeltildi.
    - Ters kalan `D3DXPlaneFromPoints` kesme düzlemi (`y >= fWaterHeight`) düzeltildi.

### C. Sunucu (`FarmManager` & `SR_GameServer`) — Decompile, Dump ve Log
- [x] **Üçlü `FarmManager.exe` Decompile & Karşılaştırma:**
  - `ServerFile274\FarmManager.exe` → `decompile_server_files\farm` (`5087` fonksiyon)
  - `Files_BR\FarmManager.exe` → `decompile_server_files\farm_br` (`5123` fonksiyon)
  - `Files_JSRO\Files\FARMMANAGER.exe` → `decompile_server_files\farm_jsro` (`4914` fonksiyon)
  - `unhandled msg received CFarmManagerMainProcess : (Massive)Ack:0x306` uyarısının `OnCordEstablished` içinden `GlobalManager`'a `0x6306` gönderilip `0xA306` cevabı için handler olmamasından kaynaklandığı doğrulandı (`farm_jsro` ile birebir aynı).
- [x] **`CFarmManagerMainProcess` `0xA306` Boş Handler (`07c4a27`):**
  - `JMX_CommonServers/FarmManager/FarmManagerMainProcess.h` ve `.cpp` içine `FARM_MSG_MODULE_VERSION_ACK = 0xA306` ve boş `OnMsg_A306` eklendi; `build.cmd FAST=1 farm` ile derlendi (`exit code 0`).
- [x] **`SR_GameServer` Dump Analizi (`BugReport/GameServer/TriggeredWaveSpawner_CodeName_Report.md`):**
  - `SR_GameServer_[2026-12-10 20-30-01]_1.dmp` analiz edildi: `CTriggeredWaveSpawner::CTriggerData::Load` (`TriggeredActor.cpp:1555`) içinde eksik `_RefObjCommon` `CodeName` nedeniyle `BSAssertFail()` çağrısının sunucuyu düşürdüğü tespit edildi.
- [x] **`TriggeredActor.cpp` Çökme Koruması ve Profesyonel `GameLog` Sistemi (Commit bekliyor):**
  - `TriggeredActor.cpp`: `BSAssertFail()` kaldırılıp `GameLog_WriteOnceKey` ile loglanarak `return 0;` yapıldı; `AddWaveData` içinde `!pData->Load()` bellek temizliği eklendi.
  - `SilkroadOnline/Server/SR_GameServer/GameLog.h` & `GameLog.cpp`: `GameLog\SR_GameServer_YYYYMMDD_HHMMSS.log`, `GameLog.ini`, 32 MB rotasyon, `GameLog_WriteOnceKey` ve `GameLog_LogException` eklendi; `GameServer.cpp` ve `targets.py` bağlandı; `build.cmd FAST=1 gameserver` ile derlendi (`exit code 0`).

---

## 2. Yapılacaklar (TodoList)

- [ ] **İstemciyi `BinOut\Client_Bin` içine kopyala:** Açık `sro_client.exe` kapalıyken `build_binout_sro_client.bat` çalıştır (son `SWorld.cpp` su yansıması düzeltmesi kopyalanırken dosya kilitliydi).
- [ ] **Sunucu ikililerini `BinOut\Server_Bin` içine aktar:** `build_binout.bat` ile (veya manuel kopyalayarak) güncel `FarmManager.exe` ve `SR_GameServer.exe` / `.pdb` dosyalarını `BinOut\Server_Bin` altına taşı.
- [ ] **Canlı Oyun Testi — İstemci:**
  - Giriş ekranında su yüzeyinde gemilerin ve kayaların yansımasını doğrula.
  - Samarkand pot şişelerinde (`SamarKand_buil_33`) hem siyah 4x4 blokların olmadığını hem de şişelerin dolu/temiz göründüğünü doğrula.
- [ ] **Canlı Sunucu Testi — `FarmManager` & `SR_GameServer`:**
  - `FarmManager` açılışında `(Massive)Ack:0x306` uyarısının kesildiğini doğrula (ileride `0x6306` gönderiminin tutulup tutulmayacağına karar ver).
  - `GameLog\SR_GameServer_*.log` çıktısını kontrol et; `[TRIG] CTriggeredWaveSpawner missing _RefObjCommon CodeName=...` satırı düşerse ilgili veritabanı/trigger kaydını düzelt.
- [ ] **Git Commit:** `SR_GameServer` (`GameLog.h`, `GameLog.cpp`, `GameServer.cpp`, `TriggeredActor.cpp`, `targets.py`) ve `BugReport\` dosyalarını commit et.

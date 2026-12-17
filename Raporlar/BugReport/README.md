# OpenVSRO `docs/` ve `OldSro_Project` Hata Analiz Raporu

Bu klasör, `https://github.com/OpenVSRO/OpenVSRO/tree/master/docs` (`master` commit `438cdc709afe55e323c835a49fc3a654b6e18c54`) altındaki tüm belgelerin incelenmesi ve `OldSro_Project` kaynak kodu ile karşılaştırılması sonucu modül bazında klasörlenmiştir.

## Genel Envanter

- **`docs/original-bugs/` toplam `.md` dosyası (`README.md` hariç):** `348` (`README.md` tablosunda `281`, ek `.md` dosyaları `67`)
- **`OldSro_Project` kaynak kodunda `// BUG(<ID>)` işareti bulunan benzersiz hata ID'si:** `865`
- **Dokümante edilip kodda `// BUG(<ID>)` işareti bulunmayan ID:** `1` (`SMCUD-004`)

## Klasör Yapısı ve Raporlar

| Klasör / Dosya | Kapsam | Kayıt Sayısı |
|---|---|---:|
| [vSRO 1.188 internet hata envanteri](2026-12-12_vSRO188_Internet_Hata_Envanteri.md) | İnternet bildirimleri, OldSro kaynak durumu ve savunma öncelikleri | 21 konu |
| [DuckSoup karşılaştırmalı hata raporu](2026-12-12_DuckSoup_Karsilastirmali_Hata_Raporu.md) | vSRO188 paket denetimleri ile OldSro istemci ve sunucu kaynakları | 4 açık bulgu |
| [2026-12-11 Proje Hata Raporu](2026-12-11_Proje_Hata_Raporu.md) | Güncel çalışma ağacında istemci, sunucu, dağıtım ve CI bulguları | 8 |
| [01_Critical_Crash_And_Major_Bugs.md](01_Critical_Crash_And_Major_Bugs.md) | Tüm modüllerdeki `crash`, `major`, `hang`, `medium` hatalar | 20 |
| [Client/Client_Bugs_CL.md](Client/Client_Bugs_CL.md) | `sro_client` (`CL-*`, `LD-*`) + `HANDOVER_client_port.md` notları | 66 |
| [GameServer/GameServer_Bugs_GS.md](GameServer/GameServer_Bugs_GS.md) | `SR_GameServer` (`GS-*`) | 183 |
| [GameServer/GameServer_Fixes_And_Hotfixes.md](GameServer/GameServer_Fixes_And_Hotfixes.md) | `VSRO-Code-Fixes.md` + `ground-teleport.md` + `temple-gate-names.md` | — |
| [GameServer/TriggeredWaveSpawner_CodeName_Report.md](GameServer/TriggeredWaveSpawner_CodeName_Report.md) | Mevcut GameServer dalga üretici raporu | — |
| [ShardServer/ShardServer_Bugs_SM.md](ShardServer/ShardServer_Bugs_SM.md) | `SR_ShardManager` (`SM-*`, `DB-*`) | 43 |
| [GatewayServer/GatewayServer_Bugs_GW_GWCERT.md](GatewayServer/GatewayServer_Bugs_GW_GWCERT.md) | `GatewayServer` & Cert (`GW-*`, `GWCERT-*`) | 7 |
| [AgentServer/AgentServer_Bugs_AS.md](AgentServer/AgentServer_Bugs_AS.md) | `AgentServer` (`AS-*`) + XTrap notu | 2 |
| [GlobalAndSMC/GlobalManager_And_SMC_Bugs.md](GlobalAndSMC/GlobalManager_And_SMC_Bugs.md) | `GlobalManager`, `FarmManager`, `MachineManager`, `DownloadServer`, `SMC*` | 27 |
| [SharedLibs/Shared_And_Network_Bugs.md](SharedLibs/Shared_And_Network_Bugs.md) | `BSNET`, `NET`, `FW*`, `GFX`, `SEC`, `SOCK`, `THREAD` | 20 |
| [TodoList.md](TodoList.md) | Mevcut yapılacaklar listesi | — |

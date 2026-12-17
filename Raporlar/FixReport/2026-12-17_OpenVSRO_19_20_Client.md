# OpenVSRO v0.0.19 ve v0.0.20 istemci uyarlaması

17 Aralık 2026 · OldSro tabanı `bb798ee`. [Ön inceleme](../AnalizRaporu/2026-12-17_OpenVSRO_19_20.md) ve [değişiklik öncesi CSV](../AnalizRaporu/2026-12-17_OpenVSRO_19_20.csv) kaynak yollarını gösterir. Kapsam istemci, kullandığı ortak kütüphaneler ve derleme ayarlarıdır. Sunucu ve SMC hedefleri kapsam dışındadır.

## [v0.0.19](https://github.com/OpenVSRO/OpenVSRO/compare/v0.0.18...v0.0.19)

| Konu | Yapılan işlem |
|---|---|
| Pet toplama | [UpdatePetPickup](../../SilkroadOnline/Client/client/Objects/CDropItemManager.cpp) artık GID ile bulunan nesnenin tam türünü dönüşümden önce doğruluyor. Başka bir nesne aynı kimliği aldıysa bu petin işlemi atlanıyor. Nesne yoksa kayıtlı konum, varsa canlı konum kullanılıyor. 0x400 engeli korunuyor. |
| Kapanış | [targets.py](../../targets.py) içinde CGame.cpp, MsgStreamBuffer.cpp sonrasına ve SWorld.cpp önüne taşındı. Amaç dünya kapanırken doku yöneticisini erişilebilir tutmak. [SWorld::ResetWorldCaches](../../SilkroadOnline/Client/Landscape/MapEngine/SWorld.cpp) içindeki erken havuz temizliği de korundu. |
| Efekt ve ses | EffectEnumTables.cpp içinde 16 sonlandırıcı 0xFFFFFFFF oldu. PMLTagPools.h ve .cpp içindeki beş kimlik birlikte PML001–PML005 olarak değişti. CIItem.cpp içinde yedi ses yolu tek dizide toplandı. Küçük havai fişek için 4 ve 5 indeksleri kullanılıyor. |
| Sayısal sabitler | [d010632a](https://github.com/OpenVSRO/OpenVSRO/commit/d010632a) kamera, yazı tipi, ses, dünya, karakter, efekt ve navigasyon sabitleri aktarıldı. CPSCharacterSelect.cpp içindeki eski giriş ekranının sıfır ofseti korunuyor. |
| Mevcut çözümler | CGInterface::ClearMessageBoxReference içindeki boş işaretçi ve CIFPractice kontrolü, CNetProcessThird::OnFatigueTime ortak Greenbook eşikleri ve IModData::Serialize son dört bayt sınır kontrolleri korundu. |

Pet kontrolünün sadeleştirilmiş karşılığı

```cpp
CIGIDObject* pLive = CIGIDObject::GetGidObject(pCos->dwCosId);
if (pLive && !pLive->IsExactKindOf(&g_CICCosRuntimeClass))
    continue;
```

## [v0.0.20](https://github.com/OpenVSRO/OpenVSRO/compare/v0.0.19...v0.0.20)

- [CGame::LoadStartupOptions](../../SilkroadOnline/Client/client/Core/CGame.cpp) tanınan dil varsa tabloyu uygular. Eşleşme yoksa veya Language satırı eksikse CLIENT_DEFAULT_LANGUAGE devreye girer. Varsayılan 4, Türkçe 7, boş değer genel yedek seçimi kapatır. CLIENT_UI_LANGUAGE metin sütununu bağımsız seçmeye devam eder. Yerel Vietnam davranışı korundu. Yalnız by12C temizlenir. Üst projenin bu pakette İngilizce giriş bayraklarını da değiştiren davranışı alınmadı.
- Derleme seçeneği yalnız CGame.cpp için üretildi. build.cmd ve dört IDE projesi güncellendi. [MapLoader.cpp](../../JMX_Library/NavMesh_new/MapLoader.cpp) açı sabitini güncelledi. Boş dungeoninfo.txt ve isteğe bağlı olay bölgesi desteği zaten vardı. SSiegeFortressRecord.cpp içinde icon önekini ikinci kez eklemeyen yerel çözüm korundu.
- [CPFileManager::WriteRaw](../../JMX_Library/gfx/GFXFileManager/CPFileManager.cpp) dosya boyutu ve konumu üst projedeki gibi işaretli 64 bit karşılaştırıyor. Alan boyutları aynı kaldı.

```cpp
if ((__int64)m_qwFileSize <= (__int64)m_qwIoPos)
    m_qwFileSize = m_qwIoPos;
```

## Derleme ve BinOut

VC++ 2005 SP1 x86 ile `python -I tools/gen_ninja.py FAST=1` ve `toolchain\ninja\ninja.exe -j 6 -f build/fast/build.ninja client gfxfilemanager` başarılı. İlk derleme C4099, C4244 ve C4996 uyarıları verdi. Aynı çalışma alanında görüntüleme ve lonca değişiklikleri de bulunuyordu. Eşzamanlı derleme bittikten sonra Ninja tekrar çalıştırıldı ve bekleyen hedef kalmadı. BinOut/Client_Bin dosyaları bu ortak çalışma ağacının FAST çıktılarıyla zaten eşleştiği için yeniden kopyalanmadı.

| Dosya | 17 Aralık kontrolündeki SHA-256 |
|---|---|
| sro_client.exe | `18D777A6A0E80D77234759A71F6630CD9A68B5782B593C9A3BDDDFC46052990B` |
| sro_client.pdb | `9388B9D2FBA8FA1A94F80428F89FC18E648787E02D7D8A7EF4571430AF390074` |
| GFXFileManager.dll | `DE0965176699E2A5C09DDF846424B3A2BA60AC6DBB5F10645278727C70DD8AE4` |
| GFXFileManager.pdb | `447DD250A2726E07A0462425B1EEB67ECDF60A66852A07C1CE3FEBEA4AD25B7B` |

## Doğrulama

[tools/tests/openvsro_19_20.ps1](../../tools/tests/openvsro_19_20.ps1) üretim kaynaklarından dil işlevlerini, petin konum seçimini ve dosya boyutu karşılaştırmasını alır. Basitleştirilmiş nesnelerle VC8 üzerinde çalıştırır.

| Kontrol | Sonuç |
|---|---|
| Türkiye, Kore, Vietnam, bilinmeyen ve eksik dil | Varsayılan 4, 7 ve kapalı derlemelerinin üçü geçti |
| Canlı nesne taklidi, eksik nesne, yanlış tür, 0x400 | Beklenen konum veya atlama doğrulandı |
| Dosya boyutu | Normal büyüme, daha kısa yazım ve iki yüksek bit sınırı geçti |
| Kaynak ve bağlantı listesi | 16 sonlandırıcı, iki dosyadaki beş etiket ve FAST CGame.obj → SWorld.obj sırası doğrulandı. Ayrı karşılaştırmada v0.0.19 farkındaki en az 12 ondalık haneli 26 sayı kendi yerel dosyalarında bulundu. |

Tekrar testinde aynı test EXE adı LNK1104 verdi. Her dil varyantına ayrı çıktı adı verildi, üçü de yeniden geçti. git diff --check temiz. Canlı oyun, gerçek PK2 yazımı ve Release kapanışı test edilmedi. Oyun içi kontrolde karakterle bölge değiştirip çıkış, giriş ekranında çıkış, pet toplama, kale bayrağı, Türkçe satır kaydırma ve eski karakter seçimi sınanmalı. Bağlantı listesi tek başına yıkıcıların çalışma sırasını kanıtlamaz.

# GameServer başlangıcında bölge durumunun ertelenmesi

18 Aralık 2026 · [Dump incelemesi](../AnalizRaporu/2026-12-18_GameServer_Baslangic_Dump.md) · [Regresyon testi](../../tools/tests/region_startup.ps1)

## Hata

18:35:24'te aynı durum değişikliği üç dump oluşturdu. [OnServerBodyStateChanged](../../SilkroadOnline/Server/SR_GameServer/MainProcess.cpp#L178) eski durum 5 iken dünya yüklenmeden SetGameServerOnline(16, FALSE) çağırdı. İki FindWorld(1) araması ve aradaki NULL kontrolü üç BSAssertFail üretti. Üretimdeki yeni durum numarası bilinmiyor. Testte 5 dışındaki durumu temsil etmek için 4 kullanıldı.

## Düzeltme

[WorldLayerObjContainer.cpp](../../SilkroadOnline/Server/SR_GameServer/WorldLayerObjContainer.cpp#L465) artık bölge güncellemesinde FindWorld kullanmıyor. Genel FindWorld doğrulaması korundu. Hazır durumda dünya 1 haritası tek aramayla bulunuyor. Hazır olmayan durumda her WORD kimliği için yalnız son bildirim tutuluyor. Kuyruk yerine sınırlı 64 KiB durum tablosu kullanıldı. Saklanan veriler sunucu veya bölge işaretçisi içermiyor. CMap nesnesinin alan düzeni değişmedi.

```cpp
RegionStateGuard guard;
CWorldMap* world = s_regionsReady && g_pMap ? g_pMap->FindWorldMap(1) : NULL;
if (!world)
{
    s_pendingRegionState[wBodyID] = bOnline ? REGION_PENDING_UP : REGION_PENDING_DOWN;
    return 0;
}
return ApplyRegionState(*world->GetRegions(), wBodyID, bOnline);
```

[InitializeStructures](../../SilkroadOnline/Server/SR_GameServer/WorldLayerObjContainer.cpp#L356) bütün haritaları hazırladıktan sonra kayıtlar aynı kilit altında uygulanır. Yükleme başarısızsa hazır durumu açılmaz. Dünya 1 zorunlu olduğu için eksikse yükleme hata ile döner. [Clear](../../SilkroadOnline/Server/SR_GameServer/WorldLayerObjContainer.cpp#L245) haritalar silinmeden önce eski bildirimleri ve hazır durumunu temizler.

[CreateRegion](../../SilkroadOnline/Server/SR_GameServer/WorldMap.cpp#L212) bölgeye sunucunun sıra numarasını veriyor. [ApplyRegionState](../../SilkroadOnline/Server/SR_GameServer/WorldLayerObjContainer.cpp#L213) bildirimdeki kimliği [CollectGameServerIDs](../../SilkroadOnline/Server/SR_GameServer/Game.cpp#L627) tablosundan bu numaraya çeviriyor. Tanımsız kimlik ve boş bölge atlanıyor. [İlk sunucu listesi](../../SilkroadOnline/Server/SR_GameServer/Game.cpp#L3654) daha önce bildirilen çevrimiçi sunucuyu ikinci kez eklemiyor.

## Test sonuçları

```powershell
& ./tools/tests/region_startup.ps1
cmd.exe /d /c "call toolchain\env.cmd && toolchain\ninja\ninja.exe -j 6 -f build/build.ninja build/bin/SR_GameServer.exe"
```

VC8 testi önceki d477259 sürümünün SetGameServerOnline işlevini ve güncel kaynaklardan alınan bildirim, sunucu listesi, bölge ve harita işlevlerini çalıştırır. Sertifika bağlantısı, gerçek harita dosyaları, bölge nesneleri ve dump yazıcısı test nesneleriyle temsil edilir. BSAssertFail çağrıları sayılır.

| Senaryo | Gözlenen sonuç |
|---|---|
| Dünya olmadan sunucu 16 çevrimdışı | Eski kod 3 assert, yeni kod 0 |
| Eksik dünya, başarısız yapı yükleme, ardından başarı | Hazır olana kadar yazma yok. Başarıda son değer bir kez uygulandı |
| Yerel 5 → 4 → 5, uzak sunucu giriş, yinelenen ilk liste, ayrılma, tekrar giriş | Aynı sunucu bir kez kayıtlı. Diğer bölgeler korunuyor |
| Bilinmeyen kimlik, 65535 sınırı, boş bölge, iki kez temizleme | Yanlış bölgeye yazılmadı. Eski değer yeniden yüklemeye taşınmadı |
| 40 yükleme döngüsünde ayrı iş parçacığından 80.000 bildirim | Son durum her döngüde doğru, 0 assert |

## Derleme ve dağıtım

Release x86 VC8, Ninja 3/3 tamamlandı. İkinci kontrolde bekleyen derleme işi yoktu. BinOut/Server_Bin içinde yalnız SR_GameServer.exe ve SR_GameServer.pdb güncellendi. [SHA-256 kayıtları](2026-12-18_GameServer_Region_Startup.sha256) kaynak çıktılarla eşleşti. RSDS GUID A7F986F9-1404-4EF4-A587-DD7EB77F5DF1 ve Age 7, EXE ile PDB arasında tutarlı.

Geri dönüş gerekirse GameServer kapalıyken `build/revert-gs-region-7f2b62c5-5035-443d-be27-5e52ac4e5446` klasöründeki önceki Age 6 çiftini birlikte geri yükleyin.

## Canlı kontrol

19:08:55 oturumu eski Age 6 sürümüne ait. Bu oturumun sorunsuz başlaması yeni sürümün test sonucu sayılmadı. Aktarım sırasında Dump klasöründe dosya yoktu. Sunucu zinciri kapalı olduğundan Age 7 ile canlı başlangıç ve oyuncu girişi doğrulanmadı. Bir sonraki açılışta GameLog içinde InitializeLocalData() Succeeded ve FatalLog içinde SR_GameServer is initialized successfully kayıtlarıyla birlikte yeni dump oluşmadığını kontrol edin. Servis açıldığında bölge girişi ve varsa ikinci GameServer bağlantısı ayrıca sınanmalı.

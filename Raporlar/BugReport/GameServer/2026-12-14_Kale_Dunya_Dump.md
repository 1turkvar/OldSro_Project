# GameServer dump incelemesi · 14 Aralık 2026

**Sonuç** — 24 dump’ın tamamında kale bilgisi yazılırken dünya kimliği sıfır. Aynı süreçte üç ayrı giriş akışında dörder dünya sorgusu, sorgu başına iki assert kaydı üretilmiş. Bunlar 24 ayrı süreç çökmesi değil. İnceleme sırasında PID 2444 çalışmaya devam ediyordu.

## Kanıt

- Yerel `BinOut/Server_Bin/Dump` klasöründeki SR_GameServer 1–8 numaralı dosyalar 19.20.46, 9–16 numaralılar 19.25.03, 17–24 numaralılar 19.25.19–20. Hepsinde PID 2444, TID 9384, istisna 0xE06D7363, KERNELBASE.dll içinde 0x7552D6B4. Süreç başlangıcı 19.19.18.
- Dump ve BinOut EXE CodeView kaydı FAST PDB ile eşleşti. GUID `FF730FB8-1240-41DA-B0FC-1ACD2DBA3CFE`, Age 81. Adresler yalnız bu yapıda geçerli. İş parçacığı yığınındaki dönüş adresleri yerel DbgHelp sembolleri ve EXE çağrı hedefleriyle karşılaştırıldı. En üst Windows adresi tek başına neden kabul edilmedi.
- `CGame::EnterWorld` → `CGObjPC::OnTownGuardCreated` → `CGObjPC::SendFortressGuildInfo` → `CSiegeFortressMgr::WriteGuildInfo` → `CSiegeFortress::WriteGuildInfo`. Dört sorgunun dönüş adreslerinin hemen ardından 24/24 kayıtta `0x00010000` bulundu. Bu anahtarın alt 16 biti dünya 0, üst 16 biti katman 1. Kaynakta [SiegeFortressCommon.cpp](../../SilkroadOnline/Server/SR_GameServer/SiegeFortressCommon.cpp) 284–307, `MAKELONG(m_w10,1)` ile aynı anahtarı oluşturuyor. Yalnız 0xFFFF kontrolü sıfırı dışlamıyor.

| Dönüş adresi | Sorgu | İlk assert | İkinci assert |
|---|---|---:|---:|
| 0x57B12F | GetSiegeWorldSlot41 | 3 | 3 |
| 0x57B189 | GetSiegeWorldSlot42 | 3 | 3 |
| 0x57B20C | Sub5F89E0 | 3 | 3 |
| 0x57B25E | GetSiegeWorldSlot45 | 3 | 3 |

[EventArg.cpp](../../SilkroadOnline/Server/SR_GameServer/EventArg.cpp) 339–349 ve 504–512 içinde FindWorld sıfır kimlik için BSAssertFail çağırıp NULL döndürüyor. IsSiegeWorld boş sonucu ikinci kez bildiriyor. FAST derlemesinde ikinci çağrı sorgu işlevlerinin içine genişletilmiş. [BSDebug.cpp](../../JMX_Library/BSLib/BSDebug.cpp) içindeki BSAssertFail, dump seçeneği etkinken C++ istisnasını kendisi üretip yakalıyor. Eşleşen PDB satırı 360, güncel kaynakta aynı işlev 442–459. Kaynak satırları derlemeden farklı olabildiği için işlev ve adresler esas alındı.

## İlk kontrol ve düzeltme önerisi

[SiegeFortressMgr.cpp](../../SilkroadOnline/Server/SR_GameServer/SiegeFortressMgr.cpp) 115–140 ve 244–254 kayıtları yükleyip tüm kaleleri yazıyor. Kale nesnesinde m_w10 başlangıçta sıfır. EventArg.cpp 1783–1818 içinde REF_SIEGE_FORTRESS ve REF_REGION_BIND_ASSOC_SERVER çözülüp kale bulunursa SetWorldAndServer çağrılıyor. Bu eşlemenin hangi kale için neden eksik kaldığı dump'lardan kesinleştirilemedi. Başlangıçtaki Invalid Region kayıtlarıyla doğrudan bağ kurulamadı. A03’teki eksik lonca kaydı veya W06–W11 işlemleri bu çağrı zincirinde görünmüyor.

1. Dünya yüklemesi tamamlanınca eşleşmemiş kaleler için FortressID, referans grup adı, dünya ve sunucu eşlemesini bir defa kaydet. Kasıtlı kapalı kale ile eksik yapılandırmayı ayır.
2. Kale bilgisi yazarken geçersiz dünyayı sorgulama. Mevcut başarısızlık yolundaki iki BYTE(1) + DWORD(0) alan çiftini ve kale sayısını koru. Geçerli dünyaların kuşatma bilgisine dokunma. Genel assert ve dump mekanizmasını kapatma.
3. Eşleşmiş ve eşleşmemiş kalelerle tekrarlı girişte paket düzenini, kuşatma durumunu ve yeni dump sayısını kontrol et.

Salt okunur inceleme yapıldı. Kaynak, yapılandırma, sunucu süreci ve dump dosyaları değiştirilmedi. Canlı tekrar testi yapılmadı.

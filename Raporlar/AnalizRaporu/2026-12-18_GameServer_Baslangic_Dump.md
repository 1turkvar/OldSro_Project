# SR_GameServer başlangıcındaki üç dump

18 Aralık 2026, 18:35:24 · BinOut/Server_Bin/Dump · SR_GameServer_[2026-12-18 18-35-24]_1.dmp, _2.dmp ve _3.dmp

## Sonuç

Tek durum değişikliğinde dünya 1 hazır olmadan bölge durumunu güncelleme girişimi üç BSAssertFail kaydı üretti. Üç kayıtta PID 6668, TID 0x10AC ve C++ istisnası 0xE06D7363 aynı. İstisna verisi char* (oops). 0x7543D6B4 istisnanın yükseltildiği adres. 19:00:58 kontrolünde aynı süreç çalışıyordu ve klasörde üç dosya vardı. Haroeris çağrısı görülmedi.

## Kanıt

[Dağıtım listesindeki](../FixReport/2026-12-18_Haroeris.sha256) dört EXE/PDB özeti eşleşti. Dump ile SR_GameServer.exe ve PDB kimliği A7F986F9-1404-4EF4-A587-DD7EB77F5DF1, Age 6. Yükleme tabanı 0x00400000. Adresler yalnızca bu sürüm için geçerli. Minidump iş parçacığı yığını, PDB genel sembolleri ve EXE çağrı baytları karşılaştırıldı. Tam debugger yığın çözümü yapılmadı.

| Dosya | Dönüş adresi | Doğrulanmış neden |
|---|---|---|
| _1 | 0x0050D8EE | İlk FindWorld(1) araması başarısız. |
| _2 | 0x0050D890 | Çağıran işlev ilk NULL sonucunu yeniden assert ediyor. |
| _3 | 0x0050D905 | İkinci FindWorld(1) araması da başarısız. Ardından işlev 0 döndürüyor. |

Her adresten önceki E8 çağrısı 0x007BCF60 BSAssertFail adresini hedefliyor. Üç yığında da 0x00404C85 dönüş noktası ile 16 ve 0 argümanları mevcut. EXE'de çağrı hedefi 0x0050D820 CMap::SetGameServerOnline. İkinci parametre FALSE.

1. [OnMsg_A003](../../JMX_ServerFramework/ServerFramework/ServerProcessMain.cpp#L286) sertifika cevabında bekleyen durumu yerel veri yüklemesinden önce uygular. [SetServerState](../../JMX_ServerFramework/ServerFramework/ServerApp.cpp#L605) kendi sunucu kimliğini kullanır.
2. [OnServerBodyStateChanged](../../SilkroadOnline/Server/SR_GameServer/MainProcess.cpp#L178) eski durum 5 ve yeni durum 5 dışında olunca çevrimdışı bildirimini haritaya yollar. Yeni durumun sayısal değeri ayrıca doğrulanmadı.
3. [SetGameServerOnline](../../SilkroadOnline/Server/SR_GameServer/WorldLayerObjContainer.cpp#L400) aynı dünyayı tekrar tekrar sorgular. [FindWorld](../../SilkroadOnline/Server/SR_GameServer/EventArg.cpp#L342) dünya bulunamazsa kendisi de assert üretir.

GameLog/SR_GameServer_20261218_183524.log içinde ilk açılış 18:35:24.517, DB başlangıç başarısı 18:35:25.057, yerel veri yükleme başarısı 18:35:59.564. 2026-12-18_FatalLog.txt 18:36:00'da başarılı başlangıcı doğruluyor. Aynı iş parçacığı 18:37:27'de oyuncu girişini işledi. 18:45:01'deki ShardManager Battle Arena kaydı ayrı bir olay.

## Önerilen düzeltme ve doğrulama

Başlangıç sırasında dünya yoksa yalnızca bölge durumunu güncelleyen adımı ertele. Genel FindWorld kontrollerini koru. Dünya hazır olduğunda tek arama yap, harita ve bölge işaretçilerini doğrula. [Dünya oluşturulduktan sonraki mevcut eşitleme](../../SilkroadOnline/Server/SR_GameServer/Game.cpp#L3655) kendi sunucusunu dışladığı için yerel ve uzak sunucu durumlarını ayrı test et. Normal açılış, önceki durum 5 ile yeniden başlatma, ikinci GameServer bağlantısı ve bağlantı kaybında yanlış bölge durumu ve yeni dump oluşmadığını denetle.

Yalnızca inceleme yapıldı. Kaynak kod, BinOut ve çalışan süreçler değiştirilmedi.

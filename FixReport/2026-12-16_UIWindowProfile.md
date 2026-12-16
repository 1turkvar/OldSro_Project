# SR_Config ile 23 arayüz ayarı

16 Aralık 2026 · [Çözüm kodları ve testler](UIWindowProfile.patch) · [Ortak profil](../SilkroadOnline/UIWindowProfile.h) · [İstemci](../SilkroadOnline/Client/client/Windows/CUIWindowSwitch.cpp)

Önceki OldTooltip sürümünün canlıda çalıştığını kullanıcı doğruladı. Bu genişletme FAST ve Release olarak derlendi. BinOut durumu aşağıda. Canlı test bekliyor.

## SMC kullanımı

Grup 1 ve SMC_Plugin_SR_Config yetkisiyle **SR_Config → UI Window Switches (live) → Query** yolunu izle. Satırı seçip New value alanına 0 veya 1 gir. OldAlchemyTabCount yalnız 2 veya 4 kabul eder. Publish live veya Publish ile tek satırı onayla. Current sunucu dosyasındaki değeri gösterir. İstemcilerden teslim onayı alınmaz.

| Zaman | Alanlar | Etki |
|---|---|---|
| Oyun sırasında | OldTooltip, OldCombatLog, DisableTargetMenu, oldBuffWnd | Eşya açıklaması, sonraki hasar olayı, hedef menüsü, buff simgelerinin yerleşimi. DisableTargetMenu 1 olunca açık menü kapanır. |
| Karakter seçim sahnesi yeniden açıldığında | OldLogin | 1 Çin, 0 Avrupa sahnesini seçer. |
| Oyun arayüzü yeniden kurulduğunda | OldMainPopupTabs, OldUnderBar, OldQuest, OldWorldMap, OldItemMall, OldStallNetwork, OldEnchant, OldCos, OldExchange, OldSkillName, OldTarget | Devam eden takas, simya, mağaza ve pencere işlemlerinde görünüm değiştirilmez. |
| Oyun arayüzü yeniden kurulduğunda | OldAlchemyTabCount | Eski simyada 2 birleşik, 4 ayrı sekme. Pencere kurulurken seçilen sayı belleğin ayrılması ve sekme düzeni için birlikte kullanılır. |
| Oyun arayüzü yeniden kurulduğunda | NewExtQuickSlot, SroMacroBot, ItemLinking, AchievementTitleSystem | İstemci seçenekleri. Sunucu yetkileri, paket kodları ve ödül kuralları değişmez. |
| Salt okunur | OldGuild, OldCape | Eski lonca görünümü bağlı değil. Pelerin davranışı ortak eşya verisine ve PvP kurallarına bağlı. |

Başlangıçta oldBuffWnd 0, OldAlchemyTabCount 4, diğer düzenlenebilir satırlar 1. Mevcut OldTooltip.dat korunur. Geri dönüş için ilgili eski değeri yeniden yayımla.

## Dağıtım ve zamanlama

- [SMC](../JMX_CommonServers/Tools/ServiceManager/Plugins/SR_Config/SR_Config.cpp) yerel Server_Bin dizinine yazar. [GameServer](../SilkroadOnline/Server/SR_GameServer/Game.cpp) aynı dizinde çalışmalıdır. Her iki dosyada kilit, revizyon, biçim ve bozulma kontrolü vardır. Geçici dosya başarıyla yazıldıktan sonra eski kayıt değiştirilir. Hatalı profil çalışan sunucunun son geçerli değerini düşürmez.
- 0x36E9 üzerinde sürüm 1 iki baytlık OldTooltip mesajını korur. Sürüm 2 bir BYTE sürüm ve dört baytlık little-endian DWORD içerir. 1–20 arasındaki bitler ayarlara ayrıldı. Ayrılmış bitler, yanlış sürüm ve yanlış uzunluk reddedilir. GameServer girişte ve bir saniyelik kontrolde değişiklik gördüğünde profil gönderir. Önceki OldTooltip istemcisi beş baytlık mesajı atlar.
- Profil dünyaya girince ulaşır. Yeni kurulumda ilk karakter seçim ekranı mevcut değerle açılır. Next UI için profili aldıktan sonra oyun arayüzü yeniden kurulmalıdır. Yalnız alt pencereyi kapatmak yeterli değildir. İstemci, ertelenen değerleri EXE yanındaki UIWindowSwitch.cache dosyasında tutar. Aynı kurulumdaki kullanıcılar önbelleği paylaşır. Yazılamazsa ayarlar işlem belleğinde kalır ve günlükte UIWindowSwitch uyarısı oluşur. Bozuk önbellek için istemci kapalıyken dosyayı yedekleyip yeniden adlandır ve tekrar giriş yap.
- SQL, karakter kaydı ve seviye profili değiştirilmedi. Sunucu dosyalarını silmek yerine önceki ayarları yayımla.

## Doğrulama

VC++ 2005 SP1 x86 ile `toolchain\ninja\ninja.exe -f build\fast\build.ninja client gameserver smc_srconfig` hedefleri derlendi. Son kontrol bekleyen iş göstermedi. Mevcut C4309, C4996 ve C4244 uyarıları görüldü.

[Test betiği](../tools/tests/UIWindowProfile.ps1) izole dizinlerde çalışır. Profil ve iletişim testlerinin aynı dosyayı gördüğü ilk denemeden sonra dizinler ayrıldı. Tam tekrar başarılı.

- [Gerçek istemci sınıfı](../tools/tests/UIWindowProfile.cpp) ile 65 kontrol ve yeni işlemde 3 önbellek kontrolü geçti. Çizim ve günlük bağımlılıkları taklit edildi.
- [OldTooltip regresyonu](../tools/tests/LiveTooltip.cpp) 24 kontrolü geçti.
- [İleti testi](../tools/tests/UIWindowWire.cpp) kaynaklardan alınan gönderici ve alıcı gövdelerini sahte ağ ve pencere nesneleriyle çalıştırdı. 13 balon senaryosu, profilsiz açılış, iki sürüm, yeni oyuncu, tekrar ve geçersiz mesaj kontrolleri geçti.
- [Derlenen FAST DLL](../tools/tests/UIWindowPlugin.cpp) geçici SMC oturumunda 23 satır, kilitli alanlar, Grup 1, yetki kaybı, iptal, 2/4 sınırı ve dosyaları bağımsız değiştirme testlerini geçti.

Canlı kabul için iki istemcide hedef menüsü ve buff dizilimi, açık takas sırasında bekleyen seçim, tekrar girişte 2/4 simya sekmeleri, karakter seçim sahnesi, genişletilmiş kısayol tuşları ve sohbet bağlantıları kontrol edilmeli.

## Release ve BinOut kontrolü

Aktarım sonrası kontrol zamanı 2026-12-16 15:28:35 +03:00. VC++ 2005 SP1 x86 Release, 45/45 adım başarılı. Ninja tekrar kontrolünde bekleyen iş yok.

    toolchain\ninja\ninja.exe -f build\build.ninja client gameserver smc_srconfig

Üç Release EXE/DLL içinde CodeView GUID ve Age değerleri ilgili PDB dosyalarıyla eşleşti. Kaynak ve hedef SHA-256 özetleri aktarım sonrası ayrı ayrı hesaplandı. Altı dosyanın tamamı eşleşti.

| Release dosyası | BinOut hedefi | Release SHA-256 | BinOut SHA-256 | Durum |
|---|---|---|---|---|
| build\bin\sro_client.exe | BinOut\Client_Bin\sro_client.exe | F3CEEEB22F32FAD8FD3633893D3EC48AFE478B885AD5AC6C7DF2F3450748685E | F3CEEEB22F32FAD8FD3633893D3EC48AFE478B885AD5AC6C7DF2F3450748685E | Eşleşti |
| build\bin\sro_client.pdb | BinOut\Client_Bin\sro_client.pdb | AB874D149A4D6CD18D2C8AB4AD23D540B0B84EDB6AD1B59BBF5066CA417878DF | AB874D149A4D6CD18D2C8AB4AD23D540B0B84EDB6AD1B59BBF5066CA417878DF | Eşleşti |
| build\bin\SR_GameServer.exe | BinOut\Server_Bin\SR_GameServer.exe | 6EA6F4DE39E0081DE18BE7C18EE69298F48EB2D8389B6F0F867DF48293FCD013 | 6EA6F4DE39E0081DE18BE7C18EE69298F48EB2D8389B6F0F867DF48293FCD013 | Eşleşti |
| build\bin\SR_GameServer.pdb | BinOut\Server_Bin\SR_GameServer.pdb | 125C26CDC98A0433C5514D3C3678D8916521B4FD73E9FDBC65705A67CF95A4A0 | 125C26CDC98A0433C5514D3C3678D8916521B4FD73E9FDBC65705A67CF95A4A0 | Eşleşti |
| build\bin\SMPlugins\SR_Config.dll | BinOut\SMC_Bin\SMPlugins\SR_Config.dll | 278174E8FB59B66BA646673D91FD9385D238CD0E35562EDC95DBC6E600D50621 | 278174E8FB59B66BA646673D91FD9385D238CD0E35562EDC95DBC6E600D50621 | Eşleşti |
| build\bin\SMPlugins\SR_Config.pdb | BinOut\SMC_Bin\SMPlugins\SR_Config.pdb | 4CF5DA487766D3274D8DFBBBB7A8D5CF7315C38BB74F5EA4DF4EDC4442E1711D | 4CF5DA487766D3274D8DFBBBB7A8D5CF7315C38BB74F5EA4DF4EDC4442E1711D | Eşleşti |

Client, GameServer ve SR_Config ile eşleşen PDB dosyaları BinOut'a aktarıldı. İlk denemede kilitli olan dosyalar uygulamalar kapandıktan sonra değiştirildi. PID 18456 işlem öncesinde kapanmıştı. Önceki altı dosya build\UIWindowProfileBackup-20261216-152739401 dizininde yedeklendi ve özetleri [OldTooltip Release](2026-12-16_LiveTooltip.md) kaydıyla doğrulandı.

Yeni Release hedeflerinde sırasıyla UIWindowSwitch.cache, UIWindowSwitch.dat ve OldAlchemyTabCount izleri doğrulandı. Derleme günlüğü build\ui-release.log. C4309, C4996 ve C4244 uyarıları görüldü. Release SR_Config.dll geçici klasörde UIWindowPlugin.cpp testini geçti. Testin sabit çıktı etiketi FAST olsa da yüklenen DLL build\bin\SMPlugins\SR_Config.dll idi. Grup denetimi, 23 satır, kilitli alanlar, iptal, geçersiz değer, kayıt ve geri okuma kontrol edildi.

OldGuild ve OldCape salt okunur kaldı. Çalışan süreçler durdurulmadı. Canlı ayar yayımlanmadı. Canlı test bekliyor.

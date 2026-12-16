# SR_Config ve canlı OldTooltip

16 Aralık 2026 · [Anahtar envanteri](../AnalizRaporu/SR_Config_CUIWindowSwitch.md) · [Bu çalışmaya ait kaynak farkı](LiveTooltip.patch)

## Kullanım

1. İlk kurulumda eşleşen istemci, GameServer ve SR_Config.dll gerekir. Bu çalışma BinOut'a dağıtılmadı. Eski istemcinin yeni mesajı kabul edeceği doğrulanmadı. Sürüm pazarlığı yok.
2. Grup 1 ve SMC_Plugin_SR_Config yetkisiyle SR_Config → UI Window Switches (live) → Query → OldTooltip satırını seç.
3. New value alanına yeni görünüm için 0, klasik görünüm için 1 gir. Publish live ile onayla. Bu bölümde Stage ve Save all kullanılmaz. Geri dönüş için 1 yayımla.
4. SMC, kendi konumuna göre komşu Server_Bin klasörüne yazar. GameServer aynı dosyayı kendi EXE dizininden okumalı. Uzak veya ayrı dizindeki sunucular için otomatik çoğaltma yok. Dosyanın yazma iznini yöneticiyle sınırla. Grup denetimi eklentidedir.

## Akış ve sınırlar

- [SR_Config](../JMX_CommonServers/Tools/ServiceManager/Plugins/SR_Config/SR_Config.cpp) sorguda ve onaydan sonra Grup 1 denetimi yapar. [Dosya işlemleri](../SilkroadOnline/Server/ServerCommon/LiveTooltipFile.h) OldTooltip.dat.lock ile aynı anda tek yazara izin verir. Kayıt sürümü ve önceki değer eşleşirse geçici dosya yazılıp diske aktarılır ve atomik olarak değiştirilir. 16 baytlık dosyada biçim işareti, revizyon, değer ve basit bozulma kontrolü var. SQL ve LevelLimits.dat değişmez.
- [GameServer](../SilkroadOnline/Server/SR_GameServer/Game.cpp) bir saniyelik zamanlayıcıda okur. İlk geçerli profil ve değer değişimi bağlı oyunculara gönderilir. [Dünya girişinde](../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp) son geçerli profil ayrıca gönderilir. Başlangıçta dosya yoksa mesaj yoktur ve varsayılan 1 kalır. Eksik ya da bozuk dosya çalışan sunucunun son geçerli değerini silmez. Dosya silerek geri alma yapılmamalı.
- [Ortak tanım](../SilkroadOnline/LiveTooltip.h) için proje içinde yeni 0x36E9 seçildi. AgentServer 0x2209 zarfından gerçek kodu ve veriyi iletir. İç yük iki BYTE, sırasıyla sürüm 1 ve OldTooltip 0 veya 1. Tek yönlüdür. Query diskteki değeri gösterir. Teslim onayı ve otomatik tekrar gönderim yok.
- [İstemci](../SilkroadOnline/Client/client/Network/CNetProcessIn.cpp) uzunluğu, sürümü ve değeri denetler. Değişiklikte imleç altındaki görünür slot açık balonun sahibiyse ve ilişkili yardım açık değilse ShowTooltip çağrılır. Diğer durumlarda sonraki gösterim yeni değeri okur. OnLeaveGame ile varsayılan geri yüklenir.

## Doğrulama

Üç FAST hedefi başarıyla derlendi. Son Game.cpp değişikliğinden sonra SR_GameServer.exe yeniden bağlandı. Release ve BinOut güncellenmedi.

- VC++ 2005 SP1 x86 FAST hedefleri için toolchain ortamında `toolchain\ninja\ninja.exe -f build\fast\build.ninja client gameserver smc_srconfig` kullanıldı. İstemci derlemesinde mevcut NetProcessInInterface.cpp:1351 C4996 uyarısı görüldü.
- [VC8 testi](../tools/tests/LiveTooltip.cpp) geçici dizinde 24 kontrolü geçti. Varsayılan, iki yönlü geçiş, tekrar, iki alıcı ve yeni giriş simülasyonu, geçersiz değer ve sürüm, yazma kilidi, eski revizyon ve bozuk içerik sınandı.
- Geçici testte OnLiveTooltip gövdesi sahte mesaj ve pencere nesneleriyle 13 senaryoyu geçti. Tek yenileme, yanlış uzunluk, boş veya farklı hedef, görünürlük, sınıf, ikinci balon, ilişkili yardım ve aynı değer kontrol edildi. Gerçek arayüz çizimi sınanmadı.
- Yama, çalışma başlangıcındaki yerel kaynaklara göre üretildi. Daha önceki bağımsız düzenlemeleri içermez.
- Canlı kabul bekliyor. İki güncel istemcide aynı anda açık set veya soketli eşyada 1 → 0 → 1, boş slot, ilişkili yardım, yeniden giriş, Grup 1 dışındaki oturum ve SMC onay iptali kontrol edilmeli. Her eşyada ikinci balon beklenmez.

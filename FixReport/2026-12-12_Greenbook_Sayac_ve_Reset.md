# Greenbook sayaç, uyarı ve günlük reset düzeltmesi

Eski sayaç `WORD` olduğu için 65.535 saniyeden sonra taşıyordu. `22/23` saat eşikleri olan 79.200 ve 82.800 saniyeye ulaşılamıyordu. İstemcinin sayacı 60.000 saniyede duruyor ve uyarılar, ağ paketinden gelen eşiklerden ayrı bir saat çifti okuyordu.

## Yapılandırma

`BinOut/Server_Bin/server.cfg` içindeki `SR_ShardManager` bölümünde ayarlanır. Ayar başlangıçta okunur. `1` etkin, `0` kapalıdır. Satır yoksa önceki etkin davranış korunur. Dağıtılan ayar `1`, eşikler `22/23` saattir.

```text
GreenBook                       1
HourForMeterRateLevelFirst      22
HourForMeterRateLevelSecond     23
```

Kapalıyken sayaç ilerlemez, Greenbook kaynaklı ödül kesintisi uygulanmaz ve istemcide kitap simgesi, zaman uyarısı ve tooltip kaldırılır. ShardManager kapalı durumu eşiklerin ikisini de `0` göndererek bildirir. [Yapılandırma okuma](../SilkroadOnline/Server/SR_ShardManager/MainProcess.cpp) · [İstemci](../SilkroadOnline/Client/client/Network/CNetProcessThird.cpp)

## Kod değişiklikleri

ShardManager, eşikleri 32 bit saniye üzerinden değerlendirir. GameServer ve istemci aynı sınırları kullanır.

```cpp
static int User_GetMeterRateLevel(DWORD dwPlayTime)
{
    const BYTE* pbyHours = MeterRateConfig_GetStatic();
    if (dwPlayTime < 3600UL * pbyHours[0])
        return 0;
    return dwPlayTime >= 3600UL * pbyHours[1] ? 2 : 1;
}
```

```cpp
if (!MeterRateConfig_GetStatic()[0] || GetState() != USER_STATE_IN_GAME_WORLD1)
    return;
```

Gateway mevcut `_CertifyTB_User` satırından `AccPlayTime` değerini dört bayt okur. Süre Gateway, AgentServer, GlobalManager, ShardManager, GameServer ve istemci arasında `DWORD` taşınır. Çıkış yazımı gecikirse aynı gün tekrar girişte GlobalManager son çıkış anlık görüntüsünü de değerlendirir. Gece yarısı çevrimiçi sayaçlar sıfırlanır ve önceki tarihin süreleri tekrar girişe taşınmaz. Reset tablosu boşsa ilk işaret `INSERT` ile oluşturulur. [Sayaç](../SilkroadOnline/Server/SR_ShardManager/ClientManagerWorld1.cpp) · [Sertifikasyon çıktısı](../JMX_CommonServers/GatewayServer/CertifyDB.cpp) · [Oturum kaydı](../JMX_CommonServers/GlobalManager/ContentUser.cpp) · [SQL ve reset](../JMX_CommonServers/GlobalManager/GlobalManagerJobs.cpp)

```cpp
if (!ContentUser_IsNotToday(dwTime))
    user.PlayTime.dwPlayTime = min(dwPlayTime, 24UL * 3600);
```

Forum rehberi, `AccPlayTime` yazımını ayrı bir kolona yönlendirerek tekrar girişte sürenin sıfırlanmasını sağlıyor. OldSro değişikliği hesap süresini mevcut kolonda koruyor. [İncelenen vSRO rehberi](https://www.elitepvpers.com/forum/sro-private-server/2444852-guide-how-fix-green-book-vsro-files-working-100-a.html)

## Test kayıtları

| Test | Sonuç |
| --- | --- |
| 22/23 saat ve sayaç | VC++ 2005 SP1 ile 1.441 zaman örneği. 22 saat öncesinde %100, 22:00:00’da %50, 23:00:00’da %0. |
| İstemci mesajı | 32 bit paket, 79.200 saniyelik ilk tooltip, %50 ve %0 uyarıları ve reset geçişi test düzeninde doğrulandı. |
| `GreenBook 0` ve yeniden etkinleştirme | Kaynak fonksiyonlarıyla derlenen testte sayaç ilerlemedi, ödül katsayısı 1,0 kaldı ve istemci kitabı kaldırdı. Sonraki etkin paket %50 durumunu geri getirdi. |
| Hesap süresi | Yerel SQL şemasından oluşturulan geçici tablolarda 81.060 saniye korundu. Eski çıkış kaydı yeni değerin üzerine yazılmadı. |
| Günlük reset | Aktif ve bekleyen kullanıcıların reseti C++ testinde, boş reset tablosuna ilk `INSERT` ve sonraki `UPDATE` SQL testinde doğrulandı. |
| Canlı sunucu açılışında reset | 12 Aralık 2026 saat 20:04:26’da (İstanbul) GlobalManager’ın açılış reset yolu `_WriteOutResetPlayTime` tablosuna ilk kaydı yazdı. Bu sırada canlı karakter oturumu yoktu. |
| Canlı karakterle tekrar giriş | 20:09:13'te oyun dünyasına giriş kaydedildi. Kitapta 18 saat 9 dakika kaldığı görüldü. Normal çıkışta hesap sayacı 13.826’dan 13.868 saniyeye yükseldi. 20:10:20’de tekrar dünyaya girildi. Açık istemcinin derleme sembolleriyle salt okunur doğrulamasında sayaç 14.026 saniyeydi. İkinci normal çıkışta (20:14:44) SQL sayacı 14.131 saniye oldu. |
| Doğal gece yarısı ve bağlı karakter | Doğal zamanlayıcı tetiklemesi gözlemlenmedi. Aktif karakteri sıfırlayan yol kontrollü C++ testinde, aynı reset işleyicisinin sunucu açılışındaki çağrısı canlı SQL kaydında doğrulandı. |

`build.cmd FAST=1 client gateway agent global shard gameserver` başarılı oldu. Altı EXE'nin BinOut kopyalarında SHA-256 eşleşti. Paket biçimi değiştiği için altı bileşen aynı sürümden kullanılmalı.

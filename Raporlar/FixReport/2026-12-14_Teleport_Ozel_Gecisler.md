# Bölge karşılığı olmayan 11 teleport

14 Aralık 2026 · [İlk bulgu](2026-12-14_InsertRefTeleport.md) · SRO_VT_SHARD.dbo._RefTeleport

**Sonuç** — Beş kayıt geçerli kaynak kapısı olarak korundu. Kapalı etkinliklere ait altı bağlantısız kapıda yalnızca Service 1 → 0 değişti. Koordinatlar, FixedService, istemci paketleri ve GameServer kodu değişmedi. Yeni bölge oluşturulmadı. Bu işlem GNGWC veya Ghost etkinliklerini oynanabilir hâle getirmiyor.

## Kayıt bazında karar

| ID | Kod veya grup | Bölge | Kanıt ve işlem |
|---|---|---:|---|
| 7 | GATE_NPC_CH_KISAENG6 | 0 | NPC 2046 → 8 GATE_TD → 24758. Korundu |
| 34 | GATE_NPC_EU_SOLDIER_PO2 | 0 | NPC 7522 → 8 GATE_TD → 24758. Korundu |
| 168 | GATE_TOMBOSIRIS_GATE_OUT_1 | 0 | Dünya 57 → 164 GATE_TOMB_GATE_IN → 19019. Korundu |
| 169 | GATE_TOMBOSIRIS_GATE_OUT_2 | 0 | Dünya 58 → 164 → 19019. Korundu |
| 170 | GATE_TOMBOSIRIS_GATE_OUT_3 | 0 | Dünya 59 → 164 → 19019. Korundu |
| 200 | GNGWC A | 28115 | Dünya 62, ayar 418 kapalı. Pasifleştirildi |
| 201 | GNGWC B | 28371 | Dünya 62, ayar 419 kapalı. Pasifleştirildi |
| 202 | GNGWC C | 28116 | Dünya 62, ayar 420 kapalı. Pasifleştirildi |
| 203 | GNGWC D | 27860 | Dünya 62, ayar 421 kapalı. Pasifleştirildi |
| 204 | EVENT_GHOST A | 28120 | Dünya 85, ayar 422 kapalı. Pasifleştirildi |
| 205 | EVENT_GHOST B | 28120 | Dünya 85, ayar 423 kapalı. Pasifleştirildi |

## GameServer akışı

[RefDataTeleport.cpp](../SilkroadOnline/Server/ServerCommon/RefDataTeleport.cpp) satır 285–327 Service kapalıysa satırı atlar. Etkinse ilişkili nesneye pTeleport bağlar, GenRegionID ile pGenRegion arar ve FixedService sütununu atlar. Satır 379–425 hedefi TargetTeleport üzerinden çözer ve bağlantıyı kaynak nesneye ekler. [GObjPC.cpp](../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp) satır 11610–11666 geçiş kontrolünden sonra konumu bağlantının hedefinden alır.

```cpp
CGObjPC::GetTeleportPoint(pLink->pTargetTeleport, (WORD*)&dwRegion, &vPos,
                          (WORD*)&dwWorld);
```

Bu beş kaydın her birinde tek etkin çıkış var. Hiçbiri etkin bağlantı hedefi veya karakter dönüş noktası değil. Hedef 8 dünya 1 içinde (760, -28, 900), hedef 164 dünya 1 içinde (202, 398, 1782). Kaynaklara bu koordinatları kopyalamak gereksiz.

[ReferenceData.cpp](../SilkroadOnline/Server/ServerCommon/ReferenceData.cpp) satır 218–223 kapalı dünya ayarlarını atlıyor. [BattleArenaInfo.cpp](../SilkroadOnline/Server/SR_GameServer/BattleArenaInfo.cpp) satır 73–118 takıma göre A/B kodunu alıyor. Kapı veya pGenRegion bulunmazsa FALSE dönüyor. Satır 157 civarında başarısız yeniden doğma yolu BSAssertFail çağırıyor. Bu fonksiyonda C/D seçimi görülmedi. Parametreler zaten kapalı olduğundan bu olayların canlı hata ürettiği doğrulanmadı.

## Veri ve harita incelemesi

İki dünya için _RefInstance_World_Region, _RefInstance_World_Start_Pos ve etkin dünya grubu bağlantısı bulunmadı. Altı kapıda _RefTeleLink, atanmış karakter, kale veya etkin dünya ayarı bağı yok. _RefGame_World_Config satırları 418–423 kapalı. Yordam bu koşulları uygulamadan önce kontrol ediyor.

BinOut/Server_Bin/Data/navmesh altında GNGWC için nv_6dd3, nv_6ed3, nv_6dd4 ve nv_6cd4 NVM dosyaları yok. Ghost için nv_6dd8.nvm var. Çıkarılmış Media_TRSRO refregion.txt dosyasında 28120 mevcut, Media_Orj verisinde bulunmadı. İki sürümün teleportdata.txt kayıtları aynı hedefleri gösteriyor. Tek bir harita dosyası dünya bağlantılarını ve takım başlangıçlarını doğrulamaya yetmiyor. Başka bir arenanın koordinatlarını aktarmadım.

## Uygulama ve test

[İşlem kodu](../SilkroadOnline/Server/TeleportAudit/Gates.sql) · [Kurucu](../SilkroadOnline/Server/TeleportAudit/Install.ps1) · [Salt okunur kontrol](../SilkroadOnline/Server/TeleportAudit/Verify.sql)

```sql
UPDATE t SET Service=@desired
FROM dbo._RefTeleport t JOIN @gates g ON g.id=t.ID
WHERE t.Service<>@desired;
```

| Kontrol | Sonuç |
|---|---|
| İşlem içi deneme, ardından kalıcı uygulama | Her seferinde 6 satır. İlk işlem geri alındı |
| Tekrar ve geri dönüş denemesi | 0 ve 6 satır. Geri dönüş kalıcılaştırılmadı |
| Yeni bağlantıda etkin geçişler | 292/292 hedef bölge ve 18/18 etkin arena ayarı çözüldü |
| Etkin, sıfırdan farklı, bölgesiz hedefler | 6 → 0 |
| Diğer 235 satır | CHECKSUM_AGG(BINARY_CHECKSUM(*)) önce ve sonra 329478718 |
| Ham bölge eşleşmesi | 11 satır hâlâ eşleşmez. Beşi yalnızca kaynak, altısı pasif |

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File SilkroadOnline/Server/TeleportAudit/Install.ps1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File SilkroadOnline/Server/TeleportAudit/Install.ps1 -Apply
powershell.exe -NoProfile -ExecutionPolicy Bypass -File SilkroadOnline/Server/TeleportAudit/Install.ps1 -Undo
sqlcmd -S . -E -C -b -d SRO_VT_SHARD -i SilkroadOnline/Server/TeleportAudit/Verify.sql
```

-Undo tek başına geri dönüş denemesidir. Eski altı Service değerini kalıcı geri almak için -Undo ve -Apply birlikte kullanılır. Bağımlılıklar değişmişse işlem durur.

C++ derlemesi gerekmedi. GameServer başlatılmadı. Referanslar yeniden yüklendikten sonra iki NPC üzerinden GATE_TD, üç Osiris çıkışı ve açık arena takımlarında yeniden doğma canlı doğrulanmalı. Etkinlikler ileride açılacaksa bölge, dünya, harita ve takım konumları birlikte doğrulanmalı.

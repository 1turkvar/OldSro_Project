# GameServer oranları

[GameConfig_LoadRates](../SR_GameServer/GameTime.cpp) başlangıçta BinOut/Server_Bin/server.cfg dosyasının SR_GameServer bloğunu okur. Mevcut dört satırı değiştirin. Aynı anahtarı ikinci kez eklemeyin. Değişiklik GameServer yeniden başladığında uygulanır. İstemci, ShardManager ve SQL değişikliği gerekmez.

```text
ExpRatio             1000
ExpRatioParty        1000
DropItemRatio         100
DropGoldAmountCoef    100
```

Yüzde biçimi dört anahtar için aynıdır. 50 = 0,5×, 90 = 0,9×, 100 = 1×, 150 = 1,5×, 1000 = 10×, 5000 = 50×. Yalnız pozitif tam sayılar kabul edilir. Eksik, sıfır, negatif, ondalıklı veya int sınırını aşan değer 100 olarak ele alınır. Geçersiz girişte log uyarısı verilir. Başlangıçta [Rates] satırlarından etkin ayarı kontrol edin. HIGH_RATES_CONFIG anahtarı gerekmez.

| Anahtar | Uygulandığı yer | Not |
|---|---|---|
| ExpRatio | [GainKillExp](../SR_GameServer/GObjPC.cpp) | Partisiz öldürmede temel EXP ve skill EXP. |
| ExpRatioParty | [GainKillExp](../SR_GameServer/GObjPC.cpp) | Partideki oyuncunun payına uygulanır. Solo ile çarpılmaz. |
| DropItemRatio | [GObjMob](../SR_GameServer/GObjMob.cpp) ve [PickDropClass](../ServerCommon/RefItemDrop.cpp) | Normal eşya sınıfı çekilişini değiştirir. Her düşüşün adedini ya da özel tabloları aynı katsayıyla artırmaz. |
| DropGoldAmountCoef | [GObjNPC](../SR_GameServer/GObjNPC.cpp) | Düşen altının miktarını değiştirir. Altın düşme ihtimali ayrıdır. Pozitif yığın en az 1 kalır. |

[Gold Pet](../SR_GameServer/GObjPC_COSManager.cpp) oyuncunun parti durumunu kullanır. Öldürme ödülü için oran bayrağı kapalıysa temel EXP çarpanı uygulanmaz. Karakter bonusları temel paydan hesaplanır. Seviye sınırı, hasar payı, premium ve mevcut oyun süresi kuralları son ödülü ayrıca etkileyebilir.

[World event](../SR_GameServer/Game.cpp) ile [EU Business](../SR_GameServer/GameSJ_TempleOfSelkisAndNeithGate.cpp) etkinliklerinden en az biri aktifken iki EXP oranı da 1,2 ile çarpılır. Çakışmada tek bonus alınır. Son etkinlik kapanınca yapılandırılmış oranlara dönülür. HwanGainFactor ve PCSpeedRatio kendi mevcut kurallarını kullanır.

## Çevrimdışı kontrol

Proje kökünden PowerShell ile çalıştırın.

```powershell
& ./SilkroadOnline/Server/RateTests/TestRates.ps1
```

Test, üretimden ayar okuma ve hesap bölümlerini çıkarır. Sahte oyun nesneleri ve sabit örnekler ile solo, parti, Gold Pet, çakışan etkinlikler, bonuslar, altın ve eşya çekilişi sınanır. Son satırda yerel dosyadaki dört ayar gösterilir. Bu araç oyun sunucusunu çalıştırmaz.

Canlı kontrolde aynı seviyede ve aynı tür canavardan, bonuslar sabitken solo ve partide alınan EXP ile skill EXP karşılaştırılır. Eşya oranı için çok sayıda aynı koşullu deneme gerekir.

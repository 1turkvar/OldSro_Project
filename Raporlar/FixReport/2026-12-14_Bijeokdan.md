# Bijeokdan · Kale 6 ve dünya 7 · 14 Aralık 2026

**Yerel SRO_VT_SHARD üzerinde uygulandı.** dbo._RefRegionBindAssocServer tablosunda yalnız FORT_BJ_AREA satırının AssocServer değeri 0 → 1 oldu. Uygulama öncesi ve sonrası 54 bağ karşılaştırıldı. Diğer 53 kayıt aynı kaldı. GameServer ve ShardManager işlem sırasında çalışmıyordu. Canlı test bekliyor.

[Uygulanan SQL ve geri alma kodu](2026-12-14_Bijeokdan.sql) · [Geçici tablo testleri](2026-12-14_Bijeokdan_test.ps1) · [GameServer eşleşme denetimi](2026-12-14_GameServer_Kale_Dunya.md)

## Tanı ve kapsam

Önceki GameLog oturumu SR_GameServer_20261214_201958.log, 20.20.06’da area_not_bound ve unbound bildirdi. Kale referansı çözülüyordu. Bölge ataması sıfır olduğu için dünya kaleye bağlanamıyordu.

| Kontrol | Doğrulanan kayıt |
|---|---|
| _RefSiegeFortress ve _SiegeFortress | FortressID 6, FORTRESS_BIJEOKDAN, Service 1, kale örneği mevcut |
| _RefGame_World | ID 7, INS_FORT_BJ, GROUP_FORTRESS_BIJEOKDAN |
| _RefGame_World_Config | İki etkin değer REF_SIEGE_FORTRESS = FORTRESS_BIJEOKDAN ve REF_REGION_BIND_ASSOC_SERVER = FORT_BJ_AREA |
| _RefRegion | ContinentName FORT_BJ_AREA, X 77–80 ve Z 67–70, 16 ayrı bölge |
| _RefTeleport | Dünya 7 için etkin ID 144–149, üç giriş ile CHARGE, GLORY ve REVIVAL kapıları |
| Bağlı şehir kapısı | GATE_CH, bölge 25000, dünya 1. Jangan ile ortak şehir bağlantısı korunuyor. |
| Yerel harita | BinOut/Server_Bin/Data/navmesh altında 16 karşılık gelen NVM dosyası mevcut ve boş değil. Oyun motorunda yükleme sınanmadı. |

[RefDataTeleport.cpp](../SilkroadOnline/Server/ServerCommon/RefDataTeleport.cpp) 75–113 sıfır sunuculu kayıtları yüklemiyor. 115–181 Bijeokdan ve Jangan için CHINA, Hotan için Oasis_Kingdom eşleşmesini denetliyor. 199–205 bölge sunucusunu ContinentName üzerinden yeniden çözüyor. Bu nedenle _RefRegion içindeki 16 satıra ayrı ayrı yazılmadı. [EventArg.cpp](../SilkroadOnline/Server/SR_GameServer/EventArg.cpp) etkin dünya ayarlarından sunucu ve kale kimliğini bulup bağlantıyı kuruyor.

CHINA, FORT_JA_AREA, Oasis_Kingdom ve FORT_HT_AREA zaten 1. Diğer beş kale grubunun iki ayarı da Service 0, sunucu bağları 0 olarak korundu. Bu gruplara ait missing_fortress_config logları devam edebilir. Kale sahipliği, vergi, savaş ayarları, teleport ve servis bayraklarına dokunulmadı. C++ veya BinOut değişikliği yapılmadı.

## İşlem ve doğrulama

SQL betiği veritabanı, açık işlem, tekil bölge kaydı, etkin tetikleyici, kale, dünya, iki yapılandırma değeri, CHINA ataması, bölge ve kapı sayısı kontrollerinden sonra hedefi CHINA kaydından alır. Önceden incelenmiş 0 ve 1 dışındaki atamaları reddeder. İşlem içinde hedef satırı kilitler, değişiklik sayısını ve sonucu kontrol eder. Hata durumunda geri alır.

- Uygulanan betiğin SHA-256 özeti `64E83C965BABFA19D614CDCF03ADE8F74F11EBD1154F5BEAE91C1EC36EFEF5F0`.
- Oturuma özel geçici kopyalarda dokuz senaryo geçti. İlk çalıştırmada bir satır değişti. Tekrarda sıfır satır değişti. Geri alma 1 → 0 oldu. Güncelleme sonrası yapay hata, CHINA kapalı, yinelenen bölge, devre dışı kale, eksik kapı ve başka sunucu ataması reddedildi. Her hata sonunda işlem kapandı ve başlangıçtaki bağlar korundu.
- Gerçek işlem çıktısı PreviousServer=0, CurrentServer=1, ChangedRows=1. Sonraki bağımsız JOIN sorgusu FortressID=6, WorldID=7, AssocServer=1, ChinaServer=1, Regions=16, Gates=6 döndürdü.
- [VC8 eşleşme testi](2026-12-14_GameServer_Kale_Dunya_test.py) /Od /RTC1 ve /O2 altında geçti. Test sahte bağımlılıklarla bağlantı, tanı, üç eksik dünya girişi, seyrek ID, yanlış ters bağlantı ve dört paket düzenini kontrol eder.

## Geri alma ve canlı kabul

Gerekirse servisler kapalıyken SQL betiğinin bir kopyasında yalnızca `DECLARE @undo bit = 0;` satırını `DECLARE @undo bit = 1;` olarak değiştirip SRO_VT_SHARD üzerinde çalıştır. Bu işlem bölgeyi önceki 0 değerine döndürür. Gerçek kayıtta geri alma uygulanmadı.

Sonraki açılışta FortressWorld içinde FortressID=6 için area_not_bound ve unbound tekrarlanmamalı. Bölge yüklemesi, kapı geçişleri, kale bilgisi, kuşatma süreleri ve tekrar giriş sonrası dump klasörü kontrol edilmeli.

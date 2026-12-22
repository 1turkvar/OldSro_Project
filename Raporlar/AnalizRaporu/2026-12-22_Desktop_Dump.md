# Masaüstü Dump incelemesi — 22 Aralık 2026

**Sonuç** — 26 dosyanın 25'i okunabildi. Geçerli kayıtların hiçbiri OldSro b8df60a çalışma alanındaki BinOut sunucularının RSDS kimliğiyle eşleşmedi. 22 C++ istisnası [OpenVSRO v0.0.24](https://github.com/OpenVSRO/OpenVSRO/releases/tag/v0.0.24) dağıtımındaki iki EXE ile eşleşti. Üç yürütme ihlali eski derlemelerde. Bu dosyalar mevcut OldSro sürümünde aynı hataların tekrar ettiğini göstermiyor.

## 1. SR_GameServer — 20 kayıt

19 ve 20 Aralık'ta iki, 21 Aralık'ta bir döngü görülüyor. Dosya adlarına göre 15:30:01 ve 20:30:01 açılışlarını 17:00 ve 22:00 kapanışları izliyor. Beş döngüde aynı PID 8756 ve TID 2104 var. Her döngü bir açılış, üç kapanış denetimi üretiyor. Bunları 20 bağımsız süreç çökmesi olarak saymamak gerekir.

| Dönüş VA | Adet | Eşleşen v0.0.24 yolu |
|---|---:|---|
| 0x005D3063 | 5 | OpenGates, tür 3 ve bTeenage kontrolü |
| 0x0057CA18 | 5 | GetBoundLayer, bağ bulunamıyor |
| 0x005D2C44 | 5 | Kapanışta katman denetimi |
| 0x005D2C49 | 5 | UnbindWorldLayer başarısızlığı |

Dört dönüşün hemen öncesindeki E8 çağrıları 0x0079D040 hedefine gidiyor. İstisna kodu 0xE06D7363, metin işaretçisi 0x008EDB24 ve EXE içeriği `oops`. [Etiket kaynağında](https://github.com/OpenVSRO/OpenVSRO/blob/v0.0.24/SilkroadOnline/Server/SR_GameServer/GameSJ_TempleOfHaroerisGate.cpp#L182) normal sunucuda beraberlik kolu dünya bağlanmadan dönüyor. Kapanış 102. satırda koşulsuz bağ çözmeye çalışıyor. Zincir güçlü çıkarım. Gerçek puanlar ve dünya kimlikleri bilinmiyor.

**OldSro** — [Game.cpp](../../SilkroadOnline/Server/SR_GameServer/Game.cpp#L2657) 0–3 sonuçlarını destekliyor ve yalnız eşleşen dünya ile katman bağını siliyor. [OpenGates](../../SilkroadOnline/Server/SR_GameServer/GameSJ_TempleOfHaroerisGate.cpp#L136) başarısız açılışta mesajı bırakıyor. [Önceki düzeltme](../FixReport/2026-12-18_Haroeris.md) bu zinciri kapsıyor. Bu incelemede `tools/tests/haroeris.ps1` tekrar geçti. Normal, beraberlik, genç sunucu, manuel açılış ve kapanış, 4.000 başarısız açılış, tekrar, katman yalıtımı, aktör geri alma, gecikmeli gönderim, paket ve bekleyen mesaj kontrolleri izole çalıştırıldı.

## 2. GlobalManager — iki günlük süre denetimi

İki farklı PID'de 0xE06D7363, 0x0053FF8C adresindeki `oops` ve dönüş adresi 0x00408228 ortak. E8 hedefi 0x004D5730. EXE'de çağrıdan önce +0x80264 alanı sıfırla karşılaştırılıyor. [Alan doğrulaması](../../JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h#L168) ve [v0.0.24 kaynağı](https://github.com/OpenVSRO/OpenVSRO/blob/v0.0.24/JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.cpp#L903) bunu IsPlayTimeResetDue içindeki sıfır son reset zamanı denetimiyle eşleştiriyor. Kaynak veritabanının boş olması, sorgu hatası veya yükleme zamanlaması arasında dump tek başına ayrım yapmıyor.

**OldSro** — [IsPlayTimeResetDue](../../JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.cpp#L903) sıfırda true döndürüyor. [SQL işi](../../JMX_CommonServers/GlobalManager/GlobalManagerJobs.cpp#L639) boş tabloyu sıfır okuyor ve kayıt yoksa ekliyor. Yerel SRO_VT_ACCOUNT.dbo._WriteOutResetPlayTime salt okunur kontrolde bir satır ve 1797828001 verdi. Bu yerel kayıt dış sunucunun durumunu açıklamaz. [OnFail](../../JMX_CommonServers/GlobalManager/GlobalManagerJobs.cpp#L674) hatayı bu işlevde loglamıyor. Yazma başarısızlığında bellekteki saat ilerlemiş olabilir. Sonraki inceleme için öncelik SQL hata kaydı ve yeniden başlatmada aynı gün ikinci reset kontrolü. Greenbook kapalıysa ayarı değiştirmeden izole test önerilir.

## 3. Eski GlobalManager ve MachineManager — üç yürütme ihlali

0xC0000005 ilk parametresi 8, ikinci parametre EIP ile aynı. GlobalManager EIP değerleri 0x025E9B04 ve 0x0246A894, MachineManager EIP 0x02537DA4. Üçünde de modül dışında aynı x86 geçiş kodu var. `B8 imm32 87 04 24 50 E9 rel32` dizisi [InitThunk](../../JMX_Library/BSLib/thread/SimpleThread.h#L13) ile uyumlu. Aşağıdaki tabloda bu üç kayıt için hesaplanan atlama hedefi verildi. Çalıştırılamayan bellekten kod yürütme ihlali doğrulandı. Heap üzerinde eski thread başlangıç kodunun DEP ile çakışması güçlü çıkarım. Tam bellek koruma haritası ve eşleşen eski semboller yok.

**OldSro** — [SimpleThread.cpp](../../JMX_Library/BSLib/thread/SimpleThread.cpp#L53) iş parçacığını doğrudan StartProc ile başlatıyor. Nesneye yazılan kod çalıştırılmıyor. DEP ayarı değiştirilmemeli. 0 baytlık ilk GlobalManager kaydının sebebi bilinmiyor.

## Derleme karşılaştırması

| Dosya | Dump RSDS GUID / Age | BinOut RSDS GUID / Age |
|---|---|---|
| SR_GameServer | e16b4636-77f3-44b5-94f3-c19cb1ac9b4a / 1 | edda013f-ed85-4f32-98d3-39e81d10c91b / 10 |
| GlobalManager OpenVSRO | a331cbb0-7eae-47d2-9412-285d59863447 / 1 | 871ebc8e-4c49-41d2-be43-fb83545706d3 / 1 |
| GlobalManager eski | ae72fee1-60b7-46e0-ab0c-095bc9cc6217 / 1 | aynı yerel GlobalManager |
| MachineManager eski | 85854197-ecf1-45bf-ba20-39d5fe0606c6 / 1 | 927c7f62-0cd7-4f46-baa3-652c95b21c51 / 1 |

Minidump modül, istisna, iş parçacığı bağlamı ve kayıtlı bellek alanları incelendi. OpenVSRO GameServer ile GlobalManager dağıtımındaki PE zaman damgaları da sırasıyla 0x6B24923A ve 0x6B248FF7 ile eşleşti. EXE dosyaları çalıştırılmadı. Çağrı noktaları yığın taraması ve eşleşen makine kodundan çıkarıldı. Tam PDB tabanlı yığın çözümü yapılmadı. Yerel EXE'lere dış adresler uygulanmadı.

## Dosya envanteri

Saatler dosya adından alındı. Son sütun C++ kayıtlarında dönüş adresini, yürütme ihlallerinde atlama hedefini gösteriyor.

| Dosya | Bayt | PID/TID | İstisna | Adres |
|---|---:|---|---|---|
| GlobalManager_[2026-12-18 20-43-54].dmp | 0 | — | — | 0 B |
| GlobalManager_[2026-12-18 20-44-07].dmp | 854669 | 8140/1620 | 0xc0000005 | GlobalManager.exe+0xe6260 |
| GlobalManager_[2026-12-18 20-44-08].dmp | 853937 | 7296/9076 | 0xc0000005 | GlobalManager.exe+0xe6260 |
| GlobalManager_[2026-12-19 01-27-48]_1.dmp | 52673 | 7660/8256 | 0xe06d7363 | 0x408228 |
| GlobalManager_[2026-12-19 02-31-37]_1.dmp | 63352 | 6592/6396 | 0xe06d7363 | 0x408228 |
| MachineManager_[2026-12-18 20-44-01].dmp | 810357 | 6548/1048 | 0xc0000005 | MachineManager.exe+0x81700 |
| SR_GameServer_[2026-12-19 15-30-01]_1.dmp | 58345 | 8756/2104 | 0xe06d7363 | 0x5d3063 |
| SR_GameServer_[2026-12-19 17-00-00]_2.dmp | 62908 | 8756/2104 | 0xe06d7363 | 0x57ca18 |
| SR_GameServer_[2026-12-19 17-00-00]_3.dmp | 110964 | 8756/2104 | 0xe06d7363 | 0x5d2c44 |
| SR_GameServer_[2026-12-19 17-00-00]_4.dmp | 98424 | 8756/2104 | 0xe06d7363 | 0x5d2c49 |
| SR_GameServer_[2026-12-19 20-30-01]_5.dmp | 63380 | 8756/2104 | 0xe06d7363 | 0x5d3063 |
| SR_GameServer_[2026-12-19 22-00-00]_6.dmp | 62908 | 8756/2104 | 0xe06d7363 | 0x57ca18 |
| SR_GameServer_[2026-12-19 22-00-00]_7.dmp | 109700 | 8756/2104 | 0xe06d7363 | 0x5d2c44 |
| SR_GameServer_[2026-12-19 22-00-00]_8.dmp | 98424 | 8756/2104 | 0xe06d7363 | 0x5d2c49 |
| SR_GameServer_[2026-12-20 15-30-01]_9.dmp | 63380 | 8756/2104 | 0xe06d7363 | 0x5d3063 |
| SR_GameServer_[2026-12-20 17-00-00]_10.dmp | 62908 | 8756/2104 | 0xe06d7363 | 0x57ca18 |
| SR_GameServer_[2026-12-20 17-00-00]_11.dmp | 103572 | 8756/2104 | 0xe06d7363 | 0x5d2c44 |
| SR_GameServer_[2026-12-20 17-00-00]_12.dmp | 100020 | 8756/2104 | 0xe06d7363 | 0x5d2c49 |
| SR_GameServer_[2026-12-20 20-30-01]_13.dmp | 63380 | 8756/2104 | 0xe06d7363 | 0x5d3063 |
| SR_GameServer_[2026-12-20 22-00-00]_14.dmp | 62908 | 8756/2104 | 0xe06d7363 | 0x57ca18 |
| SR_GameServer_[2026-12-20 22-00-00]_15.dmp | 103616 | 8756/2104 | 0xe06d7363 | 0x5d2c44 |
| SR_GameServer_[2026-12-20 22-00-00]_16.dmp | 98424 | 8756/2104 | 0xe06d7363 | 0x5d2c49 |
| SR_GameServer_[2026-12-21 15-30-01]_17.dmp | 63380 | 8756/2104 | 0xe06d7363 | 0x5d3063 |
| SR_GameServer_[2026-12-21 17-00-00]_18.dmp | 62908 | 8756/2104 | 0xe06d7363 | 0x57ca18 |
| SR_GameServer_[2026-12-21 17-00-00]_19.dmp | 110964 | 8756/2104 | 0xe06d7363 | 0x5d2c44 |
| SR_GameServer_[2026-12-21 17-00-00]_20.dmp | 98424 | 8756/2104 | 0xe06d7363 | 0x5d2c49 |

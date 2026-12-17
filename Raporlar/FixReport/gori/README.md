# Gori • Exchange Equipment ve Exchange Item

13 Aralık 2026 · OldSro_Project · x86 VC++ 2005 SP1 · SQL Server

[Eşya kabul kuralları](Esya-Kurallari.md) · [Canlı test raporu](Canli-Test.md) · [Yama](Gori.patch) · [Tam dosyalar](Kaynak/) · [SQL kurulumu](SQL/Kurulum.sql) · [Salt okunur kontrol](SQL/Dogrula.sql)

Mevcut çalışma alanında sistem kurulu. Bu paketi başka bir OldSro_Project kurulumuna taşırken aşağıdaki adımları kullan. Paket Gori için değişen 26 dosyanın tamamını içerir. Ana projenin derleyicisi, varlıkları ve mevcut sunucu altyapısı ayrıca gerekir.

## 1. Kaynağı ekleme

Yamanın tabanı `041c9557594d6d280beafd6717751ef96bb71ad6`. Önce hedef deponun değişikliklerini ve shard veritabanını yedekle. Komutları hedef deponun kökünde çalıştır. Paket farklı yerdeyse ilk satırı değiştir.

```powershell
$paket = (Resolve-Path .\FixReport\gori).Path
git status --short
git apply --check "$paket\Gori.patch"
if ($LASTEXITCODE -eq 0) { git apply "$paket\Gori.patch" }
```

Kontrol başarısızsa önce `git apply --reverse --check "$paket\Gori.patch"` ile değişikliklerin zaten bulunup bulunmadığını denetle. Farklı tabanda [Kaynak](Kaynak/) içindeki tam dosyaları aynı göreli yollarla karşılaştırıp birleştir. Özellikle GObjPC.cpp ve targets.py üzerindeki yerel değişiklikleri koru. Yama ve tam dosyalar aynı uygulamayı içerir. Tek yöntem yeterlidir.

## 2. SQL kurulumu

İstemciyi ve GameServer’ı kapat. Mevcut shard şemasında _Char, _Inventory, _Items, _RefObjCommon, _RefObjItem ve _STRG_ADD_EQUIP_NORMAL_NoTX yordamı gerekir. SQL Server 2016 SP1 veya üstü kullan. Test edilen ortam SQL Server 2022. Windows kimlik doğrulamasıyla doğru sunucuyu ve shard adını seç.

```powershell
sqlcmd -S . -E -C -b -d SRO_VT_SHARD -i "$paket\SQL\Kurulum.sql"
```

[Kurulum.sql](SQL/Kurulum.sql) şemayı ve beş kupon grubunu bir işlemde kurar. Aynı referans kimliklerini kullanan shard için hazırlanmıştır. Diğer sürümlerde önce CodeName128, TypeID ve Dur_L değerlerini kontrol et. Bu komut etkin kuponlara sahip tüm oyuncuların ödülleri almasını sağlar. Karakterlere kupon vermez. Mevcut tanımlarla çakışma veya eksik hedef durumunda hata çıktısını incele. Kurulum sonunda sırasıyla 9, 6, 3, 1 ve 3 seçenek beklenir.

| Kupon | Ödül grubu | Hedef RefItemID |
|---|---|---|
| 5889 Blue Dragon | D11 EU silah | 11251, 11287, 11323, 11359, 11395, 11431, 11467, 11503, 11539 |
| 5890 Phoenix | D11 EU kadın Heavy Armor | 13933, 14005, 14041, 14077, 14113, 14149 |
| 5891 White Tiger | D11 EU aksesuar | 14797, 14833, 14869 |
| 5892 Turtle | D11 EU kalkan | 11611 |
| 24857 ROC | D11 CH aksesuar | 5772, 5808, 5844 |

Parçalı kurulum dosyaları [tools/Gori](Kaynak/tools/Gori/) altında. Install.sql şema ve prosedürleri, Example.sql ROC grubunu, StackRewards.sql dört yığınlı grubu içerir. DeployTest.sql yalnızca eski ROC kurulum girişidir. Birleşik dosyayı kullandıysan parçaları tekrar çalıştırma.

- `_GoriReward` üzerinde CouponID, Position (1–9), RewardID ve Enabled ile seçimleri yönet. Değişiklik bir sonraki liste isteğinde okunur.
- `_GoriChoices` geçerli ve etkin hedefleri, azami yığını ve ödülün Data değerini döndürür.
- `_GoriStack` beklenen miktarı, boş hedefi ve sahipliği kilit altında kontrol eder. Bir adet düşer ve yeni eşya üretir. `_GoriExchange` son kuponu aynı slotta dönüştürür ve ücretli ekipman dönüşümünü yürütür.
- `_GoriPayment` kaynak eşya kimliğini, slotu, hedef referansını, Gold ve UTC zamanını kaydeder. Geçmiş ara adetleri ve yeni ödülün seri numarasını saklamaz.

## 3. Kodun bağlantı noktaları

Yollar [SilkroadOnline](Kaynak/SilkroadOnline/) altındadır. Yama başlık dosyalarını ve mesaj kayıtlarını da kapsar.

| Dosya veya sınıf | Görev |
|---|---|
| [GoriExchange.h](Kaynak/SilkroadOnline/GoriExchange.h) | Ücret, kurallar, ekipman ailesi, opcode ve yanıt kodu |
| [targets.py](Kaynak/targets.py) | CIFGori.cpp derleme girdisi |
| [CIF_NPCTalk](Kaynak/SilkroadOnline/Client/client/Windows/CIF_NPCTalk.cpp) | BuildNpcMenu, AddMenuOption ve OnSelectOption üzerinden Gacha operatörünün iki seçeneği |
| [CGInterface](Kaynak/SilkroadOnline/Client/client/Windows/CGInterface.cpp) | HandleEscape ile açık Gori penceresini kapatır |
| [CIFGori](Kaynak/SilkroadOnline/Client/client/Windows/CIFGori.cpp) ve [CIFSlotWithHelp](Kaynak/SilkroadOnline/Client/client/Controls/CIFSlotWithHelp.cpp) | Pencere, envanterden bırakma, önizleme, Choices, OnExchange, iptal ve temizleme |
| [InterfaceNetSender](Kaynak/SilkroadOnline/Client/client/Core/InterfaceNetSender.cpp) ve [CNetProcessSecond](Kaynak/SilkroadOnline/Client/client/Network/CNetProcessSecond.cpp) | SendGori, yanıt kaydı ve OnGoriResult |
| [GObjPC_MsgHandler](Kaynak/SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp) | OnGoriReq ile boyut, adet ve NPC etkileşimi |
| [GObjPC](Kaynak/SilkroadOnline/Server/SR_GameServer/GObjPC.cpp) | StartGoriExchange ile doğrulama, OnItemMutated ile SQL sonrası teslim |
| [AsyncQuery_MutatedItem](Kaynak/SilkroadOnline/Server/SR_GameServer/AsyncQuery_MutatedItem.cpp) | Init, Execute, OnComplete ve OnFail ile SQL ve oturum kontrolü |

İstemci mevcut Gori NPC’sini, metin anahtarlarını ve UI kaynaklarını kullanır. Bu tabanda ayrıca ShardManager veya AgentServer kod değişikliği yapılmadı. Eski WIN/LOSE çekiliş kuponları ayrı akışta kalır.

**Paket sırası** — Equipment 0x758B isteği NPC DWORD, slot BYTE (envanter indeksi +13), kaynak DWORD ve hedef DWORD taşır. Coupon 0x7591 sonuna adet WORD ekler. İstekler sıra ile 13 ve 15 bayttır. Kupon hedefi sıfırsa liste istenir. 0xB591 sonuç 3, slot BYTE, kaynak DWORD, sayı BYTE ve hedef DWORD dizisini döndürür. 0xB58B ve 0xB591 başarı 1 veya hata 2 ve WORD hata kodu taşır. Bölmede 0x3040 maske 0x08 ve 0xB034 işlem 0x0E, yerinde dönüşümde 0x3040 maske 0x37 kullanılır.

## 4. Ayar ve derleme

[GoriExchange.h](Kaynak/SilkroadOnline/GoriExchange.h) içinde EquipmentPricePercent varsayılan 150, eski oran 15, ücretsiz 0. Ücret kaynak fiyatı × yüzde / 100, küsurat atılır. ApplyRigidRules kapatılırsa mevcut özellikler korunur. RollPlus yalnız +0 için 0–5 üretir. RollWhite hedefin White ve dayanıklılığını yeniden hesaplar. RollBlue eski Blue değerlerini silip yeni seçenek üretmeyi dener. Blue çıkmayabilir. Kupon seçiminde Gold alınmaz.

```powershell
 .\build.cmd FAST=1 client gameserver
```

Her iki EXE aynı kaynakla derlenmeli. build/fast/bin ve BinOut/Client_Bin/sro_client.exe ile BinOut/Server_Bin/SR_GameServer.exe özetlerini karşılaştır. Sunucu modüllerini normal sırada başlat, ardından yeni istemciyle gir.

## 5. Doğrulama ve geri dönüş

Depo kökünde aşağıdaki testleri çalıştır. Testler tempdb içinde örnek kayıtlar oluşturur ve geri alır. Test verisi için yerel SRO_VT_SHARD referanslarına erişim gerekir.

```powershell
sqlcmd -S . -E -C -b -d tempdb -i tools/Gori/Test.sql
sqlcmd -S . -E -C -b -d tempdb -i tools/Gori/StackTest.sql
```

Oyunda Gori → Exchange Item ile üçlü yığını her işlemde yeniden bırak. İlk iki ödül için boş yuva gerekir. Son ödül kuponun yerini alır. Dolu envanterde ilk işlem reddedilmeli, iptal ve başarısız işlem adet düşürmemelidir. Yeniden girişten sonra ödül ve Gold kontrolü yap. [Diğer testler](Kaynak/tools/Gori/README.md).

Geçici olarak kapatmak için ilgili _GoriReward satırlarının Enabled alanını 0 yap. Tam geri dönüş için iki süreci kapat, önceki eşleşen EXE çiftini geri yükle. Yama sonrasında ek düzenleme yapılmadıysa önce `git apply -R --check`, ardından aynı yama ile `git apply -R` kullan. SQL tablolarını silme. Teslim edilmiş ödüller ve ödeme geçmişi korunmalıdır.

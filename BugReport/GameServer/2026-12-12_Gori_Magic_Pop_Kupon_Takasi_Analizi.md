# Magic POP Guide Gori kupon takası

İncelenen seçenek **Exchange Item Exchange Coupon to Item**. Gori geçerli Magic POP ödül kuponlarını envanterde bulup ödüllere dönüştürüyor. Ödül aynı yuvaya yazılıyor. iSRO/SilkroadR rehberlerinde geçen **Exchange Equipment**, mevcut ekipmanı başka tür ekipmana dönüştüren ayrı bir menü. İncelenen OldSro akışı ekipman seçimi, ticket bedeli veya ekipman dönüştürme penceresi içermiyor. [Magic POP kupon rehberi](https://sro-latino.com/threads/guia-como-jugar-en-magic-pop.1819/) · [Ekipman dönüşümü rehberi](https://cap110.seasro.com/guide/equipment-exchange)

## Akış

1. İstemci envanterde `3/3/14/2` kuponu arıyor. Bulursa envanteri açıyor ve NPC isteğini gönderiyor. [CIF_NPCTalk.cpp](../../SilkroadOnline/Client/client/Windows/CIF_NPCTalk.cpp#L2360)
2. GameServer hedef NPC’yi ve etkileşim 18’in açık olduğunu denetliyor. `Sub4ED910` kuponları slot 13’ten başlayarak tarıyor. Ödül referansı ile adedi `MagParam[0]` ve `[1]` alanlarından okuyor, kalan alanlardan ödül özelliklerini oluşturuyor. [NPC işleyicisi](../../SilkroadOnline/Server/SR_GameServer/GObjNPCNPC.cpp#L470) · [GameServer kupon dönüşümü](../../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L9696)
3. `SaveMutatedItem` SQL işini kuyruğa ekliyor ve envanter güncellemesini istemciye yolluyor. İstemci eski kupon içeriğinden ödül adını ve adedini çözerek sistem mesajı gösteriyor. NPC isteği için ayrı başarı yanıtı gönderilmiyor. [Sunucu kayıt sırası](../../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L9652) · [İstemci envanter güncellemesi](../../SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp#L4117) · [NPC yanıtı](../../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp#L3629)

## Bulgular

### 1. Yüksek — İstemci ödül metnini çözerken kapanabilir

`OnItemChanged` envanter yuvasını ve referansını denetlemeden kullanıyor. Kupon için `find(0)` ve `find(1)` sonuçlarını kontrol etmeden dereference ediyor, ardından ödül referansını aynı şekilde kullanıyor. Bu bölüm, gelen güncellemenin gerçekten referans değişikliği içerip içermediği kontrol edilmeden çalışıyor ve eski kupon parametrelerini temizliyor. Eksik ya da uyumsuz envanter/Media verisi istemciyi kapatabilir. Aynı kuponun dönüştürme dışındaki bir güncellemesi de ödül mesajı ve metadata temizliği oluşturabilir. Ödül tooltip’i ayrıca parametre sayısı tam iki değilse hiçbir ödül ayrıntısı göstermiyor. [Güncelleme](../../SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp#L4131) · [Tooltip](../../SilkroadOnline/Client/client/Controls/CIFSlotWithHelp.cpp#L4770)

### 2. Yüksek — Bellek, istemci ve SQL farklı aşamalarda değişiyor

Sunucu kupon kaydını bellekte değiştiriyor, SQL işini sıraya koyuyor ve SQL sonucu gelmeden envanteri istemcide güncelliyor. `AQ_MutatedItem::Init` sonucu kullanılmıyor. İş kuyruğa giremezse `SaveMutatedItem` hata dönüyor ancak önceki bellek değişikliğini geri almıyor. İş kuyruğa alınır ve daha sonra SQL hatası oluşursa, istemcinin önceden aldığı ödül güncellemesi için bu akışta ters güncelleme yapılmıyor. Kuponlar ayrı işler olarak kaydediliyor, dolayısıyla bir hatada toplu takasın bir kısmı tamamlanmış olabilir. Belirti, genel takas hatasıyla birlikte birkaç ödülün verilmiş görünmesi veya tekrar girişte farklı envanter görmektir. Bunlar kaynakta doğrulanan hata yollarıdır. Canlı ortamda SQL arızası oluşturulmadı. [Dönüşüm](../../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L9703) · [Kuyruğa ekleme](../../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L9681) · [SQL işi](../../SilkroadOnline/Server/SR_GameServer/AsyncQuery_MutatedItem.cpp#L38)

### 3. Yüksek — Ödül verisi sunucuda dönüşümden önce tam doğrulanmıyor

`Sub4ED910`, hedef `RefItemID` değerini kayıt üzerinde değiştirdikten sonra `ResolveRefObj` çağırıyor ve dönen referansı doğrudan kullanıyor. Okunan ödül parametrelerinin sayısı ve çift yapısı, mutasyondan önce doğrulanmıyor. Ayrıca kayıt sonrası callback envanter yuvasından nesneyi alıp null kontrolü yapmadan `GetRecord()` çağırıyor. Ödül referansını, adet ve parametre yapısını geçici değerlerde kontrol etmek ve callback’te yuva ile aynı eşya kimliğini doğrulamak gerekir. Yerel SQL’de etkin ödül referanslarının eksik olmadığı görüldü. [Ödül çözümleme](../../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L9709) · [Callback](../../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L1248)

### 4. Orta — Her dönüşümde boşa ayrılan ağ mesajı

`GS-714` kaynakta doğrulandı. Kupon başına ayrılan `CMsg` kullanılmıyor ve serbest bırakılmıyor. `GS-715` yolunda da kuyruk reddedilirse ayrılan SQL işi geri verilmiyor. Uzun oturumlarda bu iki yol gereksiz kaynak tüketiyor. [GS-714](../../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L9801) · [GS-715](../../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L9681)

### 5. Orta — Menünün sessizce kapanabildiği durumlar

İstemci yalnız türü kontrol ediyor. Sunucu ek olarak kuponun kira durumunun işlem için geçerli olmasını istiyor. Envanterde yalnız işlem dışı kuponlar varsa istemci yine istek gönderebilir, GameServer tamamlanan kupon olmadan başarı yoluna dönebilir ve kullanıcı sonuç mesajı göremez. `BeginNetRequest` isteği başlatmazsa da NPC penceresi kapanıyor. [İstemci envanter taraması](../../SilkroadOnline/Client/client/Gameplay/GachaInventory.cpp#L19) · [NPC menüsü](../../SilkroadOnline/Client/client/Windows/CIF_NPCTalk.cpp#L2360) · [Sunucu filtresi](../../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L9705)

### 6. Düşük — Çekiliş kaybında ödül logu farklı eşya yazıyor

`GS-592`, çekiliş kaybedilince `0x70` logunda seçilen kazanma ödülünün ID’sinin kaldığını gösteriyor. Yanlış log, kuponun içinde gösterilen ödülle çekiliş kaydını karşılaştırmayı zorlaştırıyor. `GS-611` katalogdaki WIN/LOSE kodlarını ön ek olarak eşleştiriyor. Bu ikisi kupon dönüşümünden önceki çekiliş ve referans seçimi aşamasına ait. [Çekiliş logu](../../SilkroadOnline/Server/SR_GameServer/GObjNPCNPC.cpp#L443) · [Kod karşılaştırma](../../SilkroadOnline/Server/SR_GameServer/GObjNPCNPC.cpp#L1214)

## Yerel veri doğrulaması ve test kapsamı

- `SRO_VT_SHARD` üzerinde salt okunur SQL ile `NPC_CH_GACHA_OPERATOR` (9252), `NPC_CH_GACHA_MACHINE` (9251) ve iki etkin ödül kuponu referansı (9239 ve 9240) doğrulandı. `_RefGachaNpcMap` eşlemesi çekiliş makinesi 9251 için mevcut. Operatörün menüsü kendi kodu üzerinden açılıyor.
- `_RefGachaItemSet` içinde 3.888 toplam ve 3.344 etkin satır var. Etkin satırlarda eksik/pasif ödül referansı veya sıfır ve altı ödül adedi bulunmadı. `_Items` içinde kupon türünde kayıt bulunmadığı için eldeki gerçek kuponla canlı takas sonucu doğrulanmadı.
- İlk düzeltme sırası ödül verisini kullanmadan doğrulama, SQL başarıya ulaşınca istemciyi güncelleme ve başarısız/kısmi işlem sonucunu bildirme. Regresyon testleri geçerli kazanma ve teselli kuponu, dolu çantada aynı yuvaya dönüşüm, karışık kuponlar, kontrollü SQL hatası, yeniden giriş ve istemci ödül mesajını kapsamalı.

Bu çalışma kaynak ve veri incelemesidir. Oyun kodu, SQL verisi ve BinOut ikilileri değiştirilmedi.

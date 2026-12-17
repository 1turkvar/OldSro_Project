# Rigid Cap 150 ve OldSro_Project Gori karşılaştırması

13 Aralık 2026 · Rigid Client v 4.0, GS1, ShardManager ve OldSro_Project kaynakları

| Konu | Rigid Cap 150 | OldSro_Project |
|---|---|---|
| Equipment ücreti | Kaynak fiyatının **%150’si** | Kaynak fiyatının **%15’i** |
| Equipment + | Eski değer sıfırsa rastgele +0…+5. Sıfırdan büyükse ham OptLevel korunur. | Ham OptLevel korunur. |
| Equipment White | Eski Variance temizlenir, hedef tür için yeniden hesaplanır. | Variance bitleri korunur ve istemci hedef türe göre yorumlar. |
| Equipment Blue | Eski MagParam listesi temizlenir, hedef eşya ve üretim kurallarına göre yeni seçenekler eklenebilir. | Eski MagParam listesi taşınır. |
| Equipment eşya kimliği | Aynı ID64 kaydında RefItemID ve değişen alanlar güncellenir. | Aynı ID64 ve Serial64 korunarak RefItemID güncellenir. |
| Exchange Item | Hediye kuponu ve referans tablosu üzerinden ödül dağıtımı. | 0x7591 ücretli yüzük, küpe ve kolye dönüşümü yapar. Magic POP sonuç kuponları 0x7119 üzerinden ayrı işlenir. |

## Equipment Exchange

### Ücret ve paket

İstemcide `0x5c9730`, hesaplanan bedeli bakiye ile karşılaştırıp ücret alanını normal ya da kırmızı renkte gösteriyor. `0x5c981d` makine talimatı `fmul qword ptr [0x01086cf0]`. PE içindeki double değer **1.5**. GameServer’da `0x5d3630` olarak kayıtlı işleyicinin `0x5d3922` çağrısı `0x5411c0` üzerinden **kaynak eşyanın referans fiyatını** alıyor. `0x5d3939` talimatı `fmul qword ptr [0x00dd5a40]` ve okunan double **-1.5**. Mutlak tutar bakiyeyle karşılaştırılıyor. Yetersiz bakiye `0xB58B / 0x180F`, başarıda dönüşüm adımı kabul edildikten sonra negatif tutar altın güncellemesine gidiyor. GameServer işleyicisi Ghidra çıktısında `LAB_005d3630` olduğundan talimatlar özgün EXE’den adres aralığıyla doğrulandı. [Rigid istemci ücret fonksiyonu](../../../decompile_rigid/SRO_Client/functions/0x5c9730.c) · [Sunucu işleyici kaydı](../../../decompile_rigid/SR_GameServer/functions/0x619770.c) · [Rigid fiyat erişimi](../../../decompile_rigid/SR_GameServer/functions/0x5411c0.c) · [Makine kodu](../../build/rigid-export/equip-gs.asm)

Aynı 5.185.000 referans fiyatı örnek alınırsa Rigid formülü **7.777.500**, mevcut proje **777.750** altın üretir. Bu bir formül karşılaştırmasıdır. Rigid’de aynı eşyanın referans fiyatı ayrıca doğrulanmadı. [Gori::Fee](../../SilkroadOnline/GoriExchange.h) · [CGObjPC::StartGoriExchange](../../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L9710)

Rigid `0x758B` isteği NPC DWORD, envanter slotu BYTE (+13) ve hedef RefItemID DWORD gönderiyor. Başarı yanıtı `0xB58B` ile sonuç baytı ve slot baytı yazıyor. Projemiz isteğe beklenen kaynak RefItemID DWORD alanını da ekliyor ve kendi başarı yanıtında tek sonuç baytı kullanıyor. Opcode’lar aynı olduğunda bile paket düzenleri farklı. [Rigid istemci göndericisi](../../../decompile_rigid/SRO_Client/functions/0x5ca030.c#L86) · [Proje göndericisi](../../SilkroadOnline/Client/client/Core/InterfaceNetSender.cpp) · [Proje yanıt alıcısı](../../SilkroadOnline/Client/client/Network/CNetProcessSecond.cpp#L420)

### Eşya özellikleri ve kalıcılık

Rigid işleyici hedef RefItemID’yi mevcut kayıt üzerinde `0x4c5120` ile ayarlıyor. Ardından `0x912820` hedef donanımın özelliklerini üretiyor. `0x5d39f6` adresindeki çağrı, `0x37` değişiklik maskesi ile güncelleme yoluna giriyor. `0x4ff6e0` mevcut `_ITEMS` kaydı üzerinde güncelleme sorgusu kuruyor. Paket yazarı `0x5b80b0` yeni referans, + değeri, sekiz bayt Variance, dört bayt Data ve MagParam listesini ilgili maske bitlerine göre `0x3040` ile bildiriyor. Projemizde ise `CopyColumns` sonrasında yalnızca referans değiştirilip işlem sırasında altın ve RefItemID birlikte kaydediliyor. [Rigid kayıt güncellemesi](../../../decompile_rigid/SR_GameServer/functions/0x4ff6e0.c) · [Rigid 0x3040 yazıcısı](../../../decompile_rigid/SR_GameServer/functions/0x5b80b0.c) · [Proje CopyColumns](../../SilkroadOnline/Server/SR_GameServer/GObjPCTokenMap.cpp#L411) · [Proje SQL işlemi](../../SilkroadOnline/Server/SR_GameServer/AsyncQuery_MutatedItem.cpp#L58)

- **Plus:** `0x912820` yalnızca eşyanın ham `+0x2c` alanı sıfırken `rand() % 101` ile 0–5 arası yeni değer seçiyor. Ham alan sıfırdan büyükse bu atlama yolunda korunuyor. Görünen + değeri ek özelliklerden de etkilenebildiği için bu bulgu ham OptLevel içindir. [Plus üretimi](../../../decompile_rigid/SR_GameServer/functions/0x912820.c) · [Plus alanı ve hesap](../../../decompile_rigid/SR_GameServer/functions/0x50cdc0.c)
- **White:** `0x90b710` iki DWORD’lük Variance alanını temizleyip hedef kategorinin üreticisine gidiyor. Örneğin `0x90a920`, üç rastgele örneğin küçüğünden türetilen 5 bitlik oranları tekrar yazıyor. Son Variance sıfır olmak zorunda değil. [White temizliği](../../../decompile_rigid/SR_GameServer/functions/0x90b710.c) · [White üretimi](../../../decompile_rigid/SR_GameServer/functions/0x90a920.c) · [Rastgele oran](../../../decompile_rigid/SR_GameServer/functions/0x90a0a0.c)
- **Blue:** `0x9121c0` önce MagParamNum ve 12 parametreyi temizliyor. Sonraki dallarda rarity, hedef tür ve rastgelelik sonucuna bağlı olarak yeni seçenek eklenebiliyor. [Blue temizliği ve üretimi](../../../decompile_rigid/SR_GameServer/functions/0x9121c0.c#L57)

## Exchange Item ve kupon ödülü

1. **İstemci:** `CNIFItemTranslationWnd` eşyanın uygunluğunu kontrol ediyor. Kuponun RefItemID’siyle TradeGift kaydını, oradan ödül grubunu arıyor. Veri eksikse hata gösteriyor. `0x7591` isteği kupon indeksini ve envanter slotunu (+13) gönderiyor. Seçim modu 3 ise seçilen ödülün kimliği de gönderiliyor. [Kupon bırakma ve ödül listesi](../../../decompile_rigid/SRO_Client/functions/0x617fa0.c#L49) · [Paket yazıcısı](../../../decompile_rigid/SRO_Client/functions/0x616cd0.c#L42)
2. **ShardManager ve GameServer:** ShardManager iki referans tablosunu kaydediyor. GS `0x5d3ad0` slottaki kuponun eşya ID’sini kupon tanımıyla karşılaştırıyor. Mod 3’te seçimi okuyor. Ödül verisi, oran/rasgele seçim ve adet üzerinden teslimat planı oluşturuyor. Kapasite yetersizliğinde `0x1822` üreten dal var. [Kupon tablosu](../../../decompile_rigid/SR_ShardManager/functions/0x93e070.c) · [Ödül tablosu](../../../decompile_rigid/SR_ShardManager/functions/0x93e2b0.c) · [Sunucu doğrulaması](../../../decompile_rigid/SR_GameServer/functions/0x5d3ad0.c#L108)
3. **Kayıt:** `AQ_ExchangeItemByCoupon` geçici dağıtım satırlarını `_ExchangeItem_Payment_Data` tablosuna hazırlıyor ve `_EXCHANGE_ITEM_BY_COUPON` prosedürünü karakter, yuva ve 64 bit altın alanıyla çağırıyor. Bu akışta ekipmandaki kaynak fiyatı çarpanıyla bir kesinti görülmedi. Altın alanı bulunduğu için her kuponun sıfır altın sonucu verdiği söylenemez. Önceki yerel **SR_R_Shard1** incelemesinde aynı adlı prosedür, bir kuponu tüketip ödülü teslim ediyor ve pozitif `@GainGold` değerini ekliyordu. Rigid çağrısı doğrulandı. Rigid veritabanındaki prosedür gövdesi ve etkin kupon-ödül satırları bu incelemede doğrulanmadı. [Rigid SQL çağrısı](../../../decompile_rigid/SR_GameServer/functions/0x4fec90.c#L135) · [Yerel referans şema raporu](Gori-Kupon.md)

Projemizin `0x7591` yolu bu tablolara gitmiyor. Ortak Gori kuralı aynı ırk, derece ve rarity içinde aksesuar ailesini değiştirip %15 alıyor. Mevcut Magic POP WIN/LOSE kuponundaysa ödül çekiliş sırasında `MagParam1`, adet `MagParam2` olarak belirleniyor. `Sub4ED910` kuponu önceden belirlenmiş ödüle dönüştürüyor. Rigid’in seçilebilir hediye kuponu ve SQL teslimat akışı projede bulunmuyor. [Proje Gori kuralları](../../SilkroadOnline/GoriExchange.h) · [Mevcut Magic POP dönüşümü](../../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L9765)

Statik kod, makine talimatları ve PE sabitleri incelendi. Canlı ücret ve ödül dağıtımı test edilmedi.

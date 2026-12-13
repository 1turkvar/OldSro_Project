# Old F10 • Satın alma neden ürüne göre değişiyor?

13 Aralık 2026 · 21.53.32–21.57.58 Türkiye saati · Old Item Mall

**Neden** — Eski mağaza boş slotları saymadan oluşturduğu ekran sırasını paket slotu olarak gönderiyor. Sekmede ilk boşluğa kadar sıra doğru. Boşluktan sonra sunucu başka bir ürün veya boş yuva buluyor. Satış doğrulaması fiyat kontrolünden önce duruyor.

## Kanıt

[216 ürünün karşılaştırması](Slotlar.csv) · [Salt okunur SQL](SlotKontrol.sql)

SRO_VT_SHARD üzerinde GROUP_MALL içindeki etkin ürünler sekme ve SlotIndex sırasıyla tarandı. Her bir sekme, paket ve slot üçlüsü BinOut/Client_Bin/Media.pk2 içinde UTF-16LE olarak bulundu. Arşiv kontrolü ham satır eşleştirmesidir. TabNo alanı sekme ID sırasından türetildi. OldIndex, boş yerler atlanarak hesaplanan eski gönderim sırası. ActualSlot gerçek SlotIndex. MATCH yalnızca slot ve paket adının eşleştiğini gösterir.

| Sekme | Etkin | Uyuşmayan |
|---|---:|---:|
| MALL_CONSUME_SPECIAL | 8 | 7 |
| MALL_CONSUME_SCROLL | 6 | 6 |
| MALL_CONSUME_POTION | 8 | 8 |
| MALL_CONSUME_ETC | 9 | 9 |
| MALL_PREMIUM_PREMIUM | 2 | 2 |
| Kalan 16 sekme | 183 | 0 |
| Toplam | 216 | 32 |

İstemci günlüğü sro_client_20261213_214856.log içindeki 20 SendNetMsgItemMall satırı SRO_VT_LOG.dbo._LogCashItem ile zaman ve ürün üzerinden karşılaştırıldı. 10 eşleşmede 10 satış kaydı bulundu. 5 boş slot ve 5 yanlış paket tahmininde satış kaydı bulunmadı. Open Market Ticket, üç avatar, iki Nasrun ve dört pet ürünü başarılı. Hata kodları CheckBuy dallarından türetilmiştir. Günlük hata kodunu veya paket adını doğrudan yazmıyor. Gönderim mesajı BeginNetRequest kontrolünün dışında yazıldığından tek başına sunucuya ulaşıldığını kanıtlamaz.

| Ürün | OldIndex | ActualSlot | Beklenen kontrol |
|---|---:|---:|---|
| Open Market Ticket | 0 | 0 | Eşleşti, SQL teslimi var |
| Gold Time Service Ticket 4W | 1 | 2 | Slot 1 boş |
| Skill Gold Time Service Ticket 4W | 2 | 4 | Slot 2 başka paket |
| Gacha Card | 7 | 11 | Slot 7 boş |
| Inventory Addition | 0 | 1 | Slot 0 boş |
| Warehouse Addition | 1 | 2 | Slot 1 Inventory Addition |
| Premium Vietnam Goldtime Plus | 0 | 1 | Slot 0 boş |

## Kaynak ve düzeltme

1. [CGlobalDataManager](../../SilkroadOnline/Client/client/Core/CGlobalDataManager.cpp#L945) ve [CRefShopTabData](../../SilkroadOnline/Client/client/Data/CRefShopTabData.cpp#L62) gerçek slotu koruyor. [CIFItemMallShop::LoadShopItems](../../SilkroadOnline/Client/client/Windows/CIFItemMallShop.cpp#L404) boş üründe continue yapıp nSlot değerini yalnızca dolu üründen sonra artırıyor.
2. [CItemMallConfirmBuy::OnBuy](../../SilkroadOnline/Client/client/Gameplay/CItemMallConfirmBuy.cpp#L365) boş yer, adet ve Silk kontrolü yapıyor. [SendItemMallPurchase](../../SilkroadOnline/Client/client/Core/InterfaceNetSender.cpp#L1882) ve [SItemOperation](../../SilkroadOnline/Client/client/Gameplay/SItemOperation.cpp#L228) işlem 0x18 içinde sekme, slot ve paket kodunu gönderiyor.
3. [ShopApp](../../SilkroadOnline/Server/ServerCommon/ShopApp.cpp) gerçek slotu kullanıyor. [CGShop::CheckBuy](../../SilkroadOnline/Server/SR_GameServer/GPackageItem.cpp#L774) boş veya geçersiz pakette 0x1809, paket adı uyuşmazlığında 0x18AB döndürüyor. 216 satırda sırasıyla 19 ve 13 olası ret var. Diğer ürünler için bakiye, kapasite, adet ve satış şartları ayrıca geçerli.
4. [Yeni Item Mall](../../SilkroadOnline/Client/client/Windows/CIFNewItemMallShopSlot.cpp) örneğindeki gibi gerçek slot ve görünen ürün sayısı ayrıldı. SetMallValues ve SlotItemMap gerçek slotu kullanır. FirstVisibleItem sayfanın ilk ürününü dolu kayıtlar üzerinden bulur. Consumption, Premium, Alchemy, Avata ve Pet aynı mantığı kullanır. Sunucu ve SQL değişmedi.

## Düzeltme sonrası doğrulama

13 Aralık 2026 tarihinde 22.10 oturumunda eski mağaza etkin (mall=1). İstemci günlüğündeki üç istek, _RefShopGoods ve _RefScrapOfPackageItem üzerinden gerçek ürüne eşlendi. _LogCashItem ve _LogEventItem işlem 35 kayıtlarında her ürün için aynı seriyle birer teslim görüldü.

| Ürün | RefItemID | Eski sıra → gerçek slot | İstemci saati | SQL teslim saati |
|---|---:|---|---|---|
| Gacha Card | 9238 | 7 → 11 | 22:10:40.191 | 22:10:40.333 |
| Skill Silver Time Service Ticket 4W | 22909 | 6 → 10 | 22:10:42.108 | 22:10:42.173 |
| Inventory Addition | 24365 | 0 → 1 | 22:10:48.725 | 22:10:48.767 |

Gacha Card envanterdeydi. Diğer iki ürün için teslimden sonra aynı seriyle 16 ve 41 işlemleri kaydedildi. Silk hesap hareketleri ayrıca doğrulanmadı.

VC++ çevrimdışı kontrolünde 21 sekme, 46 sayfa ve 216 ürün doğru pakete eşleşti. Önceden farklı çıkan 32 slot düzeldi. İlk sekmenin boş olması ve 4.824 boş slotun sonuç döndürmemesi de sınandı. Slotlar.csv ve SlotKontrol.sql eski sıralama hatasını yeniden üretmek için korundu. Canlı test üç ürünle sınırlıydı.

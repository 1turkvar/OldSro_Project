# Gori eşya dönüşümü ve kuponlar

13 Aralık 2026 · Yerel SQL Server, proje kaynakları ve CSRO-R ShardManager incelemesi

| İşlem | SQL ihtiyacı | Doğrulama |
|---|---|---|
| Altınla ekipman ve aksesuar değişimi | Yeni tablo veya prosedür gerekmez. Mevcut _Char, _Inventory ve _Items kullanılıyor. | [İşlem](../../SilkroadOnline/Server/SR_GameServer/AsyncQuery_MutatedItem.cpp), [ücret ve hedefler](../../SilkroadOnline/GoriExchange.h) |
| Magic POP sonuç kuponu | Mevcut referans ve envanter tabloları yeterli. | [3.344 etkin ödül](MagicPOP-Oduller.csv) |
| CSRO-R hediye kuponu | Özgün akış için üç tablo, bir prosedür, ödül tanımları ve sunucu entegrasyonu gerekiyor. | [28 kapalı tanım](CSRO-R-Kuponlar.csv) |

## Magic POP

SRO_VT_SHARD içinde 9251 NPC_CH_GACHA_MACHINE çekilişi yürütüyor. 9252 NPC_CH_GACHA_OPERATOR Gori'nin referansı. _RefGachaNpcMap ilk NPC'yi SelectionGachaID 1 ve WasteGachaID 2 ile eşliyor. _RefGachaCode ve _RefGachaItemSet sorgusunda WIN grubunda 3.302, LOSE grubunda 42 etkin satır var. Eksik eşya referansı bulunmadı.

| CodeName128 | SRO_VT_SHARD | SR_R_Shard1 |
|---|---:|---:|
| ITEM_MALL_GACHA_CARD | 9238 | 8985 |
| ITEM_MALL_GACHA_CARD_WIN | 9239 | 8986 |
| ITEM_MALL_GACHA_CARD_LOSE | 9240 | 8987 |
| ITEM_MALL_GACHA_CARD_SILVER | 9276 | 10148 |
| ITEM_EVENT_GACHA_CARD | 24486 | 24335 |
| ITEM_EVENT_RENT_GACHA_CARD | 33892 | 31327 |

[Çekiliş](../../SilkroadOnline/Server/SR_GameServer/GObjNPCNPC.cpp) 3/3/14/1 kartını kabul eder. [CGObjPC::ExchangeGachaItem](../../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp) kartın _RefObjItem.Desc1_128 veya Desc2_128 alanından kayıp ya da kazanç kuponunu seçer. 3/3/14/2 sonuç kuponunda _Items.MagParam1 ödül RefItemID, MagParam2 adet, sonraki çiftler ek özelliklerdir. Gori'de 0x7119 ile OnInteraction18Request ve Sub4ED910 bu ödülü aynı yuvaya yazar. Yalnızca 9239 veya 9240 vermek geçerli ödül oluşturmaz. Kontrol anında envanterde bu iki kupondan yoktu.

## CSRO-R hediye kuponları

SR_R_Shard1 içinde _RefGift_ExchangeCoupon.CouponIndex ile _RefGift_ExchangeItem.CouponIndex eşleşir. ExchangeType 2 olan 18 kayıt 38064–38081 aralığında iksir ve taş kuponlarıdır. ExchangeType 3 olan 10 kayıt 39259–39268 aralığında silah, kalkan, zırh, aksesuar, güçlendirici ve avatar kuponlarıdır. 39262 ve 39266 aksesuar kuponlarıdır. 28 tanımın tamamı Service=0, ödül tablosunda sıfır satır var. Cintamani ödül eşleştirmesi bu veriden doğrulanamıyor. SRO_VT_SHARD içinde aynı 28 CodeName128 için eşleşme yok. Kimlikler doğrudan taşınmamalı.

CSRO-R SR_ShardManager/functions/0x6b83f0.c ve 0x6b8660.c iki referans tablosunun adlarını içeriyor. Yerel SR_R_Shard1.dbo._EXCHANGE_ITEM_BY_COUPON parametreleri @CharID INT, @CouponSlot TINYINT ve @GainGold BIGINT. Prosedür 3/3/3/16 tipini denetliyor, _ExchangeItem_Payment_Data üzerinden hazırlanmış dağıtım satırlarını kullanıyor, bir kupon tüketiyor ve pozitif @GainGold değerini bakiyeye ekliyor. Ücret tahsilatı için kullanılmamalı. _STRG_DEL_ITEM_NoTX, _STRG_ALLOC_ITEM_NoTX ve kiralık eşya bağımlılıkları var. Sadece prosedürü taşımak yeterli olmaz.

Bu sistem istenirse önce kuponların ve seçilebilir ödüllerin istemci ile sunucuda tanımlanması, ardından sunucunun seçimi doğrulayıp ödeme satırlarını hazırlaması gerekir. Mevcut tek eşyalı Gori işlemi bağımsız tutuldu. Kalıcı SQL şeması veya oyun verisi değiştirilmedi.

## Doğrulama

[Salt okunur SQL kontrolü](KuponKontrol.sql) iki veritabanında çalıştırıldı. Altınlı dönüşümde 4181 yay için 777.750, 5772 yüzükten 5808 küpeye geçiş için 627.600 altın bekleniyor. Oyunda önce iptal, ardından tek dönüşüm, aynı yuvada yeni eşya, altın farkı ve yeniden girişte kalıcılık kontrol edilmeli. 12. derece 5775, 5811 ve 5847 proje veritabanında kapalı.

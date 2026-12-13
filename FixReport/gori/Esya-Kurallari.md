# Gori pencerelerine hangi eşya bırakılır?

13 Aralık 2026 · Rigid Cap 150 karşılaştırması ve OldSro_Project uygulaması

| Pencere | Kaynak | Sonuç |
|---|---|---|
| Exchange items. | Etkin ödül tanımı bulunan envanter kuponu | Seçilen tek ödül. Bir kupon harcanır, Gold kesilmez. |
| Exchange equipment. | Takas ve tamir edilebilen, envanterdeki uygun silah ya da zırh | Aynı ırk, cinsiyet koşulu, ItemClass ve rarity içinde farklı tür. Ücret kaynak fiyatının ayarlanan yüzdesi. |

Giyili, kiralık veya sunucuda kilitli eşya kabul edilmez. Kalkan ve aksesuar kupondan **ödül olarak** çıkabilir. Kalkan ve aksesuarı iki pencereye de **kaynak olarak** bırakamazsın. D11 ödülü olan bir silah veya zırh ayrıca Equipment kurallarını sağlıyorsa o pencerede kullanılabilir.

## Exchange items.

Yerel _GoriChoices görünümünde etkin olan beş giriş aşağıdadır. Liste sorgusu ve onay ayrı ayrı doğrulanır.

| RefItemID | CodeName128 | Seçim |
|---:|---|---|
| 5889 | ITEM_ETC_E051021_BLUEDRAGON_BUNTING_COUPON | 9 EU silah |
| 5890 | ITEM_ETC_E051021_PHOENIX_BUNTING_COUPON | 6 EU kadın Heavy Armor parçası |
| 5891 | ITEM_ETC_E051021_WHITETIGER_BUNTING_COUPON | 3 EU aksesuar |
| 5892 | ITEM_ETC_E051021_TURTLE_BUNTING_COUPON | EU kalkan |
| 24857 | ITEM_ETC_E090429_ROC_COUPON | 3 CH aksesuar |

Rigid istemcisinde 0x617fa0, envanter kontrolünden sonra 0x615910 ile 3/3/3/16 türünü arar. 0x6177b0 ve 0x617ce0 TradeGift kaydını ve ödül grubunu çözer. Rigid GameServer 0x5d3ad0 kaynak referansını kontrol eder ve mod 3 için seçilen hedefi okur.

Yerel etkin referanslarda 3/3/3/16 yoktu. Bu tür için destek korunuyor. Projeye özel beş kuponun türü 3/3/9/0. Her iki türde de etkin SQL eşleşmesi gerekir. 9239 ve 9240 WIN/LOSE kartları 3/3/14/2 türündedir ve eski çekiliş akışını kullanır.

## Exchange equipment.

- Silah grubu 3/1/6. TypeID4=16 hariç. Örnekler 71 → 107 (CH Sword → Blade), 11251 → 11287 (EU Dagger → Sword).
- Zırh grupları 3/1/1–3 ve 3/1/9–11. Gövde bölümü korunur. Örnek 11995 → 12247 (EU erkek Light Armor göğüslük → Robe göğüslük).
- Hedef yerel aile eşlemesinden üretilmeli ve referanslarda bulunmalı. CanTrade=0 başlangıç eşyaları, tamiri engellenen eşyalar, kalkan, aksesuar, pet, job eşyası, kupon ve kale baltası kabul edilmez.
- Ortak tür kontrolü [GoriExchange.h](Kaynak/SilkroadOnline/GoriExchange.h) içinde. İstemci [CIFGori::DefaultReject](Kaynak/SilkroadOnline/Client/client/Windows/CIFGori.cpp), sunucu [CGObjPC::StartGoriExchange](Kaynak/SilkroadOnline/Server/SR_GameServer/GObjPC.cpp) üzerinden bağımsız doğrular.

Rigid istemcisinde 0x5cae70 envanteri, kilidi, takas ve tamir uygunluğunu kontrol eder. 0x9d8380 MATTR_NOT_REPARABLE ve MATTR_REPAIR koşullarını sınar. 0x4992d0 silah, 0x4d4370 zırh kontrolüdür. Rigid GS 0x5d3630 içindeki 0x540aa0 ve 0x540a50 çağrıları hedef türünü sınar. Zırhta TypeID4 karşılaştırılır. Rigid istemcisinde 3/3/12/8 için ayrıca grup 6 dalı var. Yerel etkin karşılığı yok. Bu özel dalın sonuç listesi ve istemcideki ilave bayt kontrolünün tam anlamı doğrulanmadı. Yerel sürüme eklenmedi.

## Kabul testi

İki pencerede de boşken, eşya seçiliyken ve önizleme açıkken ESC ile kapatıp tekrar aç. Önceki hedefin ve önizlemenin temizlendiğini, slotun çerçeveyle hizasını ve Exchange / Cancel yazılarını kontrol et. ESC, sunucuya daha önce gönderilmiş bir işlemi geri almaz. Bu son düzenlemenin oyun içi görsel kontrolü bekliyor.

## Yerel eşya kataloğu

[Kaynak, hedef ve ücret listesi](Equipment-Kaynak-Hedef.csv) 13 Aralık 2026 tarihinde etkin 8.508 silah ve zırh referansına Gori::EquipmentSource, EquipmentPair, Choice ve Fee kuralları uygulanarak üretildi. 1.134 silah ve 6.624 zırh için toplam 20.700 yönlü dönüşüm bulundu. Targets sütunundaki hedef RefItemID değerlerini | karakteri ayırır. Gold sütununda %150 fiyat geçerlidir. Liste SQL referanslarına dayanır. İstemcinin Media verisi, karakterin eşyasındaki tamir seçenekleri, kilit, kiralama ve bakiye ayrıca kontrol edilir. Bu sayılar canlı oyun testi sayısı değildir.

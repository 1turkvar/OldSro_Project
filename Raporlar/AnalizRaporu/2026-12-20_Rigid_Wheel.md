# Rigid ve OldSro D7 Wheel karşılaştırması

20 Aralık 2026 · Statik kaynak incelemesi · [OldSro uygulama ve test kaydı](../../FixReport/2026-12-20_D7_Wheel.md)

**Sonuç** — Üç taşın temel görevi örtüşüyor. Rigid'in ilk Fate kullanımı, korumaları saklama biçimi, seviye denetimi ve sonuç mesajı farklı. En az riskli ilk adım, OldSro'da sonucu açıkça gösterip ilk kullanımda satır kaybını önlemek. Mevcut kayıtları dönüştürmek ayrı bir çalışma.

## 1. Oyuncunun göreceği farklar

| Durum | Rigid | OldSro |
|---|---|---|
| Fate, ilk kullanım | İşaret yokken çekilen sayı mevcut normal satır sayısından düşükse mevcut sayıya yükseltilir. Ardından 2–11 arasına sınırlanır. Türler ve değerler korunmaz. | Mevcut sayı alt sınır oluşturmuyor. Örneğin 7 normal mavi satır ilk kullanımda 2'ye düşebilir. |
| Fate, sonraki kullanım | İşaret varsa önceki satır sayısına göre yükseltme yapılmaz. | Her seferinde aynı dağılım ve kapasite kuralı geçerli. |
| Fortune | Normal satır sayısını alıp yeni tür ve değerler üretir. Görülen ön kontrolde sayının sıfır olmaması aranır. | Önceden işaretlenmiş satır gerekli. Kayıt sayısı yeni sınırı aşarsa işlem reddedilir. |
| Feather Pen | Başlık dışındaki bir satırı rastgele seçer, aynı kimlikle yeni değer üretir. Sonuç için ad, eski ve yeni değer kaydedilir. | Tek satırın türü korunur, yeni değer aynı çıkabilir. Oyuncuya satıra özgü önce/sonra verisi gönderilmez. |
| Derece | İncelenen kontrolde hedef, taşın alt sınırından küçükse 0x540F. Bu tek başına her yüksek derecenin kabul edileceğini kanıtlamaz. | Hedefin derecesi Wheel.cfg içindeki Degree ile eşit olmalı. Yayımlanmış değer 7. |
| Dört koruma | Özel alanlar ilk kayıtta. Geriye en çok 11 normal satır için fiziksel alan kalır. | Dört ayrı koruma kaydıyla 12 − 4 = 8 normal satır kalır. |
| Normal ve nadir | Satır seçicisinde sıfır girdisi için 1, diğerleri için sınıf kademesi + 2 olmak üzere dört anahtar var. | Normal ve Star aynı dağılıma bağlı. Moon ve Sun ayrı. Varsayılan üst sınırlar 9, 10, 11. |

**Kanıt düzeyi.** [Üretici](../../../decompile_rigid/SR_GameServer/functions/0x5ed810.c#L99) içindeki 1, 2 ve 3 dalları doğrulandı. Fate, Fortune ve Pen adları işlemin davranışından ve OldSro eşlemesinden türetildi. Rigid taşlarının gerçek SQL kod adları, ID'leri ve derece değerleri bu klasördeki C çıktısından doğrulanmadı. [Ön kontrol](../../../decompile_rigid/SR_GameServer/functions/0x5e77c0.c#L31) aynı hedef, malzeme ve tür alanlarını kullanıyor. Sanal çağrı tablosunun bütün dalları elde olmadığı için ek koşulların bulunmadığı varsayılmadı.

## 2. İstek ve sonuç akışı

| Aşama | Rigid kaynağı | OldSro karşılığı |
|---|---|---|
| İstek | [0x91f4f0](../../../decompile_rigid/SRO_Client/functions/0x91f4f0.c#L39) 0x7151 paketi, başlangıç 2, yerel tür 8 için işlem 0x19, ardından adet ve yuvalar. | [CIFAlchemyReinforce](../../SilkroadOnline/Client/client/Windows/CIFAlchemyReinforce.cpp#L550) ve [InterfaceNetSender](../../SilkroadOnline/Client/client/Core/InterfaceNetSender.cpp#L1707) normal taş yolu üzerinden tür 4 gönderiyor. |
| Sunucu | [Hazırlama](../../../decompile_rigid/SR_GameServer/functions/0x5f1860.c#L116) ve [çalıştırma](../../../decompile_rigid/SR_GameServer/functions/0x5f1030.c#L136) 0x19 için [CEnchant_EnchantNewMagicStone](../../../decompile_rigid/SR_GameServer/functions/0x5f0060.c#L26) oluşturuyor. 4 ayrı bir sınıf. | [CEnchant_EnchantMagicStone](../../SilkroadOnline/Server/SR_GameServer/Enchant_EnchantAvatarItem.cpp#L363) taş koduna bakıyor. OldSro işlem fabrikasında 0x19 yok. |
| Sonuç | [Sunucu yazımı](../../../decompile_rigid/SR_GameServer/functions/0x5f1030.c#L230) ve [0xB151 kaydı](../../../decompile_rigid/SRO_Client/functions/0x97b520.c#L743) ile [istemci okuması](../../../decompile_rigid/SRO_Client/functions/0x97ec30.c#L49) eşleşiyor. | [Sunucu yazımı](../../SilkroadOnline/Server/SR_GameServer/Enchant_Reinforce.cpp#L457) ve [istemci okuması](../../SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp#L4845) eşleşiyor. |
| Mesaj | [0x5bb160](../../../decompile_rigid/SRO_Client/functions/0x5bb160.c#L58) genel başarı veya özellik bazında eski → yeni değer, [0x581eb0](../../../decompile_rigid/SRO_Client/functions/0x581eb0.c#L209) hata dalı 0x74. | Standart simya güncellemesi. Wheel'e özgü eski ve yeni değer alanı yok. |

Başarılı tamamlanma gövdesi aşağıdaki sırada. Köşeli parantez yalnızca sonuç türü 2 olduğunda bulunan alanı gösteriyor.

```text
Rigid    01 02 success detail [nameLength16 nameBytes old32 new32] slot item
OldSro   01 02 success                                            slot item
```

Rigid'de detail 0 standart işlem, 1 toplu yenileme, 2 tek satır. [İsim okuma](../../../decompile_rigid/SRO_Client/functions/0x97e060.c#L18) iki bayt uzunluk ardından o kadar bayt alıyor. [Sonuç verisi](../../../decompile_rigid/SR_GameServer/functions/0x5ea640.c#L13) ve [üretici](../../../decompile_rigid/SR_GameServer/functions/0x5ed810.c#L141) eski ve yeni sayıları doğruluyor. İstemcide özel bildirim yalnız ilgili pencere dalında çağrılıyor. Diğer dal standart bildirimi kullanıyor. Genel başarı anahtarı `UIIT_MSG_ARCHEMY_MAGICSTONE_RND_ALL_SUCCEED`, hata anahtarı `UIIT_MSG_ARCHEMY_MAGICSTONE_RND_ALL_CANT_DO`. 0x74 istemci içindeki switch değeridir. Tam sunucu hata kodu olarak alınmamalı.

**Uyumluluk riski** — Tek başına Rigid sunucu gövdesini eklemek eski istemcinin detail alanını yuva sanmasına yol açar. OldSro yuva tabanını 13 çıkararak hesaplıyor. Bu nedenle bugünkü iki uç birlikte korunmalı. Ayrıntı için sürüm denetimli ayrı bildirim veya iki uçta eşzamanlı sözleşme gerekiyor. Başarı, iptal ve hata ayrı sınanmalı.

## 3. Kayıt düzeni ve korumalar

- Rigid [0x54ab90](../../../decompile_rigid/SR_GameServer/functions/0x54ab90.c#L18) toplam sıfırsa 0, aksi durumda toplam − 1 döndürüyor. [0x54ac60](../../../decompile_rigid/SR_GameServer/functions/0x54ac60.c#L25) fiziksel üst sınırı 12 olarak ele alıyor. [Temizleme](../../../decompile_rigid/SR_GameServer/functions/0x54b070.c#L18) ilk kaydı ayırıyor, [ekleme](../../../decompile_rigid/SR_GameServer/functions/0x54b140.c#L23) normal satırları arkasına yazıyor.
- [İşaret okuma](../../../decompile_rigid/SR_GameServer/functions/0x54abd0.c#L18) ve [yazma](../../../decompile_rigid/SR_GameServer/functions/0x54abf0.c#L21) ilk 64 bit kaydın yüksek DWORD'unda 0x40000000 kullanıyor. Buradan tüm kaydın 62. biti olduğu hesaplanır. [Kod sırası](../../../decompile_rigid/SR_GameServer/functions/0x54a460.c#L16), [ters eşleme](../../../decompile_rigid/SR_GameServer/functions/0x54a4d0.c#L18), [yazıcı](../../../decompile_rigid/SR_GameServer/functions/0x54a8c0.c#L47) ve [okuyucu](../../../decompile_rigid/SR_GameServer/functions/0x54aa70.c#L18) ilk altı özel alanın üçer bit olduğunu gösteriyor. Sıra atha, soli, luck, astr, ape, rep. Devamında rein, nrep ve dura için farklı genişlikler var. Bit genişliği, oyun içinde izin verilen maksimum değer anlamına gelmez.
- OldSro [Wheel.h](../../SilkroadOnline/Wheel.h) normal satırların düşük DWORD'unda 0x574C0000 işaretini kullanıyor. [WheelEnchant.inl](../../SilkroadOnline/Server/SR_GameServer/WheelEnchant.inl#L66) korumaları ve belirli özel satırları ayrı tutuyor. [WheelRules.h](../../SilkroadOnline/Server/SR_GameServer/WheelRules.h#L80) kapasiteyi düşürüyor. [CSOItem](../../SilkroadOnline/Client/client/Gameplay/CSOItem.cpp#L361) aynı kimlikleri toplu gösteriyor. Rigid'in aynı kimlikli satırları tooltip ve karakter statında nasıl topladığı bu incelemede doğrulanmadı.
- **Doğrudan kopyalama yapılmamalı.** Aynı 12 alan farklı anlama geliyor. Mevcut OldSro eşyaları için eski okuyucu korunmalı. İşaretli ve işaretsiz kayıtlar, özel sayaçlar ve geçersiz biçimler ayrı test edilmeli. Dışarıdan örnek alınacaksa önce bir Rigid eşyasının kullanım öncesi ve sonrası MagParamNum ve MagParam1–12 değerleri karşılaştırılmalı.

## 4. Olasılıklar ve veri kaynağı

[Satır sayısı](../../../decompile_rigid/SR_GameServer/functions/0x5eccf0.c#L22) 1–10.000 çekilişi ve birikimli ağırlık kullanıyor. Sonuç indekse 2 eklenerek üretiliyor. [Sınırlama](../../../decompile_rigid/SR_GameServer/functions/0x496f40.c#L17) üreticide 2 ve 11 ile çağrılıyor. [Seçenek türü](../../../decompile_rigid/SR_GameServer/functions/0x5ecdb0.c#L20) ekipman sınıfından ayrı anahtar oluşturuyor. Dereceye ait seçenek tanımı bulunduğunda değer üretiliyor. [GameServer](../../../decompile_rigid/SR_GameServer/functions/0x903ea0.c#L955) ve [ShardManager](../../../decompile_rigid/SR_ShardManager/functions/0x7605c0.c#L956) aynı iki tablo kolunu 0xC3 ve 0xC4 ile ayırıyor. Bunlar veri yükleme dallarıdır. Oyun paketi opcode'u olarak kullanılmamalı.

OldSro [Wheel.cfg](../../SilkroadOnline/Server/SR_GameServer/Wheel.cfg) ve [SR_Config](../../JMX_CommonServers/Tools/ServiceManager/Plugins/SR_Config/WheelStore.h) üzerinden ayarlanıyor. Dört ayrı kademe istenirse Normal ve Star ayrılmalı. Bugünkü 97 alanlı düzenleyici, GameServer okuyucusu ve varsayılan dosya aynı anda güncellenmeli. Mevcut OldSro ağırlıkları D13 paketinden geliyor. Rigid'in tablo satırları görülmeden yüzde eşitliği veya 9/10/11 kademe tavanları doğrulanamaz.

## 5. Önerilen sıra ve kabul testleri

1. **Oyuncu geri bildirimi.** Pen için sunucunun seçtiği gerçek özellik adı ve iki değeri gösterin. Aynı değer tekrar geldiğinde ve iki STR satırı varken doğru tek satırı doğrulayın. Eski ve yeni simya pencerelerini ayrı deneyin.
2. **İlk Fate koruması.** Önceki normal satır sayısını ilk kullanımda alt sınır yapın. Önceki sayı kapasiteye sığmıyorsa tüketmeden reddedin. Bu yalnızca sayıyı korur. Yedi satırlı ekipmanda iki satırlık çekilişi zorlayarak ilk ve sonraki kullanımı karşılaştırın.
3. **Denge.** D7 eşitlik kontrolünü bilinçli koruyun. Rigid verisi bulunursa dört dağılımı ayrı doğrulayın. Fortune ve Pen için mevcut işaret şartını kaldırmadan önce işaretsiz eşyanın davranışı canlı örnekle ispatlanmalı.
4. **Kalıcılık.** 11 mavi ve dört korumayı birlikte desteklemek gerekiyorsa sürümlü kayıt dönüşümü planlayın. Güçlendirme, depo, Exchange, Item Linking, yeniden giriş ve geri dönüş testi geçmeden eski satırları değiştirmeyin.
5. **Tüketim.** OldSro önceden sonucu hazırlıyor. Rigid'de [temizleme ardından ekleme](../../../decompile_rigid/SR_GameServer/functions/0x5ed810.c#L223) var. Ekleme hatasında geri alma bu fonksiyon içinde görünmüyor. OldSro'nun geçici dizisini koruyun. [Hedef güncellemesi](../../SilkroadOnline/Server/SR_GameServer/Enchant.cpp#L341) ve [taş tüketimi](../../SilkroadOnline/Server/SR_GameServer/Enchant_Reinforce.cpp#L476) ayrı olduğundan SQL kesintisi ve yinelenen istek ayrıca test edilmeli.

## İnceleme sınırı

20 Aralık 2026 tarihli yerel Ghidra 12.2 çıktıları incelendi. Adresler yalnız bu Rigid derlemesine aittir. AgentServer'da Wheel'e ait ayrı bir doğrulama yolu bu taramada belirlenmedi. Bu analiz dosya ve çağrı akışı karşılaştırmasıdır. Canlı oyun, veri dönüşümü ve paket gönderimi yapılmadı.

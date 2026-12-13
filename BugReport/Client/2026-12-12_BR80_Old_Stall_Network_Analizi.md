# BR80 Old Stall Network karşılaştırması

12 Aralık 2026 · İstemci ve sunucu kaynaklarının statik incelemesi

**Sonuç.** BR80’de klasik Stall Network, açık tezgâhlardaki eşyaları arayan ve satın almayı aynı tezgahta tamamlayan bir sistem. OldSro’da klasik pencere, Media kaynakları ve üç istek yazıcısı var. Standart açılış yeni pencereye gidiyor. Arama sonucu da yalnızca yeni pencereye işleniyor. GameServer’da klasik ağın istek işleyicileri ve sorgu zinciri eksik. Bu nedenle `bOldStallNetwork = true` uçtan uca klasik sistemi etkinleştirmiyor.

## İstemci

| Konu | BR80 | OldSro |
|---|---|---|
| Açılış ve kapanış | `0x6EEE40` klasik `StallNetwork` arayüzünü açıyor. Arama açıkken kapanışta iptal göndericisini çağırıyor. [BR80](../../../decompile_sro_client/BR_80/SRO_Client/functions/0x6eee40.c#L24) | `CGInterface::ToggleStallNetworkWnd` şehir ve tezgâh kontrollerinden sonra `res_ui\\stallnetwork.2dt` yüklüyor. Kapanışta CNIF arama durumunu temizliyor. `bOldStallNetwork` varsayılanı `true` ve sembol yalnızca bildirim ve başlatmada geçiyor. [Açılış](../../SilkroadOnline/Client/client/Windows/CGInterface.cpp#L3348) · [Ayar](../../SilkroadOnline/Client/client/Windows/CUIWindowSwitch.cpp#L11) |
| Klasik pencere | `CIFStallNetwork`, `ifstallnetwork.txt` üzerinden `Create`, `StallSearch`, `StallSearchResult` bölümlerini açıyor. Kategori kontrolleri 41–43, sayfalama kontrolü 80. [BR80](../../../decompile_sro_client/BR_80/SRO_Client/functions/0x5fbae0.c#L56) | Aynı düzen bölümleri ve kontrol kimlikleri kaynakta mevcut. Eski pencere kategori, sınıf, sayfa, sıralama, fısıltı ve alım onayı işlevlerini içeriyor. Sayfa başına 15 sonuç. Media_Orj çıkarımında pencere, satır ve kategori dosyaları mevcut. [Pencere](../../SilkroadOnline/Client/client/Windows/CIFStallNetwork.cpp#L144) · [Kontroller](../../SilkroadOnline/Client/client/Windows/CIFStallNetwork.h#L145) · [Satır sayısı](../../SilkroadOnline/Client/client/Windows/CIFStallNetwork.h#L43) |
| Arama sonucu | `0xB461` alıcısı tabloda `LAB_007BD4F0`; alım ve iptal için de kayıt var. Arama ve iptal hedefleri decompile çıktısında ayrı fonksiyon gövdesi olarak bulunmadı. [BR80 tablo](../../../decompile_sro_client/BR_80/SRO_Client/functions/0x7c4280.c#L101) | `OnStallNetworkSearchResult` yalnızca `CNIFStallNetwork` örneği arıyor. Örnek yoksa satırları atlıyor. `OnStallNetworkBuyResult` klasik pencere için envanter gösterimi çağrısına dönebiliyor. [Arama](../../SilkroadOnline/Client/client/Network/CNetProcessSecond.cpp#L599) · [Alım](../../SilkroadOnline/Client/client/Network/CNetProcessSecond.cpp#L649) |

### Paket sözleşmesi

Boyutlar veri alanlarının bayt sayısıdır. BR80’den yazım sırası ve genişlikler, OldSro’dan alan adları doğrulandı.

| İşlem | İstek ve alanlar | Yanıt |
|---|---|---|
| Arama | `0x7461` · mod 1, sayfa 1, grup 4, sınıf 1. OldSro modları ilk arama 1, yeni arama 2, sayfa 3. BR80 sunucusunda mod 2 arama durumunu sıfırlıyor, mod 3 mevcut sonuçtan sayfa üretiyor. [BR80 yazıcı](../../../decompile_sro_client/BR_80/SRO_Client/functions/0x757ac0.c#L32) · [BR80 sunucu](../../../decompile_server_files/br_80/SR_GameServer/functions/0x511e70.c#L35) · [OldSro](../../SilkroadOnline/Client/client/Core/InterfaceNetSender.cpp#L1177) | `0xB461` |
| İptal | `0x7462` · boş gövde. [BR80](../../../decompile_sro_client/BR_80/SRO_Client/functions/0x757bb0.c#L32) · [OldSro](../../SilkroadOnline/Client/client/Core/InterfaceNetSender.cpp#L1188) | `0xB462` |
| Alım | `0x7463` · tezgâh kimliği 4, yuva 1, fiyat 8, miktar 2, ek alan 1, seri 8. Ek alanın BR80 semantiği kesinleşmedi. [BR80](../../../decompile_sro_client/BR_80/SRO_Client/functions/0x757c50.c#L33) · [OldSro](../../SilkroadOnline/Client/client/Core/InterfaceNetSender.cpp#L1194) | `0xB463` |

BR80 `0x473600` sonuç ve sayfa adetlerini yazar, sayfayı 15 kayıt üzerinden keser ve boş sonuç için iki sıfır üretir. OldSro alıcısı başarılı yanıtta sonuç ve sayfa adetlerini okur. `CNIFStallNetwork::ReceiveEntry` satırı eşya, tezgâh kimliği, satıcı adı, yuva, miktar, ek alan, fiyat ve seri olarak ayrıştırır. BR80’in satır serileştirme yardımcısı uçtan uca çözülmedi. Satır formatının tam uyumu ve BR80 hata yanıtları paket kaydıyla doğrulanmalı. OldSro’da sıfır sayfalı başarı, bekleme durumunu temizleyen satırdan önce dönüyor. [BR80 sayfa yazımı](../../../decompile_server_files/br_80/SR_GameServer/functions/0x473600.c#L53) · [OldSro satır okuyucusu](../../SilkroadOnline/Client/client/Windows/CNIFStallNetwork.cpp#L697) · [Boş sayfa](../../SilkroadOnline/Client/client/Network/CNetProcessSecond.cpp#L623)

## Sunucu

| Konu | BR80 GameServer | OldSro GameServer |
|---|---|---|
| Arama ve iptal | `0x511E70` arama durumunu ve sorguyu yönetiyor. `0x5120B0` sonuç sayfası için `0x473600` çağırıyor. `0x512160` arama bağlamını kapatıp `0xB462` gönderiyor. [Arama](../../../decompile_server_files/br_80/SR_GameServer/functions/0x511e70.c#L35) · [Yanıt](../../../decompile_server_files/br_80/SR_GameServer/functions/0x5120b0.c#L24) · [İptal](../../../decompile_server_files/br_80/SR_GameServer/functions/0x512160.c#L30) | `CGObjPC` paket tablosunda `0x7461–0x7463` için kayıt bulunmadı. Normal tezgâh açma, girme ve alma `0x70B*` grubunda. Open Market arama ve satın alma `0x750C` ve `0x750A` üzerinden `COpenMarketMgr` sınıfına gidiyor. [Tezgâh](../../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp#L2431) · [Open Market](../../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp#L2488) |
| İlan ve veritabanı | Tezgâh değişiklikleri klasik ağ kaydına ekleme, güncelleme ve silme işleri bağlıyor. `AQ_FMarketNetwork` reset, seçim ve `_FleaMarketNetworkInsert` çağrısı içeriyor. [Tezgâh](../../../decompile_server_files/br_80/SR_GameServer/functions/0x46d870.c#L129) · [Sorgu](../../../decompile_server_files/br_80/SR_GameServer/functions/0x441650.c#L174) | Open Market, `AQ_OpenMarket` ve `_OpenMarket` üzerinden ilan saklıyor. Klasik ağla aynı veritabanı sözleşmesi doğrulanmadı. [Open Market sorgusu](../../SilkroadOnline/Server/SR_GameServer/AsyncQuery_OpenMarket.cpp#L345) |
| Satın alma | `0x512240` isteği tezgâh işlemine yönlendiriyor. `CFleaMarket::SellFMarketNetworkItem` ve `0xB463` sonuç yolu mevcut. [Yönlendirme](../../../decompile_server_files/br_80/SR_GameServer/functions/0x512240.c#L53) · [İşlem](../../../decompile_server_files/br_80/SR_GameServer/functions/0x46d170.c#L232) · [Yanıt](../../../decompile_server_files/br_80/SR_GameServer/functions/0x46e6b0.c#L54) | `FleaMarket.cpp` içinde `0xB463` başarı yazıcısı var. İstek tablosunda klasik ağdan bu işleme ulaşan giriş bulunmadı. Open Market kendi alım yanıtı `0xB50A` kullanıyor. [Tezgâh yanıtı](../../SilkroadOnline/Server/SR_GameServer/FleaMarket.cpp#L772) · [Open Market yanıtı](../../SilkroadOnline/Server/SR_GameServer/OpenMarketMgr.cpp#L1097) |

BR80 AgentServer ve SR_ShardManager decompile C gövdelerinde bu altı opcode için doğrudan sabit veya `FMarketNetwork` sembolü eşleşmedi. ShardManager’da `_OpenMarket` referansı ayrıca mevcut. Klasik ağ için genel yönlendirme veya dolaylı kayıt ihtimali açık. [BR80 ShardManager](../../../decompile_server_files/br_80/SR_ShardManager/functions/0x4fd1e0.c#L659)

## Uyarlama kapsamı

1. İstemcide `CGInterface::ToggleStallNetworkWnd` klasik pencerenin açılış ve kapanışını anahtara bağlar. `CNetProcessSecond::OnStallNetworkSearchResult` aktif pencereye satırları aktarır. `CIFStallNetwork::RefreshPage` mevcut sıralama ve sayfa çizimini kullanır. Boş sonuç ve arama hataları bekleme durumunu kapatır.
2. GameServer’da `CGObjPC` paket tablosu ve klasik ağ arama bağlamı birlikte ele alınır. Açık tezgâh ilanlarının ekleme, değişiklik, kapanış ve alım sonrası güncellenmesi `CFleaMarket` yaşam döngüsüne bağlanır. BR80 kayıt şeması ve yordamların varlığı hedef shard’da doğrulanır.
3. İki istemciyle kategori ve sınıf filtresi, 0/15/16 sonuç, sayfa değiştirme, arama iptali ve başarılı alım doğrulanır. Satıcının tezgâhı kapatması, alıcının dolu envanteri ve aynı ilana iki alıcının erişmesi halinde oyuncu mesajı ve eşya tutarlılığı ayrıca kontrol edilir.

Bu rapor statik incelemedir. Oyun kodu değişikliği, derleme, veritabanı sorgusu ve canlı test yapılmadı.

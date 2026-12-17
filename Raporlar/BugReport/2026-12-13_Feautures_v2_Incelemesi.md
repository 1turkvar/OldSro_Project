# Feautures v2 paket incelemesi

**Kaynak klasör** `C:\Users\semih\Desktop\Feautures v2`. Üç ZIP ve ayrı bir birleşik Git yaması incelendi. Paket dokümanları vSRO 1.188 / OpenVSRO hedefi belirtiyor. OldSro uyumluluğu kaynak, `git apply --check` ve salt okunur yerel SQL sorgularıyla değerlendirildi.

| Paket | İşlev | İçerik |
| --- | --- | --- |
| `OpenVSRO_ItemChest_Release.zip` | Hesap bazlı ödül sandığı, teslim alma geçmişi, mağaza ve etkinlik ödüllerinin sandığa yönlendirilmesi | 101 dosya. Client ve GameServer yaması, 6 yeni C++ dosyası, kurulum/kaldırma SQL’i, 71 Media dosyası. |
| `OpenVSRO_Attendance_RollBook_Release.zip` | Günlük yoklama, takvim, ardışık/toplam gün ödülleri ve ödül seçimi | 154 dosya. Client ve GameServer yaması, 8 yeni C++ dosyası, kurulum/kaldırma SQL’i, 130 Media dosyası. Ödüller Item Chest’e gider. |
| `OpenVSRO_SummonFlowers_Release.zip` | Zemine yerleştirilen, canavar ve parti üzerinde farklı etkileri olan beş çiçek | 142 dosya. Client, GameServer ve ShardManager için 11 dosyalık yama, referans SQL’i, `Data` 46, `Media` 39 ve `Particles` 42 dosya. |
| `OpenVSRO_ItemChest_And_Attendance_Combined.patch` | Item Chest ve RollBook’un ortak Client/GameServer bağlantılarını birleştirir | 35 kaynak yolu. SQL ve Media dosyaları ilgili ZIP’lerden gelir. |

## Uyumluluk ve bulgular

1. **Summon Flowers, mevcut referans verisini etkiliyor.** Yerel `SRO_VT_SHARD` sorgusunda `_RefObjCommon` `41800–41819` aralığındaki 20 kaydın tamamı dolu. İlk dört kayıt Amalrun avatarlarına ait. `_RefObjItem` `21333–21347`, `_RefObjChar` `18891–18895`, `_RefSkillGroup` `1011–1015` ve `_RefSkill` `33788–33792` aralıkları da tamamen dolu. `Tab_RefTactics` `43861–43865` boş. Kurulum SQL’i bazı mevcut item/char kayıtlarını ID aralığıyla siliyor ve ardından sabit ID ile ekliyor. Çiçek verisi uyarlanacaksa boş kimlikler SQL ve istemci textdata dosyalarında birlikte tanımlanmalı. Kaynak `INSTALL_FLOWERS_SRO_VT_SHARD.sql`, satır 8–86.
2. **Item Chest mağaza işlemi yarıda kalabilir.** Paket `ItemChestMgr.cpp` içinde Silk kesintisini tamamladıktan sonra paket içindeki eşyaları ayrı ayrı sandığa yazıyor. Başarısız yazımlar sayaca eklenmiyor ve akış stok/bakiye güncellemesine devam ediyor. Kısmi teslim, tamamen başarısız teslim ve tekrar deneme için ödeme ile teslimi birlikte ele alan bir kayıt yolu gerekir. Sandıktan alma akışı da SQL’de alınmış işaretini envanter eklemesinden önce yazıyor. Dolu envanter için geri alma çağrısı var. İki adım arasındaki süreç kesintisi için kalıcı toparlanma doğrulanmadı. Kaynak `ItemChestMgr.cpp`, satır 648–662 ve 950–1040.
3. **RollBook SQL’i yerel şemada eksik tablolara dayanıyor.** Yerel veritabanında `_ItemChest`, `_RollBook_UserClaimLog`, `_RollBook_UserRollData`, `_RollBook_UserEventData`, `_RefRollBook` ve `_RefRollBook_PayItemList` tabloları bulunmadı. Item Chest kurucusu `_ItemChest` tablosunu ve RollBook kurucusu `_RollBook_UserClaimLog` tablosunu oluşturuyor. RollBook diğer dört tabloyu hazır varsayıyor. Kurulum ayrıca iki referans ödül tablosunu tümüyle temizliyor. Varsayılan çiçek ödül kodları yerel `_RefObjCommon` içinde yok. Yeni kurulum ve mevcut ayarları koruyan yükseltme ayrı sınanmalı. Kaynak `INSTALL_ROLLBOOK_SRO_VT_SHARD.sql`, satır 9–55, 74, 122 ve 265–275.
4. **Dört yama da OldSro’ya doğrudan uygulanamadı.** `git apply --check` üç tekil yamada ve birleşik yamada hata verdi. Paketler `client/CGInterface.cpp` gibi düz yollar kullanıyor. OldSro’da ilgili dosyalar `Windows/`, `Controls/` ve `Network/` altında. Summon Flowers, yolu eşleşen `Data/CSkillData.cpp` üzerinde de bağlam hatası verdi. İncelenen kaynaklarda aynı adla `ItemChest`, `RollBook` veya `SummonFlower` uygulaması bulunmadı. [CGInterface](../SilkroadOnline/Client/client/Windows/CGInterface.cpp) · [CIFSlotWithHelp](../SilkroadOnline/Client/client/Controls/CIFSlotWithHelp.cpp) · [CSkillData](../SilkroadOnline/Client/client/Data/CSkillData.cpp).
5. **Media dosyalarının bir kısmı ortak.** Attendance ve Item Chest arşivlerinde aynı yola yazılan 21 Media dosyasının SHA-256 değerleri eşleşti. OldSro’nun aktif `Media.pk2` içeriğiyle karşılaştırma yapılmadı. Çıkarılmış `Media_Orj` ve `Media_TRSRO` dizinlerinde paketlere benzer bazı takvim ve çiçek kaynakları görüldü. Ortak arayüz dosyalarının aktarımı öncesinde aktif PK2 ile dosya bazında karşılaştırma gerekli.

## Uyarlama sırası

1. Item Chest’i önce ayrı bir ödül kaynağıyla doğrula. Hesap sahipliği, dolu envanter, aynı isteğin tekrarı ve işlem kesintisi testleri geçmeden F10 mağazasını sandığa yönlendirme.
2. RollBook için gereken tabloları ve ödül verisini tanımla. Yerelde bulunan ödül kodlarıyla gün değişimi, ay değişimi ve bir ödülün tek kez verilmesini test et.
3. Summon Flowers için boş referans kimliklerini ayır. SQL, `Media.pk2`, `Data.pk2` ve `Particles.pk2` karşılıklarını birlikte doğrula. Kullanım süresi, arazi kısıtları, parti etkileri ve çiçeğin süre sonunda temizlenmesini test et.

**Doğrulama kapsamı** Arşivler ve yamalar okundu. SQL’den yalnızca tablo adları, referans ID doluluğu ve örnek eşya kodları sorgulandı. Derleme, kurulum ve canlı oyun testi yapılmadı.

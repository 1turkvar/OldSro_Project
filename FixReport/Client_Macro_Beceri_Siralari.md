# Macro Saldırı ve Buff sıraları

## TRSRO decompile

| Aşama | Doğrulanan davranış |
|---|---|
| Düzenleme ve sıralama | `by_chunk/chunk_0191.c:3992` içindeki `FUN_00ecc1e0` iki sayfayı döner. Eşya/beceri öğesinden aldığı alanları sırayla oluşturur. Liste adresi `&DAT_019bf774 + tab * 3` ile seçilir. Sekmelerin liste başlangıçları `DAT_019bf774` ve `DAT_019bf780` olur. |
| Değişiklik kontrolü | `chunk_0056.c:3445` içindeki `FUN_006d6c70` liste sayısını ve öğeleri sekme indisiyle karşılaştırır. Bellekteki öğe adımı 8 bayttır. |
| Kaydetme isteği | `chunk_0056.c:3542`, `FUN_006d6f30`, `0x7554` isteğinde iki farklı alan kullanır. İlk liste alanı 2, ikinci liste alanı 5. Dolu listede iki baytlık yük uzunluğu öğe sayısının beş katıdır. Her öğe bir bayt konum ve dört bayt kimlik taşır. Boş listede uzunluk 1 ve tek sıfır baytı yazılır. Dört ekipman alanı listelerden ayrı gönderilir. |
| Giriş ve kaydetme yanıtı | `chunk_0176.c:8667` sonrasında iki liste için konum ve kimlik ayrı ayrı okunur. `chunk_0176.c:8436` içindeki kaydetme onayı hata durumunu ayırır ve başarılı Beceri dalında ayrı liste yapılarına çağrı yapar. Sunucu tarafındaki saklama şeması bu dump içinde doğrulanmadı. |
| Çalışma | `chunk_0055.c:4688` çevresinde `DAT_019bf6d0` listesi gezilir ve ilk liste için ayrı yürütme indisi kullanılır. `chunk_0055.c:4983` içindeki `FUN_006ca620`, `DAT_019bf6dc` listesini `+0x284` indisiyle ilerletir. Aynı listeye `+0x288` üzerinden erişen ikinci akış da `chunk_0055.c:3965` çevresindedir. Bu adresler TRSRO sürümüne aittir. |

## OldSro uygulaması

- Saldırı ve Buff için 24'er yuva ve ayrı düzenleme listesi vardır. Bırakma sırasında becerinin türü açık sekmeyle karşılaştırılır. Bir sekmeden silme diğer sırayı etkilemez.
- Kaydet, iki sırayı tek kayıt olarak `Setting/MacroSkills.ini` içinde karakter adıyla yazar. İptal iki taslağı son başarılı kayda döndürür. Pencere yeniden açıldığında kayıt okunur.
- Beceri ve Auto Hunt aynı çalışma işlevini kullanır. İki ayrı sıra konumu vardır. İlk tercih Buff olur, başarılı bir kullanım sonrasında öncelik diğer listeye geçer. Uygun beceri yoksa öbür liste taranır. Aktif Buff, bekleme süresindeki veya MP'si yetersiz beceriler atlanır. Başlamak için en az bir kullanılabilir saldırı becerisi seçilmiş olmalıdır.
- OldSro, kayıt için yeni ağ paketi kullanmaz. Beceri kullanımı mevcut `RequestActionOnTarget` akışına gider. `InterfaceNetSender.cpp` içindeki `0x7074` biçimi `1, 4, DWORD beceri, BYTE hedefVar, [DWORD hedef]` olarak korunur. `NetProcessInInterface.cpp` içindeki `0xB074` kilit yanıtı ve sunucudaki `GObjChar_2.cpp` işlem kaydı kontrol edildi.

## Doğrulama

VC++ 2005 SP1 ile 24 + 24 yuva kayıt/yükleme, iki farklı karakterin kaydının ayrılması ve bozuk kaydın reddi test edildi. Canlı oyunda Sekme, Kaydet, İptal ve yeniden giriş akışı ile farklı becerilerin kullanım sırası kontrol edilmelidir.

[Macro pencere kaynağı](../SilkroadOnline/Client/client/Windows/CNIFMacroWnd.cpp) · [Beceri isteği](../SilkroadOnline/Client/client/Core/InterfaceNetSender.cpp)

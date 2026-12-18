# SR_GameServer dump incelemesi — 18 Aralık 2026

## Sonuç

BinOut/Server_Bin/Dump altındaki dört minidump aynı Haroeris etkinliğinin açılış ve kapanış yollarına işaret ediyor. Dört ayrı süreç çökmesi yok. PID 20668 başlangıcı 07:46:57. GameLog/SR_GameServer_20261218_074657.log içinde 17:59:56'da aynı 0x468C iş parçacığı yeniden RollBook ve Chest işlemiş. FatalLog içinde olay anlarına ait açıklama yok.

| Yerel saat | Dosya sonu | Doğrulanmış dönüş adresi | İşlem |
|---|---|---|---|
| 15:30:01 | _1.dmp | 0x005F1D15 | OpenGates, tür 3 ve bTeenage != 1. Katman bağlanmadan erken dönüş. |
| 17:00:00 | _2.dmp | 0x0059AC08 | GetBoundLayer, m_mapBoundLayer içinde dünya yok. |
| 17:00:00 | _3.dmp | 0x005F1905 | CloseGates içinde derleyicinin yerleştirdiği CheckBoundLayer başarısız. |
| 17:00:00 | _4.dmp | 0x005F190A | Aynı kapanışta UnbindWorldLayer başarısız. |

## Kanıt

Minidump ExceptionStream içinde dört kez 0xE06D7363, adres 0x7543D6B4, thread 0x468C. MSVC istisna türü .PAD (char*), metin oops. Yığın taramasında bulunan yukarıdaki dört adresin her birinden önceki E8 çağrısı eşleşen EXE içinde 0x007B9810 BSAssertFail hedefine gidiyor. İlk çağrının önünde 3 değerine ayrılan dal ve bTeenage için 1 karşılaştırması var. Kapanışta 0x005F18EB öncesindeki çağrı 0x0059ABD0 GetBoundLayer hedefine gidiyor. Adresler bu derlemeye özel. Semboller PDB public kayıtlarından çözüldü. Tam debugger stack unwind yapılmadı.

- İmaj tabanı 0x00400000, PE zaman damgası 0x6B228D14. Dump, EXE ve PDB RSDS GUID A7F986F9-1404-4EF4-A587-DD7EB77F5DF1, Age 5 eşleşti.
- [Kazanan türleri](../../SilkroadOnline/Server/SR_ShardManager/AssociationReputation.h#L28) ve [hesaplama](../../SilkroadOnline/Server/SR_ShardManager/AssociationReputation.cpp#L241) normal serviste de eşit puana ASSOC_WINNER_DRAW (3) veriyor. [ShardTempleGate](../../SilkroadOnline/Server/SR_ShardManager/ShardTempleGate.cpp#L557) bu değeri gönderiyor. Olay anındaki gerçek puanlar dump üzerinden bilinmiyor.
- [GameServer](../../SilkroadOnline/Server/SR_GameServer/GameSJ_TempleOfHaroerisGate.cpp#L178) 3 için hizmet türünü kontrol ediyor. Satır 182'de dönünce 226'daki BindWorldLayer çalışmıyor. Ayrıca 151'de ayrılan bildirimin bu çıkışta bırakılmaması ayrı bir kaynak yönetimi riski.
- [CloseGates](../../SilkroadOnline/Server/SR_GameServer/GameSJ_TempleOfHaroerisGate.cpp#L102) bağ çözmeyi koşulsuz çağırıyor. [PublicInstance.cpp](../../SilkroadOnline/Server/SR_GameServer/PublicInstance.cpp#L169) 174, 188 ve 197. satırlarda aynı başarısızlığı üç kez bildiriyor. Açılış ve kapanış arasındaki nedensel bağ güçlü çıkarım. İki olayın dünya ve katman kimlikleri ayrıca loglanmalı.

## Dağıtım farkı

[Son dağıtım listesi](../FixReport/2026-12-18_OpenVSRO_21_24.sha256) ile inceleme anındaki BinOut farklı. SR_GameServer.exe SHA-256 9CDC9A007E7D67957781663E909F6EE52070CF1F3FAD0D42B8FA94D6E099CB24, SR_ShardManager.exe 55E5E6BA8AD2476C52F68B2FA9D64FFE298CB3F45404047A4CB791DAD7787A74. build/fast/bin içindeki GameServer dağıtım listesiyle eşleşiyor. Dosyaları hangi işlem değiştirdiği bilinmiyor. Mevcut kaynakta da tür 3 kontrolü bulunduğundan yalnızca EXE değiştirmenin bu hatayı çözmesi beklenmez.

## Önerilen düzeltme ve test

Önce normal serviste beraberlik halinde uygulanacak giriş kuralını doğrula. ShardManager ile GameServer kararını tutarlı hale getir. Yalnızca başarıyla bağlanan aynı dünya ve katmanı çöz. Tekrarlı kapanış başka bir etkinliğin katmanını silmemeli. Açılıştaki erken dönüşlerde bildirim sahipliğini temizle. Açılış ve kapanışa dünya, katman, kazanan, hizmet türü ve bağlama sonucu ekle.

Normal serviste iki tarafın galibiyetini, sıfır ve eşit pozitif puanı, teenage modunu, başarısız açılışı ve çift kapanışı test et. Başarılı durumda kapı, ışınlanma, Haroeris doğumu ve kapanış doğrulanmalı. Bu incelemede sunucu yeniden başlatılmadı, kod ve veri değiştirilmedi.

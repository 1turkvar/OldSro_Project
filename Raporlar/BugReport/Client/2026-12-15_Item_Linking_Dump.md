# Item Linking · 15 Aralık 2026

## Sonuç

İki çökmede de istemci, Item Linking yanıtında kalan veri sıfırken dört bayt daha okuyor. BinOut GameServer eski paket biçimini kullanıyor. İstemcide eski ve kısa yanıtlara karşı uzunluk kontrolü eksik. Kaynak ağacında henüz commit edilmemiş protokol değişiklikleri var. İnceleme sırasında kaynak, EXE, PDB ve SQL değiştirilmedi.

## Dump kanıtı

| BinOut/Client_Bin/Dump | İstisna | İleti |
|---|---|---|
| 23-42-11 · 44_22 | 0xC0000005, EIP 0x00B1302A | MSGID:0xB590,R(2),W(2),T(4) |
| 23-44-45 · 42_22 | 0xC0000005, EIP 0x00B1302A | MSGID:0xB590,R(2),W(2),T(4) |

İki dump ve BinOut istemci EXE’sinde zaman damgası `6B21A5A8`, RSDS GUID `C3EDE73E-D744-4040-B50A-99F26F5A6AEF`, yaş 29. DbgHelp eşleşme uyarısı verdiği için PDB bilgi ve DBI akışları doğrudan okundu. GUID ve yaş doğrulandı. Aşağıdaki adresler bu sürüme aittir. Zincir x86 yığınındaki dönüş adresleri, PDB genel sembolleri ve çağrı talimatlarından türetildi.

| Dönüş adresi | İşlev |
|---|---|
| 0x0052C641 | CNetProcessIn::Dispatch |
| 0x0055A654 | CNetProcessIn::OnItemLinkCreateAnswer |
| 0x005595D9 | CNetProcessIn::OnItemLinkInfoAnswer |
| 0x00529799 | CMsgStreamBuffer::ReadBytes |
| 0x00B2AF21 | BSAssertDialog |

Yığında dosya adı `MsgStreamBuffer.h` ve satır `0xF7` (247) var. [ReadBytes](../../SilkroadOnline/Client/client/FileSystem/MsgStreamBuffer.cpp#L125) bu numarayla sınır aşımı bildiriyor. Sıfır adresine yazma bu bildirim zincirinde gerçekleşiyor. İki dump’ta da çağrı çerçevelerindeki yerel değişkenlerden `byAction=2`, `byFound=3` elde edildi. Bunlar ağ kaydından okunmadı.

## Sürüm uyuşmazlığı

- BinOut istemci SHA-256 `DEB3B947E0D92E914B211C97D9703ED5A15F1DA80119DBBAEBBC99C34B800DE0`.
- BinOut GameServer SHA-256 `61636E00595BF3E6B77CC888FB14294AD8DD4DA156F796F740983A784A0CE990`. PDB yaşı 6, oluşturma işleyicisi `0x0047CB90`. Makine kodu doğrudan alan, yuva ve referans kimliği okuyor.
- FAST GameServer SHA-256 `40633B3A5862E069DF65EDDD4077D04468E0A9105E2BA52BF7B4706CDD6185DA`. PDB yaşı 7, işleyici `0x0047D1B0`. İlk baytı eylem olarak okuyup 2 ile karşılaştırıyor. Derleme saati 23:42:24. Diskteki bu çıktı ilk dump’tan sonra oluşmuş.

Eski sunucuda oluşturma isteği 6 bayt, yeni istemcide 7 bayt. [Ctrl+tıklama](../../SilkroadOnline/Client/client/Controls/CIFSlotWithHelp.cpp#L5856) artık başa eylem ekliyor. Eski sunucu alan ve yuva değerlerini kaymış okuyor. Eski ret yanıtı `02 03` sonuç 2 ve geçersiz yuva 3 anlamına geliyor. [Yeni istemci](../../SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp#L5504) 2’yi bilgi eylemi kabul ediyor. 3 tanımsız olduğu halde süresi dolmuş bağlantı dalında DWORD okuyor. Dump’taki R=2, W=2, T=4 tam bu koşulla eşleşiyor. Başlangıçta hangi eşyanın tıklandığı dump’tan doğrulanamadı.

## CSRO-R karşılaştırması

Kaynak kökü `C:\Users\semih\Desktop\GitHub\decompile_csro-r`. Önceki decompile_274 incelemesinden ayrı bir dağıtım.

| Dosya | Doğrulanan davranış |
|---|---|
| SR_GameServer/functions/0x5427a0.c:817–822 | İki ayrı işleyici kaydı |
| SR_GameServer/functions/0x551f90.c:53–82 | OnSR_CHAT_LINK_ITEM_INFO_REQ, en az 13 olan yuva ve isim kontrolü, 0xB505 yanıtı |
| SR_GameServer/functions/0x5516f0.c:93–160 | OnSR_CHAT_LINK_ITEM_REQ, 1–3 eşya, seri başına en az 8 bayt, geçerli eşya ve kanal kontrolü |
| csro-r/SRO_Client/functions/0x883710.c:110–132 | 0x7504 gönderimi |
| csro-r/SRO_Client/functions/0x90c750.c:674–679 | 0xB505 → 0x928400, 0xB504 → 0x922230 |
| csro-r/SRO_Client/functions/0x928400.c ve 0x922230.c | Sekiz baytlık kimlik okumaları |

OldSro [ortak tanımları](../../SilkroadOnline/ItemLinkCommon.h) 32 bit bağlantı kimliği, 30 dakika süre ve 5.000 kayıt sınırı kullanıyor. [Sunucu](../../SilkroadOnline/Server/SR_GameServer/GObjChar_2.cpp#L369) yeni akışta 0x7590/0xB590 üzerinden eylem 1 ve 2’yi ayırıyor. Ayrı 0x7591/0xB591 bilgi yolu da kayıtlı. CSRO-R paketleri doğrudan uyumlu değil.

## Düzeltme ve doğrulama sırası

1. İstemcide eylem, sonuç ve kalan uzunluğu okumadan önce denetle. Eski iki baytlık retleri güvenle sonlandır. Bekleyen linki temizle. Bilgi yanıtında wSize ile kalan alanı karşılaştır ve eşya okumasını bu alanla sınırla. Genel ReadBytes denetimini koru.
2. Sunucuda istek boyunu doğrula. [Yuva dönüşümünü](../../SilkroadOnline/Server/SR_GameServer/ItemLinkManager.cpp#L70) çanta ve ekipmanda ayrı doğrula. İki tarafı aynı kaynak sürümünden derleyip birlikte dağıt.
3. [Sohbet](../../SilkroadOnline/Client/client/Windows/CIFChatViewer.cpp#L206) işaretçileri eşya adına göre saklıyor. Aynı isimli iki farklı eşya önceki bağlantıyı değiştirebilir. Çoklu satırda seçim tüm satır metnine bakıyor. Bağlantı kimliğini mesaj ve tıklanan metin aralığıyla sakla.
4. Regresyon testi için iki baytlık ret, kesik bilgi, geçersiz sonuç, süresi dolmuş kimlik ve geçerli yanıtları dene. Canlıda ilk çanta yuvası, ekipman, aynı adlı iki eşya ve üç bağlantılı mesajı kontrol et.

İnceleme dump ve kod karşılaştırmasıyla sınırlı. Canlı oyun testi, derleme ve dağıtım yapılmadı.

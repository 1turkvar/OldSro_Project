# Guild Point uygulaması · 14 Aralık 2026

[Ortak hesap](../../GuildDonation.h) · [Şema ve prosedür](Install.sql) · [İstemci](../../Client/client/Windows/CIFGuildPointUp.cpp) · [GameServer](../SR_GameServer/Guild.cpp) · [ShardManager](../SR_ShardManager/Guild.cpp)

## Kurulum

SRO_VT_SHARD üzerinde Install.sql uygulanır. SQL Server uyumluluk düzeyi 100 için anahtar dönüşümü CONVERT kullanır. ShardManager bağlantısının dbo._OldSroDonateGP için EXECUTE yetkisi olmalı. GameServer ve ShardManager aynı sürümle açılmalı. Eski ShardManager yeni istek sonundaki alanları okumadan eski yanıtı döndürebilir.

İstemci 0x7258 ile dört bayt miktar gönderir. 0xB258 başarı yanıtında dört bayt miktar veya hata yanıtında iki bayt hata vardır. İstemcideki gösterge iki GP sayacı ve SP üzerinden hesaplanan en yüksek bağıştır.

## Sunucu sözleşmesi

- 0x78F7 tür 42 sonrasında sırasıyla 4 bayt GameID, 4 lonca, 4 karakter, 4 miktar, 4 SP, 16 işlem kimliği ve 4 işlem modu bulunur. 0xB8F7 yanıtı GameID, 42 işareti, 16 bayt aynı kimlik, sonuç ve hata varsa WORD içerir. Diğer lonca işlerinin alanları korunur.
- Mod 0 üç bakiyeyi eski değer şartıyla tek transaction içinde değiştirir. Başarı sonrası GS bellek SP’sini eşler, ShardManager farkı yayınlar. Mod 1 ilk zaman aşımında kaydı sorgular. Bulunmayan kimlik iptal kaydı alır. İkinci zaman aşımında mevcut hata yolu çalışır. Mod 8 otomatik GP için SP kesmez.
- SQL 1 yeni kayıt, 2 önceden kabul edilmiş aynı istek, 0 ret döndürür. Aynı kimlik yeni bağış için kullanılmaz. İşlem tablosunun silinmesi geçmiş isteklerin tekrar kontrolünü kaldırır.
- Bellek SP’si henüz SQL’e yazılmadıysa güncel olmayan değerle işlem reddedilir. Bu durumda karakter kaydı eşitlendikten sonra yeniden denenir. Hem normal yanıt hem durum yanıtı kaybolursa otomatik uzlaştırma garanti edilmez. Tekrar denemeden önce işlem tablosu ve karakter durumu karşılaştırılır.

## Test

Test.ps1 tempdb içinde geçici tablolarla çalışır. TestWire.ps1 gerçek yanıt yöneticisini, oturum kontrolünü ve ShardManager işleyicisini taklit ağ ve kayıt nesneleriyle derler. [Hesap testi](../../../AnalizRaporu/GuildPoint/TestDonation.cpp) ortak başlığı kullanır.

Oyunda lonca üyesi ve SP’si olan karakterle başlangıç SP, lonca GP ve üye katkısını kaydet. Önce 1 SP bağışla. Beklenen farklar sırasıyla -1, +1, +1. Oyuna yeniden girip doğrula. 0 ve kapasite üstündeki değerlerle üç kayıt değişmemeli. Aynı anda son kapasiteyi kullanan iki üyede yalnız kalan alana sığan işlem kabul edilmeli.

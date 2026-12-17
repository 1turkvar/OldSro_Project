# Guild Point bağışı · 14 Aralık 2026

**Sonuç** — Bizim ShardManager hem lonca hem üye sayacında üst sınırı zaten denetliyor. İstemci yalnız oyuncunun SP sınırını gösteriyor. Bu nedenle sunucunun reddedeceği tutarı seçmek mümkün. Canlı taşma veya SP kaybı doğrulanmadı.

## Sürüm karşılaştırması

Adresler yalnız bağlı Ghidra arşivi için geçerli. v188 sunucu sütunları mevcut projenin kaynak karşılığıdır.

| Sürüm | 0x7258 gönderen | GS başarı akışı | ShardManager bağış yolu |
|---|---|---|---|
| v188 | [81FAB0](../../../decompile_sro_client/v188_Client_Decompile/functions/0x81fab0.c#L32) | [OnSPDonated](../../SilkroadOnline/Server/SR_GameServer/Guild.cpp#L3744) | [DonateGP](../../SilkroadOnline/Server/SR_ShardManager/Guild.cpp#L375) |
| BR_80 | [755CE0](../../../decompile_Br80Client/SRO_Client/functions/0x755ce0.c#L32) | Ayrı doğrulanmadı | [437830](../../../decompile_Br80Client/BR_80/SR_ShardManager/functions/0x437830.c#L58) → [433360](../../../decompile_Br80Client/BR_80/SR_ShardManager/functions/0x433360.c#L37) |
| v274 | [81DE70](../../../decompile_274/VSRO274_Decompile/functions/0x81de70.c#L32) | [607190](../../../decompile_274/game274/functions/0x607190.c#L30) | [440770](../../../decompile_274/shar274/functions/0x440770.c#L58) → [43C140](../../../decompile_274/shar274/functions/0x43c140.c#L37) |
| CSRO-R | [8B5D80](../../../decompile_csro-r/csro-r/SRO_Client/functions/0x8b5d80.c#L32) | [61F930](../../../decompile_csro-r/SR_GameServer/functions/0x61f930.c#L29) | [43C970](../../../decompile_csro-r/SR_ShardManager/functions/0x43c970.c#L58) → [438200](../../../decompile_csro-r/SR_ShardManager/functions/0x438200.c#L37) |
| Rigid | [917670](../../../decompile_rigid/SRO_Client/functions/0x917670.c#L32) | [6EDCD0](../../../decompile_rigid/SR_GameServer/functions/0x6edcd0.c#L31) | [5DFA10](../../../decompile_rigid/SR_ShardManager/functions/0x5dfa10.c#L58) → [5D87B0](../../../decompile_rigid/SR_ShardManager/functions/0x5d87b0.c#L30) |

- Beş gönderen de miktarı dört bayt yazıyor. Ghidra imzasındaki undefined1 tek başına paket boyunu göstermiyor. [v188 onayı](../../../decompile_sro_client/v188_Client_Decompile/functions/0x70bcd0.c#L18) ve [v274 onayı](../../../decompile_274/VSRO274_Decompile/functions/0x7093a0.c#L18) metni sayıya çevirip gönderiyor. Diğer üç sürümün onay işleyicisinden doğrudan çağrı doğrulanamadı.
- BR_80, v274 ve CSRO-R bağış gövdelerinde üye ve seviye denetimleri ile 3 ve 2 numaralı iki kayıt güncellemesi görülüyor. Bu gövdelerde açık bir çift INT_MAX kontrolü bulunmadı. Yardımcı fonksiyonların ve SQL katmanının tamamı hakkında sonuç çıkarılamaz.
- Rigid CGuild::DonateStuff sıfır miktarı, loncayı, üyeyi ve seviyeyi kontrol ediyor. [Lonca](../../../decompile_rigid/SR_ShardManager/functions/0x5d7660.c#L18) ve [üye](../../../decompile_rigid/SR_ShardManager/functions/0x5d7850.c#L18) alanlarına toplamları geçirip [asenkron iş](../../../decompile_rigid/SR_ShardManager/functions/0x63e080.c#L54) hazırlıyor. [Hata yanıtı](../../../decompile_rigid/SR_ShardManager/functions/0x62f490.c#L21) istek kimliğini kullanıyor. Log metninde <= 0 yazsa da görünen dal == 0. Rigid’de daha güçlü bir üst sınır çözümü doğrulanmadı.
- v274, CSRO-R ve Rigid GS gövdelerinde işteki miktarın negatifi, 0x80 kayıt adımı ve 0xB258 yanıtı aynı sırada. Projedeki SP düşümüyle eşleşiyor.

## Projedeki karar noktaları

1. [CIFGuildPointUp](../../SilkroadOnline/Client/client/Windows/CIFGuildPointUp.cpp#L109) 12 hane ve karakter SP sınırı kullanıyor. OnOkButton _wtoi ile gönderiyor. v188 0x0070BCF2 bu çağrının gönderim adımı. [SendRequest7258](../../SilkroadOnline/Client/client/Core/InterfaceNetSender.cpp#L835) bir DWORD yazıyor. [İstemci yanıtı](../../SilkroadOnline/Client/client/Network/CNetProcessSecond.cpp#L482) başarıda miktarı, başarısızlıkta hata kodunu okuyor.
2. [OnGuildReqB258](../../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp#L6048) → [RequestB258](../../SilkroadOnline/Server/SR_GameServer/Guild.cpp#L4371) sıfır, yaşam, lonca, seviye ve SP kontrolünden sonra iş 42 gönderiyor. [İş kaydı](../../SilkroadOnline/Server/SR_GameServer/Guild.cpp#L3121) hesap, karakter, lonca ve miktarı tutuyor.
3. [OnDonateSP42](../../SilkroadOnline/Server/SR_ShardManager/Guild.cpp#L2635) ve [OnDonateSP](../../SilkroadOnline/Server/SR_ShardManager/Guild.cpp#L1107) aynı DonateGP kontrolünü kullanıyor. İki ayrı yazımdan ikincisi başarısız olursa ilkini geri yazmaya çalışıyor. Geri yazma da başarısız olursa tutarsızlık loglanıyor. İş 8 ve 42 aynı yanıt sözleşmesine sahip değil.
4. [Bildirim](../../SilkroadOnline/Server/SR_ShardManager/Guild.cpp#L1401) miktar farkını yayınlıyor. [GS önbelleği](../../SilkroadOnline/Server/SR_GameServer/Guild.cpp#L2041) bu farkı ekliyor. Başarıda OnSPDonated, JID ile oyuncuyu bulup talepteki miktarı düşüyor. Yalnız ShardManager miktarı kırparsa SP kesintisi ve yazılan GP ayrışabilir. 10 SP talebine karşı 3 GP yer varsa 7 SP fark doğar. Mevcut DonateGP bu isteği reddeder.

## Önerilen uygulama sırası

**P0 · Miktar bütünlüğü.** [DonationPolicy.h](DonationPolicy.h) VC8 uyumlu örnektir. Yalnız negatif olmayan değerlerde aşağıdaki hesap yapılır.

    kapasite = min(SP, INT_MAX - GatheredSP, INT_MAX - GP_Donation)

Mevcut paket ve SQL int alanları korunur. SRO_ClientLib içindeki GuildPoints.cpp ve InterfaceNetSender.cpp yalnız lonca toplamını gözetiyor. SRO_ClientLib.cpp satır 82 başlatmayı yorum satırında bırakmış. Otomatik azaltma yerine kullanıcı yeni tutarı görüp tekrar onaylamalı.

- OnCreate ve OnOkButton içinde [dwGuildPoints](../../SilkroadOnline/Client/client/Gameplay/SGuildInfo.h) ve yerel üyeye ait [dwDonatedPoints](../../SilkroadOnline/Client/client/Gameplay/SGuildMember.h) yeniden okunmalı. Eksik üye kaydı sıfır sayılmamalı. Parse veya Check başarısızsa gönderme ve pencereyi kapatma. Kalan kapasiteyi göster. Sıfır kapasitede onayı kapat.
- RequestB258 içinde iş oluşturmadan önce güncel SP ve iki sayaçla tekrar kontrol et. Negatif değerleri önce işaretli biçimde reddet. Yetersiz SP için mevcut 0x4C32 korunmalı. DonateGP içinde iki negatif sayaç da reddedilmeli. Yarışta son kararı ShardManager verir. Gelen isteği tam kabul et veya tamamını reddet.
- Üyenin toplam bağışı loncanın harcanabilir GP’sinden bağımsızdır. Lonca GP harcadığında üyeye yeniden bağış alanı açılmayabilir. Kalıcı olarak INT_MAX değerine ulaşan üyeler için ayrı bir ürün kararı gerekir. Sayacı sıfırlamak katkı sıralamasını değiştirir.

**P1 · Kayıt ve oturum bütünlüğü.** İki UPDATE aynı bağlantı ve transaction içinde olmalı. Her ikisinde beklenen eski değer, üye-lonca bağı ve etkilenen satır sayısı kontrol edilmeli. Başarısızlıkta rollback ve önbellek yenileme, commit sonrasında bildirim yapılmalı. Bu transaction tek başına GS tarafındaki SP düşümünü kapsamaz. Karakter başına bekleyen SP’yi diğer harcamalardan ayır. Yanıtta karakter ve başlangıç oturumunu doğrula. Tekrarlanan sonucun ikinci kesinti yapmaması için kalıcı benzersiz işlem kaydı kullan. Bağlantı koparsa bekleyen işlemi uzlaştır. Sadece callback dönüşünü kesmek kalıcı GP ile SP’yi ayırabilir. Bu riskler kaynak incelemesinden türetildi, canlıda üretilmedi.

## Doğrulama

14 Aralık 2026 salt okunur SRO_VT_SHARD kontrolünde _Guild.GatheredSP, _GuildMember.GP_Donation ve _Char.RemainSkillPoint alanları int NOT NULL. Bir lonca, en yüksek toplam 0, üye satırı yok. Negatif kayıt görülmedi. Üye olmadığı için canlı bağış sınanmadı.

Proje kökünden çalıştırma komutu

    cmd /c "call toolchain\env.cmd && cl /nologo /W4 /EHsc /MT /Fobuild\gp-review.obj /Febuild\gp-review.exe AnalizRaporu\GuildPoint\TestDonation.cpp && build\gp-review.exe"

[TestDonation.cpp](TestDonation.cpp) geçti. Metin taşması, sıfır, negatif sayaç, SP yetersizliği, iki farklı tavan, tam sınıra ulaşma ve değişen kapasiteyle yeniden kontrol sınandı. Bu tek süreçli hesap testidir. Gerçek eşzamanlılık, SQL hatası, yeniden giriş ve yinelenen yanıt sınanmadı. Entegrasyonda iki oyuncu aynı son kapasiteye bağış yaparken yalnız geçerli miktarlar işlenmeli. İkinci yazım hatasında üç bakiye de değişmemeli. Tekrarlanan yanıt ve oturum değişiminde başka karaktere veya ikinci defa kesinti yapılmamalı.

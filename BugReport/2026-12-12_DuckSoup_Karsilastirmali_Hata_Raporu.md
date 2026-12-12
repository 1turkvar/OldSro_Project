# DuckSoup ve OldSro paket akışlarının karşılaştırması

Yerel `ducksoup-main` arşivindeki vSRO188 AgentServer kontrolleri ve paket tanımları OldSro çalışma ağacıyla karşılaştırıldı. Üç açık sunucu bulgusu ve iki yanıt işleyicisini etkileyen bir istemci bulgusu kaynakta doğrulandı. İki eski GameServer sorununun düzeltmesi kaynakta mevcut. Çalışan ikililer ve canlı oyun etkisi doğrulanmadı.

DuckSoup başvuru kaynakları `DuckSoup/Agent/Vsro/ExploitHandler.cs` (çıkış, lobi, mastery, Berserk, lonca ve avatar), `DuckSoup/Agent/Vsro/BugfixHandler.cs` (Snow Shield) ve `PacketLibrary/VSRO188/Agent` (paket şemaları). Satır numaraları incelenen yerel arşive aittir. [DuckSoup kontrolleri](<C:/Users/semih/Desktop/ducksoup-main/DuckSoup/Agent/Vsro/ExploitHandler.cs:21>) · [Snow Shield kontrolü](<C:/Users/semih/Desktop/ducksoup-main/DuckSoup/Agent/Vsro/BugfixHandler.cs:22>).

## Açık sunucu bulguları

### Yüksek · ShardManager çıkış bildirimi göndereni doğrulamıyor

DuckSoup `ClientLogoutRequest` içinde istemci evresini, aktif karakteri ve çıkış modunu denetliyor. OldSro `CMainProcess::OnMsg_7005`, GameServer çıkış bildirimini işlerken gönderen bağlantının rolünü ve hedef karakterin o sunucuyla ilişkisini doğrulamıyor. ShardManager kaydı silinip AgentServer bağlantısı kapanırken GameServer kaydı kalabilir. Kayıt kalırsa `CLobby::CanEnter` yeniden girişi reddeder. Ayrıntılı çağrı zinciri mevcut raporda. [DuckSoup denetimi](<C:/Users/semih/Desktop/ducksoup-main/DuckSoup/Agent/Vsro/ExploitHandler.cs:120>) · [OldSro işleyicisi](../SilkroadOnline/Server/SR_ShardManager/MainProcessUser.cpp#L335) · [Önceki rapor](ShardServer/2026-12-12_Logout_Oturum_Denetimi.md).

**Çözüm.** ShardManager, kalan paket uzunluğunu ve bildirim türünü denetlesin. Altyapının doğruladığı kaynak bağlantısından GameServer rolünü ve kimliğini çözsün, kimliği hedef oturumun mevcut GameServer’ı ile eşlesin ve bildirim için geçerli çıkış veya geçiş durumunu denetlesin. Bu kontroller rezervasyon iptalinden ve oturum değişikliklerinden önce çalışmalı. `GetServerBodyIDIfGameServer` ismine rağmen yalnızca bağlantıya bağlı çalışan gövdeyi arıyor. Rol denetimi ayrıca yapılmalı. Doğrudan ve relay üzerinden gelen bildirimlerde gerçek bağlantı kimliği korunmalı. AgentServer’da istemci çıkış isteği aktif dünya oturumu, tam paket uzunluğu ve geçerli mod ile sınırlandırılmalı. [Bağlantı çözümleyici](../SilkroadOnline/Server/SR_ShardManager/MainProcess.cpp#L888) · [Relay işleyicisi](../JMX_ServerFramework/ServerFramework/ServerProcess.cpp#L320) · [AgentServer giriş denetimi](../JMX_CommonServers/AgentServer/AgentMainProcess.cpp#L323).

### Orta · Karakter lobisi paket biçimini işlemden önce doğrulamıyor

DuckSoup `ClientCharacterSelectionActionRequest` içinde lobi evresini ve ayrıştırma sonrası kalan baytları kontrol ediyor. OldSro `OnMsg_7007`, eylem alanı okumasının sonucunu kontrol etmeden işlem seçiyor. Tanınmayan eylem normal protokol hatası yerine `BSAssertFail()` yoluna gidiyor. Karakter listesi işlemi kalan içeriğin tüketildiğini doğrulamadan yanıt üretiyor. `BSAssertFail()` yapılandırmaya göre tanılama çıktısı üretebilir. Servisin çöktüğü doğrulanmadı. Eylem ve tam paket biçimini dağıtımdan önce doğrula. Bozuk istekleri normal protokol reddine yönlendir. [DuckSoup denetimi](<C:/Users/semih/Desktop/ducksoup-main/DuckSoup/Agent/Vsro/ExploitHandler.cs:95>) · [Lobi dağıtımı](../SilkroadOnline/Server/SR_ShardManager/MainProcessUser.cpp#L400) · [Liste işleyicisi](../SilkroadOnline/Server/SR_ShardManager/MainProcessUser.cpp#L436) · [Assert davranışı](../JMX_Library/BSLib/BSDebug.cpp#L353).

### Orta · Mastery puanı ile seviye artışı uyuşmuyor (`GS-1390`)

DuckSoup mastery isteğini tek seviyeye sınırlar. OldSro `CGObjPC::OnMasteryReq` miktarı doğrudan `RaiseMastery` fonksiyonuna geçiriyor. Mevcut mastery için maliyet istenen artış üzerinden hesaplanırken seviye yalnızca bir artıyor. İstemcinin normal mastery arayüzü tek seviye ister. Sunucu bu sözleşmeyi seviyeyi veya puanı değiştirmeden önce doğrulamalı. [DuckSoup denetimi](<C:/Users/semih/Desktop/ducksoup-main/DuckSoup/Agent/Vsro/ExploitHandler.cs:72>) · [Sunucu işleyicisi](../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp#L5153) · [Puan hesabı](../SilkroadOnline/Server/SR_GameServer/ZoeZoeRnd.cpp#L7841) · [İstemci isteği](../SilkroadOnline/Client/client/Windows/CIFSkillPracticeBox.cpp#L190) · [Mevcut kayıt](GameServer/GameServer_Bugs_GS.md#L24).

## Açık istemci bulgusu

### Orta · Mastery yanıtı eksik yerel kayıtta geçersiz erişim yapıyor

DuckSoup `SERVER_SKILL_MASTERY_LEARN_RESPONSE` başarı yanıtında mastery kimliğini ve yeni seviyeyi okuyor. OldSro `OnMasteryLevelUp` ve `OnMasteryWithdrawn`, yerel kaydın olmadığı durumda assert açabiliyor. Yürütme devam ederse `FindMastery()` tarafından döndürülen `NULL` üzerinden `byLevel` yazılıyor. Yerel liste sunucu yanıtıyla ayrıştığında istemci kapanabilir. İki işleyici de kaydı bir kez aramalı ve kayıt yoksa değer yazmadan güvenli şekilde dönmeli. [DuckSoup yanıt şeması](<C:/Users/semih/Desktop/ducksoup-main/PacketLibrary/VSRO188/Agent/Server/SERVER_SKILL_MASTERY_LEARN_RESPONSE.cs:21>) · [Seviye alma](../SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp#L4314) · [Seviye iadesi](../SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp#L4374) · [Yerel arama](../SilkroadOnline/Client/client/Entity/SPlayerSkillLists.cpp#L113).

## Mevcut düzeltmeler ve açık doğrulamalar

| DuckSoup kontrolü | OldSro kaynak sonucu |
|---|---|
| Berserk | `OnBerserkReq` geçersiz modu reddediyor. [Kaynak](../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp#L5163) · [Düzeltme raporu](../FixReport/SR_GameServer_Berserk_Invisible_Fix.md) |
| Kale tanıtım metni | `BuildQuery` metindeki tek tırnakları SQL metin sabiti için çiftliyor. [Kaynak](../SilkroadOnline/Server/SR_GameServer/SiegeFortressCommon.cpp#L1162) · [Düzeltme raporu](../FixReport/SR_GameServer_SiegeFortress_SQL_Injection_Fix.md) |
| Karakter seçimi | `OnMsg_7001` AgentServer’ın eklediği JID ile kullanıcıyı buluyor, karakteri o kullanıcının listesinde arıyor, silinmiş karakteri ve meşgul oturumu reddediyor. Son alan tüketimi ayrıca doğrulanabilir. [Kaynak](../SilkroadOnline/Server/SR_ShardManager/MainProcessUser.cpp#L143) |
| Lonca duyurusu | `OnGuildReqB0F9` iki metni denetliyor. `RequestNotice` yetki ve uzunluk kontrolü yapıyor. Veritabanı işleminin uçtan uca davranışı bilinmiyor. [İstek](../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp#L5619) · [Lonca işlemi](../SilkroadOnline/Server/SR_GameServer/Guild.cpp#L3837) |
| Avatar özelliği | OldSro istemcisindeki gönderici doğrulandı. Karşılık gelen GameServer tüketicisi kaynakta eşlenemedi. [İstemci göndericisi](../SilkroadOnline/Client/client/Core/InterfaceNetSender.cpp#L1277) |
| Snow Shield | GameServer genel beceri bekleme süresini başlatıyor. Snow Shield beceri ailesinin veri ve çalışma zamanı davranışı ayrıca doğrulanmalı. [Bekleme süresi](../SilkroadOnline/Server/SR_GameServer/skill/SkillGlobal.cpp#L2581) |

İşleyici düzeyinde doğrulama için normal çıkış, karakter seçimine dönüş, lobi listeleme, tek seviyelik mastery artışı ve iadesi kullanılmalı. Beklenmeyen oturum bildirimi ile eksik yerel mastery kaydı için durumun değişmediği kontrol edilmeli. Bu incelemede kod değiştirilmedi, derleme ve canlı test yapılmadı.

# IWA bağlantı kesme açığı — çıkış oturumu denetimi

**Tarih** 12 Aralık 2026  
**Bileşenler** `AgentServer`, `SR_ShardManager`  
**Durum** x86 derlemesi tamamlandı ve 37 çevrimdışı C++ kontrolü geçti. Canlı test bekliyor.

## Kök neden

`0x7005` iki farklı mesajı tanımlar. İstemci bu opcode ile kendi çıkış modunu gönderir. GameServer aynı opcode ile ShardManager’a bir oturumun çıkış veya geçiş sonucunu bildirir. AgentServer’ın genel yönlendirme yolu istemci isteklerini oturumun o anki hedefine gönderiyordu. ShardManager ise iç bildirimi işlerken gönderenin GameServer rolünü ve hedef oturuma sahipliğini denetlemiyordu. GameServer’da aktif oyuncu veya komut dağıtıcı kaydı kalırsa `CLobby::CanEnter` yeniden girişi `0x411` ile reddeder. Bu son etkinin canlıda gözlenip gözlenmediği bilinmiyor. [Önceki kaynak incelemesi](../BugReport/ShardServer/2026-12-12_Logout_Oturum_Denetimi.md) · [GameServer giriş denetimi](../SilkroadOnline/Server/SR_GameServer/Lobby.cpp#L177).

## Uygulanan düzeltme

### AgentServer

- `CAgentMainProcess::OnUnhandledMsg` içindeki `0x7005` denetimi, Agent kendi JID alanını eklemeden önce çalışır. `FindClientLogoutRoute` tam bir baytlık yük ve geçerli çıkış modu arar. `1` oyundan çıkışı, `2` karakter seçimine dönüşü belirtir. Mod okunurken paket imleci ilerletilmez. [İstemci modları](../SilkroadOnline/Client/client/Windows/CIFSystemWnd.h#L37) · [Doğrulama](../JMX_CommonServers/AgentServer/AgentMainProcess.cpp#L32).
- Karakter lobisinde oturumun hedefi ShardManager’dır. Çıkış isteği ancak onaylanmış rota aynı shard’da çalışan bir `SR_GameServer` kaydına bağlıysa ve hedef bağlantı mevcutsa iletilir. Agent rota değişikliğini hedefin başarılı onayıyla kaydeder. Bu aşamadaki yetki kararı sunucu rotasına dayanır. Karaktere ait çıkış işlemini GameServer’ın mevcut oyuncu işleyicisi yürütür. [İlk rota](../JMX_CommonServers/AgentServer/AgentMainProcess.cpp#L615) · [Rota onayı](../JMX_CommonServers/AgentServer/AgentMainProcess.cpp#L827) · [GameServer çıkış işleyicisi](../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp#L2556).
- Kabul edilen isteğe JID, Agent’ın kendi oturum kaydından eklenir. `SendMsg` çağrısından sonra gelen mesajın referansını Agent’ın alım döngüsü bırakır. Reddedilen istek iletilmeden tüketilir. [Gönderim dalı](../JMX_CommonServers/AgentServer/AgentMainProcess.cpp#L403) · [Alım döngüsü](../JMX_CommonServers/AgentServer/AgentMainProcess.cpp#L210).

### ShardManager

- `CMainProcess::OnMsg_7005` göndereni mesajın ağ oturumu üzerinden çözümler. Karşı uç aynı shard’da çalışır durumda bir `SR_GameServer` olmalı. Bildirimdeki hedef kayıt için hem `wGameServerBodyID` hem de `dwGameServerSession` gönderenle eşleşmeli. GameServer’ın doğrudan bildirimleri ve aynı GameServer bağlantısından gelen relay yanıtları aynı denetimden geçer. [İşleyici](../SilkroadOnline/Server/SR_ShardManager/MainProcessUser.cpp#L338) · [GameServer oturum bağı](../SilkroadOnline/Server/SR_ShardManager/ClientManagerWorld1.cpp#L60) · [Relay yanıtı](../JMX_ServerFramework/ServerFramework/ServerProcess.cpp#L381).
- Dünya geçişi bildirimleri yalnızca aktif dünya oturumunda işlenir. ShardManager’ın okuduğu sabit `GameWorldContext` bölümü için asgari uzunluk aranır. Değişken taşıma verisi mevcut GameServer akışına aktarılır. Oturum kapanışı bildirimi aktif dünya, dünyaya giriş veya başlatılmış çıkış durumunda kabul edilir ve sabit bölümden sonra ek veri içeremez. [Oturum ve boyut koşulları](../SilkroadOnline/Server/SR_ShardManager/MainProcessUser.cpp#L365) · [Dünya bağlamı serileştirmesi](../SilkroadOnline/Server/ServerCommon/GameWorldCommon.cpp#L85) · [Oturum kapanışı üreticisi](../SilkroadOnline/Server/SR_GameServer/Lobby.cpp#L503).
- Kaynağı doğrulanamayan, oturumla eşleşmeyen, sabit bölümü kısa veya türü geçersiz bildirim oturuma dokunmadan düşürülür. Bilinmeyen türün bağlantı kapatma yan etkisi kaldırıldı. [Çıkış bildirimi denetimi](../SilkroadOnline/Server/SR_ShardManager/MainProcessUser.cpp#L338).

## Derleme

`build.cmd FAST=1 agent shard` çağrısı `python` komutunu `PATH` üzerinde bulamadı. `toolchain\env.cmd` ile VC++ 2005 SP1 ortamı yüklenip çalışma alanındaki Python 3.13.5 ile aynı Ninja hedefleri derlendi.

```cmd
cmd.exe /d /c "call toolchain\env.cmd && build\fast\python-embed-3.13.5\python.exe -I tools\gen_ninja.py --build FAST=1 agent shard"
```

Derleme çıkış kodu `0`. İki ikili `build/fast/bin` altında üretildi. Sunucuya dağıtım yapılmadı.

## Çözüm kodları

### AgentServer

```cpp
static SERVER_CORD* FindClientLogoutRoute(CMsg* pMsg, const sUser* pUser)
{
    if (pMsg->GetPayloadSize() != sizeof(BYTE) || pMsg->GetUnreadSize() != sizeof(BYTE)
        || pUser->wTargetBodyID == pUser->wHomeBodyID || !g_pSelfBody)
        return NULL;

    const BYTE byMode = *pMsg->PtrAt(pMsg->GetReadPos());
    if (byMode != 1 && byMode != 2) // Exit or return to character selection.
        return NULL;

    const SERVER_BODY* pBody = ServerBodyInfo_Find(pUser->wTargetBodyID);
    if (!pBody || !pBody->pModule || pBody->nState != 5 || pBody->pShard != g_pSelfBody->pShard
        || pBody->pModule != CertModule_FindByName("SR_GameServer"))
        return NULL;
    return ServerBody_Find(pBody->wID);
}

void CAgentMainProcess::OnUnhandledMsg(CMsg* pMsg, DWORD dwRelayID, DWORD dwContext,
                                       CMassiveMsg* pMassive)
{
    DWORD dwSessionID;
    if (pMassive)
    {
        dwSessionID = pMassive->m_dw36;
        pMsg = NULL;
        WORD wOpcode = pMassive->m_wOpcode;
        if (wOpcode >= 0x6314 && (wOpcode <= 0x6316 || wOpcode == 0xA314))
            return;
    }
    else
    {
        dwSessionID = pMsg->m_dwSessionID;
        pMassive = NULL;
    }
    sUser* pUser = g_UserManager.Find(dwSessionID);
    if (!pUser)
    {
        CServerProcessBase::OnUnhandledMsg(pMsg, dwRelayID, dwContext, pMassive);
        return;
    }
    if (!g_UserManager.CheckTraffic(pUser))
    {
        LogPrintf(0x2000001, "[TrafficFilter] Heavy traffic is occured by [%s]. disconnected.",
                  pUser->strID.c_str());
        if (pMsg)
            pMsg->SkipRemaining();
        g_pBSNet->DisconnectSession(pUser->dwSessionID, 1);
        return;
    }
    // The client's packet goes on to the game server with the JID at the end (read back from
    // there); massive messages of users are dropped.
    // BUG(AS-006): ServerBody_SendMsg releases the message the message loop releases again.
    if (pMsg)
    {
        if (pMsg->GetOpcode() == 0x7005)
        {
            SERVER_CORD* pRoute = FindClientLogoutRoute(pMsg, pUser);
            if (!pRoute || !pRoute->dwSessionID)
            {
                pMsg->SkipRemaining();
                return;
            }
            pMsg->WriteBytes(&pUser->dwJID, sizeof(pUser->dwJID));
            // The receive loop releases its reference after dispatch.
            g_pBSNet->SendMsg(pRoute->dwSessionID, pMsg);
            return;
        }
        pMsg->WriteBytes(&pUser->dwJID, 4);
        ServerBody_SendMsg(pUser->wTargetBodyID, pMsg);
    }
}
```

### ShardManager

İşleyicide kullanılan iki başlık ve tam fonksiyon gövdesi aşağıda yer alıyor.

```cpp
#include "ServerFramework/CertArch.h"
#include "SR_ShardManager/ClientManagerWorld1.h"

void CMainProcess::OnMsg_7005(CMsg* pMsg, DWORD, DWORD, CMassiveMsg*)
{
    if (!pMsg || !g_pSelfBody)
        return;

    const DWORD dwSessionID = pMsg->GetSessionID();
    const WORD wBodyID = GetServerBodyIDIfGameServer(dwSessionID);
    const SERVER_BODY* pBody = wBodyID ? ServerBodyInfo_Find(wBodyID) : NULL;
    const WORD wHeaderSize = sizeof(DWORD) + sizeof(BYTE);
    if (!pBody || !pBody->pModule || pBody->pShard != g_pSelfBody->pShard
        || pBody->pModule != CertModule_FindByName("SR_GameServer")
        || pMsg->GetUnreadSize() < wHeaderSize)
    {
        pMsg->SkipRemaining();
        return;
    }

    const DWORD dwJID = pMsg->ReadForwardOnly<DWORD>();
    const BYTE byType = pMsg->ReadForwardOnly<BYTE>();
    CUser* pUser = GetSingleton_CClientManager()->FindUserByJID(dwJID);
    if (!pUser || pUser->m_LoginInfo.wGameServerBodyID != wBodyID
        || pUser->GetSessionID() != dwSessionID)
    {
        pMsg->SkipRemaining();
        return;
    }

    const DWORD dwState = pUser->m_dwState;
    if (byType == 2 || byType == 3)
    {
        // The migration starts with the serialized GameWorldContext.
        const WORD wWorldContextSize = sizeof(DWORD) + sizeof(WORD) + 3 * sizeof(float);
        if (dwState == USER_STATE_IN_GAME && pMsg->GetUnreadSize() >= wWorldContextSize)
        {
            GameWorldMgr()->OnUserLogout(pUser);
            if (EnterGameWorld(pUser, NULL, byType, pMsg) != SHARD_RESULT_OK)
                DisconnectUser(dwJID, 6);
            return;
        }
    }
    else if (byType == 4 && pMsg->GetUnreadSize() == 0
             && (dwState == USER_STATE_IN_GAME || pUser->GetState() == USER_STATE_ENTERING
                 || dwState == USER_STEP_LOGOUT_WORLD1))
    {
        GameWorldMgr()->CancelReservation(pUser);
        DisconnectUser(dwJID, 6);
        return;
    }

    pMsg->SkipRemaining();
}
```

## Çevrimdışı mantık doğrulaması

VC++ 2005 SP1 ile aynı üç C++ fonksiyon gövdesi geçici bir test programına alınarak çalıştırıldı. Ağ, sunucu kaydı, kullanıcı yönetimi ve dünya işlemleri denetimli nesnelerle temsil edildi. Test programı **18 AgentServer ve 19 ShardManager senaryosunu** geçti. Derleyici, testin kendi bir sayaç karşılaştırması için `C4805` uyarısı verdi.

- **AgentServer** geçerli iki modu doğru GameServer rotasına iletti ve JID’yi bağlı hesaptan ekledi. Lobi rotası, geçersiz mod veya uzunluk, farklı shard, yanlış sunucu rolü ve eksik bağlantı senaryolarında mesaj iletilmedi. Yeniden adlandırma mevcut genel yönlendirmede kaldı.
- **ShardManager** geçerli kapanış ve dünya geçişlerini kabul etti. Geçersiz kaynak, oturum sahipliği uyuşmazlığı, kısa sabit alan, bilinmeyen tür ve beklenmeyen durum için oturum temizliği veya bağlantı kapatma çağrısı yapılmadı. Dünya geçişi başarısız döndüğünde mevcut temizlik yolu çağrıldı.
- Geçiş mesajının `GameWorldContext` bölümü boyut denetiminden geçiyor. Değişken taşıma verisinin içeriği bu işleyicide ayrıştırılmıyor. Ağ taşıması, gerçek rezervasyon ve kayıt işlemleri ile oyuna yeniden giriş entegrasyon testinde doğrulanacak.

## Sonraki canlı doğrulama

`989d6cc` üzerinde üç yama fonksiyonu rapordaki kodlarla birebir eşleşti. Ninja `agent` ve `shard` hedeflerini güncel buldu. `BinOut/Server_Bin` kopyalarının SHA-256 özetleri `build/fast/bin` çıktılarıyla eşleşti. Bu kontrolde yeni derleme, aktarım veya canlı test yapılmadı. [vSRO 1.188 hata envanteri](../BugReport/2026-12-12_vSRO188_Internet_Hata_Envanteri.md).

| Senaryo | Beklenen sonuç |
| --- | --- |
| Karakter listesi, yeniden adlandırma ve dünyaya giriş | Mevcut lobi işlemleri ve giriş normal tamamlanır. |
| Oyundan çıkış ve aynı hesapla yeniden giriş | Oturum temizlenir ve yeniden giriş normal tamamlanır. |
| Karakter seçimine dönüş ve tekrar dünyaya giriş | Çıkış onayı ve karakter seçimine dönüş normal tamamlanır. |
| Dünyaya giriş sırasında oturum kapanışı | GameServer’ın meşru bildirimi lobi rezervasyonunu ve oturumu temizler. |
| Meşru GameServer geçişi | Hedef sunucu geçişi tamamlar ve taşıma durumu korunur. |
| İşleyici düzeyinde yetkisiz kaynak, oturum uyuşmazlığı veya geçersiz bildirim | Kullanıcı kaydı, rezervasyon ve bağlantı etkilenmez. |

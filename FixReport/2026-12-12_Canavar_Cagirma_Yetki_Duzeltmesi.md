# Yetkisiz canavar çağırma — sunucu rolü denetimi

**Tarih** 12 Aralık 2026

**Hedefler** `AgentServer`, `SR_ShardManager`, `SR_GameServer`

**Durum** Yama uygulandı. 30 çevrimdışı mantık kontrolü geçti. Canlı doğrulama bekliyor.

## Kök neden

İç çağırma mesajı `0x34BB`, AgentServer’ın genel oyuncu mesajı yönlendirmesine girebiliyordu. ShardManager çağırma yayınını başlatmadan ve GameServer dünya nesnesini oluşturmadan önce gönderen sunucuyu yetkilendirmiyordu. Proje kaynaklarındaki denetim eksikliği forumdaki yetkisiz çağırma iddiasıyla uyuşuyor. [Forum kaydı](https://www.elitepvpers.com/forum/sro-private-server/4729270-exploit-summon-any-monster-any-server-without-gm-account.html) · [Proje incelemesi](../knowledge/monster-spawn-authorization.md).

## Uygulanan denetimler

| Katman | Kabul koşulu | Ret sonucu |
| --- | --- | --- |
| AgentServer | `0x34BB` göndereni kayıtlı bir sunucu bağlantısı olmalı. | Mesaj işleyiciye ulaşmaz. Normal mesaj tüketilir. Birleştirilmiş mesajı alım katmanı temizler. |
| GameServer | Mesaj, bağlantı kurulurken kaydedilen ShardManager ağ oturumundan gelmeli. | Oluşturma işleyicisi çağrılmaz. Mesaj tüketilir. |
| ShardManager | Yükün okunmamış kısmı tam bir bayt olmalı. İstek aynı shard’daki GameServer’dan gelmeli veya bölümün yetkili GlobalManager bağlantısından gelen yerel yayın olmalı. | Çağırma yayını yapılmaz. Kısa veya fazla yük okunmadan tüketilir. |

GlobalManager yolu, yetkili GM komutuyla başlatılan shard’lar arası yayını korur. ShardManager GlobalManager’dan gelen isteği tekrar merkezi yayına dönüştürmez. Zamanlanmış yerel çağırma, mevcut sunucu içi çağrısını kullanır. [GM komutu](../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler_SpecialCommand.cpp#L560) · [GlobalManager yayını](../JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.cpp#L793) · [Zamanlanmış çağrı](../SilkroadOnline/Server/SR_ShardManager/ShardScheduleJob.cpp#L280).

## Çözüm kodları

### AgentServer

`CAgentMainProcess::Dispatch` içinde, mesaj yönlendirmesinden önce eklenen blok. [Kaynak](../JMX_CommonServers/AgentServer/AgentMainProcess.cpp#L313).

```cpp
    // This opcode is reserved for server-to-server spawn messages.
    if (wOpcode == 0x34BB && (!dwSessionID || !ServerCordMap_FindBySession(dwSessionID)))
    {
        if (pMsg)
            pMsg->SkipRemaining();
        // The massive-message receiver owns the assembled message.
        return;
    }
```

### GameServer

`CGame::OnUnhandledMsg` içindeki güncellenen dal. [İşleyici](../SilkroadOnline/Server/SR_GameServer/Game.cpp#L848) · [ShardManager oturumunun kaydı](../SilkroadOnline/Server/SR_GameServer/Game.cpp#L1744).

```cpp
        case 0x34BB:
            if (g_dwShardManagerSession && pMsg->GetSessionID() == g_dwShardManagerSession)
                GameMsg_34BB_SpawnMonster(pMsg);
            else
                pMsg->SkipRemaining();
            break;
```

### ShardManager

Eklenen başlık ve işleyicinin tam gövdesi. [Kaynak](../SilkroadOnline/Server/SR_ShardManager/MainProcessEvent.cpp#L311).

```cpp
#include "ServerFramework/CertArch.h"

void CMainProcess::OnMsg_34BB(CMsg* pMsg, DWORD, DWORD, CMassiveMsg*)
{
    if (!pMsg)
        return;

    const DWORD dwSessionID = pMsg->GetSessionID();
    SERVER_CORD* pCord = dwSessionID ? ServerCordMap_FindBySession(dwSessionID) : NULL;
    const SERVER_BODY* pPeer = pCord && g_pSelfBody ? ServerBody_FindSelf(pCord) : NULL;
    if (!pPeer || !pPeer->pModule || pMsg->GetUnreadSize() != sizeof(BYTE))
    {
        pMsg->SkipRemaining();
        return;
    }

    const BYTE byFlag = pMsg->ReadForwardOnly<BYTE>();
    if (pPeer->pShard == g_pSelfBody->pShard
        && pPeer->pModule == CertModule_FindByName("SR_GameServer") && byFlag <= 1)
    {
        UniqueSpawn_BroadcastL3Uniques_34BB(byFlag);
    }
    else if (byFlag == 0 && g_pSelfBody->pDivision
             && pPeer->wID == g_pSelfBody->pDivision->wGlobalManagerID
             && pPeer->pModule == CertModule_FindByName("GlobalManager"))
    {
        UniqueSpawn_BroadcastL3Uniques_34BB(byFlag);
    }
}
```

## Çevrimdışı mantık testi

AgentServer ve ShardManager’daki fonksiyon gövdeleri ile GameServer’daki `case` dalı kaynak dosyalarından alınarak VC++ 2005 SP1 ile geçici bir test programında derlendi. Ağ oturumu, nesne oluşturma ve yayın çağrıları test nesneleriyle temsil edildi. Program çıkış kodu `0`.

| Bileşen | Sonuç | Doğrulanan kararlar |
| --- | ---: | --- |
| AgentServer | 8/8 | Oyuncu ve kayıtsız oturum reddi, normal ve birleştirilmiş mesaj yolları, sunucu başlatma evresi ve normal oyun mesajı yönlendirmesi. |
| GameServer | 6/6 | Kayıtlı ShardManager oturumu, yanlış ve boş oturum, bağlantı yenilenince eski oturumun reddi. |
| ShardManager | 16/16 | Aynı shard’daki GameServer ve yetkili GlobalManager kabulü. Farklı shard, yanlış rol veya sunucu kimliği, geçersiz uzunluk ve tekrar merkezi yayına yol açacak isteğin reddi. |

## Derleme ve canlı kabul ölçütleri

VC++ 2005 SP1 ortamında kullanılan komut:

```cmd
cmd.exe /d /c "call toolchain\env.cmd && build\fast\python-embed-3.13.5\python.exe -I tools\gen_ninja.py --build FAST=1 agent shard gameserver"
```

Derleme çıkış kodu `0`. Üç hedef bağlandı ve ikililer `build/fast/bin` altında üretildi.

Canlı doğrulamada zamanlanmış çağırma, yetkili GM’nin yerel çağırması ve GlobalManager üzerinden shard’lar arası yayının normal tamamlanması bekleniyor. ShardManager yeniden bağlandığında GameServer’ın yeni bağlantıdan gelen meşru çağrıları kabul etmesi ayrıca kontrol edilmeli. Sunucuya dağıtım ve canlı test yapılmadı.

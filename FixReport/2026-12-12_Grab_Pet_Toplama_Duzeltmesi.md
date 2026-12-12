# Grab Pet toplama kilidi düzeltmesi

İstemci toplama reddinden sonra eşya kilidini süreli beklemeye çeviriyor. GameServer başarısız veya süresi dolan pet yaklaşmasında aynı pet ve eşya GID'siyle sonuç dönüyor. x86 VC++ 2005 SP1 ve Ninja ile iki hedef derlendi. Kaynak gövdeleriyle 20 kontrollü senaryo geçti. [Önceki davranış](../BugReport/Client/2026-12-12_Grab_Pet_Toplama_Hatasi.md)

## İstemci eşya kilidini nasıl kaldırıyor

Aşağıdaki bloklar kaynak dosyalardaki tam fonksiyon tanımlarıdır. `CDropItemManager.h` içindeki bildirim `void HandlePickupResult(DWORD dwCosId, WORD wResult, DWORD dwGID);` şeklindedir. [İstemci bildirimi](../SilkroadOnline/Client/client/Objects/CDropItemManager.h#L70)

`0xB0C5` hatası `WORD` olarak okunur ve `HandlePickupResult` fonksiyonuna tam genişlikte verilir. Böylece `0x189C` ve `0x4414` kısa gecikme olarak tanınır. `0x1801` gibi düşük baytı `1` olan bir kod başarı yolu ile karışmaz. [Paket ayrıştırıcısı](../SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp#L5212) · [Fonksiyon bildirimi](../SilkroadOnline/Client/client/Objects/CDropItemManager.h#L70)

```cpp
void CNetProcessIn::OnCosCommandResult(CMsgStreamBuffer* pMsg)
{
    const BYTE COS_COMMAND_DISMISS = 2;     // the kinds the answer reports on
    const BYTE COS_COMMAND_PICKUP  = 8;
    const int  SYSMSG_COS          = 12;
    const int  SYSMSG_COS_DISMISS  = 4;

    BYTE byResult = 0;
    BYTE byKind = 0;
    WORD wError = 0;
    DWORD dwCosId = 0;
    *pMsg >> byResult >> byKind;
    if ( byResult == 2 )
        *pMsg >> wError;
    *pMsg >> dwCosId;
    if ( byResult == 2 && !wError )
    {
        pMsg->m_nRead = pMsg->m_nWritten;   // the rest is dropped
        return;
    }
    if ( byKind == COS_COMMAND_DISMISS )
    {
        if ( byResult == 2 )
        {
            g_pCGInterface->ShowSystemMessage(SYSMSG_COS_DISMISS, wError, kSystemMessageColor, 0, 1);
            if ( SCOSInfo* pCos = g_pLocalPlayer->GetCosDataMgr()->FindCos(dwCosId) )
                pCos->dwField163CC = 0;
        }
        return;
    }
    if ( byKind == COS_COMMAND_PICKUP )
    {
        DWORD dwItemGid = 0;
        *pMsg >> dwItemGid;
        if ( byResult == 1 )
        {
            g_DropItemManager.HandlePickupResult(dwCosId, 1, dwItemGid);
            return;
        }
        g_DropItemManager.HandlePickupResult(dwCosId, wError, dwItemGid);
    }
    else if ( byResult != 2 )
    {
        return;
    }
    g_pCGInterface->ShowSystemMessage(SYSMSG_COS, wError, kSystemMessageColor, 0, 1);
}
```

Sonuç gelince petin `0x1` bekleme biti düşer. `1`, `2`, `3` ile `0x18B1` sonuçları düşüş kaydını tarama listesinden çıkarır. `0x18B1`, GameServer'ın Grab Pet ile alınamayan ticaret malı sonucudur. Diğer retler eşyanın `0x2` bitini düşürüp `0x4` zamanlayıcısını başlatır. `0x189C` ve `0x4414` için bekleme 3000 ms, diğer retler için 5000 ms seçildi. Bekleme eşya bazındadır ve pet diğer uygun adayları seçebilir. `UpdateItemTimers` süre dolunca `0x4` bitini kaldırır. Eşya yeniden değerlendirilirken sahiplik, tür, mesafe ve sunucu kontrollerinden geçer. [Sonuç ve kilit geçişi](../SilkroadOnline/Client/client/Objects/CDropItemManager.cpp#L186) · [Kilit zamanlayıcısı](../SilkroadOnline/Client/client/Objects/CDropItemManager.cpp#L104) · [Ticaret malı kontrolü](../SilkroadOnline/Server/SR_GameServer/GObjCOS_Pet.cpp#L346)

```cpp
void CDropItemManager::HandlePickupResult(DWORD dwCosId, WORD wResult, DWORD dwGID)
{
    if (!g_pLocalPlayer)
        return;

    CCOSDataMgr* pCosMgr = g_pLocalPlayer->GetCosDataMgr();
    SCOSInfo* pCos = pCosMgr ? pCosMgr->FindCos(dwCosId) : 0;
    if (pCos)
        pCos->dwField163B4 &= ~1;   // clear the "pickup in flight" bit

    if (wResult == 1 && dwGID == 0)
        return;
    if (dwGID == 0)
    {
        // assert dwGIDItem (DropItemManager.cpp:357).
        if (!BSAssertDialog(357, "DropItemManager.cpp", "dwGIDItem"))
            __debugbreak();
        return;
    }

    DropItemMap::iterator it = m_mapDropItems.find(dwGID);
    if (it == m_mapDropItems.end())
        return;

    if (wResult == 1 || wResult == 2 || wResult == 3 || wResult == 0x18B1)
    {
        g_poolDropItemData.FreeRaw(it->second);
        m_mapDropItems.erase(it);
        return;
    }

    // Retry rejected drops after a delay so the nearest one does not block the next candidate.
    stDropItemData* pItem = it->second;
    pItem->dwFlags = (pItem->dwFlags & ~0x2) | 0x4;
    pItem->dwPickupLockMs = (wResult == 0x189C || wResult == 0x4414) ? 3000 : 5000;
}
```

`0xB034` envanter bildirimindeki `0x11` ve `0x1C` başarı yolları `HandlePickupResult(petGid, 1, 0)` ile petin bekleme bitini temizler. Eşya GID'si taşıyan `0xB0C5` başarı yolu ilgili düşüş kaydını da kaldırır. [Envanter bildirimi](../SilkroadOnline/Client/client/Network/NetProcessInInner.cpp#L2529)

## GameServer yaklaşma işlemini nasıl sonlandırıyor

`CheckPickItem` başarılı olduktan sonra `SetTarget` başarısızsa aynı eşya için hemen `0x189C` gönderilir. Hedef alınırsa yaklaşma için **15 saniye** verilir. Bu değer, normal yaklaşmaya süre tanıyıp ilerlemeyen isteği sonlandırmak için seçildi. Süre dolduğunda AI çıkış yolu navigasyonu durdurur ve bekleyen eşya için `0x189C` döndürür. Hedef yaklaşırken kaybolur veya başka bir alıcıya giderse `FindItem` sonucu gönderilir ve akış mesafe hesabına girmeden sonlanır. [AI başlangıç, güncelleme ve çıkış](../SilkroadOnline/Server/SR_GameServer/AIState_PICKITEM.cpp#L230)

```cpp
namespace
{
    const DWORD PICKITEM_APPROACH_TIMEOUT_MS = 15000;
    const DWORD PICKITEM_STORAGE_WAIT_MS = 3000;
    const WORD PICKITEM_CANCELLED = 0x189C;
}

int CAIState_PICKITEM::Enter(DWORD dwParam1, DWORD dwParam2)
{
    CAIState::Enter(dwParam1, dwParam2);
    m_dwItemID = 0;
    CGObjChar* pPet = m_pTactics->m_pOwner;
    if (pPet->IsPet() != 1)
        BSAssertFail();
    WORD wResult = pPet->CheckPickItem(dwParam1);
    if (wResult != 1)
    {
        SendPickResult(dwParam1, wResult);
        return -1;
    }
    if (!pPet->m_AutoNavigator.SetTarget(dwParam1, 2, 10))
    {
        SendPickResult(dwParam1, PICKITEM_CANCELLED);
        return -1;
    }
    m_dwItemID = dwParam1;
    m_dwDuration = PICKITEM_APPROACH_TIMEOUT_MS;
    m_pTactics->UpdateRunMode(0.0f);
    m_pTactics->SetTimer(8, 500, 0, g_dwAITick, 0);
    return 0;
}
```

Pet 10 dünya birimine yaklaşınca `0x7034 / 0x11` depo komutunu sıraya alır. Kuyruk komutu kabul etmezse kaynak komut iade edilir ve AI çıkışı eşleşen ret yanıtını yollar. Komut kabul edilirse 3000 ms'lik mevcut depo sonrası AI süresi kullanılır.

```cpp
int CAIState_PICKITEM::Update()
{
    if (CAIState::Update() < 0)
    {
        OnAIEvent(37, 0, 0);
        return 0;
    }
    if (!m_dwItemID)
        return 0;
    WORD wError = 1;
    CGObj* pItem = FindItem(m_dwItemID, &wError);
    if (!pItem || wError != 1)
    {
        SendPickResult(m_dwItemID, wError);
        m_pTactics->m_pOwner->m_AutoNavigator.Stop(TRUE);
        m_dwItemID = 0;
        OnAIEvent(37, 0, 0);
        return -1;
    }
    AI::CTactics* pTactics = m_pTactics;
    if (!(AI_GetDistance(pTactics->m_pOwner, pItem) <= 10.0f))
    {
        pTactics->m_pOwner->m_AutoNavigator.Update();
        return 0;
    }
    CMsg* pMsg = pTactics->AllocCmdMsg(0x7034);
    DWORD dwGameID = m_pTactics->m_pOwner->m_dwGameID;
    BYTE byCmd = 0x11;
    pMsg->WriteBytes(&byCmd, 1);
    pMsg->WriteBytes(&dwGameID, 4);
    pMsg->WriteBytes(&m_dwItemID, 4);
    if (!pTactics->PushCmd(pMsg))
    {
        pTactics->ReleaseCmdMsg(pMsg);
        OnAIEvent(37, 0, 0);
        return -1;
    }
    m_dwItemID = 0;
    m_dwDuration = g_dwAITick - m_dwStartTime + PICKITEM_STORAGE_WAIT_MS;
    return 0;
}
```

```cpp
int CAIState_PICKITEM::Leave()
{
    if (m_dwItemID || m_pTactics->m_pOwner->IsMoving() == 1)
        m_pTactics->m_pOwner->m_AutoNavigator.Stop(TRUE);
    if (m_dwItemID)
        SendPickResult(m_dwItemID, PICKITEM_CANCELLED);
    m_dwItemID = 0;
    return 0;
}
```

| Paket | Doğrulanan alan sırası |
|---|---|
| `0x70C5` istek | `DWORD petGid`, `BYTE 8`, `DWORD itemGid` |
| `0xB0C5` ret | `BYTE 2`, `BYTE 8`, `WORD error`, `DWORD petGid`, `DWORD itemGid` |
| `0xB0C5` başarı | `BYTE 1`, `BYTE 8`, `DWORD petGid`, `DWORD itemGid` |

[İstemci gönderimi](../SilkroadOnline/Client/client/Objects/CDropItemManager.cpp#L300) · [Sunucu komut ayrıştırma](../SilkroadOnline/Server/SR_GameServer/GObjCOS.cpp#L484) · [Sunucu AI ret paketi](../SilkroadOnline/Server/SR_GameServer/AIState_PICKITEM.cpp#L339) · [Sunucu başarı paketi](../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L814)

## Doğrulama

`build.cmd FAST=1 client` bu oturumdaki `where python` kontrolünde durdu. Depodaki taşınabilir Python 3.13.5 ve aynı VC++/DirectX ortamıyla çalıştırılan eşdeğer komut iki hedefi de başarıyla derledi ve bağladı.

```powershell
& build/fast/python-embed-3.13.5/python.exe -I tools/gen_ninja.py --build FAST=1 client gameserver
```

Çıktılar `build/fast/bin/sro_client.exe` ve `build/fast/bin/SR_GameServer.exe`. İstemcide mevcut `_i64tow` kullanımı için `C4996` uyarısı görüldü. Derleme çıkış kodu `0`.

VC++ 2005 test düzeneği, kaynak dosyalardan doğrudan alınan sonuç işleme, zamanlayıcı ve AI fonksiyon gövdelerini kontrollü bağımlılıklarla çalıştırdı.

| Kontrol | Sonuç |
|---|---|
| 8 ret kodu 3 veya 5 saniye sonra tekrar aday oluyor, sahiplik biti korunuyor | Geçti |
| `1`, `2`, `3`, `0x18B1` kayıt temizliği | Geçti |
| GID'siz envanter başarısı ve kaydı olmayan eşya yanıtı | Geçti |
| Sunucu ön kontrol reddi, `SetTarget` reddi ve yaklaşma süresi dolması | Geçti |
| Yaklaşırken kaybolan nesne, dolu komut kuyruğu ve normal depo kuyruğu | Geçti |

Canlı oyunda engel kalktıktan sonra aynı GID'nin yeniden denenmesi, çanta açıldığında bekleyen eşyanın alınması ve diğer adayların ret sırasında toplanması doğrulanacak. İstemcinin bekleme biti bir sunucu sonucu gerektiriyor. AI aşamasından önce kesilen ya da sunucunun hiçbir sonuç üretmediği başka bir yol görülürse paket iziyle ayrıca belirlenmeli. Çıktılar derleme klasöründe hazır ve `BinOut` dağıtımı yapılmadı.

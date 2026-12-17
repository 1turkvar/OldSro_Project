# Avatar MagOpt — NPC ve eşya kategorisi denetimi

**Tarih** 12 Aralık 2026

**Bileşen** `SR_GameServer`

## Bulgular

Forum konusu avatar sihirli seçenekleri ile dokunulmazlık iddiasını birlikte anıyor. Aynı dönemin açıklamasında bunlar ayrı işlevler olarak listeleniyor. OldSro’da Avatar MagOpt işleyicisindeki doğrulama açığı kaynakta doğrulandı. Meşru arayüz seçenekleri eşya kategorisine göre gösteriyor ve eşyada mevcut seçeneği listeden çıkarıyor. Sunucunun eski işleyicisi aktif NPC bağlamını aramıyor, genel uygulanabilirlik kontrolünden sonra eşya kategorisinin atamasına bakmıyor ve mevcut seçeneğin değerini yeniden yazabiliyordu. Canlı sunucudaki etki bilinmiyor. [Forum konusu](https://www.elitepvpers.com/forum/sro-pserver-guides-releases/3991992-release-invincible-avatar-magopt-exploit.html) · [Dönemin MagOpt incelemesi](https://www.elitepvpers.com/forum/sro-pserver-guides-releases/3976233-exploits-game-magicopt-hack.html) · [İstemci kategori listesi](../SilkroadOnline/Client/client/Gameplay/CSOItem.cpp#L660) · [İstemcinin mevcut seçeneği çıkarma kuralı](../SilkroadOnline/Client/client/Gameplay/CSOItem.cpp#L359).

Dokunulmazlığın Avatar MagOpt işlemiyle oluştuğu kaynakta doğrulanmadı. Mevcut Berserk işleyicisi normal istek modu dışındaki değerleri reddediyor. Bu denetim yalnızca Berserk yoluna ilişkin kanıt sağlar. [Berserk denetimi](../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp#L5196).

## Uygulanan düzeltme

1. `CGObjPC::OnBlessAvatarItemReq` etkin NPC menüsünü, seçili NPC’nin ulaşılabilirliğini ve avatar sihirli seçenek hizmetini doğrular. Mesajda seçenek adının bildirilen uzunluğu ile kalan boyut tam eşleşmeli. Boş ad ve gömülü NUL reddedilir. [İşleyici](../SilkroadOnline/Server/SR_GameServer/Enchant_SocketStoneInserter.cpp#L535) · [NPC hizmetinin açılışı](../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp#L3018).
2. `CBless_AvatarItemWithNPC::BlessItem` mevcut uygulanabilirlik kontrolüne `_RefMagicOptAssign` üyeliğini ekler. Atama, eşyanın ülke ve tür bilgileriyle çözümlenir. Bir MagOpt grubunun herhangi bir seviyesi eşyada varsa NPC işlemi onu yeniden eklemez veya değerini yenilemez. Kapasite dolduğunda yeni seçenek eklenmez. [Seçenek doğrulaması](../SilkroadOnline/Server/SR_GameServer/Bless_AvatarItemWithNPC.cpp#L152) · [Atama verisinin yüklenmesi](../SilkroadOnline/Server/ServerCommon/ReferenceData.cpp#L1727).
3. İstemci `0x34A9` gönderiyor. GameServer kaydı `0x74A9` adını kullanıyor. Oyuncu mesaj tablosu hem kayıt hem dağıtımda düşük 11 biti kullandığı için iki değer aynı işleyiciye karşılık geliyor. Yanıt `0x34AA` olarak korunuyor. [İstemci gönderimi](../SilkroadOnline/Client/client/Core/InterfaceNetSender.cpp#L1277) · [Dağıtım](../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp#L1928) · [Kayıt](../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp#L2485) · [İstemci yanıtı](../SilkroadOnline/Client/client/Network/CNetProcessThird.cpp#L1854).

## Çözüm kodları

```cpp
void CGObjPC::OnBlessAvatarItemReq(CMsg* pMsg)
{
    const BYTE byNpcMenuState = 6; // PC_STATE_MENU in OnNPCTalkReq.
    const BYTE byAvatarBlessInteraction = 32; // CIF_NPCTalk::FUNC_MAGIC_OPTION.
    CGObjChar* pNPC = NULL;
    CGObj* pSelected = NULL;
    if (GetLifeStateByte(6) == byNpcMenuState && !m_RelationMgr.m_vecRelation.empty())
        pSelected = GetFirstTarget(this);
    if (!pSelected || !pSelected->IsNPCNPC() ||
        FindTarget(pSelected->GetGameID(), &pNPC, 0) != 1 || pNPC != pSelected ||
        !pNPC->HasInteraction(byAvatarBlessInteraction))
    {
        pMsg->SkipRemaining();
        SendError(MSG_BLESS_AVATAR, BLESS_AVATAR_ERR_FAILED);
        return;
    }

    if (pMsg->GetUnreadSize() < sizeof(BYTE) + sizeof(WORD))
    {
        pMsg->SkipRemaining();
        SendError(MSG_BLESS_AVATAR, BLESS_AVATAR_ERR_NO_OPTION);
        return;
    }
    const BYTE bySlot = pMsg->ReadForwardOnly<BYTE>();
    const WORD wNameLength = pMsg->ReadForwardOnly<WORD>();
    if (!wNameLength || wNameLength != pMsg->GetUnreadSize())
    {
        pMsg->SkipRemaining();
        SendError(MSG_BLESS_AVATAR, BLESS_AVATAR_ERR_NO_OPTION);
        return;
    }
    std::string strText(wNameLength, '\0');
    pMsg->ReadBytes(&strText[0], wNameLength);
    if (strText.find('\0') != std::string::npos)
    {
        SendError(MSG_BLESS_AVATAR, BLESS_AVATAR_ERR_NO_OPTION);
        return;
    }
    WORD wResult;
    if (!IsInventorySlot(bySlot))
    {
        wResult = 9;
    }
    else
    {
        CGItem* pItem = GetInventoryItem(bySlot);
        if (!pItem)
        {
            wResult = 3;
        }
        else if (!pItem->IsAvatarItem())
        {
            wResult = 8;
        }
        else
        {
            CBless_AvatarItemWithNPC* pBless = new CBless_AvatarItemWithNPC(this);
            if (!pBless)
            {
                SkipMsg(pMsg);
                return;
            }
            wResult = pBless->Init(bySlot, pItem, strText);
            if (wResult == 1)
            {
                DWORD dwFlags = 0;
                wResult = pBless->Execute(&dwFlags);
                if (wResult == 1)
                {
                    BYTE bySuccess = (BYTE)(dwFlags & 1);
                    CMsg* pAns = AllocMsgForPeer(MSG_BLESS_AVATAR);
                    BYTE byOne = 1;
                    pAns->WriteBytes(&byOne, 1);
                    pAns->WriteBytes(&bySuccess, 1);
                    CMsgStream& stream = PCDataStream_Attach(pAns);
                    stream.Write<BYTE>(bySlot);
                    if (bySuccess == 1)
                        pItem->WriteToStream(&stream, 1);
                    stream.Detach(pAns);
                    delete pBless;
                    SendMsgToPeer(pAns);
                    return;
                }
            }
            delete pBless;
        }
    }
    SendError(MSG_BLESS_AVATAR, wResult);
}
```

```cpp
WORD CBless_AvatarItemWithNPC::BlessItem(DWORD* /*pdwFlags*/)
{
    CGItem* pItem = m_pItem;
    if (!pItem)
        return BLESS_AVATAR_ERR_NO_ITEM;
    BYTE byMagParamNum = pItem->GetRecord()->MagParamNum;
    if (byMagParamNum > 12)
    {
        LogPrintf(0x2000001, "Item's MagParamNum(%d) is out of range", byMagParamNum);
        BSAssertFail();
    }
    if (byMagParamNum >= 12 || byMagParamNum >= pItem->GetMagParamCapacity())
        return BLESS_AVATAR_ERR_MAX;
    std::string strName;
    strName.assign(m_strText, 0, std::string::npos);
    if (!strName.size())
        return BLESS_AVATAR_ERR_NO_OPTION;
    RefMagicOptGroupByName* pGroup = GameRef_GetMagicOpt().FindMagicOptByCodeName(strName);
    if (!pGroup)
    {
        LogPrintf(0x2000001,
                  "CBless_AvatarItemWithNPC::_BlessItem() Can't find Magic [%s] option from Ref "
                  "Table!",
                  strName.c_str());
        return BLESS_AVATAR_ERR_NO_OPTION;
    }
    int nDegree = pItem->GetDegree();
    const RefObjCommonRow* pRefObj = pItem->GetRecord()->m_pRefObj;
    if (!pRefObj || pRefObj->Country >= MAGOPT_EACH_LEVEL_TABLE_COUNT
        || !GameRef_GetMagicOpt().IsApplicableByName(strName, pRefObj))
    {
        return BLESS_AVATAR_ERR_NO_OPTION;
    }
    const MagOptEachLevelSlots* pAssigned = RefData_GetMagicOptAssignForItem(pRefObj);
    if (!pAssigned)
        return BLESS_AVATAR_ERR_NO_OPTION;
    const std::vector<RefMagicOptGroupByName*>& vecAllowed =
        pAssigned->avecGroup[pGroup->bNoPlus != FALSE];
    if (std::find(vecAllowed.begin(), vecAllowed.end(), pGroup) == vecAllowed.end())
        return BLESS_AVATAR_ERR_NO_OPTION;
    RefMagicOptLevel* pLevel = MagOptEachLevel_FindByID(pGroup, nDegree);
    if (!pLevel)
        return BLESS_AVATAR_ERR_NO_LEVEL;

    for (BYTE i = 0; i < byMagParamNum; ++i)
    {
        const WORD wExistingID = (WORD)pItem->GetRecord()->MagParam[i];
        if (pGroup->FindLevelEntryById(wExistingID))
            return BLESS_AVATAR_ERR_NO_OPTION;
    }

    const DWORD dwCode = pLevel->pDesc->m_dwCode;
    DWORD dwNew = 1;
    if (dwCode != MAGPARAM_ATHA && dwCode != MAGPARAM_LUCK && dwCode != MAGPARAM_SOLI &&
        dwCode != MAGPARAM_ASTR && dwCode != MAGPARAM_REP)
        dwNew = pLevel->pDesc->Random();
    if (dwNew < 1)
        dwNew = 1;
    else if (dwNew >= BLESS_MAX_PARAM_VALUE)
        dwNew = BLESS_MAX_PARAM_VALUE;

    const BOOL bResult = pItem->AddMagParam(pLevel->ID, dwNew);
    if (bResult == 1)
    {
        WORD wLogValue = MAKEWORD((BYTE)dwNew, 0);
        DWORD adwCode[12];
        FillAvatarParamCodes(adwCode);
        BYTE byIndex = 0;
        while (adwCode[byIndex] != pLevel->pDesc->m_dwCode)
        {
            if (++byIndex >= 12)
            {
                BSAssertFail();
                byIndex = 0;
                break;
            }
        }
        DWORD dwLog = wLogValue | ((DWORD)byIndex << 16);
        GetSingleton_CLogBuilder()->LogItem(m_pPC, NULL, LOG_ITEM_BLESS_AVATAR, (BYTE)m_dwSlot,
                                            0xFF, dwLog, 0, NULL, NULL, 0);
    }
    return (bResult != 1) + 1;
}
```

## Derleme ve çevrimdışı kontrol

`tools/gen_ninja.py --build FAST=1 gameserver` taşınabilir Python ve VC++ 2005 SP1 ile iki değişen dosyayı derledi. İlk `BinOut` aktarımı dosya kilidi nedeniyle `WinError 32` ile durdu. Sonraki Ninja doğrulaması, Avatar MagOpt ve Berserk dokunulmazlık düzeltmelerinin aynı güncel `build/fast/bin/SR_GameServer.exe` çıktısına bağlandığını gösterdi. Dosya kilidi kalktıktan sonra güncel EXE `BinOut/Server_Bin/SR_GameServer.exe` konumuna aktarıldı. [Berserk doğrulama raporu](2026-12-12_Berserk_Dokunulmazlik_Dogrulamasi.md).

Derleme çıktısı ile `BinOut` kopyasının SHA-256 özetleri eşleşti. Ortak özet `C300637E2F543DDF4BEBAADC2B0E57E0582DAA813BD6A7DB7E79768CFB68525D`.

Kaynak işleyicisinin NPC ve mesaj biçimi denetimleri geçici C++ programına alınarak çevrimdışı çalıştırıldı. 11 kontrol geçti. Test programının kendi taklit okuma yordamı `C4996` uyarısı verdi. Referans veritabanı, eşya kaydı ve canlı istemci bu teste bağlanmadı.

## Canlı kabul ölçütleri

**Durum** Canlı test bekliyor.

- Desteklenen NPC menüsünde, boş kapasitesi olan avatara kategoriye atanmış ve henüz bulunmayan seçenek bir kez eklenir. İstemci güncellenir ve seçenek yeniden girişte korunur.
- NPC menüsü kapalıyken, NPC uzaktayken, kategori ataması yokken veya seçenek aynı gruptan zaten mevcutken eşya değişmez. Mevcut eşyaların verileri toplu olarak değiştirilmedi.
- Dağıtılan `_RefMagicOptAssign` verisinin istemci `magicoptionassign.txt` ile uyumlu olduğu normal NPC akışında doğrulanır.

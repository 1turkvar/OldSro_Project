# A03 · GS-2810 · Kale sahibi loncası eksikken GameServer bildirimi

**13 Aralık 2026 · Kaynak düzeltildi · GameServer derlendi · Canlı test bekliyor**

## Hata ve düzeltme

[CGObjPC::SendFortressGuildInfo](../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L2680) oyuncuya `0x385F` tür 0 listesini gönderir. [CSiegeFortressMgr::WriteGuildInfo](../SilkroadOnline/Server/SR_GameServer/SiegeFortressMgr.cpp#L243) başta kale sayısını yazar. Her kale için bir satır, listenin sonunda durum bayrakları ve oyuncuyla ilişkili kale kimliği bulunur.

[FindGuild](../SilkroadOnline/Server/ServerCommon/GuildCommon.cpp#L406) yüklenmemiş bir kimlik için NULL dönebiliyor. [CSiegeFortress::WriteGuildInfo](../SilkroadOnline/Server/SR_GameServer/SiegeFortressCommon.cpp#L236) bu sonucu kontrol etmeden GetName çağırıyordu. Lonca nesnesi mevcut olsa bile alt kayıt boşsa amblem sürümü okunurken ikinci bir geçersiz erişim oluşabiliyordu.

- Geçici sahip kimliği varsa önceliğini korur. Lonca nesnesi veya kaydı eksikse seçilen kimlik gönderilir. Lonca adı, lider adı ve tanıtım boş, amblem ve ittifak alanları sıfır yazılır.
- Geçerli loncanın ittifak kaydı eksikse yalnızca ittifak kimliği ve amblem sürümü sıfırlanır. [İttifak sürümü okuyucusu](../SilkroadOnline/Server/SR_GameServer/AssociationReputationMgr.cpp#L74) kayıt bekler.
- Satırın dünya alanları ve sahiplik ya da başvuru hesabı tamamlanır. Sonraki bildirimde lonca yeniden aranır. [İstemci okuyucusu](../SilkroadOnline/Client/client/Network/CNetProcessSecond.cpp#L1521) boş isimde de tüm alanları sırayla tüketir.

## Doğrulama

VC++ 2005 SP1 x86 ortamında `toolchain\ninja\ninja.exe -f build\fast\build.ninja gameserver` çalıştırıldı. `SiegeFortressCommon.cpp` derlendi ve `build\fast\bin\SR_GameServer.exe` başarıyla bağlandı.

Geçici C++ test programı iki gerçek WriteGuildInfo gövdesini, [CByteStream](../SilkroadOnline/Server/ServerCommon/ByteStream.h#L10) yazma ve okuma yöntemlerini, istemcinin satır okuma ifadelerini kullandı. Lonca yöneticisi, dünya, kayıtlar ve istemcinin akış bağdaştırıcısı test nesneleriyle temsil edildi. Her mesajda iki kale vardı.

| Senaryo grubu | Durum sayısı | Beklenen ve gözlenen |
| --- | ---: | --- |
| Sahipsiz, lonca nesnesi eksik, lonca kaydı eksik, kaydı tekrar mevcut | 4 | Kimlik ve boş alanlar doğru okundu. Kayıt geri geldiğinde ad ve amblem yeniden gönderildi. |
| Geçici sahip eksik veya geçerli | 2 | Kimlik geçici sahibin kaldı. Kalıcı sahibin adı yanlışlıkla gönderilmedi. |
| Lider, ittifak nesnesi veya ittifak kaydı eksik | 3 | İlgili alanlar boş ya da sıfır geldi, diğer lonca bilgileri korundu. |
| Başvuran lonca, ikinci kalenin sahibi, ilgisiz lonca | 3 | Sondaki kale kimliği sırasıyla 1, 2 ve 0 okundu. |

Her durum iki isteğe bağlı dünya alanının dört birleşimiyle çalıştırıldı. **48/48 senaryo ve 96 kale satırı geçti.** Her mesajda tür, sayı, alanlar, durum bayrakları ve son kale kimliği kontrol edildi. Okuma konumu yazma konumuyla eşleşti.

Canlı oyunda eksik lonca kaydıyla giriş, kale listesi ve kayıt yüklendikten sonraki bildirim doğrulanmalı.

## GameServer ve BinOut doğrulaması

13 Aralık 2026 saat 08:36:42 TRT tarihli GameServer derlemesinde A03 (GS-2810) doğrulandı. Rapordaki işlev güncel kaynakla eşleşti. Kaynak dosyanın MD5 özeti hem `SiegeFortressCommon.obj` hem de EXE’nin CodeView GUID değeriyle eşleşen PDB içinde bulundu. PDB, `CSiegeFortress::WriteGuildInfo` simgesini içeriyor. Ninja bağlantı girdilerinde bu nesne dosyası yer alıyor ve güncellik kontrolünde bekleyen iş çıkmadı.

Hedef dosya kilitsizdi. Güncel EXE aktarıldı ve aktarım sonrası iki dosyanın SHA-256 özetleri eşleşti.

| Dosya | SHA-256 |
| --- | --- |
| `build\fast\bin\SR_GameServer.exe` | `4EA89CED198880D7940D063F7ECD2456E7A5142F82B7A78E4FFE6D66684F51F6` |
| `BinOut\Server_Bin\SR_GameServer.exe` | `4EA89CED198880D7940D063F7ECD2456E7A5142F82B7A78E4FFE6D66684F51F6` |

**Canlı oyun testi bekliyor.**

## Uygulanan çözüm kodu

```cpp
void CSiegeFortress::WriteGuildInfo(CMsgStream* pStream, DWORD dwGuildID, DWORD* pdwOut)
{
    std::string strGuildName;
    DWORD dwOwnerID;
    if (AssertedRecord(m_pRecord)->TempGuildID)
        dwOwnerID = (DWORD)AssertedRecord(m_pRecord)->TempGuildID;
    else
        dwOwnerID = (DWORD)AssertedRecord(m_pRecord)->GuildID;
    // Keep the fortress owner ID even when its guild details are not loaded yet.
    CGuild* pGuild = dwOwnerID ? GetSingleton_CGuildManager()->FindGuild(dwOwnerID) : NULL;
    const bool bHasGuildRecord = pGuild && pGuild->m_pRecord;
    if (bHasGuildRecord)
        pGuild->GetName(strGuildName);                                  // sub_5D0E60
    pStream->Write<DWORD>((DWORD)AssertedRecord(m_pRecord)->FortressID);
    pStream->WriteString(strGuildName.c_str());
    pStream->Write<DWORD>(dwOwnerID);
    if (bHasGuildRecord)
    {
        std::string strMaster;
        if (pGuild->m_pMasterRecord)
            strMaster.assign(pGuild->m_pMasterRecord->CharName, 0, std::string::npos);
        const char* pszIntroduction = m_pRecord ? m_pRecord->Introduction.c_str() : NULL;
        pStream->WriteString(strMaster.c_str());
        pStream->WriteString(pszIntroduction);
        pStream->Write<DWORD>((DWORD)pGuild->m_pRecord->CurCrestRev);
        CAlliance* pAlliance = GetSingleton_CGuildManager()->FindAlliance(
            pGuild->GetAllianceIDChecked());
        if (pAlliance && pAlliance->m_pRecord)
        {
            DWORD dwCrestRev = (DWORD)pAlliance->GetCurCrestRevChecked();
            pStream->Write<DWORD>(pGuild->GetAllianceIDChecked());
            pStream->Write<DWORD>(dwCrestRev);
        }
        else
        {
            pStream->Write<DWORD>(0);
            pStream->Write<DWORD>(0);
        }
    }
    else
    {
        pStream->WriteString(NULL);
        pStream->WriteString(NULL);
        pStream->Write<DWORD>(0);
        pStream->Write<DWORD>(0);
        pStream->Write<DWORD>(0);
    }

    WORD wWorldID = m_w10;
    if (wWorldID == 0xFFFF)
        BSAssertFail();
    DWORD dwWorldLayer = MAKELONG(wWorldID, 1);
    if (GetSingleton_CGameWorldMgr()->GetSiegeWorldSlot41(dwWorldLayer))
    {
        pStream->Write<BYTE>(0);
    }
    else
    {
        DWORD dwValue = GetSingleton_CGameWorldMgr()->GetSiegeWorldSlot42(dwWorldLayer);
        pStream->Write<BYTE>(1);
        pStream->Write<DWORD>(dwValue);
    }
    if (GetSingleton_CGameWorldMgr()->Sub5F89E0(dwWorldLayer))
    {
        pStream->Write<BYTE>(0);
    }
    else
    {
        DWORD dwValue = GetSingleton_CGameWorldMgr()->GetSiegeWorldSlot45(dwWorldLayer);
        pStream->Write<BYTE>(1);
        pStream->Write<DWORD>(dwValue);
    }

    if (!dwGuildID)
        return;
    if ((DWORD)AssertedRecord(m_pRecord)->GuildID == dwGuildID ||
        (DWORD)AssertedRecord(m_pRecord)->TempGuildID == dwGuildID)
    {
        *pdwOut = (DWORD)AssertedRecord(m_pRecord)->FortressID;
    }
    else if (FindRequest(dwGuildID))
    {
        *pdwOut = GetFortressID();
    }
}
```

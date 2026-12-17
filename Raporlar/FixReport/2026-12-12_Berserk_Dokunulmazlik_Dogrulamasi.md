# Berserk üzerinden dokunulmazlık — kaynak doğrulaması

**Tarih** 12 Aralık 2026

**Bileşen** `SR_GameServer`

## Bulgular

2016 tarihli forum tartışması dokunulmazlık ve görünmezliği Berserk isteğine bağlıyor. OldSro’daki önceki düzeltme `2026ed3` ile bu yolu kapattı. `CGObjPC::OnBerserkReq` normal istemcinin gönderdiği tek Berserk modunu kabul ediyor ve başarı yolunda yalnızca sabit Berserk modunu uyguluyor. Ayrı GM işleyicisi oyuncuya ait sunucu yetki kaydından komut iznini denetliyor. Canlı GM yetki verisi ve dağıtılan ikilinin davranışı bu incelemede bilinmiyor. [Forum tartışması](https://www.elitepvpers.com/forum/sro-private-server/4137834-exploit-normal-player-used-gm-invisible-invincible.html) · [Önceki düzeltme](SR_GameServer_Berserk_Invisible_Fix.md) · [Normal istemci çağrısı](../SilkroadOnline/Client/client/Windows/CGInterface.cpp#L998) · [GM komut denetimi](../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler_SpecialCommand.cpp#L560) · [Sunucu yetki tablosu](../SilkroadOnline/Server/SR_GameServer/CmdSrcNet.cpp#L254).

## Eklenen denetim

Oyuncu komutu işleyicisinde kalan veri tam bir bayt olmalı. Veri eksik veya fazlaysa kalan veri tüketilip mevcut Berserk hata yanıtı gönderiliyor. Okuma, Hwan sayacı, buff işlemleri ve vücut modu değişimi ret yolunda çalışmıyor. Normal istek, önceki beceri, durum ve doluluk denetimlerinden geçmeye devam ediyor. [Güncel işleyici](../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp#L5196) · [Komut akışında sunucu alanının ayrılması](../SilkroadOnline/Server/SR_GameServer/CmdDispatcher.cpp#L10).

## Çözüm kodu

```cpp
void CGObjPC::OnBerserkReq(CMsg* pMsg)
{
    if (pMsg->GetUnreadSize() != sizeof(BYTE))
    {
        pMsg->SkipRemaining();
        SendError(MSG_BERSERK_ACK, 3);
        return;
    }
    const BYTE byKind = pMsg->ReadForwardOnly<BYTE>();
    if (GetBodyMode() == BODY_MODE_BERSERK)
    {
        SendError(MSG_BERSERK_ACK, 4);
        return;
    }
    if (byKind != 1)
    {
        SendError(MSG_BERSERK_ACK, 3);
        return;
    }
    if (byKind == 1)
    {
        DWORD dwType = SkillBlock_GetRunningSkillType(&m_SkillBlock);
        if (dwType == 1 || dwType == 2 || dwType == 3 || dwType == 4)
        {
            SendError(MSG_BERSERK_ACK, 5);
            return;
        }
        if (GetBodyMode() == BODY_MODE_6 || GetBodyMode() == BODY_MODE_7)
        {
            SendError(MSG_BERSERK_ACK, 5);
            return;
        }
        if (GetBodyMode() == BODY_MODE_1)
        {
            SendError(MSG_BERSERK_ACK, 3);
            return;
        }
    }
    if (((CInstancePC*)m_pRecord)->RemainHwanCount < BERSERK_GAUGE_FULL)
    {
        SendError(MSG_BERSERK_ACK, 1);
        return;
    }
    if (GetBodyMode() == BODY_MODE_3 || GetBodyMode() == BODY_MODE_4)
    {
        SendError(MSG_BERSERK_ACK, 3);
        return;
    }
    m_SkillBlock.EndBuffsByFlags(4, NULL);
    AddHwanCount(-5, 0);
    float fTime = m_Param.GetValue(PARAM_BERSERK_TIME);
    float fBonus = m_Param.GetValue(PARAM_BERSERK_TIME_BONUS);
    if (fBonus >= 0.0f && (fBonus >= 100.0 || fBonus != 0.0f))
        fTime = m_Param.GetValue(PARAM_BERSERK_TIME_BONUS) + fTime;
    SetBodyMode(1, 0, fTime, 0);
}
```

## Derleme ve mantık testi

`toolchain\env.cmd` ile VC++ 2005 SP1 ortamında `toolchain\ninja\ninja.exe -f build\fast\build.ninja gameserver` çalıştırıldı. `GObjPC_MsgHandler.cpp` derlendi ve `build/fast/bin/SR_GameServer.exe` bağlandı. Çıkış kodu `0`.

Ninja bağlantı girdileri, Berserk dokunulmazlık ve Avatar MagOpt düzeltmelerinin aynı GameServer çıktısında olduğunu doğruladı. Güncel EXE `BinOut/Server_Bin/SR_GameServer.exe` konumuna aktarıldı. Derleme çıktısı ile `BinOut` kopyasının SHA-256 özetleri eşleşti. Ortak özet `C300637E2F543DDF4BEBAADC2B0E57E0582DAA813BD6A7DB7E79768CFB68525D`. [Avatar MagOpt düzeltme raporu](2026-12-12_Avatar_MagOpt_Duzeltmesi.md).

VC++ 2005 SP1 ile kaynak dosyadaki tam işleyici geçici bir C++ test programında çalıştırıldı. Program **267 kontrolü** geçti. Tek baytlık alanın bütün olası değerleri ve uzunluk, Hwan sayacı, mevcut durum, çalışan beceri ve süre bonusu dalları denetlendi. Retlerde Hwan sayacı, buff ve vücut modu değişmedi. Kabul edilen normal istek yalnızca Berserk modunu uyguladı ve süre bonusunu korudu. Test, mesaj ve karakter bağımlılıklarını taklit eden nesnelerle çalıştı.

## Canlı kabul ölçütleri

**Durum** Canlı test bekliyor.

Normal oyuncuda Hwan doluyken Berserk başlar ve süresi dolunca biter. Yetkili GM hesabı dokunulmazlığı açıp kapatabilir. Yetkisiz hesabın aynı GM komutu oyun durumunu değiştirmez.

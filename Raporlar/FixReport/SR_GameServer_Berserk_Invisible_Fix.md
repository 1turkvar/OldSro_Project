# SR_GameServer — Berserk (`0x70A7`) Paketi Üzerinden Invisible (Görünmezlik) Exploit Düzeltmesi

**Tarih:** 2026-12-11  
**Modül:** `SR_GameServer`  
**İlgili Dosya:** `SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp`  
**Orijinal Referans Adresi:** `0x00515B71` (`CGObjPC::OnBerserkReq` — `0x515B30 + 0x41`)

---

## 1. Sorun Özeti

Modifiye edilmiş bir istemci `0x70A7` (Berserk isteği) paketinde `byKind` alanını `0` ve `1` dışında bir değerle (ör. `3` veya `4` — Stealth/Invisible body mode değerleri) gönderdiğinde, karakterin Hwan barı doluysa (`RemainHwanCount >= 5`) karakter sunucu tarafında süresiz olarak özel/görünmez body mode'a geçebiliyordu (Invisible bug).

---

## 2. Kök Neden Analizi

1. `CGObjPC::OnBerserkReq(CMsg* pMsg)` (`0x515B30`) fonksiyonu başlangıçta yalnızca `byKind == 0` durumunu reddediyordu (`SendError(MSG_BERSERK_ACK, 3)`).
2. `byKind` değeri `0` ve `1` dışında olduğunda `if (byKind == 1)` içindeki durum kontrolleri atlanıyor, `RemainHwanCount` kontrolü geçildikten sonra şu dala düşülüyordu:
   ```cpp
   if (byKind != 1)
   {
       BSAssertFail();
       SetBodyMode(byKind, 0xFF, 0.0f, 0);
       return;
   }
   ```
3. Bu yol `SetBodyMode(byKind, 0xFF, 0.0f, 0)` çağırarak karakteri süresiz şekilde istenen body mode'a alıyordu.
4. Orijinal ikili dosyada `0x00515B71` adresini `0xB3 0x01` (`mov bl, 1`) yapmak `byKind` değerini zorla `1`e sabitleyerek bu yolu kapatıyordu; ancak geçersiz `byKind = 0` veya `3` paketlerini reddetmek yerine Berserk açmaya devam etmesine neden oluyordu.

---

## 3. Uygulanan Çözüm

`SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp` içindeki `CGObjPC::OnBerserkReq` fonksiyonunda:

1. `if (byKind == 0)` kontrolü `if (byKind != 1)` olarak değiştirildi; `1` dışındaki tüm `byKind` değerleri doğrudan `SendError(MSG_BERSERK_ACK, 3); return;` ile reddedildi.
2. Artık ulaşılamaz olan `if (byKind != 1) { BSAssertFail(); SetBodyMode(byKind, 0xFF, 0.0f, 0); return; }` bloğu kaldırıldı.

### `CGObjPC::OnBerserkReq`

[Kaynak dosya](../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp#L5163)

```cpp
void CGObjPC::OnBerserkReq(CMsg* pMsg)
{
    BYTE byKind;
    *pMsg >> byKind;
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

---

## 4. Doğrulama

- **Derleme:** `.\build.cmd FAST=1 gameserver` komutu ile `GObjPC_MsgHandler.cpp` ve `SR_GameServer.exe` (2/2 adım) hatasız derlendi ve linklendi.
- **Canlı Test Kontrol Listesi:**
  - Normal `0x70A7` (`byKind = 1`) ile Hwan barı doluyken Berserk'in normal şekilde açıldığının doğrulanması.
  - `byKind != 1` (ör. `0`, `2`, `3`, `4`) gönderen manipüle edilmiş `0x70A7` paketlerinin `MSG_BERSERK_ACK` hata kodu `3` ile reddedildiğinin ve karakterin görünmez moda geçmediğinin doğrulanması.

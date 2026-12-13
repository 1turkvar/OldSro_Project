# Pet ve oyuncu seviye sınırı düzeltmesi

GameServer EXP ödülünü seviye seviye işler. Oyuncu 110'da durur. Saldırı peti sahibinin güncel seviyesi ile 110'un düşük olanında durur. Sınırda EXP sonraki seviyenin bir puan altında tutulur. İstemciye uygulanan EXP farkı gönderilir. Böylece istemci aynı ödülü kendi tablosunda ilerletirken kesilen EXP'yi yeniden eklemez. Paket düzeni korunur.

## Uygulanan çözüm

- Oyuncu döngüsünde `GS-691` kapsamındaki ulaşılamayan satır ofseti karşılaştırması kaldırıldı. Her adım gerçek seviye ve sonraki EXP satırı üzerinden değerlendirilir. Sınır kesintisi karakter EXP'sine uygulanır ve skill EXP işlenmeye devam eder.
- Pet EXP döngüsü her adımda sahip ve 110 sınırını denetler. İlerleme için sıradaki seviyenin geçerli pet referansı ve pozitif EXP eşiği gerekir. Pet referansı değiştirilemezse eski seviye korunur ve EXP bu seviyenin eşiğine kırpılır.
- Tarihsel olarak sınırın üzerinde kaydedilmiş karakterler ve petler için toplu seviye düşürme, stat geri alma veya veritabanı değişikliği uygulanmadı. Bu kayıtlar sınır üstündeyken pozitif karakter veya pet EXP'si ile büyümez. Sahibinin sonradan seviye kaybetmesi peti kendiliğinden düşürmez.
- Oyuncunun stat formülü aynı. Önceki `MaxLevel` üzerindeki her yeni seviye 5 puan üretir. 1 STR ve 1 INT otomatik yatırılır, kalan 3 puan serbest kalır. Mevcut maksimuma dönerken puan tekrar verilmez.

## Kaynak kod

Pet sınıfındaki güncel bildirim `bool LevelUp(const RefObjChar* pNewRef, const BYTE* pLevelData);` şeklindedir. Aşağıdaki beş fonksiyonun tam gövdeleri derlenen kaynaktan alınmıştır. [Pet bildirimi](../SilkroadOnline/Server/SR_GameServer/GObjCOS_Pet.h#L118)

### Oyuncu EXP

[Kaynak](../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L5369)

```cpp
BOOL CGObjPC::OffsetExpPoint(int nArg1, DWORD dwValue, int nArg3, int nArg4, int nArg5,
                             int nArg6)
{
    __int64 nExp = (__int64)(((unsigned __int64)(DWORD)nArg3 << 32) | dwValue);
    __int64 nSkillExp = (__int64)(((unsigned __int64)(DWORD)nArg5 << 32) | (DWORD)nArg4);
    const DWORD* pdwBonus = (const DWORD*)nArg6;

    float fRate = m_fDropRate;
    if (nExp > 0)
        nExp = (__int64)((double)nExp * fRate);
    if (nSkillExp > 0)
        nSkillExp = (__int64)((double)nSkillExp * fRate);

    if (nExp > 0 && PCRecord(this)->CurLevel > LEVEL_CAP_EXP)
        nExp = 0;
    if (!nExp && !nSkillExp)
        return 0;

    int nOldLevel = GetLevel();
    int nNewLevel = nOldLevel;
    int nOldRatio = ExpRatio(this, (const BYTE*)m_dw1CB0);
    int nNewRatio = nOldRatio;
    if (GetLevel() < LEVEL_NO_EXP)
    {
        __int64 nRemain = PCRecord(this)->ExpOffset;
        const BYTE* pRow = (const BYTE*)m_dw1CB0;
        if (nExp < 0)
            nRemain += nExp;
        if (nRemain < 0)
        {
            nNewLevel = nOldLevel - 1;
            if (nNewLevel <= 0)
            {
                nNewLevel = 1;
                nRemain = 0;
            }
            else
            {
                if (!g_pGameReferenceData)
                    BSAssertFail();
                pRow = GameReferenceData_GetLevelData(g_pGameReferenceData, nNewLevel);
                if (pRow)
                    nRemain += LevelRow_GetExp(pRow);
            }
        }
        else if (nExp > 0)
        {
            __int64 nUnapplied = nExp;
            while (pRow && nUnapplied > 0)
            {
                const __int64 nLevelExp = LevelRow_GetExp(pRow);
                if (nLevelExp <= 0)
                    break;
                const __int64 nToNext = nLevelExp - nRemain;
                if (nUnapplied < nToNext)
                {
                    nRemain += nUnapplied;
                    nUnapplied = 0;
                    break;
                }
                const BYTE* pNextRow = nNewLevel < LEVEL_CAP_EXP
                    ? GameReferenceData_GetLevelData(g_pGameReferenceData, nNewLevel + 1) : NULL;
                if (!pNextRow || LevelRow_GetExp(pNextRow) <= 0)
                {
                    // Leave one EXP before the next level and report only the applied gain.
                    if (nToNext > 0)
                    {
                        nRemain += nToNext - 1;
                        nUnapplied -= nToNext - 1;
                    }
                    break;
                }
                if (nToNext > 0)
                    nUnapplied -= nToNext;
                nRemain = 0;
                ++nNewLevel;
                pRow = pNextRow;
            }
            nExp -= nUnapplied;
            if (!nExp && !nSkillExp && nNewLevel == nOldLevel)
                return 0;
        }
        if (nRemain < 0)
        {
            LogPrintf(0x1000000,
                      "%s: RemainExpOffset is minus after Level down: RemainExpOffset: %I64d "
                      "[OldLvl: %d NewLvl: %d]",
                      GetCharName(), nRemain, nOldLevel, nNewLevel);
            nRemain = 0;
        }
        // sub_4F9600: the column setter of ExpOffset.
        PCRecord(this)->SetColumn(&InstancePCData::ExpOffset, nRemain);
        if (nOldLevel != nNewLevel)
            SetLevel((BYTE)nOldLevel, (BYTE)nNewLevel);
        if (pRow)
            nNewRatio = ExpRatio(this, pRow);
    }

    int nSkillPoints = 0;
    if (nSkillExp)
    {
        if (nSkillExp <= 0)
            BSAssertFail();
        __int64 nSum = (__int64)PCRecord(this)->SExpOffset + nSkillExp;
        if (nSum >= SKILL_EXP_PER_POINT)
        {
            nSkillPoints = (int)(nSum / SKILL_EXP_PER_POINT);
            nSum -= SKILL_EXP_PER_POINT * nSkillPoints;
            if (nSum < 0)
                BSAssertFail();
            OffsetSkillPoint((DWORD)nSkillPoints, 0);
            if (nSkillPoints > 0 && m_pGuildMember)
            {
                m_dw2184 += nSkillPoints;
                if ((int)m_dw2184 >= GUILD_SP_GATHER)
                {
                    GetSingleton_CGuildManager();
                    CGuild::GatherSkillPoints(this, (int)m_dw2184);
                    m_dw2184 = 0;
                }
            }
        }
        PCRecord(this)->SetColumn(&InstancePCData::SExpOffset, (int)nSum);
    }
    if (nExp < 0)
        m_dwLostExp = (DWORD)nExp;

    int nOldShown;
    int nNewShown;
    if (nOldLevel >= LEVEL_FINE_RATIO)
    {
        nOldShown = nOldRatio / 100;
        nNewShown = nNewRatio / 100;
    }
    else
    {
        nOldShown = nOldRatio / 1000;
        nNewShown = nNewRatio / 1000;
    }
    if (nOldShown != nNewShown || nOldLevel != nNewLevel)
    {
        BackupData(0x80, 0);
        if (!g_pLogBuilder)
            BSAssertFail();
        g_pLogBuilder->LogChar(NULL, this, 0x17, nOldRatio, nNewRatio);
    }
    if (nNewLevel == LEVEL_SAVE_EACH_SP && nOldShown == nNewShown && nSkillPoints > 0)
        BackupData(0x80, 0);

    BOOL bHigh = pdwBonus && Sub4E4360() > 0;
    BOOL bLow = pdwBonus && Sub4E43E0() == 1 && !Sub4E43A0();
    BYTE byFlags = (BYTE)((bHigh ? 0x10 : 0) | (bLow ? 1 : 0));
    CMsg* pMsg = AllocMsgForPeer(MSG_EXP);
    *pMsg << nArg1;
    *pMsg << nExp;
    *pMsg << nSkillExp;
    *pMsg << byFlags;
    if ((byFlags & 0x0F) == 1)
        *pMsg << pdwBonus[1];
    if ((byFlags & 0xF0) == 0x10)
    {
        *pMsg << pdwBonus[0];
        *pMsg << pdwBonus[2];
    }
    CParty* pParty = m_pParty;
    if (pParty && (pParty->m_byType & 1))
        SetStateByte0D(1);
    if (nNewLevel > nOldLevel)
        *pMsg << PCRecord(this)->RemainStatPoint;
    return SendMsgToPeer(pMsg);
}
```

### Pet EXP

[Kaynak](../SilkroadOnline/Server/SR_GameServer/GObjCOS_Pet.cpp#L912)

```cpp
BOOL CGObjCOS_GoldPet::OffsetExpPoint(int nArg1, DWORD dwValue, int nArg3, int nArg4, int nArg5,
                                      int nArg6)
{
    DWORD dwSource = (DWORD)nArg1;
    __int64 nExp = (__int64)(((unsigned __int64)(DWORD)nArg3 << 32) | dwValue);
    __int64 nSkillExp = (__int64)(((unsigned __int64)(DWORD)nArg5 << 32) | (DWORD)nArg4);

    CGObjChar* pOwner = m_pOwner;
    if (pOwner)
    {
        float fRate = static_cast<CGObjPC*>(pOwner)->m_fDropRate;
        if (fRate == 0.0f)
            return FALSE;
        if (nExp > 0)
            nExp = (__int64)((double)nExp * fRate);
        if (nSkillExp > 0)
            nSkillExp = (int)(fRate * (double)nSkillExp);
    }

    if (!pOwner || !m_pLevelData || (!nExp && !nSkillExp))
        return FALSE;

    const __int64 nOldThreshold = LevelData_GetExp(m_pLevelData);
    if (nOldThreshold <= 0)
        return FALSE;

    CInstanceCOS* pRecord = (CInstanceCOS*)m_pRecord;
    const __int64 nOldOffset = pRecord->ExpOffset;
    const BYTE byOldLevel = GetLevel();
    const int nOwnerLevel = pOwner->GetLevel();
    const int nLevelCap = nOwnerLevel < 110 ? nOwnerLevel : 110;
    int nLevel = byOldLevel;
    const BYTE* pLevelData = m_pLevelData;
    __int64 nNew = nOldOffset;
    const RefObjChar* pRef = static_cast<const RefObjChar*>(pRecord->m_pRefObj);
    if (nExp < 0)
    {
        nNew = nExp < -nOldOffset ? 0 : nOldOffset + nExp;
        nExp = nNew - nOldOffset;
    }
    else if (nExp > 0 && byOldLevel <= nLevelCap)
    {
        CGameReferenceData* pRefData = GetSingleton_CGameReferenceData();
        __int64 nUnapplied = nExp;
        while (nUnapplied > 0)
        {
            const __int64 nToNext = LevelData_GetExp(pLevelData) - nNew;
            if (nUnapplied < nToNext)
            {
                nNew += nUnapplied;
                nUnapplied = 0;
                break;
            }
            const RefObjChar* pNextRef = NULL;
            if (nLevel < nLevelCap && pRef && !pRef->DescStrID128.empty())
                pNextRef = reinterpret_cast<const RefObjChar*>(
                    GameReferenceData_FindObjByCodeName(pRefData, pRef->DescStrID128));
            const BYTE* pNextData = pNextRef && pNextRef->Lvl == nLevel + 1
                ? GameReferenceData_GetLevelData(pRefData, nLevel + 1) : NULL;
            if (!pNextData || LevelData_GetExp(pNextData) <= 0)
            {
                if (nToNext > 0)
                {
                    nNew += nToNext - 1;
                    nUnapplied -= nToNext - 1;
                }
                break;
            }
            if (nToNext > 0)
                nUnapplied -= nToNext;
            nNew = 0;
            ++nLevel;
            pRef = pNextRef;
            pLevelData = pNextData;
        }
        nExp -= nUnapplied;
    }
    else
    {
        nExp = 0;
    }

    if (nLevel != byOldLevel)
    {
        // MutateCOS saves the record, so stage the final offset before calling it.
        pRecord->SetColumn(&InstanceCOSData::ExpOffset, nNew);
        if (!LevelUp(pRef, pLevelData))
        {
            const __int64 nRoom = nOldThreshold - 1 - nOldOffset;
            nExp = nRoom > 0 ? nRoom : 0;
            nNew = nOldOffset + nExp;
            nLevel = byOldLevel;
        }
    }

    if (!nExp && byOldLevel == nLevel && pRecord->ExpOffset == nOldOffset)
        return FALSE;
    pRecord->SetColumn(&InstanceCOSData::ExpOffset, nNew);
    const int nOldPercent = (int)(nOldOffset * 100 / nOldThreshold);
    const int nNewPercent = (int)(nNew * 100 / LevelData_GetExp(m_pLevelData));
    if (nOldPercent != nNewPercent || byOldLevel != nLevel || (nExp > 0 && nLevel == nLevelCap))
    {
        m_pOwner->BackupData(8, m_dwGameID);
        BYTE byLevel = GetLevel();
        __int64 nID64 = GetID64();
        char szDesc[0x400];
        StringCchPrintfA(szDesc, 0x400, "%I64d,%d", nID64, byLevel);
        GetSingleton_CLogBuilder()->LogChar(szDesc, (CGObjPC*)m_pOwner, 0xD6, nOldPercent,
                                            nNewPercent);
    }
    if (m_pOwner && nExp)
        SendExpChange(this, nExp, dwSource);
    return FALSE;
}
```

### Pet referansı ve seviye geçişi

[Kaynak](../SilkroadOnline/Server/SR_GameServer/GObjCOS_Pet.cpp#L893)

```cpp
bool CGObjCOS_GoldPet::LevelUp(const RefObjChar* pNewRef, const BYTE* pLevelData)
{
    const BYTE byOldLevel = GetLevel();
    if (CGObjPC::MutateCOS(this, (const BYTE*)pNewRef, m_pOwner) != 1)
    {
        LogPrintf(0x2000001, "Mutate COS Failed!!! COS[%d] Lvl[%d -> %d]", m_dwGameID, byOldLevel,
                  pNewRef->Lvl);
        return false;
    }
    m_pLevelData = pLevelData;
    CMsg* pMsg = GameMsg_Alloc(0x3054);
    *pMsg << m_dwGameID;
    SendToRegion(this, pMsg);
    NotifyRelations(8);
    return true;
}
```

### Stat puanının seviye farkından hesaplanması

[Kaynak](../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L5249)

```cpp
void CGObjPC::SetLevel(BYTE byOldLevel, BYTE byLevel)
{
    CInstancePC* pRecord = PCRecord(this);
    WORD wStatPoint = pRecord->RemainStatPoint;
    BYTE byMaxLevel = pRecord->MaxLevel;
    pRecord->SetColumn(&InstancePCData::CurLevel, byLevel);
    if (m_pGuildMember)
    {
        ((CGuild*)m_pGuildMember)->OnMemberLevel((DWORD)GetID64(), byLevel);
    }
    if (m_pTrainingCamp)
    {
        CTrainingCamp::SendMemberChanged(m_pTrainingCamp, (DWORD)GetID64(), 6, byLevel);
        if (byLevel > byMaxLevel)
        {
            if (byLevel >= LEVEL_MASTERY_40)
                Sub4E4170();
            CTrainingCamp::SendMemberChanged(m_pTrainingCamp, (DWORD)GetID64(), 2,
                                       byLevel);
        }
    }
    if (!g_pLogBuilder)
        BSAssertFail();
    int nLevel = byLevel;
    g_pLogBuilder->LogChar(NULL, this, 0x16, byOldLevel, byLevel);

    if (byLevel > byMaxLevel)
    {
        int nGained = nLevel - byMaxLevel;
        PCRecord(this)->SetColumn(&InstancePCData::MaxLevel, byLevel);
        if (wStatPoint >= 0xFFFA)
            BSAssertFail();
        PCRecord(this)->SetColumn(&InstancePCData::RemainStatPoint,
                                 (WORD)(wStatPoint + STAT_POINTS_PER_LEVEL * nGained));
        InvestStatPoints(nGained, nGained);
        m_COSManager.RefreshCartInventory();
        if (byLevel > LEVEL_AUTO_INVEST)
            SetAutoInvest(PCRecord(this)->AutoInvestExp & 0xFE);

        if (!g_pGameReferenceData)
            BSAssertFail();
        CReferenceData::RefDefaultQuestMap& mapQuest =
            ((CReferenceData*)g_pGameReferenceData)->m_mapDefaultQuest;
        size_t nCount = mapQuest.size();
        CReferenceData::RefDefaultQuestMap::iterator it = mapQuest.begin();
        for (size_t i = 0; i < nCount; ++i, ++it)
        {
            RefDefaultQuestRow* pRow = it->second;
            if (!pRow || pRow->b05 > byLevel || pRow->b05 <= byMaxLevel)
                continue;
            if (!g_pQuestManager)
                BSAssertFail();
            const BYTE* pQuest =
                g_pQuestManager->FindQuestByName(pRow->Name.c_str());
            if (pQuest)
                QuestMgr_PrepareQuestData(&m_QuestManager, *(const DWORD*)(pQuest + 4));
        }
    }

    if (!g_pGameReferenceData)
        BSAssertFail();
    m_dw1CB0 = (DWORD)GameReferenceData_GetLevelData(g_pGameReferenceData, nLevel);
    if (byLevel > byOldLevel)
    {
        int nHP = GetMaxHP() - GetCurHP();
        int nMP = GetMaxMP() - GetCurMP();
        Recover(nHP, nMP, 0x80);
        CMsg* pMsg = GameMsg_Alloc(MSG_LEVEL_UP);
        *pMsg << m_dwGameID;
        SendToRegion(this, pMsg);
        if (m_dw2300 == 1)
        {
            CMsg* pOut = g_pBSNet->AllocMsg(FALSE);
            pOut->SetOpcode(MSG_SHARD_LEVEL_UP);
            DWORD dwJID = GetJID();
            DWORD dwOne = 1;
            DWORD dwLevel = (DWORD)nLevel;
            *pOut << dwJID;
            *pOut << dwOne;
            *pOut << dwLevel;
            CMainProcess::SendToShardManager(pOut);
        }
    }
    m_Param.Set(0, 0, 0, (float)(int)PCRecord(this)->CurLevel);
    if (byLevel > byOldLevel)
        RaiseEvent2(0x11, 0, 0);

    // 1.02 ^ (level - 1) by squaring (the x87 loop of the original).
    double dBase = 1.02;                                                // dbl_B45EA0
    int nExponent = GetLevel() - 1;
    unsigned int uBits = (nExponent < 0) ? (unsigned int)-nExponent : (unsigned int)nExponent;
    double dResult = 1.0;
    for (;;)
    {
        if (uBits & 1)
            dResult *= dBase;
        uBits >>= 1;
        if (!uBits)
            break;
        dBase *= dBase;
    }
    if (nExponent < 0)
        dResult = 1.0 / dResult;
    float fRate = (float)dResult;
    fRate = (float)(fRate * 100.0);
    m_Param.Set(0x36, 3, 0, fRate);
    m_Param.Set(0x37, 3, 0, fRate);
    m_Inventory.RefreshEquipParamEntryForPC(1);
    m_AvatarInventory.RefreshEquipParamEntryForPC(1);
    UpdateExpRates();
    SendCharStats();
    NotifyRelations(8);
}
```

### Stat puanının STR ve INT alanlarına yatırılması

[Kaynak](../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp#L3571)

```cpp
int CGObjPC::InvestStatPoints(int nStr, int nInt)
{
    if (nStr < 0 || nInt < 0)
        BSAssertFail();
    short sPoints = PCRecord(this)->RemainStatPoint;
    if (!sPoints || sPoints < nStr + nInt)
        return 0;
    if (nStr)
    {
        sPoints = (short)(sPoints - nStr);
        if (sPoints < 0)
            BSAssertFail();
        PCRecord(this)->SetColumn(&InstancePCData::RemainStatPoint, sPoints);
        PCRecord(this)->SetColumn(&InstancePCData::Strength,
                                 (short)(nStr + PCRecord(this)->Strength));
        ParamKeeper_SetEntry(PARAM_STRENGTH, &m_Param, 0, NULL,
                             (float)(WORD)PCRecord(this)->Strength);
    }
    if (nInt)
    {
        sPoints = (short)(sPoints - nInt);
        if (sPoints < 0)
            BSAssertFail();
        PCRecord(this)->SetColumn(&InstancePCData::RemainStatPoint, sPoints);
        PCRecord(this)->SetColumn(&InstancePCData::Intellect,
                                 (short)(nInt + PCRecord(this)->Intellect));
        ParamKeeper_SetEntry(PARAM_INTELLECT, &m_Param, 0, NULL,
                             (float)(WORD)PCRecord(this)->Intellect);
    }
    SendCharStats();
    return 1;
}
```

## Doğrulama

`build.cmd FAST=1 gameserver` bu oturumda Python'u PATH üzerinde bulamadı. VC++ 2005 SP1 ortamı ve FAST=1 Ninja manifestiyle `toolchain/ninja/ninja.exe -f build/fast/build.ninja gameserver` çalıştırıldı. GameServer hatasız bağlandı ve çıkış kodu 0 döndü.

Kaynak EXP döngüleri, `SetLevel` içindeki stat bölümü ve tam `InvestStatPoints` gövdesi, x86 VC++ 2005 SP1 test düzeneğine alındı. Yapay seviye tablolarıyla **18 kontrol** geçti. Bu kontroller canlı GameServer, istemci veya veritabanı oturumu kullanmadı.

| Kontrol | Sonuç |
|---|---|
| 7 pet EXP kontrolü | Sahibin seviyesi, 110 tavanı, tam eşik, 64 bit ödül, sınır üstü eski kayıt ve uyumsuz ardıl referans geçti. |
| 7 oyuncu EXP kontrolü | 109 → 110, tam eşik, 110'da dolu EXP, skill EXP ile sıfır uygulanabilir karakter EXP'si, sınır üstü eski kayıt, normal çoklu seviye ve bozuk eşik satırı geçti. |
| 4 stat kontrolü | 25 → 30 için +15 serbest, +5 STR ve +5 INT. Eski maksimuma geri dönüşte artış 0. 30 → 32 için +6/+2/+2. 109 → 110 için +3/+1/+1. |

`build/fast/bin/SR_GameServer.exe` üretildi. Canlı GameServer `BinOut` kopyasından çalıştığı için yeni exe dağıtılmadı. Canlı kabul, sınır altındaki yeni bir saldırı petiyle yüksek EXP, 109 → 110 geçişi ve yeniden giriş sonrası seviye ile stat değerlerini kapsar.

#include "SR_GameServer/MakeStuff.h"
#include "SR_GameServer/MakeStuff_ResolveEquip.h"

#include <string>
#include <vector>

#include "BSLib/BSDebug.h"
#include "BSNet/Msg.h"
#include "ServerCommon/InstanceRecords.h"
#include "ServerCommon/RefDataDrop.h"
#include "ServerCommon/RefDataMisc.h"
#include "ServerCommon/RefDataObj.h"
#include "ServerFramework/ServerDataExtern.h"
#include "SR_GameServer/Enchant_Reinforce.h"
#include "SR_GameServer/GameExtern.h"
#include "SR_GameServer/GameServerExtern.h"
#include "SR_GameServer/GameWorldExtern.h"
#include "SR_GameServer/GItem.h"
#include "SR_GameServer/GObjPC.h"
#include "SR_GameServer/GStorageOP.h"
#include "SR_GameServer/GParamKeeper.h"
#include "SR_GameServer/Transaction.h"

namespace
{

const WORD MSG_RESOLVE_EQUIP_ACK    = 0xB157;

// The magic parameter codes that keep an equipment from being resolved.
const DWORD MAGPARAM_CODE_NREP      = 0x6E726570;

const DWORD MAGPARAM_CODE_REP       = 0x726570;

const char RONDO_2_CODE_NAME[]      = "ITEM_ETC_ARCHEMY_RONDO_02";   // equipment resolution

typedef std::vector<PC_MAKESTUFF_ENTRY> MakeStuffStacks;

inline WORD GetTypeID(CGItem* pItem)
{
    WORD wTypeID;
    return *((CGObj*)pItem)->GetTID(&wTypeID);
}

// sub_50CD40 (TypeID in eax): item 3-3-11-4.
BOOL RefTypeID_Is_3_3_11_4(const WORD* pwTypeID)
{
    return InstanceItem_IsTypeID(*pwTypeID, 3, 11, 4);
}

// sub_50CD00 (TypeID in eax): item 3-3-11-5.
BOOL RefTypeID_Is_3_3_11_5(const WORD* pwTypeID)
{
    return InstanceItem_IsTypeID(*pwTypeID, 3, 11, 5);
}

inline BOOL IsRondoType(WORD wTypeID)
{
    return InstanceItem_IsTypeID(wTypeID, 3, 11, 6);
}

// CompareStringA(0x400, NORM_IGNORECASE | NORM_IGNOREKANATYPE) == CSTR_EQUAL, the length of the
// second string taken first.
inline BOOL StrEqualNoCase(const char* psz1, const char* psz2)
{
    int n2 = lstrlenA(psz2);
    int n1 = lstrlenA(psz1);
    return CompareStringA(0x400, 0x10001, psz1, n1, psz2, n2) == CSTR_EQUAL;
}

inline const RefObjItem* GetRefItem(CGItem* pItem)
{
    return static_cast<const RefObjItem*>(pItem->GetRecord()->m_pRefObj);
}

inline const RefObjItem* FindRefItem(const std::string& strCodeName)
{
    return reinterpret_cast<const RefObjItem*>(
        GameReferenceData_FindObjByCodeName(GetSingleton_CGameReferenceData(), strCodeName));
}

inline MakeStuffStacks& GetRondoStacks(CGObjPC* pPC)
{
    return pPC->m_MakeStuff.vec22;
}

// BUG(GS-812): the make-stuff objects are freed without a destructor (j__free); the names of
// CMakeStuff_ResolveMaterial leak.
inline void FreeMakeStuff(CMakeStuff* pMakeStuff)
{
    operator delete(pMakeStuff);
}

// sub_5085D0 / sub_50A740 (slot 1 of the resolve objects): the rondo stacks of the code name
// in the inventory (slots 13 up to the inventory size, exclusive) go to vec22.
WORD CollectRondo(CGObjPC* pPC, const char* pszCodeName)
{
    MakeStuffStacks& vecRondo = GetRondoStacks(pPC);
    vecRondo.erase(vecRondo.begin(), vecRondo.end());
    int nLast = pPC->m_Inventory.m_nSize;
    for (int nSlot = 13; nSlot < nLast; ++nSlot)
    {
        CGItem* pItem = pPC->GetInventoryItem(nSlot);
        if (!pItem)
            continue;
        if (IsRondoType(GetTypeID(pItem)) && StrEqualNoCase(pItem->GetCodeName(), pszCodeName))
        {
            PC_MAKESTUFF_ENTRY entry;
            entry.dwSlot = nSlot;
            entry.dw4 = (DWORD)pItem;
            entry.dw8 = pItem->GetStockCount();
            GetRondoStacks(pPC).push_back(entry);
        }
    }
    return (WORD)(GetRondoStacks(pPC).size() ? 1 : MAKESTUFF_ERR_ITEM);
}

// sub_508800 / sub_50AA50: every rondo stack with a count is still a rondo of the code name and
// they hold at least dwNeeded.
BOOL CheckRondoStacks(CGObjPC* pPC, const char* pszCodeName, DWORD dwNeeded)
{
    DWORD dwHave = 0;
    MakeStuffStacks& vecRondo = GetRondoStacks(pPC);
    for (MakeStuffStacks::iterator it = vecRondo.begin(); it != vecRondo.end(); ++it)
    {
        DWORD dwCount = it->dw8;
        CGItem* pItem = (CGItem*)it->dw4;
        if (!dwCount)
            continue;
        if (!pItem)
        {
            BSAssertFail();
            return FALSE;
        }
        if (!IsRondoType(GetTypeID(pItem)))
            return FALSE;
        if (!StrEqualNoCase(pItem->GetCodeName(), pszCodeName))
            return FALSE;
        dwHave += dwCount;
    }
    return dwHave >= dwNeeded;
}
} // namespace

// ---------------------------------------------------------------------------------------------
// CMakeStuff_ResolveEquip

C_ASSERT(FIELD_OFFSET(ALCHEMY_RESOLVE_RESULT, nMatA) == 0x20);

C_ASSERT(FIELD_OFFSET(ALCHEMY_RESOLVE_RESULT, astrMatA) == 0x28);

C_ASSERT(FIELD_OFFSET(ALCHEMY_RESOLVE_RESULT, abyMatA) == 0x60);

C_ASSERT(FIELD_OFFSET(ALCHEMY_RESOLVE_RESULT, astrMatB) == 0x64);

C_ASSERT(FIELD_OFFSET(ALCHEMY_RESOLVE_RESULT, abyMatB) == 0x9C);

C_ASSERT(FIELD_OFFSET(ALCHEMY_RESOLVE_RESULT, strGradeItem) == 0xA0);

C_ASSERT(sizeof(ALCHEMY_RESOLVE_RESULT) == 0xBC);

C_ASSERT(sizeof(CMakeStuff_ResolveEquip) == 0x74);

ALCHEMY_RESOLVE_RESULT::ALCHEMY_RESOLVE_RESULT()
{
    for (int i = 0; i < 2; ++i)
    {
        adwElemA[i] = 0;
        anCountA[i] = 0;
        adwElemB[i] = 0;
        anCountB[i] = 0;
        abyMatA[i] = 0;
        abyMatB[i] = 0;
    }
    nMatA = 0;
    nMatB = 0;
}

CMakeStuff_ResolveEquip::CMakeStuff_ResolveEquip(CGObjPC* pPC)
    : CMakeStuff(pPC)
{
    for (int i = 0; i < 9; ++i)
    {
        m_aEntry[i].dwSlot = 0xFF;
        m_aEntry[i].dw4 = 0;
        m_aEntry[i].dw8 = 0;
    }
}

WORD CMakeStuff_ResolveEquip::AddItem(CGItem* pItem, BYTE bySlot)
{
    if (!pItem || !pItem->IsEquip())
        return MAKESTUFF_ERR_ITEM;
    if (m_aEntry[0].dw4)
        return MAKESTUFF_ERR_ITEM_SET;
    m_aEntry[0].dwSlot = bySlot;
    m_aEntry[0].dw4 = (DWORD)pItem;
    m_aEntry[0].dw8 = 1;
    return 1;
}

WORD CMakeStuff_ResolveEquip::Prepare()
{
    return CollectRondo(m_pPC, RONDO_2_CODE_NAME);
}

// No count test and no item test: an emptied stack (item 0) is read through its NULL item.
BOOL CMakeStuff_ResolveEquip::HasEnoughRondo(DWORD* pdwNeeded)
{
    CGItem* pItem = (CGItem*)m_aEntry[0].dw4;
    if (!pItem)
        return FALSE;
    if (!InstanceItem_IsTypeID(GetTypeID(pItem), 1))
        return FALSE;
    *pdwNeeded = pItem->GetRefPrice() / 20000 + 1;
    DWORD dwHave = 0;
    MakeStuffStacks& vecRondo = GetRondoStacks(m_pPC);
    for (MakeStuffStacks::iterator it = vecRondo.begin(); it != vecRondo.end(); ++it)
    {
        CGItem* pRondo = (CGItem*)it->dw4;
        DWORD dwCount = it->dw8;
        if (!pRondo || !IsRondoType(GetTypeID(pRondo)))
            break;
        if (!StrEqualNoCase(pRondo->GetCodeName(), RONDO_2_CODE_NAME))
            break;
        dwHave += dwCount;
    }
    return dwHave >= *pdwNeeded;
}

BOOL CMakeStuff_ResolveEquip::CheckRondo(DWORD dwNeeded)
{
    return CheckRondoStacks(m_pPC, RONDO_2_CODE_NAME, dwNeeded);
}

// The tables are indexed by the degree from 1 (the original's stack puts the magic parameter
// count before aDivisor and the last pair value before aStackDivisor).
BOOL CMakeStuff_ResolveEquip::CalcResult(ALCHEMY_RESOLVE_RESULT* pResult)
{
    CGItem* pItem = (CGItem*)m_aEntry[0].dw4;
    if (!pItem || !pItem->IsEquip())
        return FALSE;
    static const int aDivisor[12] =
    {
        75, 140, 215, 290, 365, 458, 551, 660, 776, 903, 1035, 1180,
    };
    static const int aStackDivisor[12] =
    {
        18750, 34950, 53700, 72340, 91150, 114280, 137690, 164830, 193830, 225240, 258180,
        294706,
    };
    // The twelve ordered pairs of two different elements.
    static const int aPair[12][2] =
    {
        { 0, 1 }, { 0, 2 }, { 0, 3 }, { 1, 0 }, { 1, 2 }, { 1, 3 },
        { 2, 0 }, { 2, 1 }, { 2, 3 }, { 3, 0 }, { 3, 1 }, { 3, 2 },
    };
    int nPrice = pItem->GetRefPrice();
    int nOptLevel = pItem->GetRecord()->OptLevel;
    int nDegree = pItem->GetDegree();
    if (nDegree < 1 || nDegree > 12)
        return FALSE;
    BYTE byMagParamNum = pItem->GetRecord()->MagParamNum;
    if (byMagParamNum > 12)
    {
        LogPrintf(0x2000001, "Item's MagParamNum(%d) is out of range", byMagParamNum);
        BSAssertFail();
    }
    int nMagParamNum = byMagParamNum;
    int nPairA = rand() % 12;
    int nPairB = rand() % 12;
    float fOptLevel = (float)nOptLevel;
    double dOptA = (double)0.025f * fOptLevel;
    double dOptB = fOptLevel * (double)0.02f;
    float fPrice = (float)nPrice;
    double dRatio = fPrice / (double)aDivisor[nDegree - 1];
    for (int i = 0; i < 2; ++i)
    {
        pResult->adwElemA[i] = aPair[nPairA][i];
        pResult->adwElemB[i] = aPair[nPairB][i];
        pResult->anCountA[i] = (int)(((double)(rand() % 6 + 15) / 100.0 + dOptA) * dRatio) + 1;
        pResult->anCountB[i] = (int)(((double)(rand() % 6 + 10) / 100.0 + dOptB) * dRatio) + 1;
    }
    float fStackDivisor = (float)aStackDivisor[nDegree - 1];
    int nRand = rand() % 6 + 5;
    pResult->nMatA = (int)((double)nRand * fPrice / 100.0 / fStackDivisor);
    for (int i = 0; i < 2; ++i)
    {
        CReferenceData* pRefData = (CReferenceData*)GetSingleton_CGameReferenceData();
        // +0x7B0: the country 0 list of drop class 20.
        const RefDropItemAssign* pAssign = RefDropClassEntry::PickFromList(
            pRefData->m_MagicOpt.m_aDropClass[20].aEntry[0], nDegree - 1);
        if (!pAssign || !pAssign->pItem)
            return FALSE;
        const RefObjItem* pRef = static_cast<const RefObjItem*>(pAssign->pItem);
        if (!InstanceItem_IsTypeID(pRef->TypeID, 3, 11, 2))
            return FALSE;
        pResult->abyMatA[i] = PickElementByte(pRef);
        pResult->astrMatA[i].assign(pRef->CodeName128.c_str());
    }
    nRand = rand() % 6 + 5;
    pResult->nMatB = (int)((double)nRand * ((double)nMagParamNum * fPrice) / 100.0 /
                           fStackDivisor);
    for (int i = 0; i < 2; ++i)
    {
        CReferenceData* pRefData = (CReferenceData*)GetSingleton_CGameReferenceData();
        // +0x77C: the country 0 list of drop class 19.
        const RefDropItemAssign* pAssign = RefDropClassEntry::PickFromList(
            pRefData->m_MagicOpt.m_aDropClass[19].aEntry[0], nDegree - 1);
        if (!pAssign || !pAssign->pItem)
            return FALSE;
        const RefObjItem* pRef = static_cast<const RefObjItem*>(pAssign->pItem);
        if (!InstanceItem_IsTypeID(pRef->TypeID, 3, 11, 1) &&
            !InstanceItem_IsTypeID(pRef->TypeID, 3, 11, 7))
        {
            return FALSE;
        }
        pResult->abyMatB[i] = PickElementByte(pRef);
        pResult->astrMatB[i].assign(pRef->CodeName128.c_str());
    }
    // The merit is truncated to an integer; its low byte decides and goes to the grade.
    int nMerit = (int)m_pPC->CalcAlchemyMerit(pItem);
    if ((BYTE)nMerit)
    {
        ITEM_GRADE_INFO info;
        GetRefItem(pItem)->GetGradeInfo(&info, (BYTE)nMerit);
        const RefObjItem* pGrade =
            ((CReferenceData*)GetSingleton_CGameReferenceData())->FindGradeItem(&info);
        if (!pGrade)
        {
            BSAssertFail();
            return FALSE;
        }
        pResult->strGradeItem = pGrade->CodeName128;
    }
    return TRUE;
}

// An equipment that is no avatar item, no devil spirit and has neither the 'nrep' nor the
// 'rep' magic parameter.
WORD CMakeStuff_ResolveEquip::CheckItem(CGItem* pItem, int nIndex, BYTE bySlot)
{
    if (!pItem || !pItem->IsEquip() || !pItem->GetRecord() || !pItem->GetRecord()->m_pRefObj ||
        bySlot >= m_pPC->m_Inventory.m_nSize || m_pPC->GetInventoryItem(bySlot) != pItem)
        return 2;
    if (pItem->IsAvatarItem() == 1)
        return MAKESTUFF_ERR_AVATAR;
    if (pItem->IsDevilSpirit() == 1)
        return MAKESTUFF_ERR_DEVIL_SPIRIT;
    WORD wHigh;
    DWORD dwValue;
    WORD wID = 0;
    if (pItem->FindMagParam(MAGPARAM_CODE_NREP, &wHigh, &dwValue, NULL, &wID) != -1)
        return MAKESTUFF_ERR_MAGPARAM_NREP;
    if (pItem->FindMagParam(MAGPARAM_CODE_REP, &wHigh, &dwValue, NULL, &wID) != -1)
        return MAKESTUFF_ERR_MAGPARAM_REP;
    return (WORD)(nIndex ? MAKESTUFF_ERR_ITEM_SET : 1);
}

BYTE CMakeStuff::PickElementByte(const RefObjItem* pRef)
{
    if (!pRef)
        return 0;
    std::vector<BYTE> vecBytes;
    for (int nParam = 1; nParam < 3; ++nParam)
    {
        DWORD dwParam = pRef->Params[nParam].Param;
        for (int nShift = 0; nShift < 32; nShift += 8)
        {
            BYTE by = (BYTE)((dwParam & (0xFFu << nShift)) >> nShift);
            if (by)
                vecBytes.push_back(by);
        }
    }
    BYTE byPick = 0;
    if (vecBytes.size())
    {
        size_t nPick = rand() % vecBytes.size();
        byPick = vecBytes.at(nPick);
        vecBytes.erase(vecBytes.begin(), vecBytes.end());
    }
    return byPick;
}

// The request runs the resolution at once; slot 1's result is not looked at (no rondo makes
// slot 2 fail with 0x5807).
void CGObjPC::OnResolveEquipReq(CMsg* pMsg)
{
    CMakeStuff* pMakeStuff = new CMakeStuff_ResolveEquip(this);
    if (!pMakeStuff)
    {
        pMsg->SkipRemaining();
        return;
    }
    WORD wResult;
    BYTE byCount = pMsg->ReadForwardOnly<BYTE>();
    if (!byCount)
    {
        wResult = MAKESTUFF_ERR_NO_COUNT;
        goto Fail;
    }
    pMakeStuff->Prepare();
    for (int i = 0; i < (int)byCount; ++i)
    {
        BYTE bySlot = pMsg->ReadForwardOnly<BYTE>();
        if (bySlot < 13 || bySlot >= 0x70)
        {
            wResult = MAKESTUFF_ERR_INVALID_SLOT;
            goto Fail;
        }
        CGItem* pItem = GetInventoryItem(bySlot);
        if (!pItem)
        {
            wResult = 3;
            goto Fail;
        }
        WORD wCheck = pMakeStuff->CheckItem(pItem, i, bySlot);
        if (wCheck != 1)
        {
            wResult = wCheck == 2 ? (WORD)MAKESTUFF_ERR_ITEM : wCheck;
            goto Fail;
        }
        wResult = pMakeStuff->AddItem(pItem, bySlot);
        if (wResult != 1)
            goto Fail;
    }
    wResult = pMakeStuff->Execute();
    if (wResult != 1)
        goto Fail;
    // The job owns a scalar snapshot. Only the committed callback sends success.
    FreeMakeStuff(pMakeStuff);
    return;

Fail:
    m_MakeStuff.Reset();
    FreeMakeStuff(pMakeStuff);
    SendError(MSG_RESOLVE_EQUIP_ACK, wResult);
}

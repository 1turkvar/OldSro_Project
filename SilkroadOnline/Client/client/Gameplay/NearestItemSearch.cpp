#include "NavMesh_new/RegionManagerBody.h"   // (winsock2.h before windows.h, as the other CIGIDObject users)
#include "HuntPolygon.h"
#include "NearestItemSearch.h"
#include "PetFilter.h"
#include "TypeID.h"
#include "Data/SObjectDefinition.h"
#include "CDropItemManager.h"
#include <math.h>                           // sqrt
#include "CIGIDObject.h"
#include "CIItem.h"                         // g_CIItemRuntimeClass, m_dwPickerGID
#include "CICPlayer.h"                      // g_pLocalPlayer
#include "CCharacterDependentData.h"

namespace
{
    const float PICKUP_SEARCH_RANGE = 50.0f;
}

namespace PetFilter
{
    static DWORD ownerId=0, requested=0, requestTime=0;
    static Settings current;

    void Install(DWORD owner,const Settings& settings)
    {
        if (owner!=ownerId) requested=0;
        ownerId=owner;
        current=settings;
    }

    const Settings* Active()
    {
        return current.enabled && ownerId && g_pLocalPlayer && g_pLocalPlayer->m_dwGID==ownerId ?
            &current : NULL;
    }

    void NoteCharacterRequest(DWORD gid)
    {
        requested=gid;
        requestTime=GetTickCount();
    }

    static Category Classify(const SObjectDefinition& record)
    {
        const STypeID type(record.wTypeBits);
        if (type.IsGold()) return GOLD;
        if (record.IsEquipment())
        {
            // Same high rarity boundary as CSOItem::IsHighRarity.
            if ((int)record.dwRarity>=3) return RARE;
            if (record.IsWeapon()) return WEAPON;
            if (type.IsArmor()) return ARMOR;
            if (type.IsShield()) return SHIELD;
            if (type.IsAccessory()) return ACCESSORY;
            return EQUIPMENT;
        }
        if (type.IsItem() && type.GetTID2()==3)
        {
            if (type.GetTID3()==1) return POTION;
            if (type.IsTypeId_3_3_3()) return SCROLL;
            if (type.GetTID3()==10 || type.GetTID3()==11) return ALCHEMY;
        }
        return OTHER;
    }

    int Evaluate(const Settings& settings,Collector who,const CIItem* item,double distanceSq)
    {
        if (!item || !item->m_pRefObj || !g_pLocalPlayer || item->m_dwOwnerId==(DWORD)-1)
            return -1;
        if (who==PET && item->m_dwGID==requested && GetTickCount()-requestTime<3000)
            return -1;
        if (who==CHARACTER)
        {
            CDropItemManager::DropItemMap::iterator it=g_DropItemManager.m_mapDropItems.find(item->m_dwGID);
            if (it!=g_DropItemManager.m_mapDropItems.end() && it->second && (it->second->dwFlags&2))
                return -1;
        }
        const SObjectDefinition& record=*item->m_pRefObj;
        const Category category=Classify(record);
        DWORD level=0;
        if (record.IsEquipment())
            for (int i=0;i<4;++i)
                if (record.adwReqLevelType[i]==1 && record.adwReqLevel[i]>level)
                    level=record.adwReqLevel[i];
        const DWORD id=item->m_dwOwnerId;
        const bool mine=id && id==g_pLocalPlayer->GetAccountId();
        const bool party=id && settings.rule[OWNERSHIP]==2 && g_charDependentData.IsPartyActive() &&
                         g_charDependentData.HasPartyMember(id);
        return settings.Rank(who,category,distanceSq,category==GOLD ? item->m_dwGoldAmount : 0,
                             level,mine,party);
    }
}

// 0x9E18F0
DWORD FindNearestItemId()
{
    return FindHuntItem(0, g_pLocalPlayer->m_vWorldPos, 0, 0);
}

DWORD FindHuntItem(WORD region, const D3DXVECTOR3& center, float radius, DWORD skipId, const HuntPolygon* area,float pickupRange)
{
    const D3DXVECTOR3 vPlayer = g_pLocalPlayer->m_vWorldPos;
    const PetFilter::Settings* filter=radius>0 ? PetFilter::Active() : NULL;
    int bestRank=2;
    float fNearest = PICKUP_SEARCH_RANGE;
    DWORD dwNearestId = 0;
    typedef CClassLink<CIGIDObject> GidLink;
    for ( GidLink* pLink = GidLink::IterFirst(); pLink; pLink = GidLink::IterNext() )
    {
        CIGIDObject* pObject = CONTAINING_RECORD(pLink, CIGIDObject, m_gidLink);
        if ( !pObject || !pObject->IsKindOf(&g_CIItemRuntimeClass) )
            continue;
        CIItem* pItem = static_cast<CIItem*>(pObject);
        if ( pItem->m_dwPickerGID )
            continue;
        if (radius > 0)
        {
            const D3DXVECTOR3 delta = pItem->m_vWorldPos - center;
            if (pItem->m_dwGID == skipId || pItem->m_wRegionId != region ||
                pItem->m_dwOwnerId == (DWORD)-1)
                continue;
            if (area && area->count ?
                (area->region!=region || !area->Allows(g_pLocalPlayer->m_vLocalPos.x,g_pLocalPlayer->m_vLocalPos.z,
                                                       pItem->m_vLocalPos.x,pItem->m_vLocalPos.z)) :
                D3DXVec3LengthSq(&delta)>radius*radius)
                continue;
            if (pItem->m_bHasOwner && pItem->m_dwOwnerId != g_pLocalPlayer->GetAccountId() &&
                !(g_charDependentData.IsPartyActive() && g_charDependentData.HasPartyMember(pItem->m_dwOwnerId)))
                continue;
        }
        const D3DXVECTOR3 vDelta = pItem->m_vWorldPos - vPlayer;
        const float fDistance = (float)sqrt(vDelta.y * vDelta.y + vDelta.x * vDelta.x + vDelta.z * vDelta.z);
        if (!(fDistance<PICKUP_SEARCH_RANGE && fDistance<pickupRange) || !pItem->m_dwGID) continue;
        const int rank=filter ? PetFilter::Evaluate(*filter,PetFilter::CHARACTER,pItem,
            D3DXVec3LengthSq(&vDelta)) : 0;
        if (rank>=0 && (rank<bestRank || (rank==bestRank && fNearest>fDistance)))
        {
            bestRank=rank;
            fNearest = fDistance;
            dwNearestId = pItem->m_dwGID;
        }
    }
    return dwNearestId;
}

#include <winsock2.h>
#include <windows.h>
#include <new>

#include "BSNet/IBSNet.h"
#include "BSNet/Msg.h"
#include "ServerFramework/ServerDataExtern.h"
#include "SilkroadOnline/ItemLinkCommon.h"
#include "SR_GameServer/GameServerExtern.h"
#include "SR_GameServer/GItem.h"
#include "SR_GameServer/GObjChar.h"
#include "SR_GameServer/GObjPC.h"
#include "SR_GameServer/GObjRelationMgr.h"
#include "SR_GameServer/InstanceItem.h"
#include "SR_GameServer/ItemLinkManager.h"

namespace
{
    const BYTE EQUIP_SLOT_LIMIT = 13;
}

CItemLinkManager::CItemLinkManager()
    : m_dwNextLinkId(1)
{
}

CItemLinkManager& CItemLinkManager::Instance()
{
    static CItemLinkManager s_instance;
    return s_instance;
}

void CItemLinkManager::PurgeExpired(DWORD dwNow)
{
    while ( !m_fifoOrder.empty() )
    {
        const DWORD dwFrontId = m_fifoOrder.front();
        std::map<DWORD, SItemLinkEntry>::iterator it = m_mapLinks.find(dwFrontId);
        if ( it == m_mapLinks.end() )
        {
            m_fifoOrder.pop_front();
            continue;
        }
        if ( dwNow - it->second.dwCreatedTick < ItemLinkCommon::LinkTtlMs &&
             m_mapLinks.size() <= static_cast<size_t>(ItemLinkCommon::MaxCachedLinks) )
        {
            break;
        }
        m_mapLinks.erase(it);
        m_fifoOrder.pop_front();
    }
}

bool CItemLinkManager::CreateLink(CGObjPC* pPC, BYTE byArea, BYTE bySlot, DWORD dwRefItemId,
                                  DWORD& outLinkId, BYTE& outFailReason)
{
    outLinkId = 0;
    outFailReason = 0;

    if ( !ItemLinkCommon::Enabled )
    {
        outFailReason = ItemLinkCommon::FailDisabled;
        return false;
    }
    if ( !pPC || !ItemLinkCommon::IsAllowedSourceArea(byArea) )
    {
        outFailReason = ItemLinkCommon::FailInvalidArea;
        return false;
    }
    if ( (byArea == ItemLinkCommon::SourceEquipment && bySlot >= EQUIP_SLOT_LIMIT) ||
         (byArea == ItemLinkCommon::SourceInventory && bySlot < EQUIP_SLOT_LIMIT) )
    {
        outFailReason = ItemLinkCommon::FailInvalidSlot;
        return false;
    }

    const DWORD dwNow = GetTickCount();
    const DWORD dwOwnerId = ((CGObjChar*)pPC)->GetGameID();
    std::map<DWORD, DWORD>::iterator itRate = m_mapLastCreateTick.find(dwOwnerId);
    if ( itRate != m_mapLastCreateTick.end() &&
         dwNow - itRate->second < ItemLinkCommon::CreateCooldownMs )
    {
        outFailReason = ItemLinkCommon::FailRateLimited;
        return false;
    }

    CGItem* pItem = ((CGObjChar*)pPC)->GetInventoryItem(bySlot);
    if ( !pItem )
    {
        outFailReason = ItemLinkCommon::FailInvalidSlot;
        return false;
    }
    CInstanceItem* pRec = pItem->GetRecord();
    if ( !pRec || !pRec->m_pRefObj )
    {
        outFailReason = ItemLinkCommon::FailInvalidSlot;
        return false;
    }
    if ( dwRefItemId != 0 && pRec->m_pRefObj->ID != dwRefItemId )
    {
        outFailReason = ItemLinkCommon::FailItemMismatch;
        return false;
    }

    CMsg* pTemp = GameMsg_Alloc(0);
    if ( !pTemp )
    {
        outFailReason = ItemLinkCommon::FailCacheFull;
        return false;
    }

    SItemLinkEntry entry;
    entry.dwLinkId = 0;
    entry.dwOwnerGameId = dwOwnerId;
    entry.dwRefItemId = pRec->m_pRefObj->ID;
    entry.dwCreatedTick = dwNow;

    {
        CMsgStream stream;
        stream.m_pBuffer = NULL;
        new (&stream) CMsgStream(pTemp);
        pItem->WriteToStream(&stream, 1);
        stream.Detach(pTemp);
    }

    const WORD wPayloadSize = pTemp->GetPayloadSize();
    if ( wPayloadSize > 0 )
    {
        entry.vecData.resize(wPayloadSize);
        pTemp->ReadBytes(&entry.vecData[0], wPayloadSize);
    }
    extern IBSNet* g_pBSNet;
    g_pBSNet->ReleaseMsg(pTemp);

    if ( entry.vecData.empty() )
    {
        outFailReason = ItemLinkCommon::FailInvalidSlot;
        return false;
    }

    PurgeExpired(dwNow);
    while ( m_mapLinks.size() >= static_cast<size_t>(ItemLinkCommon::MaxCachedLinks) && !m_fifoOrder.empty() )
    {
        m_mapLinks.erase(m_fifoOrder.front());
        m_fifoOrder.pop_front();
    }

    if ( m_dwNextLinkId == 0 )
        m_dwNextLinkId = 1;
    entry.dwLinkId = m_dwNextLinkId++;

    m_mapLinks[entry.dwLinkId] = entry;
    m_fifoOrder.push_back(entry.dwLinkId);
    m_mapLastCreateTick[dwOwnerId] = dwNow;

    outLinkId = entry.dwLinkId;
    return true;
}

void CItemLinkManager::WriteLinkInfo(DWORD dwLinkId, CMsg* pOut)
{
    if ( !pOut )
        return;

    const DWORD dwNow = GetTickCount();
    PurgeExpired(dwNow);

    std::map<DWORD, SItemLinkEntry>::iterator it = m_mapLinks.find(dwLinkId);
    if ( !ItemLinkCommon::Enabled || it == m_mapLinks.end() ||
         dwNow - it->second.dwCreatedTick >= ItemLinkCommon::LinkTtlMs )
    {
        if ( it != m_mapLinks.end() )
            m_mapLinks.erase(it);
        BYTE byFound = 0;
        pOut->WriteBytes(&byFound, 1);
        pOut->WriteBytes(&dwLinkId, 4);
        return;
    }

    BYTE byFound = 1;
    WORD wSize = static_cast<WORD>(it->second.vecData.size());
    pOut->WriteBytes(&byFound, 1);
    pOut->WriteBytes(&dwLinkId, 4);
    pOut->WriteBytes(&wSize, 2);
    if ( wSize > 0 )
        pOut->WriteBytes(&it->second.vecData[0], wSize);
}

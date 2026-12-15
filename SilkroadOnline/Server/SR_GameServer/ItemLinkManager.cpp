#include <winsock2.h>
#include <windows.h>
#include <algorithm>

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

extern IBSNet* g_pBSNet;

namespace
{
    const BYTE EQUIP_SLOT_LIMIT = 13;
}

CItemLinkManager::CItemLinkManager()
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
        const unsigned __int64 dwFrontId = m_fifoOrder.front();
        std::map<unsigned __int64, SItemLinkEntry>::iterator it = m_mapLinks.find(dwFrontId);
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
                                  unsigned __int64& outLinkId, BYTE& outFailReason)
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
    int nServerSlot = static_cast<int>(bySlot);
    if ( byArea == ItemLinkCommon::SourceEquipment )
    {
        if ( nServerSlot >= EQUIP_SLOT_LIMIT )
        {
            outFailReason = ItemLinkCommon::FailInvalidSlot;
            return false;
        }
    }
    else
    {
        // Client inventory slots are 0-based; server storage puts equipment in 0..12 and bag in 13+.
        nServerSlot = static_cast<int>(bySlot) + EQUIP_SLOT_LIMIT;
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

    CGItem* pItem = ((CGObjChar*)pPC)->GetInventoryItem(nServerSlot);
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
    if ( !dwRefItemId || pRec->m_pRefObj->ID != dwRefItemId || !pItem->GetSerial() )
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

    struct TempMessage
    {
        CMsg* msg;
        ~TempMessage() { g_pBSNet->ReleaseMsg(msg); }
    } guard = { pTemp };
    SItemLinkEntry entry;
    entry.dwLinkId = pItem->GetSerial();
    entry.bySlot = (BYTE)nServerSlot;
    entry.dwOwnerGameId = dwOwnerId;
    entry.dwRefItemId = pRec->m_pRefObj->ID;
    entry.dwCreatedTick = dwNow;

    {
        CMsgStream stream(pTemp);
        pItem->WriteToStream(&stream, 1);
        stream.Detach(pTemp);
    }

    const WORD wPayloadSize = pTemp->GetPayloadSize();
    if ( wPayloadSize > 0 && wPayloadSize <= ItemLinkCommon::MaxSnapshotBytes )
    {
        entry.vecData.resize(wPayloadSize);
        pTemp->ReadBytes(&entry.vecData[0], wPayloadSize);
    }


    if ( entry.vecData.empty() )
    {
        outFailReason = ItemLinkCommon::FailInvalidSlot;
        return false;
    }

    PurgeExpired(dwNow);
    if (m_mapLinks.erase(entry.dwLinkId))
    {
        std::deque<unsigned __int64>::iterator old =
            std::find(m_fifoOrder.begin(), m_fifoOrder.end(), entry.dwLinkId);
        if (old != m_fifoOrder.end())
            m_fifoOrder.erase(old);
    }
    while ( m_mapLinks.size() >= static_cast<size_t>(ItemLinkCommon::MaxCachedLinks) && !m_fifoOrder.empty() )
    {
        m_mapLinks.erase(m_fifoOrder.front());
        m_fifoOrder.pop_front();
    }

    m_mapLinks[entry.dwLinkId] = entry;
    m_fifoOrder.push_back(entry.dwLinkId);
    if (m_mapLastCreateTick.size() >= ItemLinkCommon::MaxCachedLinks)
    {
        std::map<DWORD, DWORD>::iterator rate = m_mapLastCreateTick.begin();
        while (rate != m_mapLastCreateTick.end())
        {
            if (dwNow - rate->second >= ItemLinkCommon::CreateCooldownMs)
                m_mapLastCreateTick.erase(rate++);
            else
                ++rate;
        }
    }
    m_mapLastCreateTick[dwOwnerId] = dwNow;

    outLinkId = entry.dwLinkId;
    return true;
}

bool CItemLinkManager::OwnsLink(CGObjPC* pc, unsigned __int64 serial, DWORD ref)
{
    PurgeExpired(GetTickCount());
    std::map<unsigned __int64, SItemLinkEntry>::iterator it = m_mapLinks.find(serial);
    if (!pc || it == m_mapLinks.end() || it->second.dwOwnerGameId != pc->GetGameID()
        || it->second.dwRefItemId != ref)
        return false;
    CGItem* item = pc->GetInventoryItem(it->second.bySlot);
    return item && item->GetRecord() && item->GetRecord()->m_pRefObj
        && item->GetRecord()->m_pRefObj->ID == ref && (unsigned __int64)item->GetSerial() == serial;
}

void CItemLinkManager::WriteLinkInfo(unsigned __int64 dwLinkId, CMsg* pOut)
{
    if ( !pOut )
        return;

    const DWORD dwNow = GetTickCount();
    PurgeExpired(dwNow);

    std::map<unsigned __int64, SItemLinkEntry>::iterator it = m_mapLinks.find(dwLinkId);
    if ( !ItemLinkCommon::Enabled || it == m_mapLinks.end() ||
         dwNow - it->second.dwCreatedTick >= ItemLinkCommon::LinkTtlMs )
    {
        if ( it != m_mapLinks.end() )
            m_mapLinks.erase(it);
        BYTE byFound = 0;
        pOut->WriteBytes(&byFound, 1);
        pOut->WriteBytes(&dwLinkId, sizeof(dwLinkId));
        return;
    }

    BYTE byFound = 1;
    WORD wSize = static_cast<WORD>(it->second.vecData.size());
    pOut->WriteBytes(&byFound, 1);
    pOut->WriteBytes(&dwLinkId, sizeof(dwLinkId));
    pOut->WriteBytes(&wSize, 2);
    if ( wSize > 0 )
        pOut->WriteBytes(&it->second.vecData[0], wSize);
}

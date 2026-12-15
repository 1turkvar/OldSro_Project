#pragma once

#include <windows.h>
#include <deque>
#include <map>
#include <vector>

class CGObjPC;
class CMsg;

struct SItemLinkEntry
{
    unsigned __int64  dwLinkId;
    BYTE              bySlot;
    DWORD             dwOwnerGameId;
    DWORD             dwRefItemId;
    DWORD             dwCreatedTick;
    std::vector<BYTE> vecData;
};

// In-memory snapshot cache for chat Item Linking on SR_GameServer.
// Snapshots store CGItem::WriteToStream(&stream, 1) bytes so subsequent item changes
// (trade, destroy, alchemy) never mutate an already-linked message.
class CItemLinkManager
{
public:
    static CItemLinkManager& Instance();

    bool CreateLink(CGObjPC* pPC, BYTE byArea, BYTE bySlot, DWORD dwRefItemId,
                    unsigned __int64& outLinkId, BYTE& outFailReason);
    bool OwnsLink(CGObjPC* pc, unsigned __int64 serial, DWORD ref);
    void WriteLinkInfo(unsigned __int64 dwLinkId, CMsg* pOut);

private:
    CItemLinkManager();
    CItemLinkManager(const CItemLinkManager&);
    CItemLinkManager& operator=(const CItemLinkManager&);

    void PurgeExpired(DWORD dwNow);

    std::map<unsigned __int64, SItemLinkEntry>        m_mapLinks;
    std::deque<unsigned __int64>                      m_fifoOrder;
    std::map<DWORD, DWORD>                 m_mapLastCreateTick;
};

#pragma once

#include <windows.h>
#include <deque>
#include <map>
#include <vector>

class CGObjPC;
class CMsg;

struct SItemLinkEntry
{
    DWORD             dwLinkId;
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
                    DWORD& outLinkId, BYTE& outFailReason);
    void WriteLinkInfo(DWORD dwLinkId, CMsg* pOut);

private:
    CItemLinkManager();
    CItemLinkManager(const CItemLinkManager&);
    CItemLinkManager& operator=(const CItemLinkManager&);

    void PurgeExpired(DWORD dwNow);

    DWORD                                  m_dwNextLinkId;
    std::map<DWORD, SItemLinkEntry>        m_mapLinks;
    std::deque<DWORD>                      m_fifoOrder;
    std::map<DWORD, DWORD>                 m_mapLastCreateTick;
};

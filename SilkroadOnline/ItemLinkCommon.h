#pragma once

// Shared constants for chat Item Linking (client and SR_GameServer).
// VC++ 2005 SP1 / C++03 compatible: no C++11 features.
namespace ItemLinkCommon
{
    // Rebuild client and SR_GameServer together when toggling this switch.
    const bool Enabled = true;

    enum Opcode
    {
        OpcodeCreateReq = 0x7590,   // C->S: request snapshot linkId for (byArea, bySlot, dwRefItemId)
        OpcodeCreateAck = 0xB590,   // S->C: result (1=ok + dwLinkId, 2=fail + byReason)
        OpcodeInfoReq   = 0x7591,   // C->S: request item snapshot by dwLinkId
        OpcodeInfoAck   = 0xB591    // S->C: result (1=ok + dwLinkId + snapshot data, 0=not found/expired)
    };

    enum Limits
    {
        MaxLinksPerMessage = 3,
        MaxCachedLinks     = 5000,
        MaxMagParams       = 12,
        MaxDisplayNameLen  = 64
    };

    enum CreateFailReason
    {
        FailDisabled     = 1,
        FailInvalidArea  = 2,
        FailInvalidSlot  = 3,
        FailItemMismatch = 4,
        FailRateLimited  = 5,
        FailCacheFull    = 6
    };

    enum SourceArea
    {
        SourceInventory = 0,
        SourceEquipment = 1
    };

    // Delimiter framing chat item links: <delim><decimal linkId>:<display name><delim>
    const char    TokenDelimiterA = 0x1F;
    const wchar_t TokenDelimiterW = 0x001F;

    const unsigned long LinkTtlMs        = 30UL * 60UL * 1000UL;   // 30 minutes
    const unsigned long CreateCooldownMs = 500UL;                  // per-player min interval
    const unsigned long LinkTextColor    = 0xFFFFD84AUL;           // gold/yellow highlight in chat

    inline bool IsAllowedSourceArea(unsigned char byArea)
    {
        return byArea == SourceInventory || byArea == SourceEquipment;
    }
}

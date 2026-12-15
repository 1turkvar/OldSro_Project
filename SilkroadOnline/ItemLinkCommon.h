#pragma once

// Shared constants for chat Item Linking (client and SR_GameServer).
// VC++ 2005 SP1 / C++03 compatible: no C++11 features.
namespace ItemLinkCommon
{
    // Rebuild client and SR_GameServer together when toggling this switch.
    const bool Enabled = true;

    typedef unsigned __int64 Serial;
    enum Opcode
    {
        OpcodeCreateReq = 0x7505, // DWORD absolute slot, DWORD expected reference
        OpcodeCreateAck = 0xB505, // result, serial or failure reason
        OpcodeChatReq   = 0x7504, // count, serials, normal chat body
        OpcodeChatAck   = 0xB504, // count, snapshots, region chat body
        OpcodeInfoReq   = 0x7591, // OldSro relay fallback: serial
        OpcodeInfoAck   = 0xB591  // found, serial, optional WORD size and snapshot
    };

    template<class Char>
    bool ReadNumber(const Char*& p, const Char* end, Char delimiter, Serial& value)
    {
        value = 0;
        if (p == end || *p < '1' || *p > '9')
            return false;
        while (p < end && *p != delimiter)
        {
            if (*p < '0' || *p > '9' || value > (~Serial(0) - (*p - '0')) / 10)
                return false;
            value = value * 10 + (*p++ - '0');
        }
        if (p == end)
            return false;
        ++p;
        return true;
    }

    enum Limits
    {
        MaxLinksPerMessage = 3,
        MaxCachedLinks     = 5000,
        MaxSnapshotBytes   = 1024,
        MaxChatBytes       = 128,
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

    // Delimiter framing chat item links: <delim><decimal linkId>:<refItemId><delim>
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

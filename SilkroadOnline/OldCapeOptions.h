#pragma once

namespace OldCapeOptions
{
    // Rebuild the game client and GameServer together when changing this setting.
    const bool Enabled = true;
    enum
    {
        EquipSlot = 8,
        ColorCount = 5,
        FirstVoucherId = 3721,
        FirstMaleCapeId = 3726,
        FirstFemaleCapeId = 3731
    };

    inline bool IsVoucherId(unsigned long id)
    {
        return id >= FirstVoucherId && id < FirstVoucherId + ColorCount;
    }
}

#pragma once

namespace ItemChest
{
    enum
    {
        Request = 0x7551,
        Answer = 0xB551,
        List = 1,
        History = 2,
        Claim = 3,
        Purchase = 4,
        Gift = 10,
        GiftAll = 11,
        EventReward = 12,
        Box = 5,
        Receipts = 6,
        ClaimAll = 7,
        BoxRows = 60,
        BoxRowBytes = 13+1+11+33,
        PurchaseKeyBytes = 16,
        MaxRows = 8,
        MaxHistoryPage = 125,
        RowBytes = 13
    };
}

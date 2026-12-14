#include "ClientLog.h"
#include "Data/CShopItemStockQuantity.h"

#include "gfx/gfxmainframe/StringProcessW.h"
#include "BSLib/PoolStl.h"          // LWString
#include "Data/RefShopLookups.h"

// 0x986DD0
CShopItemStockQuantity::CShopItemStockQuantity()
{
}

// 0x986DE0
CShopItemStockQuantity::~CShopItemStockQuantity()
{
}

// 0x986E20
WORD CShopItemStockQuantity::Parse(CStringProcessW* pLine, STRING_SEPARATORS_W* pSeparators,
        const char* path, DWORD row, bool& valid)
{
    valid = false;
    LWString strToken;

    m_Data.nID = pLine->ReadInt(NULL, true);

    pLine->ReadToken(&strToken, pSeparators, true, false);
    {
        CRefShopGroupData* ref = g_GlobalDataManager.FindShopGroupByName(strToken);
        if (!ref)
        {
            ClientLog_Write(CLOG_ERR, "SHOP", "file=%s row=%u missing=RefShopGroup key=%ls",
                            path, row, strToken.c_str());
            return 0;
        }
        m_Data.wGroupID = ref->GetData()->wGroupID;
    }

    pLine->ReadToken(&strToken, pSeparators, true, false);
    {
        CRefPackageItemData* ref = g_GlobalDataManager.FindPackageByName(strToken);
        if (!ref)
        {
            ClientLog_Write(CLOG_ERR, "SHOP", "file=%s row=%u missing=RefPackageItem key=%ls",
                            path, row, strToken.c_str());
            return 0;
        }
        m_Data.nPackageID = ref->GetData()->nID;
    }

    m_Data.wQuantity = (WORD)pLine->ReadInt(NULL, true);

    valid = true;
    return m_Data.wGroupID;
}

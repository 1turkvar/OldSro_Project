#include "ClientLog.h"
#include "Data/CRefRewardPolicyToSellScrapItem.h"

#include "gfx/gfxmainframe/StringProcessW.h"
#include "RefDataString.h"
#include "Data/RefShopLookups.h"

// 0x982300
CRefRewardPolicyToSellScrapItem::CRefRewardPolicyToSellScrapItem()
{
}

// 0x9822E0
CRefRewardPolicyToSellScrapItem::~CRefRewardPolicyToSellScrapItem()
{
}

// 0x982150
int CRefRewardPolicyToSellScrapItem::Parse(CStringProcessW* pLine, STRING_SEPARATORS_W* pSeparators,
        const char* path, DWORD row, bool& valid)
{
    valid = false;
    LWString strToken;

    m_Data.nID = pLine->ReadInt(NULL, true);

    pLine->ReadToken(&strToken, pSeparators, true, false);
    // quirk: this "SellScrap" record resolves its code name against the PACKAGE map (0x926880),
    // not an item map.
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

    m_Data.byType = (BYTE)pLine->ReadInt(NULL, true);
    m_Data.nValue = pLine->ReadInt(NULL, true);

    for (int i = 0; i < 4; ++i)
    {
        m_Data.anParam[i] = pLine->ReadInt(NULL, true);
        pLine->ReadToken(&strToken, pSeparators, true, false);
        SetRefDataString(&m_Data.astrParamDesc[i], strToken.c_str(), REFDATA_FOLDER_NONE);
    }

    valid = true;
    return m_Data.nPackageID;
}

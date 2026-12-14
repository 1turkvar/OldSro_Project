#include "ClientLog.h"
#include "Data/CRefConditionToSellPackageItem.h"

#include "gfx/gfxmainframe/StringProcessW.h"
#include "RefDataString.h"
#include "Data/RefShopLookups.h"

// 0x980460: vftable only; the four astrParamDesc default-construct, scalars stay uninitialised.
CRefConditionToSellPackageItem::CRefConditionToSellPackageItem()
{
}

// 0x980440
CRefConditionToSellPackageItem::~CRefConditionToSellPackageItem()
{
}

// 0x9802B0
int CRefConditionToSellPackageItem::Parse(CStringProcessW* pLine, STRING_SEPARATORS_W* pSeparators,
        const char* path, DWORD row, bool& valid)
{
    valid = false;
    LWString strToken;

    m_Data.nID = pLine->ReadInt(NULL, true);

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

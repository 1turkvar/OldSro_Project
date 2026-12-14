#include "ClientLog.h"
#include "Data/CRefScrapOfPackageItemData.h"

#include <string.h>                 // memset

#include "gfx/gfxmainframe/StringProcessW.h"
#include "Data/RefShopLookups.h"

// 0x982410: vftable, strText default-constructs empty, the 12-entry __int64 array is zeroed. Every
// other scalar is left uninitialised, matching the original ctor.
CRefScrapOfPackageItemData::CRefScrapOfPackageItemData()
{
    memset(m_Data.allV, 0, sizeof(m_Data.allV));
}

// 0x9823C0: strText destructs inline.
CRefScrapOfPackageItemData::~CRefScrapOfPackageItemData()
{
}

// 0x9824E0
int CRefScrapOfPackageItemData::Parse(CStringProcessW* pLine, STRING_SEPARATORS_W* pSeparators,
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

    pLine->ReadToken(&strToken, pSeparators, true, false);
    SObjectDefinition* pItem = g_GlobalDataManager.FindObjectRecordByCodeName(strToken);
    if (!pItem)
    {
        ClientLog_Write(CLOG_ERR, "SHOP", "file=%s row=%u missing=RefObjCommon key=%ls",
                        path, row, strToken.c_str());
        return 0;
    }
    m_Data.nScrapItemID = pItem->dwID;

    m_Data.byField = (BYTE)pLine->ReadInt(NULL, true);
    m_Data.llA = pLine->ReadInt64(NULL, true);
    m_Data.nB = pLine->ReadInt(NULL, true);
    m_Data.byC = (BYTE)pLine->ReadInt(NULL, true);

    for (int i = 0; i < 12; ++i)
        m_Data.allV[i] = pLine->ReadInt64(NULL, true);

    pLine->ReadInt(NULL, true);     // one more numeric column, read and discarded

    pLine->ReadToken(&strToken, pSeparators, true, false);
    if (strToken != L"xxx")         // "xxx" means empty -> leave strText untouched
        m_Data.strText = strToken;

    valid = true;
    return m_Data.nScrapItemID;
}

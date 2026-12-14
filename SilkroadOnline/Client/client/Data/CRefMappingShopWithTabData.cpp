#include "ClientLog.h"
#include "Data/CRefMappingShopWithTabData.h"

#include "gfx/gfxmainframe/StringProcessW.h"
#include "BSLib/PoolStl.h"          // LWString
#include "Data/RefShopLookups.h"
#include "Data/CRefShopTabGroupData.h"    // FindShopTabGroupByName

// 0x980840
CRefMappingShopWithTabData::CRefMappingShopWithTabData()
{
}

// 0x980850
CRefMappingShopWithTabData::~CRefMappingShopWithTabData()
{
}

// 0x980860
SRefMappingShopWithTabData* CRefMappingShopWithTabData::GetData()
{
    return &m_Data;
}

// 0x980890
int CRefMappingShopWithTabData::Parse(CStringProcessW* pLine, STRING_SEPARATORS_W* pSeparators,
        const char* path, DWORD row, bool& valid)
{
    valid = false;
    LWString strToken;

    m_Data.nID = pLine->ReadInt(NULL, true);

    pLine->ReadToken(&strToken, pSeparators, true, false);
    {
        CRefShopdata* ref = g_GlobalDataManager.FindShopByName(strToken);
        if (!ref)
        {
            ClientLog_Write(CLOG_ERR, "SHOP", "file=%s row=%u missing=RefShop key=%ls",
                            path, row, strToken.c_str());
            return 0;
        }
        m_Data.nShopID = ref->GetData()->nID;
    }

    pLine->ReadToken(&strToken, pSeparators, true, false);
    {
        CRefShopTabGroupData* ref = g_GlobalDataManager.FindShopTabGroupByName(strToken);
        if (!ref)
        {
            ClientLog_Write(CLOG_ERR, "SHOP", "file=%s row=%u missing=RefShopTabGroup key=%ls",
                            path, row, strToken.c_str());
            return 0;
        }
        m_Data.nTabID = ref->GetData()->nID;
    }

    valid = true;
    return m_Data.nShopID;
}

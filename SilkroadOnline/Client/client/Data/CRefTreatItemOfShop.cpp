#include "ClientLog.h"
#include "Data/CRefTreatItemOfShop.h"

#include "gfx/gfxmainframe/StringProcessW.h"
#include "RefDataString.h"
#include "Data/RefShopLookups.h"

// 0x986940
CRefTreatItemOfShop::CRefTreatItemOfShop()
{
}

// 0x986920
CRefTreatItemOfShop::~CRefTreatItemOfShop()
{
}

// 0x986700
int CRefTreatItemOfShop::Parse(CStringProcessW* pLine, STRING_SEPARATORS_W* pSeparators,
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

    for (int i = 0; i < 5; ++i)
        m_Data.abyCond[i] = (BYTE)pLine->ReadInt(NULL, true);

    pLine->ReadToken(&strToken, pSeparators, true, false);
    {
        SObjectDefinition* ref = g_GlobalDataManager.FindObjectRecordByCodeName(strToken);
        if (!ref)
        {
            ClientLog_Write(CLOG_ERR, "SHOP", "file=%s row=%u missing=RefObjCommon key=%ls",
                            path, row, strToken.c_str());
            return 0;
        }
        m_Data.nItemID = ref->dwID;
    }

    m_Data.byFlag = (BYTE)pLine->ReadInt(NULL, true);
    m_Data.nValue = pLine->ReadInt(NULL, true);

    for (int i = 0; i < 4; ++i)
    {
        m_Data.anParam[i] = pLine->ReadInt(NULL, true);
        pLine->ReadToken(&strToken, pSeparators, true, false);
        SetRefDataString(&m_Data.astrParamDesc[i], strToken.c_str(), REFDATA_FOLDER_NONE);
    }

    valid = true;
    return m_Data.nItemID;
}

#include "ClientLog.h"
#include "Data/CRefAccessPermissionOfShop.h"

#include "gfx/gfxmainframe/StringProcessW.h"
#include "RefDataString.h"
#include "Data/RefShopLookups.h"

// 0x97FFE0: vftable only; the four astrParamDesc default-construct. Scalar fields are left
// uninitialised, matching the original ctor.
CRefAccessPermissionOfShop::CRefAccessPermissionOfShop()
{
}

// 0x97FFC0: the four astrParamDesc destruct inline.
CRefAccessPermissionOfShop::~CRefAccessPermissionOfShop()
{
}

// 0x97FE30
int CRefAccessPermissionOfShop::Parse(CStringProcessW* pLine, STRING_SEPARATORS_W* pSeparators,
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

    m_Data.byType = (BYTE)pLine->ReadInt(NULL, true);
    m_Data.nValue = pLine->ReadInt(NULL, true);

    for (int i = 0; i < 4; ++i)
    {
        m_Data.anParam[i] = pLine->ReadInt(NULL, true);
        pLine->ReadToken(&strToken, pSeparators, true, false);
        SetRefDataString(&m_Data.astrParamDesc[i], strToken.c_str(), REFDATA_FOLDER_NONE);
    }

    valid = true;
    return m_Data.nShopID;
}

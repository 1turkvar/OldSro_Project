#include "ClientLog.h"
#include "Data/CRefShopTabData.h"

#include "gfx/gfxmainframe/StringProcessW.h"
#include "RefDataString.h"
#include "Data/RefShopLookups.h"
#include "EngineCommon/MemPoolManager.h"    // MemCacheAlloc / MemCacheFree
#include <new>                              // placement new
#include "CSOPackageItem.h"

// 0x985960: vftable; both code-name strings default-construct empty; the goods vector is sized to
// 240 NULL slots (the original follows resize with a redundant explicit zero-fill, dropped here).
CRefShopTabData::CRefShopTabData()
{
    m_Data.vecGoods.resize(240, NULL);
}

// 0x9857F0: delete every goods item still present, then release the vector buffer; the two strings
// destruct inline afterwards.
CRefShopTabData::~CRefShopTabData()
{
    for (size_t i = 0; i < m_Data.vecGoods.size(); ++i)
    {
        CSOPackageItem* pItem = m_Data.vecGoods[i];
        if (pItem)
        {
            // The deleting destructor (slot 2, flags 1): ~CSOPackageItem, then MemCacheFree.
            pItem->~CSOPackageItem();
            MemCacheFree(pItem);
        }
    }
    m_Data.vecGoods.clear();
}

// 0x985A30
SRefShopTabData* CRefShopTabData::GetData()
{
    return &m_Data;
}

// 0x985060
int CRefShopTabData::Parse(CStringProcessW* pLine, STRING_SEPARATORS_W* pSeparators,
        const char* path, DWORD row, bool& valid)
{
    valid = false;
    LWString strToken;

    m_Data.nService = pLine->ReadInt(NULL, true);
    m_Data.nID = pLine->ReadInt(NULL, true);

    pLine->ReadToken(&strToken, pSeparators, true, false);
    SetRefDataString(&m_Data.strCodeName, strToken.c_str(), REFDATA_FOLDER_NONE);

    pLine->ReadToken(&strToken, pSeparators, true, false);
    {
        CRefShopTabGroupData* ref = g_GlobalDataManager.FindShopTabGroupByName(strToken);
        if (!ref)
        {
            ClientLog_Write(CLOG_ERR, "SHOP", "file=%s row=%u missing=RefShopTabGroup key=%ls",
                            path, row, strToken.c_str());
            return 0;
        }
        m_Data.nRefTabID = ref->GetData()->nID;
    }

    pLine->ReadToken(&strToken, pSeparators, true, false);
    SetRefDataString(&m_Data.strNameStrID, strToken.c_str(), REFDATA_FOLDER_NONE);

    valid = true;
    return m_Data.nID;
}

// 0x985590
void CRefShopTabData::SetGoodsSlot(CRefPackageItemData* pPackage, BYTE bySlot)
{
    if (!pPackage || bySlot >= m_Data.vecGoods.size())
        return;
    void* pBlock = MemCacheAlloc(sizeof(CSOPackageItem));
    CSOPackageItem* pItem = pBlock ? new (pBlock) CSOPackageItem : NULL;

    if (!pItem)
        return;
    pItem->SelectPackage((DWORD)pPackage->GetData()->nID);
    pItem->BuildItems();

    CSOPackageItem* old = m_Data.vecGoods[bySlot];
    if (old)
    {
        old->~CSOPackageItem();
        MemCacheFree(old);
    }
    m_Data.vecGoods[bySlot] = pItem;
}

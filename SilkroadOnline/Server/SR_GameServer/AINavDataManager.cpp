#include <memory>
#include "SR_GameServer/AINavDataManager.h"

#include <stdlib.h>
#include <strsafe.h>

#include "BSLib/BSDebug.h"
#include "ServerFramework/ServerDataExtern.h"   // LogPrintf
#include "BSLib/Util/FStream.h"
#include "SR_GameServer/WorldLayerObjContainer.h"
#include "SR_GameServer/RefBlock.h"

CAINavDataManager g_AINavDataManager;

namespace
{

// An item of a SimpleDungeonData row (12 bytes; the rows are allocated as arrays of it).
struct SIMPLE_DUNGEON_CELL
{
    DWORD   adw[3];
};

// sub_555F20 (entry in eax): the entry goes into the data 0xCD7DF0; a region that already has
// one asserts and the entry is not inserted.
bool MapData_Insert(MAP_DATA_ENTRY* pEntry)
{
    return g_mapMapData.insert(MapDataMap::value_type(pEntry->wRegionID, pEntry)).second;
}

} // namespace

// ---------------------------------------------------------------------------------------------
// The entries of the data 0xCD7DF0 (Map.h)

MAP_DATA_ENTRY::MAP_DATA_ENTRY()
{
    wRegionID = 0;
}

MAP_DATA_ITEM* MAP_DATA_ENTRY::SetItem(DWORD dwIndex, DWORD dwCount, BYTE* pBuffer)
{
    if (vecItem[dwIndex])
    {
        if (vecItem[dwIndex])
            BSAssertFail();
        return NULL;
    }
    MAP_DATA_ITEM* pItem = new MAP_DATA_ITEM;
    pItem->dw00 = 0;
    pItem->pBuffer = NULL;
    pItem->dw00 = dwCount;
    pItem->pBuffer = pBuffer;
    vecItem[dwIndex] = pItem;
    return pItem;
}

// ---------------------------------------------------------------------------------------------
// CAINavDataManager

CAINavDataManager::CAINavDataManager()
{
}

CAINavDataManager::~CAINavDataManager()
{
    Release();
}

void CAINavDataManager::Release()
{
    for (RefDungeonMap::iterator it = m_mapDungeon.begin(); it != m_mapDungeon.end(); ++it)
    {
        CRefDungeon* pDungeon = it->second;
        pDungeon->Release();
        delete pDungeon;
    }
    m_mapDungeon.clear();
}

BYTE CAINavDataManager::LoadNavData()
{
    char szDir[0x104];
    char szPattern[0x104];
    char szPath[0x104];
    WIN32_FIND_DATAA findData;
    GetCurrentDirectoryA(0x104, szDir);
    _makepath_s(szDir, 0x104, NULL, szDir, "DATA\\navmesh", NULL);
    _makepath_s(szPattern, 0x104, NULL, szDir, "AINavData*.*", NULL);
    HANDLE hFind = FindFirstFileA(szPattern, &findData);
    if (hFind == INVALID_HANDLE_VALUE)
    {
        LogPrintf(0x1000000, "There are no AI_NAVIGATION data files..");
        return 1;
    }
    do
    {
        _makepath_s(szPath, 0x104, NULL, szDir, findData.cFileName, NULL);
        if (!LoadNavDataFile(szPath))
        {
            // BUG(GS-1032): the find handle is not closed on this path.
            LogPrintf(2, "Failed To Load AI_NAVIGATION Data File! [%s]", findData.cFileName);
            return 0;
        }
        LogPrintf(0, "AI_NAVIGATION Data [%s] Loaded", findData.cFileName);
    } while (FindNextFileA(hFind, &findData) == 1);
    FindClose(hFind);
    return 1;
}

BYTE CAINavDataManager::LoadNavDataFile(const char* pszFileName)
{
    CFStream file;
    if (!file.Open(pszFileName))
    {
        LogPrintf(0x2000000, "Load NavData [%s] Failed!!!", pszFileName);
        return 0;
    }
    BYTE byVersion = 0;
    DWORD dwHeader = 0;
    file.Read(&byVersion, 1);
    file.Read(&dwHeader, 4);
    if (byVersion != 1)
    {
        LogPrintf(0x2000000, "AINavData Version is not match!!!");
        file.Close();
        return 0;
    }
    // Not initialised: a read past the end of the file leaves them as they are.
    WORD wRegionID;
    DWORD dwBlockCount;
    file.Read(&wRegionID, 2);
    file.Read(&dwBlockCount, 4);
    CRefDungeon* pDungeon = CreateDungeon(wRegionID, dwBlockCount);
    if (!pDungeon)
    {
        BSAssertFail();
        file.Close();
        LogPrintf(0x2000000, "Create New Dungeon failed!!! file [%s]", pszFileName);
        return 0;
    }
    file >> *pDungeon;
    DWORD dwEnd;
    file.Read(&dwEnd, 4);
    if (dwEnd)
    {
        BSAssertFail();
        file.Close();
        LogPrintf(0x2000000, "Invalid NavDataFile [%s]", pszFileName);
        return 0;
    }
    file.Close();
    return 1;
}

CRefDungeon* CAINavDataManager::CreateDungeon(WORD wRegionID, DWORD dwBlockCount)
{
    if (m_mapDungeon.find(wRegionID) != m_mapDungeon.end())
        return NULL;
    CRefDungeon* pDungeon = new CRefDungeon;
    pDungeon->Create(wRegionID, dwBlockCount);
    m_mapDungeon.insert(RefDungeonMap::value_type(pDungeon->m_wRegionID, pDungeon));
    return pDungeon;
}

CRefDungeon* CAINavDataManager::FindDungeon(WORD wRegionID)
{
    RefDungeonMap::iterator it = m_mapDungeon.find(wRegionID);
    if (it == m_mapDungeon.end())
        return NULL;
    return it->second;
}

BYTE CAINavDataManager::LoadSimpleDungeonData(std::vector<WORD>& vecRegionID)
{
    char szDir[0x104];
    char szFileName[0x104];
    char szPath[0x104];
    GetCurrentDirectoryA(0x104, szDir);
    _makepath_s(szDir, 0x104, NULL, szDir, "DATA\\navmesh", NULL);
    CFStream file;
    BYTE byVersion = 0;
    DWORD dwOffset = 0;
    for (std::vector<WORD>::iterator it = vecRegionID.begin(); it != vecRegionID.end(); ++it)
    {
        MapDataMap::iterator itEntry = g_mapMapData.find(*it);
        if (itEntry != g_mapMapData.end() && itEntry->second)
            continue;

        if (StringCchPrintfA(szFileName, 0x104, "AINavData_%d.DAT", (DWORD)*it))
        {
            BSAssertFail();
            return 0;
        }
        _makepath_s(szPath, 0x104, NULL, szDir, szFileName, NULL);
        if (!file.Open(szPath))
        {
            LogPrintf(2, "Failed!! to Load SimpleDungeonData file [%s]!", szFileName);
            return 0;
        }
        if (file.m_lSize < 5 || file.Read(&byVersion, 1) != 1 || file.Read(&dwOffset, 4) != 1)
            return 0;
        if ((DWORD)file.m_lSize <= dwOffset)
        {
            // Asserts only for an offset at the very end of the file.
            if (!((DWORD)file.m_lSize < dwOffset))
                BSAssertFail();
            LogPrintf(2, "SimpleDungeonData[%s] offset is Invalid!!", szFileName);
            return 0;
        }
        if (file.Seek((long)dwOffset) != 1 || (DWORD)file.m_lSize - dwOffset < 10)
            return 0;
        file.m_nReadPos = dwOffset;

        WORD wRegionID = 0;
        DWORD dwRowCount = 0;
        if (file.Read(&wRegionID, 2) != 1 || file.Read(&dwRowCount, 4) != 1 ||
            dwRowCount > (file.m_lSize - file.m_nReadPos - 4) / sizeof(DWORD))
            return 0;
        if (MapData_Find(wRegionID))
        {
            file.Close();
            continue;
        }
        std::auto_ptr<MAP_DATA_ENTRY> pEntry(new MAP_DATA_ENTRY);
        pEntry->wRegionID = wRegionID;
        pEntry->vecItem.resize(dwRowCount);
        DWORD dwCount = 0;
        for (DWORD i = 0; i < dwRowCount; ++i)
        {
            const size_t remaining = file.m_lSize - file.m_nReadPos;
            if (remaining < 8 || file.Read(&dwCount, 4) != 1 ||
                dwCount > (remaining - 8) / sizeof(SIMPLE_DUNGEON_CELL))
                return 0;
            MAP_DATA_ITEM* row = pEntry->SetItem(i, dwCount, NULL);
            if (!row)
                return 0;
            row->pBuffer = (BYTE*)new SIMPLE_DUNGEON_CELL[dwCount];
            if (dwCount && (!row->pBuffer || file.Read(row->pBuffer, sizeof(SIMPLE_DUNGEON_CELL) * dwCount) != 1))
                return 0;
        }
        DWORD dwEnd = 0;
        if (file.Read(&dwEnd, 4) != 1 || dwEnd)
        {
            LogPrintf(0x2000000, "Invalid SimpleDungeonData File [%s]", szFileName);
            return 0;
        }
        LogPrintf(0, "SimpleDungeonData Data [%s] Loaded", szFileName);
        if (MapData_Insert(pEntry.get()))
            pEntry.release();
        file.Close();
    }
    return 1;
}

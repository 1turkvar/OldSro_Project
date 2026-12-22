#include <memory>
#include <limits.h>
#include "PerfCounter.h"

#include <new>

const char* const g_apszPerfCounterPath[2] =
{
    "\\Processor(_Total)\\% Processor Time",
    "\\Memory\\Committed Bytes",
};

PDH_HQUERY g_hPerfQuery;
std::map<int, PERF_COUNTER*> g_mapPerfCounter;

bool PerfCounter_OpenQuery()
{
    if (g_hPerfQuery)
        return true;
    return PdhOpenQueryA(NULL, 1, &g_hPerfQuery) == ERROR_SUCCESS;
}

void PerfCounter_CloseAll()
{
    if (g_hPerfQuery)
    {
        if (PdhCloseQuery(g_hPerfQuery) != ERROR_SUCCESS)
        {
            OutputDebugStringA("MachineManager: PdhCloseQuery failed.\n");
            return;
        }
        g_hPerfQuery = NULL;
    }
    for (std::map<int, PERF_COUNTER*>::iterator it = g_mapPerfCounter.begin();
         it != g_mapPerfCounter.end(); ++it)
    {
        delete it->second;
    }
    g_mapPerfCounter.clear();
}

typedef PDH_STATUS (WINAPI* PDH_ADD_COUNTER_A)(PDH_HQUERY, LPCSTR, DWORD_PTR, PDH_HCOUNTER*);

static PDH_STATUS PerfCounter_AddEnglish(LPCSTR pszPath, DWORD_PTR dwUserData,
                                         PDH_HCOUNTER* phCounter)
{
    HMODULE hPdh = GetModuleHandleA("pdh.dll");
    PDH_ADD_COUNTER_A pfnAddEnglish =
        hPdh ? (PDH_ADD_COUNTER_A)GetProcAddress(hPdh, "PdhAddEnglishCounterA") : NULL;
    if (pfnAddEnglish)
        return pfnAddEnglish(g_hPerfQuery, pszPath, dwUserData, phCounter);
    return PdhAddCounterA(g_hPerfQuery, pszPath, dwUserData, phCounter);
}

bool PerfCounter_Add(int nIndex)
{
    if (!g_hPerfQuery || nIndex < 0 || nIndex >= (int)ARRAYSIZE(g_apszPerfCounterPath))
        return false;
    if (g_mapPerfCounter.find(nIndex) != g_mapPerfCounter.end())
        return true;
    std::auto_ptr<PERF_COUNTER> counter(new PERF_COUNTER());
    if (!counter.get())
        return false;
    if (!g_mapPerfCounter.insert(std::make_pair(nIndex, counter.get())).second)
        return false;
    if (PerfCounter_AddEnglish(g_apszPerfCounterPath[nIndex], (DWORD_PTR)counter.get(),
                       &counter->hCounter) != ERROR_SUCCESS)
    {
        g_mapPerfCounter.erase(nIndex);
        return false;
    }
    counter.release();
    return true;
}

static LONG PerfCounter_ToLong(LONGLONG llValue)
{
    if (llValue > LONG_MAX)
        return LONG_MAX;
    if (llValue < LONG_MIN)
        return LONG_MIN;
    return (LONG)llValue;
}

void PerfCounter_CollectAll()
{
    if (PdhCollectQueryData(g_hPerfQuery) != ERROR_SUCCESS)
        return;
    for (std::map<int, PERF_COUNTER*>::iterator it = g_mapPerfCounter.begin();
         it != g_mapPerfCounter.end(); ++it)
    {
        PERF_COUNTER* p = it->second;
        PDH_FMT_COUNTERVALUE value;
        if (PdhGetFormattedCounterValue(p->hCounter, PDH_FMT_LARGE, NULL, &value) != ERROR_SUCCESS
            || value.CStatus != ERROR_SUCCESS)
        {
            continue;
        }
        p->lValue = PerfCounter_ToLong(value.largeValue);
        if (PdhGetRawCounterValue(p->hCounter, NULL, &p->aRaw[p->nNext]) != ERROR_SUCCESS)
            continue;
        int nCount = p->nCount + 1;
        if (nCount >= PERF_COUNTER_SAMPLES)
            nCount = PERF_COUNTER_SAMPLES;
        int nNext = (p->nNext + 1) % PERF_COUNTER_SAMPLES;
        p->nCount = nCount;
        p->nNext = nNext;
        if (nCount >= PERF_COUNTER_SAMPLES)
            p->nFirst = nNext;
        PDH_STATISTICS stats;
        if (PdhComputeCounterStatistics(p->hCounter, PDH_FMT_LARGE, p->nFirst, nCount, p->aRaw,
                                        &stats) != ERROR_SUCCESS)
        {
            continue;
        }
        p->lMin = stats.min.CStatus == ERROR_SUCCESS ? PerfCounter_ToLong(stats.min.largeValue) : 0;
        p->lMax = stats.max.CStatus == ERROR_SUCCESS ? PerfCounter_ToLong(stats.max.largeValue) : 0;
        p->lMean = stats.mean.CStatus == ERROR_SUCCESS ? PerfCounter_ToLong(stats.mean.largeValue) : 0;
    }
}

void PerfCounter_GetValues(int nIndex, LONG* plValue, LONG* plMin, LONG* plMax, LONG* plMean)
{
    std::map<int, PERF_COUNTER*>::iterator it = g_mapPerfCounter.find(nIndex);
    if (it == g_mapPerfCounter.end())
        return;
    PERF_COUNTER* p = it->second;
    *plValue = p->lValue;
    *plMin = p->lMin;
    *plMax = p->lMax;
    *plMean = p->lMean;
}

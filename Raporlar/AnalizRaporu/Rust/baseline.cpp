// Isolated VC8 reference workload. No game, file, network or SQL access.
#include <winsock2.h>
#include <windows.h>
#include <psapi.h>
#include <stdio.h>
#include "SilkroadOnline/Server/ServerCommon/LevelLimits.h"
#include "SilkroadOnline/Server/SR_GameServer/GlobalItemLink.h"

int main()
{
    LARGE_INTEGER hz,start,stop;
    if (!QueryPerformanceFrequency(&hz)) return 1;
    unsigned char data[1024];
    for (int i=0;i<1024;++i) data[i]=(unsigned char)(i*31);
    unsigned int sum=0;
    LevelLimits::Profile p;
    p.reference=123;
    for (int pass=0;pass<11;++pass)
    {
        QueryPerformanceCounter(&start);
        for (int i=0;i<100000;++i)
        {
            p.revision=i+1;
            p.value[LevelLimits::China]=1+(i%360);
            if (!p.Valid()) return 2;
            sum+=p.Digest();
        }
        for (int i=0;i<10000;++i)
        {
            const size_t n=1+i%1024;
            std::string encoded=GlobalItemLink::Encode(data,n),decoded;
            if (!GlobalItemLink::Decode(encoded,decoded) || decoded.size()!=n ||
                memcmp(decoded.data(),data,n)!=0) return 3;
            sum+=(unsigned int)encoded.size();
        }
        QueryPerformanceCounter(&stop);
        PROCESS_MEMORY_COUNTERS m;
        if (!GetProcessMemoryInfo(GetCurrentProcess(),&m,sizeof(m))) return 4;
        printf("%d %.3f %lu %08X\n",pass,1000.0*(stop.QuadPart-start.QuadPart)/hz.QuadPart,
               (unsigned long)m.PeakWorkingSetSize,sum);
    }
    return 0;
}

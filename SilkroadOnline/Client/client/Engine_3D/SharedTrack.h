#pragma once
#include <windows.h>
#include "STransform7.h"
#include <string.h>

// Share sampled local keys safely on the game thread without locks or per-thread bloat.
// Worker threads get NULL and fall back directly to SampleTrackKeyframe (zero data races).
namespace SharedTrack
{
    inline DWORD& GameThreadId()
    {
        static DWORD id = 0;
        return id;
    }

    inline bool IsGameThread()
    {
        DWORD& id = GameThreadId();
        const DWORD now = GetCurrentThreadId();
        if (!id)
        {
            InterlockedCompareExchange(reinterpret_cast<volatile LONG*>(&id), (LONG)now, 0);
        }
        return id == now;
    }

    struct Sample
    {
        STransform7 a,b,value;
        float t;
        bool ready;
        bool Read(const STransform7& first, const STransform7& last, float fraction, STransform7& out) const
        {
            if (!ready || t != fraction || memcmp(&a,&first,sizeof(a)) || memcmp(&b,&last,sizeof(b)))
                return false;
            out=value;
            return true;
        }
        void Store(const STransform7& first, const STransform7& last, float fraction, const STransform7& result)
        {
            a=first;
            b=last;
            t=fraction;
            value=result;
            ready=true;
        }
    };

    inline Sample* Group(const void* resource, DWORD time)
    {
        if (!IsGameThread())
            return NULL;
        static Sample groups[256][96];
        unsigned key=(unsigned)((DWORD_PTR)resource >> 4) ^ (time*16777619u);
        return groups[(key*2654435761u)>>24];
    }
}

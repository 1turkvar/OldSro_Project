#pragma once
#include <windows.h>
#include <d3d9.h>
#include "PerformancePanel.h"

namespace PerformancePanel
{
    // Main-thread wall time for update and submission, excluding Present and idle ticks.
    struct CpuClock
    {
        LARGE_INTEGER start;
        LONGLONG ticks;
        void Reset() { start.QuadPart = ticks = 0; cpuGroups.Reset(); }
        void Begin(CpuGroup group = GroupOther)
        {
            if (QueryPerformanceCounter(&start)) cpuGroups.Begin(group, start.QuadPart);
            else Reset();
        }
        void Stop()
        {
            LARGE_INTEGER now;
            if (start.QuadPart && QueryPerformanceCounter(&now) && now.QuadPart >= start.QuadPart)
            {
                ticks += now.QuadPart - start.QuadPart;
                cpuGroups.Stop(now.QuadPart);
            }
            else { cpuGroups.active = false; cpuGroups.failed = true; }
            start.QuadPart = 0;
        }
        double Finish(LONGLONG hz, double* parts = NULL)
        {
            double ms = hz > 0 && ticks > 0 ? ticks * 1000.0 / hz : -1;
            if (parts && ms >= 0 && !cpuGroups.failed)
                for (int i = 0; i < SampleCount; ++i) parts[i] = i < TimedCount ?
                    cpuGroups.ticks[i] * 1000.0 / hz : (double)cpuGroups.ticks[i];
            Reset();
            return ms;
        }
    };

    struct GpuClock
    {
        // The bundled DX90 header predates these enums. Values from toolchain/dxsdk/Include/d3d9types.h.
        enum { Timestamp = 10, Disjoint = 11, Frequency = 12, Capacity = 8 };
        struct Slot
        {
            IDirect3DQuery9 *start, *end, *disjoint, *frequency;
            unsigned period;
            Monitor::Phase phase;
        };
        Slot slots[Capacity];
        unsigned head, pending;
        bool ready, failed, open;

        static void Drop(IDirect3DQuery9*& query)
        {
            if (query)
                query->Release();
            query = NULL;
        }

        void Reset()
        {
            if (open)
                slots[(head + pending) % Capacity].disjoint->Issue(D3DISSUE_END);
            for (unsigned i = 0; i < Capacity; ++i)
            {
                Drop(slots[i].start);
                Drop(slots[i].end);
                Drop(slots[i].frequency);
                Drop(slots[i].disjoint);
            }
            ready = failed = open = false;
            head = pending = 0;
        }

        void Disable()
        {
            Reset();
            failed = true;
        }

        bool Init(IDirect3DDevice9* device)
        {
            if (ready || failed || !device)
                return ready;
            for (unsigned i = 0; i < Capacity; ++i)
            {
                Slot& q = slots[i];
                if (FAILED(device->CreateQuery((D3DQUERYTYPE)Timestamp,&q.start)) ||
                    FAILED(device->CreateQuery((D3DQUERYTYPE)Timestamp,&q.end)) ||
                    FAILED(device->CreateQuery((D3DQUERYTYPE)Disjoint,&q.disjoint)) ||
                    FAILED(device->CreateQuery((D3DQUERYTYPE)Frequency,&q.frequency)))
                {
                    Disable();
                    return false;
                }
            }
            ready = true;
            return true;
        }

        void Begin(unsigned period, Monitor::Phase phase)
        {
            if (!ready || open || pending == Capacity)
                return;
            Slot& q = slots[(head + pending) % Capacity];
            q.period = period;
            q.phase = phase;
            open = SUCCEEDED(q.disjoint->Issue(D3DISSUE_BEGIN));
            if (!open || FAILED(q.frequency->Issue(D3DISSUE_END)) || FAILED(q.start->Issue(D3DISSUE_END)))
                Disable();
        }

        void End()
        {
            if (!open)
                return;
            Slot& q = slots[(head + pending) % Capacity];
            HRESULT stop = q.end->Issue(D3DISSUE_END);
            HRESULT complete = q.disjoint->Issue(D3DISSUE_END);
            open = false;
            if (FAILED(stop) || FAILED(complete))
                Disable();
            else
                ++pending;
        }

        static double Duration(UINT64 start, UINT64 end, UINT64 hz, BOOL disjoint)
        {
            if (disjoint || !hz || end <= start)
                return 0;
            return (double)(end - start) * 1000.0 / (double)hz;
        }

        void Poll(Monitor& meter)
        {
            // FIFO, no flush and no retry until the next frame. If full, skip this frame.
            while (pending)
            {
                Slot& q = slots[head];
                UINT64 start = 0, end = 0, hz = 0;
                BOOL disjoint = TRUE;
                HRESULT hr = q.disjoint->GetData(&disjoint,sizeof(disjoint),0);
                if (hr == S_OK) hr = q.end->GetData(&end,sizeof(end),0);
                if (hr == S_OK) hr = q.start->GetData(&start,sizeof(start),0);
                if (hr == S_OK) hr = q.frequency->GetData(&hz,sizeof(hz),0);
                if (hr == S_FALSE)
                    return;
                if (hr != S_OK)
                {
                    Disable();
                    return;
                }
                meter.AddGpu(q.period,q.phase,Duration(start,end,hz,disjoint));
                head = (head + 1) % Capacity;
                --pending;
            }
        }
    };
}

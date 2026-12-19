#pragma once
#include <windows.h>
#include <d3d9.h>
#include <string.h>

// Phase 21 foundation: double-buffered POD render command snapshot and deferred COM release queue.
// Designed for C++03 / VC++ 2005 SP1. All IDirect3DDevice9 calls stay on one render thread
// (no D3DCREATE_MULTITHREADED). Game thread writes WriteFrame(), swaps on Commit(), and the
// render thread consumes ReadFrame() and drains deferred releases safely before Reset/exit.
namespace RenderSnapshot
{
    enum
    {
        MAX_COMMANDS = 4096,
        MAX_RELEASES = 1024
    };

    enum CmdKind
    {
        CMD_NONE = 0,
        CMD_SKIN_GROUP = 1,
        CMD_SKIN_SINGLE = 2,
        CMD_STATIC_MESH = 3,
        CMD_DYNAMIC_MESH = 4,
        CMD_WORLD_LABEL = 5,
        CMD_UI_QUAD = 6
    };

    struct DrawCmd
    {
        DWORD kind;
        DWORD sortKey;
        DWORD branchKey;
        DWORD flags;
        const void* owner;
        const void* resource;
        float world[16];
    };

    struct Frame
    {
        DWORD frameId;
        unsigned commandCount;
        unsigned releaseCount;
        unsigned droppedCommands;
        unsigned droppedReleases;
        DrawCmd commands[MAX_COMMANDS];
        IUnknown* releases[MAX_RELEASES];

        void Clear(DWORD id)
        {
            frameId = id;
            commandCount = 0;
            releaseCount = 0;
            droppedCommands = 0;
            droppedReleases = 0;
        }

        bool PushCommand(const DrawCmd& cmd)
        {
            if (commandCount >= MAX_COMMANDS)
            {
                ++droppedCommands;
                return false;
            }
            commands[commandCount++] = cmd;
            return true;
        }

        bool DeferRelease(IUnknown* resource)
        {
            if (!resource)
                return false;
            if (releaseCount >= MAX_RELEASES)
            {
                ++droppedReleases;
                return false;
            }
            releases[releaseCount++] = resource;
            return true;
        }

        void DrainReleases()
        {
            for (unsigned i = 0; i < releaseCount; ++i)
            {
                if (releases[i])
                {
                    releases[i]->Release();
                    releases[i] = NULL;
                }
            }
            releaseCount = 0;
        }

        unsigned CountKind(DWORD kind) const
        {
            unsigned total = 0;
            for (unsigned i = 0; i < commandCount; ++i)
            {
                if (commands[i].kind == kind)
                    ++total;
            }
            return total;
        }

        // Stable sort for a contiguous command range of the same kind by sortKey.
        // Never use on CMD_UI_QUAD or CMD_WORLD_LABEL where painter order matters.
        void SortRangeByKey(unsigned begin, unsigned end)
        {
            if (end > commandCount)
                end = commandCount;
            for (unsigned i = begin + 1; i < end; ++i)
            {
                DrawCmd key = commands[i];
                unsigned j = i;
                while (j > begin && commands[j - 1].sortKey > key.sortKey)
                {
                    commands[j] = commands[j - 1];
                    --j;
                }
                commands[j] = key;
            }
        }
    };

    struct DoubleBuffer
    {
        Frame frames[2];
        volatile LONG writeIndex;
        DWORD nextFrameId;
        bool initialized;

        void Init()
        {
            writeIndex = 0;
            nextFrameId = 1;
            frames[0].Clear(0);
            frames[1].Clear(0);
            initialized = true;
        }

        Frame& WriteFrame()
        {
            return frames[writeIndex & 1];
        }

        const Frame& ReadFrame() const
        {
            return frames[(writeIndex ^ 1) & 1];
        }

        Frame& ReadFrameMutable()
        {
            return frames[(writeIndex ^ 1) & 1];
        }

        void BeginWrite()
        {
            if (!initialized)
                Init();
            WriteFrame().Clear(nextFrameId++);
        }

        void Swap()
        {
            InterlockedExchange(&writeIndex, (writeIndex ^ 1) & 1);
        }

        void DrainAllReleases()
        {
            frames[0].DrainReleases();
            frames[1].DrainReleases();
        }
    };

    inline DoubleBuffer& Current()
    {
        static DoubleBuffer instance;
        if (!instance.initialized)
            instance.Init();
        return instance;
    }
}

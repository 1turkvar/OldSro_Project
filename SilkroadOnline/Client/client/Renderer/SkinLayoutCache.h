#pragma once
#include <windows.h>

// Render thread owns entries. Pool teardown / rebuild can invalidate from
// another thread. A generation collision only evicts unrelated entries.
namespace SkinLayoutCache
{
    inline volatile LONG* Generation(const void* p)
    {
        static volatile LONG versions[32768] = {0};
        return &versions[(((DWORD_PTR)p >> 4) * 2654435761u >> 17) & 32767];
    }

    inline void Invalidate(const void* p)
    {
        InterlockedIncrement(Generation(p));
    }

    struct Key
    {
        DWORD_PTR a, b, resource;
        LONG left, right, source;
        int variant, set, count;

        void Init(const void* x, const void* y, const void* res, int lod, int materialSet, int slots)
        {
            a = (DWORD_PTR)x;
            b = (DWORD_PTR)y;
            if (a > b) { DWORD_PTR tmp = a; a = b; b = tmp; }
            resource = (DWORD_PTR)res;
            left = *Generation((const void*)a);
            right = *Generation((const void*)b);
            source = *Generation(res);
            variant = lod;
            set = materialSet;
            count = slots;
        }
    };

    struct Entry
    {
        Key key;
        bool equal;
    };

    struct Material
    {
        DWORD flags;
        bool valid, eligible;
    };

    struct Cache
    {
        Entry pairs[8192];
        Material materials[256];
        unsigned hits, misses, bypass, materialHits, materialMisses;

        bool Lookup(const Key& k, Entry*& slot)
        {
            unsigned hash = (unsigned)((k.a >> 4) * 31u + (k.b >> 4));
            slot = &pairs[(hash * 2654435761u) >> 19];
            const Key& old = slot->key;
            if (old.a == k.a && old.b == k.b && old.resource == k.resource &&
                old.left == k.left && old.right == k.right && old.source == k.source &&
                old.variant == k.variant && old.set == k.set && old.count == k.count)
            {
                ++hits;
                return true;
            }
            ++misses;
            return false;
        }

        bool LookupMaterial(DWORD flags, Material*& slot)
        {
            slot = &materials[(flags * 2654435761u) >> 24];
            if (slot->valid && slot->flags == flags)
            {
                ++materialHits;
                return true;
            }
            ++materialMisses;
            return false;
        }
    };

    inline Cache& Get()
    {
        static Cache cache;
        return cache;
    }
}

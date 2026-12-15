#pragma once

namespace CrowdRender
{
    // Existing LOD levels 0..4. A level transition always starts with a fresh pose.
    inline int SkipLimit(int level)
    {
        return level >= 4 ? 2 : level >= 2 ? 1 : 0;
    }

    inline bool SkipPose(int& skipped, int limit, unsigned elapsed)
    {
        if (elapsed && elapsed <= 25 && skipped < limit && (skipped + 2) * elapsed <= 60)
        {
            ++skipped;
            return true;
        }
        skipped = 0;
        return false;
    }

    enum { BonesPerBlock = 16 };
    struct Key
    {
        const void* resource;
        int material, variant;
        bool operator==(const Key& other) const
        {
            return resource == other.resource && material == other.material && variant == other.variant;
        }
    };

    // Only move repeated keys that can form a batch, keeping their original order.
    enum { Window = 32 };
    inline bool Group(const Key* keys, unsigned count, unsigned* order)
    {
        if (count < 4 || count > Window)
            return false;
        bool taken[Window] = {false};
        unsigned next = 0;
        bool changed = false;
        for (unsigned i = 0; i < count; ++i)
        {
            if (taken[i])
                continue;
            order[next++] = i;
            unsigned start = next;
            for (unsigned j = i + 1; j < count; ++j)
                if (!taken[j] && keys[i] == keys[j])
                    order[next++] = j;
            if (next - start < 2)
                next = start;
            else
                for (unsigned k = start; k < next; ++k)
                {
                    taken[order[k]] = true;
                    if (order[k] != k)
                        changed = true;
                }
        }
        return changed;
    }
    inline void PackBone(float* dst, const float* matrix)
    {
        for (int column = 0; column < 3; ++column)
            for (int row = 0; row < 4; ++row)
                dst[column * 4 + row] = matrix[row * 4 + column];
    }
}

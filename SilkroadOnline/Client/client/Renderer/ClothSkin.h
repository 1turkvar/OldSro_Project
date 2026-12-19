#pragma once
#include <d3d9.h>
struct SCRTGeometryBatchElem;

namespace ClothSkin
{
    // Same two-influence stream as CObjRendererVS::TECHNIQUE_SKINNED.
    struct Vertex
    {
        float pos[3], weight;
        DWORD slots;
        float normal[3], uv[2];
    };
    C_ASSERT(sizeof(Vertex)==40);

    struct Palette
    {
        enum { Capacity = 75 };
        BYTE remap[256], bones[Capacity];
        unsigned count;

        unsigned Slot(BYTE bone)
        {
            if (remap[bone]) return remap[bone];
            if (bone == 255 || count == Capacity) return 0;
            bones[count++] = bone;
            return remap[bone] = (BYTE)count;
        }

        bool Encode(Vertex& vertex, BYTE first, BYTE second, float weight)
        {
            if (!(weight >= 0 && weight <= 1) || (second == 255 && weight != 1)) return false;
            unsigned x = Slot(first);
            unsigned y = second == 255 ? x : Slot(second);
            if (!x || !y) return false;
            vertex.slots = x | (y << 8);
            vertex.weight = weight;
            return true;
        }
    };

    bool Bind(SCRTGeometryBatchElem* batch);
    void Restore(SCRTGeometryBatchElem* batch);
    void Release(SCRTGeometryBatchElem* batch);
    void Reset();
}

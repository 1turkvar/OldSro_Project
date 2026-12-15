#pragma once

class CIEntity;
class CIObject;

// Render-thread only. Flush before leaving an entity traversal or changing the water pass.
namespace SkinQueue
{
    enum { Capacity = 16 };
    // Nonempty ranges are numbered in material order. Beyond the mask, always draw normally.
    struct Coverage
    {
        unsigned bits;
        static unsigned Bit(unsigned ordinal) { return ordinal < 32 ? 1u << ordinal : 0; }
        bool Has(unsigned ordinal) const { return (bits & Bit(ordinal)) != 0; }
        void Mark(unsigned ordinal) { bits |= Bit(ordinal); }
        bool Complete(unsigned ranges) const
        {
            return ranges && ranges <= 32 && bits == (~0u >> (32 - ranges));
        }
    };
    void Before(CIEntity* entity);
    bool Collect(CIObject* object);
    void Flush();
    bool Drawing();
}

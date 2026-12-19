#pragma once

class CIEntity;
class CIObject;

// Render-thread only. Flush before leaving an entity traversal or changing the water pass.
namespace SkinQueue
{
    // One opaque pass. Never carry actors across water, reflection or state barriers.
    enum { Capacity = 1024, ReflectionCapacity = 64 };
    // Nonempty ranges are numbered in material order. Beyond the mask, always draw normally.
    // A material EnvMap runs after the object glow. Both EnvMap callbacks
    // return immediately for the 0x10000 bit set by that active glow.
    inline bool MaskedEnvironment(unsigned kind, bool activeObjectGlow)
    {
        return kind == 2 && activeObjectGlow;
    }

    struct Coverage
    {
        unsigned bits;
        static unsigned Bit(unsigned ordinal) { return ordinal < 32 ? 1u << ordinal : 0; }
        bool Has(unsigned ordinal) const { return (bits & Bit(ordinal)) != 0; }
        void Mark(unsigned ordinal) { bits |= Bit(ordinal); }
        void MarkSlot(unsigned start, unsigned offset)
        {
            if (start < 32 && offset < 32 - start) Mark(start + offset);
        }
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

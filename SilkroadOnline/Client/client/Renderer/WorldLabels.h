#pragma once

namespace WorldLabels
{
    // Valid only for the main pass of one SWorld::Draw. No ownership of entities.
    struct Queue
    {
        enum { Capacity = 2048 };
        struct Item { unsigned id; const void* identity; };
        Item items[Capacity];
        unsigned count;
        bool collecting;

        void Begin(bool enabled)
        {
            count = 0;
            collecting = enabled;
        }
        bool Add(unsigned id, const void* identity, bool reflection)
        {
            if (!collecting || reflection || !id || count == Capacity) return false;
            items[count].id = id;
            items[count++].identity = identity;
            return true;
        }
        unsigned End()
        {
            unsigned n = count;
            Begin(false);
            return n;
        }
    };
    extern Queue queue;
    void ShareGlyphs(bool enabled);
    bool SharingGlyphs();
    void BeginBatch();
    void EndBatch();
    void Flush();

    // Keep world occlusion. Background, shadow and glyphs share Z and must not
    // write each other's depth or inherit a foliage alpha cutoff.
    template<class States> class LabelStates
    {
        States& states;
        DWORD z, write, compare, alpha;
        bool saved;
    public:
        explicit LabelStates(States& s) : states(s)
        {
            saved = SUCCEEDED(s.GetRenderState(D3DRS_ZENABLE, &z)) &&
                    SUCCEEDED(s.GetRenderState(D3DRS_ZWRITEENABLE, &write)) &&
                    SUCCEEDED(s.GetRenderState(D3DRS_ZFUNC, &compare)) &&
                    SUCCEEDED(s.GetRenderState(D3DRS_ALPHATESTENABLE, &alpha));
            if (!saved) return;
            s.SetRenderState(D3DRS_ZENABLE, D3DZB_TRUE);
            s.SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
            s.SetRenderState(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
            s.SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
        }
        ~LabelStates()
        {
            if (!saved) return;
            states.SetRenderState(D3DRS_ZENABLE, z);
            states.SetRenderState(D3DRS_ZWRITEENABLE, write);
            states.SetRenderState(D3DRS_ZFUNC, compare);
            states.SetRenderState(D3DRS_ALPHATESTENABLE, alpha);
        }
    };
}

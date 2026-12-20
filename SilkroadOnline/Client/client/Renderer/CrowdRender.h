#pragma once

namespace CrowdRender
{
    inline bool& On12Active()
    {
        static bool active = false;
        return active;
    }

    enum { CharacterThreshold = 100 };
    inline bool IsCrowded(int characters) { return characters >= CharacterThreshold; }
    // Distance-squared thresholds (world units^2) for crowded detail budget (v3 Step 4).
    enum { NearDetailDistSq = 260 * 260, NameDetailDistSq = 300 * 300 };
    inline bool& DetailBudget()
    {
        static bool enabled = true;
        return enabled;
    }
    inline bool ShouldSkipFarDetails(float distSq, bool crowded)
    {
        return crowded && DetailBudget() && distSq > (float)NearDetailDistSq;
    }
    inline bool ShouldSkipFarNames(float distSq, bool crowded)
    {
        return crowded && DetailBudget() && distSq > (float)NameDetailDistSq;
    }
    struct AdaptiveCullState
    {
        bool active;
        float radius;
        float radiusSq;
        float smoothFps;
        unsigned long lastTick;
        int charCount;
        unsigned culled;
    };
    inline AdaptiveCullState& AdaptiveCull()
    {
        static AdaptiveCullState state = { false, 550.0f, 550.0f * 550.0f, 60.0f, 0, 0, 0 };
        return state;
    }
    inline float MaxRadiusForCount(int characters)
    {
        if (characters >= 550) return 240.0f;
        if (characters >= 400) return 320.0f;
        if (characters >= 250) return 420.0f;
        if (characters >= 120) return 550.0f;
        return 100000.0f;
    }
    inline void UpdateAdaptiveCull(int characters, float currentFps, unsigned long nowMs)
    {
        AdaptiveCullState& s = AdaptiveCull();
        s.charCount = characters;
        s.culled = 0;
        if (!DetailBudget() || characters < 120)
        {
            s.active = false;
            s.radius = 550.0f;
            s.radiusSq = 550.0f * 550.0f;
            s.lastTick = nowMs;
            return;
        }
        if (currentFps > 0.0f)
        {
            if (s.lastTick == 0) s.smoothFps = currentFps;
            else s.smoothFps = s.smoothFps * 0.85f + currentFps * 0.15f;
        }
        const float maxR = MaxRadiusForCount(characters);
        const float minR = 160.0f;
        if (!s.active)
        {
            s.active = true;
            s.radius = maxR;
        }
        if (s.lastTick == 0 || nowMs - s.lastTick >= 250)
        {
            s.lastTick = nowMs;
            if (s.radius > maxR)
                s.radius = maxR;
            if (s.smoothFps < 28.0f)
            {
                const float step = (characters >= 400 || s.smoothFps < 22.0f) ? 35.0f : 20.0f;
                s.radius -= step;
                if (s.radius < minR) s.radius = minR;
            }
            else if (s.smoothFps > 35.0f && s.radius < maxR)
            {
                s.radius += 20.0f;
                if (s.radius > maxR) s.radius = maxR;
            }
        }
        s.radiusSq = s.radius * s.radius;
    }
    inline bool ShouldCullFarActor(float distSq)
    {
        const AdaptiveCullState& s = AdaptiveCull();
        if (!s.active || !DetailBudget())
            return false;
        return distSq > s.radiusSq;
    }
    inline bool AllowClothPhysics(int lodIndex, bool crowded)
    {
        return !(crowded && DetailBudget() && lodIndex >= 1);
    }
    struct PassContext
    {
        bool active;
        float eyeX, eyeY, eyeZ;
        const void* protectedModel;
    };
    inline PassContext& CurrentPass()
    {
        static PassContext ctx = {false, 0.0f, 0.0f, 0.0f, NULL};
        return ctx;
    }
    inline void BeginFarPass(bool active, float x, float y, float z, const void* protectedModel)
    {
        PassContext& ctx = CurrentPass();
        ctx.active = active && DetailBudget();
        ctx.eyeX = x; ctx.eyeY = y; ctx.eyeZ = z;
        ctx.protectedModel = protectedModel;
    }
    inline void EndFarPass()
    {
        CurrentPass().active = false;
        CurrentPass().protectedModel = NULL;
    }
    inline bool SkipFarEffects(const void* model, float x, float y, float z)
    {
        const PassContext& ctx = CurrentPass();
        if (!ctx.active || model == ctx.protectedModel)
            return false;
        const float dx = x - ctx.eyeX;
        const float dy = y - ctx.eyeY;
        const float dz = z - ctx.eyeZ;
        return dx * dx + dy * dy + dz * dz > (float)NearDetailDistSq;
    }
    struct ReflectionStats { unsigned size, rendered, reused; };
    inline ReflectionStats& WaterStats()
    {
        static ReflectionStats stats = {0};
        return stats;
    }

    struct ScopedReflection
    {
        int& counter;
        int saved;
        explicit ScopedReflection(int& users) : counter(users), saved(users) { counter = 0; }
        ~ScopedReflection() { counter = saved; }
    };

    // Existing LOD levels 0..4. A level transition always starts with a fresh pose.
    inline int SkipLimit(int level)
    {
        if (DetailBudget())
            return level >= 4 ? 4 : level >= 3 ? 3 : level >= 2 ? 2 : level >= 1 ? 1 : 0;
        return level >= 4 ? 3 : level >= 3 ? 2 : level >= 2 ? 1 : 0;
    }

    // Negative values encode a one-time phase, never a skipped transition frame.
    // Stagger crowd actors evenly across frames on both D3D9 and D3D9On12 to avoid lockstep CPU spikes.
    inline int InitialSkip(int limit, unsigned id)
    {
        return limit ? -1 - (int)(id % (limit + 1)) : 0;
    }

    inline bool SkipPose(int& skipped, int limit, unsigned elapsed)
    {
        if (skipped < 0)
        {
            skipped = -1 - skipped;
            return false;
        }
        const unsigned maxElapsed = DetailBudget() ? 50u : 33u;
        const unsigned maxSpan = DetailBudget() ? 140u : 100u;
        if (elapsed && elapsed <= maxElapsed && skipped < limit && (skipped + 2) * elapsed <= maxSpan)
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

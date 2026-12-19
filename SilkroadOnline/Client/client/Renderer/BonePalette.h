#pragma once
#include <d3d9.h>
#include <string.h>
#include "CrowdRender.h"
#include <emmintrin.h>

namespace BonePalette
{
    struct Stats
    {
        unsigned shared, uploads, skipped, savedRows;
    };

    inline Stats& Counters()
    {
        static Stats stats = {0};
        return stats;
    }

    // A contiguous valid prefix of vertex constants. Never shared across
    // actors, external render passes, a failed upload or device restoration.
    struct Registers
    {
        enum { MaxBones = 75 };
        float packed[MaxBones * 12];
        unsigned valid;
        Registers() : valid(0) {}

        bool Commit(IDirect3DDevice9* device, UINT base, unsigned count, unsigned first, unsigned end)
        {
            Stats& stats = Counters();
            if (first == end)
            {
                ++stats.skipped;
                stats.savedRows += count * 3;
                return true;
            }
            if (FAILED(device->SetVertexShaderConstantF(base + first * 3, packed + first * 12, (end - first) * 3)))
            {
                valid = 0;
                return false;
            }
            if (valid < count) valid = count;
            ++stats.uploads;
            stats.savedRows += (count - (end - first)) * 3;
            return true;
        }

        bool Upload(IDirect3DDevice9* device, UINT base, const float* data, unsigned count)
        {
            if (!device || !data || !count || count > MaxBones) return false;
            unsigned first = 0, end = count;
            while (first < valid && first < end &&
                   !memcmp(packed + first * 12, data + first * 12, 12 * sizeof(float)))
                ++first;
            while (end > first && end <= valid &&
                   !memcmp(packed + (end-1) * 12, data + (end-1) * 12, 12 * sizeof(float)))
                --end;
            if (end > first)
                memcpy(packed + first * 12, data + first * 12, (end-first) * 12 * sizeof(float));
            return Commit(device, base, count, first, end);
        }
    };

    // Ordinary draws can use different socket arrays and index order.
    // Compare live matrix contents at each destination, never pointer identity.
    struct Actor : Registers
    {
        // Diagnostic reference writer, selected between frames only.
        float original[MaxBones][16];
        // Within one actor's render traversal, socket matrices are immutable:
        // a matching pointer guarantees identical packed columns without reloading/transposing.
        const float* srcPtr[MaxBones];
        const void* lastBoneSet;
        Actor() : lastBoneSet(NULL) {}
        bool SubmitLegacy(IDirect3DDevice9* device, UINT base, const float* const* matrices, unsigned count)
        {
            if (!device || !matrices || count > MaxBones) return false;
            unsigned first = count, end = count;
            for (unsigned i = 0; i < count; ++i)
            {
                if (!matrices[i]) { valid = 0; return false; }
                if (i < valid && !memcmp(original[i], matrices[i], sizeof(original[i])))
                {
                    ++Counters().shared;
                    continue;
                }
                memcpy(original[i], matrices[i], sizeof(original[i]));
                CrowdRender::PackBone(packed + 12*i, matrices[i]);
                if (first == count) first = i;
                end = i+1;
            }
            return Commit(device, base, count, first, end);
        }

        // Keep only the three columns consumed by the skin shader. Compare
        // integer bits so signed zero and NaN payloads survive unchanged.
        static bool HasSIMD()
        {
            static const bool supported = IsProcessorFeaturePresent(PF_XMMI64_INSTRUCTIONS_AVAILABLE) != FALSE;
            return supported;
        }

        static inline bool UpdateSIMD(float* dst, const float* src, bool known)
        {
            __m128 x = _mm_loadu_ps(src), y = _mm_loadu_ps(src + 4);
            __m128 z = _mm_loadu_ps(src + 8), w = _mm_loadu_ps(src + 12);
            _MM_TRANSPOSE4_PS(x, y, z, w);
            if (known)
            {
                __m128 delta = _mm_or_ps(_mm_xor_ps(x, _mm_loadu_ps(dst)),
                                         _mm_xor_ps(y, _mm_loadu_ps(dst + 4)));
                delta = _mm_or_ps(delta, _mm_xor_ps(z, _mm_loadu_ps(dst + 8)));
                __m128i bits;
                memcpy(&bits, &delta, sizeof(bits));
                if (_mm_movemask_epi8(_mm_cmpeq_epi32(bits, _mm_setzero_si128())) == 0xffff)
                    return false;
            }
            _mm_storeu_ps(dst, x);
            _mm_storeu_ps(dst + 4, y);
            _mm_storeu_ps(dst + 8, z);
            return true;
        }

        static bool UpdateScalar(float* dst, const float* src, bool known)
        {
            float rows[12];
            CrowdRender::PackBone(rows, src);
            if (known && !memcmp(dst, rows, sizeof(rows))) return false;
            memcpy(dst, rows, sizeof(rows));
            return true;
        }

        struct Writer
        {
            Actor& actor;
            unsigned first, end, shared;
            const bool simd;

            Writer(Actor& a, unsigned count) : actor(a), first(count), end(count),
                shared(0), simd(HasSIMD()) {}

            void Add(unsigned i, const float* matrix, bool trustPointer = true)
            {
                if (trustPointer && i < actor.valid && actor.srcPtr[i] == matrix)
                {
                    ++shared;
                    return;
                }
                float* dst = actor.packed + 12*i;
                if (simd ? UpdateSIMD(dst, matrix, i < actor.valid) :
                           UpdateScalar(dst, matrix, i < actor.valid))
                {
                    if (first > i) first = i;
                    end = i + 1;
                }
                else ++shared;
                actor.srcPtr[i] = matrix;
            }
            bool Abort()
            {
                // Earlier entries may have changed before a bad socket.
                actor.valid = 0;
                actor.lastBoneSet = NULL;
                return false;
            }
            bool Finish(IDirect3DDevice9* device, UINT base, unsigned count)
            {
                Counters().shared += shared;
                return actor.Commit(device, base, count, first, end);
            }
        };

        bool Submit(IDirect3DDevice9* device, UINT base, const float* const* matrices, unsigned count)
        {
            if (!device || !matrices || count > MaxBones) return false;
            Writer writer(*this, count);
            for (unsigned i = 0; i < count; ++i)
            {
                if (!matrices[i]) return writer.Abort();
                writer.Add(i, matrices[i], false);
            }
            return writer.Finish(device, base, count);
        }
    };
}

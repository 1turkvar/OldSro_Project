#ifndef DYNAMIC_EFFECT_LIGHTS_H
#define DYNAMIC_EFFECT_LIGHTS_H

#include <d3d9.h>
#include <math.h>
#include <string.h>
#include <windows.h>

// Lightweight double-buffered collector for active glowing/additive effects
// (e.g. fire/cold/lightning imbues, skill bursts).
// Write during effect rendering; read next frame for terrain decals and static objects.
namespace DynamicEffectLights
{
    enum
    {
        MAX_RAW_LIGHTS = 128,
        MAX_ACTIVE_LIGHTS = 12
    };

    struct RawLight
    {
        float x, y, z;
        float r, g, b;
        float weight;
        float radius;
    };

    struct ActiveLight
    {
        float x, y, z;
        float r, g, b;
        float radius;
        float intensity;
    };

    struct State
    {
        bool initialized;
        bool enabled;
        bool ultraMode;
        float strength;
        int rawCount;
        int activeCount;
        int prevCount;
        RawLight raw[MAX_RAW_LIGHTS];
        ActiveLight active[MAX_ACTIVE_LIGHTS];
        ActiveLight prev[MAX_ACTIVE_LIGHTS];

        void InitIfNeeded()
        {
            if (initialized)
                return;
            initialized = true;
            enabled = true;
            ultraMode = false;
            strength = 1.0f;
            rawCount = 0;
            activeCount = 0;
            prevCount = 0;
            char path[MAX_PATH];
            DWORD length = GetModuleFileNameA(NULL, path, MAX_PATH);
            if (length && length < MAX_PATH)
            {
                char* slash = strrchr(path, '\\');
                const char suffix[] = "\\Setting\\Graphics.ini";
                if (slash && (slash - path) + sizeof(suffix) <= sizeof(path))
                {
                    memcpy(slash, suffix, sizeof(suffix));
                    enabled = GetPrivateProfileIntA("Graphics", "DynamicLights", 1, path) != 0;
                    int pct = GetPrivateProfileIntA("Graphics", "DynamicLightStrength", 100, path);
                    if (pct < 0) pct = 0;
                    if (pct > 200) pct = 200;
                    strength = pct / 100.0f;
                    if (strength <= 0.001f)
                        enabled = false;
                }
            }
        }

        bool IsActive() const
        {
            return enabled && ultraMode;
        }

        bool IsEnabled()
        {
            InitIfNeeded();
            return enabled;
        }

        void SetEnabled(bool value)
        {
            InitIfNeeded();
            enabled = value;
            if (!enabled)
            {
                rawCount = 0;
                activeCount = 0;
                prevCount = 0;
            }
            char path[MAX_PATH];
            DWORD length = GetModuleFileNameA(NULL, path, MAX_PATH);
            if (length && length < MAX_PATH)
            {
                char* slash = strrchr(path, '\\');
                const char suffix[] = "\\Setting\\Graphics.ini";
                if (slash && (slash - path) + sizeof(suffix) <= sizeof(path))
                {
                    *slash = 0;
                    CreateDirectoryA(path, NULL);
                    memcpy(slash, suffix, sizeof(suffix));
                    WritePrivateProfileStringA("Graphics", "DynamicLights", value ? "1" : "0", path);
                }
            }
        }

        void Record(float x, float y, float z, DWORD color, float scale, bool additive)
        {
            if (!additive)
                return;
            InitIfNeeded();
            if (!IsActive())
                return;
            const float a = ((color >> 24) & 0xFF) / 255.0f;
            if (a < 0.08f)
                return;
            const float r = ((color >> 16) & 0xFF) / 255.0f;
            const float g = ((color >> 8) & 0xFF) / 255.0f;
            const float b = (color & 0xFF) / 255.0f;
            const float lum = r * 0.299f + g * 0.587f + b * 0.114f;
            if (lum < 0.12f)
                return;
            if (scale < 0.0f) scale = -scale;
            if (scale > 200.0f) scale = 200.0f;
            const float w = a * lum * (0.6f + scale * 0.05f);
            if (w < 0.05f)
                return;
            const float rad = (scale < 8.0f) ? 45.0f : (scale * 3.8f + 35.0f);
            const float clampedRad = (rad > 140.0f) ? 140.0f : rad;

            // Cluster nearby particles into a single smooth light per imbue/skill burst.
            for (int i = 0; i < rawCount; ++i)
            {
                const float dx = raw[i].x - x;
                const float dy = raw[i].y - y;
                const float dz = raw[i].z - z;
                if (dx * dx + dy * dy + dz * dz < 42.0f * 42.0f)
                {
                    const float newW = raw[i].weight + w;
                    const float inv = (newW > 0.0001f) ? (1.0f / newW) : 0.0f;
                    raw[i].x = (raw[i].x * raw[i].weight + x * w) * inv;
                    raw[i].y = (raw[i].y * raw[i].weight + y * w) * inv;
                    raw[i].z = (raw[i].z * raw[i].weight + z * w) * inv;
                    raw[i].r = (raw[i].r * raw[i].weight + r * w) * inv;
                    raw[i].g = (raw[i].g * raw[i].weight + g * w) * inv;
                    raw[i].b = (raw[i].b * raw[i].weight + b * w) * inv;
                    if (clampedRad > raw[i].radius)
                        raw[i].radius = clampedRad;
                    raw[i].weight = newW;
                    return;
                }
            }
            if (rawCount < MAX_RAW_LIGHTS)
            {
                RawLight& slot = raw[rawCount++];
                slot.x = x;
                slot.y = y;
                slot.z = z;
                slot.r = r;
                slot.g = g;
                slot.b = b;
                slot.weight = w;
                slot.radius = clampedRad;
            }
        }

        void BeginFrame(bool isUltra)
        {
            InitIfNeeded();
            ultraMode = isUltra;
            if (!IsActive())
            {
                rawCount = 0;
                activeCount = 0;
                prevCount = 0;
                return;
            }

            // Save previous active lights for smooth fade/flicker matching.
            prevCount = activeCount;
            for (int i = 0; i < prevCount; ++i)
                prev[i] = active[i];

            // Pick top MAX_ACTIVE_LIGHTS by weight via simple partial selection.
            int picked = 0;
            bool used[MAX_RAW_LIGHTS];
            if (rawCount > 0)
                memset(used, 0, sizeof(used[0]) * rawCount);
            while (picked < MAX_ACTIVE_LIGHTS && picked < rawCount)
            {
                int best = -1;
                float bestW = 0.0f;
                for (int i = 0; i < rawCount; ++i)
                {
                    if (!used[i] && raw[i].weight > bestW)
                    {
                        bestW = raw[i].weight;
                        best = i;
                    }
                }
                if (best < 0)
                    break;
                used[best] = true;
                const RawLight& src = raw[best];
                float targetInt = src.weight * 0.45f;
                if (targetInt > 1.0f) targetInt = 1.0f;
                targetInt *= strength;
                if (targetInt > 1.25f) targetInt = 1.25f;

                float r = src.r;
                float g = src.g;
                float b = src.b;
                // Normalize slightly so faint orange/blue imbues stay rich and vivid.
                float peak = r;
                if (g > peak) peak = g;
                if (b > peak) peak = b;
                if (peak > 0.01f)
                {
                    const float norm = 1.0f / peak;
                    r *= norm;
                    g *= norm;
                    b *= norm;
                }

                // Smooth against previous frame light at same location.
                float smoothInt = targetInt;
                for (int p = 0; p < prevCount; ++p)
                {
                    const float dx = prev[p].x - src.x;
                    const float dy = prev[p].y - src.y;
                    const float dz = prev[p].z - src.z;
                    if (dx * dx + dy * dy + dz * dz < 48.0f * 48.0f)
                    {
                        smoothInt = prev[p].intensity * 0.45f + targetInt * 0.55f;
                        break;
                    }
                }

                ActiveLight& dst = active[picked++];
                dst.x = src.x;
                dst.y = src.y;
                dst.z = src.z;
                dst.r = r;
                dst.g = g;
                dst.b = b;
                dst.radius = src.radius;
                dst.intensity = smoothInt;
            }
            activeCount = picked;
            rawCount = 0;
        }

        bool FindNearest(float x, float y, float z, D3DLIGHT9& outLight, float colorScale) const
        {
            if (!IsActive() || activeCount <= 0)
                return false;
            int best = -1;
            float bestScore = 0.0f;
            for (int i = 0; i < activeCount; ++i)
            {
                const ActiveLight& l = active[i];
                const float dx = l.x - x;
                const float dy = l.y - y;
                const float dz = l.z - z;
                const float distSq = dx * dx + dy * dy + dz * dz;
                const float reach = l.radius * 1.45f;
                if (distSq > reach * reach)
                    continue;
                const float dist = sqrtf(distSq);
                const float falloff = 1.0f - (dist / reach);
                const float score = falloff * l.intensity;
                if (score > bestScore)
                {
                    bestScore = score;
                    best = i;
                }
            }
            if (best < 0 || bestScore < 0.04f)
                return false;
            const ActiveLight& l = active[best];
            memset(&outLight, 0, sizeof(outLight));
            outLight.Type = D3DLIGHT_POINT;
            outLight.Position.x = l.x;
            outLight.Position.y = l.y;
            outLight.Position.z = l.z;
            outLight.Range = l.radius * 1.6f;
            outLight.Attenuation0 = 0.35f;
            outLight.Attenuation1 = 1.6f / (l.radius > 1.0f ? l.radius : 1.0f);
            outLight.Attenuation2 = 0.0f;
            const float gain = l.intensity * colorScale * 0.85f;
            outLight.Ambient.r = l.r * gain;
            outLight.Ambient.g = l.g * gain;
            outLight.Ambient.b = l.b * gain;
            outLight.Ambient.a = 1.0f;
            outLight.Diffuse.r = l.r * l.intensity;
            outLight.Diffuse.g = l.g * l.intensity;
            outLight.Diffuse.b = l.b * l.intensity;
            outLight.Diffuse.a = 1.0f;
            return true;
        }
    };

    inline State& Current()
    {
        static State s_state = { false, false, false, 1.0f, 0, 0, 0 };
        return s_state;
    }
}

#endif

#include "ParticleBatch.h"
#include "CFrustum.h"

namespace
{
    // Keep each drop's nine tiles together so a failed batch can replay whole objects.
    void PackWeather(CWRain* drop, ParticleBatch::Item* items)
    {
        const D3DXMATRIX& yaw = CGWeatherManager::s_matCameraYaw;
        ParticleBatch::Item p = {0};
        p.origin[0] = drop->m_vPos.x;
        p.origin[1] = (drop->m_dwFrameStamp ? drop->m_fStartY : drop->m_vPos.y);
        p.origin[2] = drop->m_vPos.z;
        p.age = drop->m_dwFrameStamp ? (drop->m_dwElapsedTime + 10000) * 0.001f : 0;
        p.velocity[1] = -4.9f;
        p.life = -1;
        p.right[0] = 0.3f * yaw._11;
        p.right[2] = 0.3f * yaw._13;
        p.up[1] = 10;
        p.startColor = p.endColor = 0xffffffff;
        for (int i = 0; i < CWeather::kTileCount; ++i)
        {
            const D3DXVECTOR3& tile = CWeather::s_avTileOffsets[i];
            items[i] = p;
            items[i].origin[0] += tile.x;
            items[i].origin[1] += tile.y;
            items[i].origin[2] += tile.z;
        }
    }

    void PackWeather(CWRainWave* wave, ParticleBatch::Item* p)
    {
        memset(p, 0, sizeof(*p));
        memcpy(p->origin, &wave->m_vPos, sizeof(p->origin));
        p->age = (float)wave->m_dwElapsedTime;
        p->life = 1200;
        p->right[0] = p->up[2] = 2;
        p->endScale = 4;
        p->startColor = 0xffffffff;
        p->endColor = 0x03ffffff;
        p->rect[2] = p->rect[3] = 1;
    }

    template<class T, int Tiles>
    void DrawWeatherList(size_t offset)
    {
        CClassLink<T>* link = CClassLink<T>::IterFirst();
        if (!link)
            return;
        D3DXMATRIX wvp;
        bool gpu = g_World.GetRainTexture(Tiles > 1 ? 0 : 1) && ParticleBatch::Matrix(wvp);
        enum { capacity = SInstanceStream::MAX_ITEMS / Tiles };
        T* owners[capacity];
        ParticleBatch::Item items[capacity * Tiles];
        while (link)
        {
            UINT n = 0;
            for (; link && n < capacity; link = CClassLink<T>::IterNext())
            {
                T* obj = ListOwner(link, offset);
                if (!gpu)
                    obj->Render();
                else if (g_World.FindRegion(NULL)->IntersectsSphere(&obj->m_vPos, 0.0f))
                {
                    owners[n] = obj;
                    PackWeather(obj, items + n * Tiles);
                    ++n;
                }
            }
            if (n && !ParticleBatch::Submit(items, n * Tiles, wvp, Tiles > 1))
            {
                gpu = false;
                for (UINT i = 0; i < n; ++i)
                    owners[i]->Render();
            }
        }
    }
}

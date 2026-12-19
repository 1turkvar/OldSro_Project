// Adjacent world labels may share a run. Preserve primitive order, tint and depth.
namespace
{
    struct SGlyphRun;
    void FlushWorldRun(SGlyphRun& run);
    bool s_inWorldBatch = false;
    bool s_hasWorldViewport = false;
    bool s_hasWorldFog = false;
    D3DVIEWPORT9 s_worldViewport;
    DWORD s_worldFog = 0;
    struct SGlyphRun
    {
        enum { CAPACITY = SInstanceStream::MAX_GLYPHS };
        SInstanceStream::Glyph instances[CAPACITY];
        SGFontChar* glyphs[CAPACITY];
        IDirect3DTexture9* page;
        IDirect3DTexture9* atlas[SInstanceStream::GLYPH_PAGES];
        unsigned count, pages, slot;
        bool shadow;
        float scale;
        DWORD color;
        bool world;

        SGlyphRun(bool drawShadow, float size, DWORD tint, bool deferred = false)
            : page(NULL), count(0), pages(0), slot(0), shadow(drawShadow), scale(size), color(tint), world(deferred) {}

        void AddQuad(SGFontChar* glyph, float x, float y, float right, float bottom, DWORD tint)
        {
            if (count == CAPACITY) Flush();
            glyphs[count] = glyph;
            SInstanceStream::Glyph& item = instances[count++];
            if (!glyph)
            {
                item.SetBox(x, y, right, bottom, tint, g_aGFontQuad_EEDDA8[0].z);
                return;
            }
            item.bounds[0] = x;
            item.bounds[1] = y;
            item.bounds[2] = right;
            item.bounds[3] = bottom;
            item.uv[0] = glyph->uMin;
            item.uv[1] = glyph->vMin;
            item.uv[2] = glyph->uMax;
            item.uv[3] = glyph->vMax;
            item.color = tint;
            item.depth = g_aGFontQuad_EEDDA8[0].z;
            item.page = (float)slot;
        }

        void Append(SGFontChar* glyph, float x, float y)
        {
            float right = x + glyph->tex.GetSlotWidth() * scale;
            float bottom = y + glyph->tex.GetSlotHeight() * scale;
            if (!(right >= 0 && x <= g_fBackBufferWidth && bottom >= 0 && y <= g_fBackBufferHeight))
                return;
            IDirect3DTexture9* texture = glyph->tex.GetTexture();
            if (!texture || count + (shadow ? 2 : 1) > CAPACITY) Flush();
            if (!texture)
            {
                // Missing atlas: isolate the glyph and replay through the original draw.
                if (shadow) AddQuad(glyph, x + 1, y + 1, right + 1, bottom + 1, color & 0xFF000000);
                AddQuad(glyph, x, y, right, bottom, color);
                Flush();
                return;
            }
            unsigned at = 0;
            while (at < pages && atlas[at] != texture) ++at;
            if (at == pages)
            {
                if (pages && (!world || !g_instanceStream.glyphPagesPS || pages == SInstanceStream::GLYPH_PAGES))
                {
                    Flush();
                    at = 0;
                }
                atlas[pages++] = texture;
                page = atlas[0];
            }
            slot = at;
            if (shadow)
                AddQuad(glyph, x + 1, y + 1, right + 1, bottom + 1, color & 0xFF000000);
            AddQuad(glyph, x, y, right, bottom, color);
        }

        bool Submit()
        {
            if (!page || count < 2 || !g_instanceStream.enabled || g_RStateMgr.m_pVertexShader)
                return false;
            IDirect3DDevice9* d = g_RStateMgr.m_pDevice;
            D3DVIEWPORT9 viewport;
            if (s_hasWorldViewport)
                viewport = s_worldViewport;
            else if (FAILED(d->GetViewport(&viewport)))
                return false;
            if (viewport.X || viewport.Y ||
                viewport.Width != g_fBackBufferWidth || viewport.Height != g_fBackBufferHeight ||
                viewport.MinZ != 0 || viewport.MaxZ != 1)
                return false;
            const float z = g_aGFontQuad_EEDDA8[0].z;
            if (!(z >= 0 && z <= 1))
                return false;
            const float mode[4] = { 2.0f / viewport.Width, -2.0f / viewport.Height,
                                    z, 0 };
            g_RStateMgr.SetFVF(kFontFVF);
            g_RStateMgr.SetTexture(0, page);
            g_RStateMgr.SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
            g_RStateMgr.SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            g_RStateMgr.SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            g_RStateMgr.SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
            g_RStateMgr.SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            g_RStateMgr.SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            g_RStateMgr.SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
            g_RStateMgr.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
            DWORD filter = fabs(scale - 1.0f) <= 0.1000000014901161 ? D3DTEXF_POINT : D3DTEXF_LINEAR;
            g_RStateMgr.SetSamplerState(0, D3DSAMP_MINFILTER, filter);
            g_RStateMgr.SetSamplerState(0, D3DSAMP_MAGFILTER, filter);
            g_RStateMgr.FlushRenderStates();
            bool ok = g_instanceStream.DrawGlyphs(d, instances, count, mode, atlas, pages);
            if (!world)
            {
                g_RStateMgr.SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_TFACTOR);
                g_RStateMgr.SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_TFACTOR);
                g_RStateMgr.SetRenderState(D3DRS_TEXTUREFACTOR, color);
            }
            if (ok)
            {
                ++g_RStateMgr.m_nDrawCallCount;
                g_RStateMgr.m_nPrimitiveCount += count * 2;
            }
            return ok;
        }

        void Flush()
        {
            if (!count) return;
            PerformancePanel::SectionScope submitTime(PerformancePanel::NameSubmit);
            if (world) FlushWorldRun(*this);
            else FlushRaw();
        }

        void FlushRaw()
        {
            if (!count)
                return;
            if (!Submit())
            {
                const float saved = g_aGFontQuad_EEDDA8[0].z;
                for (unsigned i = 0; i < count; ++i)
                {
                    const SInstanceStream::Glyph& item = instances[i];
                    for (int j = 0; j < 4; ++j) g_aGFontQuad_EEDDA8[j].z = item.depth;
                    if (!glyphs[i]) DrawFontBox(item.bounds, item.color);
                    else glyphs[i]->Draw(item.bounds[0], item.bounds[1], item.color, false, scale);
                }
                for (int j = 0; j < 4; ++j) g_aGFontQuad_EEDDA8[j].z = saved;
            }
            count = pages = slot = 0;
            page = NULL;
        }
    };
    SGlyphRun sharedLabels(false, 1, 0, true);
    bool sharingLabels = false;
}

void WorldLabels::BeginBatch()
{
    s_inWorldBatch = true;
    s_hasWorldViewport = false;
    s_hasWorldFog = false;
    if (g_RStateMgr.m_pDevice && SUCCEEDED(g_RStateMgr.m_pDevice->GetViewport(&s_worldViewport)))
        s_hasWorldViewport = true;
    if (SUCCEEDED(g_RStateMgr.GetRenderState(D3DRS_FOGENABLE, &s_worldFog)))
        s_hasWorldFog = true;
}

void WorldLabels::EndBatch()
{
    ShareGlyphs(false);
    s_inWorldBatch = false;
    s_hasWorldViewport = false;
    s_hasWorldFog = false;
}

void WorldLabels::ShareGlyphs(bool enabled)
{
    sharingLabels = enabled;
    if (enabled || !sharedLabels.count) return;
    PerformancePanel::CpuScope groupTime(PerformancePanel::GroupNames);
    sharedLabels.Flush();
}

namespace
{
void FlushWorldRun(SGlyphRun& run)
{
    DWORD fog = 0;
    if (s_hasWorldFog)
        fog = s_worldFog;
    else
        g_RStateMgr.GetRenderState(D3DRS_FOGENABLE, &fog);
    if (fog) g_RStateMgr.SetRenderState(D3DRS_FOGENABLE, FALSE);
    g_RStateMgr.SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    g_RStateMgr.SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
    g_RStateMgr.SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
    run.FlushRaw();
    if (fog) g_RStateMgr.SetRenderState(D3DRS_FOGENABLE, fog);
    g_RStateMgr.SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
    g_RStateMgr.SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
    g_RStateMgr.SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
    g_RStateMgr.SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
    g_RStateMgr.SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    g_RStateMgr.SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    g_RStateMgr.SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
}
}

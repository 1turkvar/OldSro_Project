// One text call owns the run. Atlas changes and underlines are ordering barriers.
namespace
{
    struct SGlyphRun
    {
        enum { CAPACITY = 64 };
        SInstanceStream::Glyph instances[CAPACITY];
        SGFontChar* glyphs[CAPACITY];
        IDirect3DTexture9* page;
        unsigned count;
        bool shadow;
        float scale;
        DWORD color;

        SGlyphRun(bool drawShadow, float size, DWORD tint)
            : page(NULL), count(0), shadow(drawShadow), scale(size), color(tint) {}

        void AddQuad(SGFontChar* glyph, float x, float y, float right, float bottom, DWORD tint)
        {
            glyphs[count] = glyph;
            SInstanceStream::Glyph& item = instances[count++];
            item.bounds[0] = x;
            item.bounds[1] = y;
            item.bounds[2] = right;
            item.bounds[3] = bottom;
            item.uv[0] = glyph->uMin;
            item.uv[1] = glyph->vMin;
            item.uv[2] = glyph->uMax;
            item.uv[3] = glyph->vMax;
            item.color = tint;
        }

        void Append(SGFontChar* glyph, float x, float y)
        {
            float right = x + glyph->tex.GetSlotWidth() * scale;
            float bottom = y + glyph->tex.GetSlotHeight() * scale;
            if (!(right >= 0 && x <= g_fBackBufferWidth && bottom >= 0 && y <= g_fBackBufferHeight))
                return;
            IDirect3DTexture9* texture = glyph->tex.GetTexture();
            if (texture != page || count + (shadow ? 2 : 1) > CAPACITY)
                Flush();
            page = texture;
            if (shadow)
                AddQuad(glyph, x + 1, y + 1, right + 1, bottom + 1, color & 0xFF000000);
            AddQuad(glyph, x, y, right, bottom, color);
        }

        bool Submit()
        {
            if (!page || count < 6 || !g_instanceStream.enabled || g_RStateMgr.m_pVertexShader)
                return false;
            IDirect3DDevice9* d = g_RStateMgr.m_pDevice;
            D3DVIEWPORT9 viewport;
            if (FAILED(d->GetViewport(&viewport)) || viewport.X || viewport.Y ||
                viewport.Width != g_fBackBufferWidth || viewport.Height != g_fBackBufferHeight ||
                viewport.MinZ != 0 || viewport.MaxZ != 1)
                return false;
            const float mode[4] = { 2.0f / viewport.Width, -2.0f / viewport.Height,
                                    g_aGFontQuad_EEDDA8[0].z, 0 };
            if (!(mode[2] >= 0 && mode[2] <= 1))
                return false;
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
            bool ok = g_instanceStream.Draw(d, instances, count, mode, g_instanceStream.quad,
                                            g_instanceStream.indices, 0, 4, 0, 2, true);
            g_RStateMgr.SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_TFACTOR);
            g_RStateMgr.SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_TFACTOR);
            g_RStateMgr.SetRenderState(D3DRS_TEXTUREFACTOR, color);
            if (ok)
            {
                ++g_RStateMgr.m_nDrawCallCount;
                g_RStateMgr.m_nPrimitiveCount += count * 2;
            }
            return ok;
        }

        void Flush()
        {
            if (!count)
                return;
            if (!Submit())
            {
                for (unsigned i = shadow ? 1 : 0; i < count; i += shadow ? 2 : 1)
                    glyphs[i]->Draw(instances[i].bounds[0], instances[i].bounds[1], color, shadow, scale);
            }
            count = 0;
        }
    };
}

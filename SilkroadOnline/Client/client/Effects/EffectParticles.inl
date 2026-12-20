#include "ParticleBatch.h"
#include "ClientLog.h"
#include "PerformancePanel.h"

namespace
{
    struct FxBreakStats
    {
        DWORD lastTick;
        DWORD calls;
        DWORD batchedOk;
        DWORD unbatchedOk;
        DWORD rejSingle;
        DWORD rejMask;
        DWORD rejCmd;
        DWORD rejReady;
        DWORD rejSubmit;
        DWORD rejColorOp;
        DWORD rejAlphaOp;
    };
    static FxBreakStats s_fxBreak = { 0 };

    static void FxBreakFlushIfNeeded()
    {
        if (!PerformancePanel::MeasuringAny())
            return;
        ++s_fxBreak.calls;
        const DWORD nowTick = GetTickCount();
        if (!s_fxBreak.lastTick)
        {
            s_fxBreak.lastTick = nowTick;
            return;
        }
        const DWORD elapsed = nowTick - s_fxBreak.lastTick;
        if (elapsed >= 1000)
        {
            const float inv = 1000.0f / (float)elapsed;
            ClientLog_Write(CLOG_RENDER, "FX_BREAK",
                "ms=%u calls=%u gpu_b_s=%.0f gpu_u_s=%.0f rej_single_s=%.0f rej_mask_s=%.0f rej_cmd_s=%.0f rej_ready_s=%.0f rej_submit_s=%.0f last_cop=%u last_aop=%u",
                (unsigned)elapsed, (unsigned)s_fxBreak.calls,
                s_fxBreak.batchedOk * inv, s_fxBreak.unbatchedOk * inv,
                s_fxBreak.rejSingle * inv, s_fxBreak.rejMask * inv,
                s_fxBreak.rejCmd * inv, s_fxBreak.rejReady * inv,
                s_fxBreak.rejSubmit * inv,
                (unsigned)s_fxBreak.rejColorOp, (unsigned)s_fxBreak.rejAlphaOp);
            memset(&s_fxBreak, 0, sizeof(s_fxBreak));
            s_fxBreak.lastTick = nowTick;
        }
    }
}

static bool ParticleModulate(DWORD op, DWORD a, DWORD b)
{
    return op == D3DTOP_MODULATE &&
        ((a == D3DTA_TEXTURE && (b == D3DTA_DIFFUSE || b == D3DTA_CURRENT)) ||
         (b == D3DTA_TEXTURE && (a == D3DTA_DIFFUSE || a == D3DTA_CURRENT)));
}

static bool EncodeEffectParticle(CEFElement* e, const SEFRenderStates& s, DWORD mask, ParticleBatch::Item& p, UINT& moving)
{
    IEECommand* cmd = StoredObjectOf(e)->m_renderCommand.m_pCommand;
    if (!cmd || cmd->m_nCommandId != CEFElement::EF_RENDER_QUAD)
        return false;
    const D3DXMATRIX& m = e->m_matWorld;
    memcpy(p.origin, &m._41, sizeof(p.origin));
    p.right[0] = m.m[0][0] * e->m_vScale.x;
    p.right[1] = m.m[0][1] * e->m_vScale.x;
    p.right[2] = m.m[0][2] * e->m_vScale.x;
    p.up[0] = m.m[1][0] * e->m_vScale.y;
    p.up[1] = m.m[1][1] * e->m_vScale.y;
    p.up[2] = m.m[1][2] * e->m_vScale.y;
    p.startScale = 0.0f;
    p.endScale = 0.0f;
    if (e->m_particleSteps)
    {
        memcpy(p.velocity, &e->m_vDisplacement, sizeof(p.velocity));
        p.age = (float)e->m_particleSteps;
        ++moving;
    }
    else
    {
        p.velocity[0] = p.velocity[1] = p.velocity[2] = 0.0f;
        p.age = 0.0f;
    }
    if (!(mask & 0xff000000) && (s.dwAlphaOp == D3DTOP_MODULATE2X || s.dwAlphaOp == D3DTOP_MODULATE4X) && e->m_particleAlpha != 255)
        return false;
    p.life = 4096;
    p.effect[0] = 1;
    if (s.dwAlphaOp == D3DTOP_MODULATE2X)
        p.effect[1] = 257.0f;
    else if (s.dwAlphaOp == D3DTOP_MODULATE4X)
        p.effect[1] = 259.0f;
    else
        p.effect[1] = (mask & 0xff000000) ? 255.0f : (float)e->m_particleAlpha;
    p.effect[2] = s.dwColorOp == D3DTOP_MODULATE2X ? 2.0f :
                  s.dwColorOp == D3DTOP_MODULATE4X ? 4.0f : s.dwColorOp == D3DTOP_ADD ? 0.0f : 1.0f;
    p.effect[3] = s.dwColorOp == D3DTOP_ADD ? 1.0f : 0.0f;
    p.startColor = p.endColor = e->m_dwDiffuse | mask;
    p.rect[0] = e->m_fTexU;
    p.rect[1] = e->m_fTexV;
    p.rect[2] = e->m_fTexWidth;
    p.rect[3] = e->m_fTexHeight;
    return true;
}

static bool ParticleStateMask(const SEFRenderStates& s, DWORD& mask)
{
    mask = 0;
    if ((s.dwColorOp == D3DTOP_SELECTARG1 && s.dwColorArg1 == D3DTA_TEXTURE) ||
        (s.dwColorOp == D3DTOP_SELECTARG2 && s.dwColorArg2 == D3DTA_TEXTURE))
        mask |= 0x00ffffff;
    else if ((s.dwColorOp != D3DTOP_MODULATE && s.dwColorOp != D3DTOP_MODULATE2X &&
              s.dwColorOp != D3DTOP_MODULATE4X && s.dwColorOp != D3DTOP_ADD) ||
             !ParticleModulate(D3DTOP_MODULATE, s.dwColorArg1, s.dwColorArg2))
    {
        s_fxBreak.rejColorOp = s.dwColorOp;
        return false;
    }
    if ((s.dwAlphaOp == D3DTOP_SELECTARG1 && s.dwAlphaArg1 == D3DTA_TEXTURE) ||
        (s.dwAlphaOp == D3DTOP_SELECTARG2 && s.dwAlphaArg2 == D3DTA_TEXTURE) ||
        s.dwAlphaOp == D3DTOP_DISABLE)
        mask |= 0xff000000;
    else if ((s.dwAlphaOp != D3DTOP_MODULATE && s.dwAlphaOp != D3DTOP_MODULATE2X &&
              s.dwAlphaOp != D3DTOP_MODULATE4X) ||
             !ParticleModulate(D3DTOP_MODULATE, s.dwAlphaArg1, s.dwAlphaArg2))
    {
        s_fxBreak.rejAlphaOp = s.dwAlphaOp;
        return false;
    }
    return true;
}

// Never reorder translucent objects. Replay the remaining sprites on unsupported materials or draw failure.
static bool DrawEffectParticles(SEFRenderBatch& batch, UINT first, UINT n, D3DXMATRIX& wvp, bool& haveMatrix)
{
    DWORD mask = 0;
    if (!n || n > SInstanceStream::MAX_ITEMS)
        return false;
    if (!g_instanceStream.ParticlesReady())
    {
        s_fxBreak.rejReady += n;
        FxBreakFlushIfNeeded();
        return false;
    }
    if (!ParticleStateMask(batch.states, mask))
    {
        s_fxBreak.rejMask += n;
        FxBreakFlushIfNeeded();
        return false;
    }
    UINT moving = 0;
    ParticleBatch::Item items[SInstanceStream::MAX_ITEMS];
    for (UINT i = 0; i < n; ++i)
        if (!EncodeEffectParticle(batch.elements[first + i], batch.states, mask, items[i], moving))
        {
            s_fxBreak.rejCmd += n;
            FxBreakFlushIfNeeded();
            return false;
        }
    if (!haveMatrix && !ParticleBatch::Matrix(wvp))
    {
        s_fxBreak.rejSubmit += n;
        FxBreakFlushIfNeeded();
        return false;
    }
    haveMatrix = true;
    if (!first)
        g_EFRenderSystem.ApplyRenderStates();
    if (!ParticleBatch::Submit(items, n, wvp, false))
    {
        s_fxBreak.rejSubmit += n;
        FxBreakFlushIfNeeded();
        return false;
    }
    g_instanceStream.particleMotion += moving;
    s_fxBreak.batchedOk += n;
    FxBreakFlushIfNeeded();
    return true;
}

static bool DrawUnbatchedParticleRun(CEFElement** elements, UINT n, const SEFRenderStates& states,
                                     D3DXMATRIX& wvp, bool& haveMatrix)
{
    DWORD mask = 0;
    // Single unbatched quads are cheaper in CEFRenderSystem than a full GPU instancing state switch.
    if (n < 2)
    {
        s_fxBreak.rejSingle += n;
        FxBreakFlushIfNeeded();
        return false;
    }
    if (n > SInstanceStream::MAX_ITEMS)
        return false;
    if (!g_instanceStream.ParticlesReady())
    {
        s_fxBreak.rejReady += n;
        FxBreakFlushIfNeeded();
        return false;
    }
    if (!ParticleStateMask(states, mask))
    {
        s_fxBreak.rejMask += n;
        FxBreakFlushIfNeeded();
        return false;
    }
    UINT moving = 0;
    ParticleBatch::Item items[SInstanceStream::MAX_ITEMS];
    for (UINT i = 0; i < n; ++i)
        if (!EncodeEffectParticle(elements[i], states, mask, items[i], moving))
        {
            s_fxBreak.rejCmd += n;
            FxBreakFlushIfNeeded();
            return false;
        }
    if (!haveMatrix && !ParticleBatch::Matrix(wvp))
    {
        s_fxBreak.rejSubmit += n;
        FxBreakFlushIfNeeded();
        return false;
    }
    haveMatrix = true;
    g_EFRenderSystem.Flush();
    if (!ParticleBatch::Submit(items, n, wvp, false))
    {
        s_fxBreak.rejSubmit += n;
        FxBreakFlushIfNeeded();
        return false;
    }
    g_instanceStream.particleMotion += moving;
    s_fxBreak.unbatchedOk += n;
    FxBreakFlushIfNeeded();
    return true;
}

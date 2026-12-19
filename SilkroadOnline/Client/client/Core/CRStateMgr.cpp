#include "CRStateMgr.h"
#include "BSLib/BSDebug.h"                      // BS_ASSERT_DIALOG
#include "EngineCommon/AllocPoolAlign16.h"      // CAllocPoolAlign16
#include <string.h>                             // memset

// 0x011123D8: the 192-byte pool of the transform block ("S00081"; built by the static initialiser
// 0xD79040, freed at exit by 0xD7E580).
CAllocPoolAlign16<0x5330303038310000ULL, 192, 1000, 1> g_transformPool192_11123D8;

// 0x011123D0
int CRStateMgr::s_nRef = 0;

// 0x01112428 (static initialiser 0xD79060, atexit 0xD7E5A0)
CRStateMgr g_RStateMgr;

namespace
{
    // O(1) pending render-state tracker for the singleton g_RStateMgr.
    // Avoids std::map red-black tree find/insert/erase/clear heap churn on every draw call.
    BYTE  s_pendingFlag[CRStateMgr::kMaxRenderState];
    DWORD s_pendingVal[CRStateMgr::kMaxRenderState];
    DWORD s_pendingStates[CRStateMgr::kMaxRenderState];
    unsigned s_pendingCount = 0;

    enum { kMaxCachedVSConst = 29 };
    float s_vsConst[kMaxCachedVSConst * 4];
    BYTE  s_vsConstValid[kMaxCachedVSConst];
}

// 0xBBEDB0
CRStateMgr::CRStateMgr()
{
    m_pDevice = NULL;
    m_bTextureEnabled = TRUE;
    ResetCachedStates();
    BS_ASSERT_DIALOG(s_nRef == 0);   // RStateMgr.cpp line 25
    ++s_nRef;
    m_pTransformCache = static_cast<STransformCache*>(g_transformPool192_11123D8.Alloc());
    memset(m_pTransformCache, 0, sizeof(STransformCache));
    m_nPrimitiveCount = 0;
    m_nDrawCallCount = 0;
    m_pVertexShader = NULL;
}

// 0xBBECB0 (the pending map is released by its own destructor)
CRStateMgr::~CRStateMgr()
{
    g_transformPool192_11123D8.Free(m_pTransformCache);
    m_pTransformCache = NULL;
}

// 0xBBEB40
void CRStateMgr::ResetCachedStates()
{
    for ( int nState = 0; nState < kMaxRenderState; ++nState )
        m_adwRenderState[nState] = kInvalidState;
    m_dwFVF = kInvalidState;

    for ( int nStage = 0; nStage < kMaxTextureStage; ++nStage )
    {
        m_apTexture[nStage] = reinterpret_cast<IDirect3DBaseTexture9*>(-1);
        for ( int nType = 0; nType < kStageStateStride; ++nType )
            m_adwTextureStageState[kStageStateStride * nStage + nType] = kInvalidState;
        for ( int nType = 0; nType < kSamplerStride; ++nType )
            m_adwSamplerState[kSamplerStride * nStage + nType] = kInvalidState;
    }

    for ( int nLight = 0; nLight < kMaxLight; ++nLight )
        m_adwLightEnable[nLight] = kInvalidState;

    memset(s_pendingFlag, 0, sizeof(s_pendingFlag));
    s_pendingCount = 0;
    memset(s_vsConstValid, 0, sizeof(s_vsConstValid));
    m_mapPendingRenderState.clear();
}

HRESULT CRStateMgr::SetVertexShaderConstantF(UINT StartRegister, const float* pConstantData, UINT Vector4fCount)
{
    if ( !pConstantData || !Vector4fCount || StartRegister + Vector4fCount > kMaxCachedVSConst )
        return m_pDevice->SetVertexShaderConstantF(StartRegister, pConstantData, Vector4fCount);

    UINT first = 0;
    while ( first < Vector4fCount && s_vsConstValid[StartRegister + first] &&
            memcmp(&s_vsConst[(StartRegister + first) * 4], pConstantData + first * 4, 16) == 0 )
        ++first;
    if ( first == Vector4fCount )
        return D3D_OK;

    UINT end = Vector4fCount;
    while ( end > first && s_vsConstValid[StartRegister + end - 1] &&
            memcmp(&s_vsConst[(StartRegister + end - 1) * 4], pConstantData + (end - 1) * 4, 16) == 0 )
        --end;

    const HRESULT hr = m_pDevice->SetVertexShaderConstantF(StartRegister + first, pConstantData + first * 4, end - first);
    if ( SUCCEEDED(hr) )
    {
        memcpy(&s_vsConst[(StartRegister + first) * 4], pConstantData + first * 4, (end - first) * 16);
        memset(&s_vsConstValid[StartRegister + first], 1, end - first);
    }
    else
    {
        memset(&s_vsConstValid[StartRegister + first], 0, end - first);
    }
    return hr;
}

void CRStateMgr::ClearPendingRenderState(D3DRENDERSTATETYPE state)
{
    if ( (unsigned)state < kMaxRenderState )
    {
        if ( s_pendingFlag[state] == 1 )
            s_pendingFlag[state] = 2;
    }
    else
        m_mapPendingRenderState.erase(state);
}

// 0x471360
void CRStateMgr::SetRenderState(D3DRENDERSTATETYPE state, DWORD dwValue)
{
    if ( (unsigned)state < kMaxRenderState )
    {
        if ( m_adwRenderState[state] == dwValue )
        {
            if ( s_pendingFlag[state] == 1 )
                s_pendingFlag[state] = 2;
            return;
        }
        if ( s_pendingFlag[state] == 0 )
            s_pendingStates[s_pendingCount++] = state;
        s_pendingFlag[state] = 1;
        s_pendingVal[state] = dwValue;
        return;
    }
    LMap<DWORD, DWORD>::Type::iterator it = m_mapPendingRenderState.find(state);
    if ( m_adwRenderState[state] == dwValue )
    {
        if ( it != m_mapPendingRenderState.end() )
            m_mapPendingRenderState.erase(it);
    }
    else if ( it == m_mapPendingRenderState.end() )
    {
        m_mapPendingRenderState.insert(LMap<DWORD, DWORD>::Type::value_type(state, dwValue));
    }
    else
    {
        it->second = dwValue;
    }
}

// 0x478500
HRESULT CRStateMgr::GetRenderState(D3DRENDERSTATETYPE state, DWORD* pdwValue)
{
    if ( (unsigned)state < kMaxRenderState )
    {
        if ( s_pendingFlag[state] == 1 )
        {
            *pdwValue = s_pendingVal[state];
            return D3D_OK;
        }
        return m_pDevice->GetRenderState(state, pdwValue);
    }
    LMap<DWORD, DWORD>::Type::iterator it = m_mapPendingRenderState.find(state);
    if ( it == m_mapPendingRenderState.end() )
        return m_pDevice->GetRenderState(state, pdwValue);
    *pdwValue = it->second;
    return D3D_OK;
}

// 0x4700A0
void CRStateMgr::FlushRenderStates()
{
    if ( s_pendingCount )
    {
        for ( unsigned i = 0; i < s_pendingCount; ++i )
        {
            const DWORD st = s_pendingStates[i];
            const BYTE flag = s_pendingFlag[st];
            s_pendingFlag[st] = 0;
            if ( flag != 1 )
                continue;
            const DWORD val = s_pendingVal[st];
            if ( m_adwRenderState[st] != val )
            {
                m_adwRenderState[st] = val;
                m_pDevice->SetRenderState(static_cast<D3DRENDERSTATETYPE>(st), val);
            }
        }
        s_pendingCount = 0;
    }
    if ( !m_mapPendingRenderState.empty() )
    {
        for ( LMap<DWORD, DWORD>::Type::iterator it = m_mapPendingRenderState.begin();
              it != m_mapPendingRenderState.end(); ++it )
        {
            m_adwRenderState[it->first] = it->second;
            m_pDevice->SetRenderState(static_cast<D3DRENDERSTATETYPE>(it->first), it->second);
        }
        m_mapPendingRenderState.clear();
    }
}

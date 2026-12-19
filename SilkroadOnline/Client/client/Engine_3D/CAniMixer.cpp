#include "CpuGroups.h"
#include "CAniMixer.h"
#include "CrowdRender.h"
#include "SharedTrack.h"
#include "VertexPath.h"
#include <intrin.h>                    // __debugbreak
#include <new>                         // placement new (CMemPool::New)
#include "BSLib/BSDebug.h"             // BSAssertDialog (0x49E490)
#include "CCompoundObj.h"       // the owner: its skeleton, geometries, node rotations, name
#include "CGlobalObj.h"         // g_GlobalObj: the frame-skip switch (+0x1E4)
#include "CPrimAnimation.h"     // the played animations: keyframe sampling
#include "CRTAniCyclic.h"
#include "CRTAniOneShot.h"
#include "CRTGeometry.h"        // the geometry's resource and modifier sets
#include "CResObject.h"         // FindAnimGroup
#include "CRTModSet.h"          // an animation's modifier set (RefreshModifiers)
#include "CRTSkeleton.h"
#include "CRTSocket.h"          // the posed sockets (BlendTransform, m_flags)
#include "PrimAniGroup.h"
#include "SAnimSampleCursor.h"
#include "STransform7.h"

#include "CyclePose.h"
#include "CRTBone.h"
#include "CPrimNode.h"

namespace CyclePose
{
    // Remember the span actually applied, not the advancing clock on skipped frames.
    // Mixer layout stays unchanged. Identity tokens are never dereferenced.
    struct Span
    {
        CAniMixer* owner;
        CRTAnimation* clip;
        CPrimAnimation* source;
        SAnimSampleCursor key;
    };
    static Span spans[4096];
    static Span& Slot(CAniMixer* mixer)
    {
        return spans[(((DWORD_PTR)mixer >> 3)*2654435761u)>>20];
    }
    static void Forget(CAniMixer* mixer)
    {
        if (!SharedTrack::IsGameThread()) return;
        Span& s=Slot(mixer);
        if (s.owner==mixer) s.owner=NULL;
    }

    struct Pair { D3DXMATRIX model[2]; };
    struct Entry
    {
        bool valid;
        unsigned step;
        STransform7 from, to;
        Pair parent, value;
    };
    // Share sampled chains across instances. Cache identity includes both parent
    // matrices and authored key values, so pooled resources cannot alias a hit.
    static Entry cache[2048];
    // Whole-pose clip bank: skips hierarchy traversal, track binding scans,
    // quaternion slerp, matrix multiplies, and bone packing on matching clip+step+skeleton.
    struct ClipPoseEntry
    {
        bool valid, motion;
        CPrimAnimation* source;
        DWORD key0, key1;
        unsigned step, length, bindingsCount;
        STransform7 rootFrom, rootTo;
        unsigned short indices[75];
        const CPrimNode* prims[75];
        float first[75 * 12];
        float last[75 * 12];
    };
    enum { CLIP_CACHE_SIZE = 256 };
    static ClipPoseEntry clipCache[CLIP_CACHE_SIZE];

    static unsigned ClipPoseHash(const CPrimAnimation* source, DWORD key0, DWORD key1, unsigned step,
                                 const unsigned short* indices, unsigned length)
    {
        unsigned h = ((unsigned)(DWORD_PTR)source >> 3) ^ (key0 * 2654435761u) ^ (key1 * 2246822519u) ^ (step * 3266489917u) ^ length;
        for (unsigned i = 0; i < length; ++i)
            h = (h * 16777619u) ^ indices[i];
        return h & (CLIP_CACHE_SIZE - 1);
    }

    static bool ClipPoseRootKeys(const CRTAnimation* clip, const CRTSocket* rootNode, const SAnimSampleCursor& k,
                                 STransform7& outFrom, STransform7& outTo)
    {
        if (!clip || !rootNode || !clip->m_resource) return false;
        const CRTAnimationSocketBindings& tracks = clip->m_socketBindings;
        for (CRTAnimationSocketBindings::const_iterator it = tracks.begin(); it != tracks.end(); ++it)
        {
            if (it->socket == rootNode)
            {
                if (it->trackIndex >= clip->m_resource->m_animation.m_tracks.size()) return false;
                const AnimationTrack& track = clip->m_resource->m_animation.m_tracks[it->trackIndex];
                if (k.nKey0 >= track.vecKeys.size() || k.nKey1 >= track.vecKeys.size()) return false;
                outFrom = track.vecKeys[k.nKey0];
                outTo = track.vecKeys[k.nKey1];
                return true;
            }
        }
        return false;
    }
    struct Builder
    {
        Span* span;
        CRTAnimation* clip;
        unsigned step, used;
        CRTSocket* done[128];
        Pair values[128];
        Pair root;

        const Pair* Build(CRTSocket* node, unsigned depth)
        {
            if (!node) return &root;
            if (depth>=64 || node->m_kind!=1 || (node->m_flags&2) ||
                static_cast<CRTBone*>(node)->m_attachMode!=0) return NULL;
            for (unsigned i=0;i<used;++i) if (done[i]==node) return &values[i];
            CRTAnimationSocketBindings& tracks=clip->m_socketBindings;
            CRTAnimationSocketBindings::iterator it=tracks.begin();
            while (it!=tracks.end() && it->socket!=node) ++it;
            if (it==tracks.end() || it->trackIndex>=clip->m_resource->m_animation.m_tracks.size()) return NULL;
            const AnimationTrack& track=clip->m_resource->m_animation.m_tracks[it->trackIndex];
            const SAnimSampleCursor& k=span->key;
            if (k.nKey0>=track.vecKeys.size() || k.nKey1>=track.vecKeys.size()) return NULL;
            const Pair* parent=Build(node->m_pParent,depth+1);
            if (!parent || used>=128) return NULL;
            const STransform7& a=track.vecKeys[k.nKey0];
            const STransform7& b=track.vecKeys[k.nKey1];
            Entry& e=cache[((((DWORD_PTR)&a>>2)+step)*2654435761u)>>21];
            if (e.valid && e.step==step && !memcmp(&a,&e.from,sizeof(a)) &&
                !memcmp(&b,&e.to,sizeof(b)) && !memcmp(parent,&e.parent,sizeof(Pair)))
            {
                if (PerformancePanel::MeasuringModel())
                    ++PerformancePanel::cpuGroups.ticks[PerformancePanel::CycleCache];
            }
            else
            {
                e.step=step; e.from=a; e.to=b; e.parent=*parent;
                for (unsigned j=0;j<2;++j)
                {
                    STransform7 t=a;
                    t.Interpolate((step+j)/16.0f,b);
                    D3DXMATRIX local;
                    D3DXMatrixRotationQuaternion(&local,(const D3DXQUATERNION*)t.quat);
                    local._41=t.trans[0]; local._42=t.trans[1]; local._43=t.trans[2];
                    D3DXMatrixMultiply(&e.value.model[j],&local,&parent->model[j]);
                }
                e.valid=true;
            }
            done[used]=node;
            values[used]=e.value;
            return &values[used++];
        }
    };

    int Sample(CCompoundObj* owner, CRTSocket* const* sockets, unsigned count,
               const unsigned short* indices, unsigned length, const float* reference,
               float* first, float* last, float& time)
    {
        if (!SharedTrack::IsGameThread()) return 0;
        CAniMixer* mixer=owner ? owner->m_pMixer : NULL;
        if (!mixer || !length || length>75 || !sockets || !indices || !reference || !first || !last ||
            owner->m_lodIndex<2 || !mixer->m_nFrameSkipLimit || mixer->m_pOwner!=owner ||
            !owner->m_rotations.empty() || owner->HasAnyTrailSource() ||
            !mixer->m_aniTypeLists[CAniMixer::ANITYPE_ONESHOT].empty()) return 0;
        Span& s=Slot(mixer);
        CAniMixer::AnimationList& list=mixer->m_aniTypeLists[CAniMixer::ANITYPE_CYCLIC];
        if (s.owner!=mixer || list.size()!=1 || list.front()!=s.clip ||
            list.front()->m_resource!=s.source || list.front()->m_blendWeight!=1.0f) return 0;
        Builder builder;
        builder.span=&s; builder.clip=list.front(); builder.used=0;
        D3DXMatrixIdentity(&builder.root.model[0]);
        builder.root.model[1]=builder.root.model[0];
        float sample=s.key.fBlend*16.0f;
        if (!(sample>0 && sample<16)) return 0;
        builder.step=(unsigned)sample;
        // ambient.w stores 8 index bits plus half the weight. Check the
        // residual at the exact weight that survives even the largest row ID.
        time=(unsigned)((sample-builder.step)*32768.0f+0.5f)/32768.0f;
        if (time==0 || time==1) return 0;
        memcpy(first,reference,48); memcpy(last,reference,48);
        const bool verify=PerformancePanel::CycleVerify();
        const DWORD bindingsCount=(DWORD)builder.clip->m_socketBindings.size();
        const unsigned clipSlot=ClipPoseHash(s.source,s.key.nKey0,s.key.nKey1,builder.step,indices,length);
        ClipPoseEntry& ce=clipCache[clipSlot];
        bool primsValid=true;
        STransform7 rootFrom, rootTo;
        bool haveRoot=false;
        if (ce.valid && ce.source==s.source && ce.key0==s.key.nKey0 && ce.key1==s.key.nKey1 &&
            ce.step==builder.step && ce.length==length && ce.bindingsCount==bindingsCount &&
            !memcmp(ce.indices,indices,length*sizeof(unsigned short)))
        {
            for (unsigned i=0;i<length;++i)
            {
                if (indices[i]>=count) { primsValid=false; break; }
                CRTSocket* node=sockets[indices[i]];
                if (!node || !node->m_pPrimitive || !node->m_pPrimitive->m_pPose || node->m_pPrimitive!=ce.prims[i])
                { primsValid=false; break; }
            }
            if (primsValid && indices[0]<count &&
                ClipPoseRootKeys(builder.clip,sockets[indices[0]],s.key,rootFrom,rootTo) &&
                !memcmp(&rootFrom,&ce.rootFrom,sizeof(rootFrom)) &&
                !memcmp(&rootTo,&ce.rootTo,sizeof(rootTo)))
            {
                haveRoot=true;
                const unsigned floats=length*12;
                memcpy(first+12,ce.first,floats*sizeof(float));
                memcpy(last+12,ce.last,floats*sizeof(float));
                if (verify)
                {
                    for (unsigned k=12;k<12+floats;++k)
                    {
                        float diff=last[k]-first[k];
                        float error=first[k]+time*diff-reference[k];
                        float limit=(k%4==3) ? 0.005f : 0.00005f;
                        if (!(error>=-limit && error<=limit)) return -1;
                    }
                }
                if (PerformancePanel::MeasuringModel())
                {
                    ++PerformancePanel::cpuGroups.ticks[PerformancePanel::CycleClipHits];
                    if (ce.motion && !verify)
                        ++PerformancePanel::cpuGroups.ticks[PerformancePanel::CycleSkipped];
                }
                return ce.motion ? 1 : 0;
            }
        }
        bool motion=false;
        const CPrimNode* builtPrims[75];
        for (unsigned i=0;i<length;++i)
        {
            if (indices[i]>=count) return 0;
            CRTSocket* node=sockets[indices[i]];
            if (!node || !node->m_pPrimitive || !node->m_pPrimitive->m_pPose) return 0;
            builtPrims[i]=node->m_pPrimitive;
            const Pair* pair=builder.Build(node,0);
            if (!pair) return 0;
            unsigned offset=(i+1)*12;
            for (unsigned j=0;j<2;++j)
            {
                D3DXMATRIX skin;
                D3DXMatrixMultiply(&skin,&node->m_pPrimitive->m_pPose[2],&pair->model[j]);
                CrowdRender::PackBone((j ? last : first)+offset,skin);
            }
            if (verify)
            {
                for (unsigned k=offset;k<offset+12;++k)
                {
                    float diff=last[k]-first[k];
                    float error=first[k]+time*diff-reference[k];
                    float limit=(k%4==3) ? 0.005f : 0.00005f;
                    if (!(error>=-limit && error<=limit)) return -1;
                    if (diff!=0) motion=true;
                }
            }
            else if (!motion)
            {
                for (unsigned k=offset;k<offset+12;++k)
                {
                    if (last[k]!=first[k]) { motion=true; break; }
                }
            }
        }
        if (haveRoot || (indices[0]<count && ClipPoseRootKeys(builder.clip,sockets[indices[0]],s.key,rootFrom,rootTo)))
        {
            const unsigned floats=length*12;
            ce.valid=false;
            ce.source=s.source;
            ce.key0=s.key.nKey0;
            ce.key1=s.key.nKey1;
            ce.step=builder.step;
            ce.length=length;
            ce.bindingsCount=bindingsCount;
            ce.rootFrom=rootFrom;
            ce.rootTo=rootTo;
            ce.motion=motion;
            memcpy(ce.indices,indices,length*sizeof(unsigned short));
            memcpy(ce.prims,builtPrims,length*sizeof(const CPrimNode*));
            memcpy(ce.first,first+12,floats*sizeof(float));
            memcpy(ce.last,last+12,floats*sizeof(float));
            ce.valid=true;
        }
        if (motion && !verify && PerformancePanel::MeasuringModel())
            ++PerformancePanel::cpuGroups.ticks[PerformancePanel::CycleSkipped];
        return motion ? 1 : 0;
    }
}

// The mixer pool (0xD79D80) and the two runtime-animation pools (0xD7A700 / 0xD7A750; destroyed at exit
// by 0xD7E940 / 0xD7EA80 / 0xD7EA90).
CMemPool<0x5330303030340000ui64, CAniMixer,     1000, 1> g_poolAniMixer;        // 0x11141B0 "S00004"
CMemPool<0x5330303030300000ui64, CRTAniCyclic,  1000, 1> g_poolRTAniCyclic;     // 0x1114570 "S00000"
CMemPool<0x5330303030310000ui64, CRTAniOneShot, 1000, 1> g_poolRTAniOneShot;    // 0x11145C8 "S00001"

static const char s_szAniMixerFile[] =
    "D:\\Project\\SilkroadOnline\\TOOLS & PLUGINS\\SimpleViewer\\objengine\\AniMixer.cpp";

// 0xEDA308: the frames skipped between two poses per level of detail (CCompoundObj::m_lodIndex 0..4).
static const int s_anFrameSkipByLevel[] = { 0, 0, 0, 1, 1 };

// The event a stopped animation is reported with (m_pEventSink slot 0).
static const DWORD ANIMATION_EVENT_STOPPED = 100;

namespace
{
    // A new runtime animation for pAnimation: cyclic when the animation loops (its third .ban header
    // value), else one-shot.
    CRTAnimation* NewAnimationFor(const CPrimAnimation* pAnimation)
    {
        if (pAnimation->m_animation.m_dwHeader28)
            return g_poolRTAniCyclic.New();    // 0xC530F0
        return g_poolRTAniOneShot.New();       // 0xC53160
    }

    struct DeferredStop { SRTAnimationApplySink* sink; CRTAnimation* anim; };
    enum { MAX_DEFERRED_STOPS = 256 };
    static CRITICAL_SECTION s_stopLock;
    static LONG s_stopInit = 0;
    static DeferredStop s_stopQueue[MAX_DEFERRED_STOPS];
    static unsigned s_stopCount = 0;

    void ReportStopped(SRTAnimationApplySink* pSink, CRTAnimation* pAnimation)
    {
        if (!pSink)
            return;
        if (SharedTrack::IsGameThread())
        {
            pSink->vptr->Apply(pSink, ANIMATION_EVENT_STOPPED, pAnimation, NULL);
            return;
        }
        // Defer event callbacks from worker threads until drained on the game thread.
        if (InterlockedCompareExchange(&s_stopInit, 1, 0) == 0)
        {
            InitializeCriticalSection(&s_stopLock);
            InterlockedExchange(&s_stopInit, 2);
        }
        while (s_stopInit != 2) Sleep(0);
        EnterCriticalSection(&s_stopLock);
        if (s_stopCount < MAX_DEFERRED_STOPS)
        {
            s_stopQueue[s_stopCount].sink = pSink;
            s_stopQueue[s_stopCount].anim = pAnimation;
            ++s_stopCount;
        }
        LeaveCriticalSection(&s_stopLock);
    }

    void DrainDeferredStops()
    {
        if (s_stopInit != 2 || !SharedTrack::IsGameThread())
            return;
        DeferredStop local[MAX_DEFERRED_STOPS];
        unsigned n = 0;
        EnterCriticalSection(&s_stopLock);
        if (s_stopCount)
        {
            n = s_stopCount;
            memcpy(local, s_stopQueue, n * sizeof(DeferredStop));
            s_stopCount = 0;
        }
        LeaveCriticalSection(&s_stopLock);
        for (unsigned i = 0; i < n; ++i)
        {
            if (local[i].sink)
                local[i].sink->vptr->Apply(local[i].sink, ANIMATION_EVENT_STOPPED, local[i].anim, NULL);
        }
    }

    // Blend the keyframe at cursor of every bound track of pAnimation into its socket.
    void BlendAnimationSockets(CRTAnimation* pAnimation, const SAnimSampleCursor& cursor, STransform7* pKey,
                               int bOnlyDirty)
    {
        CPrimAnimation* resource = pAnimation->m_resource;
        SharedTrack::Sample* samples = g_GlobalObj.m_bManyCharacters && !bOnlyDirty &&
            cursor.nKey0 != cursor.nKey1 ? SharedTrack::Group(resource,cursor.dwTime) : NULL;
        CRTAnimationSocketBindings& bindings = pAnimation->m_socketBindings;
        for (CRTAnimationSocketBindings::iterator it = bindings.begin(); it != bindings.end(); ++it)
        {
            if (bOnlyDirty && !(it->socket->m_flags & 1))
                continue;
            const DWORD index = it->trackIndex;
            if (index >= resource->m_animation.m_tracks.size()) continue;
            const AnimationTrack& track = resource->m_animation.m_tracks[index];
            if (cursor.nKey0 >= track.vecKeys.size() || cursor.nKey1 >= track.vecKeys.size()) continue;
            if (samples && index < 96)
            {
                SharedTrack::Sample& sample = samples[index];
                const STransform7& first = track.vecKeys[cursor.nKey0];
                const STransform7& last = track.vecKeys[cursor.nKey1];
                if (sample.Read(first,last,cursor.fBlend,*pKey))
                    ++VertexPath::Current().totals.keyHit;
                else
                {
                    resource->SampleTrackKeyframe(cursor,index,pKey);
                    sample.Store(first,last,cursor.fBlend,*pKey);
                    ++VertexPath::Current().totals.keyMiss;
                }
            }
            else
                resource->SampleTrackKeyframe(cursor,index,pKey);
            it->socket->BlendTransform(pAnimation->m_blendWeight, pKey);   // slot 2
        }
    }
}

// 0xC52990
int CAniMixer::BindCompoundObject(CCompoundObj* pOwner)
{
    m_pOwner = pOwner;
    m_dwCycleTime = 0;
    m_dwCycleLength = 0;
    return 1;
}

// 0xC529D0
int CAniMixer::SyncToCycleAndFadeOut(CRTAniCyclic* pAnimation, DWORD dwBlendTime)
{
    if (!pAnimation)
        return 0;
    pAnimation->SetFrameRange(m_dwCycleTime, m_dwCycleLength);   // 0xC731C0
    return pAnimation->SetBlendTarget(0.0f, dwBlendTime);         // 0xC731A0
}

// 0xC52A30
CAniMixer::AnimationList* CAniMixer::GetAniTypeList(UINT nAniType)
{
    if (nAniType >= ANITYPE_NUM
        && !BSAssertDialog(517, s_szAniMixerFile, "( nAniType >= 0 ) && ( nAniType < ANITYPE_NUM)"))
        __debugbreak();
    return &m_aniTypeLists[nAniType];
}

// 0xC52A70
void CAniMixer::SetFrameSkipLevel(int nLevel)
{
    if (m_pEventSink)
    {
        m_nFrameSkipLimit = s_anFrameSkipByLevel[nLevel];
        m_nFrameSkip = s_anFrameSkipByLevel[nLevel];
    }
}

// 0xC53A60
void CAniMixer::ReleaseAnimation(CRTAnimation* pAnimation)
{
    if (pAnimation->m_flag84)
        g_poolRTAniCyclic.Delete(static_cast<CRTAniCyclic*>(pAnimation));      // 0xC535F0
    else
        g_poolRTAniOneShot.Delete(static_cast<CRTAniOneShot*>(pAnimation));    // 0xC53700
}

// 0xC53A90
void CAniMixer::BindAnimationTargets(CRTSkeleton* pSkeleton)
{
    for (AnimationList::iterator it = m_animations.begin(); it != m_animations.end(); ++it)
        (*it)->BindAnimationTargets(pSkeleton);
}

// 0xC53AE0
void CAniMixer::RemoveAnimation(DWORD /*dwKey*/, CPrimAnimation* pAnimation)
{
    AnimationList& playing = m_aniTypeLists[pAnimation->m_animation.m_dwHeader28 ? ANITYPE_CYCLIC : ANITYPE_ONESHOT];
    for (AnimationList::iterator it = playing.begin(); it != playing.end(); ++it)
    {
        if ((*it)->m_resource == pAnimation)
        {
            playing.erase(it);
            break;
        }
    }

    for (AnimationList::iterator it = m_animations.begin(); it != m_animations.end(); ++it)
    {
        if ((*it)->m_resource == pAnimation)
        {
            ReleaseAnimation(*it);
            m_animations.erase(it);
            return;
        }
    }
}

// 0xC53BF0
BOOL CAniMixer::StopOneShot(CRTAnimation* pAnimation, DWORD dwFadeOutTime)
{
    if (!pAnimation)
        return FALSE;

    AnimationList& playing = m_aniTypeLists[ANITYPE_ONESHOT];
    for (AnimationList::iterator it = playing.begin(); it != playing.end(); ++it)
    {
        if (*it != pAnimation)
            continue;
        if (dwFadeOutTime)
            static_cast<CRTAniOneShot*>(pAnimation)->StartFadeOut(dwFadeOutTime);   // 0xC73310
        else
            playing.erase(it);
        return TRUE;
    }
    return FALSE;
}

// 0xC53C90
void CAniMixer::StopAnimations(int nTypeMask, DWORD dwBindingKey)
{
    m_dwCycleTime = 0;
    m_dwCycleLength = 0;
    for (int nType = 0; nType < ANITYPE_NUM; ++nType)
    {
        if (!(nTypeMask & (1 << nType)))
            continue;
        AnimationList& playing = m_aniTypeLists[nType];
        for (AnimationList::iterator it = playing.begin(); it != playing.end(); )
        {
            CRTAnimation* pAnimation = *it;
            if (dwBindingKey && pAnimation->m_bindingKey != dwBindingKey)
            {
                ++it;
                continue;
            }
            pAnimation->Reset();   // slot 1
            it = playing.erase(it);
            ReportStopped(m_pEventSink, pAnimation);
        }
    }
}

// 0xC53DC0
BOOL CAniMixer::IsPlaying(int nAniType, CRTAnimation* pAnimation)
{
    AnimationList& playing = m_aniTypeLists[nAniType];
    for (AnimationList::iterator it = playing.begin(); it != playing.end(); ++it)
    {
        if (*it == pAnimation)
            return TRUE;
    }
    return FALSE;
}

// 0xC53E20
void CAniMixer::UpdateAnimationLayers(int /*nArg1*/, int /*nArg2*/)
{
    // The original walks both type lists and calls an empty function (0xC73130) with each of the
    // owner's first two channel records (+0x120, stride 0x1C) per animation: nothing happens.
}

// 0xC53E80
float CAniMixer::Update(DWORD dwElapsed)
{
    DrainDeferredStops();
    PerformancePanel::CpuScope groupTime(PerformancePanel::GroupAnim);
    float fMovement = 0.0f;
    float fSample = 0.0f;

    // The one-shot animations.
    AnimationList& oneShots = m_aniTypeLists[ANITYPE_ONESHOT];
    for (AnimationList::iterator it = oneShots.begin(); it != oneShots.end(); )
    {
        CRTAnimation* pAnimation = *it;
        const int nFlags = pAnimation->Update((int)dwElapsed, &fSample, (DWORD)m_pEventSink);   // slot 2
        if (nFlags & 1)
        {
            if (nFlags & 4)
                ReportStopped(m_pEventSink, pAnimation);
            if (pAnimation->m_modSet)   // the animation's modifier set
                pAnimation->m_modSet->RefreshModifiers();   // 0xC7B140
            if (!(nFlags & 2))
            {
                pAnimation->Reset();   // slot 1
                it = oneShots.erase(it);
                fMovement += fSample;
                continue;
            }
        }
        ++it;
        fMovement += fSample;
    }

    // The cyclic animations; those not driven by their own cursor (state 0) make up the common cycle.
    float fWeightSum = 0.0f;
    double dRateSum = 0.0;
    DWORD dwLengthSum = 0;
    AnimationList& cyclics = m_aniTypeLists[ANITYPE_CYCLIC];
    for (AnimationList::iterator it = cyclics.begin(); it != cyclics.end(); )
    {
        CRTAnimation* pAnimation = *it;
        const int nFlags = pAnimation->Update((int)dwElapsed, &fSample, (DWORD)m_pEventSink);   // slot 2
        if (nFlags & 1)
        {
            if (nFlags & 4)
                ReportStopped(m_pEventSink, pAnimation);
            if (!(nFlags & 2))
            {
                pAnimation->Reset();   // slot 1
                it = cyclics.erase(it);
                continue;
            }
        }
        else if (!pAnimation->m_state)
        {
            const float fWeight = pAnimation->m_blendWeight;
            fWeightSum += fWeight;
            dwLengthSum += (DWORD)(__int64)((double)pAnimation->m_resource->GetDuration() * fWeight);
            dRateSum = (double)dwElapsed * pAnimation->m_blendWeight * pAnimation->m_playbackRate + dRateSum;
        }
        ++it;
    }

    if (fWeightSum <= 0.0f)
    {
        m_dwCycleLength = 0;
    }
    else
    {
        m_dwCycleTime += (DWORD)(__int64)(dRateSum / fWeightSum);
        m_dwCycleLength = (DWORD)(__int64)((double)dwLengthSum / fWeightSum);
    }
    if (m_dwCycleLength)
    {
        if (m_dwCycleTime >= m_dwCycleLength)
            m_dwCycleTime %= m_dwCycleLength;
    }
    else
    {
        m_dwCycleTime = 0;
    }

    for (AnimationList::iterator it = cyclics.begin(); it != cyclics.end(); ++it)
    {
        CRTAniCyclic* pAnimation = static_cast<CRTAniCyclic*>(*it);
        pAnimation->AdvanceCycle(m_dwCycleTime, m_dwCycleLength, &fSample, m_pEventSink);   // 0xC74610
        if (!pAnimation->m_state)
            fMovement += fSample;
    }
    return fMovement;
}

// 0xC54200
void CAniMixer::ApplyAnimations(DWORD dwElapsed, int bOnlyDirty)
{
    PerformancePanel::CpuScope groupTime(PerformancePanel::GroupAnim);
    if (g_GlobalObj.m_bManyCharacters && m_nFrameSkipLimit && !bOnlyDirty &&
        m_aniTypeLists[ANITYPE_ONESHOT].empty() && !m_aniTypeLists[ANITYPE_CYCLIC].empty() &&
        m_pOwner->m_rotations.empty() && !m_pOwner->HasAnyTrailSource())
    {
        if (CrowdRender::SkipPose(m_nFrameSkip, m_nFrameSkipLimit, dwElapsed))
            return;
    }
    else
        m_nFrameSkip = 0;

    CyclePose::Forget(this);
    CRTSkeleton* pSkeleton = m_pOwner->m_pSkeleton;
    pSkeleton->ResetBlends(bOnlyDirty);   // 0xC4C3F0

    STransform7 key;
    key.quat[0] = 0.0f;
    key.quat[1] = 0.0f;
    key.quat[2] = 0.0f;
    key.quat[3] = 1.0f;
    SAnimSampleCursor cursor;

    // The one-shot animations at their own frame.
    CRTAnimation* pLastOneShot = NULL;
    AnimationList& oneShots = m_aniTypeLists[ANITYPE_ONESHOT];
    for (AnimationList::iterator it = oneShots.begin(); it != oneShots.end(); ++it)
    {
        CRTAnimation* pAnimation = *it;
        pLastOneShot = pAnimation;
        const DWORD dwFrame = pAnimation->GetStatus();   // slot 3
        const DWORD duration = pAnimation->m_resource->GetDuration();
        if (!duration) continue;
        cursor.dwTime = dwFrame % duration;
        if (pAnimation->m_resource->FindKeyframeSpan(cursor))
            BlendAnimationSockets(pAnimation, cursor, &key, bOnlyDirty);
    }
    if (pLastOneShot)
        pSkeleton->FlushBlends(bOnlyDirty);   // 0xC4C370

    // The cyclic animations at their own frame (state 1) or at the common cycle's position.
    CRTAnimation* pLastCyclic = NULL;
    AnimationList& cyclics = m_aniTypeLists[ANITYPE_CYCLIC];
    for (AnimationList::iterator it = cyclics.begin(); it != cyclics.end(); ++it)
    {
        CRTAnimation* pAnimation = *it;
        pLastCyclic = pAnimation;
        DWORD dwFrame;
        if (pAnimation->m_state)
            dwFrame = pAnimation->GetStatus();   // slot 3
        else if (m_dwCycleLength)
            dwFrame = (DWORD)(__int64)((double)pAnimation->m_resource->GetDuration() / (double)m_dwCycleLength
                                       * (double)m_dwCycleTime);
        else
            dwFrame = 0;
        const DWORD duration = pAnimation->m_resource->GetDuration();
        if (!duration) continue;
        cursor.dwTime = dwFrame % duration;
        if (!pAnimation->m_resource->FindKeyframeSpan(cursor))
        {
            // After the final authored key hold that key, never a previous layer's cursor.
            const CPrimAnimation::KeyTimeIndexMap& times = pAnimation->m_resource->m_keyTimeIndex;
            if (times.empty()) continue;
            cursor.nKey0 = cursor.nKey1 = times.rbegin()->second;
            cursor.fBlend = 0;
        }
        if (SharedTrack::IsGameThread() && PerformancePanel::CycleEnabled() && !bOnlyDirty && oneShots.empty() && cyclics.size()==1 &&
            m_nFrameSkipLimit && cursor.nKey0!=cursor.nKey1 && pAnimation->m_blendWeight==1.0f &&
            m_pOwner->m_rotations.empty() && !m_pOwner->HasAnyTrailSource())
        {
            CyclePose::Span& span=CyclePose::Slot(this);
            span.owner=this; span.clip=pAnimation; span.source=pAnimation->m_resource; span.key=cursor;
        }
        BlendAnimationSockets(pAnimation, cursor, &key, bOnlyDirty);
    }
    if (pLastCyclic)
        pSkeleton->FlushBlends(bOnlyDirty);   // 0xC4C370

    m_pOwner->UpdateNodeRotations((int)dwElapsed);   // 0xC2F850
    if (pLastOneShot || pLastCyclic)
        pSkeleton->EvaluateRootBranches(bOnlyDirty);   // 0xC4C320
}

// 0xC54630
void CAniMixer::Clear()
{
    CyclePose::Forget(this);
    for (AnimationList::iterator it = m_animations.begin(); it != m_animations.end(); ++it)
        ReleaseAnimation(*it);
    m_animations.clear();
    m_pOwner = NULL;
    m_dwCycleTime = 0;
    m_dwCycleLength = 0;
    m_aniTypeLists[ANITYPE_CYCLIC].clear();
    m_aniTypeLists[ANITYPE_ONESHOT].clear();
}

// 0xC549F0
CAniMixer::CAniMixer()
    : m_pOwner(NULL)
    , m_dwCycleLength(0)
    , m_dwCycleTime(0)
    , m_pEventSink(NULL)
    , m_nFrameSkip(0)
    , m_nFrameSkipLimit(0)
{
    // m_dw10 is left uninitialised; the three lists construct themselves.
}

// 0xC54860 (scalar deleting destructor 0xC549B0)
CAniMixer::~CAniMixer()
{
    Clear();
}

// 0xC550D0
CRTAnimation* CAniMixer::CreatePrimitiveAnimation(DWORD dwKey, CPrimAnimation* pAnimation, CRTSkeleton* pSkeleton)
{
    if (!pAnimation && !BSAssertDialog(97, s_szAniMixerFile, "pPrimAni"))
        __debugbreak();
    if (!pAnimation->m_loaded && !pAnimation->IsResourceReady())
        return NULL;

    CRTAnimation* pRuntime = NewAnimationFor(pAnimation);
    if (!pRuntime->InitializeUnbound((DWORD)m_pOwner, dwKey, pAnimation))   // slot 4
    {
        ReleaseAnimation(pRuntime);
        return NULL;
    }
    m_animations.push_back(pRuntime);
    if (pSkeleton)
        pRuntime->BindAnimationTargets(pSkeleton);   // 0xC758F0
    return pRuntime;
}

// 0xC551A0
CRTAnimation* CAniMixer::CreateAnimation(DWORD dwKey, const LString& strGroup, DWORD dwAniType, CRTSkeleton* pSkeleton)
{
    CRTGeometry* pGeometry = m_pOwner->FindRuntimeGeometry(dwKey);   // 0xC1F720
    PrimAniGroup* pGroup = pGeometry->m_resource->FindAnimGroup(strGroup);   // 0xBD68E0
    if (!pGroup)
        return NULL;
    SAniTypeEntry* pEntry = pGroup->FindAnimationType(dwAniType);   // 0xC0E950
    if (!pEntry || !pEntry->pAnimation)
        return NULL;

    CPrimAnimation* pAnimation = pEntry->pAnimation;
    if (!pAnimation->m_loaded && !pAnimation->IsResourceReady())
    {
        if (!BSAssertDialog(154, s_szAniMixerFile, "(%s) - Animation Loading Error.\r\n%s",
                            m_pOwner->m_generalInfo.name.c_str(), pAnimation->GetKey().c_str()))
            __debugbreak();
        return NULL;
    }

    CRTAnimation* pRuntime = NewAnimationFor(pAnimation);
    // The geometry's modifier set of the group, else of "default" (0xC3A9E0).
    DWORD dwTargets = pGeometry->FindNamedGeometryValueB(strGroup, dwAniType);
    if (!dwTargets)
        dwTargets = pGeometry->FindNamedGeometryValueB(LString("default"), dwAniType);

    if (!pRuntime->InitializeBound((DWORD)m_pOwner, dwKey, pEntry, reinterpret_cast<CRTModSet*>(dwTargets),
                                   strGroup, (int)dwAniType))   // slot 0
    {
        ReleaseAnimation(pRuntime);
        return NULL;
    }
    m_animations.push_back(pRuntime);   // 0xC55000
    if (pSkeleton)
        pRuntime->BindAnimationTargets(pSkeleton);   // 0xC758F0
    return pRuntime;
}

// 0xC55360
CRTAnimation* CAniMixer::PlayCyclic(CRTAniCyclic* pAnimation, float fTargetWeight, DWORD dwBlendTime, float fRate)
{
    if (!pAnimation)
        return NULL;

    AnimationList& cyclics = m_aniTypeLists[ANITYPE_CYCLIC];
    if (fTargetWeight == 0.0f)
    {
        // Fading to nothing: a playing animation just leaves the list.
        for (AnimationList::iterator it = cyclics.begin(); it != cyclics.end(); ++it)
        {
            if (*it == pAnimation)
            {
                cyclics.erase(it);
                return pAnimation;
            }
        }
    }

    // (The original calls an empty function, 0xC73130, for each of the owner's four channel records.)
    if (pAnimation->m_animationKind)
    {
        // "[%s] %s(%x) is not a cyclic animation. Please check." (CP949)
        if (!BSAssertDialog(315, s_szAniMixerFile,
                            "[%s] %s(%x) \xb4\xc2 \xb9\xdd\xba\xb9\xc7\xfc \xbf\xa1\xb4\xcf\xb8\xde\xc0\xcc\xbc\xc7\xc0\xcc \xbe\xc6\xb4\xd5\xb4\xcf\xb4\xd9. \xc8\xae\xc0\xce\xb9\xd9\xb6\xf8\xb4\xcf\xb4\xd9.",
                            m_pOwner->m_generalInfo.name.c_str(), pAnimation->m_resource->m_animation.m_strName.c_str(),
                            pAnimation))
            __debugbreak();
        return NULL;
    }

    if (IsPlaying(ANITYPE_CYCLIC, pAnimation))
        pAnimation->Reset();   // slot 1
    else
        cyclics.push_back(pAnimation);
    pAnimation->SetPlaybackRate(fRate);                    // 0xC72FD0
    pAnimation->SetBlendTarget(fTargetWeight, dwBlendTime);   // 0xC731A0
    return pAnimation;
}

// 0xC554E0
CRTAnimation* CAniMixer::PlayOneShot(CRTAniOneShot* pAnimation, DWORD dwFadeInTime, DWORD dwFadeOutTime)
{
    if (!pAnimation)
        return NULL;

    if (pAnimation->m_animationKind != 1)
    {
        // "[%s] is a cyclic animation type, not a one-shot animation. Please check." (CP949)
        if (!BSAssertDialog(474, s_szAniMixerFile,
                            "[%s]\xb4\xc2 \xbf\xa1\xb4\xcf\xb8\xde\xc0\xcc\xbc\xc7 \xc5\xb8\xc0\xd4\xc0\xcc \xb9\xdd\xba\xb9 \xbf\xa1\xb4\xcf\xb8\xde\xc0\xcc\xbc\xc7 \xc0\xd4\xb4\xcf\xb4\xd9. \xc8\xae\xc0\xce\xb9\xd9\xb6\xf8\xb4\xcf\xb4\xd9.",
                            pAnimation->m_resource->m_animation.m_strName.c_str()))
            __debugbreak();
        return NULL;
    }

    // (The original calls an empty function, 0xC73130, for each of the owner's four channel records.)
    pAnimation->Reset();   // slot 1
    if (!IsPlaying(ANITYPE_ONESHOT, pAnimation))
        m_aniTypeLists[ANITYPE_ONESHOT].push_back(pAnimation);
    pAnimation->SetFade(dwFadeInTime, dwFadeOutTime);   // 0xC732B0
    return pAnimation;
}

#include "FieldVisibility.h"

FieldVisibility::Pool FieldVisibility::terrain = {0};
FieldVisibility::ActorPool FieldVisibility::actors = {0};

static void CheckVisibilityAB()
{
    using namespace PerformancePanel;
    // A scene change must invalidate gameplay depth without overwriting an A/B pause.
    for (int paused=0; paused<2; ++paused)
    {
        FieldVisibility::SetPaused(paused != 0);
        FieldVisibility::terrain.active = FieldVisibility::actors.active = true;
        {
            FieldVisibility::IntroScope intro;
            CHECK(!FieldVisibility::terrain.active && !FieldVisibility::actors.active);
            CHECK(!FieldVisibility::AllowQueries());
            CHECK(FieldVisibility::KeepLargeScenery(false));
            CHECK(!FieldVisibility::KeepLargeScenery(true));
            { FieldVisibility::IntroScope nested; }
            CHECK(FieldVisibility::IntroActive());
        }
        CHECK(!FieldVisibility::IntroActive() && !FieldVisibility::KeepLargeScenery(false));
        CHECK(FieldVisibility::AllowQueries() == (paused == 0));
        CHECK(!FieldVisibility::terrain.active && !FieldVisibility::actors.active);
    }
    FieldVisibility::SetPaused(false);
    puts("PASS intro scope, large scenery, reflection and gameplay A/B restore");
    Counts zero = {0}, on = {0};
    on.actorQueries = 8;
    on.usersHidden = 4;
    on.mobsHidden = 2;
    on.terrainQueries = 6;
    on.terrainHidden = 3;
    on.equipmentHidden = 12;
    for (int mode=0; mode<2; ++mode)
    {
        const bool enabled = mode != 0;
        Monitor m;
        m.Reset(Monitor::WarmOn, Monitor::Occlusion);
        PerformanceLog::Context ctx = {"on",0,1,"test",320,180,0};
        CHECK(m.ValidConfig(enabled,enabled) && !m.ValidConfig(!enabled,enabled));
        FieldVisibility::terrain.active = FieldVisibility::actors.active = true;
        FieldVisibility::SetPaused(false,true);
        CHECK(!FieldVisibility::terrain.active && !FieldVisibility::actors.active);
        double parts[SampleCount] = {0};
        for (int i=0;i<990;++i)
        {
            CHECK(m.Running() && !m.PauseInstances());
            const bool b = i>=550;
            CHECK(m.PauseOcclusion()==b);
            FieldVisibility::SetPaused(m.PauseOcclusion());
            CHECK(FieldVisibility::Paused()==b);
            ctx.SetPhase(m,enabled,20+mode);
            CHECK(ctx.instances==enabled && ctx.occlusion!=b && !strcmp(ctx.test,"occlusion"));
            parts[GroupModel] = b ? 12 : 10;
            parts[GroupVisibility] = b ? 1 : 1.5;
            m.Sample(b ? 25 : 20,b ? 150 : 120,90,100,true,zero,b ? zero : on,15,0.3,parts);
        }
        CHECK(m.phase==Monitor::Result && !m.PauseInstances() && !m.PauseOcclusion());
        CHECK(m.CleanOff() && m.HasQueries() && m.GroupCoverage());
        CHECK(m.on.frames==500 && m.off.frames==400 && m.DrawDelta()==-30);
        CHECK(m.FpsDelta()==25 && m.on.GroupMs(GroupModel)-m.off.GroupMs(GroupModel)==-2);
        PerformanceLog::Summaries(m,ctx,enabled);
        m.off.actorQueries = 1;
        CHECK(!m.CleanOff());
        m.Reset(Monitor::WarmOff,Monitor::Occlusion);
        CHECK(!m.HasQueries() && !m.GroupCoverage());
        m.Sample(1001,0,0,0,false,zero,zero);
        FieldVisibility::SetPaused(m.PauseOcclusion());
        CHECK(!FieldVisibility::Paused() && m.phase==Monitor::Interrupted);
        m.Reset(Monitor::WarmOff);
        CHECK(m.PauseInstances() && !m.PauseOcclusion());
        ctx.SetPhase(m,true,22);
        CHECK(!ctx.instances && ctx.occlusion && !strcmp(ctx.test,"instancing"));
    }
    puts("PASS independent occlusion A/B, fixed instancing ON/OFF, cancellation and deltas");
}

static void CheckFieldMath()
{
    using namespace FieldVisibility;
    D3DXPLANE planes[6];
    unsigned seed = 37;
    for (int i=0; i<50000; ++i)
    {
        float b[6];
        for (int j=0; j<3; ++j)
        {
            seed = seed * 1664525u + 1013904223u;
            b[j] = (int)(seed % 2001) - 1000.0f;
            b[j+3] = b[j] + (float)(seed % 301);
        }
        bool old = true;
        for (int k=0; k<6; ++k)
        {
            float c[4];
            for (int j=0; j<4; ++j)
            {
                seed = seed * 1664525u + 1013904223u;
                c[j] = (int)(seed % 17) - 8.0f;
            }
            planes[k] = D3DXPLANE(c[0],c[1],c[2],c[3]);
            bool inside = false;
            for (int corner=0;corner<8;++corner)
                if (c[0]*b[corner&1 ? 3:0] + c[1]*b[corner&2 ? 4:1] +
                    c[2]*b[corner&4 ? 5:2] + c[3] >= 0)
                    inside = true;
            old = old && inside;
        }
        CHECK(Intersects(planes,b)==old);
    }
    const float bounds[] = {-10,-5,-10, 10,5,10};
    CHECK(DistanceSquared(bounds,D3DXVECTOR3(0,0,0))==0);
    CHECK(DistanceSquared(bounds,D3DXVECTOR3(13,9,0))==25);
    for (int l=1; l<=4; ++l)
    {
        float edge = 200.0f * (l+1);
        CHECK(Level(edge*edge,l-1)==l-1);
        CHECK(Level(edge*edge,l)==l);
        CHECK(Level((edge+20)*(edge+20),l-1)==l);
        CHECK(Level((edge-1)*(edge-1),l)==l-1);
    }
    float boxA[6], boxB[6];
    float pos[3] = {-3,0,205};
    D3DXVECTOR3 eye(0,0,0);
    CHECK(ActorBounds(pos,20,10,eye,boxA));
    CHECK(boxA[0] <= -38 && boxA[3] >= 32);
    pos[0] = -1;
    CHECK(ActorBounds(pos,20,10,eye,boxB) && !memcmp(boxA,boxB,sizeof(boxA)));
    pos[0] = 1;
    CHECK(ActorBounds(pos,20,10,eye,boxB) && memcmp(boxA,boxB,sizeof(boxA)));
    CHECK(!ActorBounds(pos,0,10,eye,boxB) && !ActorBounds(pos,20,600,eye,boxB));
    CHECK(!ActorBounds(pos,20,10,D3DXVECTOR3(0,0,200),boxB));
    puts("PASS 50000 frustum comparisons, nearest bounds, LOD and actor motion padding");
}

static void CheckFieldDepth()
{
    FieldVisibility::Pool pool = {0};
    IDirect3DSurface9* depth = NULL;
    OK(d->CreateDepthStencilSurface(WIDTH,HEIGHT,D3DFMT_D16,D3DMULTISAMPLE_NONE,0,TRUE,&depth,NULL));
    OK(d->SetDepthStencilSurface(depth));
    const D3DMATRIX identity = {1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};
    D3DMATRIX projection = identity;
    projection._11 = projection._22 = projection._33 = 0.01f;
    OK(d->SetTransform(D3DTS_PROJECTION,&projection));
    OK(d->SetTransform(D3DTS_VIEW,&identity));
    OK(d->SetFVF(D3DFVF_XYZRHW|D3DFVF_DIFFUSE));
    OK(d->SetRenderState(D3DRS_ZWRITEENABLE,TRUE));
    OK(d->SetRenderState(D3DRS_COLORWRITEENABLE,15));
    const float behind[] = {-40,-5,70,-20,5,80};
    const float front[] = {20,-5,20,40,5,30};
    for (int cycle=0;cycle<2;++cycle)
    {
        for (int i=1;i<=3;++i)
        {
            OK(d->Clear(0,NULL,D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER,0xff223344,0.5f,0));
            OK(d->BeginScene());
            unsigned draws = pool.Begin(d,i,1,true);
            CHECK(draws == (i==2 ? 2u:0u));
            CHECK(pool.Hidden(16,behind)==(i==3));
            CHECK(!pool.Hidden(32,front));
            OK(d->EndScene());
            DWORD state;
            OK(d->GetRenderState(D3DRS_COLORWRITEENABLE,&state)); CHECK(state==15);
            OK(d->GetRenderState(D3DRS_ZWRITEENABLE,&state)); CHECK(state==TRUE);
            OK(d->GetFVF(&state)); CHECK(state==(D3DFVF_XYZRHW|D3DFVF_DIFFUSE));
            Read(false);
            for (int k=0;k<WIDTH*HEIGHT;++k) CHECK(pixels[k]==0x223344);
        }
        if (cycle != 0) break;
        {
            FieldVisibility::IntroScope title;
            CHECK(!pool.Begin(d,4,1,FieldVisibility::AllowQueries()));
            CHECK(!pool.Hidden(16,behind));
        }
        CHECK(!pool.Begin(d,5,1,FieldVisibility::AllowQueries()));
        CHECK(!pool.Hidden(16,behind));
        puts("PASS intro ignores hidden result and gameplay resumes with fresh depth");
        pool.Release();
    }
    const float crossing[] = {-40,-5,1,-20,5,80};
    CHECK(!pool.Hidden(48,crossing));
    CHECK(!pool.Hidden(16,front));
    D3DMATRIX shifted = identity;
    shifted._41 = 1;
    OK(d->SetTransform(D3DTS_VIEW,&shifted));
    CHECK(!pool.Begin(d,4,1,true) && !pool.Hidden(16,behind));
    CHECK(!pool.Begin(d,5,1,false) && !pool.Hidden(16,behind));
    CHECK(!pool.Begin(d,6,2,true));
    for (unsigned n=1;n<=48;++n)
        CHECK(!pool.Hidden(n*16,behind));
    OK(d->BeginScene());
    CHECK(pool.Begin(d,7,2,true) == FieldVisibility::Pool::Budget);
    OK(d->EndScene());
    CHECK(!pool.Begin(d,8,3,true) && !pool.Hidden(16,behind));
    pool.Release();

    FieldVisibility::QueryPool<4,2,3> stable = {0};
    OK(d->SetTransform(D3DTS_VIEW,&identity));
    for (unsigned tick=1; tick<=21; ++tick)
    {
        OK(d->Clear(0,NULL,D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER,0xff223344,0.5f,0));
        OK(d->BeginScene());
        CHECK(stable.Begin(d,tick,1,true)==((tick==2 || tick==8 || tick==20) ? 1u : 0u));
        CHECK(!stable.Hidden(32,front));
        OK(d->EndScene());
        Read(false);
    }
    CHECK(!stable.Hidden(32,behind));
    OK(d->BeginScene());
    CHECK(stable.Begin(d,22,1,true)==1);
    OK(d->EndScene());
    stable.Release();
    puts("PASS visible query intervals 6/12, moved box immediate retry");

    FieldVisibility::ActorPool actors = {0};
    OK(d->SetTransform(D3DTS_VIEW,&identity));
    for (unsigned frame=1;frame<=3;++frame)
    {
        OK(d->Clear(0,NULL,D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER,0xff223344,0.5f,0));
        OK(d->BeginScene());
        CHECK(actors.Begin(d,frame,5,true)==(frame==2 ? 4u : 0u));
        CHECK(actors.Hidden(1,behind,100,200)==(frame==3));
        CHECK(actors.Hidden(2,behind,101,201)==(frame==3));
        CHECK(actors.Hidden(3,behind,102,202)==(frame==3));
        CHECK(!actors.Hidden(4,front,103,203));
        OK(d->EndScene());
        Read(false);
    }
    CHECK(!actors.Hidden(1,behind,999,200));
    CHECK(!actors.Hidden(2,behind,101,999));
    const float equipped[] = {-45,-10,40,-15,10,85};
    CHECK(!actors.Hidden(3,equipped,102,202));
    CHECK(!actors.Begin(d,4,6,true));
    for (unsigned a=1; a<=300; ++a)
        CHECK(!actors.Hidden(a,behind,100+a,500+a));
    OK(d->BeginScene());
    CHECK(actors.Begin(d,5,6,true)==FieldVisibility::ActorPool::Budget);
    OK(d->EndScene());
    FieldVisibility::SetPaused(true);
    CHECK(!actors.Begin(d,6,6,!FieldVisibility::Paused()) && !actors.Hidden(1,behind,101,501));
    CHECK(!pool.Begin(d,6,6,!FieldVisibility::Paused()) && !pool.Hidden(16,behind));
    FieldVisibility::SetPaused(false);
    CHECK(!actors.Begin(d,7,6,!FieldVisibility::Paused()) && !actors.Hidden(1,behind,101,501));
    actors.Release();
    puts("PASS actor occlusion, equipment expansion, identity reuse, budget and disable");
    OK(d->SetTransform(D3DTS_PROJECTION,&identity));
    OK(d->SetTransform(D3DTS_VIEW,&identity));
    OK(d->SetDepthStencilSurface(NULL));
    depth->Release();
    puts("PASS terrain depth, occluded/visible bounds, state restore and camera invalidation");
}

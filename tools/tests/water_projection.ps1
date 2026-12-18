$ErrorActionPreference='Stop'
Push-Location (Join-Path $PSScriptRoot '../..')
try {
    $world=Get-Content 'SilkroadOnline/Client/Landscape/MapEngine/SWorld.cpp' -Raw
    $start=$world.IndexOf('D3DXMATRIX matProjection;', $world.IndexOf('void SWorld::DrawWaterSurfaces('))
    if($start -lt 0){throw 'Missing reflection matrix'}
    $end=$world.IndexOf('const float kQuadSide', $start)
    $matrix=$world.Substring($start,$end-$start)
    $test=@'
static void CheckProjection(IDirect3DDevice9* d)
{
    // A ramp exposes a wrap as a sudden drop in red. Use the client camera-space
    // texture generation and projected COUNT3, without moving water distortion.
    IDirect3DTexture9* ramp=NULL;
    OK(d->CreateTexture(256,2,1,0,D3DFMT_A8R8G8B8,D3DPOOL_MANAGED,&ramp,NULL));
    D3DLOCKED_RECT lr;
    OK(ramp->LockRect(0,&lr,NULL,0));
    for(int y=0;y<2;++y)
        for(int x=0;x<256;++x)
            ((DWORD*)((BYTE*)lr.pBits+y*lr.Pitch))[x]=0xff000000|(x<<16);
    OK(ramp->UnlockRect(0));
    IDirect3DSurface9 *rt=NULL,*read=NULL;
    OK(d->GetRenderTarget(0,&rt));
    D3DSURFACE_DESC desc;
    OK(rt->GetDesc(&desc));
    OK(d->CreateOffscreenPlainSurface(desc.Width,desc.Height,desc.Format,D3DPOOL_SYSTEMMEM,&read,NULL));
    D3DXMATRIX identity;
    memset(&identity,0,sizeof(identity));
    identity._11=identity._22=identity._33=identity._44=1;
    OK(d->SetTransform(D3DTS_WORLD,&identity));
    OK(d->SetTransform(D3DTS_VIEW,&identity));
    OK(d->SetVertexShader(NULL));
    OK(d->SetPixelShader(NULL));
    OK(d->SetFVF(D3DFVF_XYZ));
    OK(d->SetRenderState(D3DRS_CULLMODE,D3DCULL_NONE));
    OK(d->SetRenderState(D3DRS_ZENABLE,FALSE));
    OK(d->SetRenderState(D3DRS_LIGHTING,FALSE));
    OK(d->SetRenderState(D3DRS_ALPHABLENDENABLE,FALSE));
    OK(d->SetTexture(0,ramp));
    OK(d->SetTextureStageState(0,D3DTSS_COLOROP,D3DTOP_SELECTARG1));
    OK(d->SetTextureStageState(0,D3DTSS_COLORARG1,D3DTA_TEXTURE));
    OK(d->SetTextureStageState(0,D3DTSS_ALPHAOP,D3DTOP_DISABLE));
    OK(d->SetTextureStageState(1,D3DTSS_COLOROP,D3DTOP_DISABLE));
    OK(d->SetSamplerState(0,D3DSAMP_ADDRESSU,D3DTADDRESS_WRAP));
    OK(d->SetSamplerState(0,D3DSAMP_MINFILTER,D3DTEXF_POINT));
    OK(d->SetSamplerState(0,D3DSAMP_MAGFILTER,D3DTEXF_POINT));
    OK(d->SetTextureStageState(0,D3DTSS_TEXCOORDINDEX,D3DTSS_TCI_CAMERASPACEPOSITION));
    OK(d->SetTextureStageState(0,D3DTSS_TEXTURETRANSFORMFLAGS,D3DTTFF_COUNT3|D3DTTFF_PROJECTED));
    const int sizes[][2]={{4,3},{1610,933},{16,9},{2560,1080},{32,9}};
    for(int i=0;i<5;++i) {
        float aspect=(float)sizes[i][0]/sizes[i][1];
        SGFXCamera m_camera2;
        memset(&m_camera2,0,sizeof(m_camera2));
        D3DXMATRIX& p=m_camera2.matProj;
        p._22=1.73205081f;
        p._11=p._22/aspect;
        p._33=1.01f;p._34=1;p._43=-0.101f;
        OK(d->SetTransform(D3DTS_PROJECTION,&p));
        float x=2.1f/p._11;
        float quad[4][3]={{-x,2,2},{x,2,2},{-x,-2,2},{x,-2,2}};
        int wraps[2]={0,0};
        for(int fixed=0;fixed<2;++fixed){
            MATRIX_FROM_CLIENT
            if(!fixed)matProjection._11=0.65f;
            matProjection._22=0.8f;matProjection._32=-0.52f;
            OK(d->SetTransform(D3DTS_TEXTURE0,&matProjection));
            OK(d->Clear(0,NULL,D3DCLEAR_TARGET,0,1,0));
            OK(d->BeginScene());
            OK(d->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,2,quad,sizeof(quad[0])));
            OK(d->EndScene());
            OK(d->GetRenderTargetData(rt,read));
            OK(read->LockRect(&lr,NULL,D3DLOCK_READONLY));
            DWORD* row=(DWORD*)((BYTE*)lr.pBits+(desc.Height/2)*lr.Pitch);
            int last=-1;
            for(UINT col=1;col<desc.Width-1;++col) {
                int red=(row[col]>>16)&255;
                if(last-red>128)++wraps[fixed];
                if(fixed)CHECK(abs(red-int(256*col/desc.Width))<=2);
                last=red;
            }
            OK(read->UnlockRect());
        }
        printf("Projection %d:%d wraps old=%d new=%d\n",sizes[i][0],sizes[i][1],wraps[0],wraps[1]);
        CHECK(!wraps[1] && (!i || wraps[0]>=2));
    }
    OK(d->SetTexture(0,NULL));
    read->Release();rt->Release();ramp->Release();
}
'@
    $test=$test.Replace('MATRIX_FROM_CLIENT',$matrix)
    $code=Get-Content tools/tests/world_post.cpp -Raw
    if(!$code.Contains('int main(') -or !$code.Contains('    d->Release();')){throw 'world_post test entry changed'}
    $code=$code.Replace('int main(', $test+"`nint main(").Replace('    d->Release();',"    CheckProjection(d);`n    d->Release();")
    New-Item build/tests/pr72 -ItemType Directory -Force|Out-Null
    Set-Content build/tests/pr72/projection.cpp $code -Encoding ascii
    cmd.exe /d /c "call toolchain\env.cmd && cl /nologo /MT /EHsc /Itools\tests /Itoolchain\dxsdk\Include /ISilkroadOnline\Client\Landscape\MapEngine /ISilkroadOnline\Client\client\Engine_3D /Fobuild\tests\pr72\ /Febuild\tests\pr72\projection.exe build\tests\pr72\projection.cpp SilkroadOnline\Client\client\Core\SDisplayConfig.cpp toolchain\dxsdk\Lib\x86\d3d9.lib user32.lib"
    if($LASTEXITCODE){throw 'Projection build failed'}
    & ./build/tests/pr72/projection.exe
    if($LASTEXITCODE){throw 'D3D9 test failed'}
    & ./build/tests/pr72/projection.exe --on12
    if($LASTEXITCODE){throw 'D3D9On12 test failed'}
} finally {Pop-Location}

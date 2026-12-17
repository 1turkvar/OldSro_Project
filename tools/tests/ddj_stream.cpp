#include "GFXFileManager/GFXFileManager.h"
#include "DDJTexture.h"
#include "DDJStream.h"
#include <d3dx9.h>
#include <stdio.h>
#include <vector>

#define CHECK(x) do { if (!(x)) { printf("FAIL %d %s\n",__LINE__,#x); return 1; } } while (0)

static int __cdecl report(int,const char* text,const char*) {
    puts(text ? text : "archive error");
    return 1;
}

struct TestContext {
    HMODULE lib;
    IFileManager* fm;
    PFN_GFXDLL_RELEASE_OBJECT release;
    HANDLE file;
    IDirect3D9* api;
    IDirect3DDevice9* device;
    IDirect3DTexture9* texture;
    TestContext():lib(NULL),fm(NULL),release(NULL),file(INVALID_HANDLE_VALUE),
        api(NULL),device(NULL),texture(NULL) {}
    ~TestContext() {
        SetScratchBuffer(NULL,0);
        if(texture) texture->Release();
        if(device) device->Release();
        if(api) api->Release();
        if(fm) {
            if(file && file!=INVALID_HANDLE_VALUE) fm->Close(file);
            if(fm->IsOpen()) fm->CloseContainer();
            release(fm);
        }
        if(lib) FreeLibrary(lib);
    }
};

int main() {
    std::vector<BYTE> scratch(4*1024*1024);
    TestContext t;
    char path[MAX_PATH];
    DWORD len=GetFullPathNameA("BinOut\\Client_Bin\\GFXFileManager.dll",MAX_PATH,path,NULL);
    CHECK(len && len<MAX_PATH);
    t.lib=LoadLibraryA(path);
    CHECK(t.lib);
    PFN_GFXDLL_CREATE_OBJECT create=(PFN_GFXDLL_CREATE_OBJECT)GetProcAddress(t.lib,"GFXDllCreateObject");
    t.release=(PFN_GFXDLL_RELEASE_OBJECT)GetProcAddress(t.lib,"GFXDllReleaseObject");
    CHECK(create && t.release);
    create(1,&t.fm,GFXDLL_INTERFACE_VERSION);
    CHECK(t.fm);
    t.fm->SetCallback(report);
    CHECK(t.fm->OpenContainer("BinOut\\Client_Bin\\Media.pk2","169841",0));
    t.api=Direct3DCreate9(D3D_SDK_VERSION);
    CHECK(t.api);
    D3DPRESENT_PARAMETERS pp={};
    pp.Windowed=TRUE;
    pp.hDeviceWindow=GetDesktopWindow();
    pp.SwapEffect=D3DSWAPEFFECT_DISCARD;
    pp.BackBufferWidth=pp.BackBufferHeight=64;
    CHECK(SUCCEEDED(t.api->CreateDevice(0,D3DDEVTYPE_HAL,pp.hDeviceWindow,
        D3DCREATE_SOFTWARE_VERTEXPROCESSING,&pp,&t.device)));
    DWORD size=0;
    CHECK(!DDJStream::Size(t.fm,NULL,size));
    CHECK(!DDJStream::Read(NULL,INVALID_HANDLE_VALUE,12,&scratch[0],scratch.size()));
    unsigned stale=0;
    for(int i=1;i<=10;++i) {
        sprintf_s(path,sizeof(path),"interface\\loading\\start_loading_%02d.ddj",i);
        t.file=t.fm->Open(path,GENERIC_READ,0);
        CHECK(t.file && t.file!=INVALID_HANDLE_VALUE);
        DWORD bytes=t.fm->GetFileSize(t.file,NULL),got=0,declared=0;
        CHECK(bytes>=24 && bytes-12<=scratch.size());
        CHECK(t.fm->Seek(t.file,12,FILE_BEGIN)==12);
        CHECK(t.fm->Read(t.file,&declared,4,&got) && got==4);
        if(declared>bytes-12) ++stale;
        std::vector<BYTE> payload(bytes-20);
        CHECK(t.fm->Seek(t.file,20,FILE_BEGIN)==20);
        CHECK(t.fm->Read(t.file,&payload[0],bytes-20,&got) && got==bytes-20);
        D3DXIMAGE_INFO info={};
        CHECK(SUCCEEDED(D3DXGetImageInfoFromFileInMemory(&payload[0],bytes-20,&info)));
        for(int flag=0;flag<=1;++flag) {
            CHECK(t.fm->Seek(t.file,12,FILE_BEGIN)==12);
            SetScratchBuffer(&scratch[0],(int)scratch.size());
            SDDJRecord* record=(SDDJRecord*)&scratch[0];
            record->nSize=flag?12:0;
            t.texture=CreateTextureFromDDJStream(t.device,t.fm,t.file,flag);
            CHECK(t.texture && record->GetImageSize()==bytes-20);
            CHECK(!memcmp(record->abyImage,&payload[0],bytes-20));
            D3DSURFACE_DESC desc;
            CHECK(SUCCEEDED(t.texture->GetLevelDesc(0,&desc)));
            if(i==1) printf("DDJ flag=%d file=%ux%u loaded=%ux%u\n",flag,
                info.Width,info.Height,desc.Width,desc.Height);
            if(flag) {
                // The legacy default loader may round dimensions to powers of two.
                IDirect3DTexture9* direct=NULL;
                CHECK(SUCCEEDED(D3DXCreateTextureFromFileInMemory(t.device,&payload[0],bytes-20,&direct)));
                D3DSURFACE_DESC expected;
                HRESULT hr=direct->GetLevelDesc(0,&expected);
                UINT levels=direct->GetLevelCount();
                direct->Release();
                CHECK(SUCCEEDED(hr) && desc.Width==expected.Width && desc.Height==expected.Height);
                CHECK(desc.Format==expected.Format && t.texture->GetLevelCount()==levels);
            } else {
                CHECK(desc.Width==info.Width && desc.Height==info.Height && desc.Format==info.Format);
            }
            t.texture->Release();
            t.texture=NULL;
        }
        if(i==1) {
            CHECK(t.fm->Seek(t.file,12,FILE_BEGIN)==12);
            SetScratchBuffer(&scratch[0],7);
            CHECK(!CreateTextureFromDDJStream(t.device,t.fm,t.file,FALSE));
            CHECK(t.fm->Seek(t.file,bytes-2,FILE_BEGIN)==bytes-2);
            CHECK(!DDJStream::Size(t.fm,t.file,size));
        }
        t.fm->Close(t.file);
        t.file=INVALID_HANDLE_VALUE;
    }
    printf("PASS 20 DDJ loads, %u stale sizes, short header, invalid handle and small buffer\n",stale);
    return 0;
}

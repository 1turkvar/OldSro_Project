#pragma once
#include "Document.h"

template<class T> inline void releaseCom(T*& p) { if(p) { p->Release(); p=NULL; } }
typedef std::vector<Vertex> Triangles;
typedef std::map<WORD,Triangles> Layers;
typedef std::map<Path,IDirect3DTexture9*> TextureMap;
typedef std::map<DWORD,Model> Models;

class Scene {
    IDirect3D9* api;
    IDirect3DDevice9* device;
    IDirect3DSurface9 *target,*depth,*pixels;
    int width,height,region;
    Text archive;
    MapPack data;
    Names tiles,names;
    Models models;
    TextureMap textures;
    Layers layers,adjacent;
    Instances nearby;
    Bytes lastObjects;
    D3DXMATRIX view,proj;
    D3DXVECTOR3 eye,focus;
    bool terrainChanged,cached;
    D3DXVECTOR3 lastFocus;
    float lastYaw,lastPitch,lastDistance;
    bool lastVisible;
    int lastChoice;
    void freeTargets() {
        releaseCom(pixels); releaseCom(depth); releaseCom(target);
        width=height=0; cached=false;
    }
    void clearRegion() {
        if(device) device->SetTexture(0,NULL);
        for(TextureMap::iterator it=textures.begin();it!=textures.end();++it) releaseCom(it->second);
        textures.clear(); models.clear(); items.clear(); layers.clear(); lastObjects.clear();
        adjacent.clear(); nearby.clear(); neighborCount=0;
        cached=false; region=-1; chosen=-1; tileCount=modelCount=drawn=failed=0; terrainChanged=true;
    }
    bool initialize(HWND hwnd,int w,int h) {
        if(!api) api=Direct3DCreate9(D3D_SDK_VERSION);
        if(!api) { failure=1; return false; }
        if(device && device->TestCooperativeLevel()!=D3D_OK) shutdown();
        if(!api) { failure=1; return false; }
        if(!device) {
            D3DPRESENT_PARAMETERS pp={0};
            pp.Windowed=TRUE; pp.SwapEffect=D3DSWAPEFFECT_DISCARD;
            pp.hDeviceWindow=hwnd; pp.BackBufferWidth=pp.BackBufferHeight=1;
            pp.BackBufferFormat=D3DFMT_UNKNOWN;
            if(FAILED(api->CreateDevice(0,D3DDEVTYPE_HAL,hwnd,D3DCREATE_HARDWARE_VERTEXPROCESSING|
                D3DCREATE_FPU_PRESERVE,&pp,&device)) &&
               FAILED(failure=api->CreateDevice(0,D3DDEVTYPE_HAL,hwnd,D3DCREATE_SOFTWARE_VERTEXPROCESSING|
                D3DCREATE_FPU_PRESERVE,&pp,&device))) return false;
        }
        if(w==width && h==height) return true;
        freeTargets();
        if(FAILED(failure=device->CreateRenderTarget(w,h,D3DFMT_X8R8G8B8,D3DMULTISAMPLE_NONE,0,FALSE,&target,NULL)) ||
           (FAILED(device->CreateDepthStencilSurface(w,h,D3DFMT_D24S8,D3DMULTISAMPLE_NONE,0,TRUE,&depth,NULL)) &&
            FAILED(failure=device->CreateDepthStencilSurface(w,h,D3DFMT_D16,D3DMULTISAMPLE_NONE,0,TRUE,&depth,NULL))) ||
           FAILED(failure=device->CreateOffscreenPlainSurface(w,h,D3DFMT_X8R8G8B8,D3DPOOL_SYSTEMMEM,&pixels,NULL))) {
            freeTargets(); return false;
        }
        width=w; height=h;
        return true;
    }
    IDirect3DTexture9* texture(const MapPack& pack,const Path& path) {
        if(path.empty()) return NULL;
        TextureMap::iterator it=textures.find(path);
        if(it!=textures.end()) return it->second;
        IDirect3DTexture9*& result=textures[path];
        Bytes bytes;
        const size_t start=12+SDDJRecord::HEADER_SIZE;
        if(pack.read(path,bytes) && bytes.size()>start+124 && !memcmp(&bytes[0],"JMXVDDJ 1000",12) &&
           !memcmp(&bytes[start],"DDS ",4)) {
            DWORD recordSize=0;
            memcpy(&recordSize,&bytes[12],4);
            if(recordSize>SDDJRecord::HEADER_SIZE && recordSize<=bytes.size()-12)
                D3DXCreateTextureFromFileInMemoryEx(device,&bytes[start],recordSize-SDDJRecord::HEADER_SIZE,
                    D3DX_DEFAULT,D3DX_DEFAULT,D3DX_DEFAULT,0,D3DFMT_UNKNOWN,D3DPOOL_MANAGED,
                    D3DX_DEFAULT,D3DX_DEFAULT,0,NULL,NULL,&result);
        }
        if(!result) ++failed;
        return result;
    }
    void neighbors(const MapPack& pack,const Document& doc) {
        Text folder=doc.path.substr(0,doc.path.find_last_of(L"\\"));
        folder=folder.substr(0,folder.find_last_of(L"\\"))+L"\\";
        for(int dz=-1;dz<=1;++dz) for(int dx=-1;dx<=1;++dx) {
            int x=(region&255)+dx,z=(region>>8)+dz;
            if((!dz && !dx) || x<0 || z<0 || x>255 || z>255) continue;
            int id=z*256+x;
            if(!pack.has(id)) continue;
            Text file=folder+regionPath(id);
            Terrain t;
            if(!readTerrain(file,t) && !pack.load(id,t)) continue;
            ++neighborCount;
            buildTerrain(t,adjacent,dx*1920.f,dz*1920.f);
            Bytes o;
            Instances list;
            if(!readObjects(pack,id,objectFile(file),false,o) || !placements(o,region,list)) continue;
            for(size_t i=0;i<list.size();++i)
                if(list[i].record.wRegionId==id) nearby.push_back(list[i]);
        }
    }
    void prepare(const MapPack& pack,const Text& source,const Document& doc) {
        if(archive!=source) {
            clearRegion(); archive=source;
            catalog(pack,true,tiles); catalog(pack,false,names);
            dataReady=data.open(source.substr(0,source.find_last_of(L"\\")+1)+L"Data.pk2",true);
        }
        bool reload=region!=doc.id;
        if(reload) {
            clearRegion(); region=doc.id;
            home(doc);
            neighbors(pack,doc);
        }
        if(reload || lastObjects!=doc.objects) {
            lastObjects=doc.objects;
            items.clear();
            if(!lastObjects.empty()) placements(lastObjects,region,items);
            std::map<DWORD,size_t> seen;
            for(size_t k=0;k<items.size();++k) seen[items[k].record.GetCacheKey()]=k;
            for(size_t j=0;j<nearby.size();++j) {
                DWORD key=nearby[j].record.GetCacheKey();
                if(seen.count(key)) items[seen[key]]=nearby[j];
                else items.push_back(nearby[j]);
            }
            drawn=0;
            for(size_t i=0;i<items.size() && dataReady;++i) {
                DWORD id=items[i].record.dwNameIndex;
                if(!models.count(id)) {
                    Model& model=models[id];
                    if(names.count(id) && readModel(data,names[id],model)) ++modelCount;
                }
                if(!models[id].empty()) ++drawn;
            }
            if(chosen>=int(items.size())) chosen=-1;
        }
        if(terrainChanged) {
            layers.clear(); buildTerrain(doc.data,layers,0,0); terrainChanged=false;
        }
    }
    void buildTerrain(const Terrain& t,Layers& output,float offsetX,float offsetZ) {
        const float scales[]={1,.5f,.25f,2,4};
        const int ox[]={0,0,1,0,1,1},oz[]={0,1,1,0,1,0};
        for(int z=0;z<96;++z) for(int x=0;x<96;++x) {
            if(t.blocks[z/16*6+x/16].byFlags&SBlockMapData::FLAG_NO_TERRAIN) continue;
            for(int tri=0;tri<6;tri+=3) {
                Vertex v[3]; WORD tex[3];
                for(int i=0;i<3;++i) {
                    int a=x+ox[tri+i],b=z+oz[tri+i];
                    tex[i]=t.at(a,b).wTexture;
                    v[i].point=D3DXVECTOR3(a*20.f+offsetX,t.height(a,b),b*20.f+offsetZ);
                    double dx=double(t.height(a+1,b))-t.height(a-1,b);
                    double dz=double(t.height(a,b+1))-t.height(a,b-1);
                    int l=limit(int(193+80*(dx-dz+30)/sqrt(1600+dx*dx+dz*dz)),92,255);
                    v[i].tint=D3DCOLOR_XRGB(l,l,l);
                }
                for(int k=0;k<3;++k) {
                    WORD key=tex[k];
                    if((k>0 && key==tex[0]) || (k>1 && key==tex[1])) continue;
                    float scale=(key>>13)<5?scales[key>>13]:1.f;
                    Triangles& out=output[key];
                    for(int j=0;j<3;++j) {
                        Vertex copy=v[j];
                        copy.u=copy.point.x*scale/80; copy.v=copy.point.z*scale/80;
                        if(tex[j]!=key) copy.tint=0xff000000;
                        out.push_back(copy);
                    }
                }
            }
        }
    }
    void camera() {
        D3DXVECTOR3 up(0,1,0);
        eye=focus+distance*D3DXVECTOR3(sinf(yaw)*cosf(pitch),sinf(pitch),-cosf(yaw)*cosf(pitch));
        D3DXMatrixLookAtLH(&view,&eye,&focus,&up);
        D3DXMatrixPerspectiveFovLH(&proj,D3DX_PI/3,float(width)/height,5.f,12000.f);
        device->SetTransform(D3DTS_VIEW,&view); device->SetTransform(D3DTS_PROJECTION,&proj);
    }
    D3DXMATRIX world(const Placement& obj) const {
        D3DXMATRIX m;
        D3DXMatrixRotationY(&m,-obj.record.fYaw);
        m._41=obj.position.x; m._42=obj.position.y; m._43=obj.position.z;
        return m;
    }
    void drawGround(const MapPack& pack,Layers& ground) {
        D3DXMATRIX m; D3DXMatrixIdentity(&m);
        device->SetTransform(D3DTS_WORLD,&m);
        device->SetTexture(0,NULL);
        // Write depth before adding the three barycentric texture contributions.
        device->SetRenderState(D3DRS_TEXTUREFACTOR,0xff000000);
        device->SetTextureStageState(0,D3DTSS_COLOROP,D3DTOP_SELECTARG1);
        device->SetTextureStageState(0,D3DTSS_COLORARG1,D3DTA_TFACTOR);
        for(Layers::iterator it=ground.begin();it!=ground.end();++it)
            device->DrawPrimitiveUP(D3DPT_TRIANGLELIST,it->second.size()/3,&it->second[0],sizeof(Vertex));
        device->SetTextureStageState(0,D3DTSS_COLORARG1,D3DTA_TEXTURE);
        device->SetTextureStageState(0,D3DTSS_COLOROP,D3DTOP_MODULATE);
        device->SetRenderState(D3DRS_ZWRITEENABLE,FALSE);
        device->SetRenderState(D3DRS_ALPHABLENDENABLE,TRUE);
        device->SetRenderState(D3DRS_SRCBLEND,D3DBLEND_ONE);
        device->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_ONE);
        for(Layers::iterator it=ground.begin();it!=ground.end();++it) {
            Path path=tiles[it->first&1023];
            IDirect3DTexture9* tex=path.empty()?NULL:texture(pack,"tile2d/"+path);
            if(tex) ++tileCount;
            device->SetTexture(0,tex);
            device->DrawPrimitiveUP(D3DPT_TRIANGLELIST,it->second.size()/3,&it->second[0],sizeof(Vertex));
        }
        device->SetRenderState(D3DRS_ALPHABLENDENABLE,FALSE);
        device->SetRenderState(D3DRS_ZWRITEENABLE,TRUE);
    }
    void drawModels() {
        device->SetRenderState(D3DRS_ALPHAFUNC,D3DCMP_GREATER);
        device->SetRenderState(D3DRS_ALPHAREF,100);
        device->SetRenderState(D3DRS_TEXTUREFACTOR,0xff55ffbe);
        for(size_t i=0;i<items.size();++i) {
            Model& model=models[items[i].record.dwNameIndex];
            if(model.empty()) continue;
            D3DXMATRIX m=world(items[i]);
            device->SetTransform(D3DTS_WORLD,&m);
            if(int(i)==chosen) device->SetTextureStageState(0,D3DTSS_COLORARG2,D3DTA_TFACTOR);
            for(size_t j=0;j<model.size();++j) {
                Mesh& mesh=model[j];
                IDirect3DTexture9* tex=texture(data,mesh.mat.texture);
                device->SetTexture(0,tex);
                device->SetRenderState(D3DRS_ALPHATESTENABLE,tex && mesh.mat.cutout);
                device->DrawIndexedPrimitiveUP(D3DPT_TRIANGLELIST,0,mesh.verts.size(),mesh.indices.size()/3,
                    &mesh.indices[0],D3DFMT_INDEX16,&mesh.verts[0],sizeof(Vertex));
            }
            if(int(i)==chosen) device->SetTextureStageState(0,D3DTSS_COLORARG2,D3DTA_DIFFUSE);
        }
        device->SetRenderState(D3DRS_ALPHATESTENABLE,FALSE);
    }
    void ring(HDC dc,RECT r,const Terrain& t,int x,int z,int radius) {
        if(x<0 || objectMode) return;
        D3DXMATRIX id; D3DXMatrixIdentity(&id);
        D3DVIEWPORT9 vp={0,0,width,height,0,1};
        POINT points[65];
        for(int k=0;k<=64;++k) {
            float a=k*D3DX_PI/32;
            float u=x+cosf(a)*radius,v=z+sinf(a)*radius;
            D3DXVECTOR3 worldPoint(u*20,t.height(int(u+.5f),int(v+.5f))+1,v*20),screen;
            D3DXVec3Project(&screen,&worldPoint,&vp,&proj,&view,&id);
            if(screen.z<0 || screen.z>1 || !_finite(screen.x) || !_finite(screen.y)) return;
            points[k].x=r.left+int(screen.x); points[k].y=r.top+int(screen.y);
        }
        int state=SaveDC(dc);
        IntersectClipRect(dc,r.left,r.top,r.right,r.bottom);
        HPEN p=CreatePen(PS_SOLID,2,RGB(255,220,90));
        HGDIOBJ old=SelectObject(dc,p);
        Polyline(dc,points,65);
        SelectObject(dc,old); DeleteObject(p);
        RestoreDC(dc,state);
    }
public:
    HRESULT failure;
    Instances items;
    int chosen,tileCount,modelCount,drawn,failed,neighborCount;
    bool dataReady,objectMode,visible;
    float yaw,pitch,distance;
    Scene():api(NULL),device(NULL),target(NULL),depth(NULL),pixels(NULL),width(0),height(0),
        region(-1),terrainChanged(true),cached(false),failure(0),chosen(-1),tileCount(0),modelCount(0),drawn(0),failed(0),neighborCount(0),
        dataReady(false),objectMode(false),visible(true),yaw(0),pitch(.7f),distance(1900) {}
    ~Scene() { shutdown(); }
    void shutdown() { clearRegion(); freeTargets(); releaseCom(device); releaseCom(api); }
    void changed() { terrainChanged=true; }
    void thumbnail(HDC dc,int x,int y,const MapPack& pack,int id) {
        if(!device || !tiles.count(id)) return;
        IDirect3DTexture9* tex=texture(pack,"tile2d/"+tiles[id]);
        if(!tex) return;
        IDirect3DSurface9 *src=NULL,*dst=NULL;
        if(SUCCEEDED(tex->GetSurfaceLevel(0,&src)) &&
           SUCCEEDED(device->CreateOffscreenPlainSurface(48,48,D3DFMT_X8R8G8B8,D3DPOOL_SYSTEMMEM,&dst,NULL)) &&
           SUCCEEDED(D3DXLoadSurfaceFromSurface(dst,NULL,NULL,src,NULL,NULL,D3DX_FILTER_LINEAR,0))) {
            D3DLOCKED_RECT bits;
            if(SUCCEEDED(dst->LockRect(&bits,NULL,D3DLOCK_READONLY))) {
                BITMAPINFO bi={0};
                bi.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
                bi.bmiHeader.biPlanes=1; bi.bmiHeader.biBitCount=32;
                bi.bmiHeader.biWidth=bits.Pitch/4; bi.bmiHeader.biHeight=-48;
                SetDIBitsToDevice(dc,x,y,48,48,0,0,0,48,bits.pBits,&bi,DIB_RGB_COLORS);
                dst->UnlockRect();
            }
        }
        releaseCom(dst); releaseCom(src);
    }
    int nextTile(const MapPack& pack,int id,int step) const {
        for(int i=1;i<=1024;++i) {
            int candidate=(id+i*step+1024)%1024;
            Names::const_iterator it=tiles.find(candidate);
            if(it!=tiles.end() && pack.contains("tile2d/"+it->second)) return candidate;
        }
        return -1;
    }
    Text tileName(int id) const {
        Names::const_iterator it=tiles.find(id);
        if(it==tiles.end()) return L"Doku seçin";
        return Text(it->second.begin(),it->second.end());
    }
    void home(const Document& doc) {
        focus=D3DXVECTOR3(960,doc.data.height(48,48),960);
        yaw=.20f; pitch=.76f; distance=1800;
        float high=focus.y,low=focus.y;
        for(int z=0;z<=96;++z) for(int x=0;x<=96;++x) {
            high=std::max(high,doc.data.height(x,z));
            low=std::min(low,doc.data.height(x,z));
        }
        if(high-low>350) {
            focus.y=low*.45f+high*.55f;
            pitch=1.03f; distance=2200.f+(high-low)*.35f;
        }
    }
    void pan(float x,float z,const Terrain& t) {
        focus.x=std::max(0.f,std::min(1920.f,focus.x+x*cosf(yaw)-z*sinf(yaw)));
        focus.z=std::max(0.f,std::min(1920.f,focus.z+x*sinf(yaw)+z*cosf(yaw)));
        focus.y=t.height(int(focus.x/20+.5f),int(focus.z/20+.5f));
    }
    Text selectedName() {
        if(chosen<0 || chosen>=int(items.size())) return L"Nesne seçin";
        Path path=names[items[chosen].record.dwNameIndex];
        path=path.substr(path.find_last_of('/')+1);
        return Text(path.begin(),path.end());
    }
    bool render(HWND hwnd,HDC dc,RECT r,const MapPack& pack,const Text& source,const Document& doc,
                int x,int z,int radius) {
        if(!initialize(hwnd,r.right-r.left,r.bottom-r.top)) return false;
        if(!cached || terrainChanged || region!=doc.id || source!=archive || lastObjects!=doc.objects ||
           focus!=lastFocus || yaw!=lastYaw || pitch!=lastPitch || distance!=lastDistance ||
           chosen!=lastChoice || visible!=lastVisible) {
            cached=false;
            prepare(pack,source,doc);
            if(!drawFrame(pack)) return false;
            lastFocus=focus; lastYaw=yaw; lastPitch=pitch; lastDistance=distance;
            lastChoice=chosen; lastVisible=visible; cached=true;
        }
        if(!copyFrame(dc,r)) return false;
        ring(dc,r,doc.data,x,z,radius);
        return true;
    }
    bool drawFrame(const MapPack& pack) {
        if(FAILED(failure=device->SetRenderTarget(0,target)) || FAILED(failure=device->SetDepthStencilSurface(depth))) return false;
        device->Clear(0,NULL,D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER,0xffadc8df,1,0);
        if(FAILED(failure=device->BeginScene())) return false;
        camera();
        device->SetFVF(D3DFVF_XYZ|D3DFVF_DIFFUSE|D3DFVF_TEX1);
        device->SetRenderState(D3DRS_ZENABLE,TRUE);
        device->SetRenderState(D3DRS_ZFUNC,D3DCMP_LESSEQUAL);
        device->SetRenderState(D3DRS_CULLMODE,D3DCULL_NONE);
        device->SetRenderState(D3DRS_LIGHTING,FALSE);
        device->SetSamplerState(0,D3DSAMP_MINFILTER,D3DTEXF_LINEAR);
        device->SetSamplerState(0,D3DSAMP_MAGFILTER,D3DTEXF_LINEAR);
        device->SetSamplerState(0,D3DSAMP_MIPFILTER,D3DTEXF_LINEAR);
        tileCount=0;
        drawGround(pack,adjacent);
        drawGround(pack,layers);
        if(visible) drawModels();

        if(FAILED(failure=device->EndScene()) || FAILED(failure=device->GetRenderTargetData(target,pixels))) return false;
        return true;
    }
    bool copyFrame(HDC dc,RECT r) {
        D3DLOCKED_RECT lock;
        if(FAILED(pixels->LockRect(&lock,NULL,D3DLOCK_READONLY))) return false;
        BITMAPINFO info={0};
        info.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
        info.bmiHeader.biWidth=lock.Pitch/4; info.bmiHeader.biHeight=-height;
        info.bmiHeader.biPlanes=1; info.bmiHeader.biBitCount=32;
        int rows=SetDIBitsToDevice(dc,r.left,r.top,width,height,0,0,0,height,lock.pBits,&info,DIB_RGB_COLORS);
        pixels->UnlockRect();
        return rows!=0;
    }
    bool pick(int px,int py,int& x,int& z,bool object) {
        if(!width || !height || region<0 || (!object && layers.empty())) return false;
        D3DXVECTOR3 dir(((2.f*px+1)/width-1)/proj._11,(1-(2.f*py+1)/height)/proj._22,1);
        D3DXMATRIX inv;
        D3DXMatrixInverse(&inv,NULL,&view);
        D3DXVec3TransformNormal(&dir,&dir,&inv);
        float nearest=FLT_MAX,u,v,d;
        for(Layers::const_iterator it=layers.begin();it!=layers.end();++it) {
            const Triangles& a=it->second;
            for(size_t k=0;k<a.size();k+=3)
                if(D3DXIntersectTri(&a[k].point,&a[k+1].point,&a[k+2].point,&eye,&dir,&u,&v,&d) && d<nearest) nearest=d;
        }
        if(!object) {
            if(nearest==FLT_MAX) return false;
            D3DXVECTOR3 hit=eye+dir*nearest;
            x=limit(int(hit.x/20+.5f),0,96); z=limit(int(hit.z/20+.5f),0,96); return true;
        }
        chosen=-1;
        if(!visible) return false;
        for(size_t i=0;i<items.size();++i) {
            Model& model=models[items[i].record.dwNameIndex];
            D3DXMATRIX m=world(items[i]);
            D3DXMatrixInverse(&inv,NULL,&m);
            D3DXVECTOR3 origin,ray;
            D3DXVec3TransformCoord(&origin,&eye,&inv);
            D3DXVec3TransformNormal(&ray,&dir,&inv);
            for(size_t j=0;j<model.size();++j) {
                Mesh& mesh=model[j];
                for(size_t k=0;k<mesh.indices.size();k+=3) {
                    WORD* idx=&mesh.indices[k];
                    if(D3DXIntersectTri(&mesh.verts[idx[0]].point,&mesh.verts[idx[1]].point,
                        &mesh.verts[idx[2]].point,&origin,&ray,&u,&v,&d) && d<nearest) {
                        nearest=d; chosen=int(i);
                    }
                }
            }
        }
        return chosen>=0;
    }
};

#include "Assets.h"
#pragma once
static bool renderTest(int page,int shot=0) {
    const int w=1280,h=800;
    BITMAPINFO bi={0};
    bi.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth=w; bi.bmiHeader.biHeight=-h;
    bi.bmiHeader.biPlanes=1; bi.bmiHeader.biBitCount=32;
    void* pixels=NULL;
    HDC dc=CreateCompatibleDC(NULL);
    HBITMAP bmp=CreateDIBSection(dc,&bi,DIB_RGB_COLORS,&pixels,NULL,0);
    if(!bmp) { DeleteDC(dc); return false; }
    HGDIOBJ old=SelectObject(dc,bmp);
    action(page); ui.draw(dc,w,h); GdiFlush();
    BITMAPFILEHEADER fh={0};
    fh.bfType=0x4d42; fh.bfOffBits=sizeof(fh)+sizeof(BITMAPINFOHEADER);
    fh.bfSize=fh.bfOffBits+w*h*4;
    Text path=base+L"\\build\\page"+number(shot?shot:page)+L".bmp";
    FILE* out=NULL;
    bool ok=!_wfopen_s(&out,path.c_str(),L"wb");
    if(out) {
        ok=fwrite(&fh,sizeof(fh),1,out)==1 && fwrite(&bi.bmiHeader,sizeof(BITMAPINFOHEADER),1,out)==1 &&
            fwrite(pixels,w*h*4,1,out)==1;
        fclose(out);
    }
    SelectObject(dc,old); DeleteObject(bmp); DeleteDC(dc);
    return ok && ui.page==page && !ui.buttons.empty();
}
#define CHECK(test) { if(!(test)) { fprintf(log,"FAIL %d: %s\n",__LINE__,#test); fclose(log); return 1; } }
static int runTests(const Text& path) {
    FILE* log=NULL;
    if(_wfopen_s(&log,(base+L"\\build\\test.log").c_str(),L"w")) return 1;
    CHECK(ui.pack.open(path));
    MapPack dataPack;
    CHECK(dataPack.open(parent(path)+L"\\Data.pk2",true));
    Names tileList,objs;
    CHECK(catalog(ui.pack,true,tileList) && catalog(ui.pack,false,objs));
    Bytes raw;
    CHECK(ui.pack.read("tile2d/"+tileList[0],raw));
    fprintf(log,"ddj %u %.12s %.4s\n",raw.size(),&raw[0],&raw[20]);
    CHECK(ui.pack.read("97/168.o2",raw));
    Instances items;
    CHECK(placements(raw,25000,items));
    std::set<DWORD> seen;
    int loaded=0,meshes=0,textured=0;
    for(size_t k=0;k<items.size();++k) {
        DWORD key=items[k].record.dwNameIndex;
        if(!seen.insert(key).second) continue;
        Model m;
        if(readModel(dataPack,objs[key],m)) ++loaded;
        for(size_t j=0;j<m.size();++j) {
            ++meshes;
            if(!m[j].mat.texture.empty()) ++textured;
        }

    }
    fprintf(log,"%u instances, %d/%u models, %d/%d textures\n",items.size(),loaded,seen.size(),textured,meshes);
    static Terrain original,temp;
    int count=0;
    for(int i=0;i<65536;++i) if(ui.pack.has(i)) {
        CHECK(ui.pack.load(i,temp)); ++count;
    }
    fprintf(log,"Validated %d regions\n",count);
    CHECK(count==ui.pack.count() && count>0 && !ui.pack.load(-1,temp));
    int id=ui.pack.has(25000)?25000:ui.pack.first();
    CHECK(ui.pack.load(id,original));
    Text file=base+L"\\build\\test-"+number(GetCurrentProcessId())+L".m";
    CHECK(GetFileAttributesW(file.c_str())==INVALID_FILE_ATTRIBUTES);
    CHECK(GetFileAttributesW((file+L".bak").c_str())==INVALID_FILE_ATTRIBUTES);
    ui.archive=path; ui.status=L"PK2   •   "+path;
    ui.doc.replace(id,original,file,raw);
    CHECK(renderTest(MapPage));
    POINT p={ui.canvas.left+4,ui.canvas.top+4}; cursorAt(p);
    CHECK(ui.mx>=0 && ui.mz>=95);
    CHECK(renderTest(PreviewPage));
    if(!ui.rendered) fprintf(log,"D3D9 error %08x\n",ui.scene.failure);
    CHECK(ui.rendered);
    fprintf(log,"neighbors=%d tiles=%d models=%d instances=%d failed=%d\n",ui.scene.neighborCount,
            ui.scene.tileCount,ui.scene.modelCount,ui.scene.drawn,ui.scene.failed);
    CHECK(ui.scene.tileCount && ui.scene.modelCount && ui.scene.drawn && ui.scene.dataReady);
    CHECK(ui.scene.neighborCount==8 && ui.scene.failed==0);
    SendMessageW(mainWindow,WM_RBUTTONDOWN,MK_RBUTTON,MAKELPARAM(450,360));
    SendMessageW(mainWindow,WM_MOUSEMOVE,MK_RBUTTON,MAKELPARAM(410,335));
    SendMessageW(mainWindow,WM_RBUTTONUP,0,MAKELPARAM(410,335));
    SendMessageW(mainWindow,WM_MOUSEWHEEL,MAKEWPARAM(0,120),0);
    CHECK(ui.scene.distance<1800 && ui.scene.pitch<.76f);
    CHECK(renderTest(PreviewPage,4) && ui.rendered);
    action(OrbitHome);
    CHECK(renderTest(PreviewPage,2) && ui.rendered);
    const LPARAM center=MAKELPARAM(638,442);
    const LPARAM ground=MAKELPARAM(480,400);
    SendMessageW(mainWindow,WM_LBUTTONDOWN,MK_LBUTTON,ground);
    SendMessageW(mainWindow,WM_LBUTTONUP,0,ground);
    int gx=ui.mx,gz=ui.mz;
    CHECK(gx>=0 && ui.doc.dirty && ui.doc.data.height(gx,gz)>original.height(gx,gz));
    action(Undo); CHECK(!ui.doc.dirty);
    SendMessageW(mainWindow,WM_LBUTTONDOWN,MK_CONTROL|MK_LBUTTON,ground);
    CHECK(ui.mode==4 && ui.tileId==(original.at(gx,gz).wTexture&1023));
    action(TileNext);
    SendMessageW(mainWindow,WM_LBUTTONDOWN,MK_LBUTTON,ground);
    SendMessageW(mainWindow,WM_LBUTTONUP,0,ground);
    CHECK(ui.doc.dirty && (ui.doc.data.at(gx,gz).wTexture&1023)==ui.tileId);
    CHECK((ui.doc.data.at(gx,gz).wTexture&0xfc00)==(original.at(gx,gz).wTexture&0xfc00));
    CHECK(renderTest(PreviewPage,6) && ui.rendered);
    CHECK(ui.doc.save() && readTerrain(file,temp) && temp.at(gx,gz).wTexture==ui.doc.data.at(gx,gz).wTexture);
    CHECK(DeleteFileW(file.c_str()));
    ui.doc.replace(id,original,file,raw); ui.scene.changed(); action(Raise);
    CHECK(renderTest(PreviewPage,2) && ui.rendered);
    action(EditObject);
    SendMessageW(mainWindow,WM_LBUTTONDOWN,MK_LBUTTON,center);
    fprintf(log,"picked=%d\n",ui.scene.chosen);
    CHECK(ui.scene.chosen>=0);
    CHECK(renderTest(PreviewPage,5) && ui.rendered);
    Placement selected=ui.scene.items[ui.scene.chosen];
    CHECK(selected.record.wRegionId==id);
    CHECK(!ui.doc.transform(selected,400,0,0,0));
    action(YPlus);
    Instances edited;
    CHECK(ui.doc.dirty && placements(ui.doc.objects,id,edited));
    CHECK(edited[ui.scene.chosen].position.y==selected.position.y+5);
    action(TurnLeft);
    CHECK(placements(ui.doc.objects,id,edited));
    CHECK(edited[ui.scene.chosen].record.fYaw!=selected.record.fYaw);
    action(Undo); action(Undo);
    CHECK(!ui.doc.dirty && ui.doc.objects==raw);
    action(Redo); action(Redo);
    Text obj=objectFile(file);
    CHECK(GetFileAttributesW(obj.c_str())==INVALID_FILE_ATTRIBUTES);
    CHECK(GetFileAttributesW((obj+L".bak").c_str())==INVALID_FILE_ATTRIBUTES);
    CHECK(ui.doc.save());
    Bytes saved;
    CHECK(readObjects(ui.pack,id,obj,false,saved) && saved==ui.doc.objects);
    CHECK(ui.doc.transform(edited[ui.scene.chosen],0,5,0,0));
    ui.doc.begin(30,30); ui.doc.data.brush(30,30,3,5,0,0); ui.doc.finish();
    {
        File lock(file);
        CHECK(lock.ok() && !ui.doc.save() && ui.doc.dirty);
    }
    Bytes restored;
    CHECK(readObjects(ui.pack,id,obj,false,restored) && restored==saved);
    CHECK(readTerrain(file,temp) && !memcmp(&temp,&original,sizeof(temp)));
    CHECK(ui.doc.save());
    CHECK(readObjects(ui.pack,id,obj+L".bak",false,restored) && restored==saved);
    CHECK(readObjects(ui.pack,id,obj,false,restored) && restored==ui.doc.objects);
    CHECK(readTerrain(file,temp) && !memcmp(&temp,&ui.doc.data,sizeof(temp)));
    DeleteFileW(obj.c_str()); DeleteFileW((obj+L".bak").c_str());
    DeleteFileW(file.c_str()); DeleteFileW((file+L".bak").c_str());
    ui.doc.replace(id,original,file,raw); ui.scene.changed(); action(EditGround);
    fprintf(log,"PASS: D3D9 terrain ray, DDJ paint, BSR selection, transform, paired save and rollback\n");
    CHECK(renderTest(RegionsPage));
    int cell=(ui.canvas.right-ui.canvas.left)/256;
    p.x=ui.canvas.left+(id&255)*cell; p.y=ui.canvas.top+(255-(id>>8))*cell;
    CHECK(ui.regionAt(p)==id);
    action(MapPage);
    CHECK(ui.doc.save() && readTerrain(file,temp) && !memcmp(&temp,&original,sizeof(temp)));
    ui.mx=ui.mz=48; ui.doc.begin(48,48); stroke(); finishStroke();
    CHECK(ui.doc.dirty && ui.doc.data.height(48,48)>original.height(48,48));
    for(int z=2;z<=3;++z) for(int x=2;x<=3;++x) {
        const SBlockMapData& b=ui.doc.data.blocks[z*6+x];
        CHECK(b.aVertex[(48-z*16)*17+48-x*16].fHeight==ui.doc.data.height(48,48));
        for(int k=0;k<289;++k) CHECK(b.aVertex[k].fHeight>=b.fHeightMin && b.aVertex[k].fHeight<=b.fHeightMax);
    }
    action(Undo); CHECK(!ui.doc.dirty && !memcmp(&original,&ui.doc.data,sizeof(original)));
    action(Redo); CHECK(ui.doc.dirty);
    {
        File lock(file);
        CHECK(lock.ok() && !ui.doc.save() && ui.doc.dirty);
    }
    CHECK(readTerrain(file,temp) && !memcmp(&temp,&original,sizeof(temp)));
    CHECK(ui.doc.save() && !ui.doc.dirty && readTerrain(file,temp));
    CHECK(!memcmp(&temp,&ui.doc.data,sizeof(temp)));
    CHECK(ui.doc.save());
    CHECK(readTerrain(file+L".bak",temp) && !memcmp(&temp,&original,sizeof(temp)));
    temp.header[0]=0; CHECK(!saveTerrain(file,temp));
    CHECK(readTerrain(file,temp));
    temp.brush(0,0,5,10,1,0);
    CHECK(temp.height(0,0)==original.height(0,0));
    CHECK(temp.height(1,1)<original.height(1,1));
    temp.brush(15,15,3,20,3,42);
    CHECK(temp.height(15,15)==42);
    temp.brush(15,15,3,20,2,0);
    CHECK(temp.valid());
    CHECK(!readTerrain(path,temp));
    CHECK(renderTest(MapPage));
    SendMessageW(mainWindow,WM_LBUTTONDOWN,MK_LBUTTON,MAKELPARAM(450,260));
    SendMessageW(mainWindow,WM_MOUSEMOVE,MK_LBUTTON,MAKELPARAM(470,274));
    SendMessageW(mainWindow,WM_LBUTTONUP,0,MAKELPARAM(470,274));
    CHECK(ui.doc.dirty && !ui.doc.editing);
    BYTE previous[256],keys[256]={0};
    CHECK(GetKeyboardState(previous));
    keys[VK_LCONTROL]=keys[VK_CONTROL]=0x80;
    CHECK(SetKeyboardState(keys));
    SendMessageW(mainWindow,WM_KEYDOWN,'Z',0);
    CHECK(!ui.doc.dirty);
    SendMessageW(mainWindow,WM_KEYDOWN,'Y',0);
    CHECK(ui.doc.dirty);
    SendMessageW(mainWindow,WM_KEYDOWN,'Z',0);
    CHECK(SetKeyboardState(previous));
    SendMessageW(mainWindow,WM_LBUTTONDOWN,MK_LBUTTON,MAKELPARAM(408,25));
    CHECK(ui.page==PreviewPage && !ui.doc.dirty);
    SendMessageW(mainWindow,WM_LBUTTONDOWN,MK_LBUTTON,MAKELPARAM(560,25));
    CHECK(ui.page==RegionsPage);
    CHECK(renderTest(RegionsPage));
    CHECK(ui.regionAt(p)==id);
    SendMessageW(mainWindow,WM_LBUTTONDOWN,MK_LBUTTON,MAKELPARAM(p.x,p.y));
    CHECK(ui.page==PreviewPage && ui.doc.id==id);
    CHECK(ui.pack.load(24987,temp));
    Bytes hills;
    CHECK(readObjects(ui.pack,24987,objectFile(file),true,hills));
    ui.doc.replace(24987,temp,file,hills); ui.surface.refresh=true;
    ui.status=L"PK2   •   "+path;
    CHECK(renderTest(PreviewPage,7) && ui.rendered);
    fprintf(log,"24987: neighbors=%d tiles=%d models=%d instances=%d failed=%d\n",
            ui.scene.neighborCount,ui.scene.tileCount,ui.scene.modelCount,ui.scene.drawn,ui.scene.failed);
    CHECK(ui.scene.tileCount>0 && ui.scene.modelCount>0 && ui.scene.chosen==-1);
    ui.doc.replace(id,original,file,raw); ui.surface.refresh=true;
    CHECK(renderTest(PreviewPage) && ui.rendered && ui.scene.neighborCount==8);
    fprintf(log,"PASS: hidden Win32 window, mouse drag, Ctrl+Z/Y, page navigation\n");
    DeleteFileW(file.c_str()); DeleteFileW((file+L".bak").c_str());
    fprintf(log,"PASS: pages, region picking, four brushes, block bounds, seams, history, lock, backup, round trip, invalid input\n");
    fclose(log);
    return 0;
}
#undef CHECK

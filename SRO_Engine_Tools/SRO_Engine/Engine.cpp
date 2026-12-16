#include "Pages.h"
#include <commdlg.h>
#include <shellapi.h>
#include <windowsx.h>

static Editor ui;
static HWND mainWindow;
static Text digits,base;
static int lastX=-1,lastZ=-1;
static int drag=0;
static POINT anchor;
static Text parent(const Text& s) { return s.substr(0,s.find_last_of(L"\\")); }
static bool directory(const Text& path) {
    return CreateDirectoryW(path.c_str(),NULL)!=FALSE ||
        (GetLastError()==ERROR_ALREADY_EXISTS && (GetFileAttributesW(path.c_str())&FILE_ATTRIBUTE_DIRECTORY)!=0);
}
static Text outputRoot(const Text& path) {
    unsigned hash=2166136261u;
    for(size_t i=0;i<path.size();++i) hash=(hash^unsigned(towlower(path[i])))*16777619u;
    wchar_t buf[16]; swprintf_s(buf,16,L"%08X",hash);
    return base+L"\\Export\\"+buf;
}
static bool folders() {
    return directory(base+L"\\Export") && directory(ui.root) && directory(ui.root+L"\\Map") &&
           directory(parent(ui.doc.path));
}
static void error(const Text& s) {
    ui.status=s;
    MessageBoxW(mainWindow,s.c_str(),L"SRO_Engine",MB_ICONWARNING);
}
static bool save() {
    if(ui.doc.id<0) return false;
    if(!folders() || !ui.doc.save()) {
        error(L"Kayıt başarısız. Çıktı klasörünü, dosya kilidini ve .bak kopyalarını kontrol edin.");
        return false;
    }
    ui.status=L"Kaydedildi   •   "+ui.doc.path;
    return true;
}
static bool leave() {
    ui.doc.finish();
    if(!ui.doc.dirty) return true;
    int choice=MessageBoxW(mainWindow,L"Aktif bölgedeki değişiklikler kaydedilsin mi?",
                            L"SRO_Engine",MB_YESNOCANCEL|MB_ICONQUESTION);
    return choice==IDNO || (choice==IDYES && save());
}
static bool loadRegion(int id,bool reset=false) {
    if(!ui.pack.has(id)) { ui.status=L"Bu bölge arşivde yok."; return false; }
    if(!reset && id==ui.doc.id) { ui.page=PreviewPage; ui.mx=-1; return true; }
    Terrain next;
    Text path=ui.root+L"\\Map\\"+regionPath(id);
    bool local=!reset && GetFileAttributesW(path.c_str())!=INVALID_FILE_ATTRIBUTES;
    if(local?!readTerrain(path,next):!ui.pack.load(id,next)) {
        error(L"Arazi okunamadı. Mevcut belge korundu.\n"+(local?path:ui.archive));
        return false;
    }
    Bytes objects;
    if(!readObjects(ui.pack,id,objectFile(path),reset,objects)) {
        error(L"Nesne çıktısı okunamadı. Mevcut belge korundu."); return false;
    }
    if(reset) {
        if(MessageBoxW(mainWindow,L"Arazi ve nesneler PK2 içeriğine dönsün mü? Bu işlem geri alınabilir.",
                        L"SRO_Engine",MB_YESNO|MB_ICONQUESTION)!=IDYES) return false;
        ui.doc.begin(0,0); ui.doc.data=next; ui.doc.objects=objects; ui.doc.finish(false);
    } else {
        if(!leave()) return false;
        ui.doc.replace(id,next,path,objects);
    }
    ui.scene.changed(); ui.scene.chosen=-1;
    if(ui.page==RegionsPage) ui.page=PreviewPage;
    ui.surface.refresh=true; ui.mx=-1;
    ui.status=(local?L"Çıktı açıldı   •   ":L"PK2   •   ")+(local?path:ui.archive+L"   /   "+regionPath(id));
    return true;
}
static bool openPack(const Text& path) {
    MapPack next;
    if(!next.open(path)) return false;
    int id=next.has(25000)?25000:next.first();
    Terrain t;
    Text root=outputRoot(path),file=root+L"\\Map\\"+regionPath(id);
    bool local=GetFileAttributesW(file.c_str())!=INVALID_FILE_ATTRIBUTES;
    if(local?!readTerrain(file,t):!next.load(id,t)) return false;
    Bytes objects;
    if(!readObjects(next,id,objectFile(file),false,objects)) return false;
    if(!leave()) return true;
    ui.pack.takeIndex(next); ui.archive=path; ui.root=root;
    ui.doc.replace(id,t,file,objects); ui.surface.refresh=true; ui.page=PreviewPage;
    ui.tileId=-1; ui.mode=0;
    ui.status=local?L"Çıktı açıldı   •   "+file:L"PK2   •   "+path+L"   /   "+regionPath(id);
    return true;
}
static void choose() {
    OPENFILENAMEW ofn={0};
    wchar_t path[MAX_PATH]={0};
    ofn.lStructSize=sizeof(ofn); ofn.hwndOwner=mainWindow;
    ofn.lpstrFilter=L"Map arşivi (*.pk2)\0*.pk2\0\0";
    ofn.lpstrFile=path; ofn.nMaxFile=MAX_PATH;
    ofn.Flags=OFN_FILEMUSTEXIST|OFN_NOCHANGEDIR;
    if(GetOpenFileNameW(&ofn) && _wcsicmp(path,ui.archive.c_str()) &&
        !openPack(path)) error(L"Geçerli arazi veya çıktı okunamadı.");
}
static void action(int a) {
    if(ui.doc.editing || drag) return;
    digits.clear(); ui.mx=-1; ui.hover=-1;
    if(a==PickPack) { choose(); return; }
    if(ui.doc.id<0) return;
    switch(a) {
    case MapPage: case PreviewPage: case RegionsPage:
        ui.page=a;
        if(a==MapPage && ui.mode==4) ui.mode=0;
        break;
    case Save: save(); break;
    case Undo: case Redo:
        ui.doc.history(a==Redo); ui.surface.refresh=true; ui.scene.changed();
        if(ui.scene.chosen>=0 && ui.scene.chosen<int(ui.scene.items.size())) {
            Placement& item=ui.scene.items[ui.scene.chosen];
            if(item.record.wRegionId==ui.doc.id && !item.offsets.empty() &&
               item.offsets[0]+sizeof(item.record)<=ui.doc.objects.size()) {
                memcpy(&item.record,&ui.doc.objects[item.offsets[0]],sizeof(item.record));
                item.position=item.record.vPosition;
            }
        }
        break;
    case Grid: ui.grid=!ui.grid; break;
    case Paint:
        if(ui.tileId<0) ui.tileId=ui.scene.nextTile(ui.pack,-1,1);
        if(ui.tileId>=0) ui.mode=4;
        break;
    case TileBack: case TileNext:
        ui.tileId=ui.scene.nextTile(ui.pack,ui.tileId,a==TileBack?-1:1);
        break;
    case Raise: case Lower: case Smooth: case Level: ui.mode=a-Raise; break;
    case RadiusMinus: case RadiusPlus: ui.radius=limit(ui.radius+(a==RadiusPlus?1:-1),1,20); break;
    case PowerMinus: case PowerPlus: ui.power=limit(ui.power+(a==PowerPlus?1:-1),1,20); break;
    case OrbitHome: ui.scene.home(ui.doc); break;
    case ToggleObjects: ui.scene.visible=!ui.scene.visible; ui.scene.chosen=-1; break;
    case EditGround: case EditObject:
        ui.scene.objectMode=a==EditObject;
        if(ui.scene.objectMode) ui.scene.visible=true;
        else ui.scene.chosen=-1;
        break;
    case XMinus: case XPlus: case YMinus: case YPlus: case ZMinus: case ZPlus: case TurnLeft: case TurnRight:
        if(ui.scene.chosen>=0 && ui.scene.chosen<int(ui.scene.items.size())) {
            float delta[4]={0};
            delta[(a-XMinus)/2]=((a-XMinus)%2?5.f:-5.f);
            if(!ui.doc.transform(ui.scene.items[ui.scene.chosen],delta[0],delta[1],delta[2],delta[3]*D3DX_PI/180))
                ui.status=L"Nesne kendi hücresi içinde taşınabilir.";
            else {
                Placement& item=ui.scene.items[ui.scene.chosen];
                memcpy(&item.record,&ui.doc.objects[item.offsets[0]],sizeof(item.record));
                item.position=item.record.vPosition;
                ui.status=L"Nesne düzenlendi   •   NavMesh otomatik güncellenmez.";
            }
        }
        break;
    case ResetRegion: loadRegion(ui.doc.id,true); break;
    case Prev: case Next:
        for(int i=1;i<65536;++i) {
            int id=(ui.doc.id+(a==Next?i:-i)+65536)%65536;
            if(ui.pack.has(id)) { loadRegion(id); break; }
        }
        break;
    case Folder:
        if(!folders() || INT_PTR(ShellExecuteW(mainWindow,L"open",parent(ui.doc.path).c_str(),
                                                NULL,NULL,SW_SHOWNORMAL))<=32)
            error(L"Çıktı klasörü açılamadı.");
        break;
    }
}
static void cursorAt(POINT p) {
    ui.hot=ui.hit(p); ui.mx=-1; ui.hover=-1;
    if(ui.doc.id<0 || !PtInRect(&ui.canvas,p)) return;
    if(ui.page==RegionsPage) ui.hover=ui.regionAt(p);
    if(ui.page==PreviewPage && ui.rendered && !ui.scene.objectMode)
        ui.scene.pick(p.x-ui.canvas.left,p.y-ui.canvas.top,ui.mx,ui.mz,false);
    if(ui.page!=MapPage) return;
    int side=ui.canvas.right-ui.canvas.left;
    ui.mx=MulDiv(p.x-ui.canvas.left,96,side);
    ui.mz=MulDiv(ui.canvas.bottom-p.y,96,side);
}
static void stroke() {
    if(ui.mx<0) { lastX=-1; return; }
    if(ui.mx==lastX && ui.mz==lastZ) return;
    int steps=lastX<0?1:std::max(abs(ui.mx-lastX),abs(ui.mz-lastZ));
    for(int i=1;i<=steps;++i) {
        int x=lastX+MulDiv(ui.mx-lastX,i,steps),z=lastZ+MulDiv(ui.mz-lastZ,i,steps);
        if(ui.mode==4 && ui.tileId>=0) ui.doc.data.paint(x,z,ui.radius,WORD(ui.tileId));
        else ui.doc.data.brush(x,z,ui.radius,ui.power,ui.mode,ui.doc.target);
    }
    lastX=ui.mx; lastZ=ui.mz; ui.surface.refresh=true; ui.scene.changed();
}
static void finishStroke() {
    if(ui.doc.editing) {
        ui.doc.finish(); lastX=-1;
        if(GetCapture()==mainWindow) ReleaseCapture();
    }
}
static LRESULT CALLBACK windowProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp) {
    POINT pt={GET_X_LPARAM(lp),GET_Y_LPARAM(lp)};
    switch(msg) {
    case WM_GETMINMAXINFO:
        ((MINMAXINFO*)lp)->ptMinTrackSize.x=1060;
        ((MINMAXINFO*)lp)->ptMinTrackSize.y=730;
        return 0;
    case WM_ERASEBKGND: return 1;
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc=BeginPaint(hwnd,&ps);
        RECT r; GetClientRect(hwnd,&r);
        HDC mem=CreateCompatibleDC(dc);
        HBITMAP bmp=CreateCompatibleBitmap(dc,r.right,r.bottom);
        if(mem && bmp && r.right>=1000 && r.bottom>=650) {
            HGDIOBJ old=SelectObject(mem,bmp);
            ui.draw(mem,r.right,r.bottom);
            BitBlt(dc,0,0,r.right,r.bottom,mem,0,0,SRCCOPY);
            SelectObject(mem,old);
        }
        if(bmp) DeleteObject(bmp);
        if(mem) DeleteDC(mem);
        EndPaint(hwnd,&ps); return 0;
    }
    case WM_RBUTTONDOWN: case WM_MBUTTONDOWN:
        if(ui.page==PreviewPage && ui.rendered && PtInRect(&ui.canvas,pt) && !ui.doc.editing) {
            drag=msg==WM_RBUTTONDOWN?1:2; anchor=pt; SetCapture(hwnd); ui.mx=-1;
        }
        break;
    case WM_RBUTTONUP: case WM_MBUTTONUP:
        if(drag) { drag=0; ReleaseCapture(); }
        break;
    case WM_MOUSEMOVE:
        if(drag) {
            float dx=float(pt.x-anchor.x),dy=float(pt.y-anchor.y);
            if(drag==1) {
                ui.scene.yaw+=dx*.008f;
                ui.scene.pitch=std::max(.06f,std::min(1.56f,ui.scene.pitch+dy*.008f));
            } else ui.scene.pan(-dx*ui.scene.distance/600,dy*ui.scene.distance/600,ui.doc.data);
            anchor=pt; break;
        }
        cursorAt(pt);
        if(ui.doc.editing) stroke();
        break;
    case WM_LBUTTONDOWN:
        if(drag) return 0;
        cursorAt(pt);
        if(ui.hot) action(ui.hot);
        else if(ui.page==RegionsPage && ui.hover>=0) loadRegion(ui.hover);
        else if(ui.page==PreviewPage && ui.rendered && ui.scene.objectMode && PtInRect(&ui.canvas,pt))
            ui.scene.pick(pt.x-ui.canvas.left,pt.y-ui.canvas.top,ui.mx,ui.mz,true);
        else if(ui.mx>=0 && ui.page==PreviewPage && (wp&MK_CONTROL)) {
            int id=ui.doc.data.at(ui.mx,ui.mz).wTexture&1023;
            if(ui.scene.nextTile(ui.pack,id-1,1)==id) { ui.tileId=id; ui.mode=4; }
        } else if(ui.mx>=0) {
            SetCapture(hwnd); ui.doc.begin(ui.mx,ui.mz); stroke();
        }
        break;
    case WM_LBUTTONUP: finishStroke(); break;
    case WM_CAPTURECHANGED: case WM_CANCELMODE: drag=0; finishStroke(); break;
    case WM_MOUSEWHEEL:
        if(ui.page==MapPage) action(GET_WHEEL_DELTA_WPARAM(wp)>0?RadiusPlus:RadiusMinus);
        else if(ui.page==PreviewPage && !ui.doc.editing) {
            ui.scene.distance=std::max(50.f,std::min(4800.f,ui.scene.distance*
                (GET_WHEEL_DELTA_WPARAM(wp)>0?.86f:1.16f)));
            ui.mx=-1;
        }
        break;
    case WM_KEYDOWN:
        if(ui.doc.editing) return 0;
        if(GetKeyState(VK_CONTROL)&0x8000) {
            if(wp=='Z') action(Undo);
            if(wp=='Y') action(Redo);
            if(wp=='S') action(Save);
            if(wp=='O') action(PickPack);
        } else if(ui.page==PreviewPage && ui.doc.id>=0) {
            float step=ui.scene.distance*.04f;
            if(wp=='A' || wp=='D') ui.scene.pan(wp=='A'?-step:step,0,ui.doc.data);
            if(wp=='W' || wp=='S') ui.scene.pan(0,wp=='W'?step:-step,ui.doc.data);
            if(wp==VK_HOME) ui.scene.home(ui.doc);
            ui.mx=-1;
        } else if(ui.page==RegionsPage) {
            if(wp>=VK_NUMPAD0 && wp<=VK_NUMPAD9) wp=wp-VK_NUMPAD0+'0';
            if(wp>='0' && wp<='9' && digits.size()<5) digits+=wchar_t(wp);
            if(wp==VK_BACK && !digits.empty()) digits.erase(digits.size()-1);
            if(wp==VK_ESCAPE) digits.clear();
            if(wp==VK_RETURN && !digits.empty()) { loadRegion(_wtoi(digits.c_str())); digits.clear(); }
            else ui.status=L"Region ID   •   "+digits+L"     Enter ile aç";
        }
        break;
    case WM_CLOSE: finishStroke(); if(leave()) DestroyWindow(hwnd); return 0;
    case WM_DESTROY: ui.scene.shutdown(); PostQuitMessage(0); return 0;
    default: return DefWindowProcW(hwnd,msg,wp,lp);
    }
    InvalidateRect(hwnd,NULL,FALSE);
    return 0;
}

#include "Tests.h"

int WINAPI wWinMain(HINSTANCE inst,HINSTANCE,LPWSTR args,int show) {
    wchar_t exe[MAX_PATH];
    DWORD length=GetModuleFileNameW(NULL,exe,MAX_PATH);
    if(!length || length>=MAX_PATH) return 1;
    base=parent(parent(exe));
    Text path=parent(parent(base))+L"\\BinOut\\Client_Bin\\Map.pk2";
    WNDCLASSW wc={0};
    wc.lpfnWndProc=windowProc; wc.hInstance=inst;
    wc.style=CS_HREDRAW|CS_VREDRAW; wc.hCursor=LoadCursor(NULL,IDC_ARROW);
    wc.lpszClassName=L"OldSroTerrainStudio";
    if(!RegisterClassW(&wc)) return 1;
    mainWindow=CreateWindowW(wc.lpszClassName,L"SRO_Engine    /    OldSro",WS_OVERLAPPEDWINDOW,
                            CW_USEDEFAULT,CW_USEDEFAULT,1280,820,NULL,NULL,inst,NULL);
    if(!mainWindow) return 1;
    ui.window=mainWindow;
    if(!_wcsicmp(args,L"--test")) {
        int result=runTests(path);
        DestroyWindow(mainWindow);
        return result;
    }
    if(!openPack(path)) ui.status=L"Map.pk2 veya kayıtlı arazi okunamadı. Arşiv seçin.";
    ShowWindow(mainWindow,show);
    MSG msg;
    while(GetMessageW(&msg,NULL,0,0)>0) { TranslateMessage(&msg); DispatchMessageW(&msg); }
    return 0;
}

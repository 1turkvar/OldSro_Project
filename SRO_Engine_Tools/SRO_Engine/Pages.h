#pragma once
#include "View.h"
#include "Scene.h"
enum Action { MapPage=1,PreviewPage,RegionsPage,Save,Undo,Redo,Grid,PickPack,Folder,ResetRegion,Paint,TileBack,TileNext,
              Raise=20,Lower,Smooth,Level,RadiusMinus,RadiusPlus,PowerMinus,PowerPlus,Prev,Next,OrbitHome,ToggleObjects,EditObject,EditGround,XMinus,XPlus,YMinus,YPlus,ZMinus,ZPlus,TurnLeft,TurnRight };
struct Button { RECT bounds; int action; };
struct Editor {
    MapPack pack;
    Document doc;
    Surface surface;
    Scene scene;
    HWND window;
    bool rendered;
    Text root,archive,status;
    int page,mode,radius,power,mx,mz,hover,hot,tileId;
    bool grid;
    RECT canvas;
    std::vector<Button> buttons;
    Editor():window(NULL),rendered(false),page(MapPage),mode(0),radius(5),power(6),
        mx(-1),mz(-1),hover(-1),hot(0),tileId(-1),grid(true) { SetRectEmpty(&canvas); }
    void button(HDC dc,int action,RECT r,const Text& s,bool active=false,bool enabled=true) {
        bool primary=action==Save;
        fill(dc,r,!enabled?bg:primary?accent:hot==action?edge:active?selected:tile,10);
        label(dc,r,s,!enabled?muted:primary?bg:active?accent:ink,15,true,DT_CENTER);
        if(enabled) { Button b={r,action}; buttons.push_back(b); }
    }
    int hit(POINT p) const {
        for(size_t i=0;i<buttons.size();++i) if(PtInRect(&buttons[i].bounds,p)) return buttons[i].action;
        return 0;
    }
    void row(HDC dc,int x,int y,const Text& key,const Text& value) {
        label(dc,box(x,y,92,26),key,muted,14);
        label(dc,box(x+85,y,101,26),value,ink,15,true,DT_RIGHT);
    }
    void stepper(HDC dc,int id,int x,int y,int value,const Text& name) {
        label(dc,box(x,y,186,25),name,muted,14);
        button(dc,id,box(x,y+29,41,34),L"−");
        label(dc,box(x+42,y+29,102,34),number(value),ink,18,true,DT_CENTER);
        button(dc,id+1,box(x+145,y+29,41,34),L"+");
    }
    void sidebar(HDC dc,int h) {
        label(dc,box(20,87,185,20),L"VERİ KAYNAĞI",muted,12,true);
        label(dc,box(20,112,188,28),archive.empty()?L"Arşiv seçilmedi":archive.substr(archive.find_last_of(L"\\")+1),ink,19,true);
        label(dc,box(20,142,186,21),number(pack.count())+L" bölge   •   Salt okunur",accent,13);
        button(dc,PickPack,box(20,178,182,36),L"Map.pk2 seç");
        if(doc.id<0) return;
        fill(dc,box(20,237,182,1),edge);
        label(dc,box(20,254,182,20),L"AKTİF BÖLGE",muted,12,true);
        label(dc,box(20,280,186,39),number(doc.id&255)+L"  /  "+number(doc.id>>8),ink,30,true);
        row(dc,20,330,L"Region ID",number(doc.id));
        row(dc,20,358,L"En düşük",decimal(surface.low));
        row(dc,20,386,L"En yüksek",decimal(surface.high));
        button(dc,Prev,box(20,430,87,34),L"‹  Önceki");
        button(dc,Next,box(115,430,87,34),L"Sonraki  ›");
        fill(dc,box(20,484,182,1),edge);
        label(dc,box(20,499,184,20),L"ÇIKTI   /   EXPORT",muted,12,true);
        label(dc,box(20,523,186,26),L"Map\\"+regionPath(doc.id)+(doc.objects.empty()?L"":L"  /  .o2"),ink,15,true);
        button(dc,Folder,box(20,562,182,34),L"Klasörü aç");
        button(dc,ResetRegion,box(20,606,182,34),L"PK2’den geri yükle");
        if(h>740) label(dc,box(20,h-81,188,25),L"OldSro    /    x86",muted,13);
    }
    void mapPage(HDC dc,int w,int h,int x) {
        label(dc,box(248,80,224,36),L"Arazi yüksekliği",ink,20,true);
        button(dc,Grid,box(w-341,80,93,34),L"Izgara",grid);
        int size=std::min(1600,std::min(w-496,h-182));
        canvas=box((w-size)/2-2,131+(h-182-size)/2,size,size);
        surface.flat(dc,canvas,grid);
        if(mx>=0) {
            int px=canvas.left+mx*size/96,py=canvas.bottom-mz*size/96,r=radius*size/96;
            HGDIOBJ original=SelectObject(dc,GetStockObject(HOLLOW_BRUSH));
            for(int i=0;i<2;++i) {
                HPEN pen=CreatePen(PS_SOLID,i?1:3,i?ink:bg);
                HGDIOBJ prev=SelectObject(dc,pen);
                Ellipse(dc,px-r,py-r,px+r+1,py+r+1);
                SelectObject(dc,prev); DeleteObject(pen);
            }
            SelectObject(dc,original);
        }
        label(dc,box(x,87,184,22),L"ARAZİ FIRÇASI",muted,12,true);
        const wchar_t* names[]={L"Yükselt",L"Alçalt",L"Yumuşat",L"Düzleştir"};
        for(int n=0;n<4;++n) button(dc,Raise+n,box(x+(n%2)*97,124+(n/2)*47,89,39),names[n],mode==n);
        stepper(dc,RadiusMinus,x,232,radius,L"Yarıçap   /   nokta");
        stepper(dc,PowerMinus,x,311,power,L"Güç   /   20");
        fill(dc,box(x,403,186,1),edge);
        label(dc,box(x,420,186,22),L"İMLEÇ BİLGİSİ",muted,12,true);
        row(dc,x,455,L"X  /  Z",mx<0?L"—":number(mx)+L" / "+number(mz));
        row(dc,x,484,L"Yükseklik",mx<0?L"—":decimal(doc.data.height(mx,mz)));
        row(dc,x,513,L"Doku ID",mx<0?L"—":number(doc.data.at(mx,mz).wTexture&1023));
        label(dc,box(x,565,190,23),L"Sol tuş   ·   Boya",ink,14);
        label(dc,box(x,589,190,23),L"Tekerlek   ·   Yarıçap",muted,14);
        label(dc,box(x,613,190,23),L"Dış kenarlar kilitli",gold,14);
    }
    void previewPage(HDC dc,int w,int h,int x) {
        canvas=box(226,121,w-456,h-158);
        rendered=scene.render(window,dc,canvas,pack,archive,doc,mx,mz,radius);
        if(!rendered) {
            label(dc,canvas,L"Direct3D 9 başlatılamadı. 2B harita kullanılabilir.",gold,17,true,DT_CENTER);
            return;
        }
        label(dc,box(241,77,w-715,32),number(scene.tileCount)+L" katman    /    "+
              number(scene.modelCount)+L" BSR    /    "+number(scene.drawn)+L" nesne",ink,15,true);
        button(dc,ToggleObjects,box(w-461,76,110,34),L"Nesneler",scene.visible);
        button(dc,OrbitHome,box(w-342,76,104,34),L"Merkezle");
        button(dc,EditGround,box(x,85,88,36),L"Arazi",!scene.objectMode);
        button(dc,EditObject,box(x+96,85,90,36),L"Nesne",scene.objectMode);
        if(!scene.objectMode) {
            const wchar_t* names[]={L"Yükselt",L"Alçalt",L"Yumuşat",L"Düzleştir"};
            for(int n=0;n<4;++n) button(dc,Raise+n,box(x+(n%2)*97,148+(n/2)*44,89,36),names[n],mode==n);
            button(dc,Paint,box(x,235,186,33),L"Doku boya",mode==4);
            stepper(dc,RadiusMinus,x,275,radius,L"Yarıçap");
            if(mode==4) {
                scene.thumbnail(dc,x,348,pack,tileId);
                label(dc,box(x+54,343,132,24),scene.tileName(tileId),accent,13);
                button(dc,TileBack,box(x+54,371,31,30),L"‹");
                button(dc,TileNext,box(x+155,371,31,30),L"›");
                label(dc,box(x+86,371,68,30),L"ID "+number(tileId),ink,14,true,DT_CENTER);
                label(dc,box(x,407,190,24),L"Ctrl + sol   ·   Doku al",gold,14);
            } else {
                stepper(dc,PowerMinus,x,346,power,L"Güç");
                row(dc,x,412,L"Doku ID",mx<0?L"—":number(doc.data.at(mx,mz).wTexture&1023));
            }
        } else {
            label(dc,box(x,136,186,28),scene.selectedName(),accent,15,true);
            const wchar_t* axes[]={L"X",L"Y",L"Z",L"Dönüş"};
            bool has=scene.chosen>=0 && scene.chosen<int(scene.items.size());
            bool owned=has && scene.items[scene.chosen].record.wRegionId==doc.id;
            for(int k=0;k<4;++k) {
                int y=178+k*54;
                button(dc,XMinus+k*2,box(x,y,36,34),L"−",false,owned);
                button(dc,XPlus+k*2,box(x+150,y,36,34),L"+",false,owned);
                Text s=axes[k];
                if(has) {
                    Placement& obj=scene.items[scene.chosen];
                    s+=L"  "+decimal(k==3?obj.record.fYaw*180/D3DX_PI:obj.position[k]);
                }
                label(dc,box(x+38,y,110,34),s,ink,14,true,DT_CENTER);
            }
            label(dc,box(x,401,190,23),has&&!owned?L"Komşu bölge • Salt okunur":L"Adım 5 birim / 5°",gold,14);
        }
        fill(dc,box(x,447,186,1),edge);
        label(dc,box(x,461,186,22),L"KAMERA",muted,12,true);
        label(dc,box(x,490,192,24),L"Sağ sürükle   ·   Döndür",ink,14);
        label(dc,box(x,518,192,24),L"Orta tuş / WASD   ·   Gez",ink,14);
        label(dc,box(x,546,192,24),L"Tekerlek   ·   Yakınlaştır",ink,14);
        label(dc,box(x,583,192,24),!scene.dataReady?L"Data.pk2 okunamadı":
            scene.failed?number(scene.failed)+L" doku okunamadı":L"Sol tuş   ·   Düzenle",gold,14);
    }
    int regionAt(POINT p) const {
        if(!PtInRect(&canvas,p)) return -1;
        int cell=(canvas.right-canvas.left)/256;
        return ((255-(p.y-canvas.top)/cell)<<8)+(p.x-canvas.left)/cell;
    }
    void regionsPage(HDC dc,int w,int h,int x) {
        label(dc,box(248,80,320,36),L"Bölge seçimi",ink,20,true);
        int cell=std::min(w-484,h-164)/256;
        int side=cell*256;
        canvas=box((w-side)/2,122+(h-164-side)/2,side,side);
        fill(dc,canvas,tile);
        for(int n=0;n<256;n+=16) {
            int d=n*cell;
            line(dc,canvas.left+d,canvas.top,canvas.left+d,canvas.bottom,edge);
            line(dc,canvas.left,canvas.top+d,canvas.right,canvas.top+d,edge);
        }
        for(int id=0;id<65536;++id) if(pack.has(id)) {
            int px=canvas.left+(id&255)*cell,py=canvas.top+(255-(id>>8))*cell;
            fill(dc,box(px,py,cell,cell),id==hover?ink:accent);
        }
        int a=canvas.left+(doc.id&255)*cell,b=canvas.top+(255-(doc.id>>8))*cell;
        fill(dc,box(a-2,b-2,cell+4,cell+4),gold);
        label(dc,box(x,87,186,22),L"BÖLGE DİZİNİ",muted,12,true);
        label(dc,box(x,126,186,24),L"●   Açılabilir bölge",accent);
        label(dc,box(x,155,186,24),L"●   Aktif bölge",gold);
        label(dc,box(x,205,186,25),L"Bir hücreye tıklayın.",ink);
        label(dc,box(x,230,186,22),L"Veya ID yazın + Enter",muted,14);
        row(dc,x,258,L"X  /  Z",hover<0?L"—":number(hover&255)+L" / "+number(hover>>8));
        row(dc,x,286,L"Region ID",hover<0?L"—":number(hover));
        label(dc,box(x,327,190,25),pack.has(hover)?L"Arazi mevcut":L"—",accent);
    }
    void draw(HDC dc,int w,int h) {
        buttons.clear();
        fill(dc,box(0,0,w,h),bg);
        fill(dc,box(0,0,w,65),panel);
        fill(dc,box(0,66,222,h-99),panel);
        fill(dc,box(w-226,66,226,h-99),panel);
        fill(dc,box(20,17,33,32),accent,9);
        label(dc,box(20,16,33,32),L"S",bg,22,true,DT_CENTER);
        label(dc,box(63,12,153,40),L"SRO_Engine",ink,22,true);
        button(dc,MapPage,box(240,14,135,37),L"Map Editör",page==MapPage);
        button(dc,PreviewPage,box(383,14,136,37),L"3B Editör",page==PreviewPage);
        button(dc,RegionsPage,box(527,14,109,37),L"Bölgeler",page==RegionsPage);
        button(dc,Undo,box(w-363,14,91,37),L"Geri al",false,doc.canUndo());
        button(dc,Redo,box(w-264,14,91,37),L"Yinele",false,doc.canRedo());
        button(dc,Save,box(w-165,14,145,37),L"Kaydet   Ctrl+S",false,doc.id>=0);
        if(doc.id>=0) {
            surface.prepare(doc.data);
            if(page==MapPage) mapPage(dc,w,h,w-206);
            if(page==PreviewPage) previewPage(dc,w,h,w-206);
            if(page==RegionsPage) regionsPage(dc,w,h,w-206);
        } else label(dc,box(230,130,w-464,90),L"Başlamak için Map.pk2 seçin.",ink,21,true,DT_CENTER);
        sidebar(dc,h);
        fill(dc,box(0,h-33,w,33),tile);
        label(dc,box(19,h-33,w-255,33),status,ink,14);
        label(dc,box(w-238,h-33,217,33),doc.dirty?L"●   Kaydedilmedi":L"●   Değişiklik yok",
              doc.dirty?gold:accent,14,true,DT_RIGHT);
    }
};

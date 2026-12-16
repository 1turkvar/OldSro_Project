#pragma once
#include "Document.h"

const COLORREF bg=RGB(14,19,26),panel=RGB(23,30,40),edge=RGB(46,57,71);
const COLORREF ink=RGB(233,240,244),muted=RGB(151,170,188),accent=RGB(91,222,192);
const COLORREF selected=RGB(29,67,68),tile=RGB(33,43,56),gold=RGB(249,198,112);
inline RECT box(int x,int y,int w,int h) { RECT r={x,y,x+w,y+h}; return r; }
inline void fill(HDC dc,RECT r,COLORREF c,int radius=0) {
    HBRUSH brush=CreateSolidBrush(c);
    if(radius) {
        HGDIOBJ old=SelectObject(dc,brush),p=SelectObject(dc,GetStockObject(NULL_PEN));
        RoundRect(dc,r.left,r.top,r.right,r.bottom,radius,radius);
        SelectObject(dc,p); SelectObject(dc,old);
    } else FillRect(dc,&r,brush);
    DeleteObject(brush);
}
inline void line(HDC dc,int x,int y,int x2,int y2,COLORREF color,int width=1) {
    HPEN p=CreatePen(PS_SOLID,width,color);
    HGDIOBJ old=SelectObject(dc,p);
    MoveToEx(dc,x,y,NULL); LineTo(dc,x2,y2);
    SelectObject(dc,old); DeleteObject(p);
}
inline void label(HDC dc,RECT r,const Text& s,COLORREF color,int size=15,bool bold=false,UINT align=DT_LEFT) {
    HFONT font=CreateFontW(-size,0,0,0,bold?600:400,0,0,0,DEFAULT_CHARSET,0,0,
                           CLEARTYPE_QUALITY,0,L"Segoe UI");
    HGDIOBJ old=SelectObject(dc,font);
    SetTextColor(dc,color); SetBkMode(dc,TRANSPARENT);
    DrawTextW(dc,s.c_str(),-1,&r,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS|DT_NOPREFIX|align);
    SelectObject(dc,old); DeleteObject(font);
}
inline Text decimal(float n) {
    wchar_t s[48]; swprintf_s(s,48,L"%.1f",n); return s;
}
struct Surface {
    float low,high;
    COLORREF colors[97][97];
    std::vector<DWORD> pixels;
    bool refresh;
    Surface():low(0),high(0),refresh(true) {}
    static COLORREF blend(COLORREF a,COLORREF b,double t) {
        return RGB(int(GetRValue(a)*(1-t)+GetRValue(b)*t),
                   int(GetGValue(a)*(1-t)+GetGValue(b)*t),
                   int(GetBValue(a)*(1-t)+GetBValue(b)*t));
    }
    void prepare(const Terrain& data) {
        if(!refresh) return;
        refresh=false; pixels.clear();
        low=FLT_MAX; high=-FLT_MAX;
        for(int z=0;z<=96;++z) for(int x=0;x<=96;++x) {
            float h=data.height(x,z);
            low=std::min(low,h); high=std::max(high,h);
        }
        const COLORREF ramp[]={RGB(24,63,84),RGB(39,109,112),RGB(91,150,113),
            RGB(165,177,119),RGB(194,153,111),RGB(234,227,199)};
        for(int z=0;z<=96;++z) for(int x=0;x<=96;++x) {
            double t=std::min(4.999,(data.height(x,z)-double(low))*5/std::max(1.,double(high)-low));
            int i=int(t);
            COLORREF c=blend(ramp[i],ramp[i+1],t-i);
            double dx=double(data.height(x+1,z))-data.height(x-1,z);
            double dz=double(data.height(x,z+1))-data.height(x,z-1);
            double lum=0.94+0.65*(dx-dz)/sqrt(1600+dx*dx+dz*dz);
            colors[z][x]=RGB(limit(int(GetRValue(c)*lum),0,255),limit(int(GetGValue(c)*lum),0,255),
                            limit(int(GetBValue(c)*lum),0,255));
        }
    }
    void flat(HDC dc,RECT r,bool grid) {
        int side=r.right-r.left;
        if(pixels.size()!=size_t(side*side)) {
            pixels.resize(side*side);
            for(int py=0;py<side;++py) {
                double v=(side-1-py)*96./side;
                int j=int(v);
                for(int px=0;px<side;++px) {
                    double u=px*96./side; int i=int(u);
                    COLORREF a=blend(colors[j][i],colors[j][i+1],u-i);
                    COLORREF b=blend(colors[j+1][i],colors[j+1][i+1],u-i);
                    COLORREF c=blend(a,b,v-j);
                    pixels[py*side+px]=RGB(GetBValue(c),GetGValue(c),GetRValue(c));
                }
            }
        }
        BITMAPINFO info={0};
        info.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
        info.bmiHeader.biWidth=side; info.bmiHeader.biHeight=-side;
        info.bmiHeader.biPlanes=1; info.bmiHeader.biBitCount=32;
        SetDIBitsToDevice(dc,r.left,r.top,side,side,0,0,0,side,&pixels[0],&info,DIB_RGB_COLORS);
        if(grid) for(int i=1;i<6;++i) {
            int n=side*i/6;
            for(int k=0;k<side;k+=8) {
                line(dc,r.left+n,r.top+k,r.left+n,r.top+k+3,ink);
                line(dc,r.left+k,r.top+n,r.left+k+3,r.top+n,ink);
            }
        }
    }
};

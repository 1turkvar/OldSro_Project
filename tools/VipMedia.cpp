// VC8 x86. Generate original 32px shield badges into a staging archive only.
#include "GFXFileManager/FileManager.h"
#include "SilkroadOnline/Client/client/VipIcons.h"
#include <stdio.h>
#include <string.h>
#include <math.h>

typedef int (__stdcall *CreateFM)(DWORD,IFileManager**,DWORD);
typedef int (__stdcall *FreeFM)(IFileManager*);
static const DWORD colors[]={0,0x8291a3,0xf18440,0xddeaff,0xffc126,0x36ecde,0xc276ff};
static const char* digits[]={"","010110010010111","111001111100111","111001111001111",
                             "101101111001001","111100111001111","111100111101111"};
static DWORD Tint(DWORD c,int light)
{
    DWORD out=0xff000000;
    for(int shift=0;shift<=16;shift+=8)
    {
        int n=(c>>shift)&255;
        n+=light>0?(255-n)*light/100:n*light/100;
        out|=(DWORD)n<<shift;
    }
    return out;
}
static DWORD Pixel(unsigned tier,int x,int y)
{
    // Stepped enamel shield, metallic chamfer and high contrast inset numeral.
    const int d=abs(2*x-31);
    const int edge=min(min(28-d,2*y-2-d/4),min(60-2*y-d*2/3,78-2*y-d*3/2));
    if(edge<0)return 0;
    if(edge<3)return 0xff090a13;
    const DWORD c=colors[tier];
    if(edge<8)return Tint(c,edge<5?(x<16||y<8?85:20):(x<16?0:-38));
    if(edge<10)return Tint(c,-72);
    if(x>=10 && x<22 && y>=6 && y<21)
    {
        const int col=(x-10)/4,row=(y-6)/3;
        if(digits[tier][row*3+col]=='1')return Tint(c,y<14?95:60);
    }
    if(abs(2*y-47)+d<=4)return Tint(c,75);
    return Tint(c,-80+(21-y)/2);
}
static void Badge(unsigned tier,DWORD* data)
{
    memset(data,0,4244);
    memcpy(data,"JMXVDDJ 1000",12);
    data[3]=4232;data[4]=3;data[5]=0x20534444;
    data[6]=124;data[7]=0x1007;data[8]=data[9]=32;
    data[24]=32;data[25]=0x41;data[27]=32;
    data[28]=0xff0000;data[29]=0xff00;data[30]=255;data[31]=0xff000000;
    data[32]=0x1002;
    for(int y=0;y<32;++y)for(int x=0;x<32;++x)data[37+y*32+x]=Pixel(tier,x,y);
}
static bool Process(IFileManager* fm,bool write)
{
    if(!fm->SetCurrentDirectory("icon") || !fm->SetCurrentDirectory("skill") ||
       !fm->SetCurrentDirectory("etc"))return false;
    for(unsigned i=VipBuff::Iron;i<=VipBuff::Top;++i)
    {
        DWORD data[1061],check[1061],n=0;
        Badge(i,data);
        const char* name=strrchr(VipIcons::Path(i),'\\')+1;
        HANDLE h=write?fm->CreateWriteFile(name,sizeof(data)):fm->Open(name,GENERIC_READ,0);
        if(!h || h==INVALID_HANDLE_VALUE)return false;
        bool ok=write?fm->Write(h,data,sizeof(data),&n)!=0:
            (fm->GetFileSize(h,NULL)==sizeof(data) && fm->Read(h,check,sizeof(check),&n) &&
             !memcmp(data,check,sizeof(data)));
        fm->Close(h);
        if(!ok || n!=sizeof(data))return false;
        printf("%s %s %lu\n",write?"wrote":"verified",name,n);
    }
    return true;
}
static int __cdecl Report(int,const char* text,const char* caption)
{
    fprintf(stderr,"%s %s\n",caption,text);return 1;
}
int main(int argc,char** argv)
{
    if(argc!=3 || (strcmp(argv[2],"stage") && strcmp(argv[2],"verify")))return 1;
    HMODULE dll=LoadLibraryA(argv[1]);
    if(!dll)return 2;
    CreateFM create=(CreateFM)GetProcAddress(dll,"GFXDllCreateObject");
    FreeFM release=(FreeFM)GetProcAddress(dll,"GFXDllReleaseObject");
    IFileManager* fm=NULL;
    if(!create || !release)return 3;
    create(1,&fm,0x1007);
    if(!fm)return 4;
    fm->SetCallback(Report);
    bool ok=true;
    for(int pass=strcmp(argv[2],"stage")?1:0;pass<2 && ok;++pass)
    {
        if(!fm->OpenContainer("VipStage.pk2","169841",pass==0)){ok=false;break;}
        ok=Process(fm,pass==0);
        fm->CloseContainer();
    }
    release(fm);FreeLibrary(dll);
    return ok?0:5;
}

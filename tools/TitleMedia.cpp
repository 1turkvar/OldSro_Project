// Run only against a staging copy. All source entries are read-only.
#include "GFXFileManager/FileManager.h"
#include <stdio.h>
#include <string.h>
#include <vector>
typedef int (__stdcall *CreateFM)(DWORD,IFileManager**,DWORD);
typedef int (__stdcall *FreeFM)(IFileManager*);
static bool Transfer(IFileManager* from,IFileManager* to,const char* name,DWORD size,bool verify)
{
    if(!size || size>1024*1024) return false;
    std::vector<BYTE> bytes(size),copy(size);
    DWORD n=0;
    HANDLE h=from->Open(name,GENERIC_READ,0);
    if(h==INVALID_HANDLE_VALUE || from->GetFileSize(h,NULL)!=size ||
       !from->Read(h,&bytes[0],size,&n) || n!=size) return false;
    from->Close(h);
    if(!verify)
    {
        h=to->CreateWriteFile(name,size);
        if(h==INVALID_HANDLE_VALUE || !to->Write(h,&bytes[0],size,&n) || n!=size) return false;
        to->Close(h);
    }
    h=to->Open(name,GENERIC_READ,0);
    if(h==INVALID_HANDLE_VALUE || to->GetFileSize(h,NULL)!=size ||
       !to->Read(h,&copy[0],size,&n) || n!=size) return false;
    to->Close(h);
    return bytes==copy;
}
static int __cdecl Report(int,const char* text,const char* caption){fprintf(stderr,"%s %s\n",caption,text);return 1;}
int main(int argc,char** argv)
{
    if(argc!=5 || strcmp(argv[3],"TitleStage.pk2")) return 1;
    HMODULE dll=LoadLibraryA(argv[1]);
    CreateFM create=(CreateFM)GetProcAddress(dll,"GFXDllCreateObject");
    FreeFM release=(FreeFM)GetProcAddress(dll,"GFXDllReleaseObject");
    if(!create||!release) return 2;
    IFileManager *src=NULL,*dst=NULL;
    create(1,&src,0x1007);create(1,&dst,0x1007);
    if(!src||!dst) return 3;
    src->SetCallback(Report);dst->SetCallback(Report);
    if(!src->OpenContainer(argv[2],"169841",0)) return 3;
    for(int pass=0;pass<2;++pass)
    {
        if(!dst->OpenContainer(argv[3],"169841",pass==0)) return 4;
        FILE* manifest=fopen(argv[4],"rt");
        if(!manifest) return 5;
        char name[256];unsigned size=0;int count=0;
        while(fscanf(manifest,"%255s %u",name,&size)==2)
        {
            if(strstr(name,"..")||strchr(name,':')||strchr(name,'\\')) return 6;
            if(strncmp(name,"interface/title/title_",22) && strncmp(name,"res_ui/title_",13)) return 7;
            LARGE_INTEGER root;root.QuadPart=256;
            src->SetCurrentDirectoryPos(root);dst->SetCurrentDirectoryPos(root);
            char* p=name;
            while(char* slash=strchr(p,'/'))
            {
                *slash=0;
                if(!src->SetCurrentDirectory(p)) return 8;
                if(!dst->SetCurrentDirectory(p))
                {
                    if(pass || !dst->CreateDirectory(p) || !dst->SetCurrentDirectory(p)) return 9;
                }
                p=slash+1;
            }
            if(!Transfer(src,dst,p,size,pass!=0)){printf("Failed %s\n",p);return 10;}
            ++count;
        }
        fclose(manifest);dst->CloseContainer();
        printf("%s %d\n",pass?"verified":"written",count);
        if(count!=51) return 11;
    }
    src->CloseContainer();release(src);release(dst);FreeLibrary(dll);
    return 0;
}

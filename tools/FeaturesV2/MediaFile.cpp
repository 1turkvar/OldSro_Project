// VC8 x86. Operate on a working copy only.
#include "GFXFileManager/FileManager.h"
#include <stdio.h>
#include <vector>
int main(int argc,char** argv)
{
    if (argc!=5 || (strcmp(argv[1],"read") && strcmp(argv[1],"write"))) return 1;
    const bool write=!strcmp(argv[1],"write");
    if (write && strcmp(argv[2],"Flowers.staged.pk2")) return 2;
    HMODULE lib=LoadLibraryA("GFXFileManager.dll");
    if (!lib) return 3;
    typedef int (__stdcall *Create)(DWORD,IFileManager**,DWORD);
    typedef int (__stdcall *Release)(IFileManager*);
    Create create=(Create)GetProcAddress(lib,"GFXDllCreateObject");
    Release release=(Release)GetProcAddress(lib,"GFXDllReleaseObject");
    IFileManager* fm=NULL;
    if (!create || !release) return 4;
    create(1,&fm,0x1007);
    if (!fm || !fm->OpenContainer(argv[2],"169841",write ? 1 : 0)) return 5;
    FILE* file=fopen(argv[4],write ? "rb" : "wb");
    if (!file) return 6;
    DWORD size=0,done=0;
    HANDLE h;
    if (write)
    {
        fseek(file,0,SEEK_END);
        size=ftell(file);
        rewind(file);
        h=fm->CreateWriteFile(argv[3],size);
    }
    else
    {
        h=fm->Open(argv[3],GENERIC_READ,0);
        if (h!=INVALID_HANDLE_VALUE) size=fm->GetFileSize(h,NULL);
    }
    bool ok=false;
    if (h!=INVALID_HANDLE_VALUE && size && size<128*1024*1024)
    {
        std::vector<BYTE> buf(size);
        if (write) ok=fread(&buf[0],1,size,file)==size && fm->Write(h,&buf[0],size,&done);
        else ok=fm->Read(h,&buf[0],size,&done) && fwrite(&buf[0],1,size,file)==size;
        fm->Close(h);
    }
    fclose(file);
    fm->CloseContainer();
    release(fm);
    return ok && done==size ? 0 : 7;
}

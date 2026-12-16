#pragma once
#include "../../LiveTooltip.h"
#include "LevelProfileFile.h"
namespace LiveTooltip
{
    struct Profile
    {
        DWORD revision,old;
        Profile():revision(0),old(DefaultOld){}
    };
    inline bool Read(const std::string& dir,Profile& out)
    {
        if(dir.empty()) return false;
        HANDLE file=CreateFileA((dir+"OldTooltip.dat").c_str(),GENERIC_READ,
            FILE_SHARE_READ|FILE_SHARE_DELETE,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
        if(file==INVALID_HANDLE_VALUE)
        {
            if(GetLastError()!=ERROR_FILE_NOT_FOUND) return false;
            out=Profile();
            return true;
        }
        DWORD image[5]={0},bytes=0;
        BOOL ok=ReadFile(file,image,sizeof(image),&bytes,NULL);
        CloseHandle(file);
        if(!ok || bytes!=16 || image[0]!=0x3150544F || !image[1] || image[2]>1 ||
           image[3]!=~(image[0]^image[1]^image[2])) return false;
        out.revision=image[1];
        out.old=image[2];
        return true;
    }
    inline bool Publish(const std::string& dir,const Profile& expected,DWORD value)
    {
        if(dir.empty() || value>1 || expected.revision==MAXDWORD) return false;
        const std::string path=dir+"OldTooltip.dat";
        HANDLE lock=CreateFileA((path+".lock").c_str(),GENERIC_WRITE,0,NULL,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
        if(lock==INVALID_HANDLE_VALUE) return false;
        Profile current;
        bool ok=false;
        if(Read(dir,current) && current.revision==expected.revision && current.old==expected.old)
        {
            const std::string tmp=path+".tmp";
            HANDLE file=CreateFileA(tmp.c_str(),GENERIC_WRITE,0,NULL,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
            if(file!=INVALID_HANDLE_VALUE)
            {
                DWORD image[]={0x3150544F,expected.revision+1,value,0},bytes=0;
                image[3]=~(image[0]^image[1]^image[2]);
                ok=WriteFile(file,image,sizeof(image),&bytes,NULL) && bytes==sizeof(image) && FlushFileBuffers(file);
                CloseHandle(file);
                ok=ok && MoveFileExA(tmp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH);
                if(!ok) DeleteFileA(tmp.c_str());
            }
        }
        CloseHandle(lock);
        return ok;
    }
}

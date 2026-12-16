#pragma once
#include <winsock2.h>
#include <windows.h>
#include <string>
#include "UIWindowProfile.h"

namespace UIProfile
{
struct WindowPolicy
{
    static const char* Name(){return "UIWindowSwitch.dat";}
    static DWORD Magic(){return 0x32574955;}
    static DWORD Initial(){return Defaults();}
    static bool Valid(DWORD flags){return UIProfile::Valid(flags);}
};

template<class Policy> struct Store
{
    struct Profile
    {
        DWORD revision,old;
        Profile():revision(0),old(Policy::Initial()){}
    };
    static bool Read(const std::string& dir,Profile& out)
    {
        if(dir.empty()) return false;
        HANDLE file=CreateFileA((dir+Policy::Name()).c_str(),GENERIC_READ,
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
        if(!ok || bytes!=16 || image[0]!=Policy::Magic() || !image[1] || !Policy::Valid(image[2]) ||
           image[3]!=~(image[0]^image[1]^image[2])) return false;
        out.revision=image[1];
        out.old=image[2];
        return true;
    }
    static bool Publish(const std::string& dir,const Profile& expected,DWORD value)
    {
        if(dir.empty() || !Policy::Valid(value) || expected.revision==MAXDWORD) return false;
        const std::string path=dir+Policy::Name();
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
                DWORD image[]={Policy::Magic(),expected.revision+1,value,0},bytes=0;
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
};
typedef Store<WindowPolicy> WindowStore;
}

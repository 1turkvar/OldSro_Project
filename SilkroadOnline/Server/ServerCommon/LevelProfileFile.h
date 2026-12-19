#pragma once
#include "LevelLimits.h"
#include <winsock2.h>
#include <windows.h>
#include <string>
namespace LevelLimits
{
inline std::string Directory()
{
    char file[MAX_PATH];
    DWORD size=GetModuleFileNameA(NULL,file,MAX_PATH);
    if (!size || size>=MAX_PATH) return "";
    char* slash=strrchr(file,'\\');
    if (!slash) return "";
    slash[1]=0;
    return file;
}
struct Image
{
    int format;
    Profile profile;
    unsigned int digest;
};
inline bool Read(const std::string& dir,Profile& p)
{
    if (dir.empty()) return false;
    HANDLE f=CreateFileA((dir+"LevelLimits.dat").c_str(),GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,0,NULL);
    if (f==INVALID_HANDLE_VALUE)
    {
        if (GetLastError()!=ERROR_FILE_NOT_FOUND) return false;
        p=Profile();
        return true;
    }
    Image data;
    DWORD bytes=0,high=0;
    bool ok=GetFileSize(f,&high)==sizeof(data) && !high &&
        ReadFile(f,&data,sizeof(data),&bytes,NULL) && bytes==sizeof(data);
    CloseHandle(f);
    if (!ok || data.format!=Format || !data.profile.Valid() || data.profile.revision<=0 ||
        data.profile.reference<0 || data.digest!=data.profile.Digest()) return false;
    p=data.profile;
    return true;
}
class Guard
{
    HANDLE handle;
    Guard(const Guard&);
    Guard& operator=(const Guard&);
public:
    Guard():handle(INVALID_HANDLE_VALUE){}
    ~Guard(){ if(handle!=INVALID_HANDLE_VALUE) CloseHandle(handle); }
    bool Open(const std::string& dir,bool publish)
    {
        if(dir.empty() || handle!=INVALID_HANDLE_VALUE) return false;
        handle=CreateFileA((dir+"LevelLimits.lock").c_str(),GENERIC_READ,
            publish?0:FILE_SHARE_READ,NULL,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
        return handle!=INVALID_HANDLE_VALUE;
    }
};
inline bool Start()
{
    static Guard running;
    std::string dir=Directory();
    return running.Open(dir,false) && Read(dir,Current());
}
inline bool Publish(const std::string& dir,const Profile& p,bool* replaced=NULL)
{
    if(replaced) *replaced=false;
    if(dir.empty() || !p.Valid() || p.revision<=0 || p.reference<0) return false;
    std::string path=dir+"LevelLimits.dat", tmp=path+".new";
    HANDLE f=CreateFileA(tmp.c_str(),GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
    if(f==INVALID_HANDLE_VALUE) return false;
    Image data={Format,p,p.Digest()};
    DWORD bytes=0;
    bool ok=WriteFile(f,&data,sizeof(data),&bytes,NULL) && bytes==sizeof(data) && FlushFileBuffers(f);
    CloseHandle(f);
    if(!ok || !MoveFileExA(tmp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))
    {
        DeleteFileA(tmp.c_str());
        return false;
    }
    if(replaced) *replaced=true;
    Profile check;
    return Read(dir,check) && check.Digest()==p.Digest();
}
inline int EditorLimit(Key key)
{
    Profile p;
    std::string dir=Directory();
    if(dir.empty() || !Read(dir+"..\\Server_Bin\\",p)) return 0;
    return key==Player && !p.Custom()?140:p.value[key];
}
}

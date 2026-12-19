#pragma once
#include "../../../../../SilkroadOnline/Server/ServerCommon/LevelProfileFile.h"

namespace LevelDistribution
{
using LevelLimits::Profile;

inline std::string ClientDir(const std::string& server)
{
    return server + "..\\Client_Bin\\";
}

inline bool Matches(const std::string& dir,const Profile& expected)
{
    Profile actual;
    return expected.revision>0 && LevelLimits::Read(dir,actual) &&
        actual.revision==expected.revision && actual.reference==expected.reference &&
        memcmp(actual.value,expected.value,sizeof(actual.value))==0;
}

// Keep the exact previous file, including an unreadable profile that needs repair.
class Backup
{
    std::string path,copy;
    bool existed,keep;
    Backup(const Backup&);
    Backup& operator=(const Backup&);
public:
    explicit Backup(const std::string& dir):path(dir+"LevelLimits.dat"),
        copy(path+".rollback"),existed(false),keep(false) {}
    ~Backup() { if(existed && !keep) DeleteFileA(copy.c_str()); }
    bool Save()
    {
        if(GetFileAttributesA(copy.c_str())!=INVALID_FILE_ATTRIBUTES ||
           GetLastError()!=ERROR_FILE_NOT_FOUND) return false;
        existed=CopyFileA(path.c_str(),copy.c_str(),TRUE)!=0;
        return existed || GetLastError()==ERROR_FILE_NOT_FOUND;
    }
    bool Restore()
    {
        if(!existed) return DeleteFileA(path.c_str()) || GetLastError()==ERROR_FILE_NOT_FOUND;
        keep=true;
        return MoveFileExA(copy.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)!=0;
    }
};

// Caller holds the exclusive server profile guard throughout both replacements.
inline const char* Publish(const std::string& server,const Profile& proposal)
{
    if(server.empty() || !proposal.Valid() || proposal.revision<=0 || proposal.reference<0)
        return "Invalid level profile.";
    const std::string client=ClientDir(server);
    const bool changeClient=!Matches(client,proposal);
    const bool changeServer=!Matches(server,proposal);
    Backup oldClient(client),oldServer(server);
    if((changeClient && !oldClient.Save()) || (changeServer && !oldServer.Save()))
        return "Check Client_Bin, Server_Bin, file permissions and LevelLimits.dat.rollback.";
    bool clientMoved=false,serverMoved=false;
    const char* error=NULL;
    if(changeClient && !LevelLimits::Publish(client,proposal,&clientMoved))
        error="Cannot update Client_Bin. Check LevelLimits.dat and .new. Server unchanged.";
    else if(changeServer && !LevelLimits::Publish(server,proposal,&serverMoved))
        error="Server publish failed. Check Server_Bin and retry.";
    else if(!Matches(client,proposal) || !Matches(server,proposal))
        error="Profile verification failed. Query and retry.";
    if(error)
    {
        bool restored=!serverMoved || oldServer.Restore();
        if(clientMoved && !oldClient.Restore()) restored=false;
        return restored ? error :
            "Rollback failed. Check LevelLimits.dat.rollback before restart.";
    }
    return NULL;
}
}

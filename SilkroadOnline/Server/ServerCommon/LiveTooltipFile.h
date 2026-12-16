#pragma once
#include "../../LiveTooltip.h"
#include "LevelProfileFile.h"
#include "../../UIProfileFile.h"
namespace LiveTooltip
{
    struct TooltipPolicy
    {
        static const char* Name(){return "OldTooltip.dat";}
        static DWORD Magic(){return 0x3150544F;}
        static DWORD Initial(){return DefaultOld;}
        static bool Valid(DWORD value){return value<=1;}
    };
    typedef UIProfile::Store<TooltipPolicy> File;
    typedef File::Profile Profile;
    inline bool Read(const std::string& dir,Profile& out){return File::Read(dir,out);}
    inline bool Publish(const std::string& dir,const Profile& expected,DWORD value)
    {
        return File::Publish(dir,expected,value);
    }
}

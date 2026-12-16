#pragma once
#include "SilkroadOnline/TitleAchievementCommon.h"
class CGObjPC;
namespace Titles
{
    bool Post(CGObjPC* pc,int kind,int target=0,__int64 amount=1);
    unsigned long ActiveId(CGObjPC* pc);
    void Tick();
}

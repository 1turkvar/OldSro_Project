#pragma once
#include "SilkroadOnline/VipBuff.h"
class CGObjPC;
namespace VipBuff
{
    void Enter(CGObjPC* pc);
    void Tick();
    unsigned char Active(CGObjPC* pc);
    void Notify(CGObjPC* viewer,CGObjPC* subject);
}

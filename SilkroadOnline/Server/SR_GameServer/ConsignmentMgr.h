#pragma once
#include "../../ConsignmentTrade.h"
class CGObjPC;
class CGObjChar;
namespace Consignment {
    void Tick();
    bool IsConvoy(CGObjChar* obj);
    void Died(CGObjChar* obj);
    unsigned char Marker(CGObjChar* obj);
    bool Control(CGObjPC* pc, unsigned char action);
    bool Hit(CGObjPC* pc, CGObjChar* target, bool killed);
}

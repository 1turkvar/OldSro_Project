#pragma once

#include <windows.h>
#include <string>
#include "../../ItemChestProtocol.h"

class CGObjPC;
class CMsg;

namespace ItemChest
{
    bool Event(CGObjPC* player,const char* code,DWORD qty,BYTE source);
    void RollBook(CGObjPC* player, CMsg* msg);
    void Handle(CGObjPC* player, CMsg* msg);
    bool DeliverAtLogin(unsigned long jid, unsigned long charID);
    bool PurchaseToChest(CGObjPC* player, const GUID& requestID, DWORD package,
                         int own, int gift, int point, const std::string& items);
}

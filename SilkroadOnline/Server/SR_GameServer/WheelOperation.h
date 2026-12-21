#pragma once
#include "../../Wheel.h"
#include "SR_GameServer/Enchant_EnchantAvatarItem.h"

class CWheelEnchant : public CEnchant_EnchantMagicStone
{
public:
    Wheel::Detail detail;
    Wheel::Result result;
    explicit CWheelEnchant(CGObjPC* pc):CEnchant_EnchantMagicStone(pc) {}
};

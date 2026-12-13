#include "../../SilkroadOnline/GoriExchange.h"
#include <assert.h>
#include <stdio.h>

int main()
{
    unsigned long amount = 0;
    assert(Gori::Fee(5185000,amount));
    assert(amount == 51850 * Gori::EquipmentPricePercent);
    assert(!Gori::Fee(0x100000000ui64,amount));
    std::string target;
    assert(!Gori::Choice("ITEM_CH_SHIELD_01_A",0,target));
    assert(!Gori::Choice("ITEM_CH_RING_11_A_RARE",0,target));
    assert(Gori::Choice("ITEM_CH_SWORD_01_A",0,target) && target=="ITEM_CH_BLADE_01_A");
    assert(Gori::Choice("ITEM_EU_M_LIGHT_01_BA_A",0,target) && target=="ITEM_EU_M_CLOTHES_01_BA_A");
    int histogram[6] = {0};
    for (int i=0;i<=100;++i)
    {
        assert(Gori::PlusForRoll(7,i)==7);
        unsigned char plus = Gori::PlusForRoll(0,i);
        assert(plus<=5);
        ++histogram[plus];
    }
    int expected[] = {31,30,15,15,8,2};
    for (int j=0;j<6;++j)
        assert(histogram[j]==(Gori::ApplyRigidRules && Gori::RollPlus ? expected[j] : j==0 ? 101 : 0));
    puts("PASS fee, overflow, shield, accessory, CH weapon, EU armor, plus 101 draws");
    return 0;
}

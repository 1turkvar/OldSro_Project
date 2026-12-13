#include "../../SilkroadOnline/GoriExchange.h"
#include <assert.h>
#include <stdio.h>

static unsigned short Item(int tid2, int tid3, int tid4)
{
    return (unsigned short)(12 | (tid2<<5) | (tid3<<7) | (tid4<<11));
}

int main()
{
    const unsigned short sword = Item(1,6,2), blade = Item(1,6,3);
    const unsigned short heavy = Item(1,11,3), robe = Item(1,9,3);
    assert(Gori::EquipmentPair(sword,blade));
    assert(Gori::EquipmentPair(heavy,robe));
    assert(!Gori::EquipmentPair(heavy,Item(1,9,2)));
    assert(!Gori::EquipmentPair(heavy,Item(1,2,3)));
    assert(!Gori::EquipmentPair(heavy,sword));
    assert(!Gori::EquipmentPair(sword,sword));
    assert(!Gori::EquipmentSource(Item(1,6,16)));
    assert(!Gori::EquipmentSource(Item(1,4,2)));
    assert(!Gori::EquipmentSource(Item(1,5,3)));
    assert(!Gori::EquipmentSource(Item(1,12,2)));
    assert(!Gori::EquipmentSource(Item(2,1,1)));
    assert(Gori::CouponSource(Item(3,9,0)));
    assert(Gori::CouponSource(Item(3,3,16)));
    assert(!Gori::CouponSource(Item(3,14,2)));
    assert(!Gori::CouponSource(Item(3,12,8)));
    assert(!Gori::CouponSource(Item(3,9,1)));
    for (unsigned int type=0;type<=65535;++type)
        assert(!(Gori::CouponSource((unsigned short)type) && Gori::EquipmentSource((unsigned short)type)));
    puts("PASS Gori type separation, TradeGift, local coupon, WIN/LOSE, slot, shield, fortress");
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

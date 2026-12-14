#pragma once
// Private extension. All request fields are little-endian in the existing game stream.
namespace Consignment {
    // Only the transmitted rarity high nibble is tagged. Server monster class stays intact.
    enum { LeaderMarker=12, PackMarker=13, GuardMarker=14 };
    // Local Media.pk2 ids. Rigid TRADE_COS_T_* records refer to these models by code.
    enum { Behemoth=22692, Rhino=23258, WhiteElephant=23250, Ox=3915 };
    const int LeaderModel=Behemoth;
    inline int AnimalModel(int marker)
    {
        return marker==LeaderMarker ? LeaderModel : (marker==PackMarker ? Ox : 0);
    }
    enum { InvestRequest=0x75E1, Reply=0xB5E1, Box=38025, SpecialTrader=2010,
           GMKind=0xCE, Start=1, Pause=2, End=3, Deposit=4, Waypoint=5, Arrive=6,
           Destroyed=7, Reserve=8, Paid=9 };
}

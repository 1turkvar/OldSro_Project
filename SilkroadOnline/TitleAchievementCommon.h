#pragma once
namespace TitleAchievementCommon
{
    const bool Enabled = true;
    enum { OpcodeReq=0x7602, Titles=0x3601, Active=0xB602, Progress=0x3612 };
    enum { Equip=-2, Sync=-1, GoldGain=0, GoldUse=1, Potion=6, Level=8, Monster=10,
           Arena=17, Styria=19, Fortress=20, Investment=21, TargetTrade=22 };
}

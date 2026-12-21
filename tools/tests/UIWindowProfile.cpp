// Run from an empty test directory. Links the production switch implementation.
#include "../../SilkroadOnline/Server/ServerCommon/LiveTooltipFile.h"
#include "../../SilkroadOnline/Client/client/Windows/CUIWindowSwitch.h"
#include "../../SilkroadOnline/Client/client/Core/ClientLog.h"
#include <stdio.h>

static int layouts=0,menus=0,warnings=0;
void CUIWindowSwitch::RefreshLiveWindows(bool closeMenu,bool layoutBuffs)
{
    if(closeMenu) ++menus;
    if(layoutBuffs) ++layouts;
}
void ClientLog_Write(EClientLogLevel level,const char*,const char*,...)
{
    if(level==CLOG_WARN) ++warnings;
}
#define CHECK(v) do { if(!(v)){printf("FAIL %d\n",__LINE__);return 1;} ++count; } while(0)
int main(int argc,char**)
{
    using namespace UIProfile;
    int count=0;
    const std::string dir=LevelLimits::Directory();
    CHECK(!dir.empty());
    CUIWindowSwitch& ui=CUIWindowSwitch::Instance();
    if(argc>1)
    {
        CHECK(!ui.bOldSettings && ui.bOldGuild && !ui.bOldLogin && !ui.bOldUnderBar && ui.OldAlchemyTabCount==2);
        CHECK(ui.bOldCombatLog && ui.bDisableTargetMenu && !ui.oldBuffWnd);
        printf("PASS restart %d\n",count);
        return 0;
    }
    WindowStore::Profile start,stored;
    CHECK(WindowStore::Read(dir,start) && !start.revision && start.old==Defaults());
    CHECK(ui.bOldTooltip && ui.bOldLogin && ui.bOldQuest && ui.OldAlchemyTabCount==4);
    DWORD flags=Defaults();
    CHECK(!Set(flags,Tooltip,0) && !Set(flags,Guild,2) && !Set(flags,Cape,0));
    CHECK(!ui.bOldGuild && !Enabled(flags,Guild) && Editable(Guild) && !Live(Guild));
    DWORD legacy=flags;
    CHECK(!Decode(LegacyVersion,flags|Bit(Guild),legacy) && legacy==flags);
    CHECK(Decode(LegacyVersion,flags,legacy));
    CHECK(!Set(flags,-1,0) && !Set(flags,Count,1));
    CHECK(!Set(flags,AlchemyTabs,3) && !Set(flags,WorldMap,2) && flags==Defaults());
    CHECK(!WindowStore::Publish(dir,start,Bit(Cape)));
    for(int i=CombatLog;i<Cape;++i)
    {
        int value=i==AlchemyTabs?2:!Enabled(flags,i);
        DWORD previous=flags;
        CHECK(Set(flags,i,value) && Value(flags,i)==value);
        CHECK((previous^flags)==Bit(i));
    }
    CHECK(ui.bOldSettings && Value(flags,OldOption)==1 && !Live(OldOption));
    DWORD original=flags;
    CHECK(!Set(flags,OldOption,2) && flags==original);
    CHECK(Set(flags,OldOption,0) && flags==(original|Bit(OldOption)));
    CHECK(!Decode(GuildVersion,flags,legacy));
    CHECK(WindowStore::Publish(dir,start,flags));
    CHECK(!WindowStore::Publish(dir,start,Defaults()));
    CHECK(WindowStore::Read(dir,stored) && stored.old==flags && stored.revision==1);
    LiveTooltip::Profile tip;
    CHECK(LiveTooltip::Read(dir,tip) && !tip.revision);
    CHECK(LiveTooltip::Publish(dir,tip,0));
    CHECK(WindowStore::Read(dir,stored) && stored.old==flags);
    ui.ReceiveProfile(1,flags);
    ui.ReceiveProfile(Version,flags|Bit(Tooltip));
    CHECK(ui.bOldCombatLog && !ui.oldBuffWnd && !layouts);
    ui.ReceiveProfile(Version,flags);
    ui.ReceiveProfile(Version,flags);
    CHECK(!ui.bOldCombatLog && !ui.bDisableTargetMenu && ui.oldBuffWnd && layouts==1);
    ui.ReceiveProfile(GuildVersion,original);
    ui.ReceiveProfile(LegacyVersion,original & ~Bit(Guild));
    CHECK(ui.bOldSettings);
    CHECK(!ui.bOldGuild);
    CHECK(ui.bOldLogin && ui.bOldExchange && ui.OldAlchemyTabCount==4);
    ui.BeginInterface();
    CHECK(!ui.bOldSettings && ui.bOldLogin && !ui.bOldExchange && ui.OldAlchemyTabCount==2);
    CHECK(!ui.bOldMainPopupTabs && !ui.bOldUnderBar && !ui.bOldQuest && !ui.bOldWorldMap);
    CHECK(!ui.bOldItemMall && !ui.bOldStallNetwork && !ui.bOldEnchant && !ui.bOldCos);
    CHECK(!ui.bOldSkillName && !ui.bOldTarget && !ui.bNewExtQuickSlot && !ui.bSroMacroBot);
    CHECK(!ui.bItemLinking && !ui.bAchievementTitleSystem && ui.bOldTooltip && ui.bOldCape && ui.bOldGuild);
    ui.BeginCharacterSelect();
    CHECK(!ui.bOldLogin);
    ui.ReceiveProfile(Version,Defaults());
    CHECK(menus==1 && layouts==2 && ui.bDisableTargetMenu && !ui.oldBuffWnd);
    ui.BeginInterface();
    ui.BeginCharacterSelect();
    CHECK(ui.bOldSettings && !ui.bOldGuild && ui.bOldLogin && ui.bOldUnderBar && ui.bItemLinking && ui.OldAlchemyTabCount==4);
    ui.ReceiveProfile(Version,flags);
    CHECK(!warnings);
    printf("PASS %d checks\n",count);
    return 0;
}

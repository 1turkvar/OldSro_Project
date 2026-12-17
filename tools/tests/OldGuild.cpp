#include "../../SilkroadOnline/Client/client/Windows/OldGuildRules.h"
#include <stdio.h>
#define CHECK(x) do{if(!(x)){printf("FAIL line %d\n",__LINE__);return 1;}++checks;}while(0)
int main()
{
    using namespace OldGuild;
    int checks=0;
    Member me;
    for(int i=101;i<=106;++i) CHECK(!me.Allows(i,8,true));
    me.guild=17;me.self=5;me.level=3;
    CHECK(me.Allows(Leave,0,false) && me.Allows(Points,0,false));
    CHECK(!me.Allows(Invite,0,false) && !me.Allows(Expel,8,true));
    CHECK(!me.Allows(Position,8,true) && !me.Allows(Notice,0,false));
    me.rights=19;
    CHECK(me.Allows(Notice,0,false) && me.Allows(Invite,0,false));
    CHECK(!me.Allows(Expel,5,true) && !me.Allows(Expel,8,false));
    CHECK(me.Confirm(17,5,Expel,8,true));
    CHECK(!me.Confirm(18,5,Expel,8,true) && !me.Confirm(17,6,Expel,8,true));
    me.master=true;
    CHECK(!me.Allows(Leave,0,false) && !me.Allows(Nickname,8,true));
    me.level=4;
    CHECK(me.Allows(Nickname,8,true) && me.Allows(Position,8,true));
    Approval pending;
    pending.Open(34,me);
    CHECK(!pending.Take(35,me,Position,8,true));
    CHECK(pending.Take(34,me,Position,8,true) && !pending.Take(34,me,Position,8,true));
    pending.Open(42,me);
    me.rights=0;
    CHECK(!pending.Take(42,me,Notice,0,false));
    CHECK(!me.Confirm(17,5,Expel,8,true));
    CHECK(PageId(-1)==-1 && PageId(6)==-1);
    CHECK(PageId(0)==10 && PageId(1)==11 && PageId(2)==12);
    CHECK(PageId(3)==13 && PageId(4)==15 && PageId(5)==14);
    CHECK(Scroll(-1,42,11)==0 && Scroll(3,0,11)==0);
    CHECK(Scroll(5,11,11)==0 && Scroll(5,12,11)==1);
    CHECK(Scroll(4,20,9)==4 && Scroll(20,20,9)==11);
    CHECK(Scroll(8,9,6)==3 && Scroll(7,8,3)==5);
    CHECK(Page(-6,0)==0 && Page(6,6)==0 && Page(6,7)==6 && Page(60,50)==48);
    CHECK(WheelStep(0)==0 && WheelStep(120)==-1);
    CHECK(WheelStep(-120)==1 && WheelStep(0xFF88)==1);
    CHECK(VisibleRows(-1)==0 && VisibleRows(0)==0 && VisibleRows(6)==0);
    const int sizes[]={0,9,6,11,11,11};
    for(int tab=1;tab<=5;++tab)
    {
        int rows=VisibleRows(tab);
        CHECK(rows==sizes[tab]);
        CHECK(RowIndex(tab,199)==-1 && RowIndex(tab,200)==0);
        CHECK(RowIndex(tab,199+rows)==rows-1 && RowIndex(tab,200+rows)==-1);
        CHECK(RowIndex(tab,220)==-1 && RowIndex(tab,230)==-1);
        CHECK(Scroll(WheelStep(120),rows+1,rows)==0);
        CHECK(Scroll(WheelStep(0xFF88),rows+1,rows)==1);
        CHECK(Scroll(1+WheelStep(-120),rows+1,rows)==1);
        CHECK(Scroll(1+WheelStep(120),rows+1,rows)==0);
        CHECK(Scroll(1,0,rows)==0);
    }
    CHECK(RowIndex(2,210)==-1 && RowIndex(2,212)==-1);
    CHECK(RowIndex(5,210)==10);
    printf("PASS %d guild checks\n",checks);
    return 0;
}

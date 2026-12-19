#include "../../SilkroadOnline/Client/client/Windows/OldGuildRules.h"
#include "../../SilkroadOnline/GuildDonation.h"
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
    int row=-1,bit=-1;
    for(int r=0;r<GrantRows;++r)
        for(int b=0;b<RightsPerMember;++b)
            CHECK(GrantCell(2111+r*20+b,row,bit) && row==r && bit==b);
    CHECK(!GrantCell(2110,row,bit) && !GrantCell(2116,row,bit) && !GrantCell(2196,row,bit));
    CHECK(GrantIndex(0,0,true)==0 && GrantIndex(1,1,true)==1);
    CHECK(GrantIndex(0,6,true)==5 && GrantIndex(5,6,true)==0 && GrantIndex(4,6,false)==4);
    CHECK(Scroll(6,6,GrantRows)==1 && Scroll(4,3,GrantRows)==0);
    unsigned long rights=0x100;
    CHECK(!EditGrant(rights,0,true,false,0) && rights==0x100);
    CHECK(!EditGrant(rights,5,true,true,0) && !EditGrant(rights,-1,true,true,0));
    CHECK(!EditGrant(rights,2,true,true,13) && rights==0x100);
    CHECK(EditGrant(rights,2,true,true,12) && rights==0x104);
    CHECK(EditGrant(rights,2,false,true,13) && rights==0x100);
    for(int b=0;b<5;++b)CHECK(EditGrant(rights,b,true,true,0));
    CHECK(rights==0x11F);
    int amount=0;
    CHECK(GuildDonation::Parse(L"50",amount) && amount==50);
    CHECK(!GuildDonation::Parse(L"0",amount) && !GuildDonation::Parse(L"3a",amount));
    CHECK(!GuildDonation::Parse(L"2147483648",amount));
    CHECK(GuildDonation::Capacity(100,INT_MAX-9,INT_MAX-8)==8);
    CHECK(GuildDonation::Check(9,100,INT_MAX-9,INT_MAX-8)==GuildDonation::AboveLimit);
    CHECK(GuildDonation::Check(8,100,INT_MAX-9,INT_MAX-8)==GuildDonation::Accepted);
    Approval gp;
    gp.Open(12,me);
    CHECK(gp.Take(12,me,Points,0,false) && !gp.Take(12,me,Points,0,false));
    gp.Open(13,me);
    ++me.guild;
    CHECK(!gp.Take(13,me,Points,0,false));
    LetterKey k;
    CHECK(!k.Matches(0,0,0,0,true));
    k.player=12;k.id=34;k.index=2;k.time=56;
    CHECK(k.Matches(12,2,34,56,true));
    CHECK(!k.Matches(13,2,34,56,true) && !k.Matches(12,3,34,56,true));
    CHECK(!k.Matches(12,2,35,56,true) && !k.Matches(12,2,34,57,true));
    CHECK(!k.Matches(12,2,34,56,false));
    k.index=255;
    CHECK(!k.Matches(12,255,34,56,true));
    CHECK(DeliverRead(71,71,true));
    CHECK(!DeliverRead(71,72,true) && !DeliverRead(71,71,false));
    CHECK(!DeliverRead(0,0,true));
    CHECK(CanCompose(5,5,0,0,true,false));
    CHECK(CanCompose(5,5,1,1,true,true) && CanCompose(5,5,2,2,true,true));
    CHECK(!CanCompose(5,6,1,1,true,true) && !CanCompose(5,5,1,2,true,true));
    CHECK(!CanCompose(5,5,1,1,true,false) && !CanCompose(5,5,2,2,false,true));
    CHECK(!CanCompose(5,5,3,3,true,true) && !CanCompose(0,0,0,0,true,true));
    printf("PASS %d guild checks\n",checks);
    return 0;
}

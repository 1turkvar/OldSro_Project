#include "DonationPolicy.h"
#include <assert.h>
#include <stdio.h>
using namespace GuildDonation;
int main()
{
    int n;
    assert(sizeof(int)==4);
    assert(!Parse(NULL,n) && !Parse(L"",n) && !Parse(L"0",n));
    assert(!Parse(L"-2",n) && !Parse(L"2a",n));
    assert(!Parse(L"2147483648",n) && !Parse(L"999999999999",n));
    assert(Parse(L"2147483647",n) && n==INT_MAX);
    assert(Check(n,INT_MAX,0,0)==Accepted);
    assert(Check(0,100,0,0)==Invalid && Check(UINT_MAX,100,0,0)==Invalid);
    assert(Check(1,1,-1,0)==Invalid && Check(1,1,0,-1)==Invalid);
    assert(Check(1,-1,0,0)==Invalid && Check(2,1,0,0)==NotEnoughSP);
    assert(Check(1,5,INT_MAX,0)==GuildFull);
    assert(Check(1,5,0,INT_MAX)==MemberFull);
    assert(Capacity(100,INT_MAX-8,INT_MAX-5)==5);
    assert(Check(6,100,INT_MAX-8,INT_MAX-5)==AboveLimit);
    assert(Check(5,100,INT_MAX-8,INT_MAX-5)==Accepted);
    int guild=INT_MAX-10;
    assert(Check(8,10,guild,0)==Accepted);
    guild+=8;
    assert(Check(8,10,guild,0)==AboveLimit);
    assert(Check(2,10,guild,0)==Accepted);
    puts("PASS: parsing, signed bounds, both GP limits, SP, stale snapshot recheck");
    return 0;
}

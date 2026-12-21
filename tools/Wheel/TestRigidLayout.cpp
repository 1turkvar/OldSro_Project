// Offline layout rehearsal. Never write the trial output to a live shard.
#include "../../SilkroadOnline/Wheel.h"
#include <stdio.h>
#include <assert.h>

typedef unsigned __int64 Raw;
const Raw marker=0x4000000000000000ui64;
const unsigned shift[]={0,3,6,9,12,15,18,20,21};
const unsigned mask[]={7,7,7,7,7,7,3,1,127};

bool Encode(Raw& header,unsigned field,unsigned value)
{
    if(field>=9 || (header & ~0xfffffffui64)!=marker) return false;
    if(field==7 && value==400) value=1;
    else if(field==7 && value) return false;
    if(value>mask[field]) return false;
    header=(header & ~((Raw)mask[field]<<shift[field])) | ((Raw)value<<shift[field]);
    return true;
}
unsigned Decode(Raw header,unsigned field)
{
    unsigned value=(unsigned)(header>>shift[field]) & mask[field];
    return field==7 ? value*400 : value;
}

int main()
{
    Raw header=marker;
    for(unsigned i=0;i<9;++i)
    {
        unsigned max=i==7 ? 400 : mask[i];
        assert(Encode(header,i,max) && Decode(header,i)==max);
        Raw saved=header;
        assert(!Encode(header,i,max+1) && saved==header);
    }
    assert(header==(marker|0xfffffffui64));
    for(int i=0;i<9;++i) assert(Encode(header,i,0));
    assert(header==marker);
    Raw rows[12]={0};
    for(int i=0;i<4;++i) assert(Encode(header,i,6));
    rows[0]=header;
    for(int i=1;i<=11;++i) rows[i]=((Raw)i<<32)|68;
    for(int i=0;i<4;++i) assert(Decode(rows[0],i)==6);
    for(int i=1;i<=11;++i) assert((unsigned)rows[i]==68 && rows[i]>>32==i);
    // Legacy rows without special fields, captured by read-only SQL on 2026-12-21.
    const Raw sample[]={78774009966ui64,14349500490ui64,10054533383ui64,22939435082ui64,
        87363944534ui64,10054533188ui64,14349500526ui64,18644467786ui64,87363944534ui64};
    rows[0]=marker;
    for(int i=0;i<9;++i)
    {
        assert(Wheel::Tagged((unsigned)sample[i]));
        rows[i+1]=sample[i]&0xffffffff0000ffffui64;
        assert((rows[i+1]|Wheel::Tag)==sample[i]);
    }
    puts("PASS offline 9 fields, 11+4 layout, 9 legacy rows round trip");
}

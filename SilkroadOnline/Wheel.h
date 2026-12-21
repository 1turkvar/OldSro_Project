#pragma once
#include <string.h>
#include <wchar.h>

namespace Wheel
{
    enum { Request=0x19, LocalKind=8, Rejected=0x5474, NameSize=64 };
    struct Result
    {
        __int64 rows[12];
        unsigned char count;
    };
    struct Detail
    {
        unsigned char mode;
        char name[NameSize];
        unsigned before,after;
        Detail():mode(1),before(0),after(0) { name[0]=0; }
    };
    typedef unsigned __int64 Raw;
    const Raw Marker=0x4000000000000000ui64;
    enum { Protections=4, VirtualBase=12 };
    inline int Field(unsigned code)
    {
        static const unsigned codes[]={0x61746861,0x736f6c69,0x6c75636b,0x61737472};
        for(int i=0;i<Protections;++i) if(codes[i]==code) return i;
        return -1;
    }
    static const char* const NamesA[]={"MATTR_ATHANASIA","MATTR_SOLID","MATTR_LUCK","MATTR_ASTRAL"};
    static const wchar_t* const NamesW[]={L"MATTR_ATHANASIA",L"MATTR_SOLID",L"MATTR_LUCK",L"MATTR_ASTRAL"};
    inline bool Header(Raw raw) { return (raw & ~0xfffui64)==Marker; }
    template<class T> inline bool Packed(const T* rows,int count)
    {
        return count>0 && count<=12 && Header(rows[0]);
    }
    inline unsigned Read(Raw raw,int field)
    {
        return Header(raw) && field>=0 && field<Protections ? (unsigned)(raw>>(3*field))&7 : 0;
    }
    inline bool Put(Raw& raw,int field,unsigned value)
    {
        if(!Header(raw) || field<0 || field>=Protections || value>7) return false;
        int shift=field*3;
        raw=(raw & ~(7ui64<<shift)) | ((Raw)value<<shift);
        return true;
    }
    // Legacy format uses a tag on each normal line.
    const unsigned Tag = 0x574C0000u;
    inline bool Tagged(unsigned low) { return (low & 0xffff0000u) == Tag; }
    inline int Kind(const char* code)
    {
        if (!code) return 0;
        if (!strcmp(code, "ITEM_ETC_WHEEL_FATE")) return 1;
        if (!strcmp(code, "ITEM_ETC_WHEEL_FORTUNE")) return 2;
        if (!strcmp(code, "ITEM_ETC_WHEEL_PEN")) return 3;
        return 0;
    }
    inline bool Stone(const wchar_t* code)
    {
        return code && (!wcscmp(code,L"ITEM_ETC_WHEEL_FATE") ||
                        !wcscmp(code,L"ITEM_ETC_WHEEL_FORTUNE") ||
                        !wcscmp(code,L"ITEM_ETC_WHEEL_PEN"));
    }
    template<class T> inline bool Active(const T* rows, int count)
    {
        return count > 0 && count <= 12 && (Header(rows[0]) || Tagged((unsigned)rows[0]));
    }
    template<class T> inline bool Total(const T* rows, int count, int index, unsigned long& value)
    {
        if(index<0 || index>=count || count>12) return false;
        if(Packed(rows,count))
        {
            if(!index) return false;
        }
        else if (!Active(rows,count) || !Tagged((unsigned)rows[index])) return true;
        for (int i=Packed(rows,count)?1:0; i<count; ++i)
        {
            if ((unsigned)rows[i] != (unsigned)rows[index]) continue;
            if (i < index) return false;
            if (i > index) value += (unsigned)(rows[i] >> 32);
        }
        return true;
    }
}

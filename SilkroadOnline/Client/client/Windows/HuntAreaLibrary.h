#pragma once

#include <windows.h>
#include <stdio.h>
#include <wchar.h>
#include "HuntPolygon.h"
#include "HuntRules.h"

enum { HUNT_AREA_LIMIT=32, HUNT_AREA_NAME_LENGTH=24 };
struct HuntGeometry
{
    wchar_t name[HUNT_AREA_NAME_LENGTH+1];
    WORD region;
    DWORD count;
    DWORD corners[HuntPolygon::MAX_CORNERS];

    bool Decode(HuntPolygon& shape) const
    {
        if (!name[0] || name[HUNT_AREA_NAME_LENGTH] || count<3 || count>HuntPolygon::MAX_CORNERS)
            return false;
        HuntPolygon draft={0};
        for (DWORD i=0;i<count;++i)
            if (!draft.Add(region,LOWORD(corners[i]),HIWORD(corners[i]))) return false;
        if (!draft.Valid()) return false;
        shape=draft;
        return true;
    }

    bool Encode(const wchar_t* text,const HuntPolygon& shape)
    {
        if (!text || !shape.Valid()) return false;
        while (*text && *text<=L' ') ++text;
        size_t length=wcslen(text);
        while (length && text[length-1]<=L' ') --length;
        if (!length || length>HUNT_AREA_NAME_LENGTH) return false;
        for (size_t i=0;i<length;++i)
            if (text[i]<L' ') return false;
        ZeroMemory(this,sizeof(*this));
        wcsncpy_s(name,_countof(name),text,length);
        region=(WORD)shape.region;
        count=shape.count;
        for (unsigned i=0;i<count;++i)
            corners[i]=MAKELONG(shape.points[i].x,shape.points[i].z);
        return true;
    }
};
C_ASSERT(sizeof(HuntGeometry)==184);
struct NamedHuntArea : HuntGeometry
{
    DWORD hasProfile,filter,search,chase,pickup,berserk;
    HuntRules rules;
    bool ValidProfile() const
    {
        return hasProfile==1 && filter<5 && search<3 && chase<=10 && pickup>=1 && pickup<=5 &&
            berserk<=1 && rules.Valid() && (!(rules.flags&HuntRules::ONLY_LIST) || rules.HasAllowed());
    }
};
C_ASSERT(sizeof(NamedHuntArea)==916);

// Each slot is a single checksummed record. User-entered names never become INI keys.
struct HuntAreaLibrary
{
    enum { EMPTY, VALID, DAMAGED };
    static void Section(int slot,wchar_t (&section)[48])
    {
        swprintf_s(section,_countof(section),L"Hunt polygon v1 %02d",slot);
    }
    static int Read(const wchar_t* path,const wchar_t* owner,int slot,NamedHuntArea& entry)
    {
        wchar_t section[48],probe[4];
        Section(slot,section);
        if (!GetPrivateProfileStringW(section,owner,L"",probe,_countof(probe),path)) return EMPTY;
        HuntPolygon shape;
        ZeroMemory(&entry,sizeof(entry));
        if (GetPrivateProfileStructW(section,owner,&entry,sizeof(entry),path))
            return entry.ValidProfile() && entry.Decode(shape) ? VALID : DAMAGED;
        ZeroMemory(&entry,sizeof(entry));
        return GetPrivateProfileStructW(section,owner,&entry,sizeof(HuntGeometry),path) && entry.Decode(shape)
            ? VALID : DAMAGED;
    }
    static bool Write(const wchar_t* path,const wchar_t* owner,int slot,NamedHuntArea* entry)
    {
        wchar_t section[48];
        Section(slot,section);
        if (entry && !entry->ValidProfile()) return false;
        if (!WritePrivateProfileStructW(section,owner,entry,entry ? sizeof(*entry) : 0,path)) return false;
        NamedHuntArea check;
        const int state=Read(path,owner,slot,check);
        return entry ? state==VALID && !memcmp(&check,entry,sizeof(check)) : state==EMPTY;
    }
};

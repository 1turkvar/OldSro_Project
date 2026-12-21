#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace Wheel
{
    struct Rules
    {
        int degree, limit[4], lines[4][11], weights[9][9];
    };
    static const int Sizes[] = {6,5,6,7,6,4,9,8,9};
    static const char* const Names[] = {"Weapon","Shield","Head","Chest","Legs",
                                      "ArmorSub","Earring","Necklace","Ring"};
    inline int Group(int type, int slot)
    {
        if (type==6) return 0;
        if (type==4) return 1;
        if (type==5 || type==12) return slot>=1 && slot<=3 ? 5+slot : -1;
        if (((type>=1 && type<=3) || (type>=9 && type<=11)) && slot>=1 && slot<=6)
            return slot==1 ? 2 : slot==3 ? 3 : slot==4 ? 4 : 5;
        return -1;
    }
    inline bool Row(FILE* f, const char* name, int* out, int count, bool distribution)
    {
        char buf[512];
        do {
            if (!fgets(buf,sizeof(buf),f) || strlen(buf)>=sizeof(buf)-1) return false;
        } while (buf[0]=='#' || buf[0]=='\n' || buf[0]=='\r');
        char* p=buf;
        size_t len=strlen(name);
        if (strncmp(p,name,len) || p[len]!='=') return false;
        p+=len+1;
        int total=0;
        for (int i=0;i<count;++i)
        {
            char* end=NULL;
            long v=strtol(p,&end,10);
            if (end==p || v<0 || v>10000 || (i+1<count && *end!=',')) return false;
            out[i]=v;
            total+=v;
            p=end+(i+1<count);
        }
        return !p[strspn(p," \t\r\n")] && (!distribution || total==10000);
    }
    inline bool Parse(FILE* f, Rules& current)
    {
        Rules r={0};
        if (!Row(f,"Degree",&r.degree,1,false) || r.degree<1 || r.degree>13 ||
            !Row(f,"Max",r.limit,3,false)) return false;
        const char* tiers[]={"Star","Moon","Sun"};
        for (int i=0;i<3;++i)
        {
            if (r.limit[i]<1 || r.limit[i]>11 || !Row(f,tiers[i],r.lines[i],11,true)) return false;
            int sum=0;
            for (int j=0;j<r.limit[i];++j) sum+=r.lines[i][j];
            if (!sum) return false;
        }
        for (int i=0;i<9;++i)
            if (!Row(f,Names[i],r.weights[i],Sizes[i],true)) return false;
        char tail[512];
        r.limit[3]=r.limit[0];
        memcpy(r.lines[3],r.lines[0],sizeof(r.lines[0]));
        bool normal=false;
        for (;;)
        {
            long offset=ftell(f);
            if(!fgets(tail,sizeof(tail),f)) break;
            if(*tail=='#' || !tail[strspn(tail," \t\r\n")]) continue;
            if(normal || offset<0 || fseek(f,offset,SEEK_SET) ||
                !Row(f,"NormalMax",&r.limit[3],1,false) || r.limit[3]<1 || r.limit[3]>11 ||
                !Row(f,"Normal",r.lines[3],11,true)) return false;
            int sum=0;
            for(int j=0;j<r.limit[3];++j) sum+=r.lines[3][j];
            if(!sum) return false;
            normal=true;
        }
        if (ferror(f)) return false;
        current=r;
        return true;
    }
    inline int Draw(const int* weights,int count)
    {
        int sum=0;
        for (int i=0;i<count;++i) sum+=weights[i];
        if (!sum) return -1;
        int v;
        do { v=rand(); } while (v >= (RAND_MAX / sum)*sum);
        v%=sum;
        for (int i=0;i<count;++i)
            if ((v-=weights[i])<0) return i;
        return -1;
    }
    inline int Count(const Rules& r,int tier,int kind,int previous,int keep,bool first=false)
    {
        int cap=r.limit[tier];
        if (cap>12-keep) cap=12-keep;
        if (cap<1) return 0;
        if (kind==1)
        {
            if(first && previous>cap) return 0;
            int rolled=Draw(r.lines[tier],cap)+1;
            if(!rolled) return 0;
            if(rolled<2 && cap>=2) rolled=2;
            return first && previous>rolled ? previous : rolled;
        }
        return previous<=cap ? previous : 0;
    }
}

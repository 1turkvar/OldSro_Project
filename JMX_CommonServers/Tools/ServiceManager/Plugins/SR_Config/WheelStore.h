#pragma once
#include <windows.h>
#include <string>
#include <vector>
#include "../../../../../SilkroadOnline/Server/SR_GameServer/WheelRules.h"

namespace WheelStore
{
struct Field
{
    std::string label;
    int group, original, value;
};
struct Editor
{
    std::vector<Field> fields;
    std::string source;
    static const char* Name(int g)
    {
        static const char* names[]={"Degree","Max","Star","Moon","Sun"};
        return g<5 ? names[g] : g==14?"NormalMax":g==15?"Normal":Wheel::Names[g-5];
    }
    static int Size(int g) { return g==0||g==14?1:g==1?3:g<5||g==15?11:Wheel::Sizes[g-5]; }
    static int High(int g) { return g==0?13:g==1||g==14?11:10000; }
    static bool Read(const std::string& path,std::string& bytes,Wheel::Rules& rules)
    {
        FILE* f=NULL;
        if(fopen_s(&f,path.c_str(),"rb") || !f) return false;
        char buf[16384];
        size_t n=fread(buf,1,sizeof(buf),f);
        bool ok=n && n<sizeof(buf) && !ferror(f) && !memchr(buf,0,n) &&
                !fseek(f,0,SEEK_SET) && Wheel::Parse(f,rules);
        fclose(f);
        if(ok) bytes.assign(buf,n);
        return ok;
    }
    bool Load(const std::string& path)
    {
        fields.clear();
        Wheel::Rules r;
        if(!Read(path,source,r)) return false;
        const char* labels[]={
            "STR INT DUR HR EVADE_BLOCK CRITICAL","STR INT DUR EVADE_CRITICAL BLOCKRATE",
            "STR INT DUR ER HP MP","STR INT DUR ER HP MP REGENHPMP","STR INT DUR ER HP MP",
            "STR INT DUR ER","STR INT FROST BURN ESHOCK POISON ZOMBIE CSMP SLEEP",
            "STR INT FROST BURN ESHOCK POISON ZOMBIE STUN",
            "STR INT FROST BURN ESHOCK POISON ZOMBIE DISEASE FEAR"};
        for(int g=0;g<16;++g)
        {
            int* values=g==0?&r.degree:g==1?r.limit:g<5?r.lines[g-2]:
                g==14?&r.limit[3]:g==15?r.lines[3]:r.weights[g-5];
            std::string names=g>=5 && g<14?labels[g-5]:"";
            for(int j=0;j<Size(g);++j)
            {
                Field f;
                f.group=g;
                f.original=f.value=values[j];
                f.label=Name(g);
                if(g==1) f.label+=j==0?" - Star":j==1?" - Moon":" - Sun";
                else if((g>=2 && g<5) || g==15)
                {
                    char line[32];
                    sprintf_s(line,sizeof(line)," - %d line(s)",j+1);
                    f.label+=line;
                }
                else if(g>=5 && g<14)
                {
                    size_t end=names.find(' ');
                    f.label+=" - "+names.substr(0,end);
                    if(end!=std::string::npos) names.erase(0,end+1);
                }
                fields.push_back(f);
            }
        }
        return true;
    }
    bool Stage(int index,int value)
    {
        if(index<0 || (size_t)index>=fields.size()) return false;
        int group=fields[index].group;
        if(value<(group<2||group==14?1:0) || value>High(group)) return false;
        fields[index].value=value;
        return true;
    }
    int Check(char* status,size_t length) const
    {
        int sum[16]={0},active[4]={0},dirty=0,normalMax=0;
        if(fields.empty()) return 0;
        for(size_t i=0;i<fields.size();++i)
        {
            const Field& f=fields[i];
            sum[f.group]+=f.value;
            if(f.group==14) normalMax=f.value;
            if(f.group==15 && normalMax-->0) active[3]+=f.value;
            if(f.value!=f.original) ++dirty;
            if(f.group>=2 && f.group<=4 && (int)i-4-(f.group-2)*11<fields[f.group-1].value)
                active[f.group-2]+=f.value;
        }
        for(int g=2;g<16;++g)
            if(g!=14 && (sum[g]!=10000 || (g<5 && !active[g-2]) || (g==15 && !active[3])))
            {
                sprintf_s(status,length,"%s total %d / 10000. Keep positive weight within Max. Stage remaining edits.",Name(g),sum[g]);
                return -1;
            }
        sprintf_s(status,length,"%d changes. All totals valid. Save all applies on next use. Query or Clear discards edits.",dirty);
        return dirty;
    }
    std::string Render() const
    {
        std::string result=source;
        size_t start=0,index=0;
        if(result.find("\nNormalMax=")==std::string::npos)
            result+="\r\nNormalMax=\r\nNormal=\r\n";
        for(int g=0;g<16;++g)
        {
            while(start<result.size() && (result[start]=='#'||result[start]=='\r'||result[start]=='\n'))
            {
                size_t next=result.find('\n',start);
                if(next==std::string::npos) return "";
                start=next+1;
            }
            std::string line=std::string(Name(g))+"=";
            if(result.compare(start,line.size(),line)) return "";
            for(int j=0;j<Size(g);++j)
            {
                char value[16];
                sprintf_s(value,sizeof(value),"%s%d",j?",":"",fields[index++].value);
                line+=value;
            }
            result.replace(start,result.find_first_of("\r\n",start)-start,line);
            start+=line.size();
        }
        return result;
    }
    bool Save(const std::string& path) const
    {
        char status[200];
        if(Check(status,sizeof(status))<=0) return false;
        std::string updated=Render(),tmp=path+".srconfig.tmp",current;
        if(updated.empty()) return false;
        SYSTEMTIME t;
        GetLocalTime(&t);
        char suffix[64];
        sprintf_s(suffix,sizeof(suffix),".%04u%02u%02u-%02u%02u%02u-%03u.bak",
                  t.wYear,t.wMonth,t.wDay,t.wHour,t.wMinute,t.wSecond,t.wMilliseconds);
        std::string backup=path+suffix;
        if(GetFileAttributesA(backup.c_str())!=INVALID_FILE_ATTRIBUTES) return false;
        HANDLE h=CreateFileA(tmp.c_str(),GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
        if(h==INVALID_HANDLE_VALUE) return false;
        DWORD done=0;
        bool ok=WriteFile(h,updated.data(),(DWORD)updated.size(),&done,NULL)!=0 &&
                done==updated.size() && FlushFileBuffers(h)!=0;
        CloseHandle(h);
        Wheel::Rules r;
        if(ok && Read(tmp,current,r) && current==updated && Read(path,current,r) && current==source &&
           ReplaceFileA(path.c_str(),tmp.c_str(),backup.c_str(),0,NULL,NULL))
            return Read(path,current,r) && current==updated;
        DeleteFileA(tmp.c_str());
        return false;
    }
};
}

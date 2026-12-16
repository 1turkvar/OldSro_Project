#pragma once
#define NOMINMAX
#include <windows.h>
#include <stdio.h>
#include <float.h>
#include <math.h>
#include <algorithm>
#include <vector>
#include <map>
#include <set>
#include <string>
#include "JMX_Library/gfx/GFXFileManager/CBlowFish.h"
#include "JMX_Library/gfx/GFXFileManager/SPackObj.h"
#include "JMX_Library/gfx/GFXFileManager/SPackHeader.h"
#include "SilkroadOnline/Client/Landscape/MapEngine/SBlockMapData.h"

typedef std::wstring Text;
inline Text number(int value) {
    wchar_t buf[32];
    _itow_s(value, buf, 32, 10);
    return buf;
}
inline int limit(int n, int lo, int hi) { return std::max(lo,std::min(n,hi)); }
inline Text regionPath(int id) { return number(id >> 8) + L"\\" + number(id & 255) + L".m"; }

#pragma pack(push,1)
struct Terrain {
    char header[12];
    SBlockMapData blocks[36];

    bool valid() const {
        if (memcmp(header,"JMXVMAPM1000",12)) return false;
        for (int b=0;b<36;++b)
            for (int v=0;v<289;++v)
                if (!_finite(blocks[b].aVertex[v].fHeight)) return false;
        return true;
    }
    const SMapVertex& at(int x,int z) const {
        int bx=std::min(x/16,5), bz=std::min(z/16,5);
        return blocks[bz*6+bx].aVertex[(z-bz*16)*17+x-bx*16];
    }
    float height(int x,int z) const { return at(limit(x,0,96),limit(z,0,96)).fHeight; }
    void paint(int x,int z,int radius,WORD tile) {
        for(int b=0;b<36;++b) for(int v=0;v<289;++v) {
            int i=b%6*16+v%17,j=b/6*16+v/17;
            if(i==0 || j==0 || i==96 || j==96 || (i-x)*(i-x)+(j-z)*(j-z)>radius*radius) continue;
            WORD& w=blocks[b].aVertex[v].wTexture;
            w=WORD((w&0xfc00)|(tile&1023));
        }
    }
    // A shared vertex is stored separately in up to four blocks.
    void brush(int x,int z,int radius,int power,int mode,float target) {
        std::vector<float> values(97*97);
        int x0=std::max(1,x-radius), x1=std::min(95,x+radius);
        int z0=std::max(1,z-radius), z1=std::min(95,z+radius);
        for(int j=z0;j<=z1;++j) for(int i=x0;i<=x1;++i) {
            float h=height(i,j);
            double d=sqrt(double((i-x)*(i-x)+(j-z)*(j-z)));
            double weight=std::max(0.0,1.0-d/(radius+0.5));
            double delta=mode==0 ? power : -power;
            if(mode==2) delta=((double(height(i-1,j))+height(i+1,j)+height(i,j-1)+height(i,j+1))/4-h)*power/20;
            if(mode==3) delta=(double(target)-h)*power/20;
            values[j*97+i]=float(h+weight*delta);
        }
        for(int b=0;b<36;++b) {
            SBlockMapData& block=blocks[b];
            float lo=FLT_MAX, hi=-FLT_MAX;
            bool changed=false;
            for(int v=0;v<289;++v) {
                int i=b%6*16+v%17, j=b/6*16+v/17;
                float& h=block.aVertex[v].fHeight;
                if(i>=x0 && i<=x1 && j>=z0 && j<=z1 && (i-x)*(i-x)+(j-z)*(j-z)<=radius*radius) {
                    float next=values[j*97+i];
                    if(_finite(next) && h!=next) { h=next; changed=true; }
                }
                lo=std::min(lo,h); hi=std::max(hi,h);
            }
            if(changed) { block.fHeightMax=std::max(hi,block.fHeightMax); block.fHeightMin=std::min(lo,block.fHeightMin); }
        }
    }
};
#pragma pack(pop)
C_ASSERT(sizeof(Terrain)==92712);

class File {
    HANDLE h;
    File(const File&);
    File& operator=(const File&);
public:
    File(const Text& path,bool create=false) {
        h=CreateFileW(path.c_str(),create?GENERIC_WRITE:GENERIC_READ,create?0:FILE_SHARE_READ,
            NULL,create?CREATE_NEW:OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
    }
    ~File(){ if(ok()) CloseHandle(h); }
    bool ok() const { return h!=INVALID_HANDLE_VALUE; }
    bool read(unsigned __int64 pos,void* dst,DWORD size,bool exact=false) {
        LARGE_INTEGER end,offset;
        offset.QuadPart=pos;
        DWORD got=0;
        return ok() && GetFileSizeEx(h,&end) && offset.QuadPart>=0 && offset.QuadPart<=end.QuadPart-size
            && (!exact || end.QuadPart==size) && SetFilePointerEx(h,offset,NULL,FILE_BEGIN)
            && ReadFile(h,dst,size,&got,NULL) && got==size;
    }
    bool write(const void* src,DWORD size) {
        DWORD written=0;
        return ok() && WriteFile(h,src,size,&written,NULL) && written==size && FlushFileBuffers(h);
    }
};

inline bool readTerrain(const Text& path,Terrain& data) {
    File f(path);
    return f.read(0,&data,sizeof(data),true) && data.valid();
}

inline bool saveTerrain(const Text& path,const Terrain& data) {
    if(!data.valid()) return false;
    Text tmp=path+L".tmp."+number(GetCurrentProcessId());
    bool done=false;
    {
        File f(tmp,true);
        if(!f.ok()) return false;
        done=f.write(&data,sizeof(data));
    }
    Terrain check;
    done=done && readTerrain(tmp,check) && !memcmp(&data,&check,sizeof(data));
    if(done && GetFileAttributesW(path.c_str())!=INVALID_FILE_ATTRIBUTES) {
        if(readTerrain(path,check) && !memcmp(&data,&check,sizeof(data))) {
            DeleteFileW(tmp.c_str());
            return true;
        }
        done=CopyFileW(path.c_str(),(path+L".bak").c_str(),FALSE)!=FALSE;
    }
    if(done && MoveFileExW(tmp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)) return true;
    DeleteFileW(tmp.c_str());
    return false;
}

typedef std::vector<BYTE> Bytes;
typedef std::string Path;
inline Path normalized(Path s) {
    for(size_t i=0;i<s.size();++i) {
        if(s[i]=='\\') s[i]='/';
        if(s[i]>='A' && s[i]<='Z') s[i]=char(s[i]+32);
    }
    while(!s.empty() && s[0]=='/') s.erase(0,1);
    return s;
}
class MapPack {
    struct Entry { unsigned __int64 pos; DWORD size; };
    typedef std::map<Path,Entry> Index;
    Index assets;
    CBlowFish cipher;
    bool encrypted;
    std::set<unsigned __int64> visited;
    std::map<int,unsigned __int64> entries;
    Text source;
    bool scan(File& f,unsigned __int64 pos,const Path& prefix,int depth) {
        if(depth>32) return false;
        SPackObj items[PACK_DIR_ENTRIES];
        while(pos) {
            if(pos<PACK_ROOT_DIR_POS || !visited.insert(pos).second || visited.size()>65536 ||
               !f.read(pos,items,sizeof(items))) return false;
            if(encrypted) cipher.Decode((BYTE*)items,(BYTE*)items,sizeof(items));
            for(int i=0;i<PACK_DIR_ENTRIES;++i) {
                SPackObj& e=items[i];
                if(e.byType==PACK_OBJ_EMPTY) continue;
                if(!memchr(e.szName,0,sizeof(e.szName))) return false;
                Path name=normalized(e.szName);
                if(name.empty() || name=="." || name=="..") continue;
                Path path=prefix+name;
                if(e.byType==PACK_OBJ_DIRECTORY && !scan(f,e.qwPos,path+"/",depth+1)) return false;
                if(e.byType!=PACK_OBJ_FILE) continue;
                Entry entry={e.qwPos,e.dwSize};
                assets[path]=entry;
                if(depth==1 && e.dwSize==sizeof(Terrain)) {
                    int z,x; char ext[8]={0};
                    if(sscanf_s(path.c_str(),"%3d/%3d%7s",&z,&x,ext,8u)==3 && !strcmp(ext,".m") &&
                       z>=0 && z<256 && x>=0 && x<256) entries[z*256+x]=e.qwPos;
                }
            }
            pos=items[PACK_DIR_ENTRIES-1].qwNextChain;
        }
        return true;
    }
public:
    bool open(const Text& path,bool data=false) {
        File f(path);
        SPackHeader header;
        entries.clear(); visited.clear(); assets.clear(); source.clear();
        if(!f.read(0,&header,sizeof(header)) || memcmp(header.szSignature,"JoyMax File Manager!\n",21) ||
           header.dwVersion!=PACK_VERSION) return false;
        encrypted=header.bEncrypted!=0;
        // Same Map.pk2 directory codec as CGame::OpenPackFiles.
        cipher.Initialize((const BYTE*)"169841",6);
        if(!scan(f,PACK_ROOT_DIR_POS,"",0)) { entries.clear(); assets.clear(); return false; }
        visited.clear();
        source=path;
        return data?!assets.empty():!entries.empty();
    }
    void takeIndex(MapPack& other) { entries.swap(other.entries); assets.swap(other.assets); source.swap(other.source); }
    bool contains(const Path& path) const { return assets.find(normalized(path))!=assets.end(); }
    bool read(const Path& path,Bytes& bytes) const {
        bytes.clear();
        Index::const_iterator it=assets.find(normalized(path));
        if(it==assets.end() || !it->second.size || it->second.size>32*1024*1024) return false;
        File f(source);
        bytes.resize(it->second.size);
        if(f.read(it->second.pos,&bytes[0],it->second.size)) return true;
        bytes.clear(); return false;
    }
    bool has(int id) const { return entries.find(id)!=entries.end(); }
    int count() const { return int(entries.size()); }
    int first() const { return entries.empty()?-1:entries.begin()->first; }
    bool load(int id,Terrain& data) const {
        if(!has(id)) return false;
        File f(source);
        return f.read(entries.find(id)->second,&data,sizeof(data)) && data.valid();
    }
};

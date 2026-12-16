#pragma once
#include "Terrain.h"
#include <d3dx9.h>
#include <sstream>
#include "SilkroadOnline/Client/Landscape/MapEngine/SMapObjectRecord.h"
#include "SilkroadOnline/Client/client/Core/SDDJRecord.h"

class Reader {
    const Bytes& data;
    size_t pos;
    Reader& operator=(const Reader&);
public:
    bool ok;
    Reader(const Bytes& b):data(b),pos(0),ok(true) {}
    bool magic(const char* s) const { return data.size()>=12 && !memcmp(&data[0],s,strlen(s)); }
    bool seek(size_t at) { if(at>data.size()) ok=false; else pos=at; return ok; }
    size_t offset() const { return pos; }
    bool take(void* dst,size_t n) {
        if(!ok || n>data.size()-pos) return ok=false;
        if(dst && n) memcpy(dst,&data[pos],n);
        pos+=n; return true;
    }
    DWORD word32() { DWORD n=0; take(&n,4); return n; }
    WORD word16() { WORD n=0; take(&n,2); return n; }
    Path name() {
        DWORD n=word32();
        if(n>2048 || !take(NULL,n)) { ok=false; return ""; }
        return n?normalized(Path((const char*)&data[pos-n],n)):"";
    }
};
typedef std::map<DWORD,Path> Names;
inline bool catalog(const MapPack& pack,bool tiles,Names& names) {
    names.clear();
    Bytes bytes;
    if(!pack.read(tiles?"tile2d.ifo":"object.ifo",bytes)) return false;
    std::istringstream in(Path((const char*)&bytes[0],bytes.size()));
    Path line;
    if(!std::getline(in,line)) return false;
    bool second=tiles && line.find("1000")==Path::npos;
    std::getline(in,line);
    while(std::getline(in,line)) {
        char* end=NULL;
        unsigned long id=strtoul(line.c_str(),&end,10);
        if(end==line.c_str()) continue;
        size_t a=line.find('"'),b=Path::npos;
        if(a!=Path::npos) b=line.find('"',a+1);
        if(second && b!=Path::npos) {
            a=line.find('"',b+1);
            if(a!=Path::npos) b=line.find('"',a+1);
        }
        if(a!=Path::npos && b!=Path::npos && b>a+1)
            names[id]=normalized(line.substr(a+1,b-a-1));
    }
    return !names.empty();
}
struct Placement {
    SMapObjectRecord record;
    D3DXVECTOR3 position;
    std::vector<size_t> offsets;
};
typedef std::vector<Placement> Instances;
inline bool placements(const Bytes& bytes,int id,Instances& result) {
    Reader r(bytes);
    if(!r.magic("JMXVMAPO1001")) return false;
    r.seek(12);
    std::map<DWORD,size_t> keys;
    Instances objects;
    for(int cell=0;cell<36;++cell) {
        r.word16();
        for(int group=0;group<3;++group) {
            WORD count=r.word16();
            for(int j=0;j<count;++j) {
                Placement item;
                SMapObjectRecord& o=item.record;
                size_t at=r.offset();
                if(!r.take(&o,sizeof(o))) return false;
                if((o.byFlags&SMapObjectRecord::FLAG_SKIP) || (o.dwNameIndex&SMapObjectRecord::NO_NAME)) continue;
                if(!_finite(o.vPosition.x) || !_finite(o.vPosition.y) || !_finite(o.vPosition.z) ||
                   !_finite(o.fYaw)) return false;
                DWORD key=o.GetCacheKey();
                if(keys.count(key)) {
                    objects[keys[key]].offsets.push_back(at);
                    continue;
                }
                if(objects.size()>=32768) return false;
                item.position=o.vPosition;
                item.position.x+=1920.f*((o.wRegionId&255)-(id&255));
                item.position.z+=1920.f*((o.wRegionId>>8)-(id>>8));
                item.offsets.push_back(at);
                keys[key]=objects.size();
                objects.push_back(item);
            }
        }
    }
    if(!r.ok) return false;
    result.swap(objects);
    return true;
}
inline Path objectPath(int id) {
    char p[32]; sprintf_s(p,sizeof(p),"%d/%d.o2",id>>8,id&255); return p;
}
inline Path directoryOf(const Path& s) {
    return s.substr(0,s.find_last_of('/')+1);
}
inline Path diffusePath(const MapPack& data,Path path,const Path& bmt,const Path& bsr) {
    if(path.empty()) return "";
    if(path.find("data/")==0) path.erase(0,5);
    const Path dirs[]={"",directoryOf(bmt),directoryOf(bsr)};
    for(int k=0;k<3;++k) {
        Path test=dirs[k]+path;
        size_t dot=test.find_last_of('.');
        if(dot!=Path::npos) test=test.substr(0,dot)+".ddj";
        if(data.contains(test)) return test;
    }
    return "";
}
struct Material {
    Path texture;
    bool cutout;
    Material():cutout(false) {}
};
typedef std::map<Path,Material> Materials;
inline void readBmt(const MapPack& data,const Path& path,const Path& bsr,Materials& materials) {
    Bytes bytes;
    if(!data.read(path,bytes)) return;
    Reader r(bytes);
    if(!r.magic("JMXVBMT") || !r.seek(12)) return;
    DWORD count=r.word32();
    if(count>4096) return;
    for(DWORD i=0;i<count && r.ok;++i) {
        Path name=r.name();
        r.take(NULL,68);
        DWORD flags=r.word32();
        Path texture=r.name();
        r.take(NULL,7);
        if(flags&0x2000) { r.name(); r.word32(); }
        if(!r.ok) break;
        Material& m=materials[name];
        m.texture=diffusePath(data,texture,path,bsr);
        m.cutout=(flags&0x201)==0x201 || (flags&0x20000000)!=0;
    }
}
struct Vertex {
    D3DXVECTOR3 point;
    DWORD tint;
    float u,v;
};
struct Mesh {
    Material mat;
    std::vector<Vertex> verts;
    std::vector<WORD> indices;
};
typedef std::vector<Mesh> Model;
inline bool readMesh(const MapPack& data,const Path& path,const Materials& mats,Mesh& mesh) {
    Bytes bytes;
    if(!data.read(path,bytes)) return false;
    Reader r(bytes);
    if(!r.magic("JMXVBMS") || !r.seek(12)) return false;
    DWORD vpos=r.word32(); r.word32();
    DWORD faces=r.word32();
    if(!r.seek(64)) return false;
    DWORD flags=r.word32(); r.word32(); r.name();
    Path mat=r.name();
    Materials::const_iterator found=mats.find(mat);
    if(found!=mats.end()) mesh.mat=found->second;
    else if(mats.size()==1) mesh.mat=mats.begin()->second;
    if(!vpos || !faces || !r.seek(vpos)) return false;
    DWORD count=r.word32();
    if(!count || count>65535) return false;
    mesh.verts.resize(count);
    for(DWORD i=0;i<count;++i) {
        Vertex& v=mesh.verts[i];
        D3DXVECTOR3 normal;
        if(!r.take(&v.point,12) || !r.take(&normal,12) || !r.take(&v.u,8) ||
           !r.take(NULL,12+((flags&0x400)?8:0)+((flags&0x800)?36:0))) return false;
        if(!_finite(v.point.x) || !_finite(v.point.y) || !_finite(v.point.z) ||
           !_finite(v.u) || !_finite(v.v) || !_finite(normal.y)) return false;
        int lum=limit(int(206+normal.y*47),100,255);
        v.tint=D3DCOLOR_XRGB(lum,lum,lum);
    }
    if(!r.seek(faces)) return false;
    DWORD n=r.word32();
    if(!n || n>150000) return false;
    mesh.indices.resize(n*3);
    if(!r.take(&mesh.indices[0],n*6)) return false;
    for(size_t k=0;k<mesh.indices.size();++k) if(mesh.indices[k]>=count) return false;
    return true;
}
inline bool readModel(const MapPack& data,const Path& bsr,Model& model) {
    Bytes bytes;
    if(!data.read(bsr,bytes)) return false;
    Reader r(bytes);
    if(!r.magic("JMXVRES") || !r.seek(12)) return false;
    DWORD bmt=r.word32(),bms=r.word32();
    if(!r.seek(44)) return false;
    DWORD flags=r.word32();
    Materials mats;
    if(bmt && r.seek(bmt)) {
        DWORD n=r.word32();
        if(n>512) return false;
        for(DWORD i=0;i<n && r.ok;++i) { r.word32(); readBmt(data,r.name(),bsr,mats); }
    }
    if(!bms || !r.seek(bms)) return false;
    DWORD count=r.word32();
    if(count>1024) return false;
    for(DWORD j=0;j<count && r.ok;++j) {
        Path name=r.name();
        if(flags&1) r.word32();
        model.push_back(Mesh());
        if(!readMesh(data,name,mats,model.back())) model.pop_back();
    }
    return !model.empty();
}

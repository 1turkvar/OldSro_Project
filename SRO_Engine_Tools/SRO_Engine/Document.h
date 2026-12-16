#pragma once
#include "Normals.h"
#include "Assets.h"
#include <deque>

inline Text objectFile(const Text& terrain) { return terrain.substr(0,terrain.size()-1)+L"o2"; }
inline bool readObjects(const MapPack& pack,int id,const Text& file,bool reset,Bytes& objects) {
    if(!pack.read(objectPath(id),objects)) return !pack.contains(objectPath(id));
    if(!reset && GetFileAttributesW(file.c_str())!=INVALID_FILE_ATTRIBUTES) {
        File f(file);
        if(!f.read(0,&objects[0],objects.size(),true)) return false;
    }
    Instances items;
    if(!placements(objects,id,items)) {
        if(!reset && GetFileAttributesW(file.c_str())!=INVALID_FILE_ATTRIBUTES) return false;
        objects.clear();
    }
    return true;
}

// Stage and verify the object file before replacing either output.
inline bool savePair(const Text& mapPath,const Terrain& terrain,const Bytes& bytes) {
    if(bytes.empty()) return saveTerrain(mapPath,terrain);
    Text file=objectFile(mapPath),tmp=file+L".tmp."+number(GetCurrentProcessId()),bak=file+L".bak";
    bool existed=GetFileAttributesW(file.c_str())!=INVALID_FILE_ATTRIBUTES;
    Bytes check(bytes.size());
    bool ok=false;
    {
        File out(tmp,true);
        if(!out.ok()) return false;
        ok=out.write(&bytes[0],bytes.size());
    }
    {
        File probe(tmp);
        ok=ok && probe.read(0,&check[0],check.size(),true) && bytes==check;
    }
    if(!ok || (existed && !CopyFileW(file.c_str(),bak.c_str(),FALSE)) ||
       !MoveFileExW(tmp.c_str(),file.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)) {
        DeleteFileW(tmp.c_str()); return false;
    }
    if(saveTerrain(mapPath,terrain)) return true;
    if(existed) CopyFileW(bak.c_str(),file.c_str(),FALSE);
    else DeleteFileW(file.c_str());
    return false;
}

struct Snapshot {
    Terrain data;
    Bytes objects;
    bool same(const Snapshot& other) const {
        return objects==other.objects && !memcmp(&data,&other.data,sizeof(data));
    }
};
class Document : public Snapshot {
    Snapshot saved,before;
    std::deque<Snapshot> past,future;
    void compare() { dirty=!same(saved); }
public:
    int id;
    bool dirty,editing;
    float target;
    Text path;
    Document():id(-1),dirty(false),editing(false),target(0) { ZeroMemory(&data,sizeof(data)); }
    void replace(int region,const Terrain& value,const Text& file,const Bytes& bytes=Bytes()) {
        data=value; objects=bytes; saved=*this;
        path=file; id=region;
        past.clear(); future.clear();
        dirty=editing=false;
    }
    void begin(int x,int z) {
        before=*this; editing=true; target=data.height(x,z);
    }
    void finish(bool recalculate=true) {
        if(!editing) return;
        editing=false;
        if(!same(before)) {
            if(recalculate) updateNormals(data,before.data);
            if(past.size()>=64) past.pop_front();
            past.push_back(before); future.clear(); compare();
        }
    }
    bool canUndo() const { return !past.empty(); }
    bool canRedo() const { return !future.empty(); }
    void history(bool redo) {
        std::deque<Snapshot>& src=redo?future:past;
        std::deque<Snapshot>& dst=redo?past:future;
        if(src.empty() || editing) return;
        dst.push_back(*this); static_cast<Snapshot&>(*this)=src.back(); src.pop_back(); compare();
    }
    bool transform(const Placement& item,float dx,float dy,float dz,float angle) {
        const SMapObjectRecord& original=item.record;
        if(original.wRegionId!=id || item.offsets.empty() || editing) return false;
        D3DXVECTOR3 v=original.vPosition+D3DXVECTOR3(dx,dy,dz);
        if(v.x<0 || v.z<0 || v.x>=1920 || v.z>=1920 ||
           int(v.x/320)!=int(original.vPosition.x/320) || int(v.z/320)!=int(original.vPosition.z/320)) return false;
        for(size_t j=0;j<item.offsets.size();++j) {
            size_t offset=item.offsets[j];
            if(offset>objects.size() || sizeof(original)>objects.size()-offset) return false;
            SMapObjectRecord o;
            memcpy(&o,&objects[offset],sizeof(o));
            if(o.GetCacheKey()!=original.GetCacheKey() || o.dwNameIndex!=original.dwNameIndex) return false;
        }
        begin(0,0);
        float yaw=original.fYaw+angle;
        for(size_t i=0;i<item.offsets.size();++i) {
            BYTE* p=&objects[item.offsets[i]];
            memcpy(p+offsetof(SMapObjectRecord,vPosition),&v,sizeof(v));
            memcpy(p+offsetof(SMapObjectRecord,fYaw),&yaw,sizeof(yaw));
        }
        finish(false); return true;
    }
    bool save() {
        finish();
        if(id<0) return false;
        if(objects!=saved.objects) {
            Instances test;
            if(!placements(objects,id,test) || !savePair(path,data,objects)) return false;
        } else if(!saveTerrain(path,data)) return false;
        saved=*this; dirty=false;
        return true;
    }
};

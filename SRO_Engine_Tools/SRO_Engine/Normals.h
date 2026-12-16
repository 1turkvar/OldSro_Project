#pragma once
#include "Terrain.h"

// Direction order from SWorld.cpp::BuildGeodesicDirectionTable.
// For an edited height field, estimate the slope using central differences.
class NormalTable {
    struct Direction { float x,y,z; };
    struct Face {
        int a,b,c;
        Face(int i,int j,int k):a(i),b(j),c(k) {}
    };
    Direction dirs[256];
    int used;
    int midpoint(int a,int b) {
        const Direction &p=dirs[a],&q=dirs[b];
        Direction d={(p.x+q.x)*.5f,(p.y+q.y)*.5f,(p.z+q.z)*.5f};
        float scale=1.f/sqrtf(d.x*d.x+d.y*d.y+d.z*d.z);
        d.x*=scale; d.y*=scale; d.z*=scale;
        for(int i=0;i<used;++i) {
            const Direction& n=dirs[i];
            if(n.y*d.y+n.x*d.x+n.z*d.z>=.999f) return i;
        }
        if(used==256) return 0;
        dirs[used]=d;
        return used++;
    }
public:
    NormalTable():used(5) {
        const Direction initial[]={{0,1,0},{0,0,1},{1,0,0},{0,0,-1},{-1,0,0}};
        memcpy(dirs,initial,sizeof(initial));
        std::vector<Face> faces;
        for(int i=1;i<=4;++i) faces.push_back(Face(0,i,i%4+1));
        for(size_t k=0;k<faces.size() && used<256 && k<4096;++k) {
            Face t=faces[k];
            int ab=midpoint(t.a,t.b);
            int bc=midpoint(t.b,t.c);
            int ca=midpoint(t.a,t.c);
            faces.push_back(Face(t.a,ab,ca)); faces.push_back(Face(t.b,ab,bc));
            faces.push_back(Face(ab,bc,ca)); faces.push_back(Face(bc,ca,t.c));
        }
    }
    BYTE closest(double dx,double dz) const {
        int best=0;
        double score=40.;
        for(int i=1;i<used;++i) {
            const Direction& n=dirs[i];
            double dot=40.*n.y-dx*n.x-dz*n.z;
            if(dot>score) { score=dot; best=i; }
        }
        return BYTE(best);
    }
};
inline void updateNormals(Terrain& t,const Terrain& old) {
    static const NormalTable normals;
    for(int b=0;b<36;++b) for(int v=0;v<289;++v) {
        int x=b%6*16+v%17,z=b/6*16+v/17;
        if(x==0 || z==0 || x==96 || z==96) continue;
        double dx=double(t.height(x+1,z))-t.height(x-1,z);
        double dz=double(t.height(x,z+1))-t.height(x,z-1);
        if(dx!=double(old.height(x+1,z))-old.height(x-1,z) ||
           dz!=double(old.height(x,z+1))-old.height(x,z-1))
            t.blocks[b].aVertex[v].byNormal=normals.closest(dx,dz);
    }
}

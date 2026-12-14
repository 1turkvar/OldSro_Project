#pragma once
#include <math.h>

namespace Consignment {
enum { PackCount=5, MemberCount=7 };

// Two files behind the lead pack animal, with guards on opposite flanks.
// Coordinates are local to each checkpoint. The last leg ends outside the town.
inline bool Position(float x,float z,float dx,float dz,int index,float& outX,float& outZ)
{
    static const int across[MemberCount]={0,-12,12,-12,12,-19,19};
    static const int back[MemberCount]={0,42,65,106,129,12,164};
    if (index<0 || index>=MemberCount) return false;
    float len=(float)sqrt(dx*dx+dz*dz);
    if (len<1.0f) return false;
    outX=x+(across[index]*dz-back[index]*dx)/len;
    outZ=z-(across[index]*dx+back[index]*dz)/len;
    return outX>=0 && outX<1920 && outZ>=0 && outZ<1920;
}
inline bool Gate(int region,int next,float x,float z,float nextX,float nextZ)
{
    // Jangan south. 24744 is a battlefield, 25000 is a town.
    return region==24744 && next==25000 && x>=930 && x<=1037 && z>=1880 && z<1920 &&
           nextX>=930 && nextX<=1037 && nextZ>=0 && nextZ<=80;
}
inline bool Near(int region,float x,float z,int goal,float gx,float gz)
{
    return region==goal && (x-gx)*(x-gx)+(z-gz)*(z-gz)<=225.0f;
}
}

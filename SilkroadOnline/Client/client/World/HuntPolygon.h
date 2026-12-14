#pragma once

#include <math.h>

// Region-local X/Z coordinates, in world units. Only validated polygons enter the hunt loop.
struct HuntPolygon
{
    enum { MAX_CORNERS=32 };
    struct Point { int x,z; };
    unsigned region,count;
    Point points[MAX_CORNERS];

    void Clear() { count=region=0; }

    bool Add(unsigned tile,float x,float z)
    {
        if (count>=MAX_CORNERS || !tile || tile>=0x8000 || (count && tile!=region) ||
            !(x>=0 && x<1920 && z>=0 && z<1920)) return false;
        const Point p={int(x),int(z)};
        for (unsigned i=0;i<count;++i)
            if (p.x==points[i].x && p.z==points[i].z) return false;
        region=tile;
        points[count++]=p;
        return true;
    }

    static double Cross(Point a,Point b,double x,double z)
    {
        return (b.x-a.x)*(z-a.z)-(b.z-a.z)*(x-a.x);
    }

    static bool OnEdge(Point a,Point b,double x,double z)
    {
        return fabs(Cross(a,b,x,z))<1e-7 && (x-a.x)*(x-b.x)<=0 && (z-a.z)*(z-b.z)<=0;
    }

    static bool Intersect(Point a,Point b,Point c,Point d)
    {
        if (OnEdge(a,b,c.x,c.z) || OnEdge(a,b,d.x,d.z) ||
            OnEdge(c,d,a.x,a.z) || OnEdge(c,d,b.x,b.z)) return true;
        return Cross(a,b,c.x,c.z)*Cross(a,b,d.x,d.z)<0 &&
               Cross(c,d,a.x,a.z)*Cross(c,d,b.x,b.z)<0;
    }

    bool Valid() const
    {
        if (!region || region>=0x8000 || count<3 || count>MAX_CORNERS) return false;
        for (unsigned i=0;i<count;++i)
        {
            const Point p=points[i];
            if (p.x<0 || p.x>=1920 || p.z<0 || p.z>=1920) return false;
        }
        for (unsigned i=0;i<count;++i)
        {
            const Point a=points[i], b=points[(i+1)%count], c=points[(i+2)%count];
            if ((a.x==b.x && a.z==b.z) || OnEdge(a,b,c.x,c.z) || OnEdge(b,c,a.x,a.z))
                return false;
            for (unsigned j=i+2;j<count;++j)
                if ((j+1)%count!=i && Intersect(a,b,points[j],points[(j+1)%count]))
                    return false;
        }
        return true;
    }

    bool Contains(double x,double z) const
    {
        bool inside=false;
        for (unsigned i=0;i<count;++i)
        {
            const Point a=points[i], b=points[(i+1)%count];
            if (OnEdge(a,b,x,z)) return true;
            if ((a.z>z)!=(b.z>z) && x<a.x+(z-a.z)*(b.x-a.x)/(b.z-a.z))
                inside=!inside;
        }
        return inside;
    }

    // For concave areas, endpoints alone miss paths that cross an indentation.
    // A proper crossing leaves the polygon. Split vertex touches and test each interval.
    bool Allows(double x,double z,double u,double v) const
    {
        if (!count) return true;
        if (!Contains(x,z) || !Contains(u,v)) return false;
        const double dx=u-x,dz=v-z,len=dx*dx+dz*dz;
        if (!len) return true;
        double cuts[MAX_CORNERS+2]={0};
        unsigned n=1;
        for (unsigned i=0;i<count;++i)
        {
            const Point a=points[i],b=points[(i+1)%count];
            const double ca=dx*(a.z-z)-dz*(a.x-x),cb=dx*(b.z-z)-dz*(b.x-x);
            if (ca*cb<0 && Cross(a,b,x,z)*Cross(a,b,u,v)<0) return false;
            if (fabs(ca)>1e-7) continue;
            const double t=((a.x-x)*dx+(a.z-z)*dz)/len;
            if (t<=0 || t>=1) continue;
            unsigned j=n++;
            while (j && cuts[j-1]>t) { cuts[j]=cuts[j-1]; --j; }
            cuts[j]=t;
        }
        cuts[n]=1;
        for (unsigned i=1;i<=n;++i)
        {
            const double t=(cuts[i-1]+cuts[i])*0.5;
            if (!Contains(x+dx*t,z+dz*t)) return false;
        }
        return true;
    }
};

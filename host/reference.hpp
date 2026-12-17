#pragma once
#include "probe.hpp"
#include <limits>
namespace ae::reference {
constexpr int W=400,H=240;
struct Pixel { uint8_t r,g,b; };
static_assert(sizeof(Pixel)==3);
struct Frame { std::array<Pixel,W*H> pixels; std::array<float,W*H> depth; };
struct Point {float x,y,invz;};
inline float edge(Point a,Point b,float x,float y){return (b.x-a.x)*(y-a.y)-(b.y-a.y)*(x-a.x);}
inline Point project(probe::Vec p){const float focal=(H*.5f)/std::tan(probe::fov*3.14159265359f/360.f);return {W*.5f+p.x*focal/-p.z,H*.5f-p.y*focal/-p.z,1/-p.z};}
inline void draw(Frame& f,Point a,Point b,Point c,Pixel color){
    const float area=edge(a,b,c.x,c.y);if(std::abs(area)<1e-6f)return;
    const int x0=std::max(0,int(std::floor(std::min({a.x,b.x,c.x}))));
    const int x1=std::min(W-1,int(std::ceil(std::max({a.x,b.x,c.x}))));
    const int y0=std::max(0,int(std::floor(std::min({a.y,b.y,c.y}))));
    const int y1=std::min(H-1,int(std::ceil(std::max({a.y,b.y,c.y}))));
    for(int y=y0;y<=y1;++y)for(int x=x0;x<=x1;++x){
        const float u=edge(b,c,x+.5f,y+.5f)/area,v=edge(c,a,x+.5f,y+.5f)/area,w=1-u-v;
        if(u<0||v<0||w<0)continue;
        const float z=u*a.invz+v*b.invz+w*c.invz;const auto i=y*W+x;
        if(z>f.depth[i]){f.depth[i]=z;f.pixels[i]=color;}
    }
}
// Clip a triangle to the near plane before projection. Fixture geometry lies inside far plane.
inline void triangle(Frame& f,const probe::Vertex* v){
    probe::Vec polygon[4];int n=0;
    for(int i=0;i<3;++i){auto a=v[i].p,b=v[(i+1)%3].p;const bool ai=a.z<=-probe::near_plane,bi=b.z<=-probe::near_plane;
        if(ai)polygon[n++]=a;
        if(ai!=bi){const float t=(-probe::near_plane-a.z)/(b.z-a.z);polygon[n++]={a.x+t*(b.x-a.x),a.y+t*(b.y-a.y),-probe::near_plane};}
    }
    const auto c=v[0].c;const Pixel p{uint8_t(c.r*255),uint8_t(c.g*255),uint8_t(c.b*255)};
    for(int i=1;i+1<n;++i)draw(f,project(polygon[0]),project(polygon[i]),project(polygon[i+1]),p);
}
inline void render(Frame& frame,const probe::Mesh& mesh){
    frame.pixels.fill({16,24,31});frame.depth.fill(0);
    for(std::size_t i=0;i+2<mesh.count;i+=3)triangle(frame,&mesh.vertices[i]);
}
}

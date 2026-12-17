#pragma once
#include <array>
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>

// Synthetic hardware fixture: not game data, rules or a reconstruction of its room.
namespace ae::probe {
struct Vec { float x,y,z; };
struct Color { float r,g,b,a; };
struct Vertex { Vec p; Color c; };
static_assert(sizeof(Vertex)==7*sizeof(float));
struct Box { Vec center,half; Color color; };
constexpr Color rgb(float r,float g,float b) { return {r,g,b,1}; }
constexpr Box room[] = {
    {{0,-1.7f,-5},{3.5f,.12f,3.8f},rgb(.26f,.31f,.34f)},
    {{0,1.3f,-8.7f},{3.5f,3,.12f},rgb(.36f,.42f,.44f)},
    {{-3.5f,1.3f,-5},{.12f,3,3.8f},rgb(.28f,.33f,.38f)},
    {{3.5f,1.3f,-5},{.12f,3,3.8f},rgb(.28f,.33f,.38f)},
    {{0,-.8f,-5.1f},{1.35f,.2f,.85f},rgb(.48f,.57f,.59f)},
    {{0,-1.3f,-5.1f},{.4f,.42f,.5f},rgb(.22f,.30f,.32f)},
    {{-2.1f,-.5f,-6.8f},{.6f,1,.45f},rgb(.25f,.37f,.35f)},
    {{-2.1f,.3f,-6.32f},{.45f,.35f,.04f},rgb(.18f,.85f,.55f)},
    {{2.1f,-.8f,-6.6f},{.6f,.7f,.5f},rgb(.40f,.38f,.30f)},
    {{2.1f,-.25f,-6.07f},{.34f,.13f,.04f},rgb(.9f,.42f,.15f)},
    {{0,.55f,-7.95f},{1.15f,.7f,.08f},rgb(.12f,.18f,.2f)},
    {{0,.55f,-7.85f},{.95f,.48f,.03f},rgb(.25f,.55f,.52f)}
};
constexpr std::size_t boxes=std::size(room)+3, capacity=6912;
constexpr float fov=65.f, near_plane=.1f, far_plane=30.f;
struct Pose { float yaw=0, arm_x=0, arm_y=0; };
struct Input { int look=0, horizontal=0, vertical=0; bool reset=false; };
inline void update(Pose& p,Input i,float dt) {
    if(i.reset) {p={};return;}
    dt=std::clamp(dt,0.f,.1f);
    p.yaw=std::clamp(p.yaw+std::clamp(i.look,-1,1)*.8f*dt,-.4f,.4f);
    p.arm_x=std::clamp(p.arm_x+std::clamp(i.horizontal,-1,1)*dt,-.85f,.85f);
    p.arm_y=std::clamp(p.arm_y+std::clamp(i.vertical,-1,1)*dt,-.4f,.7f);
}
struct Mesh {
    std::array<Vertex,capacity> vertices{};
    std::size_t count=0;
    bool overflow=false;

    void clear() { count=0; overflow=false; }
    // Keep a prefix of whole primitives. A failed append invalidates this build.
    bool can_append(std::size_t n) {
        if(count>vertices.size() || n>vertices.size()-count) overflow=true;
        return !overflow;
    }
};
inline void append(Mesh& m,const Box& b) {
    if(!m.can_append(36))return;
    Vec p[8];
    for(int i=0;i<8;++i) p[i]={b.center.x+((i&1)?b.half.x:-b.half.x),
        b.center.y+((i&2)?b.half.y:-b.half.y),b.center.z+((i&4)?b.half.z:-b.half.z)};
    constexpr int faces[6][6]={{0,2,3,0,3,1},{4,5,7,4,7,6},{0,4,6,0,6,2},
        {1,3,7,1,7,5},{0,1,5,0,5,4},{2,6,7,2,7,3}};
    constexpr float light[]={.65f,.92f,.72f,.80f,.58f,1.f};
    for(int f=0;f<6;++f) for(int j:faces[f]) {
        const auto c=b.color; m.vertices[m.count++]={p[j],{c.r*light[f],c.g*light[f],c.b*light[f],1}};
    }
}
inline void build(Mesh& m,const Pose& p) {
    m.clear(); for(auto& b:room) append(m,b);
    const auto metal=rgb(.65f,.70f,.73f);
    append(m,{{p.arm_x,1.55f,-4.8f},{.13f,.8f,.14f},metal});
    append(m,{{p.arm_x,.65f+p.arm_y*.5f,-4.8f},{.10f,.5f-p.arm_y*.5f,.12f},metal});
    append(m,{{p.arm_x,.1f+p.arm_y,-4.8f},{.23f,.13f,.17f},rgb(.95f,.67f,.22f)});
    // Rotate into camera space, shared by GPU and reference desktop rasterizer.
    const auto c=std::cos(p.yaw),s=std::sin(p.yaw);
    for(std::size_t i=0;i<m.count;++i){auto& v=m.vertices[i].p;
        const float x=v.x,z=v.z; v.x=c*x+s*z; v.z=-s*x+c*z;
    }
}
}

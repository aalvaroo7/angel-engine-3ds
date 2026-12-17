#include "reference.hpp"
#include <cassert>
#include <cstdio>
#include <cstring>
namespace p=ae::probe;namespace r=ae::reference;
int main(){
    p::Pose pose; p::Mesh mesh; static r::Frame first,second;
    // Exactly one box fits. A subsequent box must not overwrite the buffer.
    mesh.count=p::capacity-36;
    p::append(mesh,p::room[0]);
    assert(!mesh.overflow&&mesh.count==p::capacity);
    p::append(mesh,p::room[1]);
    assert(mesh.overflow&&mesh.count==p::capacity);
    mesh.clear();
    mesh.count=p::capacity-33;
    p::append(mesh,p::room[0]);
    assert(mesh.overflow&&mesh.count==p::capacity-33);
    assert(!mesh.can_append(3));
    p::build(mesh,pose);assert(!mesh.overflow&&mesh.count==p::boxes*36);
    r::render(first,mesh);unsigned filled=0;for(auto d:first.depth){assert(std::isfinite(d));filled+=d>0;}assert(filled>50000);
    p::update(pose,{1,1,1,false},.1f);p::build(mesh,pose);r::render(second,mesh);
    assert(std::memcmp(first.pixels.data(),second.pixels.data(),sizeof(first.pixels))!=0);
    for(int i=0;i<200;++i)p::update(pose,{1,1,1,false},.1f);
    assert(pose.yaw==.4f&&pose.arm_x==.85f&&pose.arm_y==.7f);
    p::update(pose,{0,0,0,true},.1f);p::build(mesh,pose);r::render(second,mesh);
    assert(!std::memcmp(first.pixels.data(),second.pixels.data(),sizeof(first.pixels)));
    // Near and far overlapping triangles: independent of draw order.
    first.depth.fill(0);second.depth.fill(0);first.pixels.fill({});second.pixels.fill({});
    const r::Point a{100,100,.5f},b{200,100,.5f},c{150,200,.5f};
    const r::Point d{100,100,.2f},e{200,100,.2f},g{150,200,.2f};
    r::draw(first,a,b,c,{255,0,0});r::draw(first,d,e,g,{0,255,0});
    r::draw(second,d,e,g,{0,255,0});r::draw(second,a,b,c,{255,0,0});
    assert(first.pixels[130*r::W+150].r==255);
    assert(!std::memcmp(first.pixels.data(),second.pixels.data(),sizeof(first.pixels)));
    // Near clipping: one vertex outside, two inside.
    const p::Vertex clip[]={{ {0,.1f,-.05f},p::rgb(1,1,1)},{{-.5f,-.2f,-1},p::rgb(1,1,1)},{{.5f,-.2f,-1},p::rgb(1,1,1)}};
    first.depth.fill(0);r::triangle(first,clip);bool hit=false;for(auto z:first.depth)hit|=z>0;assert(hit);
    std::printf("PASS: %zu triangles, %u covered pixels, pose bounds/reset, depth order, near clipping\n",mesh.count/3,filled);
}

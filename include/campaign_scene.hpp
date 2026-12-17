#pragma once
#include "campaign.hpp"
#include "probe.hpp"
namespace ae::campaign {
// Original synthetic 3D diagnostic mesh; no extracted or copied artwork.
inline void build_scene(probe::Mesh& m,const Game& g){
    namespace p=probe;
    m.count=0;
    for(auto b:p::room){if(g.blackout){b.color.r*=.18f;b.color.g*=.18f;b.color.b*=.18f;}p::append(m,b);}
    if(!g.operating()&&g.phase!=Phase::Dead)return;
    const auto body=p::rgb(.47f,.49f,.50f), metal=p::rgb(.58f,.64f,.66f);
    p::append(m,{{0,.05f,-5.7f},{.93f,1.35f,.12f},metal});
    p::append(m,{{0,.12f,-5.48f},{.68f,.89f,.13f},body});
    p::append(m,{{0,1.18f,-5.48f},{.24f,.24f,.14f},body});
    p::append(m,{{-.3f,-1.05f,-5.48f},{.22f,.33f,.13f},body});
    p::append(m,{{.3f,-1.05f,-5.48f},{.22f,.33f,.13f},body});
    for(int y=0;y<3;++y)for(int x=0;x<3;++x)if(g.wounds[y*3+x]){
        const auto color=p::rgb(.85f,.28f,.22f);
        p::append(m,{{(x-1)*.43f,.15f+(1-y)*.57f,-5.32f},{.085f,.085f,.035f},color});
    }
    const float x=(g.x-1)*.43f,y=.15f+(1-g.y)*.57f;
    p::append(m,{{x,1.72f,-5.0f},{.09f,.47f,.09f},metal});
    p::append(m,{{x,(1.25f+y)*.5f,-5.0f},{.055f,(1.25f-y)*.5f,.07f},metal});
    p::append(m,{{x,y,-5.0f},{.115f,.07f,.08f},p::rgb(.95f,.72f,.24f)});
}
}

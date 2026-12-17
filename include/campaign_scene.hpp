#pragma once
#include "campaign.hpp"
#include "probe.hpp"

namespace ae::campaign {
// Procedural visual fixture: all geometry and colors are independently created.
// This is not a reconstruction of the original game's room or character assets.
namespace art {
namespace p=probe;
inline void box(p::Mesh& m,float x,float y,float z,float a,float b,float c,p::Color color){
    p::append(m,{{x,y,z},{a,b,c},color});
}
inline void triangle(p::Mesh& m,p::Vec a,p::Vec b,p::Vec c,p::Color color){
    const auto first=m.count;
    if(m.overflow||first>m.vertices.size()-3){
        m.overflow=true;
        return;
    }
    m.vertices[first]={a,color};
    m.vertices[first+1]={b,color};
    m.vertices[first+2]={c,color};
    m.count=first+3;
}
// The six ellipsoids share angular samples and flat face lighting. Store sine
// and cosine separately to preserve the original order of float multiplications.
struct OvalTable {
    static constexpr int slices=12, rings=6;
    static constexpr std::size_t vertex_count=6*slices*(rings-1);
    struct Angle { float cos,sin; };
    Angle latitude[rings+1], longitude[slices];
    float light[rings][slices];

    OvalTable(){
        constexpr float pi=3.14159265358979323846f;
        for(int j=0;j<=rings;++j){
            const float lat=-pi*.5f+pi*j/rings;
            latitude[j]={std::cos(lat),std::sin(lat)};
        }
        for(int i=0;i<slices;++i){
            const float ang=2*pi*i/slices;
            longitude[i]={std::cos(ang),std::sin(ang)};
        }
        for(int j=0;j<rings;++j)for(int i=0;i<slices;++i){
            const float lat=-pi*.5f+pi*(j+.5f)/rings,ang=2*pi*(i+.5f)/slices;
            const float nx=std::cos(lat)*std::cos(ang),ny=std::sin(lat),nz=std::cos(lat)*std::sin(ang);
            light[j][i]=.48f+.52f*std::max(0.f,-.35f*nx+.62f*ny+.70f*nz);
        }
    }
};
inline const OvalTable oval_table{};

inline void oval(p::Mesh& m,p::Vec center,p::Vec radii,p::Color base){
    if(!m.can_append(OvalTable::vertex_count))return;
    constexpr int slices=OvalTable::slices, rings=OvalTable::rings;
    p::Vec v[rings+1][slices];
    for(int j=0;j<=rings;++j){
        const auto lat=oval_table.latitude[j];
        for(int i=0;i<slices;++i){
            const auto ang=oval_table.longitude[i];
            v[j][i]={center.x+radii.x*lat.cos*ang.cos,center.y+radii.y*lat.sin,center.z+radii.z*lat.cos*ang.sin};
        }
    }
    for(int j=0;j<rings;++j)for(int i=0;i<slices;++i){
        const int n=(i+1)%slices;
        const float light=oval_table.light[j][i];
        const auto color=p::rgb(base.r*light,base.g*light,base.b*light);
        if(j>0)triangle(m,v[j][i],v[j][n],v[j+1][i],color);
        if(j<rings-1)triangle(m,v[j][n],v[j+1][n],v[j+1][i],color);
    }
}
inline constexpr auto metal=p::rgb(.37f,.28f,.18f), dark=p::rgb(.055f,.041f,.035f),
    teal=p::rgb(.075f,.13f,.14f), panel=p::rgb(.16f,.105f,.068f), ivory=p::rgb(.98f,.85f,.60f),
    glow=p::rgb(.24f,.94f,1.f), amber=p::rgb(.96f,.63f,.22f), red=p::rgb(.94f,.19f,.16f);

// Provisional sculpt based on the hooded silhouette at 00:25. The wings
// and nimbus are interpretive, not evidence of an encounter in the recording.
inline void angel(p::Mesh& m,bool portrait){
    const float x=portrait?0.f:-2.04f, s=portrait?1.f:.55f;
    auto v=[=](float u,float y,float z){return p::Vec{x+s*u,s*y+.18f,-4.32f+s*z};};
    const auto gold=p::rgb(.91f,.69f,.32f), bone=p::rgb(.66f,.55f,.34f);
    for(float a:{-1.f,1.f}){
        for(int i=0;i<6;++i){
            const auto root=v(a*.27f,.64f-i*.11f,.02f*i);
            const auto ridge=v(a*(1.15f-.09f*i),1.12f-.19f*i,.03f*i);
            const auto tip=v(a*(2.03f-.18f*i),1.32f-.42f*i,-.24f);
            triangle(m,root,ridge,tip,i%2?bone:ivory);
            triangle(m,root,tip,v(a*(1.09f-.09f*i),.76f-.19f*i,.04f*i),metal);
        }
        const auto neck=v(0,.66f,.29f), hem=v(a*.69f,-1.56f,.2f);
        const auto shoulder=v(a*.49f,.47f,.14f);
        triangle(m,neck,shoulder,hem,bone);
        triangle(m,neck,hem,v(a*.26f,-1.43f,.39f),metal);
        triangle(m,neck,v(a*.26f,-1.43f,.39f),v(0,-1.54f,.45f),panel);
        const auto crown=v(0,1.34f,.23f), brow=v(a*.31f,.97f,.38f);
        triangle(m,crown,brow,shoulder,gold);
        triangle(m,brow,shoulder,neck,bone);
        triangle(m,crown,brow,neck,dark);
    }
    for(int i=0;i<16;++i){
        auto ring=[&](int k,float r){float t=k*.392699082f;return v(r*std::cos(t),.97f+r*std::sin(t),-.04f);};
        triangle(m,ring(i,.48f),ring(i,.53f),ring(i+1,.53f),gold);
        triangle(m,ring(i,.48f),ring(i+1,.53f),ring(i+1,.48f),gold);
    }
}
inline void room(p::Mesh& m,const Game& g){
    // Architectural shells, floor seams, structural ribs and practical lights.
    box(m,0,-1.72f,-5.7f,3.8f,.12f,4.0f,p::rgb(.24f,.31f,.32f));
    box(m,0,1.15f,-8.6f,3.8f,2.9f,.11f,panel);
    box(m,-3.65f,1.1f,-5.8f,.12f,2.8f,2.8f,teal);
    box(m,3.65f,1.1f,-5.8f,.12f,2.8f,2.8f,teal);
    box(m,0,3.55f,-6.2f,3.7f,.15f,2.3f,dark);
    for(int i=-2;i<=2;++i){
        box(m,i*1.38f,-1.592f,-5.5f,.014f,.009f,3.0f,dark);
        box(m,i*1.5f,.85f,-8.45f,.037f,2.4f,.035f,dark);
    }
    for(int i=0;i<4;++i)box(m,0,-1.59f,-3.0f-i*1.35f,3.6f,.009f,.014f,dark);
    box(m,0,-.8f,-8.42f,3.6f,.035f,.055f,metal);
    box(m,0,2.0f,-8.42f,3.6f,.07f,.065f,dark);
    for(float side:{-1.f,1.f}){
        box(m,side*2.9f,.8f,-8.24f,.14f,2.25f,.19f,metal);
        box(m,side*2.6f,2.25f,-8.27f,.58f,.10f,.10f,ivory);
        box(m,side*2.5f,-.87f,-6.7f,.59f,.69f,.54f,dark);
        box(m,side*2.5f,-.17f,-6.7f,.63f,.065f,.57f,metal);
        for(int i=0;i<3;++i)box(m,side*2.5f,-.5f-i*.28f,-6.13f,.44f,.025f,.025f,metal);
        // Monitor with inset screen, trace and status LEDs.
        box(m,side*2.45f,.67f,-7.3f,.77f,.56f,.22f,dark);
        box(m,side*2.45f,.71f,-7.06f,.64f,.43f,.035f,metal);
        box(m,side*2.45f,.71f,-7.015f,.58f,.38f,.014f,side<0?p::rgb(.01f,.25f,.31f):p::rgb(.34f,.065f,.012f));
        for(int i=0;i<4;++i)box(m,side*2.45f,.45f+i*.17f,-6.991f,.54f,.007f,.007f,teal);
        for(int i=0;i<5;++i){const float h=(i==2?.20f:i==3?.12f:.027f);
            box(m,side*2.45f-.42f+i*.21f,.68f,-6.975f,.032f,h,.006f,g.fuse?amber:side<0?glow:red);}
        box(m,side*2.45f+.5f,.18f,-6.99f,.035f,.025f,.012f,g.blackout?red:glow);
    }
    // Gantry and adjustable patient station, layered panels rather than a single cube.
    box(m,0,2.85f,-5.0f,1.76f,.15f,.34f,metal);
    box(m,0,2.59f,-5.0f,1.55f,.08f,.23f,dark);
    box(m,0,2.48f,-5.0f,1.38f,.035f,.19f,ivory);
    box(m,0,-1.42f,-5.8f,1.35f,.2f,.67f,dark);
    box(m,0,-1.19f,-5.8f,1.48f,.065f,.74f,metal);
    box(m,0,.26f,-5.82f,1.08f,1.49f,.13f,dark);
    box(m,0,.26f,-5.65f,.91f,1.37f,.09f,p::rgb(.64f,.60f,.48f));
    for(float side:{-1.f,1.f}){
        box(m,side*1.15f,.26f,-5.7f,.065f,1.50f,.19f,metal);
        box(m,side*1.15f,-.5f,-5.49f,.033f,.41f,.02f,amber);
    }
}
inline void patient(p::Mesh& m,const Game& g){
    const auto skin=p::rgb(.67f,.68f,.61f), cloth=p::rgb(.24f,.39f,.39f);
    oval(m,{0,.17f,-5.38f},{.70f,.89f,.25f},cloth);
    oval(m,{0,1.20f,-5.38f},{.29f,.36f,.25f},skin);
    // Eye sockets, mask and collar: low-poly, restrained diagnostic patient.
    for(float side:{-1.f,1.f}){
        box(m,side*.11f,1.24f,-5.155f,.067f,.026f,.035f,dark);
        oval(m,{side*.65f,.08f,-5.4f},{.15f,.62f,.16f},skin);
        oval(m,{side*.29f,-1.01f,-5.4f},{.23f,.32f,.16f},cloth);
    }
    box(m,0,1.09f,-5.13f,.17f,.07f,.028f,teal);
    // Front-facing readable treatment grid. Markers float just above the model.
    for(int y=0;y<3;++y)for(int x=0;x<3;++x)if(g.wounds[y*3+x]){
        const float px=(x-1)*.43f,py=.15f+(1-y)*.57f;
        box(m,px,py,-5.065f,.107f,.095f,.018f,dark);
        box(m,px,py,-5.036f,.077f,.021f,.01f,red);
        box(m,px,py,-5.033f,.021f,.074f,.01f,red);
    }
    const float x=(g.x-1)*.43f,y=.15f+(1-g.y)*.57f;
    // Right-hand carriage. Keep the tool outside the selected wound.
    constexpr float rail=1.42f;
    const float tip=x+.24f;
    box(m,rail,.15f,-4.85f,.055f,.99f,.06f,metal);
    box(m,rail,y,-4.85f,.17f,.16f,.12f,dark);
    box(m,(rail+tip)*.5f,y,-4.85f,(rail-tip)*.5f,.043f,.05f,amber);
    box(m,tip,y,-4.85f,.085f,.10f,.08f,dark);
    for(float side:{-1.f,1.f})box(m,x+.145f,y+side*.07f,-4.80f,.055f,.019f,.04f,amber);
    // Four reticle edges surround the selected slot instead of obscuring it.
    for(float side:{-1.f,1.f}){
        box(m,x+side*.16f,y,-4.96f,.012f,.16f,.012f,glow);
        box(m,x,y+side*.16f,-4.96f,.16f,.012f,.012f,glow);
    }
}
} // namespace art

// Geometry is rebuilt only when this key changes on handheld (not when timers tick).
inline uint32_t scene_key(const Game& g){
    uint32_t mask=0;for(unsigned i=0;i<g.wounds.size();++i)if(g.wounds[i])mask|=1u<<i;
    const bool show=g.operating()||g.phase==Phase::Dead;
    return mask|(uint32_t(g.x)<<9)|(uint32_t(g.y)<<11)|(uint32_t(show)<<13)|
        (uint32_t(g.blackout)<<14)|(uint32_t(g.fuse)<<15)|(uint32_t(g.threat_active)<<16)|
        (uint32_t(g.phase==Phase::Intro)<<17);
}
inline void build_scene(probe::Mesh& m,const Game& g){
    m.clear();art::room(m,g);
    if(g.operating()||g.phase==Phase::Dead)art::patient(m,g);
    if(g.phase==Phase::Intro||g.threat_active)art::angel(m,g.phase==Phase::Intro);
    // Slightly narrower camera for the campaign without changing the probe projection.
    for(std::size_t i=0;i<m.count;++i){auto& v=m.vertices[i];v.p.x*=1.24f;v.p.y*=1.24f;
        if(g.blackout){v.c.r*=.26f;v.c.g*=.26f;v.c.b*=.26f;}
        else if(g.threat_active){v.c.g*=.66f;v.c.b*=.60f;}
    }
}
} // namespace ae::campaign

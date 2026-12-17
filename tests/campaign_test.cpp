#include "campaign_scene.hpp"
#include "reference.hpp"
#include <bit>
#include <bitset>
#include <cassert>
#include <cstdio>
namespace c=ae::campaign;namespace p=ae::probe;namespace r=ae::reference;using C=c::Command;using P=c::Phase;
void wait(c::Game& g,int ms){while(ms>0){int dt=ms>100?100:ms;g.tick(dt);ms-=dt;}}
void login(c::Game& g){assert(g.phase==P::Terminal);g.dispatch(C::Confirm);assert(g.phase==P::Terminal);for(int i=0;i<c::Fixture::code(g.stage);++i)g.dispatch(C::Up);g.dispatch(C::Confirm);assert(g.phase==P::Surgery);}
void solve(c::Game& g){assert(g.phase==P::Puzzle);switch(g.active){
    case c::Tool::Syringe:for(int i=0;i<3;++i)g.dispatch(C::Up);g.dispatch(C::Confirm);break;
    case c::Tool::Laser: for(int i=1;i<4;++i){g.dispatch(C::Right);for(int j=0;j<4-i;++j)g.dispatch(C::Up);}g.dispatch(C::Confirm);break;
    case c::Tool::Maze:for(auto x:{C::Right,C::Right,C::Down,C::Down,C::Left,C::Left,C::Down})g.dispatch(x);break;
    case c::Tool::Sewing:for(int i=0;i<3;++i){wait(g,600);g.dispatch(C::Confirm);}break;
    case c::Tool::Sequence:wait(g,1800);for(auto x:{C::Up,C::Right,C::Down,C::Left})g.dispatch(x);break;
}}
void maintain(c::Game& g){if(g.fuse)g.dispatch(C::FuseRepair);if(g.blackout)g.dispatch(C::Restore);if(g.reversed)g.dispatch(C::Calibrate);if(g.threat_active)g.dispatch(C::HolyWater);if(g.wake<40000)g.dispatch(C::Anesthesia);}

void check_primitives(p::Mesh& m){
    m.count=p::capacity-3;
    c::art::triangle(m,{},{},{},c::art::red);
    assert(!m.overflow&&m.count==p::capacity);
    c::art::triangle(m,{},{},{},c::art::red);
    assert(m.overflow&&m.count==p::capacity);

    // One triangle short of a full oval. No partial rings or later triangles.
    m.clear();
    const auto start=p::capacity-360+3;
    m.count=start;
    c::art::oval(m,{},{1,1,1},c::art::ivory);
    c::art::triangle(m,{},{},{},c::art::red);
    assert(m.overflow&&m.count==start);
    c::build_scene(m,c::Game{});
    assert(!m.overflow&&m.count>0);
    m.clear();
    m.count=p::capacity-360;
    c::art::oval(m,{},{1,1,1},c::art::ivory);
    assert(!m.overflow&&m.count==p::capacity);
}

void check_colors(const p::Mesh& m,const c::Game& g){
    // Check the brightest face of every amber box. Blackout overrides threat.
    auto expected=c::art::amber;
    expected.r*=g.blackout?.26f:1.f;
    expected.g*=g.blackout?.26f:g.threat_active?.66f:1.f;
    expected.b*=g.blackout?.26f:g.threat_active?.60f:1.f;
    unsigned amber_vertices=0;
    for(std::size_t i=0;i<m.count;++i){
        const auto color=m.vertices[i].c;
        assert(color.r>=0&&color.r<=1&&color.g>=0&&color.g<=1&&color.b>=0&&color.b<=1&&color.a==1);
        if(std::abs(color.r-expected.r)<1e-6f&&std::abs(color.g-expected.g)<1e-6f&&
           std::abs(color.b-expected.b)<1e-6f)++amber_vertices;
    }
    // Two station lights, arm shaft and two tips, five traces per monitor on fuse failure.
    const unsigned amber_boxes=2+((g.operating()||g.phase==c::Phase::Dead)?3:0)+(g.fuse?10:0);
    assert(amber_vertices==6*amber_boxes);
}

void check_scenes(p::Mesh& m){
    static_assert(sizeof(m.vertices)<=189*1024);
    c::Game g;
    std::bitset<1u<<17> keys;
    std::size_t max_tri=0;
    for(unsigned flags=0;flags<8;++flags){
        g.blackout=bool(flags&1);g.fuse=bool(flags&2);g.threat_active=bool(flags&4);
        for(unsigned mask=0;mask<512;++mask){
            for(unsigned i=0;i<9;++i)g.wounds[i]=bool(mask&(1u<<i));
            for(int i=0;i<9;++i){
                g.x=i%3;g.y=i/3;
                for(auto phase:{P::Terminal,P::Surgery}){
                    g.phase=phase;
                    const auto key=c::scene_key(g);
                    assert(key<keys.size()&&!keys[key]);
                    keys[key]=true;
                    c::build_scene(m,g);
                    // Room, visible patient with arm, three boxes per marker.
                    const std::size_t triangles=864+(g.threat_active?68:0)+(phase==P::Surgery?876+36*std::popcount(mask):0);
                    assert(!m.overflow&&m.count==3*triangles&&m.count<=m.vertices.size());
                    max_tri=std::max(max_tri,m.count/3);
                    check_colors(m,g);
                }
            }
        }
    }
    assert(keys.count()==512*9*8*2&&max_tri==2132);
    g=c::Game{};
    const auto intro=c::scene_key(g);
    c::build_scene(m,g);
    assert(!m.overflow&&m.count==3*(864+68));
    g.dispatch(C::Confirm);
    assert(c::scene_key(g)!=intro);
    c::build_scene(m,g);
    assert(m.count==3*864);
    g.begin_operation();
    const auto visible=c::scene_key(g);
    g.tick(1);
    assert(c::scene_key(g)==visible);
    for(auto phase:{P::Puzzle,P::Cooldown,P::Dead}){
        g.phase=phase;
        assert(c::scene_key(g)==visible);
    }
    g.phase=P::End;
    assert(c::scene_key(g)!=visible);
    g.dispatch(C::Restart);
    assert(c::scene_key(g)==c::scene_key(c::Game{}));
    std::printf("Visual fixture: %zu states, %zu triangles / %zu capacity, mesh=%zu bytes\n",
                keys.count(),max_tri,p::capacity/3,sizeof(p::Mesh));
}

int main(){
    c::Game g;g.dispatch(C::Confirm);unsigned patient_total=0;std::array<bool,5> tools{};
    for(unsigned stage=0;stage<c::route.size();++stage){
        assert(g.stage==stage);login(g);
        for(int patient=0;patient<c::Fixture::patients(stage);++patient){
            assert(g.patient==patient);++patient_total;
            while(g.wounds_left){
                maintain(g);int slot=0;while(!g.wounds[slot])++slot;
                while(g.x<slot%3)g.dispatch(C::Right);
                while(g.x>slot%3)g.dispatch(C::Left);
                while(g.y<slot/3)g.dispatch(C::Down);
                while(g.y>slot/3)g.dispatch(C::Up);
                while(g.selected!=g.required(slot))g.dispatch(C::ToolNext);
                g.dispatch(C::Confirm);assert(g.phase==P::Puzzle);
                tools[int(g.active)]=true;const auto before=g.wounds_left;solve(g);assert(g.wounds_left==before-1);
                maintain(g);
            }
            assert(g.phase==P::Cooldown);g.dispatch(C::Discharge);g.dispatch(C::Discharge);g.dispatch(C::Discharge);g.dispatch(C::Confirm);
        }
    }
    assert(g.phase==P::End);for(bool seen:tools)assert(seen);assert(g.completed==74);assert(patient_total==12);
    // Patient wake and retry; invalid login; restart semantics.
    g.dispatch(C::Restart);g.dispatch(C::Confirm);login(g);wait(g,c::Fixture::wake_ms);assert(g.phase==P::Dead&&g.death==c::Death::Awake);g.dispatch(C::Back);assert(g.phase==P::Surgery&&g.wake==c::Fixture::wake_ms);
    g.dispatch(C::Anesthesia);assert(g.doses==1);
    // Fault trigger and repair, reversal, blackout, angel, oxygen and heat transitions.
    g.stage=3;g.begin_operation();wait(g,c::Fixture::fuse_ms);assert(g.fuse);g.dispatch(C::FuseRepair);assert(!g.fuse);
    wait(g,c::Fixture::calibration_ms-c::Fixture::fuse_ms);assert(g.reversed);g.x=g.y=1;g.dispatch(C::Up);assert(g.y==2);g.dispatch(C::Calibrate);assert(!g.reversed);
    wait(g,c::Fixture::power_ms-c::Fixture::calibration_ms);assert(g.blackout);g.dispatch(C::Restore);assert(!g.blackout);
    wait(g,c::Fixture::threat_trigger_ms-c::Fixture::power_ms);assert(g.threat_active);g.dispatch(C::HolyWater);assert(!g.threat_active);
    g.stage=1;g.begin_operation();wait(g,c::Fixture::fuse_ms+c::Fixture::oxygen_ms);assert(g.death==c::Death::Oxygen);
    g.stage=3;g.begin_operation();wait(g,c::Fixture::fuse_ms);g.dispatch(C::FuseRepair);wait(g,c::Fixture::threat_trigger_ms+c::Fixture::threat_ms-c::Fixture::fuse_ms);assert(g.death==c::Death::Angel);
    g.begin_operation();g.heat=c::Fixture::heat_limit;g.tick(100);assert(g.threat_active);
    g.begin_operation();g.x=g.y=0;g.wounds[0]=true;g.start_puzzle();g.active=c::Tool::Maze;g.dispatch(C::Down);assert(g.phase==P::Surgery&&g.failures>0);
    // Shared 3D geometry capacity and reference rendering.
    g.stage=5;g.begin_operation();p::Mesh m;c::build_scene(m,g);assert(m.count<=m.vertices.size()&&m.count>p::boxes*36);static r::Frame f;r::render(f,m);unsigned filled=0;for(auto d:f.depth)filled+=d>0;assert(filled>50000);
    check_primitives(m);
    check_scenes(m);
    char text[512];c::describe(g,text,sizeof(text));assert(text[0]);
    std::printf("PASS: six milestones, %u fixture patients, 74 treated slots, five fixture puzzles, failure/retry, four faults, heat, 3D scene; state=%zu bytes\n",patient_total,sizeof(c::Game));
}

#include "campaign_scene.hpp"
#include "reference.hpp"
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
    char text[512];c::describe(g,text,sizeof(text));assert(text[0]);
    std::printf("PASS: six milestones, %u fixture patients, 74 treated slots, five fixture puzzles, failure/retry, four faults, heat, 3D scene; state=%zu bytes\n",patient_total,sizeof(c::Game));
}

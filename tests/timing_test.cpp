#include "campaign.hpp"
#include <cassert>
#include <cstdio>

namespace c=ae::campaign;
using C=c::Command;
using F=c::Fixture;
using P=c::Phase;

// Replay the same active time and input timestamps under different render cadences.
template<std::size_t N>
void replay(const std::array<int,N>& cadence){
    c::Game g;
    std::size_t frame=0;
    const auto advance=[&](int ms){
        while(ms>0){
            const int step=std::min(ms,cadence[frame++%N]);
            g.tick(step);
            ms-=step;
        }
    };

    advance(500);
    assert(!g.elapsed&&g.phase==P::Intro);
    g.stage=3;
    g.begin_operation();
    advance(1000);
    assert(g.heat==F::heat_rate&&!g.heat_remainder);
    advance(F::fuse_ms-1001);
    assert(!g.fuse);
    advance(1);
    assert(g.fuse&&g.oxygen==F::oxygen_ms);
    advance(239);
    assert(g.oxygen==F::oxygen_ms-239);
    g.dispatch(C::FuseRepair);
    advance(F::threat_trigger_ms-F::fuse_ms-239);
    assert(g.reversed&&g.blackout&&g.oxygen==F::oxygen_ms);
    assert(g.threat_active&&g.threat==F::threat_ms);
    advance(F::threat_ms-1);
    assert(g.phase==P::Surgery&&g.threat==1);
    advance(150);
    assert(g.death==c::Death::Angel&&g.elapsed==F::threat_trigger_ms+F::threat_ms);
    assert(g.heat==g.elapsed*F::heat_rate/1000);

    g.stage=1;
    g.begin_operation();
    advance(F::fuse_ms+F::oxygen_ms-1);
    assert(g.phase==P::Surgery&&g.oxygen==1);
    advance(151);
    assert(g.death==c::Death::Oxygen&&g.elapsed==F::fuse_ms+F::oxygen_ms);

    g.stage=0;
    g.begin_operation();
    g.tick(-1);
    g.tick(0);
    assert(!g.elapsed&&g.wake==F::wake_ms);
    advance(F::wake_ms+173);
    assert(g.death==c::Death::Awake&&g.elapsed==F::wake_ms);

    // Fractional heat crosses the limit after ceil(1000/350) = 3 ms.
    g.dispatch(C::Back);
    g.heat=F::heat_limit-1;
    advance(2);
    assert(!g.threat_active&&g.heat_remainder==700);
    advance(97);
    assert(g.threat_active&&g.threat==F::threat_ms-96);
    assert(g.heat==F::heat_limit&&!g.heat_remainder);
    g.begin_operation();
    g.phase=P::Cooldown;
    advance(103);
    assert(g.wake==F::wake_ms&&g.heat_remainder==50);
    g.dispatch(C::Discharge);
    assert(!g.heat&&!g.heat_remainder);
    advance(1);
    g.begin_operation();
    assert(!g.heat&&!g.heat_remainder);

    g.start_puzzle();
    g.active=c::Tool::Sequence;
    advance(1799);
    assert(g.sequence_show);
    advance(1);
    assert(!g.sequence_show);
    for(int ms:{F::hit_start-1,F::hit_start,F::hit_end,F::hit_end+1}){
        g.start_puzzle();
        g.active=c::Tool::Sewing;
        advance(ms);
        g.dispatch(C::Confirm);
        const bool hit=ms>=F::hit_start&&ms<=F::hit_end;
        assert(g.progress==int(hit)&&g.phase==(hit?P::Puzzle:P::Surgery));
    }
}

int main(){
    replay(std::array{33,33,34}); // 30 FPS
    replay(std::array{16,17,17}); // 60 FPS
    replay(std::array{7,247,11,30,1,123,49});
    replay(std::array{100000}); // Only stop at the input and assertion timestamps.
    std::puts("PASS: fixture timers, exact failures, heat and puzzle windows at 30/60 FPS and irregular intervals");
}

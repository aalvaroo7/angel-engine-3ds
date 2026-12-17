#include "profiler.hpp"
#include <cassert>
#include <cstring>

namespace p=ae::profile;

int main(){
    p::Clock clock;
    p::Summary stats;
    p::Frame f;
    f.logic_us=125; f.submit_us=175; f.triangles=2064;
    f.cmd_permille=90; f.rewritten_bytes=2064*3*28;
    // Include a wrap of Citro3D's unsigned VBlank counter.
    unsigned elapsed=0;
    for(unsigned i=0;i<=30;++i){
        const auto step=clock.begin(i*1000000ull/30,UINT32_MAX-10+i);
        assert(step.refresh==(i==30));
        elapsed+=step.logic_ms;
        stats.add(step,f,30200,760);
        if(i==1)f.rewritten_bytes=0;
    }
    assert(elapsed==1000&&clock.fps10==300&&stats.count==30&&stats.time_us==1000000);
    assert(stats.missed_syncs==0&&stats.percentile(95)==34&&stats.max_us==33334);
    assert(stats.mesh_updates==1&&stats.rewritten_bytes==173376&&stats.peak_triangles==2064);
    assert(stats.wait_us==30*30200&&stats.drawing_us==30*760);
    clock.started=false; // APT wake
    const auto wake=clock.begin(65000000,500);
    assert(!wake.frame_us&&!wake.logic_ms&&!clock.fps10);
    stats.add(wake,f,0,0);
    assert(stats.count==30);
    assert(clock.begin(65066700,502).missed_syncs==1);
    assert(!clock.begin(1000,1).frame_us);

    p::Summary slow;
    for(unsigned i=0;i<100;++i){
        p::Clock::Step s;
        s.frame_us=i<95?33000:i<98?34001:200000;
        slow.add(s,f,0,0);
    }
    assert(slow.percentile(95)==33&&slow.percentile(98)==35&&slow.percentile(99)==0);
    assert(slow.max_us==200000);
    p::Memory m;
    m.vram.start(5000000);
    m.vram.sample(4100000);
    m.vram.sample(4600000);
    assert(m.vram.free==4600000&&m.vram.minimum==4100000&&m.vram.peak_delta()==900000);
    const char* path="profile_fixture.csv";
    auto* out=std::fopen(path,"w+");
    assert(out);
    assert(p::write_row(out,42,"INTRO",{},m)&&std::ftell(out)==0);
    assert(p::write_row(out,42,"SURGERY",stats,m)&&p::write_row(out,42,"PUZZLE",slow,m));
    std::rewind(out);
    char row[512];
    assert(std::fgets(row,sizeof(row),out));
    assert(std::strstr(row,"0.4.1,42,SURGERY,30,1000000,300,33333,34,34,33334,0,30200,125,0,175,")==row);
    assert(std::strstr(row,",5000000,4100000,900000,0,0,0,NA,NA,NA"));
    const auto columns=[](const char* s){return std::count(s,s+std::strlen(s),',')+1;};
    assert(columns(p::header)==columns(row));
    assert(std::fgets(row,sizeof(row),out)&&std::strstr(row,",33,>128,200000,"));
    assert(std::fclose(out)==0&&std::remove(path)==0);
    std::printf("PASS: frame pacing, suspension, percentiles, memory lows and CSV. Summary=%zu bytes\n",sizeof(stats));
}

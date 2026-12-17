#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>

namespace ae::profile {
// Begin-to-begin timing. A suspend or a discontinuity invalidates the interval
// crossing it, including its GPU sample. No rounding loss in Game::tick.
struct Clock {
    uint64_t previous_us=0, window_us=0;
    uint32_t previous_sync=0, frames=0, fps10=0;
    bool started=false;

    struct Step {
        int logic_ms=0;
        uint32_t frame_us=0, missed_syncs=0;
        bool refresh=false;
    };

    Step begin(uint64_t now_us,uint32_t sync){
        Step step;
        if(!started||now_us<=previous_us||now_us-previous_us>UINT32_MAX){
            *this={};
            started=true;
        }else{
            step.frame_us=uint32_t(now_us-previous_us);
            step.logic_ms=int(now_us/1000-previous_us/1000);
            const uint32_t syncs=sync-previous_sync;
            if(syncs>1)step.missed_syncs=syncs-1;
            window_us+=step.frame_us;
            ++frames;
            if(window_us>=1000000){
                fps10=uint32_t((frames*10000000ull+window_us/2)/window_us);
                step.refresh=true;
                window_us=frames=0;
            }
        }
        previous_us=now_us;
        previous_sync=sync;
        return step;
    }
};

struct Pool {
    uint32_t baseline=0, free=0, minimum=0;
    void start(uint32_t bytes){baseline=free=minimum=bytes;}
    void sample(uint32_t bytes){free=bytes;minimum=std::min(minimum,free);}
    uint32_t peak_delta() const {return baseline-minimum;}
};

struct Memory {
    Pool linear, vram;
    uint32_t app_region=0, mesh_block=0, target_blocks=0;
};

struct Frame {
    uint32_t logic_us=0, mesh_us=0, submit_us=0, processing_us=0;
    uint32_t triangles=0, rewritten_bytes=0, cmd_permille=0;
    bool overflow=false;
};

// One fixed histogram per phase. Bins are millisecond upper bounds. The
// overflow bin has no upper bound, so report it explicitly in the CSV.
struct Summary {
    static constexpr unsigned limit_ms=128;
    std::array<uint32_t,limit_ms+1> histogram{};
    uint64_t time_us=0, wait_us=0, logic_us=0, mesh_us=0, submit_us=0;
    uint64_t processing_us=0, drawing_us=0, rewritten_bytes=0;
    uint32_t count=0, max_us=0, missed_syncs=0, mesh_updates=0, mesh_overflows=0;
    uint32_t peak_triangles=0, peak_cmd_permille=0;

    void add(Clock::Step step,const Frame& f,uint32_t wait,uint32_t drawing){
        if(!step.frame_us)return;
        ++count;
        ++histogram[std::min(limit_ms,unsigned((step.frame_us-1)/1000))];
        time_us+=step.frame_us;
        max_us=std::max(max_us,step.frame_us);
        missed_syncs+=step.missed_syncs;
        wait_us+=wait;
        logic_us+=f.logic_us;
        mesh_us+=f.mesh_us;
        submit_us+=f.submit_us;
        processing_us+=f.processing_us;
        drawing_us+=drawing;
        peak_triangles=std::max(peak_triangles,f.triangles);
        peak_cmd_permille=std::max(peak_cmd_permille,f.cmd_permille);
        mesh_updates+=f.rewritten_bytes!=0;
        rewritten_bytes+=f.rewritten_bytes;
        mesh_overflows+=f.overflow;
    }
    unsigned percentile(unsigned pct) const {
        const auto rank=(uint64_t(count)*pct+99)/100;
        uint32_t seen=0;
        for(unsigned i=0;i<limit_ms;++i){
            seen+=histogram[i];
            if(rank&&seen>=rank)return i+1;
        }
        return 0; // No samples or percentile above 128 ms.
    }
};

inline constexpr char header[]=
    "build,run_ms,phase,intervals,time_us,fps_x10,mean_us,p95_upper_ms,p99_upper_ms,max_us,"
    "missed_syncs,wait_mean_us,logic_mean_us,mesh_mean_us,submit_mean_us,c3d_processing_mean_us,"
    "c3d_drawing_mean_us,cmd_peak_permille,triangles_peak,mesh_updates,vertex_bytes_written,mesh_overflows,"
    "linear_base_bytes,linear_min_bytes,linear_peak_delta_bytes,vram_base_bytes,vram_min_bytes,vram_peak_delta_bytes,"
    "mesh_block_bytes,target_blocks_bytes,app_region_bytes,heap_live_bytes,audio_underruns,video_dropped\n";

// Write only on exit. Pool figures are for the entire session, repeated per row.
inline bool write_row(std::FILE* out,uint64_t run_ms,const char* phase,const Summary& s,const Memory& m){
    if(!s.count)return true;
    const auto mean=[&](uint64_t us){return unsigned(us/s.count);};
    char p95[8],p99[8];
    const auto format=[&](char (&buf)[8],unsigned p){
        const auto ms=s.percentile(p);
        if(ms)std::snprintf(buf,sizeof(buf),"%u",ms);
        else std::snprintf(buf,sizeof(buf),">%u",Summary::limit_ms);
    };
    format(p95,95);
    format(p99,99);
    // uint32_t is unsigned long on devkitARM and unsigned int on some hosts.
    return std::fprintf(out,
        "0.4.1,%llu,%s,%u,%llu,%u,%u,%s,%s,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%llu,%u,"
        "%u,%u,%u,%u,%u,%u,%u,%u,%u,NA,NA,NA\n",
        static_cast<unsigned long long>(run_ms),phase,unsigned(s.count),static_cast<unsigned long long>(s.time_us),
        unsigned((s.count*10000000ull+s.time_us/2)/s.time_us),mean(s.time_us),p95,p99,unsigned(s.max_us),
        unsigned(s.missed_syncs),mean(s.wait_us),mean(s.logic_us),mean(s.mesh_us),mean(s.submit_us),
        mean(s.processing_us),mean(s.drawing_us),unsigned(s.peak_cmd_permille),unsigned(s.peak_triangles),
        unsigned(s.mesh_updates),static_cast<unsigned long long>(s.rewritten_bytes),unsigned(s.mesh_overflows),
        unsigned(m.linear.baseline),unsigned(m.linear.minimum),unsigned(m.linear.peak_delta()),
        unsigned(m.vram.baseline),unsigned(m.vram.minimum),unsigned(m.vram.peak_delta()),
        unsigned(m.mesh_block),unsigned(m.target_blocks),unsigned(m.app_region))>0;
}
}

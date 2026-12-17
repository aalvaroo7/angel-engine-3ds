#pragma once
#include <cstdint>
#include <cstdio>
#include <array>
#include <cstring>

namespace ae {
// A neutral test graph, NOT a reconstruction of the commercial game's plot.
enum class State : uint8_t { Idle, Playing, Paused, Ended, Error };
enum class Event : uint8_t { Start, Pause, Resume, Finish, Fail, Reset };
struct Edge { State from; Event event; State to; };
inline constexpr Edge graph[] = {
    {State::Idle, Event::Start, State::Playing},
    {State::Playing, Event::Pause, State::Paused},
    {State::Paused, Event::Resume, State::Playing},
    {State::Playing, Event::Finish, State::Ended},
    {State::Playing, Event::Fail, State::Error},
    {State::Paused, Event::Fail, State::Error},
    {State::Idle, Event::Fail, State::Error},
    {State::Idle, Event::Reset, State::Idle},
    {State::Playing, Event::Reset, State::Idle},
    {State::Paused, Event::Reset, State::Idle},
    {State::Ended, Event::Reset, State::Idle},
    {State::Error, Event::Reset, State::Idle},
};
constexpr bool valid_graph() {
    for (unsigned i=0;i<sizeof(graph)/sizeof(*graph);++i)
        for (unsigned j=i+1;j<sizeof(graph)/sizeof(*graph);++j)
            if (graph[i].from==graph[j].from && graph[i].event==graph[j].event) return false;
    return true;
}
static_assert(valid_graph());
struct Machine {
    State state = State::Idle;
    constexpr bool dispatch(Event event) {
        for (auto e:graph) if(e.from==state && e.event==event) { state=e.to; return true; }
        return false;
    }
};
constexpr uint32_t width=512, height=256, frame_bytes=width*height/2, header_bytes=24;
constexpr uint32_t le32(const unsigned char* p) {
    return uint32_t(p[0]) | uint32_t(p[1])<<8 | uint32_t(p[2])<<16 | uint32_t(p[3])<<24;
}
// AEV1: magic, width, height, fps, frame count, frame bytes; all u32 LE.
class Clip {
    std::FILE* f_ = nullptr;
    uint32_t next_=0;
public:
    uint32_t fps=0, count=0;
    Clip()=default;
    Clip(const Clip&)=delete;
    Clip& operator=(const Clip&)=delete;
    ~Clip(){ close(); }
    void close() {
        if(f_) std::fclose(f_);
        f_=nullptr; fps=count=next_=0;
    }
    bool open(const char* path) {
        close(); f_=std::fopen(path,"rb"); if(!f_) return false;
        unsigned char h[header_bytes];
        if(std::fread(h,1,sizeof(h),f_)!=sizeof(h) || std::memcmp(h,"AEV1",4) ||
           le32(h+4)!=width || le32(h+8)!=height || le32(h+20)!=frame_bytes) { close(); return false; }
        fps=le32(h+12); count=le32(h+16);
        // Bound offsets to signed 32-bit fseek on ARM and reject malformed files.
        uint64_t expected=header_bytes+uint64_t(count)*frame_bytes;
        if((fps!=15 && fps!=20) || !count || expected>0x7fffffffull ||
           std::fseek(f_,0,SEEK_END) || std::ftell(f_)!=static_cast<long>(expected) ||
           std::fseek(f_,header_bytes,SEEK_SET)) { close(); return false; }
        return true;
    }
    bool read(uint32_t index, void* dst) {
        if(!f_ || index>=count || !dst) return false;
        if(index!=next_ && std::fseek(f_,static_cast<long>(header_bytes+uint64_t(index)*frame_bytes),SEEK_SET)) return false;
        if(std::fread(dst,1,frame_bytes,f_)!=frame_bytes) { next_=UINT32_MAX; return false; }
        next_=index+1; return true;
    }
};
constexpr uint64_t frame_at(uint64_t ms,uint32_t fps) {
    return (ms/1000)*fps + ((ms%1000)*fps)/1000;
}
}

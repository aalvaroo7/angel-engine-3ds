#include "core.hpp"
#include <cassert>
#include <array>
#include <cstdio>
int main(){
    ae::Machine m;
    assert(!m.dispatch(ae::Event::Pause));
    assert(m.dispatch(ae::Event::Start));assert(m.state==ae::State::Playing);
    assert(m.dispatch(ae::Event::Pause));assert(m.state==ae::State::Paused);
    assert(m.dispatch(ae::Event::Resume));assert(m.dispatch(ae::Event::Finish));
    assert(m.dispatch(ae::Event::Reset));assert(m.dispatch(ae::Event::Fail));assert(m.dispatch(ae::Event::Reset));
    assert(ae::frame_at(999,15)==14);assert(ae::frame_at(1000,15)==15);assert(ae::frame_at(50,20)==1);
    const char* path="test_fixture.aev";
    std::array<unsigned char,ae::frame_bytes> data{};
    auto* f=std::fopen(path,"wb");assert(f);
    std::fwrite("AEV1",1,4,f);
    for(uint32_t x:{512u,256u,15u,2u,65536u}){
        unsigned char b[]={static_cast<unsigned char>(x),static_cast<unsigned char>(x>>8),static_cast<unsigned char>(x>>16),static_cast<unsigned char>(x>>24)};
        std::fwrite(b,1,4,f);
    }
    data.fill(42);std::fwrite(data.data(),1,data.size(),f);
    data.fill(19);std::fwrite(data.data(),1,data.size(),f);std::fclose(f);
    ae::Clip c;assert(c.open(path));assert(c.fps==15&&c.count==2);
    assert(c.read(1,data.data())&&data.front()==19&&data.back()==19);
    assert(c.read(0,data.data())&&data.front()==42&&data.back()==42);
    assert(!c.read(2,data.data()));c.close();
    f=std::fopen(path,"ab");assert(f);std::fputc(0,f);std::fclose(f);assert(!c.open(path));
    f=std::fopen(path,"wb");assert(f);std::fwrite("bad",1,3,f);std::fclose(f);assert(!c.open(path));
    std::remove(path);assert(!c.open(path));std::puts("PASS: FSM, timing, random access, malformed and missing clips");
}

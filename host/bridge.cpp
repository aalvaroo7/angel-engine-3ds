#include "reference.hpp"
#include <cstring>
namespace p=ae::probe;namespace r=ae::reference;
// One diagnostic viewer per process; no calls from multiple threads.
static p::Pose pose;static p::Mesh mesh;static r::Frame frame;
#if defined(_WIN32)
#define API extern "C" __declspec(dllexport)
#else
#define API extern "C" __attribute__((visibility("default")))
#endif
API int ae_frame(int look,int x,int y,int reset,float dt,unsigned char* out,int size){
    if(!out||size!=r::W*r::H*3||!std::isfinite(dt))return 0;
    p::update(pose,{look,x,y,reset!=0},dt);p::build(mesh,pose);r::render(frame,mesh);
    std::memcpy(out,frame.pixels.data(),size);return int(mesh.count/3);
}

#include "campaign_scene.hpp"
#include "reference.hpp"
#include <cstring>
namespace c=ae::campaign;namespace p=ae::probe;namespace r=ae::reference;
static c::Game game;static p::Mesh mesh;static r::Frame frame;
#if defined(_WIN32)
#define API extern "C" __declspec(dllexport)
#else
#define API extern "C" __attribute__((visibility("default")))
#endif
API void ae_campaign_command(int cmd){if(cmd>=0&&cmd<=int(c::Command::Restart))game.dispatch(static_cast<c::Command>(cmd));}
API void ae_campaign_tick(int ms){game.tick(ms);}
API int ae_campaign_status(char* out,int n){if(!out||n<=0)return 0;c::describe(game,out,static_cast<std::size_t>(n));return int(game.phase);}
API int ae_campaign_frame(unsigned char* out,int n){if(!out||n!=r::W*r::H*3)return 0;c::build_scene(mesh,game);r::render(frame,mesh);std::memcpy(out,frame.pixels.data(),n);return int(mesh.count/3);}

#include <3ds.h>
#include <citro2d.h>
#include <cstdio>
#include <cstring>
#include "core.hpp"
#include "audio.hpp"

namespace {
constexpr char clip_path[]="sdmc:/3ds/angel_engine_3ds/test.aev";
constexpr char audio_path[]="sdmc:/3ds/angel_engine_3ds/test.ogg";
const u32 bg=C2D_Color32(8,15,12,255), green=C2D_Color32(115,240,160,255);
constexpr u32 panel=C2D_Color32(27,48,38,255), dark=C2D_Color32(0,0,0,50);
const char* label(ae::State s) {
    switch(s){case ae::State::Idle:return "READY"; case ae::State::Playing:return "PLAYING";
    case ae::State::Paused:return "PAUSED"; case ae::State::Ended:return "END";
    default:return "SD / MEDIA ERROR";}
}
void text(C2D_TextBuf b,const char* s,float x,float y,float scale=.55f) {
    C2D_Text t; C2D_TextParse(&t,b,s); C2D_TextOptimize(&t);
    C2D_DrawText(&t,C2D_WithColor,x,y,.5f,scale,scale,green);
}
void button(C2D_TextBuf b,const char* s,int x,int y,int w) {
    C2D_DrawRectSolid(x,y,.2f,w,42,panel); text(b,s,x+10,y+11);
}
uint64_t now_ms() { return svcGetSystemTick()/(SYSCLOCK_ARM11/1000ull); }
}
int main() {
    gfxInitDefault();
    if(!C3D_Init(C3D_DEFAULT_CMDBUF_SIZE)){gfxExit();return 1;}
    if(!C2D_Init(1024)){C3D_Fini();gfxExit();return 1;}
    C2D_Prepare();
    auto* top=C2D_CreateScreenTarget(GFX_TOP,GFX_LEFT);
    auto* bottom=C2D_CreateScreenTarget(GFX_BOTTOM,GFX_LEFT);
    auto* tb=C2D_TextBufNew(512);
    C3D_Tex tex{};
    bool tex_ok=C3D_TexInit(&tex,ae::width,ae::height,GPU_ETC1);
    if(!top||!bottom||!tb||!tex_ok){
        if(tex_ok) C3D_TexDelete(&tex);
        if(tb) C2D_TextBufDelete(tb);
        C2D_Fini(); C3D_Fini(); gfxExit(); return 2;
    }
    C3D_TexSetFilter(&tex,GPU_LINEAR,GPU_LINEAR);
    // Entire texture is sampled; PC stretches 400x240 to 512x256 and GPU restores aspect.
    const Tex3DS_SubTexture sub{400,240,0.f,1.f,1.f,0.f};
    const C2D_Image image{&tex,&sub};
    ae::Clip clip; ae::Machine machine; Audio audio;
    const bool audio_ok=audio.init();
    uint64_t elapsed=0, last=now_ms(); uint32_t loaded=UINT32_MAX;
    alignas(32) static unsigned char staging[ae::frame_bytes];
    while(aptMainLoop()) {
        hidScanInput(); const auto down=hidKeysDown();
        if(down&KEY_START) break;
        const auto now=now_ms(); const auto delta=now>=last?now-last:0; last=now;
        // Do not advance by time spent suspended; a large gap is treated as suspension.
        if(machine.state==ae::State::Playing && delta<500) elapsed+=delta;
        bool action=down&KEY_A, reset=down&KEY_B;
        if(down&KEY_TOUCH) { touchPosition p{}; hidTouchRead(&p);
            if(p.py>=165&&p.py<207) { action|=p.px>=12&&p.px<154; reset|=p.px>=166&&p.px<308; }
        }
        if(reset){ audio.stop(); clip.close(); machine.dispatch(ae::Event::Reset); elapsed=0; loaded=UINT32_MAX; }
        else if(action) {
            switch(machine.state) {
            case ae::State::Idle:
                if(clip.open(clip_path)) { machine.dispatch(ae::Event::Start); elapsed=0; if(audio_ok) audio.open(audio_path); }
                else machine.dispatch(ae::Event::Fail);
                break;
            case ae::State::Playing: machine.dispatch(ae::Event::Pause); audio.pause(true); break;
            case ae::State::Paused: machine.dispatch(ae::Event::Resume); audio.pause(false); break;
            default: break;
            }
        }
        if(machine.state==ae::State::Playing) audio.pump();
        // FrameBegin waits for the previous GPU use of tex before updating linear texture memory.
        if(!C3D_FrameBegin(C3D_FRAME_SYNCDRAW)) continue;
        if(machine.state==ae::State::Playing){
            const auto idx=ae::frame_at(elapsed,clip.fps);
            if(idx>=clip.count) { machine.dispatch(ae::Event::Finish); audio.stop(); }
            else if(idx!=loaded){
                if(clip.read(static_cast<uint32_t>(idx),staging)) {
                    std::memcpy(tex.data,staging,ae::frame_bytes); C3D_TexFlush(&tex); loaded=static_cast<uint32_t>(idx);
                } else { machine.dispatch(ae::Event::Fail); audio.stop(); }
            }
        }
        C2D_TextBufClear(tb);
        C2D_TargetClear(top,bg); C2D_SceneBegin(top);
        if(loaded!=UINT32_MAX) C2D_DrawImageAt(image,0,0,.0f);
        else {text(tb,"MEDIA RUNTIME / TEST",20,25,.75f); text(tb,"No original game assets included",20,70);}
        for(int y=0;y<240;y+=4) C2D_DrawRectSolid(0,y,.1f,400,1,dark);
        C2D_TargetClear(bottom,bg); C2D_SceneBegin(bottom);
        text(tb,"RUNTIME DIAGNOSTICS",12,12,.65f);
        text(tb,label(machine.state),12,48);
        char info[96]; std::snprintf(info,sizeof(info),"Frame %lu / %lu | %lu FPS",static_cast<unsigned long>(loaded==UINT32_MAX?0:loaded+1),static_cast<unsigned long>(clip.count),static_cast<unsigned long>(clip.fps));
        text(tb,info,12,77); text(tb,audio.active()?"Audio: streaming":"Audio: off / unavailable",12,106);
        button(tb,"A / PLAY-PAUSE",12,165,142); button(tb,"B / RESET",166,165,142);
        text(tb,"START: exit",12,216,.45f);
        C3D_FrameEnd(0);
    }
    audio.shutdown(); clip.close();
    // Wait for the last submitted frame before releasing its resources.
    if(C3D_FrameBegin(0)) C3D_FrameEnd(0);
    C3D_TexDelete(&tex); C2D_TextBufDelete(tb);
    C2D_Fini(); C3D_Fini(); gfxExit(); return 0;
}

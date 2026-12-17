#include <3ds.h>
#include <citro2d.h>
#include <cstdio>
#include <cstring>
#include "campaign_scene.hpp"
#include "probe_shbin.h"

namespace p=ae::probe;
namespace c=ae::campaign;
namespace {
constexpr float target_fps=30.f;
constexpr unsigned mib=1024u*1024u;
const u32 background=C2D_Color32(9,17,18,255), panel=C2D_Color32(21,35,36,255),
    border=C2D_Color32(47,73,71,255), white=C2D_Color32(226,235,220,255),
    green=C2D_Color32(114,222,174,255), amber=C2D_Color32(246,180,76,255),
    red=C2D_Color32(245,91,78,255), muted=C2D_Color32(139,165,157,255);
struct Metrics {
    unsigned fps10=0, linear_free=0, vram_free=0, vram_min=6*mib, app_region=0;
    void memory(){
        linear_free=static_cast<unsigned>(linearSpaceFree());
        vram_free=static_cast<unsigned>(vramSpaceFree());
        vram_min=std::min(vram_min,vram_free);
        app_region=static_cast<unsigned>(osGetMemRegionSize(MEMREGION_APPLICATION));
    }
};
void rect(float x,float y,float w,float h,u32 col){C2D_DrawRectSolid(x,y,.4f,w,h,col);}
void text(C2D_TextBuf buf,const char* s,float x,float y,float size,u32 col){
    C2D_Text t; C2D_TextParse(&t,buf,s); C2D_TextOptimize(&t);
    C2D_DrawText(&t,C2D_WithColor,x,y,.5f,size,size,col);
}
void meter(C2D_TextBuf tb,const char* name,int pct,float x,u32 color){
    char value[24];std::snprintf(value,sizeof(value),"%s %d%%",name,pct);
    text(tb,value,x,36,.46f,white);rect(x,53,92,7,border);
    rect(x,53,92*std::clamp(pct,0,100)/100.f,7,color);
}
void action(C2D_TextBuf tb,float x,float w,const char* label,bool alarm){
    rect(x,201,w,33,alarm?red:border);rect(x+1,202,w-2,31,panel);
    text(tb,label,x+9,210,.48f,alarm?amber:green);
}
void hud(C2D_TextBuf tb,const c::Game& g,const Metrics& m,std::size_t triangles){
    C2D_TextBufClear(tb);
    rect(0,0,320,29,panel);rect(0,28,320,1,green);
    text(tb,"A N G E L  /  DIAGNOSTIC",8,5,.59f,white);
    char line[128];std::snprintf(line,sizeof(line),"%s  |  %s",c::route[g.stage].name,c::phase_names[int(g.phase)]);
    text(tb,line,8,66,.54f,green);
    meter(tb,"SLEEP",g.wake*100/c::Fixture::wake_ms,8,g.wake<20000?red:green);
    meter(tb,"HEAT",g.heat/1000,114,g.heat>70000?red:amber);
    meter(tb,"O2",g.oxygen*100/c::Fixture::oxygen_ms,220,g.fuse?red:green);
    rect(7,86,306,76,panel);rect(7,86,2,76,border);
    switch(g.phase){
    case c::Phase::Intro:
        text(tb,"SURGERY CONTROL SYSTEM",16,95,.65f,white);
        text(tb,"A: open terminal",16,119,.56f,green);
        text(tb,"Prototype / synthetic content",16,140,.44f,muted);break;
    case c::Phase::Terminal:
        std::snprintf(line,sizeof(line),"ACCESS CODE   %d",g.code);
        text(tb,line,16,92,.82f,white);
        std::snprintf(line,sizeof(line),"Fixture hint: %d  |  D-pad / A",c::Fixture::code(g.stage));
        text(tb,line,16,126,.54f,green);break;
    case c::Phase::Surgery:
        for(int y=0;y<3;++y)for(int x=0;x<3;++x){const float px=16+x*22,py=91+y*22;
            const bool sel=g.x==x&&g.y==y;rect(px,py,20,20,sel?green:border);rect(px+2,py+2,16,16,background);
            if(g.wounds[y*3+x]){rect(px+5,py+9,10,3,red);rect(px+9,py+5,3,10,red);}}
        std::snprintf(line,sizeof(line),"Patient %d/%d | Left %d",g.patient+1,c::Fixture::patients(g.stage),g.wounds_left);
        text(tb,line,92,91,.49f,white);
        std::snprintf(line,sizeof(line),"X: %s",c::tool_names[int(g.selected)]);text(tb,line,92,111,.55f,amber);
        std::snprintf(line,sizeof(line),"Target: %s",g.wounds[g.index()]?c::tool_names[int(g.required(g.index()))]:"none");
        text(tb,line,92,132,.51f,green);break;
    case c::Phase::Puzzle:
        switch(g.active){
        case c::Tool::Syringe:
            text(tb,"SYRINGE  |  UP/DOWN + A",16,90,.52f,white);
            for(int i=0;i<5;++i)rect(17+i*54,117,49,21,i<g.syringe?green:border);
            rect(17+2*54,140,49,3,amber);text(tb,"Target: 3",16,144,.43f,amber);break;
        case c::Tool::Laser:
            text(tb,"LASER  |  L/R SELECT, U/D ROTATE, A",16,90,.44f,white);
            for(int i=0;i<4;++i){const float x=17+i*72;rect(x,116,65,33,i==g.cursor?green:border);rect(x+2,118,61,29,background);
                constexpr const char* dir[]={"UP","RIGHT","DOWN","LEFT"};text(tb,dir[g.arrows[i]],x+8,124,.48f,white);}
            text(tb,"Align all UP",17,147,.42f,amber);break;
        case c::Tool::Maze:{
            constexpr const char* map[]={"...#","##.#","...#",".##."};
            for(int y=0;y<4;++y)for(int x=0;x<4;++x){const float px=15+x*16,py=92+y*16;
                rect(px,py,14,14,map[y][x]=='#'?muted:border);
                if(x==0&&y==3)rect(px+3,py+3,8,8,amber);
                if(g.maze_x==x&&g.maze_y==y)rect(px+4,py+4,6,6,green);}
            text(tb,"MAZE / D-PAD",90,100,.62f,white);text(tb,"Reach amber square",90,128,.5f,green);break;}
        case c::Tool::Sewing:{
            std::snprintf(line,sizeof(line),"SEWING  %d/3  |  A in green zone",g.progress);
            text(tb,line,16,92,.5f,white);rect(17,119,284,16,border);
            rect(17+284.f*c::Fixture::hit_start/c::Fixture::pulse_ms,119,
                284.f*(c::Fixture::hit_end-c::Fixture::hit_start)/c::Fixture::pulse_ms,16,green);
            rect(17+280.f*(g.puzzle_ms%c::Fixture::pulse_ms)/c::Fixture::pulse_ms,116,4,22,white);break;}
        case c::Tool::Sequence:
            text(tb,g.sequence_show?"MEMORIZE  U  R  D  L":"REPEAT WITH D-PAD",16,95,.64f,white);
            for(int i=0;i<4;++i)rect(16+i*70,125,62,12,i<g.progress?green:border);break;
        }break;
    case c::Phase::Cooldown: text(tb,"PATIENT COMPLETE",16,95,.66f,green);text(tb,"Discharge heat / A to continue",16,128,.51f,white);break;
    case c::Phase::Dead: text(tb,c::death_names[int(g.death)],16,94,.66f,red);text(tb,"B: retry current operation",16,127,.51f,white);break;
    case c::Phase::End: text(tb,"ROUTE COMPLETE",16,95,.68f,green);text(tb,"Original ending not reproduced",16,127,.51f,white);break;
    }
    std::snprintf(line,sizeof(line),"L:FUSE %s   R:CAL %s   Y:SLEEP",g.fuse?"BAD":"OK",g.reversed?"BAD":"OK");
    text(tb,line,8,165,.43f,(g.fuse||g.reversed)?amber:muted);
    std::snprintf(line,sizeof(line),"%u.%u FPS | %u tri | VRAM free %u.%uM",m.fps10/10,m.fps10%10,unsigned(triangles),m.vram_free/mib,(m.vram_free%mib)*10/mib);
    text(tb,line,8,178,.43f,white);
    std::snprintf(line,sizeof(line),"Linear free %u.%uM | App region %uM",m.linear_free/mib,(m.linear_free%mib)*10/mib,m.app_region/mib);
    text(tb,line,8,189,.43f,muted);
    action(tb,4,102,"POWER",g.blackout);action(tb,109,102,"HOLY WATER",g.threat_active);action(tb,214,102,"DISCHARGE",g.heat>70000);
}
void setup_3d(shaderProgram_s& shader,void* vbo){
    C3D_BindProgram(&shader);
    auto* a=C3D_GetAttrInfo();AttrInfo_Init(a);AttrInfo_AddLoader(a,0,GPU_FLOAT,3);AttrInfo_AddLoader(a,1,GPU_FLOAT,4);
    auto* b=C3D_GetBufInfo();BufInfo_Init(b);BufInfo_Add(b,vbo,sizeof(p::Vertex),2,0x10);
    for(int i=0;i<6;++i)C3D_TexEnvInit(C3D_GetTexEnv(i));
    auto* env=C3D_GetTexEnv(0);C3D_TexEnvSrc(env,C3D_Both,GPU_PRIMARY_COLOR,GPU_PRIMARY_COLOR,GPU_PRIMARY_COLOR);C3D_TexEnvFunc(env,C3D_Both,GPU_REPLACE);
    C3D_CullFace(GPU_CULL_NONE);C3D_DepthTest(true,GPU_GREATER,GPU_WRITE_ALL);
}
}
int main(){
    gfxInitDefault();
    if(!C3D_Init(C3D_DEFAULT_CMDBUF_SIZE)){gfxExit();return 1;}
    if(!C2D_Init(768)){C3D_Fini();gfxExit();return 1;}
    C3D_FrameRate(target_fps); // official VBlank-based limiter; no emulator-specific delay
    auto* target=C3D_RenderTargetCreate(240,400,GPU_RB_RGBA8,GPU_RB_DEPTH24_STENCIL8);
    auto* bottom=C2D_CreateScreenTarget(GFX_BOTTOM,GFX_LEFT);
    auto* tb=C2D_TextBufNew(768);
    auto* binary=DVLB_ParseFile(reinterpret_cast<u32*>(const_cast<u8*>(probe_shbin)),probe_shbin_size);
    auto* vbo=linearAlloc(p::capacity*sizeof(p::Vertex));
    if(!target||!bottom||!tb||!binary||!vbo){
        if(vbo)linearFree(vbo);
        if(binary)DVLB_Free(binary);
        if(tb)C2D_TextBufDelete(tb);
        C2D_Fini();C3D_Fini();gfxExit();return 2;
    }
    C3D_RenderTargetSetOutput(target,GFX_TOP,GFX_LEFT,
        GX_TRANSFER_FLIP_VERT(0)|GX_TRANSFER_OUT_TILED(0)|GX_TRANSFER_RAW_COPY(0)|
        GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGBA8)|GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB8)|GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_NO));
    shaderProgram_s shader{};shaderProgramInit(&shader);shaderProgramSetVsh(&shader,&binary->DVLE[0]);
    const int proj=shaderInstanceGetUniformLocation(shader.vertexShader,"proj");
    if(proj<0){C2D_TextBufDelete(tb);C2D_Fini();C3D_Fini();shaderProgramFree(&shader);DVLB_Free(binary);linearFree(vbo);gfxExit();return 3;}
    C3D_Mtx projection;Mtx_PerspTilt(&projection,C3D_AngleFromDegrees(p::fov),C3D_AspectRatioTop,p::near_plane,p::far_plane,false);
    c::Game game;static p::Mesh mesh;
    uint32_t last_key=UINT32_MAX;
    auto last=osGetTime(),sample=last;unsigned frames=0;Metrics metrics;metrics.memory();
    while(aptMainLoop()){
        hidScanInput();const u32 k=hidKeysDown();if(k&KEY_START)break;
        const auto now=osGetTime();const auto delta=now>=last?now-last:0;last=now;
        game.tick(static_cast<int>(delta>100?100:delta));
        using C=c::Command;
        constexpr struct {u32 key; C cmd;} keys[]={{KEY_DUP,C::Up},{KEY_DRIGHT,C::Right},{KEY_DDOWN,C::Down},{KEY_DLEFT,C::Left},
            {KEY_A,C::Confirm},{KEY_B,C::Back},{KEY_X,C::ToolNext},{KEY_Y,C::Anesthesia},{KEY_L,C::FuseRepair},{KEY_R,C::Calibrate},{KEY_SELECT,C::Restart}};
        for(auto entry:keys)if(k&entry.key)game.dispatch(entry.cmd);
        if(k&KEY_TOUCH){touchPosition pos{};hidTouchRead(&pos);if(pos.py>=200){
            game.dispatch(pos.px<107?C::Restore:pos.px<214?C::HolyWater:C::Discharge);}}
        if(!C3D_FrameBegin(C3D_FRAME_SYNCDRAW))continue;
        // Previous GPU work is complete: only upload the VBO on a scene change.
        const auto key=c::scene_key(game);
        if(key!=last_key){c::build_scene(mesh,game);std::memcpy(vbo,mesh.vertices.data(),mesh.count*sizeof(p::Vertex));
            GSPGPU_FlushDataCache(vbo,mesh.count*sizeof(p::Vertex));last_key=key;}
        if(now>=sample+1000){metrics.fps10=unsigned(frames*10000ull/(now-sample));metrics.memory();frames=0;sample=now;}
        C3D_RenderTargetClear(target,C3D_CLEAR_ALL,0x10181fff,0);C3D_FrameDrawOn(target);
        setup_3d(shader,vbo);C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,proj,&projection);
        C3D_DrawArrays(GPU_TRIANGLES,0,mesh.count);
        // Switch to the 2D shader/attributes after the 3D draw, then flush before ending.
        C2D_Prepare();C2D_TargetClear(bottom,background);C2D_SceneBegin(bottom);hud(tb,game,metrics,mesh.count/3);C2D_Flush();
        C3D_FrameEnd(0);++frames;
    }
    if(C3D_FrameBegin(0))C3D_FrameEnd(0);
    C2D_TextBufDelete(tb);C2D_Fini();C3D_Fini();shaderProgramFree(&shader);DVLB_Free(binary);linearFree(vbo);gfxExit();return 0;
}

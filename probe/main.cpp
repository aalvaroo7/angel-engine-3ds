#include <3ds.h>
#include <citro3d.h>
#include <cstdio>
#include <cstring>
#include "probe.hpp"
#include "probe_shbin.h"

namespace p=ae::probe;
int main(){
    gfxInitDefault();
    consoleInit(GFX_BOTTOM,nullptr);
    if(!C3D_Init(C3D_DEFAULT_CMDBUF_SIZE)){gfxExit();return 1;}
    auto* target=C3D_RenderTargetCreate(240,400,GPU_RB_RGBA8,GPU_RB_DEPTH24_STENCIL8);
    auto* binary=DVLB_ParseFile(reinterpret_cast<u32*>(const_cast<u8*>(probe_shbin)),probe_shbin_size);
    auto* vbo=linearAlloc(p::capacity*sizeof(p::Vertex));
    if(!target||!binary||!vbo){
        if(vbo)linearFree(vbo);
        if(binary)DVLB_Free(binary);
        C3D_Fini();gfxExit();return 2;
    }
    C3D_RenderTargetSetOutput(target,GFX_TOP,GFX_LEFT,
        GX_TRANSFER_FLIP_VERT(0)|GX_TRANSFER_OUT_TILED(0)|GX_TRANSFER_RAW_COPY(0)|
        GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGBA8)|GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB8)|GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_NO));
    shaderProgram_s shader{};shaderProgramInit(&shader);shaderProgramSetVsh(&shader,&binary->DVLE[0]);
    C3D_BindProgram(&shader);
    const int proj=shaderInstanceGetUniformLocation(shader.vertexShader,"proj");
    if(proj<0){C3D_Fini();shaderProgramFree(&shader);DVLB_Free(binary);linearFree(vbo);gfxExit();return 3;}
    auto* a=C3D_GetAttrInfo();AttrInfo_Init(a);AttrInfo_AddLoader(a,0,GPU_FLOAT,3);AttrInfo_AddLoader(a,1,GPU_FLOAT,4);
    auto* b=C3D_GetBufInfo();BufInfo_Init(b);BufInfo_Add(b,vbo,sizeof(p::Vertex),2,0x10);
    C3D_Mtx projection;Mtx_PerspTilt(&projection,C3D_AngleFromDegrees(p::fov),C3D_AspectRatioTop,p::near_plane,p::far_plane,false);
    auto* env=C3D_GetTexEnv(0);C3D_TexEnvInit(env);C3D_TexEnvSrc(env,C3D_Both,GPU_PRIMARY_COLOR,GPU_PRIMARY_COLOR,GPU_PRIMARY_COLOR);C3D_TexEnvFunc(env,C3D_Both,GPU_REPLACE);
    C3D_CullFace(GPU_CULL_NONE);C3D_DepthTest(true,GPU_GREATER,GPU_WRITE_ALL);
    p::Pose pose;static p::Mesh mesh;
    std::printf("3D HARDWARE PROBE v0.2\nSynthetic fixture - no game assets\n\nD-pad: camera / arm height\nL/R: arm left/right\nB: reset; START: exit\n\n");
    auto last=osGetTime(),sample=last;unsigned frames=0;
    while(aptMainLoop()){
        hidScanInput();const u32 k=hidKeysHeld();if(hidKeysDown()&KEY_START)break;
        const auto now=osGetTime();const auto delta=now>=last?now-last:0;last=now;
        p::update(pose,{int(bool(k&KEY_RIGHT))-int(bool(k&KEY_LEFT)),int(bool(k&KEY_R))-int(bool(k&KEY_L)),int(bool(k&KEY_UP))-int(bool(k&KEY_DOWN)),bool(hidKeysDown()&KEY_B)},delta*.001f);
        if(!C3D_FrameBegin(C3D_FRAME_SYNCDRAW))continue;
        p::build(mesh,pose);std::memcpy(vbo,mesh.vertices.data(),mesh.count*sizeof(p::Vertex));
        GSPGPU_FlushDataCache(vbo,mesh.count*sizeof(p::Vertex));
        C3D_RenderTargetClear(target,C3D_CLEAR_ALL,0x10181fff,0);C3D_FrameDrawOn(target);
        C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,proj,&projection);
        C3D_DrawArrays(GPU_TRIANGLES,0,mesh.count);C3D_FrameEnd(0);++frames;
        if(now>=sample+1000){std::printf("\x1b[9;1H%3u.%u FPS | %3u triangles   ",unsigned(frames*1000ull/(now-sample)),unsigned(frames*10000ull/(now-sample)%10),unsigned(mesh.count/3));frames=0;sample=now;}
    }
    C3D_Fini();shaderProgramFree(&shader);DVLB_Free(binary);linearFree(vbo);gfxExit();return 0;
}


#pragma once
#include <3ds.h>
#include <tremor/ivorbisfile.h>
#include <cstdio>
#include <cstring>

// Diagnostic mono track, 22050 Hz. Three preallocated PCM buffers (~12 KiB).
class Audio {
    static constexpr int n=3, samples=2048, bytes=samples*2, rate=22050;
    OggVorbis_File vf_{}; ndspWaveBuf buffers_[n]{};
    unsigned char* pcm_=nullptr;
    bool initialized_=false, opened_=false, eof_=false;
public:
    bool init(){
        if(R_FAILED(ndspInit())) return false;
        pcm_=static_cast<unsigned char*>(linearAlloc(n*bytes));
        if(!pcm_){ndspExit();return false;}
        initialized_=true; ndspSetOutputMode(NDSP_OUTPUT_STEREO); return true;
    }
    bool active() const { return opened_; }
    bool open(const char* path){
        stop(); if(!initialized_) return false;
        auto* f=std::fopen(path,"rb"); if(!f) return false;
        if(ov_open(f,&vf_,nullptr,0)<0){std::fclose(f);return false;}
        opened_=true;
        // No chained files: the stream cannot change channel count / sample rate mid-track.
        auto* info=ov_info(&vf_,0);
        if(ov_streams(&vf_)!=1 || !info || info->channels!=1 || info->rate!=rate){stop();return false;}
        ndspChnReset(0); ndspChnSetInterp(0,NDSP_INTERP_LINEAR);
        ndspChnSetRate(0,rate); ndspChnSetFormat(0,NDSP_FORMAT_MONO_PCM16);
        float mix[12]={1.f,1.f}; ndspChnSetMix(0,mix);
        for(int i=0;i<n;++i){buffers_[i]={}; buffers_[i].data_vaddr=pcm_+i*bytes;}
        pump(); return opened_;
    }
    void pump(){
        if(!opened_)return;
        for(int i=0;i<n && !eof_;++i){
            auto& w=buffers_[i];
            if(w.status!=NDSP_WBUF_FREE && w.status!=NDSP_WBUF_DONE)continue;
            int filled=0,section=0;
            while(filled<bytes){
                long got=ov_read(&vf_,reinterpret_cast<char*>(pcm_+i*bytes+filled),bytes-filled,&section);
                if(got<=0){eof_=true;break;} filled+=static_cast<int>(got);
            }
            if(filled>0){w.nsamples=filled/2; DSP_FlushDataCache(pcm_+i*bytes,filled); ndspChnWaveBufAdd(0,&w);}
        }
    }
    void pause(bool p){if(opened_)ndspChnSetPaused(0,p);}
    void stop(){
        if(initialized_){ndspChnReset(0);}
        if(opened_){ov_clear(&vf_);opened_=false;}
        eof_=false;
    }
    void shutdown(){
        stop(); if(initialized_){ndspExit();linearFree(pcm_);initialized_=false;pcm_=nullptr;}
    }
};

#ifndef GH_NATIVE_STAGE_TIMING_H
#define GH_NATIVE_STAGE_TIMING_H
#include <windows.h>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>

// Opt-in main-thread wall-clock observation. No GPU timestamp/query or wait.
struct NativeStageTiming {
    enum Stage {Poll,Host,Build,Present,MoviePresent,Wait,WorldSubmit,WorldReadback,UiFlush,EffectReadback,OrderedReadback,Count};
    using Clock=std::chrono::steady_clock;
    struct Total {uint64_t calls=0;double ms=0,max_ms=0;};
    bool enabled=false,active=false;
    uint64_t loops=0,first_tick=0,last_tick=0,first_scene=0,last_scene=0;
    unsigned room=0,state=0,phase=0;
    double wall_ms=0,cpu_start=0;
    Total total[Count]={};
    NativeStageTiming(){const char*v=std::getenv("GODHAND_TRACE_STAGE_TIMING");enabled=v&&std::strcmp(v,"1")==0;}
    ~NativeStageTiming(){flush("exit");}
    static double thread_cpu_ms(){FILETIME a,b,k,u;if(!GetThreadTimes(GetCurrentThread(),&a,&b,&k,&u))return -1;
        ULARGE_INTEGER kernel,user;kernel.LowPart=k.dwLowDateTime;kernel.HighPart=k.dwHighDateTime;
        user.LowPart=u.dwLowDateTime;user.HighPart=u.dwHighDateTime;return double(kernel.QuadPart+user.QuadPart)/10000.;}
    static double elapsed(Clock::time_point start){return std::chrono::duration<double,std::milli>(Clock::now()-start).count();}
    void add(Stage s,double ms){auto&t=total[s];++t.calls;t.ms+=ms;if(ms>t.max_ms)t.max_ms=ms;}
    void flush(const char*reason){if(!enabled||!active||!loops)return;
        const double cpu_end=thread_cpu_ms();
        std::fprintf(stderr,"NATIVE_STAGE_TIMING {\"pid\":%lu,\"reason\":\"%s\",\"room\":%u,\"state\":%u,\"phase\":%u,"
            "\"loops\":%llu,\"first_tick\":%llu,\"last_tick\":%llu,\"first_scene\":%llu,\"last_scene\":%llu,"
            "\"loop_wall_ms\":%.6f,\"main_thread_cpu_ms\":%.6f,\"gpu_ms\":null,\"host_includes_movie_present\":true,"
            "\"frame_build_includes\":[\"world_submit\",\"world_readback\",\"ui_flush\"],\"ui_flush_includes_ordered_marker_draws\":true,\"readback_includes\":{\"effect_readback\":\"world_submit\",\"ordered_readback\":\"ui_flush\"},\"stages\":{",
            (unsigned long)GetCurrentProcessId(),reason,room,state,phase,(unsigned long long)loops,
            (unsigned long long)first_tick,(unsigned long long)last_tick,(unsigned long long)first_scene,
            (unsigned long long)last_scene,wall_ms,cpu_start<0||cpu_end<0?-1:cpu_end-cpu_start);
        const char*names[Count]={"poll","host_tick","frame_build","present","movie_present","frame_wait","world_submit","world_readback","ui_flush","effect_readback","ordered_readback"};
        for(unsigned i=0;i<Count;++i)std::fprintf(stderr,"%s\"%s\":{\"calls\":%llu,\"wall_ms\":%.6f,\"max_wall_ms\":%.6f}",
            i?",":"",names[i],(unsigned long long)total[i].calls,total[i].ms,total[i].max_ms);
        std::fprintf(stderr,"}}\n");active=false;loops=0;wall_ms=0;for(auto&t:total)t=Total{};
    }
    struct Scope {NativeStageTiming&t;Stage stage;Clock::time_point start{};
        Scope(NativeStageTiming&timing,Stage s):t(timing),stage(s){if(t.enabled)start=Clock::now();}
        ~Scope(){if(t.enabled&&t.active)t.add(stage,elapsed(start));}};
    template<class F> auto measure(Stage stage,F call)->decltype(call()) {Scope scope(*this,stage);return call();}
    struct Loop {NativeStageTiming&t;const uint64_t&tick;const uint64_t&scene;Clock::time_point start{};
        Loop(NativeStageTiming&timing,const uint64_t&tick_,const uint64_t&scene_,unsigned r,unsigned s,unsigned p)
            :t(timing),tick(tick_),scene(scene_){if(!t.enabled)return;
            if(t.active&&(t.room!=r||t.state!=s||t.phase!=p))t.flush("context");
            if(!t.active){t.active=true;t.room=r;t.state=s;t.phase=p;t.first_tick=tick;t.first_scene=scene;t.cpu_start=thread_cpu_ms();}
            start=Clock::now();}
        ~Loop(){if(!t.enabled)return;t.wall_ms+=elapsed(start);++t.loops;t.last_tick=tick;t.last_scene=scene;
            if(t.loops==30)t.flush("window");}};
};
#endif

#include "../../src/platform/native_stage_timing.h"
int main(){
    NativeStageTiming timing;
    const bool expected=std::getenv("GODHAND_TRACE_STAGE_TIMING")&&
        std::strcmp(std::getenv("GODHAND_TRACE_STAGE_TIMING"),"1")==0;
    if(timing.enabled!=expected)return 1;
    uint64_t tick=0,scene=0;
    for(unsigned i=0;i<31;++i){
        NativeStageTiming::Loop loop(timing,tick,scene,256,4,0);
        if(timing.measure(NativeStageTiming::Host,[]{return 42;})!=42)return 2;
        {NativeStageTiming::Scope build(timing,NativeStageTiming::Build);
            timing.measure(NativeStageTiming::WorldSubmit,[&]{
                return timing.measure(NativeStageTiming::EffectReadback,[]{return 0;});});
            timing.measure(NativeStageTiming::WorldReadback,[]{return 0;});
            timing.measure(NativeStageTiming::UiFlush,[&]{
                return timing.measure(NativeStageTiming::OrderedReadback,[]{return 0;});});}
        ++tick;++scene;
    }
    {NativeStageTiming::Loop loop(timing,tick,scene,257,4,0);++tick;}
    timing.flush("test-end");
    if(timing.active)return 3;
    return 0;
}

#ifndef GH_STARTUP_QA_RAW_PAD_TAPE_H
#define GH_STARTUP_QA_RAW_PAD_TAPE_H
#include "startup_host.h"
#include <cstdio>
#include <cstring>
#include <vector>
/* QA-only tick-indexed physical samples, identical to the original D3D tape. */
static bool qa_load_tick_pad_tape(const char *path,std::vector<gh_native_gamepad_sample> &samples)
{
    FILE *file=std::fopen(path,"rb");if(!file)return false;
    unsigned long long tick=0;unsigned buttons=0,left=0,right=0,connected=0;
    int lx=0,ly=0,rx=0,ry=0,parsed=0;bool valid=true;
    while((parsed=std::fscanf(file,"%llu %u %d %d %d %d %u %u %u",
        &tick,&buttons,&lx,&ly,&rx,&ry,&left,&right,&connected))==9){
        if(tick!=samples.size()||tick>=100000||buttons>UINT16_MAX||
           lx<INT16_MIN||lx>INT16_MAX||ly<INT16_MIN||ly>INT16_MAX||
           rx<INT16_MIN||rx>INT16_MAX||ry<INT16_MIN||ry>INT16_MAX||
           left>UINT8_MAX||right>UINT8_MAX||connected>1){valid=false;break;}
        samples.push_back({uint16_t(buttons),int16_t(lx),int16_t(ly),int16_t(rx),int16_t(ry),
            uint8_t(left),uint8_t(right),uint8_t(connected)});
    }
    valid=valid&&parsed==EOF&&!std::ferror(file)&&!samples.empty();
    return std::fclose(file)==0&&valid;
}
static inline void qa_trace_raw_pad(uint64_t tick,const gh_native_gamepad_sample &pad)
{
    std::fprintf(stderr,"QA_R200_APPLIED %llu %u %d %d %d %d %u %u %u\n",
        (unsigned long long)tick,(unsigned)pad.buttons,(int)pad.left_x,(int)pad.left_y,
        (int)pad.right_x,(int)pad.right_y,(unsigned)pad.left_trigger,
        (unsigned)pad.right_trigger,(unsigned)pad.connected);
}
/* Packet serials are simulation observations, never called GPU presentations. */
static void qa_trace_native_state(const gh_startup_host *host,const gh_startup_snapshot &s,
    const gh_native_input_snapshot &i)
{
    uint32_t xyz[3];std::memcpy(xyz,s.player_world_position,sizeof(xyz));
    std::fprintf(stderr,"QA_NATIVE_STATE {\"tick\":%llu,\"phase\":%u,\"room\":%u,"
        "\"state\":%u,\"scene\":%llu,\"frontier\":\"%08X\",\"rng\":[%u,%u],"
        "\"player\":[%u,%llu,%u,%u,%u,%u],\"xyz\":[%u,%u,%u],"
        "\"title\":[%u,%u,%u,%u,%u,%u],\"card\":[%u,%u,%u,%u,%u],"
        "\"input\":[%u,%u,%u,%u,%d,%d,%d,%d]}\n",
        (unsigned long long)s.ticks,(unsigned)s.phase,(unsigned)s.current_room,
        (unsigned)s.game_state,(unsigned long long)s.scene_frame_serial,s.unavailable_entry,
        s.gameplay_random_index,s.gameplay_random_block_word,s.player_hp,
        (unsigned long long)s.player_updates_completed,s.player_state_entry,
        (unsigned)s.player_state[0],(unsigned)s.player_state[1],(unsigned)s.player_state[2],
        xyz[0],xyz[1],xyz[2],(unsigned)s.title_live,(unsigned)s.title_mode,
        (unsigned)s.title_phase,(unsigned)s.title_subphase,s.title_timer,s.title_game_selection,
        s.mc_phase,s.mc_subphase,(unsigned)s.mc_load_mode,(unsigned)s.mc_load_phase,s.mc_present_mask,
        i.raw_held,i.raw_pressed,i.raw_released,(unsigned)i.analog_valid,
        i.analog.axes[0],i.analog.axes[1],i.analog.axes[2],i.analog.axes[3]);
    gh_qa_r101_resources resources={};
    if(gh_startup_host_qa_r101_resources(host,&resources))
        std::fprintf(stderr,"QA_R101_RESOURCES {\"tick\":%llu,\"key_cards\":%d}\n",
            (unsigned long long)s.ticks,resources.key_cards);
}
#endif

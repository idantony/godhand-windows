#ifndef GH_STARTUP_QA_GAME_OVER_H
#define GH_STARTUP_QA_GAME_OVER_H

#include "startup_host.h"

struct QAGameOverRetryProbe {
    enum class Capture { none, menu, reloaded };
    bool enabled=false,confirm_edge=false;
    uint16_t room=0,player_hp=0;
    uint32_t continues_before=0,continues_after=0;
    uint64_t menu_scene=0,menu_epoch=0,press_tick=0,continue_tick=0,handoff_tick=0;
    uint64_t first_reloaded_scene=0,reloaded_scene=0,reloaded_epoch=0;

    static bool death_pose(const gh_startup_snapshot &s)
    {
        // 120D98 raises Work+584 bit 3 without switching PL00 to class 2.
        // The host must still observe an active Retry row and zero HP.
        return s.player_state[0] == 2 ||
               (s.player_state[0] == 1 && s.player_state[1] == 0x1b && s.player_state[2] == 1 &&
                !s.player_state[3]) ||
               // R700 sink action 1162C0 sets HP to zero and raises the same
               // Work flag in step 5. Step 6 is the separate escape path.
               (s.current_room == 0x700 && s.player_state_entry == 0x1162c0 && !s.player_state[0] &&
                s.player_state[1] == 0x37 && s.player_state[2] == 5 && !s.player_state[3]);
    }

    Capture presented(const gh_startup_snapshot &s,gh_qa_game_over_state game_over,bool visible)
    {
        if(!enabled||s.phase!=GH_HOST_RUNNING||s.game_state!=4||!s.scene_frame_ready||
           !s.scene_frame_serial)return Capture::none;
        // The host checks the active cockpit, its menu phase and the selected
        // Retry row. Record the actual room for the later same-room handoff.
        if(!menu_scene&&game_over.retry_ready&&s.player_pose_ready&&
           !s.player_hp&&death_pose(s)){
            room=s.current_room;
            menu_scene=s.scene_frame_serial;
            menu_epoch=s.ui_resource_epoch;
            continues_before=game_over.continue_count;
            return Capture::menu;
        }
        if(!handoff_tick||reloaded_scene||s.current_room!=room||
           s.scene_frame_serial<=menu_scene||s.ui_resource_epoch<=menu_epoch||
           !s.player_pose_ready||!s.player_hp)return Capture::none;
        if(!first_reloaded_scene)first_reloaded_scene=s.scene_frame_serial;
        if(!visible)return Capture::none;
        reloaded_scene=s.scene_frame_serial;
        reloaded_epoch=s.ui_resource_epoch;
        player_hp=s.player_hp;
        return Capture::reloaded;
    }

    bool wants_confirm(const gh_startup_snapshot &s,gh_qa_game_over_state game_over) const
    {
        return menu_scene&&!press_tick&&game_over.retry_ready&&s.phase==GH_HOST_RUNNING&&
            s.game_state==4&&s.scene_frame_ready&&s.player_pose_ready&&!s.player_hp&&death_pose(s)&&
            s.current_room==room&&s.scene_frame_serial==menu_scene&&s.ui_resource_epoch==menu_epoch;
    }

    void record_confirm(uint64_t tick,const gh_native_input_snapshot &input)
    {
        press_tick=tick;
        confirm_edge=(input.raw_pressed&0x40u)&&(input.pressed&0x10000000u);
    }

    void observe(const gh_startup_snapshot &s,gh_qa_game_over_state game_over)
    {
        if(!confirm_edge||s.ticks<=press_tick)return;
        if(!continue_tick&&game_over.continue_count==continues_before+1u){
            continue_tick=s.ticks;
            continues_after=game_over.continue_count;
        }
        if(!handoff_tick&&continue_tick&&s.game_state==5&&s.current_room==room&&s.next_room==room)
            handoff_tick=s.ticks;
    }
};
#endif

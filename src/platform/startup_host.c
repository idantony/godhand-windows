#include "../core/qa_cpu_actor_timing.h"
#include "../core/game_player_door_probe.h"
#include "arena_default.h"
#include "../assets/elf_file_span.h"
#include "soft_reset_lifecycle.h"
#include "soft_reset_disc.h"
#include "native_media_observation.h"
/* Native integration of recovered0030D358, not an emulator or new game loop.
 * Actual control-flow evidence: startup-task-evidence.json and ghidra-startup.json.
 * Host policies/timing substitutions: startup-host-verification.json. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "../core/game_camera.h"
#include "../core/game_camera_projection.h"
#include "startup_host.h"
#ifdef GH_NATIVE_STARTUP_QA
#include <fenv.h>
#include <errno.h>
#include "startup_qa_title_audio_hold.h"
#include "startup_qa_sound_exit_tape.h"
#endif
#include "../core/dvd_jobs.h"
#include "../core/game_gate.h"
#include "../core/game_init.h"
#include "../core/game_stage.h"
#include "../core/room_save_reset.h"
#include "../core/game_children.h"
#include "../core/frame_state.h"
#include "../core/frame_system_words.h"
#include "../core/sound_scene_tick.h"
#include "../core/game_event.h"
#include "../core/display_state.h"
#include "../core/game_scene_aux.h"
#include "../core/game_effects_frame.h"
#include "../core/game_camera_projection.h"
#include "../core/game_camera_follow.h"
#include "../core/game_camera_envelope.h"
#include "../core/game_math_globals.h"
#include "../core/game_event_environment.h"
#include "../core/game_event_start.h"
#include "../core/game_event_clear.h"
#include "../core/game_event_create.h"
#include "../core/game_event_data_prefix.h"
#include "../core/game_event_timing.h"
#include "../core/game_event_actor_create.h"
#include "../core/game_event_actor_play.h"
#include "../core/game_event_env_frame.h"
#include "../core/game_event_effect_play.h"
#include "../core/game_event_light_filter.h"
#include "../core/game_event_additional_light.h"
#include "../core/game_event_side_play.h"
#include "../core/game_event_se_playback.h"
#include "../core/game_event_wait_vib.h"
#include "../core/game_scene_message_create.h"
#include "../core/game_motion_camera.h"
#include "../core/game_event_play_env.h"
#include "../core/game_event_quit.h"
#include "../core/game_event_release_stage.h"
#include "../core/game_scene_finish.h"
#include "../core/game_event_actor_release.h"
#include "../core/game_event_audio.h"
#include "../core/game_event_link.h"
#include "../core/game_hitarea_objects.h"
#include "../core/game_hitarea_frame.h"
#include "../core/game_hitarea_internal.h"
#include "../core/game_enemy_entry.h"
#include "../core/game_dynamic_corners.h"
#include "../core/enemy_se_banks.h"
#include "../core/game_object_sounds.h"
#include "../core/game_camera_shake.h"
#include "../core/game_object_step.h"
#include "../core/game_object_live_trans.h"
#include "../core/game_scene_visibility.h"
#include "../core/game_render_projection.h"
#include "../core/game_render_steps.h"
#include "../core/game_scene_at_step.h"
#include "../core/game_scene_post.h"
#include "../core/game_message_step.h"
#include "../core/sound_spatial_step.h"
#include "../core/game_scene_exit.h"
#include "../core/sound_scene_exit.h"
#include "../core/game_object_sound.h"
#include "../core/game_scene_exit_leaves.h"
#include "../core/game_world_light_step.h"
#include "../core/game_actor_light_globals.h"
#include "../core/game_effects_trans.h"
#include "../core/mc_control_flow.h"
#include "../core/mc_exit.h"
#include "../core/mc_save_control.h"
#include "../core/game_loaded_room.h"
#include "../core/movie_task.h"
#include "../rooms/r100_exit.h"
#include "game_services.h"
#ifdef GH_NATIVE_STARTUP_QA
#include "../rooms/r100_counter_task.h"
#include "../core/game_enemy_ems.h"
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct loaded_bundle {
    gh_r207_allocation allocation;
    size_t bytes;
    gh_bundle view;
    int opened;
} loaded_bundle;
struct gh_startup_host {
    gh_disc *disc;
    gh_heap *heap;gh_arena_default default_arena;
    gh_audio_registry *audio;
    gh_task_threads *threads;
    gh_task_record32 records[4];
    gh_task_manager manager;
    gh_dvd_jobs dvd;
    gh_boot_work work;
    gh_startup_task task;
    gh_startup_platform platform;
    loaded_bundle bundles[2];
    unsigned bundle_count;
    gh_font_state font;
    gh_menu_state menu;
    gh_id_state id,*id_global;
    gh_bundle_entry idd;
    gh_host_phase phase;
    gh_host_error error;
    int subsystem_error,startup_returned;
    uint32_t unavailable_entry;
    uint64_t ticks;
#ifdef GH_NATIVE_STARTUP_QA
    uint8_t qa_r105_exit_fixture;
    uint8_t qa_r100_roulette_observed;
    uint64_t qa_r100_roulette_signature;
    uint16_t qa_roulette_room;
    uint64_t qa_roulette_ui_epoch;
    uint8_t qa_r100_resources_observed;
    uint32_t qa_r100_resources_heat[6],qa_r100_resources_player_flags;
    uint32_t qa_r100_resources_state,qa_r100_resources_cooldown,qa_r100_resources_sequence;
#endif
    DWORD owner_thread;
    void *owner_fiber;
    unsigned next_tasks;
    gh_game_assets game_assets;
    gh_game_loop game_loop;
    gh_game_platform game_platform;
    gh_game_gate game_gate;
    gh_game_init_state game_init;
    unsigned char save_bytes[GH_CORE_SAVE_BYTES];
    float game_rate;
    int game_assets_loaded;
    gh_memory_card *card;
    gh_id_runtime *id_runtime;
    gh_mc_task_state mc;
    gh_mc_task_bindings mc_bindings;
    gh_packed_message_state mc_messages;
    int32_t mc_game_suspend;
    const char *frontier_module;
    gh_stage_case1 game_stage;
    gh_game_children *game_children;
    gh_mc_control_state mc_control;
    gh_mc_load_scan mc_load_scan;
    gh_mc_title_load mc_title_load;
    gh_mc_save_task_state mc_save_task;
    gh_mc_save_control mc_save;
    int mc_save_active;
    gh_scene_loaded_room loaded_room;
    gh_mc_load_menu_memory mc_load_menu;
    gh_mc_draw_consumer mc_draw;
    gh_host_render_reset render_warm_reset;void *render_warm_context;
    gh_host_display_field_sampler display_field_sampler;void *display_field_context;
    uint64_t display_field_samples;
    gh_object_static_emit world_emit;void *world_context;
    gh_shadow_emit shadow_emit;void *shadow_context;gh_shadow_templates shadow_templates;
    gh_actor_draw_emit actor_emit;void *actor_context;
    gh_effect_trans_emit effect_emit;void *effect_context;
    gh_scene_visibility *visibility;uint64_t visibility_epoch;uint8_t visibility_completed;
    gh_id_post_message mc_post;
    void *mc_draw_context,*mc_post_context;
    gh_startup_continuation continuation;
    char *iso_path,*ffmpeg_path;
    gh_host_mc_frame_begin mc_begin;
    void *mc_begin_context;
    uint64_t mc_ui_epoch,mc_frame_serial;
    int mc_frame_ready,mc_frame_pending,mc_slot;
    gh_mc_control_flow mc_flow;
    gh_mc_exit_state mc_exit;
    gh_audio_output *audio_output;
    gh_se_voice_engine *voices;
    gh_enemy_se_banks *enemy_banks;
    gh_sound_control sound_control;
    gh_movie_pool *movies;
    gh_movie_task movie_task;
    gh_video_status movie_video;
    gh_game_services *services;
    gh_frame_random frame_random;
    gh_screen_fade fade;
    uint8_t em_set_first_byte;
    gh_host_fade_consumer fade_consumer;
    void *fade_context;
    uint64_t fade_draw_serial;
    gh_bgm_requests *bgm;
    gh_sound_scene sound_scene;
    gh_game_event event;
    gh_game_event_config event_config;
    gh_event_start_state event_start;
    gh_event_clear_state event_clear;
    gh_event_module event_module;
    gh_event_resource event_resource;
    gh_event_link event_link;
    gh_event_module_release event_module_release;
    gh_event_create_state event_create;
    gh_event_data_prefix event_data;
    gh_event_timing event_timing;
    gh_event_actor_create event_actor_create;
    gh_event_actor_roster event_actor_roster;
    gh_event_actor_factory event_actor_rows[GH_EVENT_ACTOR_ROSTER_CAPACITY];
    gh_event_actor_extra event_actor_extra;
    gh_game_motion_camera event_camera;
    gh_event_actor_play event_actor_play;
    gh_actor_motion event_actor_motions[GH_EVENT_ACTOR_ROSTER_CAPACITY];
    gh_event_effect_play event_effect_play;
    gh_effect_create_call enemy_light_effect;
    gh_event_effect_quit event_effect_quit;
    gh_event_light_filter event_light_filter;
    gh_event_additional_light event_additional_light;
    gh_event_scr_light event_scr_light;
    gh_event_message_play event_message_play;
    gh_event_play_state event_play;
    gh_event_quit event_quit;
    gh_event_camera_quit event_camera_quit;
    gh_event_actor_release event_actor_release;
    gh_event_release_stage event_release;
    uint8_t event_release_module_unloaded;
    /* ONE recovered native 5CAE40 screen-state word. No restored reader
     * consumes its cold value; original Event release writes15 explicitly. */
    uint16_t screen_state_5cae40;
    gh_event_audio_channel1 event_audio;
    int event_link_relative;
    gh_display_state display;gh_screen_textures screen_textures;
    gh_host_display_initialize display_initialize;void *display_initialize_context;
    gh_game_scene_aux scene_aux;
    gh_r100_exit r100_exit;
    gh_event_reserve_work event_reserve;
    gh_game_effects_frame effects_frame;gh_effects_frame_globals effects_globals;
    gh_game_object_step object_step;
    gh_game_render_projection render_projection;
    gh_camera_follow camera_follow;gh_camera_envelope camera_envelope;
    gh_player_shared_vector player_shared_vector;
    gh_actor_light_globals actor_light_globals;
    gh_game_effects_trans effects_trans;
    gh_game_math_globals math_globals;
    gh_player_ground_globals player_ground_globals;
    gh_player_opacity_globals player_opacity_globals;
    gh_cloth_templates cloth_templates;
    gh_cloth_runtime_globals cloth_globals;
    gh_action_step_bindings action_bindings;
    gh_om_door_shared door_shared;
    gh_player_node_names player_node_names;gh_motion_ik_globals motion_ik_globals;
    gh_dynamic_corner_tables dynamic_corners;
    uint32_t player_hit_pause_words[2];
    uint8_t camera_update_stage;
    gh_render_draw_env draw_env;
    gh_r020_reference_profile title_reference;
    void *boot_reference;size_t boot_reference_bytes;int cockpit_frame_bound;
    gh_host_scene_ui_callbacks scene_ui;
    uint64_t scene_frame_serial;int scene_frame_pending,scene_frame_ready,scene_frame_open;
    gh_game_system_menu system_menu;
    gh_game_scene_exit scene_exit;
    gh_sound_scene_exit sound_exit;
    gh_sound_warm_start warm_sound;
    gh_peripheral_input peripheral_input;
    gh_soft_reset_disc soft_reset_archive;
    gh_soft_reset_arenas soft_reset_arenas;
    gh_soft_reset soft_reset;int soft_reset_active,soft_reset_sound_started;
    gh_reset_field_clock soft_reset_clock;
    unsigned warm_root_stage;
#ifdef GH_NATIVE_STARTUP_QA
    struct {
        int enabled;LARGE_INTEGER frequency;unsigned used;uint64_t dropped,clock_errors;
        struct {uint32_t address;uint64_t calls,completed;LONGLONG elapsed,maximum;} rows[128];
        unsigned actor_used,actor_depth;uint32_t current_scene;
        uint64_t actor_dropped,actor_clock_errors;
        LONGLONG actor_children,actor_root_elapsed;
        struct {uint32_t entry;uint64_t calls,completed;LONGLONG elapsed,self,maximum;} actors[128];
    } qa_scene_timing;
    gh_qa_actor_timing qa_actor_timing;int qa_actor_timing_enabled;
    gh_qa_title_audio_checkpoint qa_title_audio_hold;
    gh_qa_sound_exit_tape qa_sound_exit_tape;
#endif
    uint64_t observed_sound_exit_epoch;
    uint8_t factory_serial;int factory_serial_ready;
    uint8_t game_over_timeout_bank;
};
static int register_task(void *,uint32_t,int32_t);
static void startup_entry(void *,int32_t);
static void movie_entry(void *,int32_t);
static int movie_start(void *,int32_t,int32_t,int32_t *);
static int movie_status(void *,int32_t,int32_t *);
static int movie_stop(void *,int32_t);
static uint32_t scene_profile_clock(void *context)
{(void)context;return GetTickCount();} /*native diagnostic timing, never world/game ticks*/
static gh_id_error scene_game_over_sound(void *,unsigned,uint32_t *);
/* Fallback admits only the recovered default jump handler. Message,
 * scripted-region and all other callbacks retain their existing routing. */
static gh_scene_at_status scene_default_jump_offer(void *context, const gh_scene_at_task_request *request,
                                                   uint32_t *frontier)
{
  if (!request || !frontier)
    return GH_AT_ARGUMENT;
  if (request->entry_address != 0x2c2078) {
    *frontier = 0x1f7858;
    return GH_AT_UNSUPPORTED;
  }
  return gh_game_services_r103_action_offer(context, request, frontier);
}

static gh_id_error scene_game_over_timeout(void *context,uint32_t *frontier)
{
 gh_startup_host *host=context;
 if(!host||!frontier||!host->services||!host->voices)return GH_ID_ARGUMENT;
 *frontier=0;
 if(!host->game_over_timeout_bank){
  uint8_t *field=(uint8_t *)&host->work+0x5d8;
  uint32_t flags;
  memcpy(&flags,field,4);
  flags|=0xf4020000u;
  memcpy(field,&flags,4);
  gh_game_services_clear_player_vibration_0031bd88(host->services);
 }
 while(host->game_over_timeout_bank<52){
  const gh_voice_status status=gh_se_voice_stop_bank_002cbc58(host->voices,host->game_over_timeout_bank,10);
  if(status){
   *frontier=gh_se_voice_frontier(host->voices);
   if(!*frontier)*frontier=0x2cbc58;
   return GH_ID_UNSUPPORTED;
  }
  host->game_over_timeout_bank++;
 }
 host->game_over_timeout_bank=0;
 return GH_ID_OK;
}

static gh_id_error scene_game_over_retry(void *context,uint32_t *frontier)
{
 gh_startup_host *h=context;
 if(!h||h->game_loop.work!=&h->work||h->game_loop.game_state[0]!=4||!(h->work.flags&8)){
  if(frontier)*frontier=0x2be980;
  return GH_ID_ARGUMENT;
 }
 h->game_loop.game_state[0]=5;
 memset(h->game_loop.game_state+1,0,3);
 h->work.flags|=0x04000000u;
 h->work.flags598|=0x40u;
 h->work.flags&=~8u;
 return GH_ID_OK;
}
/* Original14137C's ordinary No route reuses the loaded RoomJmpTbl and
 * canonical Main5 exit. It must not take Retry's04000000 checkpoint arm. */
static gh_id_error scene_game_over_return_title(void *context,uint32_t *frontier)
{
 gh_startup_host *h=context;
 if(!h||h->game_loop.work!=&h->work||h->game_loop.game_state[0]!=4||!(h->work.flags&8)){
  if(frontier)*frontier=0x2be980;return GH_ID_ARGUMENT;
 }
 uint32_t save_flags;memcpy(&save_flags,h->save_bytes+0x14,4);
 if(save_flags&0x04000000u){if(frontier)*frontier=0x2be998;return GH_ID_UNSUPPORTED;}
 if(!h->game_assets_loaded||!h->game_assets.room_jump.pointer){
  if(frontier)*frontier=0x2be998;return GH_ID_ARGUMENT;
 }
 float position[3],yaw;
 if(gh_game_room_jump_set_next_pose_002be998(&h->work,h->game_assets.room_jump.pointer,
     h->game_assets.room_jump_size,0x20,0,position,&yaw)){
  if(frontier)*frontier=0x2be998;return GH_ID_UNSUPPORTED;
 }
 /* The existing pose helper leaves2BEA88/94's pending-room tail to callers. */
 uint8_t *work=(uint8_t *)&h->work;const uint16_t next=0x20;
 memcpy(work+0x5b4,&next,2);work[0x5ba]=0;
 h->game_loop.game_state[0]=5;memset(h->game_loop.game_state+1,0,3);
 h->work.flags598|=0x40u;h->work.flags&=~8u;
 if(frontier)*frontier=0;return GH_ID_OK;
}
static gh_id_error scene_game_over_fade(void *context,uint32_t *frontier)
{
 gh_startup_host *h=context;
 uint32_t shift,flags;
 memcpy(&shift,(const uint8_t *)&h->work+0x564,4);
 memcpy(&flags,(const uint8_t *)&h->work+0x5e0,4);
 const gh_screen_fade_context c={h->display.screen_width,h->display.gs_y_origin,shift,flags};
 if(gh_screen_fade_start_00307208(&h->fade,&c,0,10,0,0xff000000u,0xff000000u,1)){
  if(frontier)*frontier=0x307208;
  return GH_ID_UNSUPPORTED;
 }
 return GH_ID_OK;
}

static gh_r020_status scene_program_se(void *context,unsigned bank,unsigned program,uint32_t *frontier)
{
    gh_startup_host *h=context;gh_game_services_scene_view scene;uint32_t handle=0;
    if(bank>INT16_MAX||program>INT16_MAX||!h->voices||gh_game_services_get_scene_view(h->services,&scene))return GH_R020_ARGUMENT;
    gh_voice_status e=gh_se_voice_bind_origin_seh(h->voices,scene.sound_scene->seh.bytes,scene.sound_scene->seh.size);
    if(!e)e=gh_se_voice_request_origin(h->voices,(int16_t)bank,(int16_t)program,-1,-1,0,0,&handle);
    if(e){if(frontier)*frontier=gh_se_voice_frontier(h->voices);return GH_R020_UNSUPPORTED;}
    return GH_R020_OK;
}
static gh_id_error scene_game_over_sound(void *context,unsigned program,uint32_t *frontier)
{
 return scene_program_se(context,0,program,frontier)==GH_R020_OK?GH_ID_OK:GH_ID_UNSUPPORTED;
}
static gh_id_error scene_cockpit_rank_sound(void *context,unsigned program,uint32_t *frontier)
{
    gh_startup_host *h=context;
    gh_game_services_scene_view scene;
    uint32_t handle=0;
    if(!h->voices||gh_game_services_get_scene_view(h->services,&scene))return GH_ID_ARGUMENT;
    gh_voice_status status=gh_se_voice_bind_origin_seh(h->voices,scene.sound_scene->seh.bytes,scene.sound_scene->seh.size);
    if(!status)status=gh_se_voice_request_rank_origin(h->voices,program,&h->game_init.random,&handle);
    if(!status)return GH_ID_OK;
    *frontier=gh_se_voice_frontier(h->voices);
    return GH_ID_UNSUPPORTED;
}
static gh_r020_status scene_logo_se(void *context,uint32_t *frontier)
{return scene_program_se(context,0,0x2d,frontier);}
static gh_screen_fade_context host_fade_context(const gh_startup_host *h)
{
    gh_screen_fade_context context={h->display.screen_width,h->display.gs_y_origin,0,0};
    memcpy(&context.frame_shift,(const uint8_t*)&h->work+0x564,4);
    memcpy(&context.input_mask_5e0,(const uint8_t*)&h->work+0x5e0,4);
    return context;
}
static gh_child_status scene_save_map_sound(void *context,uint16_t program,uint32_t *frontier)
{
    return scene_program_se(context,0,program,frontier)==GH_R020_OK?GH_CHILD_OK:GH_CHILD_UNSUPPORTED;
}
static gh_save_map_bindings scene_save_map_bindings(gh_startup_host *h,const gh_game_services_scene_view *s)
{
    return (gh_save_map_bindings){.work=&h->work,.player=s->title_player,.cursor=&h->scene_aux,
        .save=s->root->save,.dvd=&h->dvd,.subscreen_heap=h->heap,.manager=h->id_global,
        .id_runtime=h->id_runtime,.font=&h->font,.packed=s->root->packed,.language=s->root->language,
        .fade=&h->fade,.fade_context=host_fade_context(h),.sound=scene_save_map_sound,.sound_context=h,
        .cockpit=s->cockpit,.heat=h->game_init.heat,.boot_elf=h->boot_reference,
        .boot_elf_bytes=h->boot_reference_bytes,.stage=&h->game_stage,
        .world_ticks=&h->game_init.world_time,
        .stage_ticks=s->prepare ? &s->prepare->global_0061a994 : NULL,
        .scenario_room_override=s->scenario_bytes && s->scenario_bytes_size>0x14 ?
                                s->scenario_bytes+0x14 : NULL};
}
static gh_door_status scene_save_map_scenario_end(void *context,uint32_t address,uint32_t *frontier)
{
    gh_startup_host *h=context;
    gh_game_services_scene_view s;
    if(address!=0x2c3858||gh_game_services_get_scene_view(h->services,&s))return GH_DOOR_ARGUMENT;
    const gh_game_scene_exit_bindings bindings={.scenario={s.scenario_bytes,s.scenario_bytes_size,s.scenario},
        .scenario_threads=s.scenario_threads,.scenario_exit_ec=s.scenario_exit};
    const gh_scene_exit_status status=gh_game_scene_scenario_stop_002c3858(&h->scene_exit,&bindings);
    if(status&&frontier)*frontier=h->scene_exit.frontier;
    return status?GH_DOOR_CALLEE:GH_DOOR_OK;
}
static gh_door_status scene_door_player_aux(void *context,uint32_t address,uint32_t *frontier)
{
    gh_startup_host *h=context;
    gh_game_services_scene_view scene;
    size_t offset;
    if(frontier)*frontier=address;
    if(address==0x12ac60)offset=0x698;
    else if(address==0x12b9f0)offset=0x6a0;
    else return GH_DOOR_UNSUPPORTED;
    if(gh_game_services_get_scene_view(h->services,&scene))return GH_DOOR_ARGUMENT;
    const gh_game_title_player *player=scene.title_player;
    if(!player||!player->ready||!player->view.bytes||player->view.size<offset+4)return GH_DOOR_UNSUPPORTED;
    uint32_t token;
    memcpy(&token,player->view.bytes+offset,sizeof(token));
    if(token)return GH_DOOR_UNSUPPORTED;
    /* The two original leaves return immediately when their owner is absent. */
    if(frontier)*frontier=0;
    return GH_DOOR_OK;
}
static gh_door_status scene_door_same_room(void *context,const gh_game_door *door,
    uint32_t address,uint32_t *frontier)
{
    gh_startup_host *host=context;
    return gh_game_services_same_room_door_step(host->services,door,address,frontier);
}
static gh_game_door_bindings scene_door_bindings(gh_startup_host *h,const gh_game_services_scene_view *s)
{
    gh_game_door_bindings b={.work=&h->work,.loop=&h->game_loop,
        .scenario={s->scenario_bytes,s->scenario_bytes_size,s->scenario},.messages=s->scene_ui,
        .prepare=s->prepare,.player=s->title_player,.scene_step=s->step,.fade=&h->fade,.display=&h->display,
        .external=scene_door_player_aux,.context=h,
        /* Game services validate the live room, jump and target at both door phases. */
        .same_room=scene_door_same_room};
    return b;
}
static gh_checkpoint_bindings scene_checkpoint_bindings(gh_startup_host *h,
    const gh_game_services_scene_view *s)
{
    return (gh_checkpoint_bindings){
        .work=&h->work,.save=s->root->save,.prepare=s->prepare,.init=&h->game_init,
        .player=&s->title_player->view,.destination=h->game_stage.work_area,
        .destination_size=sizeof(h->game_stage.work_area)
    };
}
static gh_door_status scene_request_indexed_jump(void *context,const gh_bundle_entry *jump,
    uint8_t index,uint8_t kind,uint32_t flags,uint32_t *frontier)
{
    gh_startup_host *h=context;gh_game_services_scene_view s;
    if(gh_game_services_get_scene_view(h->services,&s))return GH_DOOR_ARGUMENT;
    const gh_game_door_bindings b=scene_door_bindings(h,&s);
    const gh_door_status e=gh_game_door_request_jump_002004c8(s.door,&b,jump,index,kind,flags,0);
    if(e&&frontier)*frontier=s.door->frontier;
    return e;
}
static gh_door_status scene_request_room_jump(void *context,uint16_t room,const float position[3],
    float yaw,uint8_t kind,uint32_t flags,uint8_t force,uint32_t *frontier)
{
    gh_startup_host *h=context;gh_game_services_scene_view s;
    if(gh_game_services_get_scene_view(h->services,&s))return GH_DOOR_ARGUMENT;
    const gh_game_door_bindings b=scene_door_bindings(h,&s);
    const gh_door_status e=gh_game_door_request_001ffeb8(s.door,&b,room,position,yaw,kind,flags,force);
    if(e&&frontier)*frontier=s.door->frontier;
    return e;
}
static gh_r020_status scene_begin_room_jump(void *context,const gh_r020_room_jump_request *request,uint32_t *frontier)
{
    if(!request)return GH_R020_ARGUMENT;
    const gh_door_status e=scene_request_room_jump(context,request->room,request->position,request->yaw,
        request->kind,request->flags,request->transition,frontier);
    return e?(e==GH_DOOR_UNSUPPORTED?GH_R020_UNSUPPORTED:GH_R020_ARGUMENT):GH_R020_OK;
}
static gh_r020_status scene_open_load(void *context,uint32_t *frontier)
{
    gh_startup_host *h=context;
    if(frontier)*frontier=0;
    if(!h)return GH_R020_ARGUMENT;
    return gh_scene_cursor_open_load_002bf268(&h->scene_aux,&h->work)?GH_R020_ARGUMENT:GH_R020_OK;
}
static gh_scene_aux_status scene_start_title_load(void *context);
static gh_scene_aux_status scene_start_save(void *context,int32_t mode);
static gh_r020_status scene_title_draw(void *context,const gh_id_base *base,const gh_id_draw_job *job,uint32_t *frontier)
{
    gh_startup_host *h=context;
    if(!h->scene_ui.draw){if(frontier)*frontier=job->consumer_address;return GH_R020_UNSUPPORTED;}
    gh_id_error e=h->scene_ui.draw(h->scene_ui.context,base,job,frontier);
    return e?(e==GH_ID_UNSUPPORTED?GH_R020_UNSUPPORTED:GH_R020_ID):GH_R020_OK;
}
static gh_id_error scene_cockpit_trans(void *context,gh_id_base *base,uint32_t *frontier)
{
    gh_startup_host *h=context;gh_id_draw_job jobs[640];size_t count=0;gh_id_frontier f={0};
    /*2AEA5C publishes the current room/language MSD at cMenu+4.
     *2AEAD0 selects that table for message1xxx. Borrow it only for this
     *frame; queued ID consumers finish before the scene releases sources. */
    base->room_messages = (gh_id_view){0};
    gh_game_services_scene_view room_text = {0};
    if (h->services && !gh_game_services_get_scene_view(h->services, &room_text) && room_text.scene_ui &&
        room_text.scene_ui->ready && room_text.scene_ui->root == &h->menu) {
      const gh_bundle_entry *bank = &room_text.scene_ui->room_data;
      base->room_messages = (gh_id_view){bank->bytes, bank->size, bank->offset};
    }
    gh_id_error e=gh_id_jobs_collect_visible(base,jobs,640,&count,&f);
    if(e){if(frontier)*frontier=f.address;return e;}
#ifdef GH_NATIVE_STARTUP_QA
    /* Bounded startup evidence for the four original left-HUD IDs. Integer
     * bit copies avoid evaluating floating values or changing game state. */
    if(base->resource_number==1){
        static unsigned samples[4];
        const int slot=base->id==0?0:base->id==12?1:base->id==1?2:base->id==20?3:-1;
        fenv_t hud_env;const int hud_errno=errno;
        if(slot>=0&&samples[slot]<3&&!fegetenv(&hud_env)){
            unsigned sample=samples[slot]++;
            fprintf(stderr,"QA_HUD_ID base%d room%u sample%u hide%u entries%u visible%zu\n",
                base->id,h->work.room,sample,(unsigned)base->hide,base->entry_count,count);
            if(!sample)for(unsigned j=0;j<base->entry_count&&j<64;++j){
                const gh_id_entry *entry=&base->entries[j];uint32_t x,y,sx,sy;
                memcpy(&x,&entry->draw_x,4);memcpy(&y,&entry->draw_y,4);
                memcpy(&sx,&entry->draw_scale_x,4);memcpy(&sy,&entry->draw_scale_y,4);
                fprintf(stderr,"QA_HUD_ENTRY base%d entry%u flags%08X color%08X xy%08X,%08X scale%08X,%08X parent%d kind%u texture%u bank%u depth%d\n",
                    base->id,j,entry->flags,entry->color,x,y,sx,sy,entry->parent_ref,
                    (unsigned)entry->kind,(unsigned)entry->b8a,(unsigned)entry->b8d,entry->h8e);
            }
            (void)fesetenv(&hud_env);
        }
        errno=hud_errno;
    }
#endif
    /* 2AEAD0 selects the MSD bank from the message operand. A resource
     * can also carry sprites and numbers that never touch this table. */
    int cursor_ready = 0;
    for(size_t i=0;i<count;++i){
      if (jobs[i].entry->kind == 2 && (jobs[i].entry->message >> 12) == 2 && base->packed.bytes) {
        if (!cursor_ready) {
          gh_bundle packed;
          gh_bundle_entry text;
          if (gh_bundle_open(base->packed.bytes, base->packed.size, &packed) ||
              gh_bundle_find(&packed, "MSD", 0, &text)) {
            if (frontier)
              *frontier = 0x2aead0;
            return GH_ID_UNSUPPORTED;
          }
          h->mc_messages.cursor = (gh_id_view){text.bytes, text.size, base->packed.offset + text.offset};
          cursor_ready = 1;
        }
        if (!h->scene_ui.draw_save_map || !h->mc_messages.initialized ||
            h->mc_messages.cursor.bytes == NULL) {
          if (frontier)
            *frontier = jobs[i].consumer_address;
          return GH_ID_UNSUPPORTED;
        }
        e = h->scene_ui.draw_save_map(h->scene_ui.context, base, &jobs[i], &h->mc_messages, 0, frontier);
      } else {
        if (!h->scene_ui.draw) {
          if (frontier)
            *frontier = jobs[i].consumer_address;
          return GH_ID_UNSUPPORTED;
        }
        e = h->scene_ui.draw(h->scene_ui.context, base, &jobs[i], frontier);
      }
        if(e)return e;
    }
    return GH_ID_OK;
}
static gh_child_status scene_menu_cover(void *,const gh_child_cover_quad *,int *,uint32_t *);
static gh_id_error scene_cockpit_order(void *context,uint32_t bank,uint32_t depth,uint32_t *frontier)
{
    gh_startup_host *h=context;
    if(!h->draw_env.ready||bank!=6||depth!=5)return GH_ID_ARGUMENT;
    gh_child_status e=gh_game_children_depth_clear_002c7850(scene_menu_cover,h,frontier);
    return e==GH_CHILD_OK?GH_ID_OK:e==GH_CHILD_MEMORY?GH_ID_MEMORY:
        e==GH_CHILD_UNSUPPORTED?GH_ID_UNSUPPORTED:GH_ID_ARGUMENT;
}
static gh_id_error scene_cockpit_fan(void *context,const gh_cockpit_fan *fan,uint32_t *frontier)
{
    gh_startup_host *h=context;
    if(!h->scene_ui.fan){if(frontier)*frontier=0x15c410;return GH_ID_UNSUPPORTED;}
    return h->scene_ui.fan(h->scene_ui.context,fan,frontier);
}
static gh_id_error scene_cockpit_radar(void *context,const gh_cockpit_radar_quad *quad,uint32_t *frontier)
{
    gh_startup_host *h=context;
    if(!h->scene_ui.radar){if(frontier)*frontier=0x15bcf0;return GH_ID_UNSUPPORTED;}
    return h->scene_ui.radar(h->scene_ui.context,quad,frontier);
}
static gh_child_status scene_menu_cover(void *context,const gh_child_cover_quad *quad,int *emitted,uint32_t *frontier)
{
    gh_startup_host *h=context;*emitted=0;
    if(!h->scene_ui.cover){if(frontier)*frontier=0x15b880;return GH_CHILD_UNSUPPORTED;}
    gh_id_error e=h->scene_ui.cover(h->scene_ui.context,quad,frontier);
    if(e)return e==GH_ID_MEMORY?GH_CHILD_MEMORY:e==GH_ID_UNSUPPORTED?GH_CHILD_UNSUPPORTED:GH_CHILD_ARGUMENT;
    *emitted=1;return GH_CHILD_OK;
}
static gh_child_status scene_save_map_trans(void *context,gh_id_base *base,uint16_t chapter_message,uint32_t *frontier)
{
    gh_startup_host *h=context;
    gh_cockpit_radar_quad route[2];
    size_t route_count=0;
    gh_child_status route_status=gh_game_children_save_map_route_quads(h->game_children,
        h->id_global,route,&route_count,frontier);
    if(route_status)return route_status;
    for(size_t i=0;i<route_count;++i){
        const gh_id_error error=scene_cockpit_radar(h,&route[i],frontier);
        if(error)return error==GH_ID_MEMORY?GH_CHILD_MEMORY:GH_CHILD_UNSUPPORTED;
    }
    gh_id_draw_job jobs[64];
    gh_id_frontier id_frontier={0};
    size_t count=0;
    const gh_id_error status=gh_id_jobs_collect_visible(base,jobs,64,&count,&id_frontier);
    if(status){if(frontier)*frontier=id_frontier.address?id_frontier.address:0x2aac28;return GH_CHILD_UNSUPPORTED;}
    for(size_t i=0;i<count;++i){
        if(!h->scene_ui.draw_save_map){if(frontier)*frontier=jobs[i].consumer_address;return GH_CHILD_UNSUPPORTED;}
        if(h->scene_ui.draw_save_map(h->scene_ui.context,base,&jobs[i],&h->mc_messages,chapter_message,frontier))
            return GH_CHILD_UNSUPPORTED;
    }
    return GH_CHILD_OK;
}
static gh_game_services_status scene_start_loading_menu(void *context,uint32_t *frontier)
{
    gh_startup_host *h=context;gh_game_services_scene_view s;
    if(gh_game_services_get_scene_view(h->services,&s))return GH_SERVICES_ARGUMENT;
    gh_system_menu_bindings b={.cockpit=s.cockpit,.runtime=h->id_runtime,.random=&h->game_init.random,
        .global_threads=h->threads,.enabled_3c2555=s.system_menu_enabled,
        .frame={.context=h,.trans=scene_cockpit_trans,.set_draw_order=scene_cockpit_order,
            .save={h->save_bytes,sizeof(h->save_bytes)},.fan=scene_cockpit_fan},
        .animation_profile={1,0},.binary32_reference=1};
    gh_system_menu_status e=gh_system_menu_start_002b65b0(&h->system_menu,&b);
    if(e&&frontier)*frontier=h->system_menu.frontier?h->system_menu.frontier:0x2b65b0;
    return !e?GH_SERVICES_OK:e==GH_SYSTEM_MENU_UNSUPPORTED?GH_SERVICES_FRONTIER:e==GH_SYSTEM_MENU_THREAD?GH_SERVICES_THREAD:GH_SERVICES_ASSET;
}
static gh_game_event_status event_object_view(void *context,uint32_t handle,gh_title_player_view*out,uint32_t*frontier)
{
    gh_startup_host*h=context;gh_game_services_status e=gh_game_services_actor_view(h->services,handle,out);
    if(e&&frontier)*frontier=0x14fd98;
    return !e?GH_EVENT_OK:e==GH_SERVICES_FRONTIER?GH_EVENT_UNSUPPORTED:GH_EVENT_CALLEE;
}
static gh_light_status light_actor_view(void *context,uint32_t handle,gh_title_player_view*out,uint32_t*frontier)
{
    gh_startup_host*h=context;gh_game_services_status e=gh_game_services_actor_view(h->services,handle,out);
    if(e&&frontier)*frontier=0x2d74b8;
    return !e?GH_LIGHT_OK:e==GH_SERVICES_FRONTIER?GH_LIGHT_UNSUPPORTED:GH_LIGHT_BOUNDS;
}
static gh_object_step_status move_actor_view(void *context,uint32_t handle,gh_title_player_view*out,uint32_t*frontier)
{
    gh_startup_host*h=context;gh_game_services_status e=gh_game_services_actor_view(h->services,handle,out);
    if(e&&frontier)*frontier=0x30f138;
    return !e?GH_OBJSTEP_OK:e==GH_SERVICES_FRONTIER?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE;
}
static gh_game_pl_camera *active_scene_camera(gh_startup_host *h,gh_game_pl_camera *base)
{
    if(h->game_init.active_camera==&h->event_camera.identity)return &h->event_camera.camera;
    gh_game_fixed_camera *fixed=gh_game_services_active_fixed_camera(h->services);if(fixed)return &fixed->camera;
    gh_game_devil_camera *devil=gh_game_services_active_devil_camera(h->services);
    return devil?&devil->camera:base;
}

#include "startup_r007_background.inc"

static gh_game_actor_render_provider actor_render_provider(gh_startup_host *h)
{
    const gh_game_pl_camera *camera=active_scene_camera(h,NULL);
    return (gh_game_actor_render_provider){.depth_shift=&h->object_step.depth_shift,.shadow_templates=&h->shadow_templates,
        .shadow_emit=h->shadow_emit,.shadow_context=h->shadow_context,.actor_emit=h->actor_emit,.actor_context=h->actor_context,.camera=camera,
        .marker_emit=h->effect_emit,.marker_context=h->effect_context};
}
static gh_object_step_status move_actor_invoke(void *context,const gh_object_move_request*r,const gh_boot_work*work,uint32_t*frontier)
{
    gh_startup_host*h=context;
#ifdef GH_NATIVE_STARTUP_QA
    unsigned row=128;LARGE_INTEGER start,end;int measured=0;
    LONGLONG parent_children=0;
    if(h->qa_scene_timing.enabled&&h->qa_scene_timing.current_scene==0x30f090){
        row=0;while(row<h->qa_scene_timing.actor_used&&h->qa_scene_timing.actors[row].entry!=r->original_entry)++row;
        if(row==h->qa_scene_timing.actor_used){
            if(row<128){h->qa_scene_timing.actors[row].entry=r->original_entry;++h->qa_scene_timing.actor_used;}
            else ++h->qa_scene_timing.actor_dropped;
        }
        if(row<128){
            ++h->qa_scene_timing.actors[row].calls;
            parent_children=h->qa_scene_timing.actor_children;h->qa_scene_timing.actor_children=0;
            ++h->qa_scene_timing.actor_depth;measured=QueryPerformanceCounter(&start);
        }
    }
#endif
    gh_game_actor_render_provider provider=actor_render_provider(h);
    gh_game_services_status e=gh_game_services_move_actor_with_render(h->services,r->handle,r->original_entry,
        r->this_delta,&r->actor,work,&provider,frontier);
#ifdef GH_NATIVE_STARTUP_QA
    if(row<128){
        ++h->qa_scene_timing.actors[row].completed;
        LONGLONG elapsed=0;
        if(measured&&QueryPerformanceCounter(&end)&&end.QuadPart>=start.QuadPart){
            elapsed=end.QuadPart-start.QuadPart;
            h->qa_scene_timing.actors[row].elapsed+=elapsed;
            if(elapsed>=h->qa_scene_timing.actor_children)
                h->qa_scene_timing.actors[row].self+=elapsed-h->qa_scene_timing.actor_children;
            else ++h->qa_scene_timing.actor_clock_errors;
            if(elapsed>h->qa_scene_timing.actors[row].maximum)h->qa_scene_timing.actors[row].maximum=elapsed;
        }else ++h->qa_scene_timing.actor_clock_errors;
        --h->qa_scene_timing.actor_depth;
        h->qa_scene_timing.actor_children=parent_children+elapsed;
        if(!h->qa_scene_timing.actor_depth){h->qa_scene_timing.actor_root_elapsed+=elapsed;h->qa_scene_timing.actor_children=0;}
    }
#endif
    return !e?GH_OBJSTEP_OK:e==GH_SERVICES_FRONTIER?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE;
}
static gh_object_step_status trans_actor_invoke(void *context,const gh_object_trans_request*r,const gh_boot_work*work,uint32_t*frontier)
{
    gh_startup_host*h=context;
    gh_game_actor_render_provider provider=actor_render_provider(h);
    gh_game_services_status e=gh_game_services_trans_actor(h->services,r,work,&provider,frontier);
    return !e?GH_OBJSTEP_OK:e==GH_SERVICES_FRONTIER?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE;
}
static gh_object_step_status trans_actor_erase(void *context,const gh_object_trans_request *r,
    const void *owner,int *handled,uint32_t *frontier)
{
    gh_startup_host *h=context;
    gh_game_services_status e=gh_game_services_trans_erase(h->services,r,owner,handled,frontier);
    return !e?GH_OBJSTEP_OK:e==GH_SERVICES_FRONTIER?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE;
}
static gh_scene_post_status visibility_actor_view(void *context,uint32_t handle,gh_title_player_view*out,uint32_t*frontier)
{
    gh_startup_host*h=context;gh_game_services_status e=gh_game_services_actor_view(h->services,handle,out);
    if(e&&frontier)*frontier=0x14b6f8;
    return !e?GH_POST_OK:e==GH_SERVICES_FRONTIER?GH_POST_UNSUPPORTED:GH_POST_POOLS;
}
static gh_scene_post_status visibility_mask_nodes(void *context,uint32_t handle,uint32_t and_mask,uint32_t or_mask,uint32_t*frontier)
{
    gh_startup_host*h=context;gh_game_services_status e=gh_game_services_mask_actor_nodes(h->services,handle,and_mask,or_mask,frontier);
    return !e?GH_POST_OK:e==GH_SERVICES_FRONTIER?GH_POST_UNSUPPORTED:GH_POST_POOLS;
}
static gh_id_error cockpit_actor_view(void *context,uint32_t handle,gh_title_player_view*out,uint32_t*frontier)
{
    gh_startup_host*h=context;gh_game_services_status e=gh_game_services_actor_view(h->services,handle,out);
    if(e&&frontier)*frontier=0x143d20;
    return !e?GH_ID_OK:e==GH_SERVICES_FRONTIER?GH_ID_UNSUPPORTED:GH_ID_ARGUMENT;
}
static gh_game_event_status event_loading_menu(void *context,uint32_t *frontier)
{
    gh_game_services_status e=scene_start_loading_menu(context,frontier);
    return !e?GH_EVENT_OK:e==GH_SERVICES_FRONTIER?GH_EVENT_UNSUPPORTED:GH_EVENT_CALLEE;
}
static int event_start_stage(void *context,gh_game_event*event,int*done)
{
    gh_startup_host*h=context;gh_game_services_scene_view s;
    if(event!=&h->event||gh_game_services_get_scene_view(h->services,&s))return GH_EVENT_ARGUMENT;
    gh_screen_fade_context fade={h->display.screen_width,h->display.gs_y_origin,0,0};
    memcpy(&fade.frame_shift,(uint8_t*)&h->work+0x564,4);memcpy(&fade.input_mask_5e0,(uint8_t*)&h->work+0x5e0,4);
    gh_event_start_bindings b={.event=event,.config=&h->event_config,.work=&h->work,.fade=&h->fade,.fade_context=&fade,
        .tables=s.scene_tables,.pools=s.pools,.meshes=s.meshes,.object_view=event_object_view,
        .system_menu_start=event_loading_menu,.context=h};
    gh_game_event_status e=gh_event_start_002965f0(&h->event_start,&b,done);
    if(e)event->frontier=h->event_start.frontier?h->event_start.frontier:0x2965f0;
    return (int)e;
}
static gh_game_event_status event_player_clear(void *context,uint32_t*frontier);
static gh_game_event_status event_module_link(void *context,uint32_t *frontier)
{
    gh_startup_host *h=context;
    gh_game_event_status status=gh_game_event_link_002be890(&h->event_link,
        &h->event_module,h->boot_reference,h->boot_reference_bytes);
    *frontier=h->event_link.frontier;
    h->event_link_relative=status && h->event_link.frontier_relative && *frontier;
    return status;
}

static gh_game_event_status event_audio_channel1(void *context,gh_event_audio_operation op,
    int32_t event_no,int32_t argument,int *ready,uint32_t *frontier)
{
    gh_startup_host *h=context;
    return gh_event_audio_channel1_service(&h->event_audio,op,event_no,argument,ready,frontier);
}
static gh_game_event_status event_register_effects(void *context, const uint8_t *data,
    size_t bytes, uint32_t *frontier)
{
    gh_startup_host *host = context;
    gh_game_services_scene_view scene;
    if (gh_game_services_get_scene_view(host->services, &scene) || !scene.effects)
        return GH_EVENT_ARGUMENT;
    gh_effect_status status = gh_game_effects_register_event_002fa0b0(scene.effects, data, bytes);
    if (status) *frontier = scene.effects->frontier;
    return status == GH_EFFECT_OK ? GH_EVENT_OK :
           status == GH_EFFECT_UNSUPPORTED ? GH_EVENT_UNSUPPORTED : GH_EVENT_CALLEE;
}

static gh_game_event_status event_data_bind(void *context, uint32_t *frontier)
{
    gh_startup_host *host = context;
    if (!host->event_data.bound) {
        gh_game_event_status status = gh_event_data_bind_prefix_002977e8(
            &host->event_data, &host->event_link.components, &host->event_resource, frontier);
        if (status) return status;
    }

    if (!host->event_data.actor_cuts_bound) {
        gh_game_event_status status = gh_event_actor_cuts_bind_00297864(&host->event_data, frontier);
        if (status) return status;
    }

    return gh_event_data_bind_tail_00297880(
        &host->event_data, &host->event_link.components, event_register_effects, host, frontier);
}

static gh_game_event_status event_data_prepare(void *context, uint32_t *frontier)
{
    gh_startup_host *host = context;
    int allocated;
    gh_game_event_status status = gh_event_timing_prepare_000054c0(
        &host->event_timing, &host->event_link.components, host->heap, &allocated);
    if (status) {
        *frontier = 0x297a08;
        return status;
    }
    if (!allocated) {
        host->event.fields.flags |= 0x10000000;
        return GH_EVENT_OK;
    }

    gh_game_services_scene_view scene;
    if (gh_game_services_get_scene_view(host->services, &scene)) {
        *frontier = 0x297a1c;
        return GH_EVENT_ARGUMENT;
    }
    const size_t capacity = sizeof(host->event_actor_rows) / sizeof(*host->event_actor_rows);
    status = gh_game_services_bind_event_actor_roster(host->services, &host->event_actor_roster,
        host->event_actor_rows, capacity);
    if (status) {
        *frontier = 0x312a80;
        return status;
    }
    status = gh_game_services_bind_event_actor_extra(host->services, &host->event_actor_extra,
        &host->event_actor_create);
    if (status) {
        *frontier = 0x297a48;
        return status;
    }
    const gh_event_actor_create_bindings bindings = {
        .components = &host->event_link.components,
        .data = &host->event_data,
        .heap = host->heap,
        .pools = scene.pools,
        .objects = scene.objects,
        .global_threads = host->threads,
        .save = {host->save_bytes, sizeof(host->save_bytes)},
        .object_view = event_object_view,
        .context = host,
        .factory = gh_event_actor_roster_run,
        .factory_context = &host->event_actor_roster,
        .initialize = gh_event_actor_roster_initialize,
        .extra = gh_event_actor_extra_run,
        .extra_context = &host->event_actor_extra,
        .row_limit = capacity,
        .finish = gh_event_actor_extra_finish,
        .room_enemy_slots = &host->game_stage.room_slots
    };
    return gh_event_actor_create_start_002979f0(&host->event_actor_create, &bindings, frontier);
}

static gh_game_event_status event_actor_task_status(void *context, uint32_t *frontier)
{
    gh_startup_host *host = context;
    gh_game_event_status status = gh_event_actor_create_task_status(&host->event_actor_create, frontier);
    if (status && host->event_actor_create.frontier_rel) {
        *frontier = host->event_actor_create.frontier_rel;
        host->event_link_relative = 1;
    }
    return status;
}

static gh_game_event_status event_abnormal_fade(void *context, uint32_t *frontier)
{
    gh_startup_host *host = context;
    gh_bgm_status status = gh_bgm_event_fade_002d1e18(host->bgm, 1, -1);
    if (status) *frontier = gh_bgm_requests_frontier(host->bgm);
    return status == GH_BGM_OK ? GH_EVENT_OK :
           status == GH_BGM_UNSUPPORTED ? GH_EVENT_UNSUPPORTED : GH_EVENT_CALLEE;
}

static int event_actor_factory_has_owner(const gh_event_actor_factory *actor)
{
    return actor->handle||actor->object.view.bytes||actor->model.bound||actor->room_reference||
        actor->global_reference||actor->model.sound_borrowers||actor->model.external_borrowers||
        actor->model.external_owner||actor->model.external_parts;
}

static int event_actor_owners_released(const gh_startup_host *h)
{
    if(h->event_actor_create.work.pointer||h->event_actor_create.task_live||
        h->event_actor_extra.retargeted||h->event_actor_extra.weapon||
        h->event_actor_extra.accessory_handle||h->event_actor_extra.accessory_parts.count||
        h->event_actor_extra.pendulum_parent||h->event_actor_extra.jacket_parent||
        h->event_actor_extra.ev04_el18_accessory)return 0;
    for(size_t i=0;i<sizeof(h->event_actor_extra.row_parts)/sizeof(*h->event_actor_extra.row_parts);++i)
        if(h->event_actor_extra.row_parts[i].count)return 0;
    if(h->event_actor_roster.capacity>GH_EVENT_ACTOR_ROSTER_CAPACITY||
        (h->event_actor_roster.capacity&&h->event_actor_roster.rows!=h->event_actor_rows))return 0;
    for(size_t i=0;i<sizeof(h->event_actor_rows)/sizeof(*h->event_actor_rows);++i)
        if(event_actor_factory_has_owner(&h->event_actor_rows[i]))return 0;
    if(event_actor_factory_has_owner(&h->event_actor_extra.olivia_accessory))return 0;
    for(size_t i=0;i<3;i++)if(event_actor_factory_has_owner(&h->event_actor_extra.ev04_accessory[i]))return 0;
    return 1;
}

static gh_game_event_status event_rearm_create(gh_startup_host *h)
{
    /* These continuations belong to one Event, while the host and Event
     * identity survive room changes. The original Release must finish first. */
    if(h->event.fields.phase||h->event_module.allocation.pointer||
        h->event_resource.allocation.pointer||h->event_timing.allocation.pointer||
        !event_actor_owners_released(h))return GH_EVENT_UNSUPPORTED;

    h->event_create=(gh_event_create_state){0};
    h->event_play=(gh_event_play_state){0};
    h->event_quit=(gh_event_quit){0};
    h->event_camera_quit=(gh_event_camera_quit){0};
    h->event_additional_light=(gh_event_additional_light){0};
    h->event_actor_create=(gh_event_actor_create){0};
    h->event_actor_roster=(gh_event_actor_roster){0};
    memset(h->event_actor_rows,0,sizeof(h->event_actor_rows));
    memset(h->event_actor_motions,0,sizeof(h->event_actor_motions));
    memset(&h->event_actor_extra,0,sizeof(h->event_actor_extra));
    h->event_actor_play=(gh_event_actor_play){0};
    h->event_actor_release=(gh_event_actor_release){0};
    h->event_release=(gh_event_release_stage){0};
    h->event_release_module_unloaded=0;
    h->event_module_release=(gh_event_module_release){0};
    return GH_EVENT_OK;
}

static int event_create_stage(void *context,gh_game_event *event,int *done)
{
    gh_startup_host *h=context;
    gh_game_services_scene_view scene={0};
    if(event!=&h->event)return GH_EVENT_ARGUMENT;
    if(h->services && gh_game_services_get_scene_view(h->services,&scene))return GH_EVENT_ARGUMENT;
    h->event_link_relative=0;
    if(h->event_release.complete){
        gh_game_event_status status=event_rearm_create(h);
        if(status){event->frontier=0x297038;return status;}
    }
    gh_heap *event_heap=NULL;
    if(gh_arena_default_heap(&h->default_arena,&event_heap)){
        event->frontier=0x31c8b8;return GH_EVENT_UNSUPPORTED;
    }
    const gh_event_create_bindings bindings={
        .event=event,.work=&h->work,.module=&h->event_module,
        .components=&h->event_link.components,.resource=&h->event_resource,
        .dvd=&h->dvd,.heap=event_heap,.voices=h->voices,
        .boot_elf=h->boot_reference,.boot_elf_bytes=h->boot_reference_bytes,
        .module_link_002be890=event_module_link,.audio_channel1=event_audio_channel1,
        .data_bind_002977e8=event_data_bind,.data_prepare_002979f0=event_data_prepare,
        .actor_task_status=event_actor_task_status,
        .abnormal_fade_002d1e18=event_abnormal_fade,
        .system_menu_enabled=scene.system_menu_enabled,.context=h
    };
    gh_game_event_status status=gh_game_event_create_00296958(&h->event_create,&bindings,done);
    if(status)event->frontier=h->event_create.frontier?h->event_create.frontier:0x296958;
    return status;
}

static gh_effect_status event_effect_actor(void *context, uint16_t kind, uint8_t code,
    const gh_title_player_view **object, const gh_actor_model **model, uint32_t *frontier)
{
    gh_startup_host *host = context;
    *object = NULL;
    *model = NULL;
    *frontier = 0x297c50;
    for (size_t i = 0; i < host->event_data.actor_count; ++i) {
        uint32_t handle = host->event_actor_create.actor_handles[i];
        if (!handle) continue;
        const uint8_t *row;
        size_t cut_offset;
        if (gh_event_actor_create_work_at(&host->event_actor_create, i, &row, &cut_offset)) return GH_EFFECT_BOUNDS;
        uint32_t row_kind;
        memcpy(&row_kind, row + 4, sizeof(row_kind));
        if (row_kind != kind || row[8] != code) continue;
        if (i >= host->event_actor_roster.capacity) return GH_EFFECT_BOUNDS;
        const gh_event_actor_factory *actor = &host->event_actor_roster.rows[i];
        gh_title_player_view registered;
        if (gh_event_actor_factory_view(actor, handle, &registered) || !actor->model.ready) return GH_EFFECT_ARGUMENT;
        *object = &actor->object.view;
        *model = &actor->model;
        break;
    }
    *frontier = 0;
    return GH_EFFECT_OK;
}

static gh_effects_frame_bindings effects_frame_bindings(gh_startup_host *h,
    const gh_game_services_scene_view *scene)
{
    gh_game_pl_camera *camera = active_scene_camera(h,scene->pl_camera);
    h->effects_globals.world_light=scene->world_light;
    return (gh_effects_frame_bindings){
        .storage = {.effects = scene->effects, .esp = scene->scene_buffer_a,
            .esp_bytes = scene->scene_buffer_a_size, .emitters = scene->scene_buffer_b,
            .emitter_bytes = scene->scene_buffer_b_size,
            .actor_match = gh_effect_create_actor_match, .context = scene->effects},
        .work = &h->work, .init = &h->game_init, .current_player = &scene->title_player->view,
        .globals = &h->effects_globals, .profile = &h->scene_aux, .clock = scene_profile_clock,
        .clock_context = h, .atan_coeff = h->camera_envelope.atan_coeff,
        .policy = GH_STATIC_BINARY32_REFERENCE, .actors = scene->scene_tables,
        .model_effect = scene->model_effect, .camera = camera, .display = &h->display
    };
}

static gh_game_event_status event_play_visit(void *context, uint32_t site, int *end,
    uint32_t *frontier, int *relative)
{
    gh_startup_host *host = context;
    gh_event_components *components = &host->event_link.components;
    const gh_event_data_prefix *data = &host->event_data;
    gh_game_services_scene_view scene;
    if (gh_game_services_get_scene_view(host->services, &scene)) return GH_EVENT_ARGUMENT;
    const gh_core_save_view save = {host->save_bytes, sizeof(host->save_bytes)};
    *end = 0;
    *frontier = 0;
    *relative = 1;
    switch (site) {
    case 0x296cfc:
    case 0x296ff4: {
      gh_event_component_view env;
      if (components->event_no != 0x7b || gh_event_component_at(components, 0, &env) || !env.bytes ||
          env.size != 0x44)
        return GH_EVENT_UNSUPPORTED;
      if (site == 0x296ff4 && memcmp(env.bytes + 0x38, "\xa0\x90\x29\x00", 4))
        return GH_EVENT_UNSUPPORTED;
      *relative = 0;
      return gh_game_services_event_r700_visibility(host->services, site == 0x296cfc, frontier);
    }
    case 0x296ef0: {
        const gh_event_quit_bindings bindings = {
            .event = &host->event, .components = components, .work = &host->work,
            .visit = event_play_visit, .context = host
        };
        return gh_event_quit_00296ef0(&host->event_quit, &bindings, frontier, relative);
    }
    case 0x296f3c: {
        const gh_event_camera_quit_bindings bindings = {
            .components = components, .data = data, .config = &host->event_config,
            .init = &host->game_init, .motion = &host->event_camera,
            .player_camera = scene.pl_camera, .work = &host->work,
            .display = {&host->display.screen_width, &host->display.screen_height_bits,
                &host->display.pixel_aspect_bits, &host->display.initialized,
                GH_CAMERA_NATIVE_BINARY32_REFERENCE}
        };
        gh_game_event_status status = gh_event_camera_quit_play_00004d50(
            &host->event_camera_quit, &bindings, frontier);
        *relative = host->event_camera_quit.frontier_relative;
        return status;
    }
    case 0x296f48: {
        const gh_event_actor_release_bindings bindings = {
            .creation = &host->event_actor_create, .roster = &host->event_actor_roster,
            .extra = &host->event_actor_extra, .play = &host->event_actor_play,
            .sound = &host->sound_control, .effects = scene.effects
        };
        return gh_event_actor_quit_00001588(&host->event_actor_release, &bindings, frontier);
    }
    case 0x296f68: {
        gh_effects_frame_bindings bindings = effects_frame_bindings(host, &scene);
        *relative = 0;
        return gh_event_effect_quit_00005478(&host->event_effect_quit,
            &host->event_effect_play, &bindings, frontier);
    }
    case 0x296f8c:
        return gh_event_filter_quit_000075a0(&host->event_light_filter, &host->event_config, frontier);
    case 0x296fa4:
        return gh_event_se_quit_play_00009cb8(&host->event_link, &host->event_audio, frontier, relative);
    case 0x296fb0:
        return gh_event_scr_layer_quit_00008af0(data, scene.pools, scene.meshes, frontier, relative);
    case 0x296fbc:
        return gh_event_message_quit_000081b0(&host->event_message_play, frontier, relative);
    case 0x296d08:
        if (!host->event_camera.camera.constructed) {
            gh_camera_status status = gh_game_motion_camera_construct_00138be8(&host->event_camera,
                GH_CAMERA_NATIVE_BINARY32_REFERENCE);
            if (status) {
                *frontier = 0x138be8;
                *relative = 0;
                return status == GH_CAMERA_UNSUPPORTED ? GH_EVENT_UNSUPPORTED : GH_EVENT_CALLEE;
            }
        }
        return gh_event_camera_init_play_00004bd8(components, &host->game_init, &host->event_camera, frontier);
    case 0x296d14:
    case 0x296e24: {
        const gh_event_actor_play_bindings bindings = {
            .creation = &host->event_actor_create,
            .roster = &host->event_actor_roster,
            .extra = &host->event_actor_extra,
            .motions = host->event_actor_motions,
            .motion_capacity = sizeof(host->event_actor_motions) / sizeof(*host->event_actor_motions),
            .rate = &host->game_rate,
            .ik_globals = &host->motion_ik_globals
        };
        gh_game_event_status status = site == 0x296d14 ?
            gh_event_actor_play_init_00001468(&host->event_actor_play, &bindings, frontier) :
            gh_event_actor_play_move_000014c8(&host->event_actor_play, &bindings, frontier);
        *relative = host->event_actor_play.frontier_relative;
        return status;
    }
    case 0x296d20:
        return gh_event_vertex_init_absent_0000a200(data, frontier);
    case 0x296d2c:
        return gh_event_effect_init_00005000(&host->event_effect_play, data, &host->event_config,
            &host->work, scene.effects, frontier);
    case 0x296f74:
    case 0x296d38: {
        const void *parts[255];
        gh_light_player_parts player = {0};
        if (scene.player_model && scene.player_model->ready) {
            const gh_actor_model *model = scene.player_model;
            if (model->part_count > sizeof(parts) / sizeof(*parts) || model->root.bytes != scene.title_player->view.bytes)
                return GH_EVENT_ARGUMENT;
            for (unsigned i = 0; i < model->part_count; ++i) parts[i] = model->parts[i].bytes;
            player = (gh_light_player_parts){.owner = model->root.bytes, .parts = parts, .count = model->part_count};
        }
        if (site == 0x296f74)
            return gh_event_scr_light_quit_00009728(&host->event_scr_light, &host->event_config,
                &player, frontier, relative);
        return gh_event_scr_light_init_00008b20(&host->event_scr_light, data, scene.world_light, &host->game_init,
            save, &player, frontier, relative);
    }
    case 0x296d44:
        return gh_event_object_light_init_00008648(&host->event_light_filter, components, data, scene.world_light, frontier);
    case 0x296d50:
        return gh_event_filter_init_00007040(&host->event_light_filter, components, data, scene.filters, frontier);
    case 0x296d5c:
        return gh_event_bgm_init_000046d8(data, host->bgm, frontier, relative);
    case 0x296d68:
        return gh_event_se_init_absent_00009a88(components, data, frontier);
    case 0x296d74:
        return gh_event_scr_layer_init_00008948(data, scene.pools, scene.meshes, frontier, relative);
    case 0x296d80: {
        if (!scene.filters || !scene.filters->ready) return GH_EVENT_ARGUMENT;
        uint32_t flags;
        uint16_t message;
        memcpy(&flags, scene.filters->work.active140c8 + 8, sizeof(flags));
        memcpy(&message, scene.filters->work.active140c8 + 0x3c, sizeof(message));
        return gh_event_message_init_00008100(&host->event_message_play, data, &host->event_config, scene.scene_ui,
            flags, message, gh_scene_event_message_create_002aeb68, &host->work, frontier, relative);
    }
    case 0x296d8c:
    case 0x296d98:
    case 0x296e9c:
    case 0x296ea8:
        return gh_event_wait_vib_visit(components, data, &host->work, site, frontier, relative);
    case 0x296da4:
        *relative = 0;
        return gh_event_fade_init_00006c70(components, data, frontier);
    case 0x296db0:
        return gh_event_additional_light_init_000040d8(&host->event_additional_light, &host->event_link,
            data, scene.world_light, frontier);
    case 0x296dfc:
        return gh_event_env_update_frame_000059e0(&host->event_timing, components, frontier);
    case 0x296e04:
        return gh_event_env_move_play_000059a0(components, &host->work, frontier, relative);
    case 0x296e0c:
        return gh_event_env_extra_move_with_save_00006ad8(components, scene.pools, scene.meshes, save, frontier);
    case 0x296e18: {
        gh_event_camera_track track;
        gh_game_event_status status = gh_event_camera_select_00004c08(&host->event_link, data, &track, frontier);
        if (status) return status;
        gh_camera_status camera = gh_game_motion_camera_set_001390b8(&host->event_camera, &track);
        if (camera) {
            *frontier = 0x1390b8;
            *relative = 0;
            return camera == GH_CAMERA_UNSUPPORTED ? GH_EVENT_UNSUPPORTED : GH_EVENT_CALLEE;
        }
        return GH_EVENT_OK;
    }
    case 0x296e30:
        return gh_event_vertex_move_absent_0000a220(data, frontier);
    case 0x296e3c: {
        const gh_effect_create_bindings bindings = {
            .storage = {.effects = scene.effects, .esp = scene.scene_buffer_a, .esp_bytes = scene.scene_buffer_a_size,
                .emitters = scene.scene_buffer_b, .emitter_bytes = scene.scene_buffer_b_size,
                .actor_match = gh_effect_create_actor_match, .context = scene.effects},
            .work = &host->work, .random = &host->game_init.random,
            .atan_coeff = host->camera_envelope.atan_coeff,
            .event_actor = event_effect_actor, .event_actor_context = host
        };
        gh_effect_view clocks={0};
        if (data->sequences[4].count && data->actor_count) {
            size_t offset;
            if (host->event_actor_create.bindings.data!=data ||
                gh_event_actor_create_work_at(&host->event_actor_create,0,&clocks.bytes,&offset))
                return GH_EVENT_BOUNDS;
            clocks.size=(size_t)data->actor_count*0x48;
        }
        return gh_event_effect_move_00005050(&host->event_effect_play,&bindings,&clocks,frontier,relative);
    }
    case 0x296e48:
        return gh_event_scr_light_move_00008ef8(&host->event_scr_light, frontier);
    case 0x296e54:
        return gh_event_object_light_move_000086b0(&host->event_light_filter, frontier);
    case 0x296e60:
        return gh_event_filter_move_000070d0(&host->event_light_filter, frontier);
    case 0x296e6c:
        return gh_event_bgm_move_00004708(data, frontier);
    case 0x296e78:
        return gh_event_se_move_play_00009aa8(&host->event_link, data, &host->event_audio, frontier, relative);
    case 0x296e84:
        return gh_event_scr_layer_move_00008a40(data, scene.pools, scene.meshes, frontier, relative);
    case 0x296e90:
        gh_event_message_move_000081a8();
        return GH_EVENT_OK;
    case 0x296eb4:
        *relative = 0;
        return gh_event_fade_move_00006ca0(components, data, &host->fade, &host->display, &host->work, frontier, relative);
    case 0x296ec0: {
        gh_game_event_status status = gh_event_additional_light_move_00004140(&host->event_additional_light,
            &host->work, frontier);
        if (*frontier == 0x2d8810) *relative = 0;
        return status;
    }
    case 0x296ec8: {
        int caption_alive=0;
        const gh_event_message_play *caption=&host->event_message_play;
        if(components->event_no==5&&caption->stage==2&&caption->message_id!=UINT16_MAX&&
           gh_scene_message_work_live_002aee10(caption->ui,caption->work_id,&caption_alive)){
            *frontier=0x81e0;
            *relative=1;
            return GH_EVENT_UNSUPPORTED;
        }
        const gh_event_env_end_owners owners = {scene.title_player, scene.work5f8, scene.event_weapon};
        const gh_event_env_frame_bindings bindings = {
            .timing = &host->event_timing, .components = components, .data = data, .config = &host->event_config,
            .work = &host->work, .fade = &host->fade, .display = &host->display, .end_owners = &owners, .caption_alive = caption_alive
        };
        return gh_event_env_calc_next_00005b78(&bindings, end, frontier, relative);
    }
    default:
        return GH_EVENT_UNSUPPORTED;
    }
}

static int event_play_stage(void *context, gh_game_event *event, int *done)
{
    gh_startup_host *host = context;
    if (event != &host->event) return GH_EVENT_ARGUMENT;
    uint32_t frontier;
    host->event_link_relative = 0;
    const gh_event_play_bindings bindings = {
        .event = event,
        .components = &host->event_link.components,
        .config = &host->event_config,
        .work = &host->work,
        .fade = &host->fade,
        .display = &host->display,
        .visit = event_play_visit,
        .context = host
    };
    gh_game_event_status status = gh_event_play_00296c28(&host->event_play, &bindings, done, &frontier);
    if (status) {
        event->frontier = frontier;
        host->event_link_relative = host->event_play.frontier_relative;
    }
    return status;
}

/* Host-only zero-copy readers outlive the original empty component Quit
 * bodies. Retire them at 29724C, immediately before their DATA/REL owner is
 * freed, after the real camera restore and all Quit calls have completed. */
static gh_game_event_status event_retire_data_readers(gh_startup_host *h,uint32_t *frontier)
{
 if(!h||!frontier)return GH_EVENT_ARGUMENT;
 *frontier=0x296ef0;
 if(!h->event_quit.completed)return GH_EVENT_UNSUPPORTED;
 if(h->event_camera.motion.bytes){
  *frontier=0x4d50;
  if(h->game_init.active_camera==&h->event_camera.identity||h->event_camera_quit.stage!=4)
   return GH_EVENT_UNSUPPORTED;
  if(h->event_camera_quit.bindings.motion!=&h->event_camera||
     h->event_camera_quit.bindings.data!=&h->event_data||
     h->event_data.resource!=&h->event_resource||!h->event_resource.allocation.pointer||
     h->event_camera.motion.bytes!=h->event_data.data||h->event_camera.motion.size!=h->event_data.bytes)
   return GH_EVENT_ARGUMENT;
 }
 const gh_event_additional_light *light=&h->event_additional_light;
 if(light->link||light->data||light->allocation){
  *frontier=0x4528;
  if(light->link!=&h->event_link||light->data!=&h->event_data||
     h->event_data.resource!=&h->event_resource||!h->event_resource.allocation.pointer||
     light->allocation!=h->event_resource.allocation.pointer)return GH_EVENT_ARGUMENT;
 }
 /* Keep the evaluated camera fields and installed WorldLight records. These
  * two views own no allocations, and neither can run after Event Quit. */
 h->event_camera.motion=(gh_motion_view){0};
 h->event_additional_light=(gh_event_additional_light){0};
 *frontier=0;return GH_EVENT_OK;
}

static gh_game_event_status event_release_leaf(void *context,uint32_t site,uint32_t *frontier,int *relative)
{
    gh_startup_host *h=context;
    gh_game_services_scene_view scene;
    if(gh_game_services_get_scene_view(h->services,&scene))return GH_EVENT_ARGUMENT;
    *frontier=0;
    *relative=0;
    switch(site){
    case 0x2970dc:
        return event_loading_menu(h,frontier);
    case 0x297158: {
        const gh_title_player_view *player=&scene.title_player->view;
        if(!scene.title_player->ready||!player->bytes||player->size<0x6ac){*frontier=0x2db6b0;return GH_EVENT_ARGUMENT;}
        if(!scene.work5f8){*frontier=0x2db6c0;return GH_EVENT_UNSUPPORTED;}
        const gh_game_player_child *child=*scene.work5f8;
        if(child&&(!child->object.ready||!child->object.view.bytes||child->object.view.size<0x254)){
            *frontier=0x2db6c0;return GH_EVENT_ARGUMENT;
        }
        const gh_event_weapon_slot *slot=scene.event_weapon;
        if(!slot||!slot->known){*frontier=0x2971b4;return GH_EVENT_UNSUPPORTED;}
        const gh_title_player_view *weapon=slot->current?slot->current->weapon:NULL;
        uint32_t token;
        memcpy(&token,player->bytes+0x6a8,4);
        if((!weapon&&token)||(slot->current&&(!weapon||!weapon->bytes||weapon->size<0x254))){
            *frontier=0x2971b4;return GH_EVENT_UNSUPPORTED;
        }
        uint32_t flags;
        memcpy(&flags,h->save_bytes+0x14,4);
        flags&=~0x40000000u;
        memcpy(h->save_bytes+0x14,&flags,4);
        const gh_title_player_view *owners[]={player,child?&child->object.view:NULL,weapon};
        for(unsigned i=0;i<sizeof(owners)/sizeof(*owners);++i)if(owners[i]){
            uint8_t *p=owners[i]->bytes+0x250;
            memcpy(&flags,p,4);
            flags&=~0x8002u;
            memcpy(p,&flags,4);
        }
        return GH_EVENT_OK;
    }
    case 0x2971f4:
        return gh_game_services_event_return_0031c7e0(h->services,&h->event,frontier);
    case 0x297244: {
        gh_event_component_view env;
        *frontier=0x65c8;
        *relative=1;
        if(gh_event_component_at(&h->event_link.components,0,&env)||env.original_offset!=0xd200||env.size!=0x44)
            return GH_EVENT_ARGUMENT;
        uint32_t mode,flags;
        memcpy(&mode,env.bytes+0xc,4);
        memcpy(&flags,env.bytes+0x28,4);
        if((mode<1||mode>3)&&(flags&4)&&!(h->event_config.flags&0x68u)){
            /* REL 65C8 releases the event's screen ownership before starting
             * the original 15-tick fade and posting Game+1B0. */
            uint8_t *work=(uint8_t *)&h->work;
            uint32_t system,shift;
            memcpy(&system,work+0x5e0,sizeof(system));
            memcpy(&shift,work+0x564,sizeof(shift));
            system&=~0x02000000u;
            memcpy(work+0x5e0,&system,sizeof(system));
            const gh_screen_fade_context fade={h->display.screen_width,
                h->display.gs_y_origin,shift,system};
            *frontier=0x307208;
            *relative=0;
            if(gh_screen_fade_start_00307208(&h->fade,&fade,0,8,0,0xff000000u,0,15))
                return GH_EVENT_CALLEE;
            h->screen_state_5cae40=15;
        }
        return GH_EVENT_OK;
    }
    case 0x29724c:
        /* REL data stay live until all component Quit calls have succeeded. */
        if(!h->event_quit.completed||h->event_timing.allocation.pointer||
            !scene.effects||scene.effects->event_registered_41c){*frontier=0x2be670;return GH_EVENT_UNSUPPORTED;}
        if(h->event_resource.allocation.pointer){
            const void *source = h->event_resource.allocation.pointer;
            size_t bytes = h->event_resource.allocated_bytes;
            int borrowed;
            *frontier = 0x30ee08;
            if(gh_effect_create_source_has_live_refs(scene.effects,source,bytes,&borrowed))
                return GH_EVENT_CALLEE;
            if(borrowed)return GH_EVENT_UNSUPPORTED;
            if(gh_stage_texture_forget_source_range(h->game_stage.textures,source,bytes))return GH_EVENT_CALLEE;
        }
        {
            gh_game_event_status status=event_retire_data_readers(h,frontier);
            if(status){*relative=*frontier==0x4d50||*frontier==0x4528;return status;}
        }
        if(!h->event_release_module_unloaded){
            gh_game_event_status status=gh_game_event_module_abort(&h->event_module);
            if(status){*frontier=h->event_module.frontier;return status;}
            memset(&h->event_link,0,sizeof(h->event_link));
            h->event_release_module_unloaded=1;
        }
        if(h->event_resource.allocation.pointer){
            gh_game_event_status status=gh_game_event_resource_abort(&h->event_resource);
            if(status){*frontier=h->event_resource.frontier;return status;}
        }
        memset(&h->event_data,0,sizeof(h->event_data));
        h->event_effect_play = (gh_event_effect_play){0};
        h->event_effect_quit = (gh_event_effect_quit){0};
        h->event_light_filter = (gh_event_light_filter){0};
        h->event_scr_light = (gh_event_scr_light){0};
        h->event_message_play = (gh_event_message_play){0};
        h->event.fields.resource_token=0;
        h->event.fields.flags&=~0x80u;
        return GH_EVENT_OK;
    case 0x2972b0: {
        int detail;
        gh_game_services_status status = gh_game_services_enemy_set_all_00294ca0(h->services,frontier,&detail);
        if(!status)return GH_EVENT_OK;
        return status == GH_SERVICES_FRONTIER ? GH_EVENT_UNSUPPORTED : GH_EVENT_CALLEE;
    }
    case 0x297358:
        if(!scene.system_menu_enabled)return GH_EVENT_UNSUPPORTED;
        gh_scene_system_menu_enable_002b65f0(scene.system_menu_enabled);
        return GH_EVENT_OK;
    default:
        /* Preserve the frontier for any later unrecovered release operation. */
        return GH_EVENT_UNSUPPORTED;
    }
}

static int event_release_stage(void *context,gh_game_event *event,int *done)
{
    gh_startup_host *h=context;
    *done=0;
    if(event!=&h->event)return GH_EVENT_ARGUMENT;
    gh_game_services_scene_view scene;
    if(gh_game_services_get_scene_view(h->services,&scene))return GH_EVENT_ARGUMENT;
    const gh_event_release_bindings bindings={event,&h->work,&h->event_config,&h->event_actor_release,
        &h->event_timing,&h->fade,&h->display,event_release_leaf,h,
        scene.world_light?scene.world_light->scalar:NULL,&h->screen_state_5cae40};
    uint32_t frontier;
    int relative;
    gh_game_event_status status=gh_event_release_00297038(&h->event_release,&bindings,&frontier,&relative);
    if(status){event->frontier=frontier;h->event_link_relative=(uint8_t)relative;}
    return status;
}

static gh_game_event_status event_abort_resources(gh_startup_host *h)
{
    gh_game_event_status status=gh_event_timing_abort(&h->event_timing);
    if(status)return status;
    status=gh_game_event_resource_abort(&h->event_resource);
    if(status)return status;
    memset(&h->event_data, 0, sizeof(h->event_data));
    memset(&h->event_play, 0, sizeof(h->event_play));
    h->event_effect_play = (gh_event_effect_play){0};
    h->event_effect_quit = (gh_event_effect_quit){0};
    h->event_light_filter = (gh_event_light_filter){0};
    h->event_scr_light = (gh_event_scr_light){0};
    h->event_message_play = (gh_event_message_play){0};
    h->event_quit = (gh_event_quit){0};
    h->event_camera_quit = (gh_event_camera_quit){0};
    h->event_actor_release = (gh_event_actor_release){0};
    h->event_release = (gh_event_release_stage){0};
    h->event_release_module_unloaded=0;
    /* Link symbol names borrow the module allocation. Drop those views first. */
    memset(&h->event_link,0,sizeof(h->event_link));
    return gh_game_event_module_abort(&h->event_module);
}

static gh_object_status event_release_sound_slot(void *context,int32_t slot,uint32_t *frontier)
{
    gh_startup_host *h=context;
    gh_object_sound_binding sound={&h->sound_control,h->voices};
    return gh_sound_object_slot_release_002cb340(&sound,slot,frontier);
}
static gh_game_event_status event_mark_364(void *context, uint32_t handle,
                                           const gh_title_player_view *actor, uint32_t *frontier)
{
  gh_startup_host *h = context;
  gh_game_services_status e = gh_game_services_event_mark_364(h->services, handle, actor, frontier);
  return !e ? GH_EVENT_OK : e == GH_SERVICES_FRONTIER ? GH_EVENT_UNSUPPORTED : GH_EVENT_CALLEE;
}
static gh_game_event_status event_release_regular_enemies(void *context,uint32_t *frontier)
{
    gh_startup_host *h=context;
    gh_game_services_status e=gh_game_services_release_enemies_002908c0(h->services,frontier);
    return !e?GH_EVENT_OK:e==GH_SERVICES_FRONTIER?GH_EVENT_UNSUPPORTED:GH_EVENT_CALLEE;
}
static int event_clear_stage(void *context,gh_game_event*event,int*done)
{
    gh_startup_host*h=context;gh_game_services_scene_view s;
    if(event!=&h->event||gh_game_services_get_scene_view(h->services,&s))return GH_EVENT_ARGUMENT;
    gh_player_abort_bindings abort={.player=s.title_player,.sound=&h->sound_control};
    gh_event_clear_bindings b={.event=event,.config=&h->event_config,.init=&h->game_init,
        .pools=s.pools,.room_objects=s.room_objects,.player_abort=&abort,.object_view=event_object_view,.context=h,
        .player_clear_0012c418=event_player_clear,.release_sound_slot=event_release_sound_slot,
        .special_remove_00312708=event_mark_364,
        .release_regular_enemies_002908c0=event_release_regular_enemies};
    gh_game_event_status e=gh_event_clear_00296818(&h->event_clear,&b,done);
    if(e)event->frontier=h->event_clear.frontier?h->event_clear.frontier:0x296818;
    return (int)e;
}
static gh_game_event_status event_player_clear(void *context,uint32_t*frontier)
{
    gh_startup_host*h=context;gh_game_services_scene_view s;
    if(gh_game_services_get_scene_view(h->services,&s))return GH_EVENT_ARGUMENT;
    gh_player_abort_bindings abort={.player=s.title_player,.sound=&h->sound_control};
    gh_event_clear_bindings b={.event=&h->event,.config=&h->event_config,.init=&h->game_init,
        .pools=s.pools,.room_objects=s.room_objects,.player_abort=&abort,.context=h};
    return gh_game_services_event_player_clear(h->services,&b,frontier);
}
static int scene_player_light_parts(const gh_game_services_scene_view *s,
                                    const void **parts,gh_light_player_parts *out)
{
    const gh_actor_model *model=s->player_model;
    if(!model||!model->ready||!s->title_player||model->root.bytes!=s->title_player->view.bytes||
       model->part_count>255)return 0;
    for(unsigned i=0;i<model->part_count;i++)parts[i]=model->parts[i].bytes;
    *out=(gh_light_player_parts){.owner=model->root.bytes,.parts=parts,.count=model->part_count};
    return 1;
}
#ifdef GH_NATIVE_STARTUP_QA
/* CPU probe alone calls this internal QA entry. No environment setting can
 * enable it in the ordinary or device executables. Original profile clocks
 * and all scheduler/game timing remain untouched. */
void gh_startup_host_qa_enable_cpu_scene_timing(gh_startup_host *h)
{
    if(h&&QueryPerformanceFrequency(&h->qa_scene_timing.frequency)&&
       h->qa_scene_timing.frequency.QuadPart>0)h->qa_scene_timing.enabled=1;
    if(h){char value[8];DWORD n=GetEnvironmentVariableA("GODHAND_QA_ACTOR_TIMING",value,sizeof(value));
        h->qa_actor_timing_enabled=n==1&&value[0]=='1';}
}
static gh_scene_step_status scene_consumer_body(void *context,uint32_t address,uint32_t argument,uint32_t *frontier)
#else
static gh_scene_step_status scene_consumer(void *context,uint32_t address,uint32_t argument,uint32_t *frontier)
#endif
{
    gh_startup_host *h=context;gh_game_services_scene_view s;(void)argument;
    if(gh_game_services_get_scene_view(h->services,&s))return GH_SCENE_STEP_ARGUMENT;
    gh_game_pl_camera *camera=active_scene_camera(h,s.pl_camera);
    /* A camera can be released between Move and Trans. Scroll (319590),
     * depth (31A6C4) and model constants (14D184) read the live 5CAFF0.
     * Keep the same binding on a suspended call. */
    if((address==0x30f090||address==0x2c5470||address==0x30f650)&&
       (!h->object_step.static_bound||h->object_step.static_objects.camera!=camera)){
        gh_object_static_bindings b={.meshes=s.meshes,.scene_at=s.scene_at,.camera=camera,
            .player=&s.title_player->view,.textures=h->game_stage.textures,.world_light=s.world_light,
            .projection=&h->render_projection,.emit=h->world_emit,.context=h->world_context};
        gh_object_step_status e=gh_game_object_step_bind_static(&h->object_step,&b,h->boot_reference,h->boot_reference_bytes);
        if(e){if(frontier)*frontier=address;return GH_SCENE_STEP_CALLEE;}
    }
    gh_scene_aux_status aux=GH_AUX_OK;
    if(address==0x160020&&argument==0){
        int started=0;
        gh_child_status status=gh_game_children_open_00160020(h->game_children,
            &h->work,s.title_player,0,0,0,&started,frontier);
        return status?GH_SCENE_STEP_CALLEE:GH_SCENE_STEP_OK;
    }
    if(address==0x125f38)
        return gh_game_services_roulette_command_00125f38(h->services,argument,frontier);
    if((address==0x306528&&(argument==9||argument==10))||(address==0x306200&&argument==1)){
        const gh_effect_release_bindings storage={.effects=s.effects,.esp=s.scene_buffer_a,
            .esp_bytes=s.scene_buffer_a_size,.emitters=s.scene_buffer_b,.emitter_bytes=s.scene_buffer_b_size,
            .actor_match=gh_effect_create_actor_match,.context=s.effects};
        if(address==0x306200){
            unsigned slot=0;
            const gh_effect_status stopped=gh_game_effect_release_00306200(&storage,NULL,1,2,frontier,&slot);
            return stopped==GH_EFFECT_UNSUPPORTED?GH_SCENE_STEP_UNSUPPORTED:
                stopped?GH_SCENE_STEP_CALLEE:GH_SCENE_STEP_OK;
        }
        gh_effect_create_call *effect=&h->enemy_light_effect;
        const gh_effect_create_request request={.bank=0,.index=argument,.mode=argument==9?1:-1,.selector=-1};
        if(!effect->active||effect->complete){
            if(gh_effect_create_begin(effect,&request))return GH_SCENE_STEP_ARGUMENT;
        }else if(effect->request.index!=request.index||effect->request.mode!=request.mode||
                 effect->request.actor||effect->request.bank||effect->request.selector!=-1)
            return GH_SCENE_STEP_ARGUMENT;
        const gh_effect_create_bindings bindings={
            .storage=storage,
            .work=&h->work,.random=&h->game_init.random
        };
        gh_effect_status effect_status=gh_game_effect_create_00306528(effect,&bindings);
        if(effect_status){
            if(frontier)*frontier=effect->frontier?effect->frontier:address;
            return effect_status==GH_EFFECT_UNSUPPORTED?GH_SCENE_STEP_UNSUPPORTED:GH_SCENE_STEP_CALLEE;
        }
        return effect->complete?GH_SCENE_STEP_OK:GH_SCENE_STEP_CALLEE;
    }else if(address==0x2d8e18&&argument==60){
        const gh_light_status light=gh_game_world_light_restore_002d8e18(s.world_light,&h->work,(int16_t)argument);
        if(light&&frontier)*frontier=address;
        return light?GH_SCENE_STEP_CALLEE:GH_SCENE_STEP_OK;
    }else if(address==0x2d8408&&argument==1){
        const void *parts[255];
        gh_light_player_parts player;
        if(!s.world_light||!scene_player_light_parts(&s,parts,&player))return GH_SCENE_STEP_ARGUMENT;
        const gh_light_status light=gh_game_world_light_select_002d8408(s.world_light,1,&player);
        if(light&&frontier)*frontier=s.world_light->frontier?s.world_light->frontier:address;
        return light==GH_LIGHT_UNSUPPORTED?GH_SCENE_STEP_UNSUPPORTED:
            light?GH_SCENE_STEP_CALLEE:GH_SCENE_STEP_OK;
    }else if(address==0x138f98){
        gh_camera_projection_display display={&h->display.screen_width,&h->display.screen_height_bits,
            &h->display.pixel_aspect_bits,&h->display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
        gh_camera_status status=gh_game_motion_camera_move_00138600(&h->event_camera,&h->game_init,&h->work,&display,frontier);
        return status?GH_SCENE_STEP_CALLEE:GH_SCENE_STEP_OK;
    }else if(address==0x2c1618){
        const gh_scene_at_step_callbacks r100={.context=&h->r100_exit,.spawn=gh_r100_exit_spawn_001f7858};
        const gh_scene_at_step_callbacks r105={.context=h->services,.spawn=gh_game_services_r105_jump_offer};
        const gh_scene_at_step_callbacks r101={.context=h->services,.dispatch=gh_game_services_r101_area_dispatch,.spawn=gh_game_services_r101_action_offer};
        const gh_scene_at_step_callbacks r102={.context=h->services,.spawn=gh_game_services_r102_action_offer};
        const gh_scene_at_step_callbacks r103={.context=h->services,.spawn=gh_game_services_r103_action_offer};
        const gh_scene_at_step_callbacks r200={.context=h->services,.dispatch=gh_game_services_r200_area_dispatch,
            .spawn=gh_game_services_stage2_action_offer};
        const gh_scene_at_step_callbacks r201={.context=h->services,.dispatch=gh_game_services_r201_area_dispatch,
            .spawn=gh_game_services_stage2_action_offer};
        const gh_scene_at_step_callbacks r205={.context=h->services,.dispatch=gh_game_services_r205_area_dispatch,
            .spawn=gh_game_services_stage2_action_offer};
        const gh_scene_at_step_callbacks r204={.context=h->services,.dispatch=gh_game_services_r204_area_dispatch,
            .spawn=gh_game_services_stage2_action_offer};
        const gh_scene_at_step_callbacks r206={.context=h->services,.dispatch=gh_game_services_r206_area_dispatch,
            .spawn=gh_game_services_stage2_action_offer};
        const gh_scene_at_step_callbacks r701={.context=h->services,.dispatch=gh_game_services_r701_area_dispatch,.spawn=gh_game_services_r701_action_offer};
        const gh_scene_at_step_callbacks r409={.context=h->services,.dispatch=gh_game_services_r409_area_dispatch,
            .spawn=gh_game_services_stage2_action_offer};
        const gh_scene_at_step_callbacks r700={.context=h->services,.dispatch=gh_game_services_r700_area_dispatch,.spawn=gh_game_services_r700_action_offer};
        const gh_scene_at_step_callbacks r702={.context=h->services,.spawn=gh_game_services_r702_action_offer};
        const gh_scene_at_step_callbacks r600={.context=h->services,.spawn=gh_game_services_r600_action_offer};
        const gh_scene_at_step_callbacks r608={.context=h->services,.dispatch=gh_game_services_r608_area_dispatch,.spawn=gh_game_services_stage2_action_offer};
        const gh_scene_at_step_callbacks r603={.context=h->services,.spawn=gh_game_services_r603_action_offer};
        const gh_scene_at_step_callbacks r607={.context=h->services,.spawn=gh_game_services_r607_action_offer};
        const gh_scene_at_step_callbacks r606={.context=h->services,.dispatch=gh_game_services_r606_area_dispatch,.spawn=gh_game_services_r606_action_offer};
        const gh_scene_at_step_callbacks r802={.context=h->services,.dispatch=gh_game_services_r802_area_dispatch,.spawn=gh_game_services_stage2_action_offer};
        const gh_scene_at_step_callbacks r800={.context=h->services,.spawn=gh_game_services_r800_action_offer};
        const gh_scene_at_step_callbacks r605={.context=h->services,.spawn=gh_game_services_r605_action_offer};
        const gh_scene_at_step_callbacks stage2_jump={.context=h->services,.spawn=gh_game_services_stage2_action_offer};
        const gh_scene_at_step_callbacks default_jump={.context=h->services,.spawn=scene_default_jump_offer};
        const gh_scene_at_step_callbacks *callbacks =
            (h->work.room == 0 || h->work.room == 1) ? &stage2_jump :
            h->work.room == 0x100                                                ? &r100
            : h->work.room == 0x105                                              ? &r105
            : h->work.room == 0x101                                              ? &r101
            : h->work.room == 0x102                                              ? &r102
            : h->work.room == 0x605                                              ? &r605
            : (h->work.room == 0x103 || gh_room_side_boss_message(h->work.room)) ? &r103
            : h->work.room == 0x200                                              ? &r200
            : h->work.room == 0x201                                              ? &r201
            : h->work.room == 0x205                                              ? &r205
            : h->work.room == 0x204                                              ? &r204
            : h->work.room == 0x206                                              ? &r206
            : h->work.room == 0x608                                              ? &r608
            : h->work.room == 0x603                                              ? &r603
            : h->work.room == 0x607                                              ? &r607
            : h->work.room == 0x606                                              ? &r606
            : h->work.room == 0x600                                              ? &r600
            : h->work.room == 0x701                                              ? &r701
            : h->work.room == 0x409                                              ? &r409
            : h->work.room == 0x702                                              ? &r702
            : h->work.room == 0x802                                              ? &r802
            : h->work.room == 0x800                                              ? &r800
            : h->work.room == 0x700                                              ? &r700
            : (h->work.room == 0x203 || h->work.room == 0x205 || h->work.room == 0x300 ||
               h->work.room == 0x301 || h->work.room == 0x303 || h->work.room == 0x304 || h->work.room == 0x305 ||
               gh_room_exit_jump_index(h->work.room) >= 0)
                ? &stage2_jump
                : &default_jump;
        int original_return;
        gh_scene_at_status e=gh_scene_at_step_native_002c1618(s.scene_at,s.scene_tables,&s.title_player->view,
            &h->work,callbacks,&original_return,frontier);
        return e?GH_SCENE_STEP_CALLEE:GH_SCENE_STEP_OK;
    }else if(address==0x30f090){
        if(!h->object_step.live_bound){
            gh_object_move_bindings b={move_actor_view,move_actor_invoke,h,h->boot_reference,h->boot_reference_bytes};
            gh_object_step_status e=gh_game_object_step_bind_live(&h->object_step,&b);
            if(e){if(frontier)*frontier=address;return GH_SCENE_STEP_CALLEE;}
        }
        gh_object_step_status e=gh_game_move_objects_0030f090(&h->object_step,s.pools,&h->work,scene_profile_clock,h,frontier);
        return e?GH_SCENE_STEP_CALLEE:GH_SCENE_STEP_OK;
    }else if(address==0x30f650){
        if(!h->object_step.trans_live.invoke){
            gh_object_trans_bindings b={.invoke=trans_actor_invoke,.context=h,.scene_at=s.scene_at,.erase=trans_actor_erase};
            gh_object_step_status e=gh_game_object_step_bind_trans(&h->object_step,&b);
            if(e){if(frontier)*frontier=address;return GH_SCENE_STEP_CALLEE;}
        }
        gh_object_step_status e=gh_game_objects_trans_static_0030f650(&h->object_step,s.pools,&h->work,frontier);
        return e?GH_SCENE_STEP_CALLEE:GH_SCENE_STEP_OK;
    }else if(address==0x1601d8){
      const gh_save_map_bindings bindings = scene_save_map_bindings(h, &s);
      const int had_pause = h->id_global && h->id_global->pair[4].bound;
      const int had_map = h->id_global && h->id_global->pair[7].bound;
      const uint32_t picture = gh_game_children_picture_generation(h->game_children);
      gh_child_status e =
          gh_game_children_bound_move_001601d8(h->game_children, &bindings, scene_menu_cover, h, frontier);
      if ((h->id_global &&
           (had_pause != !!h->id_global->pair[4].bound || had_map != !!h->id_global->pair[7].bound)) ||
          picture != gh_game_children_picture_generation(h->game_children))
        ++h->mc_ui_epoch;
      return e ? GH_SCENE_STEP_CALLEE : GH_SCENE_STEP_OK;
    }else if(address==0x2c5470){
        gh_object_step_status e=gh_game_object_step_forward_scroll_002c5470(&h->object_step,s.pools,&h->work,frontier);
        return e?GH_SCENE_STEP_CALLEE:GH_SCENE_STEP_OK;
    }else if(address==0x307b28){
        uint64_t epoch=gh_game_services_ui_resource_epoch(h->services);
        if(h->visibility&&h->visibility_epoch!=epoch){gh_scene_visibility_destroy(h->visibility);h->visibility=NULL;h->visibility_completed=0;}
        if(!h->visibility){gh_scene_post_status e=gh_scene_visibility_create(&h->visibility);if(e){if(frontier)*frontier=address;return GH_SCENE_STEP_CALLEE;}h->visibility_epoch=epoch;}
        if(h->visibility_completed){gh_scene_post_status e=gh_scene_visibility_next_call(h->visibility);if(e){if(frontier)*frontier=address;return GH_SCENE_STEP_CALLEE;}h->visibility_completed=0;}
        gh_scene_visibility_bindings b={.scene={&h->work,s.pools,s.scene_tables,&h->game_init,camera,&s.title_player->view,GH_CAMERA_NATIVE_BINARY32_REFERENCE},
            .resolve_handle=visibility_actor_view,.mask_nodes=visibility_mask_nodes,.context=h};
        gh_scene_post_status e=gh_scene_visibility_step_00307b28(h->visibility,&b,frontier);
        if(!e)h->visibility_completed=1;
        return e?GH_SCENE_STEP_CALLEE:GH_SCENE_STEP_OK;
    }else if(address==0x2aefa8){
        gh_event_timing *timing=h->event_timing.count?&h->event_timing:NULL;
        gh_scene_ui_status e=gh_scene_message_update_with_timing_002aefa8(s.scene_ui,&h->work,timing,frontier);
        return e?GH_SCENE_STEP_CALLEE:GH_SCENE_STEP_OK;
    }else if(address==0x1fe748){
        gh_game_objects *objects=argument==0x580d20?s.objects:argument==0x5864e0?s.room_objects:0;
        if(!objects)return GH_SCENE_STEP_ARGUMENT;
        const gh_object_resource_bindings resources = {
            .dvd = &h->dvd,
            .sound_check = h->enemy_banks ? gh_enemy_se_object_sound_check : NULL,
            .sound_context = h->enemy_banks
        };
        gh_object_status e=gh_game_objects_update_bound_001fe748(objects,&resources,frontier);
        return e?GH_SCENE_STEP_CALLEE:GH_SCENE_STEP_OK;
    }else if(address==0x2d7560){
        const void *parts[255];
        gh_light_player_parts player;
        gh_light_move_bindings bindings={.scene_at=s.scene_at,.actor_view=light_actor_view,.context=h,
            .player=s.title_player->ready?&s.title_player->view:NULL,.world_random=&h->game_init.random,
            .filters=s.filters};
        if(s.world_light&&(s.world_light->scalar[0x16284]&0x10u)&&scene_player_light_parts(&s,parts,&player))
            bindings.parts=&player;
        gh_light_status e=gh_game_world_light_move_native_002d7560(s.world_light,&h->work,s.pools,&bindings,GH_CAMERA_NATIVE_BINARY32_REFERENCE);
        if(e&&frontier)*frontier=s.world_light->frontier?s.world_light->frontier:address;
        return e?GH_SCENE_STEP_CALLEE:GH_SCENE_STEP_OK;
    }else if(address==0x2ca518){
        gh_sound_scene_status e=gh_sound_spatial_step_002ca518(s.sound_scene,h->voices,&h->work,&h->game_init,
            camera,&s.title_player->view,GH_CAMERA_NATIVE_BINARY32_REFERENCE,frontier);
        return e?GH_SCENE_STEP_CALLEE:GH_SCENE_STEP_OK;
    }else if(address==0x140e58||address==0x1410a8){
        gh_cockpit_gameplay_bindings gameplay={.init=&h->game_init,.player=s.title_player->ready?&s.title_player->view:NULL,
            .pools=s.pools,.camera=camera,.resolve_handle=cockpit_actor_view,.context=h,.player_known=(uint8_t)(s.title_player->ready!=0),.room=s.room_state};
        gh_id_error bound=gh_game_cockpit_bind_gameplay(s.cockpit,&gameplay);
        if(bound){if(frontier)*frontier=address;return GH_SCENE_STEP_CALLEE;}
        gh_cockpit_frame_callbacks callbacks={.context=h,.trans=scene_cockpit_trans,.set_draw_order=scene_cockpit_order,
            .save={h->save_bytes,sizeof(h->save_bytes)},.fan=scene_cockpit_fan,.radar=scene_cockpit_radar,
            .scenario_mode14=s.scenario_bytes_size>0x14?s.scenario_bytes+0x14:NULL,
            .game_over_sound=scene_game_over_sound,.game_over_fade=scene_game_over_fade,
            .game_over_timeout=scene_game_over_timeout,.game_over_retry=scene_game_over_retry,
            .game_over_return_title=scene_game_over_return_title,.rank_sound=scene_cockpit_rank_sound,.menu=&h->menu};
        gh_id_error e=address==0x140e58?gh_game_cockpit_move_00140e58(s.cockpit,&h->work,&callbacks):gh_game_cockpit_trans_001410a8(s.cockpit,&h->work,&callbacks);
        if(e&&frontier)*frontier=gh_game_cockpit_frontier(s.cockpit);
        return e?GH_SCENE_STEP_CALLEE:GH_SCENE_STEP_OK;
    }else if(address==0x1538f0){
        gh_camera_projection_display display={&h->display.screen_width,&h->display.screen_height_bits,
            &h->display.pixel_aspect_bits,&h->display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
        gh_camera_status e=gh_game_render_projection_001538f0(&h->render_projection,camera,&display,frontier);
        return e?GH_SCENE_STEP_CALLEE:GH_SCENE_STEP_OK;
    }else if(address==0x2c54e8){
        gh_render_step_status e=gh_render_draw_init_002c54e8(&h->draw_env);
        if(e&&frontier)*frontier=address;
        return e?GH_SCENE_STEP_CALLEE:GH_SCENE_STEP_OK;
    }else if(address==0x2c3818)return GH_SCENE_STEP_OK; /*actualJRRA/NOP*/
    else if(address==0x2af028){
        gh_id_view palette={0};
        (void)gh_id_text_palette_from_elf(h->boot_reference,h->boot_reference_bytes,&palette);
        if(h->work.room==0x104&&!s.scene_ui->caption_texture.bytes){
            gh_bundle core;
            const loaded_bundle *boot=&h->bundles[0];
            if(boot->allocation.pointer==h->task.core_data&&
               gh_bundle_open(boot->allocation.pointer,boot->bytes,&core)==GH_BUNDLE_OK)
                (void)gh_bundle_find(&core,"TM3",0,&s.scene_ui->caption_texture);
        }
        gh_scene_ui_status e=gh_scene_message_render_002af028(s.scene_ui,&h->work,&h->font,&h->display,
            palette,h->scene_ui.message,h->scene_ui.context,frontier);
        return e?GH_SCENE_STEP_CALLEE:GH_SCENE_STEP_OK;
    }else if(address==0x2fb310){
        if(!h->effects_trans.identity||h->effects_trans.complete){
            gh_effect_status begin=gh_effects_trans_begin_002fb310(&h->effects_trans);
            if(begin){if(frontier)*frontier=address;return GH_SCENE_STEP_CALLEE;}
        }
        gh_effects_trans_bindings b={.storage={.effects=s.effects,.esp=s.scene_buffer_a,.esp_bytes=s.scene_buffer_a_size,
            .emitters=s.scene_buffer_b,.emitter_bytes=s.scene_buffer_b_size,.actor_match=gh_effect_create_actor_match,.context=s.effects},
            .work=&h->work,.globals=&h->effects_globals,.display=&h->display,.policy=GH_STATIC_BINARY32_REFERENCE,.cvt_policy=GH_FRAME_CHOP_REFERENCE,
            .emit=h->effect_emit,.context=h->effect_context,.camera=camera,.init=&h->game_init,.textures=h->game_stage.textures,
            .model_effect=s.model_effect,.scene_tables=s.scene_tables};
        gh_effect_status e=gh_game_effects_trans_002fb310(&h->effects_trans,&b);
        if(e&&frontier)*frontier=h->effects_trans.frontier?h->effects_trans.frontier:address;
        return e?GH_SCENE_STEP_CALLEE:GH_SCENE_STEP_OK;
    }else if(address==0x160b90){
      const gh_cockpit_frame_callbacks pause = {.context = h,
                                                .trans = scene_cockpit_trans,
                                                .fan = scene_cockpit_fan,
                                                .save = {h->save_bytes, sizeof h->save_bytes}};
      gh_child_status e = gh_game_children_draw_with_menus_00160b90(
          h->game_children, &h->work, &h->draw_env, scene_menu_cover, scene_save_map_trans, &pause, h,
          frontier);
      return e ? GH_SCENE_STEP_CALLEE : GH_SCENE_STEP_OK;
    }else if(address==0x2bf2d0){
        if(h->scene_aux.save_load[0]==3)
            aux=gh_scene_cursor_save_step_002bf478(&h->scene_aux,&h->work,scene_start_save,h);
        else aux=gh_scene_cursor_step_002bf2d0(&h->scene_aux,&h->work,scene_start_title_load,h);
        if(h->loaded_room.stage||(aux==GH_AUX_UNSUPPORTED&&h->scene_aux.frontier==0x2bf568)){
            const gh_game_door_bindings door=scene_door_bindings(h,&s);
            const gh_checkpoint_bindings checkpoint=scene_checkpoint_bindings(h,&s);
            const gh_scene_loaded_room_bindings bindings={
                .door_bindings=&door,.door=s.door,.checkpoint=s.checkpoint,
                .checkpoint_bindings=&checkpoint,.bgm=h->bgm,.sound=&h->sound_control
            };
            aux=gh_scene_cursor_loaded_room_002bf568(&h->scene_aux,&h->loaded_room,&bindings);
        }
    }else if(address==0x30f228){
        gh_effects_frame_bindings b = effects_frame_bindings(h, &s);
        if(b.storage.effects&&b.storage.effects->ready){
            gh_effect_status bound=gh_effect_create_bind_trail_pools(b.storage.effects,s.pools);
            if(bound){if(frontier)*frontier=address;return GH_SCENE_STEP_CALLEE;}
        }
        gh_effect_status e=gh_game_effects_frame_update_0030f228(&h->effects_frame,&b);
        if(e&&frontier)*frontier=h->effects_frame.frontier?h->effects_frame.frontier:address;
        if(e)return GH_SCENE_STEP_CALLEE;
        uint32_t collected_frontier=0;
        gh_game_services_status collected=gh_game_services_collect_deferred_enemies(h->services,&collected_frontier);
        if(collected&&frontier)*frontier=collected_frontier?collected_frontier:address;
        return collected?GH_SCENE_STEP_CALLEE:GH_SCENE_STEP_OK;
    }
    else if(address==0x1ffe10){
        const gh_save_map_bindings map=scene_save_map_bindings(h,&s);
        const gh_door_save_prompt save_prompt={h->game_children,&map,&h->sound_control,scene_save_map_scenario_end,h};
        gh_game_door_bindings b=scene_door_bindings(h,&s);
        b.save_prompt=&save_prompt;
        gh_door_status e=gh_game_door_step_001ffe10(s.door,&b);
        if(e&&frontier)*frontier=s.door->frontier;return e?GH_SCENE_STEP_CALLEE:GH_SCENE_STEP_OK;
    }
    else if(address==0x138fc8){
        gh_camera_projection_display display={&h->display.screen_width,&h->display.screen_height_bits,
            &h->display.pixel_aspect_bits,&h->display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
        gh_game_fixed_camera *fixed=gh_game_services_active_fixed_camera(h->services);
        if(fixed){const gh_camera_status status=gh_game_fixed_camera_step_00138fc8(fixed,s.pl_camera,&h->game_init,s.acd,&s.title_player->view,&h->work,&display,frontier);return status?GH_SCENE_STEP_CALLEE:GH_SCENE_STEP_OK;}
        gh_game_devil_camera *devil=gh_game_services_active_devil_camera(h->services);
        if(devil){
            const gh_camera_status status=gh_game_devil_camera_step_00138fc8(devil,s.pl_camera,&h->game_init,
                s.acd,&s.title_player->view,&h->work,&display,frontier);
            return status?GH_SCENE_STEP_CALLEE:GH_SCENE_STEP_OK;
        }
        gh_camera_status e=GH_CAMERA_OK;uint32_t pc=0;
        if(!h->camera_update_stage){
            e=gh_game_camera_step_follow_00138fc8(s.pl_camera,&h->game_init,s.acd,&s.title_player->view,
                &h->work,&h->camera_follow,s.scene_tables,NULL,NULL,&pc);
            if(e==GH_CAMERA_UNSUPPORTED&&pc==0x13a3c0)h->camera_update_stage=1;
            else if(e==GH_CAMERA_UNSUPPORTED&&pc==0x138558)h->camera_update_stage=2;
            else if(e==GH_CAMERA_UNSUPPORTED&&pc==0x138740)h->camera_update_stage=3;
            else {if(frontier)*frontier=pc;return e?GH_SCENE_STEP_CALLEE:GH_SCENE_STEP_OK;}
            e=GH_CAMERA_OK; /* the exact continuation below now supplies it */
        }
        if(h->camera_update_stage==1){
            const gh_player_target_bindings targets=gh_game_services_scene_targets(h->services);
            e=gh_game_camera_finish_follow_target_00139c88(&h->camera_envelope,&h->camera_follow,
                &targets,&h->game_init,&h->frame_random,&pc);
            if(!e)h->camera_update_stage=2;
        }
        if(!e&&h->camera_update_stage==2){e=gh_game_camera_shake_step_00138558(s.pl_camera,&pc);if(!e)h->camera_update_stage=3;}
        if(!e&&h->camera_update_stage==3){e=gh_game_camera_project_00138740(s.pl_camera,&display,&pc);if(!e)h->camera_update_stage=0;}
        if(frontier)*frontier=pc;return e?GH_SCENE_STEP_CALLEE:GH_SCENE_STEP_OK;
    }else {if(frontier)*frontier=address;return GH_SCENE_STEP_UNSUPPORTED;}
    if(aux&&frontier)*frontier=h->scene_aux.frontier?h->scene_aux.frontier:address;
    return aux?GH_SCENE_STEP_CALLEE:GH_SCENE_STEP_OK;
}
#ifdef GH_NATIVE_STARTUP_QA
static int qa_actor_qpc(void *context,uint64_t *out)
{
    (void)context;LARGE_INTEGER value;if(!QueryPerformanceCounter(&value)||value.QuadPart<0)return 0;
    *out=(uint64_t)value.QuadPart;return 1;
}
static gh_scene_step_status scene_consumer(void *context,uint32_t address,uint32_t argument,uint32_t *frontier)
{
    gh_startup_host *h=context;
    if(!h->qa_scene_timing.enabled)return scene_consumer_body(context,address,argument,frontier);
    unsigned row=0;
    while(row<h->qa_scene_timing.used&&h->qa_scene_timing.rows[row].address!=address)++row;
    if(row==h->qa_scene_timing.used){
        if(row==128){++h->qa_scene_timing.dropped;return scene_consumer_body(context,address,argument,frontier);}
        h->qa_scene_timing.rows[row].address=address;++h->qa_scene_timing.used;
    }
    ++h->qa_scene_timing.rows[row].calls;
    LARGE_INTEGER start,end;
    const int measured=QueryPerformanceCounter(&start);
    const uint32_t parent_scene=h->qa_scene_timing.current_scene;h->qa_scene_timing.current_scene=address;
    gh_qa_actor_timing *previous_timing=NULL;
    const uint32_t previous_actor_scene=h->qa_actor_timing.scene;
    if(h->qa_actor_timing_enabled){
        h->qa_actor_timing.clock=qa_actor_qpc;h->qa_actor_timing.scene=address;
        previous_timing=gh_qa_actor_timing_set(&h->qa_actor_timing);
    }
    const gh_scene_step_status result=scene_consumer_body(context,address,argument,frontier);
    if(h->qa_actor_timing_enabled){gh_qa_actor_timing_set(previous_timing);h->qa_actor_timing.scene=previous_actor_scene;}
    h->qa_scene_timing.current_scene=parent_scene;
    ++h->qa_scene_timing.rows[row].completed;
    if(measured&&QueryPerformanceCounter(&end)&&end.QuadPart>=start.QuadPart){
        const LONGLONG elapsed=end.QuadPart-start.QuadPart;
        h->qa_scene_timing.rows[row].elapsed+=elapsed;
        if(elapsed>h->qa_scene_timing.rows[row].maximum)h->qa_scene_timing.rows[row].maximum=elapsed;
    }else ++h->qa_scene_timing.clock_errors;
    return result;
}
static void qa_report_cpu_scene_timing(gh_startup_host *h)
{
    if(!h->qa_scene_timing.enabled)return;
    if(h->qa_actor_timing_enabled){
        static const uint32_t entries[6]={0x158328,0x149eb8,0x14a038,0x14a3e8,0x14efa8,0x14ac90};
        const double frequency=(double)h->qa_scene_timing.frequency.QuadPart;
        fprintf(stderr,"QA_CPU_ACTOR_PHASE_SUMMARY {\"schema\":1,\"dropped\":%llu,\"clock_errors\":%llu,\"open_depth\":%u,\"measurement\":\"inclusive returned function wall time; self excludes nested measured functions; includes failed returns and QPC overhead; do not sum parent and child totals\"}\n",
            (unsigned long long)h->qa_actor_timing.dropped,(unsigned long long)h->qa_actor_timing.clock_errors,h->qa_actor_timing.depth);
        for(unsigned i=0;i<GH_QA_ACTOR_TIMING_ROWS;i++){
            const gh_qa_actor_timing_row *r=&h->qa_actor_timing.rows[i];if(!r->calls)continue;
            fprintf(stderr,"QA_CPU_ACTOR_PHASE_TIMING {\"scene\":\"%s\",\"entry\":\"%08X\",\"calls\":%llu,\"returned\":%llu,\"failed\":%llu,\"inclusive_seconds\":%.9f,\"self_seconds\":%.9f,\"max_seconds\":%.9f}\n",
                i<6?"0030F090":i<12?"0030F650":"other",entries[i%6],(unsigned long long)r->calls,
                (unsigned long long)r->returned,(unsigned long long)r->failed,(double)r->inclusive/frequency,(double)r->self/frequency,(double)r->maximum/frequency);
        }
    }
    unsigned char reported[128]={0};
    LONGLONG parent=0,self_total=0;
    for(unsigned i=0;i<h->qa_scene_timing.used;++i)
        if(h->qa_scene_timing.rows[i].address==0x30f090)parent=h->qa_scene_timing.rows[i].elapsed;
    for(unsigned i=0;i<h->qa_scene_timing.actor_used;++i)self_total+=h->qa_scene_timing.actors[i].self;
    const double frequency=(double)h->qa_scene_timing.frequency.QuadPart;
    fprintf(stderr,"QA_CPU_ACTOR_MOVE_SUMMARY {\"schema\":1,\"entries\":%u,\"parent_address\":\"0030F090\","
        "\"parent_seconds\":%.9f,\"outer_actor_seconds\":%.9f,\"actor_self_seconds\":%.9f,"
        "\"parent_other_seconds\":%.9f,\"dropped_calls\":%llu,\"clock_errors\":%llu,"
        "\"measurement\":\"QPC wall time only inside30F090 move_actor_invoke; includes render-provider setup and native service dispatch; self subtracts nested actor invocations; parent_other subtracts only outer actors; do not add parent and child totals; excludes observers outside30F090\"}\n",
        h->qa_scene_timing.actor_used,(double)parent/frequency,(double)h->qa_scene_timing.actor_root_elapsed/frequency,
        (double)self_total/frequency,(double)(parent-h->qa_scene_timing.actor_root_elapsed)/frequency,
        (unsigned long long)h->qa_scene_timing.actor_dropped,(unsigned long long)h->qa_scene_timing.actor_clock_errors);
    for(unsigned rank=0;rank<h->qa_scene_timing.actor_used;++rank){
        unsigned best=128;
        for(unsigned i=0;i<h->qa_scene_timing.actor_used;++i)
            if(!reported[i]&&(best==128||h->qa_scene_timing.actors[i].self>h->qa_scene_timing.actors[best].self))best=i;
        reported[best]=1;
        fprintf(stderr,"QA_CPU_ACTOR_MOVE_TIMING {\"rank\":%u,\"original_entry\":\"%08X\",\"calls\":%llu,\"completed\":%llu,"
            "\"self_seconds\":%.9f,\"inclusive_seconds\":%.9f,\"max_inclusive_seconds\":%.9f}\n",rank+1,
            h->qa_scene_timing.actors[best].entry,(unsigned long long)h->qa_scene_timing.actors[best].calls,
            (unsigned long long)h->qa_scene_timing.actors[best].completed,(double)h->qa_scene_timing.actors[best].self/frequency,
            (double)h->qa_scene_timing.actors[best].elapsed/frequency,(double)h->qa_scene_timing.actors[best].maximum/frequency);
    }
    memset(reported,0,sizeof(reported));
    fprintf(stderr,"QA_CPU_SCENE_TIMING_SUMMARY {\"schema\":1,\"addresses\":%u,\"reported_limit\":16,"
        "\"dropped_calls\":%llu,\"clock_errors\":%llu,\"qpc_frequency\":%lld,"
        "\"measurement\":\"inclusive wall time for returned scene callbacks; includes scheduling and QPC overhead; pending calls untimed\"}\n",
        h->qa_scene_timing.used,(unsigned long long)h->qa_scene_timing.dropped,
        (unsigned long long)h->qa_scene_timing.clock_errors,(long long)h->qa_scene_timing.frequency.QuadPart);
    for(unsigned rank=0;rank<16&&rank<h->qa_scene_timing.used;++rank){
        unsigned best=128;
        for(unsigned i=0;i<h->qa_scene_timing.used;++i)
            if(!reported[i]&&(best==128||h->qa_scene_timing.rows[i].elapsed>h->qa_scene_timing.rows[best].elapsed))best=i;
        reported[best]=1;
        fprintf(stderr,"QA_CPU_SCENE_TIMING {\"rank\":%u,\"address\":\"%08X\",\"calls\":%llu,\"completed\":%llu,"
            "\"seconds\":%.9f,\"max_seconds\":%.9f}\n",rank+1,h->qa_scene_timing.rows[best].address,
            (unsigned long long)h->qa_scene_timing.rows[best].calls,(unsigned long long)h->qa_scene_timing.rows[best].completed,
            (double)h->qa_scene_timing.rows[best].elapsed/(double)h->qa_scene_timing.frequency.QuadPart,
            (double)h->qa_scene_timing.rows[best].maximum/(double)h->qa_scene_timing.frequency.QuadPart);
    }
}
#endif
static int on_owner(const gh_startup_host *h)
{return GetCurrentThreadId()==h->owner_thread && IsThreadAFiber() && GetCurrentFiber()==h->owner_fiber;}
static int failure(gh_startup_host *h,gh_host_error error,int detail)
{h->error=error;h->subsystem_error=detail;return (int)error;}
static int entry_frontier(gh_startup_host *h,uint32_t address,const char *module,int detail)
{h->unavailable_entry=address;h->frontier_module=module;return failure(h,GH_HOST_ENTRY_UNAVAILABLE,detail);}
static char *copy_string(const char *s)
{size_t n=strlen(s)+1;char *p=malloc(n);if(p)memcpy(p,s,n);return p;}
static gh_game_event_status event_prefetch(void *context,const gh_event_audio_prefetch_request *request,uint32_t *frontier)
{
    gh_bgm_requests *pool=context;
    gh_bgm_status status=gh_bgm_event_prefetch_002d1c78(pool,request);
    if(frontier)*frontier=status?gh_bgm_requests_frontier(pool):0;
    return status==GH_BGM_OK?GH_EVENT_OK:status==GH_BGM_UNSUPPORTED?GH_EVENT_UNSUPPORTED:GH_EVENT_CALLEE;
}
static int initialize_native_bgm(gh_startup_host *h)
{
    gh_adx_key key;gh_adx_error decoded;gh_bgm_status status;
    uint64_t bytes=gh_disc_boot_elf_size(h->disc);void *elf;
    if(h->bgm)return failure(h,GH_HOST_AUDIO,GH_BGM_BUSY);
    if(!bytes||bytes>SIZE_MAX)return failure(h,GH_HOST_DISC,GH_ADX_BOUNDS);
    elf=malloc((size_t)bytes);if(!elf)return failure(h,GH_HOST_MEMORY,GH_ADX_MEMORY);
    if(gh_disc_read_boot_elf(h->disc,0,elf,(size_t)bytes)!=GH_DISC_OK){free(elf);return failure(h,GH_HOST_DISC,GH_ADX_BOUNDS);}
    h->boot_reference=elf;h->boot_reference_bytes=(size_t)bytes;
    decoded=gh_adx_key_from_elf(elf,(size_t)bytes,&key);
    gh_game_event_status event_status=gh_game_event_from_elf(&h->event,elf,(size_t)bytes);
    if(!event_status)event_status=gh_game_event_config_from_elf(&h->event_config,elf,(size_t)bytes);
    if(!event_status)event_status=gh_game_event_set_stage(&h->event,0,event_start_stage,h);
    if(!event_status)event_status=gh_game_event_set_stage(&h->event,1,event_clear_stage,h);
    if(!event_status)event_status=gh_game_event_set_stage(&h->event,2,event_create_stage,h);
    if(!event_status)event_status=gh_game_event_set_stage(&h->event,3,event_play_stage,h);
    if(!event_status)event_status=gh_game_event_set_stage(&h->event,4,event_release_stage,h);
    gh_display_status display_status=gh_display_state_from_elf(&h->display,elf,(size_t)bytes);
    if(!display_status)display_status=gh_display_static_initialize_002a48a8(&h->display,1,0xffff);
    if(!display_status)display_status=gh_screen_textures_initialize_0030cf10(&h->screen_textures,&h->display);
    if(!display_status&&h->display_initialize){uint32_t frontier=0;
        gh_id_error id=h->display_initialize(h->display_initialize_context,&h->screen_textures,&frontier);
        if(id)return entry_frontier(h,frontier?frontier:0x30cf10,0,id);
    }
    gh_render_step_status env_status=gh_render_draw_env_from_elf(&h->draw_env,elf,(size_t)bytes);
    gh_scene_mesh_status factory_status=gh_scene_mesh_factory_serial_from_elf(elf,(size_t)bytes,&h->factory_serial);
    uint32_t camera_frontier=0;gh_camera_status camera_status=gh_game_camera_envelope_from_elf(&h->camera_envelope,elf,(size_t)bytes,&camera_frontier);
    gh_title_player_status player_vector_status=gh_player_shared_vector_from_elf(&h->player_shared_vector,elf,(size_t)bytes);
    gh_actor_model_status actor_light_status=gh_actor_light_globals_from_elf(&h->actor_light_globals,elf,(size_t)bytes);
    gh_hitarea_status hit_pause_status=gh_hitarea_pause_words_from_elf(elf,(size_t)bytes,h->player_hit_pause_words);
    gh_scene_placement_status door_shared_status=gh_om_door_shared_from_elf(&h->door_shared,elf,(size_t)bytes);
    gh_player_nodes_status node_names_status=gh_player_node_names_from_elf(&h->player_node_names,elf,(size_t)bytes);
    gh_actor_motion_status motion_globals_status=gh_motion_ik_globals_from_elf(&h->motion_ik_globals,elf,(size_t)bytes);
    gh_effect_status effects_status=gh_effects_frame_globals_from_elf(&h->effects_globals,elf,(size_t)bytes);
    gh_actor_model_status shadow_status=gh_shadow_templates_from_elf(&h->shadow_templates,elf,(size_t)bytes);
    gh_player_ground_status ground_status=gh_player_ground_globals_from_elf(&h->player_ground_globals,elf,(size_t)bytes);
    gh_player_opacity_status opacity_status=gh_player_opacity_globals_from_elf(&h->player_opacity_globals,elf,(size_t)bytes);
    gh_math_globals_status math_status=gh_game_math_globals_from_elf(&h->math_globals,elf,(size_t)bytes);
    if(!math_status)math_status=gh_game_math_static_initialize_003079c8(&h->math_globals,&h->work,1,0xffff);
    gh_dynamic_corner_status corner_status=gh_dynamic_corners_from_elf(&h->dynamic_corners,elf,(size_t)bytes);
    if(!corner_status)corner_status=gh_dynamic_corners_initialize_00133670(&h->dynamic_corners,1,0xffff);
    /* Actual constructor table3FC884/888 orders101E98->100FB8 before
     *107E20->107DE0. These persistent native owners are initialized once,
     * never rebuilt when a room or child model is created. */
    gh_cloth_status templates_status=gh_cloth_templates_from_elf(&h->cloth_templates,elf,(size_t)bytes);
    if(!templates_status)templates_status=gh_cloth_templates_initialize_00100fb8(&h->cloth_templates,1,0xffff);
    gh_cloth_status cloth_status=gh_cloth_runtime_from_elf(&h->cloth_globals,elf,(size_t)bytes);
    if(!cloth_status)cloth_status=gh_cloth_runtime_initialize_00107de0(&h->cloth_globals,1,0xffff);
    if(decoded)return failure(h,GH_HOST_AUDIO,decoded);
    if(event_status)return failure(h,GH_HOST_ASSET,event_status);
    if(display_status)return failure(h,GH_HOST_ASSET,display_status);
    if(env_status)return failure(h,GH_HOST_ASSET,env_status);
    if(factory_status)return failure(h,GH_HOST_ASSET,factory_status);h->factory_serial_ready=1;
    if(camera_status)return entry_frontier(h,camera_frontier,0,camera_status);
    if(player_vector_status)return failure(h,GH_HOST_ASSET,player_vector_status);
    if(actor_light_status)return failure(h,GH_HOST_ASSET,actor_light_status);
    if(hit_pause_status)return failure(h,GH_HOST_ASSET,hit_pause_status);
    if(door_shared_status)return failure(h,GH_HOST_ASSET,door_shared_status);
    if(node_names_status)return failure(h,GH_HOST_ASSET,node_names_status);
    if(motion_globals_status)return failure(h,GH_HOST_ASSET,motion_globals_status);
    if(math_status)return failure(h,GH_HOST_ASSET,math_status);
    if(ground_status)return failure(h,GH_HOST_ASSET,ground_status);
    if(effects_status)return failure(h,GH_HOST_ASSET,effects_status);
    if(shadow_status)return failure(h,GH_HOST_ASSET,shadow_status);
    if(opacity_status)return failure(h,GH_HOST_ASSET,opacity_status);
    if(corner_status)return failure(h,GH_HOST_ASSET,corner_status);
    if(templates_status)return failure(h,GH_HOST_ASSET,templates_status);
    if(cloth_status)return failure(h,GH_HOST_ASSET,cloth_status);
    /* CORE is loaded at sound startup. Its attached ADX clips can be
     * requested in the first room before any room-specific SE cue. */
    gh_voice_status voice=gh_se_voice_bind_external_adx(h->voices,h->disc,&h->sound_control,
        elf,(size_t)bytes);
    if(voice)return failure(h,GH_HOST_AUDIO,voice);
    status=gh_bgm_requests_create(h->audio,&h->sound_control,h->disc,h->heap,&h->bgm);
    if(!status)status=gh_bgm_requests_enable_native(h->bgm,&key,h->continuation.muted,GH_BGM_GAIN_NATIVE_DB_REFERENCE);
    if(status)return failure(h,GH_HOST_AUDIO,status);
    gh_game_event_status audio=gh_event_audio_channel1_bind_prefetch(&h->event_audio,event_prefetch,h->bgm);
    if(!audio)audio=gh_event_audio_channel1_bind_lifecycle(&h->event_audio,h->bgm);
    if(audio)return failure(h,GH_HOST_AUDIO,audio);
    status=gh_bgm_event_enable_output(h->bgm);
    return status?failure(h,GH_HOST_AUDIO,status):0;
}
static int sound_startup(void *context)
{
    gh_startup_host *h=context;
    /* Warm2C9F58 already rearmed these SAME native engines. Only the
     * original2CA798 resources are reloaded, never cold native registrations. */
    if(h->voices){
        gh_sound_exit_status reload=gh_sound_startup_reload_002ca798(&h->warm_sound,
            &h->sound_exit,&h->event_audio,h->disc);
        if(reload)return entry_frontier(h,reload==GH_SOUND_EXIT_ARGUMENT?0x2ca798:
            (h->sound_exit.frontier?h->sound_exit.frontier:0x2ca798),0,
            reload==GH_SOUND_EXIT_ARGUMENT?(int)reload:(h->sound_exit.detail?h->sound_exit.detail:(int)reload));
        return 0;
    }
    gh_audio_status e=gh_audio_startup_load(h->audio,h->disc);
    if(e)return failure(h,GH_HOST_AUDIO,(int)e);
    if(!h->sound_control.initialized){gh_voice_status se=gh_sound_control_from_startup(&h->sound_control,h->disc,h->audio);if(se)return failure(h,GH_HOST_AUDIO,se);}
    if(!h->event_audio.control){
        gh_game_event_status audio=gh_event_audio_channel1_bind(&h->event_audio,&h->sound_control,&h->dvd,h->heap);
        if(!audio)audio=gh_event_audio_channel1_bind_registry(&h->event_audio,h->audio);
        if(audio)return failure(h,GH_HOST_AUDIO,audio);
    }
    if(!h->sound_scene.startup_bound){
        gh_sound_scene_status scene=gh_sound_scene_from_startup(&h->sound_scene,&h->sound_control,h->audio);
        if(scene)return failure(h,GH_HOST_AUDIO,scene);
    }
    if(h->continuation.enabled){
        gh_se_mix mix;int32_t native=0;gh_voice_status se;
        se=gh_audio_output_create(&h->audio_output,&native);
        if(se)return failure(h,GH_HOST_AUDIO,native?native:(int)se);
        se=gh_audio_output_set_gain(h->audio_output,h->continuation.muted?0.0f:1.0f);
        if(!se)se=gh_se_mix_boot_defaults_002c9e78(&mix,h->work.flags,h->continuation.audio_dsp_policy);
        if(!se)se=gh_se_voice_create(h->audio,h->audio_output,&mix,&h->voices);
        if(!se)se=gh_se_voice_bind_effect_config(h->voices,&h->sound_control.effects);
        if(!se)se=gh_se_voice_bind_pitch_reference(h->voices,h->disc);
        if(se)return failure(h,GH_HOST_AUDIO,se);
        if(initialize_native_bgm(h))return (int)h->error;
    }
    if(!h->enemy_banks){
        gh_enemy_se_bindings b={.control=&h->sound_control,.registry=h->audio,.disc=h->disc,.dvd=&h->dvd,
            .default_heap=h->heap,.room_heap=h->heap,.voices=h->voices};
        gh_enemy_se_status bank=gh_enemy_se_banks_from_startup(&b,&h->enemy_banks);
        if(bank)return failure(h,GH_HOST_AUDIO,bank);
    }
    return 0;
}
static int read_alloc(void *context,const char *path,void **out,int32_t *job)
{
    gh_startup_host *h=context;loaded_bundle *b;size_t index;gh_disc_entry entry;
    uint32_t id;
    if(!out || !job || h->bundle_count>=2)return failure(h,GH_HOST_ARGUMENT,0);
    if(gh_disc_find(h->disc,path,&index)!=GH_DISC_OK ||
       gh_disc_entry_at(h->disc,index,&entry)!=GH_DISC_OK || entry.size>SIZE_MAX)
        return failure(h,GH_HOST_DISC,0);
    b=&h->bundles[h->bundle_count];
    id=gh_dvd_read_alloc(&h->dvd,path,&b->allocation,h->heap,0,0,0,0);
    if(!id)return failure(h,GH_HOST_DISC,(int)h->dvd.last_error);
    b->bytes=(size_t)entry.size;++h->bundle_count;
    *out=b->allocation.pointer;
    /* Preserve a32-bit job token without signed conversion assumptions. */
    memcpy(job,&id,sizeof(id));return 0;
}
static int wait_frame(void *context,int32_t job)
{
    gh_startup_host *h=context;uint32_t id;gh_dvd_error e;
    memcpy(&id,&job,sizeof(id));
    e=gh_dvd_check_wait_frame(&h->dvd,id,h->threads);
    return e?failure(h,GH_HOST_DISC,(int)e):0;
}
static loaded_bundle *language_bundle(gh_startup_host *h,const gh_startup_task *task)
{
    unsigned i;
    for(i=0;i<h->bundle_count;++i) {
        loaded_bundle *b=&h->bundles[i];
        if(b->allocation.pointer==task->language_data) {
            if(!b->opened) {
                gh_bundle_error e=gh_bundle_open(b->allocation.pointer,b->bytes,&b->view);
                if(e) {failure(h,GH_HOST_ASSET,(int)e);return 0;}
                b->opened=1;
            }
            return b;
        }
    }
    failure(h,GH_HOST_ASSET,GH_BUNDLE_NOT_FOUND);return 0;
}
static int bind_fonts(void *context,gh_startup_task *task)
{
    gh_startup_host *h=context;loaded_bundle *b=language_bundle(h,task);gh_font_error e;
    if(!b)return (int)h->error;
    e=gh_font_initialize(&h->font,&b->view,h->work.language);
    return e?failure(h,GH_HOST_ASSET,(int)e):0;
}
static int load_menu(void *context,gh_startup_task *task)
{
    gh_startup_host *h=context;loaded_bundle *b=language_bundle(h,task);gh_menu_error e;
    if(!b)return (int)h->error;
    e=gh_menu_load_tables_002ae990(&h->menu,&b->view);
    return e?failure(h,GH_HOST_ASSET,(int)e):0;
}
static int bind_id(void *context,gh_startup_task *task)
{
    gh_startup_host *h=context;gh_menu_error e;(void)task;
    e=gh_id_bind_global(&h->id_global,&h->id);
    return e?failure(h,GH_HOST_ASSET,(int)e):0;
}
static int find_id(void *context,void *data,const char *name,int32_t index,void **result)
{
    gh_startup_host *h=context;loaded_bundle *b;gh_bundle_error e;
    if(!result || data!=h->task.language_data || index<0)
        return failure(h,GH_HOST_ARGUMENT,0);
    b=language_bundle(h,&h->task);if(!b)return (int)h->error;
    e=gh_bundle_find(&b->view,name,(uint32_t)index,&h->idd);
    if(e)return failure(h,GH_HOST_ASSET,(int)e);
    *result=(void *)h->idd.bytes;return 0;
}
static int init_id(void *context,void *data)
{
    gh_startup_host *h=context;gh_menu_error e;
    if(!h->id_global || data!=h->idd.bytes)return failure(h,GH_HOST_ARGUMENT,0);
    e=gh_id_system_init_002acc70(h->id_global,&h->idd);
    if(e)return failure(h,GH_HOST_ASSET,(int)e);
    {gh_id_error status=gh_id_runtime_create(h->id_global,1,&h->id_runtime);
     return status?failure(h,GH_HOST_ASSET,(int)status):0;}
}
static int game_cover(void *context,gh_game_loop *loop)
{
    gh_startup_host *h=context;(void)loop;
    return (int)gh_game_gate_002a6ca8(&h->game_gate);
}
static int game_modal(void *context,gh_game_loop *loop)
{
    gh_startup_host *h=context;(void)loop;
    return (int)gh_game_gate_002a6da8(&h->game_gate);
}
static int game_initialize(void *context,gh_game_loop *loop)
{
    gh_startup_host *h=context;
    gh_core_save_view save={h->save_bytes,sizeof(h->save_bytes)};
    /* The new Main clears game_state before dispatching state 0. Its first
     * state 1 may reuse the same Cockpit and UI manager from the old Main. */
    if(h->warm_root_stage==11){
        gh_game_services_status ready=gh_game_services_prepare_main_reentry(h->services);
        if(ready){
            h->unavailable_entry=h->services?gh_game_services_frontier(h->services):0;
            if(!h->unavailable_entry)h->unavailable_entry=0x2a5b18;
            return failure(h,GH_HOST_ASSET,h->services?gh_game_services_detail(h->services):(int)ready);
        }
        h->warm_root_stage=0;
    }
    return (int)gh_game_init_002a5b18(&h->game_init,&h->work,
        &loop->game_state[0],&h->game_rate,save);
}
static int initialize_children(void *context,gh_stage_case1 *stage)
{
    gh_startup_host *h=context;gh_child_status e;(void)stage;
    if(!h->game_children) {
        e=gh_game_children_create(0,&h->game_children);
        if(e)return failure(h,GH_HOST_MEMORY,(int)e);
    }
    return (int)gh_game_children_initialize_0015fd98(h->game_children);
}
static int service_state(gh_startup_host *h,unsigned state)
{
    gh_game_services_status e;
    if(!h->services){
        loaded_bundle *language=language_bundle(h,&h->task);
        gh_game_services_bindings b;
        if(!language)return (int)h->error;
        memset(&b,0,sizeof(b));b.assets=&h->game_assets;b.loop=&h->game_loop;b.init=&h->game_init;
        b.stage=&h->game_stage;b.children=&h->game_children;b.object_step=&h->object_step;
        b.save=(gh_core_save_view){h->save_bytes,sizeof(h->save_bytes)};b.rate=&h->game_rate;
        b.effects_globals=&h->effects_globals;
        b.work=&h->work;b.threads=h->threads;b.id=&h->id;b.id_global=&h->id_global;b.runtime=&h->id_runtime;
        b.font=&h->font;b.menu=&h->menu;b.core_bin=h->bundles[0].allocation.pointer;
        b.core_bin_size=h->bundles[0].bytes;b.language=&language->view;
        b.sound_control=&h->sound_control;b.movie_pool=h->movies;
        b.save_cursor=&h->scene_aux;
        b.room_movie=(gh_movie_platform){h,movie_start,movie_status,NULL,movie_stop,NULL};
        b.fade=&h->fade;b.audio_registry=h->audio;b.em_set_first_byte=&h->em_set_first_byte;
        b.bgm_requests=h->bgm;
        b.sound_scene=&h->sound_scene;
        b.event=&h->event;b.event_reserve=&h->event_reserve;
        b.begin_indexed_jump=scene_request_indexed_jump;
        b.begin_event_room_jump=scene_request_room_jump;b.event_room_context=h;
        b.r007_background=r007_background_0015bcf0;b.r007_background_context=h;
        b.display=&h->display;
        b.screen_state_5cae40=&h->screen_state_5cae40;
        b.title_callbacks=(gh_r020_move_callbacks){.context=h,.draw_entry=scene_title_draw,.logo_se=scene_logo_se,
            .program_se=scene_program_se,.begin_room_jump=scene_begin_room_jump,.open_load=scene_open_load};
        b.title_reference_profile=&h->title_reference;
        b.factory_serial=h->factory_serial_ready?&h->factory_serial:0;
        b.boot_elf=h->boot_reference;b.boot_elf_bytes=h->boot_reference_bytes;
        b.start_loading_menu=scene_start_loading_menu;b.loading_context=h;
        b.camera_follow=&h->camera_follow;
        b.motion_camera=&h->event_camera;
        b.camera_envelope=&h->camera_envelope;
        b.player_shared_vector=&h->player_shared_vector;
        b.actor_light_globals=&h->actor_light_globals;
        b.frame_random=&h->frame_random;
        b.math_globals=&h->math_globals;b.player_ground_globals=&h->player_ground_globals;b.player_opacity_globals=&h->player_opacity_globals;b.voices=h->voices;
        b.door_shared=&h->door_shared;
        b.player_node_names=&h->player_node_names;b.motion_ik_globals=&h->motion_ik_globals;
        b.event_config=&h->event_config;b.packed=&h->mc_messages;
        b.enemy_banks=h->enemy_banks;
        b.cloth_templates=&h->cloth_templates;b.cloth_globals=&h->cloth_globals;
        e=gh_game_services_create(&b,&h->services);
        if(e)return failure(h,GH_HOST_ASSET,e);
#ifdef GH_NATIVE_STARTUP_QA
        if(h->qa_r105_exit_fixture)gh_game_services_qa_enable_r105_exit_fixture(h->services);
#endif
    }
    e=state==1?gh_game_services_state1(h->services):state==2?
        gh_game_services_state2(h->services):gh_game_services_state3(h->services);
    if(e==GH_SERVICES_FRONTIER)return entry_frontier(h,gh_game_services_frontier(h->services),gh_game_services_frontier_module(h->services),gh_game_services_detail(h->services));
    if(!e&&state==1&&!h->cockpit_frame_bound){
        gh_game_services_scene_view s;
        if(gh_game_services_get_scene_view(h->services,&s)!=GH_SERVICES_OK)return failure(h,GH_HOST_ASSET,GH_SERVICES_ARGUMENT);
        gh_id_error id=gh_game_cockpit_bind_frame_elf(s.cockpit,h->boot_reference,h->boot_reference_bytes);
        if(id)return failure(h,GH_HOST_ASSET,id);h->cockpit_frame_bound=1;
    }
    if(e){
        /* Preserve the actual failed callee for asset/ownership errors too;
         * only an unrecovered implementation is a FRONTIER phase. */
        h->unavailable_entry=gh_game_services_frontier(h->services);
        h->frontier_module=gh_game_services_frontier_module(h->services);
        return failure(h,GH_HOST_ASSET,gh_game_services_detail(h->services));
    }
    return 0;
}
static int initialize_state2(void *context,gh_game_loop *loop)
{gh_startup_host *h=context;(void)loop;return service_state(h,2);}
static int initialize_state3(void *context,gh_game_loop *loop)
{gh_startup_host *h=context;(void)loop;return service_state(h,3);}
static gh_scene_step_status scene_scenario_status(void *context,uint32_t *frontier)
{
    gh_startup_host *h=context;
    if(h->r100_exit.status){
        if(frontier)*frontier=h->r100_exit.frontier;
        return GH_SCENE_STEP_CALLEE;
    }
    return gh_game_services_task_status(h->services,frontier);
}
static gh_action_step_status room_r701_action(void *context,uint32_t entry,void *argument,uint32_t *frontier)
{
 gh_startup_host *host=context;
 if(entry==0x2dbe08)return gh_game_services_player_pickup_action_002dbe08(host->services,argument,frontier);
 if(entry==0x2dc078)return gh_game_services_player_raised_pickup_action_002dc078(host->services,argument,frontier);
 return gh_game_services_r701_area_action(host->services,entry,argument,frontier);
}

static gh_action_step_status room_r101_action(void *context,uint32_t entry,void *argument,
    uint32_t *frontier)
{
    gh_startup_host *h=context;
    if(entry==0x2dbe08)return gh_game_services_player_pickup_action_002dbe08(h->services,argument,frontier);
    if(entry==0x2dc078)return gh_game_services_player_raised_pickup_action_002dc078(h->services,argument,frontier);
    if(entry==0x2db978)return gh_game_services_r101_placed_item_action(h->services,argument,frontier);
    if(entry==0x1c20c8)return gh_game_services_r700_casket_action(h->services,argument,frontier);
    if(entry==0x2dba88)return gh_game_services_player_grenade_action_002dba88(h->services,argument,frontier);
    if(entry==0x2dc1d0)return gh_game_services_player_interact_action_002dc1d0(h->services,argument,frontier);
    if(entry==0x2c2138)return gh_game_services_r101_gate_action(h->services,argument,frontier);
    if(entry==0x2c2078){
        gh_game_services_scene_view scene;
        if(gh_game_services_get_scene_view(h->services,&scene))return GH_ACTION_STEP_ARGUMENT;
        const gh_game_door_bindings bindings=scene_door_bindings(h,&scene);
        return gh_game_services_room_jump_action(h->services,&bindings,argument,frontier);
    }
    *frontier=entry;
    return GH_ACTION_STEP_UNSUPPORTED;
}
static gh_action_step_status room_r100_action(void *context,uint32_t entry,void *argument,
    uint32_t *frontier)
{
    gh_startup_host *h=context;
    if(entry==0x2dbe08)return gh_game_services_player_pickup_action_002dbe08(h->services,argument,frontier);
    if(entry==0x2dc078)return gh_game_services_player_raised_pickup_action_002dc078(h->services,argument,frontier);
    if(entry==0x1bf7d8)return gh_game_services_r100_tutorial_action(h->services,argument,frontier);
    return gh_r100_exit_action_002c2138(&h->r100_exit,entry,argument,frontier);
}

static gh_action_step_status room_r102_r103_action(void *context,uint32_t entry,void *argument,
    uint32_t *frontier)
{
    gh_startup_host *host=context;
    if(entry==0x2dbe08)return gh_game_services_player_pickup_action_002dbe08(host->services,argument,frontier);
    if(entry==0x2dc078)return gh_game_services_player_raised_pickup_action_002dc078(host->services,argument,frontier);
    if(host->work.room==0x102&&entry==0x2c2138)
        return gh_game_services_r102_ticket_action(host->services,entry,argument,frontier);
    if(host->work.room==0x103&&entry==0x2c2330)
        return gh_game_services_r103_message_action(host->services,argument,frontier);
    *frontier=entry;
    if(entry!=0x2c2078)return GH_ACTION_STEP_UNSUPPORTED;
    gh_game_services_scene_view scene;
    if(gh_game_services_get_scene_view(host->services,&scene))return GH_ACTION_STEP_ARGUMENT;
    const gh_game_door_bindings bindings=scene_door_bindings(host,&scene);
    return gh_game_services_room_jump_action(host->services,&bindings,argument,frontier);
}

static gh_action_step_status room_default_jump_action(void *context, uint32_t entry, void *argument,
                                                      uint32_t *frontier)
{
  if (!frontier)
    return GH_ACTION_STEP_ARGUMENT;
  if (entry != 0x2c2078) {
    *frontier = entry;
    return GH_ACTION_STEP_UNSUPPORTED;
  }
  return room_r102_r103_action(context, entry, argument, frontier);
}

static gh_action_step_status room_stage2_action(void *,uint32_t,void *,uint32_t *);
static gh_action_step_status room_r603_action(void *context,uint32_t entry,void *argument,uint32_t *frontier)
{gh_startup_host*h=context;return entry==0x2c2138?gh_game_services_r603_area_action(h->services,entry,argument,frontier):room_stage2_action(context,entry,argument,frontier);}
static gh_action_step_status room_r607_action(void *context, uint32_t entry, void *argument,
                                              uint32_t *frontier)
{
  gh_startup_host *h = context;
  return entry == 0x2c2138 ? gh_game_services_r607_area_action(h->services, entry, argument, frontier)
                           : room_stage2_action(context, entry, argument, frontier);
}
static gh_action_step_status room_r606_action(void *context,uint32_t entry,void *argument,uint32_t *frontier)
{gh_startup_host*h=context;return entry==0x2c2138?gh_game_services_r606_area_action(h->services,entry,argument,frontier):room_stage2_action(context,entry,argument,frontier);}

static gh_action_step_status room_r600_action(void *context,uint32_t entry,void *argument,uint32_t *frontier)
{gh_startup_host*h=context;return entry==0x2c2138?gh_game_services_r600_area_action(h->services,entry,argument,frontier):room_stage2_action(context,entry,argument,frontier);}

static gh_action_step_status room_r700_action(void *context,uint32_t entry,void *argument,uint32_t *frontier)
{
    gh_startup_host *h=context;
    /* Original1C20C8 belongs to the real casket rather than an AT unit. */
    if(entry==0x1c20c8)return gh_game_services_r700_casket_action(h->services,argument,frontier);
    return gh_game_services_r700_area_action(h->services,entry,argument,frontier);
}

static gh_action_step_status room_r702_action(void *context,uint32_t entry,void *argument,uint32_t *frontier)
{
    gh_startup_host *h=context;
    return gh_game_services_r702_area_action(h->services,entry,argument,frontier);
}

static gh_action_step_status room_stage2_action(void *context,uint32_t entry,void *argument,
    uint32_t *frontier)
{
    gh_startup_host *host=context;
    if(entry==0x2376c0&&host->work.room==0x804)return gh_game_services_r804_prompt(host->services,argument,frontier);
    if(entry==0x1a4b90||entry==0x1a4bb0)return gh_game_services_om34f_action(host->services,entry,argument,frontier);

    if(entry==0x2dca58&&host->work.room==0x206&&!argument){
        gh_game_services_scene_view scene;
        if(gh_game_services_get_scene_view(host->services,&scene)||!scene.title_player||
           !scene.title_player->ready)return GH_ACTION_STEP_ARGUMENT;
        *frontier=0;
        return gh_player_step_up_002dca58(&scene.title_player->view,&host->game_init)?
            GH_ACTION_STEP_ARGUMENT:GH_ACTION_STEP_OK;
    }
    if (entry == 0x2c2330)
      return gh_game_services_r103_message_action(host->services, argument, frontier);
    if(entry==0x1c20c8&&(host->work.room==0x104||host->work.room==0x204||host->work.room==0x301||host->work.room==0x500))
        return gh_game_services_r700_casket_action(host->services,argument,frontier);
    if(entry==0x1e9f18&&host->work.room==0)
        return gh_game_services_r000_dograce_action(host->services,entry,argument,frontier);
    if(entry==0x2c2138)
        return gh_game_services_stage2_gate_action(host->services,entry,argument,frontier);
    if(entry!=0x2c2078){*frontier=entry;return GH_ACTION_STEP_UNSUPPORTED;}
    gh_game_services_scene_view scene;
    if(gh_game_services_get_scene_view(host->services,&scene))return GH_ACTION_STEP_ARGUMENT;
    const gh_game_door_bindings bindings=scene_door_bindings(host,&scene);
    return gh_game_services_room_jump_action(host->services,&bindings,argument,frontier);
}
static gh_action_step_status room_r005_action(void *context, uint32_t entry, void *argument, uint32_t *pc)
{
  gh_startup_host *h = context;
  return gh_game_services_r005_slot_action(h->services, entry, argument, pc);
}
static gh_action_step_status room_r001_action(void *context, uint32_t entry, void *argument,
                                              uint32_t *frontier)
{
  gh_startup_host *h = context;
  if (entry == 0xa30 || entry == 0xaf8 || entry == 0x1beb28)
    return gh_game_services_r001_table_action(h->services, entry, argument, frontier);
  return room_stage2_action(context, entry, argument, frontier);
}
static gh_action_step_status room_r800_action(void *context,uint32_t entry,void *argument,uint32_t *frontier)
{
    gh_startup_host *h=context;
    if(entry==0x2c2138)return gh_game_services_r800_gondola_action(h->services,entry,argument,frontier);
    return room_stage2_action(context,entry,argument,frontier);
}

static gh_action_step_status room_r605_action(void *context,uint32_t entry,void *argument,uint32_t *frontier)
{
 gh_startup_host *h=context;
 return entry==0x2c2138?gh_game_services_r605_gate_action(h->services,entry,argument,frontier):room_stage2_action(context,entry,argument,frontier);
}

static int update_state4(void *context,gh_game_loop *loop)
{
    gh_startup_host *h=context;gh_game_services_scene_view s;(void)loop;
    if(!h->services||gh_game_services_get_scene_view(h->services,&s))return entry_frontier(h,0x2a6690,0,GH_SCENE_STEP_ARGUMENT);
    if(h->work.room==0x100)h->r100_exit.bindings=(gh_r100_exit_bindings){
        .work=&h->work,.room=s.room_state,.at=s.scene_at,.buttons=s.action_buttons,
        .scenario={s.scenario_bytes,s.scenario_bytes_size,s.scenario},.threads=s.scenario_threads,
        .event_work=&h->event_reserve,.begin_room=scene_request_room_jump,.context=h};
    if(!s.step->action_frame.active||s.step->action_frame.complete)
      h->action_bindings = (gh_action_step_bindings){
          .roulette_language = &language_bundle(h, &h->task)->view,
          .buttons = s.action_buttons,
          .work = &h->work,
          .cockpit = s.cockpit,
          .current_player = &s.title_player->view,
          .init = &h->game_init,
          .auxiliary_binding_known = 1,
          .callback = h->work.room == 0x100   ? room_r100_action
                      : h->work.room == 0x105 ? gh_game_services_r105_scenery_action
                      : h->work.room == 0x701 ? room_r701_action
                      : (h->work.room == 0x102 || h->work.room == 0x103) ? room_r102_r103_action
                      : h->work.room == 0x101                            ? room_r101_action
                      : h->work.room == 0x603                            ? room_r603_action
                      : h->work.room == 0x607                            ? room_r607_action
                      : h->work.room == 0x606                            ? room_r606_action
                      : h->work.room == 0x600                            ? room_r600_action
                      : h->work.room == 0x702                            ? room_r702_action
                      : h->work.room == 0x605                            ? room_r605_action
                      : (h->work.room == 5 || h->work.room == 6)           ? room_r005_action
                      : h->work.room == 1                                ? room_r001_action
                      : h->work.room == 0x800                            ? room_r800_action
                      : h->work.room == 0x700                            ? room_r700_action
                      : (h->work.room == 0 || h->work.room == 0x104 || h->work.room == 0x200 || h->work.room == 0x201 || h->work.room == 0x203 ||
                         h->work.room == 0x204 || h->work.room == 0x205 || h->work.room == 0x206 ||
                         h->work.room == 0x300 || h->work.room == 0x301 || h->work.room == 0x303 || h->work.room == 0x304 ||
                         h->work.room == 0x804 || h->work.room == 0x305 || h->work.room == 0x501 ||
                         gh_room_exit_jump_index(h->work.room) >= 0)
                          ? room_stage2_action
                          : room_default_jump_action,
          .context = h->work.room == 0x105 ? (void *)h->services : (void *)h};
    gh_game_scene_step_bindings b={.work=&h->work,.init=&h->game_init,.prepare=s.prepare,
        .save={h->save_bytes,sizeof(h->save_bytes)},.collision=s.collision_pairs,.actors=s.scene_tables,
        .scenario={s.scenario_bytes,s.scenario_bytes_size,s.scenario},.main_threads=h->threads,
        .scenario_threads=s.scenario_threads,.room_move=&s.module->hook12,.title_player=s.title_player,
        .fade=&h->fade,.display=&h->display,.event=&h->event,.scene_at=s.scene_at,.action_buttons=s.action_buttons,
        .cockpit_action_flags_1414=gh_game_cockpit_action_flags_1414(s.cockpit),.binary32_reference=1,
        .scenario_callback104=s.scenario_callback104,.external=scene_consumer,.external_context=h,
        .profile_counter=scene_profile_clock,.profile_context=h,.scenario_status=scene_scenario_status,.scenario_status_context=h,
        .dynamic_corners=&h->dynamic_corners,.boot_elf=h->boot_reference,.boot_elf_bytes=h->boot_reference_bytes,
        .action_native=&h->action_bindings,.player_hit_pause_words=h->player_hit_pause_words};
    h->event_link_relative=0;
    gh_scene_step_status e=gh_game_scene_step_002a6690(s.step,&b);
#ifdef GH_NATIVE_STARTUP_QA
    const int qa_wheel_saved_errno=errno;fenv_t qa_wheel_env;
    const int qa_wheel_have_env=fegetenv(&qa_wheel_env)==0;
    const char *qa_r103_wheel_setting=getenv("GODHAND_QA_R103_ROULETTE_TRACE");
    const int qa_r103_wheel=h->work.room==0x103&&qa_r103_wheel_setting&&
        !strcmp(qa_r103_wheel_setting,"1");
    if((h->work.room==0x100||qa_r103_wheel)&&h->game_loop.game_state[0]==4){
        /* Read canonical resources after scene_step, including a suspended step.
         * Only QA cache fields change; no readiness helper or game call here. */
        if(h->work.room==0x100&&s.title_player&&s.title_player->view.bytes&&s.title_player->view.size>=0x15f8){
            uint32_t heat[6],player_flags,player_state,player_cooldown,pressed;
            uint16_t player_sequence;
            memcpy(heat,h->game_init.heat,sizeof(heat));
            memcpy(&player_flags,s.title_player->view.bytes+0x15f4,4);
            memcpy(&player_state,s.title_player->view.bytes+0x2f4,4);
            memcpy(&player_cooldown,s.title_player->view.bytes+0x54c,4);
            memcpy(&player_sequence,s.title_player->view.bytes+0x3ac,2);
            memcpy(&pressed,(const uint8_t *)&h->work+8,4);
            if(!h->qa_r100_resources_observed||(h->ticks&31u)==0||
               memcmp(heat,h->qa_r100_resources_heat,sizeof(heat))||
               player_flags!=h->qa_r100_resources_player_flags||
               player_state!=h->qa_r100_resources_state||
               player_cooldown!=h->qa_r100_resources_cooldown||
               player_sequence!=h->qa_r100_resources_sequence){
                char current_json[32]="null",threshold_json[32]="null";
                /* Reject NaN/Inf by raw bits before converting for JSON. */
                if((heat[1]&0x7f800000u)!=0x7f800000u){
                    float current;memcpy(&current,heat+1,4);
                    snprintf(current_json,sizeof(current_json),"%.9g",(double)current);
                }
                if((heat[3]&0x7f800000u)!=0x7f800000u){
                    float threshold;memcpy(&threshold,heat+3,4);
                    snprintf(threshold_json,sizeof(threshold_json),"%.9g",(double)threshold);
                }
                fprintf(stderr,"QA_R100_RESOURCES {\"tick\":%llu,\"heat_raw\":[%u,%u,%u,%u,%u,%u],"
                    "\"current\":%s,\"threshold\":%s,\"active\":%u,\"player15f4\":%u,"
                    "\"state\":%u,\"cooldown_bits\":%u,\"sequence_flags\":%u,\"pressed\":%u}\n",
                    (unsigned long long)h->ticks,(unsigned)heat[0],(unsigned)heat[1],
                    (unsigned)heat[2],(unsigned)heat[3],(unsigned)heat[4],(unsigned)heat[5],
                    current_json,threshold_json,(unsigned)h->game_init.heat[0x10],(unsigned)player_flags,
                    (unsigned)player_state,(unsigned)player_cooldown,(unsigned)player_sequence,(unsigned)pressed);
                memcpy(h->qa_r100_resources_heat,heat,sizeof(heat));
                h->qa_r100_resources_player_flags=player_flags;
                h->qa_r100_resources_state=player_state;
                h->qa_r100_resources_cooldown=player_cooldown;
                h->qa_r100_resources_sequence=player_sequence;
                h->qa_r100_resources_observed=1;
            }
        }
        const uint64_t qa_wheel_epoch=gh_game_services_ui_resource_epoch(h->services);
        if(h->qa_roulette_room!=(uint16_t)h->work.room||h->qa_roulette_ui_epoch!=qa_wheel_epoch){
            h->qa_r100_roulette_observed=0;
            h->qa_roulette_room=(uint16_t)h->work.room;h->qa_roulette_ui_epoch=qa_wheel_epoch;
        }
        size_t size=0;
        const uint8_t *fields=gh_game_cockpit_fields(s.cockpit,&size);
        if(fields&&size>=0xea0+0x424){
            const uint8_t *wheel=fields+0xea0;
            uint16_t mode,phase,count,cursor;
            uint32_t pressed;
            memcpy(&mode,wheel+0x41e,2);memcpy(&phase,wheel+0x420,2);
            memcpy(&count,wheel+0x3b2,2);memcpy(&cursor,wheel+0x422,2);
            memcpy(&pressed,(const uint8_t *)&h->work+0x1a4,4);
            if(count<=35&&(!count||cursor<count)&&(mode||h->qa_r100_roulette_observed)){
                uint64_t signature=(uint64_t)mode|((uint64_t)phase<<16)|
                    ((uint64_t)count<<32)|((uint64_t)cursor<<48);
                signature=signature*UINT64_C(1099511628211)^(mode==2?pressed:0);
                for(unsigned i=0;i<count;++i){
                    uint16_t command;
                    memcpy(&command,wheel+0x36c+2*i,2);
                    signature=signature*UINT64_C(1099511628211)^command;
                    signature=signature*UINT64_C(1099511628211)^wheel[0x3fa+i];
                }
                if(!h->qa_r100_roulette_observed||signature!=h->qa_r100_roulette_signature){
                    const int highlight=count?(int)((cursor+1u)%count):-1;
                    const int confirmed=gh_game_cockpit_roulette_result_001451e0(s.cockpit);
                    fprintf(stderr,"%s {\"tick\":%llu,\"mode\":%u,\"phase\":%u,"
                        "\"count\":%u,\"cursor\":%u,\"highlight\":%d,\"pressed\":%u,\"confirmed\":%d,\"choices\":[",
                        qa_r103_wheel?"QA_R103_ROULETTE":"QA_R100_ROULETTE",
                        (unsigned long long)h->ticks,(unsigned)mode,(unsigned)phase,
                        (unsigned)count,(unsigned)cursor,highlight,pressed,confirmed);
                    for(unsigned i=0;i<count;++i){
                        uint16_t command;
                        memcpy(&command,wheel+0x36c+2*i,2);
                        fprintf(stderr,"%s%u",i?",":"",(unsigned)command);
                    }
                    fprintf(stderr,"],\"disabled\":[");
                    for(unsigned i=0;i<count;++i)fprintf(stderr,"%s%u",i?",":"",wheel[0x3fa+i]&1u);
                    if(qa_r103_wheel)fprintf(stderr,"],\"command\":%d,\"ui_resource_epoch\":%llu}\n",
                        confirmed,(unsigned long long)qa_wheel_epoch);
                    else fprintf(stderr,"]}\n");
                    h->qa_r100_roulette_observed=1;
                    h->qa_r100_roulette_signature=signature;
                }
            }
        }
    }else h->qa_r100_resources_observed=0;
    if(qa_wheel_have_env)(void)fesetenv(&qa_wheel_env);
    errno=qa_wheel_saved_errno;
#endif
    if(e){
        const char *module=gh_game_services_frontier_module(h->services);
        if(h->event_link_relative && s.step->frontier==h->event.frontier)module="event.rel";
        if(h->r100_exit.status&&s.step->frontier==h->r100_exit.frontier)
            module=s.step->frontier<0x100000?"r100.rel":NULL;
        return entry_frontier(h,s.step->frontier?s.step->frontier:0x2a6690,
            module,s.step->detail?s.step->detail:(int)e);
    }
    h->scene_frame_pending=1;
    return 0;
}
static gh_scene_exit_status scene_exit_consumer(void *context,uint32_t address,uint32_t argument,int *original_return,uint32_t *frontier)
{
    gh_startup_host *h=context;(void)argument;gh_sound_exit_status e;
    if(address==0x2bf948){
        gh_game_services_scene_view scene;
        if(gh_game_services_get_scene_view(h->services,&scene))return GH_SCENE_EXIT_ARGUMENT;
        const gh_checkpoint_bindings b=scene_checkpoint_bindings(h,&scene);
        const gh_checkpoint_status status=gh_game_checkpoint_restore_retry_002bf948(scene.checkpoint,&b);
        if(frontier)*frontier=scene.checkpoint->frontier;
        if(status==GH_CHECKPOINT_UNSUPPORTED)return GH_SCENE_EXIT_UNSUPPORTED;
        return status?GH_SCENE_EXIT_CALLEE:GH_SCENE_EXIT_OK;
    }
    if(address==0x30f8b0){
        uint32_t blocked_handle=0;
        const gh_game_services_status status=gh_game_services_scene_retire_objects_0030f8b0(h->services,frontier,&blocked_handle);
        if(status&&blocked_handle)fprintf(stderr,"Native scene exit stopped at object handle %u\n",blocked_handle);
        if(status==GH_SERVICES_FRONTIER)return GH_SCENE_EXIT_UNSUPPORTED;
        return status?GH_SCENE_EXIT_CALLEE:GH_SCENE_EXIT_OK;
    }
    if(address==0x1fdfa8||address==0x2a71f0||address==0x2a7280||address==0x2d73e0){gh_game_services_scene_view s;uint32_t f=0;int detail;
        if(gh_game_services_get_scene_view(h->services,&s))return GH_SCENE_EXIT_ARGUMENT;
        if(address==0x1fdfa8)detail=gh_game_object_pool_release_001fdfa8(&h->game_init,&f);
        else if(address==0x2a71f0)detail=gh_collision_pairs_clear_002a71f0(s.collision_pairs,&f);
        else if(address==0x2a7280){int ignored=0;detail=gh_collision_pairs_free_002a7280(s.collision_pairs,&ignored);}
        else {detail=gh_world_light_exit_002d73e0(s.world_light);f=s.world_light->frontier;}
        if(detail&&frontier)*frontier=f?f:address;
        return detail?GH_SCENE_EXIT_CALLEE:GH_SCENE_EXIT_OK;
    }
    if(address==0x30f5f0||address==0x150078||address==0x1492c8||address==0x2a9528){gh_game_services_scene_view s;
        if(gh_game_services_get_scene_view(h->services,&s))return GH_SCENE_EXIT_ARGUMENT;
        gh_room_pool_status pe=address==0x30f5f0?gh_room_registries_release_0030f5f0(s.pools):
            address==0x150078?gh_room_model_pool_release_00150078(s.pools):
            address==0x1492c8?gh_room_aux_pool_release_001492c8(s.pools):gh_room_arena_clear_002a9528(s.pools,argument);
        if(pe&&frontier)*frontier=s.pools->failed_entry?s.pools->failed_entry:address;
        return pe?GH_SCENE_EXIT_CALLEE:GH_SCENE_EXIT_OK;
    }
    if(address==0x1fef30||address==0x1ff028){gh_game_services_scene_view s;uint32_t f=0;
        if(gh_game_services_get_scene_view(h->services,&s))return GH_SCENE_EXIT_ARGUMENT;
        if(address==0x1fef30&&argument==0x580d20){
            /* State5 now discards room resources and then its registries.
             * Release individually allocated native owners before their
             * resource records, within the same original phase and tick. */
            uint32_t blocked_handle=0;
            const gh_game_services_status status=gh_game_services_scene_release_owners(h->services,frontier,&blocked_handle);
            if(status&&blocked_handle)fprintf(stderr,"Native room owner release stopped at object handle %u\n",blocked_handle);
            if(status)return status==GH_SERVICES_FRONTIER?GH_SCENE_EXIT_UNSUPPORTED:GH_SCENE_EXIT_CALLEE;
        }
        gh_game_objects *objects=argument==0x580d20?s.objects:argument==0x5864e0?s.room_objects:0;
        if(!objects)return GH_SCENE_EXIT_ARGUMENT;
        gh_object_sound_binding sound={&h->sound_control,h->voices};
        gh_object_status oe=address==0x1fef30?gh_game_objects_release_nonpinned_001fef30(objects,gh_sound_object_slot_release_002cb340,&sound,&f):
            gh_game_objects_reset_records_001ff028(objects,&f);
        if(oe&&frontier)*frontier=f?f:address;
        return oe?GH_SCENE_EXIT_CALLEE:GH_SCENE_EXIT_OK;
    }
    if(address==0x12e800||address==0x138d40||address==0x141628||address==0x1612a8||address==0x2ad108||address==0x201018){
        gh_game_services_scene_view s;uint32_t f=0;int detail=0;
        if(gh_game_services_get_scene_view(h->services,&s))return GH_SCENE_EXIT_ARGUMENT;
        if(address==0x12e800){detail=gh_scene_actors_reset_0012e800(s.scene_tables);f=s.scene_tables->frontier;}
        else if(address==0x138d40)detail=gh_game_camera_restore_00138d40(&h->game_init);
        else if(address==0x141628){detail=gh_game_cockpit_room_quit_00141628(s.cockpit,
            (gh_core_save_view){h->save_bytes,sizeof(h->save_bytes)},h->game_init.heat);f=gh_game_cockpit_frontier(s.cockpit);}
        else if(address==0x1612a8){
            const gh_save_map_bindings bindings=scene_save_map_bindings(h,&s);
            detail=gh_game_children_save_map_quit_0015ff10(h->game_children,&bindings,&f);
            if(!detail)detail=gh_game_children_quit_001612a8(h->game_children,&h->work,&f);
        }
        else if(address==0x2ad108)detail=gh_game_services_compact_room_ids(h->services,h->id_runtime);
        else detail=gh_dvd_jobs_reset_00201018(&h->dvd);
        if(detail&&frontier)*frontier=f?f:address;
        return detail?GH_SCENE_EXIT_CALLEE:GH_SCENE_EXIT_OK;
    }
    if(address==0x2caa00){
        e=gh_sound_scene_exit_bind(&h->sound_exit,&h->sound_scene,h->bgm,h->voices);
        if(!e)e=gh_sound_scene_exit_begin_002caa00(&h->sound_exit);
        if(!e)h->observed_sound_exit_epoch++;
    }else if(address==0x2cab58){
#ifdef GH_NATIVE_STARTUP_QA
        gh_sound_exit_observation observed={0};
        e=gh_sound_scene_exit_observe_wait(&h->sound_exit,original_return,&observed);
        uint16_t next=0;memcpy(&next,(const uint8_t*)&h->work+0x5b4,2);
        if(!e){
            int raw=*original_return;
            gh_qa_sound_exit_row row={h->ticks,h->observed_sound_exit_epoch,h->work.room,next,
                h->game_loop.game_state[0],h->game_loop.game_state[1],
                (uint64_t)observed.bgm_ready,observed.se_nodes,0};
            if(!gh_qa_sound_exit_apply(&h->qa_sound_exit_tape,&row,raw,original_return)){
                fprintf(stderr,"QA_SOUND_EXIT_TAPE_ERROR tick=%llu epoch=%llu cursor=%llu reason=%s\n",
                    (unsigned long long)h->ticks,(unsigned long long)row.epoch,(unsigned long long)h->qa_sound_exit_tape.cursor,h->qa_sound_exit_tape.error?h->qa_sound_exit_tape.error:"invalid-state");
                e=GH_SOUND_EXIT_NATIVE;
            }
            if(!e && raw && gh_qa_title_hold_applies(h->qa_title_audio_hold,h->work.room,next,
                h->game_loop.game_state[0],h->sound_exit.begun)){
                *original_return=gh_qa_title_hold_ready(h->qa_title_audio_hold,h->ticks,h->work.room,next,
                    h->game_loop.game_state[0],h->sound_exit.begun,*original_return);
                fprintf(stderr,"QA_REAL_TITLE_READY tick=%llu real_ready=1 expose=%u hold_until=%llu next=%04X\n",
                    (unsigned long long)h->ticks,(unsigned)*original_return,
                    (unsigned long long)h->qa_title_audio_hold.tick,(unsigned)next);
            }
            fprintf(stderr,"QA_SOUND_EXIT_WAIT {\"tick\":%llu,\"epoch\":%llu,\"room\":%llu,\"next_room\":%llu,\"state\":%llu,\"phase\":%llu,\"bgm_ready\":%llu,\"se_nodes\":%llu,\"exposed_ready\":%d,\"raw_ready\":%d,\"accepted\":%d}\n",
                (unsigned long long)row.tick,(unsigned long long)row.epoch,(unsigned long long)row.room,
                (unsigned long long)row.next_room,(unsigned long long)row.state,(unsigned long long)row.phase,
                (unsigned long long)row.bgm_ready,(unsigned long long)row.se_nodes,*original_return,raw,!e);
        }
#else
        if(gh_native_media_observation_enabled()){
            gh_sound_exit_observation observed={0};
            e=gh_sound_scene_exit_observe_wait(&h->sound_exit,original_return,&observed);
            if(!e){
                uint16_t next=0;memcpy(&next,(const uint8_t*)&h->work+0x5b4,2);
                gh_native_media_observe_wait(h->ticks,h->observed_sound_exit_epoch,
                    h->work.room,next,h->game_loop.game_state[0],h->game_loop.game_state[1],
                    observed.bgm_ready,observed.se_nodes,*original_return);
            }
        }else e=gh_sound_scene_exit_wait_002cab58(&h->sound_exit,original_return);
#endif
    }
    else if(address==0x2ca910)e=gh_sound_scene_exit_finalize_002ca910(&h->sound_exit);
    else {if(frontier)*frontier=address;return GH_SCENE_EXIT_UNSUPPORTED;}
    if(e&&frontier)*frontier=h->sound_exit.frontier?h->sound_exit.frontier:address;
    return e?(e==GH_SOUND_EXIT_UNSUPPORTED?GH_SCENE_EXIT_UNSUPPORTED:GH_SCENE_EXIT_CALLEE):GH_SCENE_EXIT_OK;
}
static int update_state5(void *context,gh_game_loop *loop)
{
    gh_startup_host *h=context;gh_game_services_scene_view s;
    if(!h->services||gh_game_services_get_scene_view(h->services,&s))return entry_frontier(h,0x2a67d0,0,GH_SCENE_EXIT_ARGUMENT);
    gh_game_scene_exit_bindings b={.loop=loop,.save={h->save_bytes,sizeof(h->save_bytes)},.fade=&h->fade,.movies=h->movies,
        .system_menu=&h->system_menu,.system_menu_bindings={.cockpit=s.cockpit,.runtime=h->id_runtime,
            .random=&h->game_init.random,.global_threads=h->threads,.enabled_3c2555=s.system_menu_enabled,
            .frame={.context=h,.trans=scene_cockpit_trans,.set_draw_order=scene_cockpit_order,
                .save={h->save_bytes,sizeof(h->save_bytes)},.fan=scene_cockpit_fan},
            .animation_profile={1,0},.binary32_reference=1},
        .scenario={s.scenario_bytes,s.scenario_bytes_size,s.scenario},.scenario_threads=s.scenario_threads,
        .scenario_exit_ec=s.scenario_exit,.event=&h->event,.module=s.module,.pools=s.pools,
        .objects=s.objects,.room_objects=s.room_objects,.scene_at=s.scene_at,
        .scene_buffer_a=s.scene_buffer_a,.scene_buffer_a_size=s.scene_buffer_a_size,
        .scene_buffer_b=s.scene_buffer_b,.scene_buffer_b_size=s.scene_buffer_b_size,
        .external=scene_exit_consumer,.context=h,.effects=s.effects};
    gh_scene_exit_status e=gh_game_scene_exit_002a67d0(&h->scene_exit,&b);
    if(e)return entry_frontier(h,h->scene_exit.frontier?h->scene_exit.frontier:0x2a67d0,0,h->scene_exit.detail?h->scene_exit.detail:(int)e);
    if(loop->game_state[0]==2||loop->game_state[0]==3){gh_game_services_status next=gh_game_services_begin_next_room(h->services);
        if(next)return failure(h,GH_HOST_ASSET,next);}
    return 0;
}
static int initialize_stage(void *context,gh_game_loop *loop)
{
    gh_startup_host *h=context;gh_stage_status e;gh_stage_case1 *s=&h->game_stage;
    if(h->continuation.enabled)return service_state(h,1);
    loaded_bundle *language=language_bundle(h,&h->task);
    if(!language)return (int)h->error;
    if(!s->textures) {
        e=gh_stage_textures_create(&s->textures);
        if(e)return failure(h,GH_HOST_MEMORY,(int)e);
    }
    s->assets=&h->game_assets;s->core_bin=h->bundles[0].allocation.pointer;
    s->core_bin_bytes=h->bundles[0].bytes;s->language=&language->view;
    s->font=&h->font;s->menu=&h->menu;s->id=&h->id;s->id_global=&h->id_global;
    s->game_state=&loop->game_state[0];s->save=(gh_core_save_view){h->save_bytes,sizeof(h->save_bytes)};
    s->context=h;s->init_children_15fd98=initialize_children;
    e=gh_game_stage_002a5bb8(s);
    if(e && e!=GH_STAGE_UNAVAILABLE && e!=GH_STAGE_UNSUPPORTED)
        (void)failure(h,GH_HOST_ASSET,(int)e);
    return (int)e;
}
static void game_main_entry(void *context,int32_t argument)
{
    gh_startup_host *h=context;gh_game_status e;(void)argument;
    e=gh_game_main_002a5998(&h->game_loop,&h->game_platform);
    if(e) {
        if(h->error && h->error!=GH_HOST_ENTRY_UNAVAILABLE) {h->phase=GH_HOST_FAILED;return;}
        if(e==GH_GAME_UNAVAILABLE) {
            if(!h->unavailable_entry)h->unavailable_entry=h->game_gate.failed_entry?
                h->game_gate.failed_entry:(h->game_loop.failed_entry==0x2a5bb8 && h->game_stage.failed_entry?
                    h->game_stage.failed_entry:h->game_loop.failed_entry);
            (void)failure(h,GH_HOST_ENTRY_UNAVAILABLE,h->game_loop.platform_error);
        } else {
            (void)failure(h,e==GH_GAME_DISC?GH_HOST_DISC:GH_HOST_THREADS,(int)e);
            h->phase=GH_HOST_FAILED;
        }
    }
}
static void game_assets_entry(void *context,int32_t argument)
{
    gh_startup_host *h=context;gh_game_status e;(void)argument;
    gh_core_save_view save={h->save_bytes,sizeof(h->save_bytes)};
    e=gh_game_assets_0030d5c8(&h->game_assets,gh_core_save_costume(save));
    if(!e)h->game_assets_loaded=1;
    else {
        if(!h->error){
            if(e==GH_GAME_UNAVAILABLE)
                entry_frontier(h,h->game_assets.failed_entry,0,h->game_assets.detail);
            else failure(h,e==GH_GAME_MEMORY?GH_HOST_MEMORY:GH_HOST_ASSET,(int)e);
        }
        h->phase=h->error==GH_HOST_ENTRY_UNAVAILABLE?GH_HOST_FRONTIER:GH_HOST_FAILED;
    }
}
static gh_id_error missing_mc_draw(void *context,const gh_id_draw_job *job)
{(void)context;(void)job;return GH_ID_UNSUPPORTED;}
static int sound_dispatch(void *context,const gh_mc_sound_request *request)
{
    gh_startup_host *h=context;uint32_t handle=0;gh_voice_status e;
    if(!h->voices)return GH_VOICE_UNSUPPORTED;
    e=gh_se_voice_request_origin(h->voices,(int16_t)request->bank,(int16_t)request->sound_id,
        request->parameter3,request->parameter4,request->parameter5,request->parameter6,&handle);
    if(e)fprintf(stderr,"Native memory-card sound bank%d program%03X failed (%d at %08X)\n",
        request->bank,(unsigned)request->sound_id,(int)e,gh_se_voice_frontier(h->voices));
    /* Original UI callers ignore a zero handle after duplicate/pool checks. */
    return (int)e;
}
static gh_id_error begin_mc_frame(gh_startup_host *h)
{
    gh_id_error e=h->mc_begin?h->mc_begin(h->mc_begin_context):GH_ID_OK;
    if(e)return e;
    h->mc_frame_ready=0;h->mc_frame_pending=1;return GH_ID_OK;
}
static gh_id_error mc_sleep_frame(gh_startup_host *h,gh_mc_task_state *task)
{
    gh_id_error e=begin_mc_frame(h);if(e)return e;
    e=gh_mc_control_sleep_frame(&h->mc_control,task,&h->mc_bindings,
        h->mc_post,h->mc_post_context,h->mc_draw?h->mc_draw:missing_mc_draw,h->mc_draw_context);
    if(e)h->mc_frame_pending=0;return e;
}
static void mc_frontier(gh_startup_host *h,uint32_t address,int detail)
{h->mc_frame_pending=0;(void)entry_frontier(h,address,address<0x100000?"mcport.rel":0,detail);}
static void mc_entry(void *context,int32_t argument)
{
    gh_startup_host *h=context;gh_mc_task_status e;(void)argument;
    e=gh_mc_task_prepare_002ae8a8(&h->mc,&h->mc_bindings);
    if(e==GH_MC_TASK_CONTROL_FRONTIER) {
        ++h->mc_ui_epoch;
        if(h->continuation.enabled){
            for(;;){
                gh_mc_boot_error control=gh_mc_control_flow_advance(&h->mc_flow,&h->mc_control,&h->mc,&h->mc_bindings,sound_dispatch,h);
                while(control==GH_MC_BOOT_NEEDS_SLEEP){
                    gh_id_error frame=begin_mc_frame(h);
                    if(frame){mc_frontier(h,0x2aac28,frame);return;}
                    control=gh_mc_control_flow_delay_frame(&h->mc_flow,&h->mc_control,&h->mc,&h->mc_bindings,
                        h->mc_post,h->mc_post_context,h->mc_draw?h->mc_draw:missing_mc_draw,h->mc_draw_context);
                    if(control!=GH_MC_BOOT_OK && control!=GH_MC_BOOT_NEEDS_SLEEP)h->mc_frame_pending=0;
                }
                if(control!=GH_MC_BOOT_OK){mc_frontier(h,h->mc_flow.first_unported?h->mc_flow.first_unported:0x2e8,control);return;}
                if(h->mc.checks.done){
                    gh_id_error frame=begin_mc_frame(h);
                    if(frame){mc_frontier(h,0x2aac28,frame);return;}
                    e=gh_mc_exit_run_final_frame(&h->mc_exit,&h->mc_control,&h->mc,&h->mc_bindings,
                        h->mc_post,h->mc_post_context,h->mc_draw?h->mc_draw:missing_mc_draw,h->mc_draw_context);
                    if(e!=GH_MC_TASK_OK){mc_frontier(h,h->mc_exit.frontier_address,(int)e);return;}
                    ++h->mc_ui_epoch;h->mc_frame_ready=0;
                    gh_thread_status tail=gh_task_threads_replace_current(h->threads,movie_entry,h,0);
                    (void)failure(h,GH_HOST_THREADS,tail);h->phase=GH_HOST_FAILED;return;
                }
                gh_id_error frame=mc_sleep_frame(h,&h->mc);
                if(frame){mc_frontier(h,h->mc_control.first_unported?h->mc_control.first_unported:0x2aac28,frame);return;}
            }
        }
        /* Execute the actual first Control and Sleep prefix. The next missing
         * draw is reported before claiming a completed frame or sleeping. */
        gh_mc_boot_error control=gh_mc_control_advance(&h->mc_control,&h->mc,&h->mc_bindings);
        if(control==GH_MC_BOOT_OK) {
            gh_id_error draw=mc_sleep_frame(h,&h->mc);
            if(draw!=GH_ID_OK) {
                h->unavailable_entry=h->mc_control.first_unported;
                h->frontier_module=h->unavailable_entry<0x100000?"mcport.rel":0;
                (void)failure(h,GH_HOST_ENTRY_UNAVAILABLE,(int)draw);return;
            }
            /* Further Main/control/exit integration is distinct from prefix
             * completion; never return whole-task success here. */
            h->unavailable_entry=0x2e8;h->frontier_module="mcport.rel";
            (void)failure(h,GH_HOST_ENTRY_UNAVAILABLE,GH_MC_TASK_CONTROL_FRONTIER);return;
        }
        h->unavailable_entry=h->mc_control.first_unported?h->mc_control.first_unported:0x2e8;
        h->frontier_module="mcport.rel";
        (void)failure(h,GH_HOST_ENTRY_UNAVAILABLE,(int)control);return;
    } else if(e==GH_MC_TASK_UNSUPPORTED) {
        h->unavailable_entry=h->mc.frontier_offset;
        h->frontier_module=h->mc.frontier_offset<0x100000?"mcport.rel":0;
        (void)failure(h,GH_HOST_ENTRY_UNAVAILABLE,(int)e);
    } else if(e!=GH_MC_TASK_OK) {
        (void)failure(h,GH_HOST_ASSET,(int)e);h->phase=GH_HOST_FAILED;
    }
}
static gh_mc_load_status mc_title_output_mode(void *context,uint32_t mode,uint32_t *frontier)
{
    gh_startup_host *h=context;
    if(gh_bgm_requests_restore_title_output_mode_00375700(h->bgm,mode,h->voices,h->movies)==GH_BGM_OK)
        return GH_MC_LOAD_RESTORED;
    const uint32_t audio_frontier=gh_bgm_requests_frontier(h->bgm);
    *frontier=audio_frontier?audio_frontier:0x375700;
    return GH_MC_LOAD_UNSUPPORTED;
}
static int mc_title_load_control(gh_startup_host *h)
{
    gh_mc_boot_checks *checks=&h->mc.checks;
    if(checks->phase<=2){
        uint32_t frontier=0;
        gh_mc_boot_error status=gh_mc_control_scan_title_00001590(&h->mc_control,&h->mc_load_scan,
            &h->mc,&h->mc_bindings,&h->mc_load_menu,&frontier);
        if(!status)return 1;
        mc_frontier(h,frontier?frontier:0x1590,status);
        return 0;
    }
    if(checks->phase==3&&!checks->subphase){
        gh_id_error status=gh_mc_control_init_title_list_00007f30(&h->mc_control,&h->mc_load_scan,&h->mc,&h->mc_bindings);
        if(!status)return 1;
        mc_frontier(h,h->mc_control.first_unported?h->mc_control.first_unported:0x7f30,status);
        return 0;
    }
    gh_game_services_scene_view s;
    gh_game_services_status service=gh_game_services_get_scene_view(h->services,&s);
    if(service){mc_frontier(h,0x1590,service);return 0;}
    const gh_checkpoint_bindings checkpoint=scene_checkpoint_bindings(h,&s);
    const gh_mc_title_load_providers providers={
        .checkpoint=s.checkpoint,.checkpoint_bindings=&checkpoint,.door=s.door,
        .output_mode=mc_title_output_mode,.audio_context=h,.sound=sound_dispatch,.sound_context=h
    };
    uint32_t frontier=0;
    gh_mc_load_status status=gh_mc_control_title_select_00001590(&h->mc_title_load,&h->mc_control,
        &h->mc_load_scan,&h->mc,&h->mc_bindings,&h->mc_load_menu,&providers,&frontier);
    if(status==GH_MC_LOAD_PENDING||status==GH_MC_LOAD_RESTORED||status==GH_MC_LOAD_CANCELED)return 1;
    if(frontier==0x2cb8a0){
        const uint32_t audio_frontier=gh_se_voice_frontier(h->voices);
        if(audio_frontier)frontier=audio_frontier;
    }
    mc_frontier(h,frontier?frontier:0x1590,status);
    return 0;
}

static void mc_title_load_entry(void *context,int32_t argument)
{
    gh_startup_host *h=context;
    (void)argument;
    gh_mc_task_status status=gh_mc_task_prepare_title_load_002ae838(&h->mc,&h->mc_bindings);
    if(status){mc_frontier(h,h->mc.frontier_offset?h->mc.frontier_offset:0x2ae838,status);return;}
    for(;;){
        const gh_screen_fade_context fade=host_fade_context(h);
        const int had_ui=h->mc.ui_initialized;
        if(h->mc.checks.done){
            status=gh_mc_title_exit_step_00001458(&h->mc_exit,&h->mc_title_load,
                &h->mc,&h->mc_bindings,&h->fade,&fade);
            if(status==GH_MC_TASK_OK){
                h->mc_frame_ready=h->mc_frame_pending=0;
                return;
            }
            if(status!=GH_MC_TASK_LOAD_FRAME){
                mc_frontier(h,h->mc_exit.frontier_address?h->mc_exit.frontier_address:0x1458,status);
                return;
            }
            if(had_ui&&!h->mc.ui_initialized){
                h->mc_frame_ready=h->mc_frame_pending=0;
                ++h->mc_ui_epoch;
            }
        }else{
            status=gh_mc_task_title_load_step_000012b0(&h->mc,&h->mc_bindings,&h->fade,&fade);
        }
        if(status==GH_MC_TASK_CONTROL_FRONTIER){
            if(!mc_title_load_control(h))return;
        }else if(status!=GH_MC_TASK_LOAD_FRAME){
            mc_frontier(h,h->mc.frontier_offset?h->mc.frontier_offset:0x12b0,status);return;
        }
        if(h->mc.ui_initialized){
            if(!had_ui)++h->mc_ui_epoch;
            gh_id_error frame=mc_sleep_frame(h,&h->mc);
            if(frame){mc_frontier(h,h->mc_control.first_unported?h->mc_control.first_unported:0x8aa8,frame);return;}
        }else{
            status=gh_mc_task_title_load_sleep_00008aa8(&h->mc,&h->mc_bindings);
            if(status){mc_frontier(h,0x8aa8,status);return;}
        }
    }
}

static gh_scene_aux_status scene_start_title_load(void *context)
{
    gh_startup_host *h=context;
    if(!h||!h->mc_exit.body_finished||h->mc.stage!=5||h->mc.module.pointer||
       h->mc.checks.icon_work.pointer||h->mc.id_resource.allocation.pointer)
        return GH_AUX_UNSUPPORTED;
    int32_t slot;
    gh_mc_task_status status=gh_mc_task_start_title_load_002ae7f0(&h->mc_bindings,mc_title_load_entry,h,&slot);
    if(status)return GH_AUX_UNSUPPORTED;
    h->mc=(gh_mc_task_state){0};
    h->mc_control=(gh_mc_control_state){0};
    h->mc_load_scan=(gh_mc_load_scan){0};
    h->mc_title_load=(gh_mc_title_load){0};
    h->mc_exit=(gh_mc_exit_state){0};
    h->mc_frame_ready=h->mc_frame_pending=0;
    h->mc_slot=slot;
    return GH_AUX_OK;
}

static uint8_t clock_bcd(unsigned value)
{
    return (uint8_t)((value/10u)<<4|(value%10u));
}
static gh_mc_save_metadata mc_save_metadata(const gh_startup_host *h)
{
    SYSTEMTIME time;
    GetLocalTime(&time);
    return (gh_mc_save_metadata){.mode=(uint32_t)h->scene_aux.save_mode,
        .room_jump=h->game_assets.room_jump.pointer,.room_jump_size=h->game_assets.room_jump_size,
        .output_mode=h->sound_control.output_mode,.clock_result=1,
        .clock={0,clock_bcd(time.wSecond),clock_bcd(time.wMinute),clock_bcd(time.wHour),0,
            clock_bcd(time.wDay),clock_bcd(time.wMonth),clock_bcd(time.wYear%100u)}};
}
static gh_mc_task_status mc_save_retire(void *context,uint32_t *frontier)
{
    gh_startup_host *h=context;
    const gh_game_services_status status=gh_game_services_release_enemies_002908c0(h->services,frontier);
    return status?GH_MC_TASK_UNSUPPORTED:GH_MC_TASK_OK;
}
static int mc_save_control(gh_startup_host *h)
{
    gh_game_services_scene_view scene;
    const gh_game_services_status service=gh_game_services_get_scene_view(h->services,&scene);
    if(service){mc_frontier(h,0x3f78,service);return 0;}
    const gh_checkpoint_bindings checkpoint=scene_checkpoint_bindings(h,&scene);
    const gh_mc_save_metadata metadata=mc_save_metadata(h);
    const gh_mc_save_providers providers={.checkpoint=scene.checkpoint,.checkpoint_bindings=&checkpoint,
        .door=scene.door,.metadata=&metadata,.sound=sound_dispatch,.sound_context=h};
    uint32_t frontier=0;
    const gh_mc_save_status status=gh_mc_control_save_00003f78(&h->mc_save,&h->mc_control,
        &h->mc_save_task,&h->mc_bindings,&h->mc_load_menu,&providers,&frontier);
    if(status==GH_MC_SAVE_PENDING||status==GH_MC_SAVE_COMPLETE)return 1;
    if(frontier==0x2cb8a0){
        const uint32_t audio_frontier=gh_se_voice_frontier(h->voices);
        if(audio_frontier)frontier=audio_frontier;
    }
    mc_frontier(h,frontier?frontier:0x3f78,status);
    return 0;
}
static void mc_save_entry(void *context,int32_t argument)
{
    gh_startup_host *h=context;
    gh_mc_save_task_state *save=&h->mc_save_task;
    gh_mc_task_state *task=&save->common;
    (void)argument;
    gh_mc_task_status status=gh_mc_task_prepare_save_002ae788(save,&h->mc_bindings,h->heap,
        h->scene_aux.save_mode,mc_save_retire,h);
    if(status){mc_frontier(h,task->frontier_offset?task->frontier_offset:0x2ae788,status);return;}
    for(;;){
        const gh_screen_fade_context fade=host_fade_context(h);
        const int had_ui=task->ui_initialized;
        const int exiting=task->checks.done;
        if(exiting){
            status=gh_mc_save_exit_step_00003e40(&h->mc_exit,save,&h->mc_bindings,&h->fade,&fade);
            if(status==GH_MC_TASK_OK){
                h->mc_frame_ready=h->mc_frame_pending=0;
                h->mc_save_active=0;
                return;
            }
        }else status=gh_mc_task_save_step_00003c80(save,&h->mc_bindings,h->heap,&h->fade,&fade);
        if(status==GH_MC_TASK_CONTROL_FRONTIER){
            if(!mc_save_control(h))return;
        }else if(status!=GH_MC_TASK_LOAD_FRAME){
            const uint32_t frontier=exiting?h->mc_exit.frontier_address:task->frontier_offset;
            mc_frontier(h,frontier?frontier:(exiting?0x3e40:0x3c80),status);
            return;
        }
        if(had_ui!=task->ui_initialized){
            ++h->mc_ui_epoch;
            if(!task->ui_initialized)h->mc_frame_ready=h->mc_frame_pending=0;
        }
        if(task->ui_initialized){
            const gh_id_error frame=mc_sleep_frame(h,task);
            if(frame){mc_frontier(h,h->mc_control.first_unported?h->mc_control.first_unported:0x8aa8,frame);return;}
        }else{
            status=gh_mc_task_title_load_sleep_00008aa8(task,&h->mc_bindings);
            if(status){mc_frontier(h,0x8aa8,status);return;}
        }
    }
}
static gh_scene_aux_status scene_start_save(void *context,int32_t mode)
{
    gh_startup_host *h=context;
    if(!h||(mode!=0&&mode!=1)||mode!=h->scene_aux.save_mode||h->mc_save_active||h->records[2].running||h->mc.stage!=5)return GH_AUX_UNSUPPORTED;
    int32_t slot;
    const gh_mc_task_status status=gh_mc_task_start_save_002ae740(&h->mc_bindings,mc_save_entry,h,&slot);
    if(status)return GH_AUX_UNSUPPORTED;
    h->mc_save_task=(gh_mc_save_task_state){0};
    h->mc_save=(gh_mc_save_control){0};
    h->mc_control=(gh_mc_control_state){0};
    h->mc_exit=(gh_mc_exit_state){0};
    h->mc_frame_ready=h->mc_frame_pending=0;
    h->mc_slot=slot;
    h->mc_save_active=1;
    return GH_AUX_OK;
}

static gh_movie_status movie_provider(void *context,gh_movie_pool *pool,unsigned slot,
    void *native,gh_movie_pool_operation operation,uint32_t *frontier)
{
    gh_startup_host *h=context;gh_video_player *player=native;
    if(operation==GH_MOVIE_STOP_002D42E0){
        gh_video_close(player);
        return gh_movie_pool_track_closed(pool,slot,native);
    }
    gh_video_error e=gh_video_poll(player,&h->movie_video);
    if(e){*frontier=0x2d3750;(void)failure(h,GH_HOST_ASSET,(int)e);return GH_MOVIE_NATIVE;}
    if(h->movie_video.complete){gh_video_close(player);return gh_movie_pool_track_closed(pool,slot,native);}
    return GH_MOVIE_OK;
}
gh_host_error gh_startup_host_set_movie_paused(gh_startup_host *h,int paused)
{
 if(!h||GetCurrentThreadId()!=h->owner_thread||(paused!=0&&paused!=1))return GH_HOST_ARGUMENT;
 /* The host owns this bounded pool. Read-only track lookup is safe inside
  * its provider callback; do not run the original pool update or stop here. */
 for(unsigned slot=0;slot<3;slot++){
  gh_movie_track_view track;
  if(gh_movie_pool_track_at(h->movies,slot,&track))return GH_HOST_ARGUMENT;
  if(track.native_player){
   const gh_video_error error=gh_video_set_paused(track.native_player,paused);
   if(error)return (gh_host_error)failure(h,GH_HOST_AUDIO,error);
  }
 }
 return GH_HOST_OK;
}

static int movie_start(void *context,int32_t id,int32_t argument,int32_t *handle)
{
    gh_startup_host *h=context;gh_video_player *player;int slot;uint32_t token;
    if((id!=0&&id!=1) || argument!=1 || !handle)return failure(h,GH_HOST_ARGUMENT,0);
    if(!h->ffmpeg_path || !h->continuation.movie_present)
        return entry_frontier(h,0x2b4be8,0,GH_VIDEO_ARGUMENT);
    gh_movie_status e=gh_movie_pool_first_free_002b4f38(h->movies,&slot);
    if(e || slot<0)return failure(h,GH_HOST_ASSET,e?e:GH_MOVIE_BUSY);
    gh_video_error video=id==1?
        gh_video_open_staff(h->iso_path,h->ffmpeg_path,h->work.language!=0,
            h->continuation.movie_present,h->continuation.movie_present_context,&player):
        gh_video_open_movie0(h->iso_path,h->ffmpeg_path,
        h->continuation.movie_present,h->continuation.movie_present_context,&player);
    if(video)return failure(h,GH_HOST_ASSET,video);
    video=gh_video_set_muted(player,h->continuation.muted!=0);
    if(video){gh_video_close(player);return failure(h,GH_HOST_ASSET,video);}
    e=gh_movie_pool_commit_started(h->movies,(unsigned)slot,player,id==1?0x23u:UINT32_C(0x40000023),&h->work,&token);
    if(e){gh_video_close(player);return failure(h,GH_HOST_ASSET,e);}
    memcpy(handle,&token,4);return 0;
}
static int movie_status(void *context,int32_t handle,int32_t *status)
{
    gh_startup_host *h=context;uint32_t token;memcpy(&token,&handle,4);
    if(!status)return failure(h,GH_HOST_ARGUMENT,0);*status=0;
    for(unsigned i=0;i<3;++i){gh_movie_track_view track;
        if(gh_movie_pool_track_at(h->movies,i,&track)!=GH_MOVIE_OK)return failure(h,GH_HOST_ASSET,0);
        /* This task tests only alive/nonzero. The live value comes from the
         * actual owned player, not a simulated frame counter or fake EOF. */
        if(track.cached_handle==token && track.native_player){*status=1;break;}
    }
    return 0;
}
static int movie_sleep(void *context,int32_t frames)
{gh_startup_host *h=context;gh_thread_status e=gh_task_threads_sleep(h->threads,frames);return e?failure(h,GH_HOST_THREADS,e):0;}
static int movie_stop(void *context,int32_t handle)
{gh_startup_host *h=context;uint32_t token;memcpy(&token,&handle,4);gh_movie_status e=gh_movie_pool_stop_002b4d68(h->movies,&h->work,token);return e?failure(h,GH_HOST_ASSET,e):0;}
static void movie_entry(void *context,int32_t argument)
{
    gh_startup_host *h=context;(void)argument;
    gh_movie_platform p={h,movie_start,movie_status,movie_sleep,movie_stop,register_task};
    int e=gh_movie_task_0030da08(&h->movie_task,&p);
    if(e && h->error!=GH_HOST_ENTRY_UNAVAILABLE)h->phase=GH_HOST_FAILED;
}
static int register_task(void *context,uint32_t entry,int32_t slot)
{
    gh_startup_host *h=context;gh_native_task_entry native=0;int32_t chosen;
    gh_thread_status e;
    if(entry==0x30d358)native=startup_entry;
    else if(entry==0x2a5998)native=game_main_entry;
    else if(entry==0x30d5c8)native=game_assets_entry;
    else if(entry==0x2ae8a8) {
        loaded_bundle *language=language_bundle(h,&h->task);
        if(!language)return (int)h->error;
        h->mc_bindings=(gh_mc_task_bindings){&h->dvd,h->heap,h->heap,h->threads,
            h->card,h->id_global,h->id_runtime,&h->font,&h->mc_messages,
            &language->view,&h->work,&h->mc_game_suspend};
        native=mc_entry;
    }
    if(native) {
        e=gh_task_threads_start(h->threads,slot,native,h,0,&chosen);
        if(e || chosen!=slot)return failure(h,GH_HOST_THREADS,(int)e);
        if(entry==0x2ae8a8)h->mc_slot=chosen;
        ++h->next_tasks;return 0;
    }
    /* No successful placeholder may hide another original-game dependency. */
    h->unavailable_entry=entry;
    return failure(h,GH_HOST_ENTRY_UNAVAILABLE,0);
}
static void startup_entry(void *context,int32_t argument)
{
    gh_startup_host *h=context;int result;(void)argument;
    result=gh_startup_task_0030d358(&h->task,&h->platform);
    h->startup_returned=1;
    h->phase=!result?(h->next_tasks?GH_HOST_RUNNING:GH_HOST_COMPLETE):
        (h->error==GH_HOST_ENTRY_UNAVAILABLE?GH_HOST_FRONTIER:GH_HOST_FAILED);
}
gh_host_error gh_startup_host_create(const char *iso,int32_t language,
    uint32_t flags598,size_t capacity,gh_startup_host **out)
{return gh_startup_host_create_with_profile(iso,"userdata/memory_card",language,flags598,capacity,out);}
gh_host_error gh_startup_host_create_with_profile(const char *iso,const char *profile,
    int32_t language,uint32_t flags598,size_t capacity,gh_startup_host **out)
{
    gh_startup_host *h;gh_host_error e=GH_HOST_MEMORY;int32_t slot;
    if(!out)return GH_HOST_ARGUMENT;
    *out=0;if(!iso || !profile || !capacity || (uint32_t)language>=7u)return GH_HOST_ARGUMENT;
    h=calloc(1,sizeof(*h));if(!h)return GH_HOST_MEMORY;
    h->mc_slot=-1;h->mc_load_menu=(gh_mc_load_menu_memory){-1,-1};
    h->iso_path=copy_string(iso);if(!h->iso_path)goto failed;
    h->task.failed_operation=GH_START_OP_COUNT;
    if(gh_disc_open(iso,&h->disc)!=GH_DISC_OK) {e=GH_HOST_DISC;goto failed;}
    if(gh_system_menu_from_disc(&h->system_menu,h->disc)!=GH_SYSTEM_MENU_OK){e=GH_HOST_ASSET;goto failed;}
    if(gh_heap_create(capacity,&h->heap)!=GH_MEM_OK)goto failed;
    /* Native cold arena storage already exists in this owner. Bind the actual
     * indirect allocator before any Event/SDK consumer; do not use guest bases. */
    if(gh_arena_default_begin_0030ecf8(&h->default_arena,h->heap,0)||
       gh_arena_default_finish_0030edec(&h->default_arena))goto failed;
    if(gh_audio_registry_create(&h->audio)!=GH_AUDIO_OK)goto failed;
    if(gh_movie_pool_create_002b4960(&h->movies)!=GH_MOVIE_OK)goto failed;
    if(gh_movie_pool_set_provider(h->movies,movie_provider,h)!=GH_MOVIE_OK)goto failed;
    if(gh_memory_card_open(profile,&h->card)!=GH_MC_OK) {e=GH_HOST_ARGUMENT;goto failed;}
    h->manager.records=h->records;h->manager.capacity=4;h->manager.count=4;
    h->manager.current_index=-1;
    if(gh_task_threads_create(&h->manager,&h->threads)!=GH_THREAD_OK) {e=GH_HOST_THREADS;goto failed;}
    h->owner_thread=GetCurrentThreadId();h->owner_fiber=GetCurrentFiber();
    gh_dvd_jobs_init(&h->dvd,h->disc);
    h->work.language=language;h->work.flags598=flags598;h->task.work=&h->work;
    h->work.phase569=2; /* Actual cold0030B728 caller value. */
    gh_boot_work_system_start_0030b728(&h->work);
    gh_game_init_state_initialize(&h->game_init);
    {uint32_t frontier=0;if(gh_hitarea_objects_construct_001fde00(&h->game_init,&frontier)){
        e=GH_HOST_ASSET;goto failed;}}
    h->title_reference=(gh_r020_reference_profile){GH_R020_MEMORY_ZERO_REFERENCE,0,0,1};
    if(gh_game_object_step_construct_002c53a8(&h->object_step,&h->game_init)!=GH_OBJSTEP_OK)goto failed;
    {gh_core_save_view save={h->save_bytes,sizeof(h->save_bytes)};
     if(gh_core_save_system_init(save)!=GH_INIT_OK)goto failed;}
    h->game_loop.work=&h->work;h->game_loop.threads=h->threads;
    h->game_platform.context=h;h->game_platform.dvd_cover=game_cover;
    h->game_platform.modal_input=game_modal;h->game_platform.states[0]=game_initialize;
    h->game_platform.states[1]=initialize_stage;
    h->game_platform.states[2]=initialize_state2;h->game_platform.states[3]=initialize_state3;
    h->game_platform.states[4]=update_state4;
    h->game_platform.states[5]=update_state5;
    h->game_gate.work=&h->work;h->game_gate.dvd=&h->dvd;
    h->game_gate.threads=h->threads;h->game_gate.game_state=h->game_loop.game_state;
    h->game_assets.work=&h->work;h->game_assets.dvd=&h->dvd;
    h->game_assets.heap=h->heap;h->game_assets.threads=h->threads;
    h->game_assets.sound_context=h;h->game_assets.sound_startup=sound_startup;
    h->platform=(gh_startup_platform){h,sound_startup,read_alloc,wait_frame,
        bind_fonts,load_menu,bind_id,find_id,init_id,register_task};
    if(gh_task_threads_start(h->threads,3,startup_entry,h,0,&slot)!=GH_THREAD_OK || slot!=3)
        {e=GH_HOST_THREADS;goto failed;}
    *out=h;return GH_HOST_OK;
failed:
    if(h->threads) {
        unsigned i;
        for(i=0;i<4;++i)(void)gh_task_threads_cancel(h->threads,(int32_t)i);
        (void)gh_task_threads_destroy(h->threads);
    }
    if(h->audio)gh_audio_registry_destroy(h->audio);
    if(h->movies)(void)gh_movie_pool_destroy(h->movies);
    if(h->card)gh_memory_card_close(h->card);
    if(h->heap)(void)gh_heap_destroy(h->heap);
    gh_soft_reset_disc_destroy(&h->soft_reset_archive);
    if(h->disc)gh_disc_close(h->disc);
      free(h->boot_reference);free(h->iso_path);free(h);return e;
}
gh_host_error gh_startup_host_set_mc_consumers(gh_startup_host *h,gh_mc_draw_consumer draw,
    void *draw_context,gh_id_post_message post,void *post_context)
{
    if(!h || h->ticks || h->phase!=GH_HOST_RUNNING)return GH_HOST_ARGUMENT;
    if(!on_owner(h))return GH_HOST_THREADS;
    h->mc_draw=draw;h->mc_draw_context=draw_context;
    h->mc_post=post;h->mc_post_context=post_context;return GH_HOST_OK;
}
gh_host_error gh_startup_host_set_continuation(gh_startup_host *h,const gh_startup_continuation *c)
{
    char *path=0;
    if(!h || !c || h->ticks || h->phase!=GH_HOST_RUNNING)return GH_HOST_ARGUMENT;
    if(!on_owner(h))return GH_HOST_THREADS;
    if((c->enabled!=0 && c->enabled!=1) || (c->muted!=0 && c->muted!=1) ||
       (c->enabled && c->audio_dsp_policy!=GH_SE_DSP_NATIVE_LINEAR_REFERENCE))return GH_HOST_ARGUMENT;
    if(c->ffmpeg_path){if(!*c->ffmpeg_path)return GH_HOST_ARGUMENT;path=copy_string(c->ffmpeg_path);if(!path)return GH_HOST_MEMORY;}
    free(h->ffmpeg_path);h->ffmpeg_path=path;h->continuation=*c;
    h->continuation.ffmpeg_path=h->ffmpeg_path;
    if(c->enabled && gh_frame_seed_0031ceb8(&h->frame_random,&h->game_init.random,GH_FRAME_CHOP_REFERENCE)!=GH_FRAME_OK)
        return GH_HOST_ASSET;
    return GH_HOST_OK;
}
gh_host_error gh_startup_host_set_display_initialize(gh_startup_host *h,gh_host_display_initialize initialize,void *context)
{
 if(!h||!initialize||!context||h->ticks||h->phase!=GH_HOST_RUNNING)return GH_HOST_ARGUMENT;
 if(!on_owner(h))return GH_HOST_THREADS;
 if(h->display_initialize&&(h->display_initialize!=initialize||h->display_initialize_context!=context))return GH_HOST_ARGUMENT;
 h->display_initialize=initialize;h->display_initialize_context=context;return GH_HOST_OK;
}
const gh_screen_textures *gh_startup_host_screen_textures(const gh_startup_host *h)
{return h&&h->screen_textures.initialized?&h->screen_textures:NULL;}
gh_id_error gh_startup_host_display_initialize_0030cf10(gh_startup_host *h,uint32_t *frontier)
{
 if(!h||!frontier)return GH_ID_ARGUMENT;*frontier=0;
 if(!on_owner(h))return GH_ID_ARGUMENT;
 gh_display_status e=gh_screen_textures_initialize_0030cf10(&h->screen_textures,&h->display);
 if(e){*frontier=0x30cf10;return GH_ID_UNSUPPORTED;}
 if(!h->display_initialize){*frontier=0x30cf10;return GH_ID_UNSUPPORTED;}
 gh_id_error id=h->display_initialize(h->display_initialize_context,&h->screen_textures,frontier);
 if(id&&!*frontier)*frontier=0x30cf10;
 return id;
}
#include "startup_display_field.inc"

gh_host_error gh_startup_host_set_render_warm_reset(gh_startup_host *h,gh_host_render_reset reset,void *context)
{
 if(!h||!reset||!context||h->ticks||h->phase!=GH_HOST_RUNNING)return GH_HOST_ARGUMENT;
 if(!on_owner(h))return GH_HOST_THREADS;
 if(h->render_warm_reset&&(h->render_warm_reset!=reset||h->render_warm_context!=context))return GH_HOST_ARGUMENT;
 h->render_warm_reset=reset;h->render_warm_context=context;return GH_HOST_OK;
}
gh_id_error gh_startup_host_render_warm_reset_0031a338(gh_startup_host *h,uint32_t *frontier)
{
 if(!h||!frontier)return GH_ID_ARGUMENT;
 *frontier=0;
 if(!on_owner(h))return GH_ID_ARGUMENT;
 if(!h->render_warm_reset){*frontier=0x31a338;return GH_ID_UNSUPPORTED;}
 uint32_t frame;memcpy(&frame,(const uint8_t*)&h->work+0x210,4);
 const gh_host_render_reset_request request={frame,h->work.flags,(uint32_t)h->work.mode,frame&1u};
 gh_id_error e=h->render_warm_reset(h->render_warm_context,&request,frontier);
 if(e){if(!*frontier)*frontier=0x31a338;return e;}
 /* Only unfinished current-build markers. Completed serials/ready metadata
  * still describe the independently owned previous frame. */
 h->mc_frame_pending=h->scene_frame_pending=h->scene_frame_open=0;
 return GH_ID_OK;
}
gh_host_error gh_startup_host_set_mc_frame_begin(gh_startup_host *h,gh_host_mc_frame_begin begin,void *context)
{
    if(!h || h->ticks || h->phase!=GH_HOST_RUNNING)return GH_HOST_ARGUMENT;
    if(!on_owner(h))return GH_HOST_THREADS;
    h->mc_begin=begin;h->mc_begin_context=context;return GH_HOST_OK;
}
gh_host_error gh_startup_host_set_peripheral_input(gh_startup_host *h,gh_input_poll_source source,void *context)
{
 if(!h||!on_owner(h)||h->phase!=GH_HOST_RUNNING||h->ticks)return GH_HOST_ARGUMENT;
 h->peripheral_input=(gh_peripheral_input){source,context,0};return GH_HOST_OK;
}
gh_host_error gh_startup_host_observe_enemies(gh_startup_host*h,
 gh_native_enemy_observer emit,void*context,uint64_t*epoch,size_t*count)
{
 if(!h||!emit||!epoch||!count)return GH_HOST_ARGUMENT;
 if(!on_owner(h))return GH_HOST_THREADS;
 *epoch=0;*count=0;
 if(h->phase!=GH_HOST_RUNNING||!h->services)return GH_HOST_OK;
 return gh_game_services_observe_enemies(h->services,emit,context,epoch,count)?GH_HOST_ASSET:GH_HOST_OK;
}

gh_host_error gh_startup_host_set_input(gh_startup_host *h,const gh_native_input_snapshot *input)
{
    if(!h || !input || h->phase!=GH_HOST_RUNNING)return GH_HOST_ARGUMENT;
    if(!on_owner(h))return GH_HOST_THREADS;
    return gh_native_input_store_work(&h->work,input)?GH_HOST_OK:GH_HOST_ARGUMENT;
}
#ifdef GH_NATIVE_STARTUP_QA
static int qa_r102_dead_read(const gh_game_init_state *init, const gh_room_state *room,
                             uint8_t stamp)
{
    gh_game_title_player *actor = NULL;
    int dead;
    if (gh_enemy_manager_get_00290868(init, stamp, &actor)) return -1;
    /* room_r102_dead_stamp counts a successful lookup with no live actor as dead. */
    if (!actor) return 1;
    if (gh_r100_enemy_dead_0028fb38(room, actor, &dead) != GH_R100_SCRIPT_OK) return -1;
    return dead;
}

gh_host_error gh_startup_host_observe_resources(gh_startup_host *h,gh_native_resource_observation *out)
{
 if(!h||!out)return GH_HOST_ARGUMENT;
 if(!on_owner(h))return GH_HOST_THREADS;
 memset(out,0,sizeof(*out));
 if(!h->ticks||h->phase!=GH_HOST_RUNNING||h->unavailable_entry||
    h->game_loop.game_state[0]!=4||!h->services)return GH_HOST_OK;
 return gh_game_services_observe_resources(h->services,out)?GH_HOST_ASSET:GH_HOST_OK;
}

gh_host_error gh_startup_host_observe_enemy_context(gh_startup_host*h,
 gh_native_enemy_context_observer emit,void*context,uint64_t*epoch,int*completed)
{
 if(!h||!emit||!epoch||!completed)return GH_HOST_ARGUMENT;
 if(!on_owner(h))return GH_HOST_THREADS;
 *epoch=0;*completed=h->ticks&&h->phase==GH_HOST_RUNNING&&!h->unavailable_entry;
 if(!*completed||h->game_loop.game_state[0]!=4||!h->services)return GH_HOST_OK;
 const int saved_errno=errno;fenv_t env;const int have_env=fegetenv(&env)==0;
 const gh_host_error result=gh_game_services_observe_enemy_context(h->services,emit,context,epoch)?GH_HOST_ASSET:GH_HOST_OK;
 if(have_env)fesetenv(&env);errno=saved_errno;return result;
}

gh_host_error gh_startup_host_observe_r102_room(gh_startup_host *h,
                                                gh_native_r102_room_observation *out)
{
    if (!h || !out) return GH_HOST_ARGUMENT;
    if (!on_owner(h)) return GH_HOST_THREADS;
    *out = (gh_native_r102_room_observation){.dead2=-1, .dead16=-1, .area15_inside=-1};
    out->completed = h->ticks && h->phase == GH_HOST_RUNNING && !h->unavailable_entry;
    if (!out->completed || h->work.room != 0x102 || h->game_loop.game_state[0] != 4)
        return GH_HOST_OK;

    const uint64_t epoch = gh_game_services_qa_r102_room_epoch(h->services);
    if (!epoch) return GH_HOST_OK;
    gh_game_services_scene_view view = {0};
    if (gh_game_services_get_scene_view(h->services, &view) || !view.root ||
        view.root->work != &h->work || view.root->init != &h->game_init)
        return GH_HOST_OK;
    out->room_epoch = epoch;
    const uint8_t *page = view.room_state->active;
    uint32_t flags;
    memcpy(&out->defeats, page + 0x1610, sizeof(out->defeats));
    memcpy(&flags, page + 4, sizeof(flags));
    out->door_open = (flags & (UINT32_C(1) << 29)) != 0;
    out->dead2 = qa_r102_dead_read(&h->game_init, view.room_state, 2);
    out->dead16 = qa_r102_dead_read(&h->game_init, view.room_state, 16);

    /* 0F is the original AT record ID. Units are independent of their list slot. */
    gh_at_native_unit unit = {0};
    if (view.scene_at && view.scene_at->ready && view.scene_at->native_units &&
        gh_scene_at_find_id_002c3118(view.scene_at, 0x0f, &unit) == GH_AT_OK &&
        unit.bytes && unit.handle && unit.size >= 0x54) {
        memcpy(&flags, unit.bytes + 0x50, sizeof(flags));
        out->area15_inside = (int)(flags >> 31);
    }
    return GH_HOST_OK;
}

gh_host_error gh_startup_host_qa_set_title_audio_hold(gh_startup_host *h,
    gh_qa_title_audio_checkpoint hold)
{
    if(!h || !on_owner(h) || h->phase!=GH_HOST_RUNNING || h->ticks ||
       h->qa_title_audio_hold.tick || !gh_qa_title_hold_valid(hold))return GH_HOST_ARGUMENT;
    h->qa_title_audio_hold=hold;
    return GH_HOST_OK;
}
gh_voice_status gh_startup_host_qa_wait_title_finite_audio(gh_startup_host *h,
    gh_qa_title_audio_checkpoint expected,gh_qa_finite_audio_wait *out)
{
    uint16_t next=0;
    if(!h||!out||!on_owner(h)||h->phase!=GH_HOST_RUNNING)return GH_VOICE_ARGUMENT;
    memcpy(&next,(const uint8_t*)&h->work+0x5b4,2);
    fprintf(stderr,"QA_REAL_FINITE_AUDIO_GATE tick=%llu room=%u next=%u state=%u phase=%u sound_exit_begun=%u\n",
        (unsigned long long)h->ticks,(unsigned)h->work.room,(unsigned)next,
        (unsigned)h->game_loop.game_state[0],(unsigned)h->game_loop.game_state[1],(unsigned)h->sound_exit.begun);
    if(!gh_qa_title_audio_boundary(expected,h->ticks,h->work.room,next,h->game_loop.game_state[0],
       h->game_loop.game_state[1],h->sound_exit.begun)||!h->audio_output||!h->voices)
        return GH_VOICE_UNSUPPORTED;
    const unsigned before=gh_se_voice_active_nodes(h->voices);
    gh_voice_status e=gh_audio_output_qa_wait_finite_title(h->audio_output,3000,out);
    fprintf(stderr,"QA_REAL_FINITE_AUDIO_WAIT tick=%llu status=%u sources=%u pending=%u elapsed_ms=%u timed_out=%u engine_nodes_before=%u engine_nodes_after=%u\n",
        (unsigned long long)h->ticks,(unsigned)e,out->sources,out->pending,out->elapsed_ms,
        (unsigned)out->timed_out,before,gh_se_voice_active_nodes(h->voices));
    return e;
}

gh_host_error gh_startup_host_qa_enable_r105_exit_fixture(gh_startup_host *h)
{
    if(!h||h->ticks||h->phase!=GH_HOST_RUNNING)return GH_HOST_ARGUMENT;
    if(!on_owner(h))return GH_HOST_THREADS;
    h->qa_r105_exit_fixture=1;
    return GH_HOST_OK;
}

gh_host_error gh_startup_host_qa_r003_title_handoff(gh_startup_host *h)
{
    if(!h||h->phase!=GH_HOST_RUNNING||h->work.room!=0x20||
       h->game_loop.game_state[0]!=5||h->event_reserve.flags)return GH_HOST_ARGUMENT;
    if(!on_owner(h))return GH_HOST_THREADS;
    uint8_t *work=(uint8_t *)&h->work;
    if(work[0x5b4]!=0||work[0x5b5]!=1||work[0x5b8]!=1)return GH_HOST_ARGUMENT;
    gh_r100_exit_event_reserve_00000a38(&h->event_reserve);
    work[0x5b4]=3;
    work[0x5b5]=work[0x5b8]=0;
    work[0x5ba]=0xff;
    memset(work+0x5c0,0,12);
    memset(work+0x5d0,0,4);
    return GH_HOST_OK;
}

gh_qa_game_over_state gh_startup_host_qa_game_over_state(const gh_startup_host *h)
{
    gh_qa_game_over_state result={0};
    if(!h||!on_owner(h))return result;
    result.continue_count=h->game_init.continue_count;
    if(h->phase!=GH_HOST_RUNNING||h->game_loop.game_state[0]!=4||!(h->work.flags&8u))
        return result;
    gh_game_services_scene_view scene;
    if(gh_game_services_get_scene_view(h->services,&scene))return result;
    size_t size=0;
    const uint8_t *fields=gh_game_cockpit_fields(scene.cockpit,&size);
    /* 1410A8 enters 13D7B0 when the panel is active and phase92 is one.
     * The authored default at 90 selects Retry. */
    result.retry_ready=fields&&size>0x23bc&&fields[0x23bc]==1&&
        fields[0x92]==1&&fields[0x93]==0&&fields[0x90]==1;
    return result;
}
static gh_qa_enemy_status qa_enemy_status(const gh_title_player_view *view,uint32_t handle)
{
    gh_qa_enemy_status result={0};
    if(!view->bytes||view->size<0x642||!view->alias_f0)return result;
    const uint8_t *actor=view->bytes;
    if((actor[0x2fe]!=1&&actor[0x2fe]!=2&&actor[0x2fe]!=4)||actor[0x2ff]!=2)return result;
    result.handle=handle;
    memcpy(result.position,view->alias_f0,sizeof(result.position));
    memcpy(&result.stamp,actor+0x640,2);
    memcpy(&result.hp,actor+0x54a,2);
    result.state=actor[0x2f4];
    result.substate=actor[0x2f5];
    result.phase=actor[0x2f6];
    result.ready=1;
    return result;
}
gh_qa_enemy_status gh_startup_host_qa_enemy_status(const gh_startup_host *h,uint32_t handle)
{
    gh_title_player_view view={0};
    if(!h||!on_owner(h)||!handle||h->game_loop.game_state[0]!=4||
       gh_game_services_actor_view(h->services,handle,&view)){
        const gh_qa_enemy_status missing={0};
        return missing;
    }
    return qa_enemy_status(&view,handle);
}
gh_qa_enemy_status gh_startup_host_qa_enemy_stamp(const gh_startup_host *h,unsigned stamp)
{
    const gh_qa_enemy_status missing={0};
    if(!h||!on_owner(h)||h->game_loop.game_state[0]!=4)return missing;
    const gh_player_target_bindings targets=gh_game_services_scene_targets(h->services);
    if(!targets.pools)return missing;
    for(size_t i=0;i<targets.pools->object_slots;i++){
        const gh_room_object_binding *binding=targets.pools->objects+i;
        if(binding->kind!=GH_ROOM_OBJECT_ENEMY||!binding->object)continue;
        const gh_game_title_player *enemy=binding->object;
        const gh_qa_enemy_status actor=qa_enemy_status(&enemy->view,binding->handle);
        if(actor.ready&&actor.stamp==stamp)return actor;
    }
    return missing;
}
gh_qa_enemy_status gh_startup_host_qa_nearest_enemy_dependency(const gh_startup_host *h,const float origin[3],uint32_t dependency_kind)
{
    gh_qa_enemy_status nearest={0};
    if(!h||!origin||!on_owner(h)||h->game_loop.game_state[0]!=4)return nearest;
    const gh_player_target_bindings targets=gh_game_services_scene_targets(h->services);
    if(!targets.pools)return nearest;
    float best=144.f;
    for(size_t i=0;i<targets.pools->object_slots;i++){
        const gh_room_object_binding *binding=targets.pools->objects+i;
        if(binding->kind!=GH_ROOM_OBJECT_ENEMY||!binding->object)continue;
        const gh_game_title_player *enemy=binding->object;
        const gh_qa_enemy_status actor=qa_enemy_status(&enemy->view,binding->handle);
        if(!actor.ready||!actor.hp||actor.hp>=0x8000||enemy->view.bytes[0x617])continue;
        uint32_t dependency;
        memcpy(&dependency,enemy->view.bytes+0x564,4);
        if(dependency!=dependency_kind)continue;
        const float dx=actor.position[0]-origin[0],dz=actor.position[2]-origin[2];
        const float dy=actor.position[1]-origin[1],distance=dx*dx+dz*dz;
        if(distance<best&&dy>=-1.25f&&dy<=1.25f){
            nearest=actor;
            best=distance;
        }
    }
    return nearest;
}

int gh_startup_host_qa_r101_resources(const gh_startup_host *h, gh_qa_r101_resources *out)
{
    if(!h||!out||!h->services||h->work.room!=0x101)return 0;
    *out=(gh_qa_r101_resources){0};
    memcpy(&out->heat,h->game_init.heat+4,sizeof(out->heat));
    memcpy(&out->threshold,h->game_init.heat+12,sizeof(out->threshold));
    out->heat_active=h->game_init.heat[0x10];
    memcpy(&out->key_cards,h->save_bytes+0x68,sizeof(out->key_cards));
    const unsigned slots=h->save_bytes[0x156]<6?h->save_bytes[0x156]:6;
    for(unsigned i=0;i<slots;++i)out->roulette_stock+=h->save_bytes[0xa8+i]!=0;
    return 1;
}

int gh_startup_host_qa_heat_ready(const gh_startup_host *h)
{
    if(!h||!h->services||h->work.room!=0x103||h->game_init.heat[0x10])return 0;
    float current,threshold;
    memcpy(&current,h->game_init.heat+4,sizeof(current));
    memcpy(&threshold,h->game_init.heat+12,sizeof(threshold));
    return threshold>0&&current>=threshold;
}

gh_qa_enemy_status gh_startup_host_qa_nearest_em00(const gh_startup_host *h,const float origin[3])
{
    return gh_startup_host_qa_nearest_enemy_dependency(h,origin,0x200);
}
#endif
gh_host_error gh_startup_host_set_fade_consumer(gh_startup_host *h,gh_host_fade_consumer consumer,void *context)
{
    if(!h || h->ticks || h->phase!=GH_HOST_RUNNING)return GH_HOST_ARGUMENT;
    if(!on_owner(h))return GH_HOST_THREADS;
    h->fade_consumer=consumer;h->fade_context=context;return GH_HOST_OK;
}
gh_host_error gh_startup_host_set_scene_ui_consumers(gh_startup_host *h,const gh_host_scene_ui_callbacks *callbacks)
{
    if(!h||!callbacks||h->ticks||h->phase!=GH_HOST_RUNNING)return GH_HOST_ARGUMENT;
    if(!on_owner(h))return GH_HOST_THREADS;h->scene_ui=*callbacks;return GH_HOST_OK;
}
gh_host_error gh_startup_host_set_world_consumer(gh_startup_host *h,gh_object_static_emit emit,void *context)
{
    if(!h||h->ticks||h->phase!=GH_HOST_RUNNING)return GH_HOST_ARGUMENT;
    if(!on_owner(h))return GH_HOST_THREADS;
    h->world_emit=emit;h->world_context=context;return GH_HOST_OK;
}
gh_host_error gh_startup_host_set_shadow_consumer(gh_startup_host *h,gh_shadow_emit emit,void *context)
{
    if(!h||h->ticks||h->phase!=GH_HOST_RUNNING)return GH_HOST_ARGUMENT;
    if(!on_owner(h))return GH_HOST_THREADS;
    h->shadow_emit=emit;h->shadow_context=context;return GH_HOST_OK;
}
gh_host_error gh_startup_host_resolve_tex0(gh_startup_host *h,uint64_t tex0,const gh_stage_material **material)
{
    if(!h||!material)return GH_HOST_ARGUMENT;
    if(GetCurrentThreadId()!=h->owner_thread)return GH_HOST_THREADS;
    gh_stage_status e=gh_stage_tex0_material(h->game_stage.textures,tex0,material);
    return !e?GH_HOST_OK:e==GH_STAGE_MEMORY?GH_HOST_MEMORY:GH_HOST_ASSET;
}
gh_host_error gh_startup_host_read_warp_tail(gh_startup_host *h,uint8_t *rgba,size_t bytes)
{
    if(!h||!rgba||!h->display.initialized||h->display.screen_width!=512||h->display.screen_lines!=448)
        return GH_HOST_ARGUMENT;
    if(GetCurrentThreadId()!=h->owner_thread)return GH_HOST_THREADS;
    return gh_stage_read_warp_tail(h->game_stage.textures,rgba,bytes)?GH_HOST_ASSET:GH_HOST_OK;
}
gh_host_error gh_startup_host_read_scene_wrap_row(gh_startup_host *h,uint32_t pixels[256])
{
    if(!h||!pixels||!h->display.initialized||h->display.screen_width!=512||h->display.screen_lines!=448)
        return GH_HOST_ARGUMENT;
    if(GetCurrentThreadId()!=h->owner_thread)return GH_HOST_THREADS;
    for(unsigned x=0;x<256;++x)
        if(gh_stage_vram_ct32(h->game_stage.textures,0x0e00,8,x*2,511,pixels+x))return GH_HOST_ASSET;
    return GH_HOST_OK;
}
gh_host_error gh_startup_host_set_actor_consumer(gh_startup_host *h,gh_actor_draw_emit emit,void *context)
{
    if(!h||h->ticks||h->phase!=GH_HOST_RUNNING)return GH_HOST_ARGUMENT;
    if(!on_owner(h))return GH_HOST_THREADS;
    h->actor_emit=emit;h->actor_context=context;return GH_HOST_OK;
}
gh_host_error gh_startup_host_set_effect_consumer(gh_startup_host *h,gh_effect_trans_emit emit,void *context)
{
    if(!h||h->ticks||h->phase!=GH_HOST_RUNNING)return GH_HOST_ARGUMENT;
    if(!on_owner(h))return GH_HOST_THREADS;
    h->effect_emit=emit;h->effect_context=context;return GH_HOST_OK;
}

#ifdef GH_NATIVE_STARTUP_QA
static void trace_soft_reset_owners(gh_startup_host *h,const char *tag)
{
gh_game_services_scene_view owners={0};
const int known=h->services&&!gh_game_services_get_scene_view(h->services,&owners);
fprintf(stderr,"%s {\"tick\":%llu,\"main\":%u,\"phase\":%u,\"room\":%u,\"next_room\":%u,\"work_flags\":%u,\"iso_entries\":%zu,\"game_assets_loaded\":%u,\"loaded_bundles\":%u,\"services_known\":%u,\"room_pack_loaded\":%u,\"room_pack_allocation\":%u,\"module_bound\":%u,\"module_allocation\":%u,\"player_ready\":%u,\"pools_initialized\":%u,\"vector_counts\":[%u,%u,%u,%u],\"arena_live_counts\":[%u,%u,%u],\"block_used_counts\":[%u,%u],\"scene_at_ready\":%u,\"title_owner_present\":%u,\"cockpit_owner_present\":%u,\"sound_nodes\":%u}\n",
    tag,(unsigned long long)h->ticks,h->game_loop.game_state[0],h->game_loop.game_state[1],
    (unsigned)(uint16_t)h->work.room,(unsigned)((uint8_t*)&h->work)[0x5b4]|((unsigned)((uint8_t*)&h->work)[0x5b5]<<8),
    h->work.flags,gh_disc_count(h->disc),(unsigned)h->game_assets_loaded,h->bundle_count,(unsigned)known,
    (unsigned)(known&&owners.room_pack&&owners.room_pack->loaded),(unsigned)(known&&owners.room_pack&&owners.room_pack->allocation.pointer!=NULL),
    (unsigned)(known&&owners.module&&owners.module->bound),(unsigned)(known&&owners.module&&owners.module->input.allocation.pointer!=NULL),
    (unsigned)(known&&owners.title_player&&owners.title_player->ready),(unsigned)(known&&owners.pools&&owners.pools->initialized),
    known&&owners.pools?owners.pools->vectors[0].count:0,known&&owners.pools?owners.pools->vectors[1].count:0,
    known&&owners.pools?owners.pools->vectors[2].count:0,known&&owners.pools?owners.pools->vectors[3].count:0,
    known&&owners.pools?owners.pools->arenas[0].live_allocations:0,known&&owners.pools?owners.pools->arenas[1].live_allocations:0,
    known&&owners.pools?owners.pools->arenas[2].live_allocations:0,known&&owners.pools?owners.pools->blocks[0].used_count:0,
    known&&owners.pools?owners.pools->blocks[1].used_count:0,(unsigned)(known&&owners.scene_at&&owners.scene_at->ready),
    (unsigned)(known&&owners.title!=NULL),(unsigned)(known&&owners.cockpit!=NULL),h->voices?gh_se_voice_active_nodes(h->voices):0);
}
#endif
static void host_update_sound(gh_startup_host *h)
{
    if(h->phase==GH_HOST_RUNNING && h->continuation.enabled && h->sound_scene.startup_bound){
        gh_sound_scene_status scene=gh_sound_scene_tick_002caf28(&h->sound_scene,&h->work,h->game_children);
        if(scene){
            if(scene==GH_SOUND_SCENE_UNSUPPORTED){
                entry_frontier(h,h->sound_scene.frontier?h->sound_scene.frontier:0x2caf28,0,scene);h->phase=GH_HOST_FRONTIER;
            }else{
                fprintf(stderr,"Native audio scene update failed (%d at %08X)\n",(int)scene,h->sound_scene.frontier);
                failure(h,GH_HOST_AUDIO,scene);h->phase=GH_HOST_FAILED;
            }
        }
    }
    if(h->phase==GH_HOST_RUNNING && h->bgm){
        /* Actual second callee of2CA470, before its later SE flush. Other
         * sound sub-updates are not silently implemented by this subset. */
        gh_bgm_status bgm=gh_bgm_requests_update_002d0938(h->bgm,&h->work);
        if(bgm){
            if(bgm==GH_BGM_UNSUPPORTED){
                uint32_t frontier=gh_bgm_requests_frontier(h->bgm);
                entry_frontier(h,frontier?frontier:0x2d0938,0,bgm);h->phase=GH_HOST_FRONTIER;
            }else{
                fprintf(stderr,"Native BGM update failed (%d at %08X)\n",(int)bgm,gh_bgm_requests_frontier(h->bgm));
                failure(h,GH_HOST_AUDIO,bgm);h->phase=GH_HOST_FAILED;
            }
        }
    }
    if(h->phase==GH_HOST_RUNNING && h->voices){
        gh_voice_status audio=gh_sound_control_flush_se_002ca5d8(&h->sound_control,h->voices);
        if(audio==GH_VOICE_UNSUPPORTED){
            uint32_t frontier=gh_se_voice_frontier(h->voices);
            entry_frontier(h,frontier?frontier:0x2ca5d8,
                frontier&&frontier<0x100000?"snddrv.irx":NULL,audio);
            h->phase=GH_HOST_FRONTIER;
        }else if(audio){
            fprintf(stderr,"Native sound effects update failed (%d at %08X)\n",(int)audio,gh_se_voice_frontier(h->voices));
            failure(h,GH_HOST_AUDIO,audio);h->phase=GH_HOST_FAILED;
        }
    }
    if(h->phase==GH_HOST_RUNNING && h->enemy_banks){
        /* Actual2CA558 visits52 bank loads after the original voice updates. */
        gh_enemy_se_status bank=gh_enemy_se_banks_update_002cf440(h->enemy_banks);
        if(bank){entry_frontier(h,gh_enemy_se_frontier(h->enemy_banks)?gh_enemy_se_frontier(h->enemy_banks):0x2cf440,0,bank);h->phase=GH_HOST_FRONTIER;}
    }
    if(h->phase==GH_HOST_RUNNING&&h->event_audio.control){
        // Original 2CA558 updates channel 1 after the SE bank loop.
        gh_game_event_status audio=gh_event_audio_channel1_tick_002d0068(&h->event_audio);
        if(audio){
            entry_frontier(h,h->event_audio.frontier?h->event_audio.frontier:0x2d0068,0,audio);
            h->phase=GH_HOST_FRONTIER;
        }
    }
}

static gh_reset_status soft_reset_sound(gh_startup_host *h,int *detail,uint32_t *frontier)
{
 gh_sound_scene_exit shutdown={0};
 gh_sound_exit_status sound=gh_sound_scene_exit_bind(&shutdown,&h->sound_scene,h->bgm,h->voices);
 if(sound){*detail=(int)sound;*frontier=0x2ca040;return GH_RESET_FAILED;}
 if(!h->soft_reset_sound_started){
#ifdef GH_NATIVE_STARTUP_QA
  unsigned voices_before=gh_se_voice_active_nodes(h->voices),music_before=gh_bgm_requests_active(h->bgm);
  uint32_t flags_before=h->sound_control.flags_ac;
#endif
  sound=gh_sound_shutdown_release_linked(&shutdown);
#ifdef GH_NATIVE_STARTUP_QA
  fprintf(stderr,"QA_SOFT_RESET_AUDIO {\"tick\":%llu,\"se_before\":%u,\"se_after\":%u,\"bgm_before\":%u,\"bgm_after\":%u,\"bgm_pending\":%u,\"flags_ac_before\":%u,\"flags_ac_after\":%u,\"status\":%u}\n",
   (unsigned long long)h->ticks,voices_before,gh_se_voice_active_nodes(h->voices),music_before,
   gh_bgm_requests_active(h->bgm),gh_bgm_requests_pending(h->bgm),flags_before,h->sound_control.flags_ac,(unsigned)sound);
#endif
  if(sound){
   *detail=shutdown.detail?shutdown.detail:(int)sound;
   *frontier=shutdown.frontier;
   return sound==GH_SOUND_EXIT_UNSUPPORTED?GH_RESET_UNSUPPORTED:GH_RESET_FAILED;
  }
  int accepted=0;
  *detail=gh_se_voice_request_stop_00375050(h->voices,0,0,&accepted);
  if(*detail){*frontier=0x375050;return GH_RESET_FAILED;}
  h->soft_reset_sound_started=1;
#ifdef GH_NATIVE_STARTUP_QA
  fprintf(stderr,"QA_SOFT_RESET_DRIVER {\"tick\":%llu,\"global_stop_accepted\":%d,\"kind1_busy\":%d}\n",
   (unsigned long long)h->ticks,accepted,gh_se_voice_driver_busy_00375180(h->voices));
#endif
 }
 if(gh_se_voice_driver_busy_00375180(h->voices)){
  host_update_sound(h);
  if(h->phase==GH_HOST_RUNNING)return GH_RESET_PENDING;
  *detail=h->subsystem_error;*frontier=h->unavailable_entry?h->unavailable_entry:0x2ca470;
  return h->phase==GH_HOST_FRONTIER?GH_RESET_UNSUPPORTED:GH_RESET_FAILED;
 }
#ifdef GH_NATIVE_STARTUP_QA
 uint32_t before[3]={0},after[3]={0};
 gh_audio_startup_ready(h->sound_scene.registry,before,before+1,before+2);
#endif
 sound=gh_sound_shutdown_reset_tables(&shutdown,&h->event_audio);
 /* The persistent sample heap closes last, after both room heaps. */
 static const uint32_t heaps[]={0x6036a0,0x603310,0x602f80};
 for(unsigned i=0;!sound&&i<sizeof(heaps)/sizeof(heaps[0]);i++)
  sound=gh_sound_heap_close_002cd780(&shutdown,heaps[i]);
#ifdef GH_NATIVE_STARTUP_QA
 gh_audio_startup_ready(h->sound_scene.registry,after,after+1,after+2);
 fprintf(stderr,"QA_SOFT_RESET_TABLES {\"tick\":%llu,\"before\":[%u,%u,%u],\"after\":[%u,%u,%u],\"closed\":[%u,%u,%u],\"status\":%u,\"frontier\":\"%08X\"}\n",
  (unsigned long long)h->ticks,before[0],before[1],before[2],after[0],after[1],after[2],
  (unsigned)h->sound_control.room_heaps[0].closed,(unsigned)h->sound_control.room_heaps[1].closed,
  (unsigned)h->sound_control.startup_heap.closed,(unsigned)sound,shutdown.frontier);
#endif
 if(sound){
  *detail=shutdown.detail?shutdown.detail:(int)sound;*frontier=shutdown.frontier?shutdown.frontier:0x2ca148;
  return sound==GH_SOUND_EXIT_BUSY||sound==GH_SOUND_EXIT_UNSUPPORTED?GH_RESET_UNSUPPORTED:GH_RESET_FAILED;
 }
 /* AIXP takes a second ADXT reference on PS2. The host admits only per-stream
  * ADX decoders and synchronous PCM jobs, so the final ADXT release checks
  * both native providers. There is no shared AIXP player or ADX worker to join. */
 gh_bgm_status music=gh_bgm_requests_finish_native(h->bgm);
 if(music){*detail=(int)music;*frontier=0x324ac8;return music==GH_BGM_BUSY?GH_RESET_UNSUPPORTED:GH_RESET_FAILED;}
 gh_voice_status se=gh_se_voice_finish_external_adx(h->voices);
 if(se){*detail=(int)se;*frontier=0x324ac8;return se==GH_VOICE_UNSUPPORTED?GH_RESET_UNSUPPORTED:GH_RESET_FAILED;}
 return GH_RESET_OK;
}

/* Read-only proof for2962F0. The original Quit/release services own every
 * detach below; this guard must never abort an active Event to make it pass. */
static gh_game_event_status event_module_quiescent(void *context,gh_event_module_release_phase phase,
 const gh_game_event *event,const gh_event_module *module,const gh_event_link *link,
 uint32_t *frontier,int *relative,int *detail)
{
 gh_startup_host *h=context;
 if(!h||!frontier||!relative||!detail||event!=&h->event||module!=&h->event_module||link!=&h->event_link)return GH_EVENT_ARGUMENT;
 *frontier=0;*relative=0;*detail=0;
 if((phase==GH_EVENT_MODULE_VERIFY_UNLINK&&(!link->bound||link->module!=module||link->module_job!=module->job))||
    (phase==GH_EVENT_MODULE_VERIFY_FREE&&link->bound)){*frontier=0x2be8b0;return GH_EVENT_UNSUPPORTED;}
 if((event->fields.flags&4)||h->event_play.quit_pending||(h->event_quit.started&&!h->event_quit.completed)){
  *frontier=0x296ef0;return GH_EVENT_UNSUPPORTED;
 }
 if(h->event_quit.completed&&(!h->event_quit.started||h->event_quit.event!=event||
    h->event_quit.components!=&h->event_link.components||h->event_quit.work!=&h->work)){
  *frontier=0x296ef0;return GH_EVENT_ARGUMENT;
 }
 if(h->event_timing.allocation.pointer||h->event_timing.components){*frontier=0x5578;*relative=1;return GH_EVENT_UNSUPPORTED;}
 if(!event_actor_owners_released(h)||
    (h->event_actor_create.bindings.components&&!h->event_actor_release.complete)||
    ((h->event_actor_play.initialized||h->event_actor_play.active)&&!h->event_actor_release.complete)){
  *frontier=0x297ad0;return GH_EVENT_UNSUPPORTED;
 }
 if(h->game_init.active_camera==&h->event_camera.identity||h->event_camera.motion.bytes||
    (h->event_camera_quit.stage&&h->event_camera_quit.stage<4)){
  *frontier=0x4d50;*relative=1;return GH_EVENT_UNSUPPORTED;
 }
 if(h->event_data.components||h->event_data.bound||h->event_data.data||
    h->event_effect_play.data||h->event_effect_play.esp||h->event_effect_play.emitters||
    (h->event_effect_quit.play&&!h->event_effect_quit.completed)||
    h->event_light_filter.components||h->event_light_filter.data||h->event_additional_light.link||
    h->event_additional_light.data||h->event_scr_light.data||h->event_message_play.data){
  *frontier=h->event_quit.completed?0x2974f0:0x296ef0;return GH_EVENT_UNSUPPORTED;
 }
 if(h->event_play.components&&!h->event_quit.completed){*frontier=0x296ef0;return GH_EVENT_UNSUPPORTED;}
 gh_game_effects *effects=h->event_effect_play.effects;
 if(h->services){gh_game_services_scene_view scene;
  if(gh_game_services_get_scene_view(h->services,&scene)){*frontier=0x5478;*relative=1;return GH_EVENT_CALLEE;}
  if(effects&&effects!=scene.effects){*frontier=0x5478;*relative=1;return GH_EVENT_ARGUMENT;}effects=scene.effects;
 }
 if(effects){
  if(effects->event_registered_41c||effects->event_data.bytes){*frontier=0x5478;*relative=1;return GH_EVENT_UNSUPPORTED;}
  const gh_r207_allocation sources[2]={module->allocation,h->event_resource.allocation};
  const size_t sizes[2]={module->allocated_bytes,h->event_resource.allocated_bytes};
  for(unsigned i=0;i<2;i++)if(sources[i].pointer){int borrowed=0;
   gh_effect_status status=gh_effect_create_source_has_live_refs(effects,sources[i].pointer,sizes[i],&borrowed);
   if(status||borrowed){*frontier=0x30ee08;*detail=status;return status==GH_EFFECT_ARGUMENT?GH_EVENT_CALLEE:GH_EVENT_UNSUPPORTED;}
  }
 }
 return GH_EVENT_OK;
}

static gh_reset_status soft_reset_event_module(gh_startup_host *h,int *detail,uint32_t *frontier)
{
 const gh_event_module_release_bindings bindings={&h->event,&h->event_module,&h->event_link,event_module_quiescent,h};
 gh_game_event_status status;
 /* Core's no-allocation path needs no free callback. The host still checks
  * for active component/camera/effect consumers before resetting the Event. */
 if(!h->event_module.allocation.pointer&&!h->event_link.bound){int relative=0;
  status=event_module_quiescent(h,GH_EVENT_MODULE_VERIFY_FREE,&h->event,&h->event_module,&h->event_link,frontier,&relative,detail);
  h->event_link_relative=relative;
  if(status){if(!*detail)*detail=(int)status;return status==GH_EVENT_UNSUPPORTED?GH_RESET_UNSUPPORTED:GH_RESET_FAILED;}
 }
 status=gh_event_module_release_002962f0(&h->event_module_release,&bindings);
 *detail=h->event_module_release.detail?h->event_module_release.detail:(int)status;
 *frontier=h->event_module_release.frontier;h->event_link_relative=h->event_module_release.frontier_relative;
 return !status?GH_RESET_OK:status==GH_EVENT_UNSUPPORTED?GH_RESET_UNSUPPORTED:GH_RESET_FAILED;
}

#include "startup_arena_owners.inc"

static gh_reset_status soft_reset_arena_owner(void *context,unsigned init,
 uint32_t arena,int *detail,uint32_t *frontier)
{
 gh_startup_host *h=context;
 gh_game_services_status status=gh_game_services_arena_phase_0030ecf8(h->services,(int)init,arena,frontier);
 *detail=(int)status;
 if(!status)return GH_RESET_OK;
 if(status==GH_SERVICES_FRONTIER&&
    ((arena==0x754210&&*frontier==0x30ed5c)||(arena==0x754230&&*frontier==0x30ed74))){
  gh_startup_arena_diagnostic observation={0};
  gh_reset_status checked=gh_startup_external_arena_guard(h,arena,&observation);
#ifdef GH_NATIVE_STARTUP_QA
  fprintf(stderr,"NATIVE_RESET_ARENA_OWNER tick=%llu arena=%08X status=%u owner=%s source=%08X relative=%u allocation=%p bytes=%zu detail=%d\n",
   (unsigned long long)h->ticks,arena,(unsigned)checked,observation.owner?observation.owner:"none",
   observation.frontier,observation.frontier_relative,observation.allocation.pointer,observation.bytes,observation.detail);
#endif
  if(checked==GH_RESET_OK)*frontier=0;
  else if(observation.frontier&&!observation.frontier_relative)*frontier=observation.frontier;
  *detail=observation.detail;
  return checked;
 }
 return status==GH_SERVICES_BUSY||status==GH_SERVICES_FRONTIER?
  GH_RESET_UNSUPPORTED:GH_RESET_FAILED;
}
static gh_reset_status soft_reset_service(void *context,uint32_t pc,unsigned argument,
 int *ready,uint32_t *frontier)
{
 gh_startup_host *h=context;gh_reset_status result=GH_RESET_OK;int detail=0;
 if(pc==0x30f5f0){
  /* Original drops the complete registries here. Dispose native companions
   * before their backing, without inserting gameplay death/Move calls. */
  gh_game_services_status e=gh_game_services_soft_reset_owners_0030f5f0(h->services,frontier);
  if(e)return e==GH_SERVICES_BUSY||e==GH_SERVICES_FRONTIER?GH_RESET_UNSUPPORTED:GH_RESET_FAILED;
 }
 if(pc==0x30f5f0||pc==0x150078||pc==0x1492c8||pc==0x12e800||pc==0x1fdfa8||
    pc==0x2a71f0||pc==0x2a7280||pc==0x2d73e0){
  gh_scene_exit_status e=scene_exit_consumer(h,pc,0,ready,frontier);
  if(e)result=e==GH_SCENE_EXIT_UNSUPPORTED?GH_RESET_UNSUPPORTED:GH_RESET_FAILED;
 }else if(pc==0x30e5c0)gh_scene_background_mode_0030e5c0(&h->work,1,0,0,0);
 else if(pc==0x2d59f0){
  if(h->system_menu.task_live&&h->system_menu.b.global_threads==h->threads&&
     h->system_menu.task_slot==(int32_t)argument)
   detail=gh_system_menu_cancel(&h->system_menu);
  else detail=gh_task_threads_cancel(h->threads,(int32_t)argument);
  if(detail)result=GH_RESET_FAILED;
  else if(h->mc_slot==(int32_t)argument)h->mc_slot=-1;
 }
 else if(pc==0x2b4da8){
  for(unsigned i=0;i<3;i++){gh_movie_track_view v;
   detail=gh_movie_pool_track_at(h->movies,i,&v);if(detail)break;
   if(v.native_player){detail=gh_movie_pool_stop_002b4d68(h->movies,&h->work,v.cached_handle);if(detail)break;}
  }if(detail)result=GH_RESET_FAILED;
 }else if(pc==0x2b4e48){detail=gh_movie_pool_is_idle_002b4e48(h->movies,&h->work,ready);if(detail)result=GH_RESET_FAILED;}
 else if(pc==0x2b4a30){
  /* Native video has no shared middleware worker: every decoder process,
   * pipe, waveOut and buffer belongs to its track and gh_video_close.
   * Finish only after is_idle invoked those real provider closures. Keep
   * the pool record itself for the later, separately bounded movie Init. */
  for(unsigned i=0;i<3;i++){gh_movie_track_view v;detail=gh_movie_pool_track_at(h->movies,i,&v);
   if(detail||v.native_player){result=GH_RESET_UNSUPPORTED;break;}}
 }else if(!pc)h->work.flags&=UINT32_C(0xf5ffff75);
 else if(pc==0x3076e0)gh_screen_fade_kill_003076e0(&h->fade);
 else if(pc==0x2ca040)result=soft_reset_sound(h,&detail,frontier);
 else if(pc==0x201018){detail=gh_dvd_jobs_reset_00201018(&h->dvd);if(detail)result=GH_RESET_FAILED;}
 else if(pc==0x2ae5e8){
  gh_mc_task_state *save=&h->mc_save_task.common,*load=&h->mc;
  int save_owns=save->module_loaded||save->module.pointer;
  if(save_owns&&(load->module_loaded||load->module.pointer)){*frontier=pc;result=GH_RESET_FAILED;}
  else{
   detail=gh_mc_module_unload_002ae5e8(save_owns?save:load,&h->mc_bindings,frontier);
   if(detail)result=detail==GH_MC_TASK_BUSY?GH_RESET_UNSUPPORTED:GH_RESET_FAILED;
  }
 }else if(pc==0x2c9f58){
  gh_sound_exit_status sound=GH_SOUND_EXIT_OK;
  if(!h->warm_sound.owner)sound=gh_sound_scene_exit_bind(&h->sound_exit,&h->sound_scene,h->bgm,h->voices);
  if(!sound)sound=gh_sound_warm_start_002c9f58(&h->warm_sound,&h->sound_exit,&h->event_audio,h->disc,h->continuation.muted);
  if(sound){
   detail=h->warm_sound.detail?h->warm_sound.detail:(int)sound;
   *frontier=h->warm_sound.frontier?h->warm_sound.frontier:pc;
   result=sound==GH_SOUND_EXIT_BUSY||sound==GH_SOUND_EXIT_UNSUPPORTED?GH_RESET_UNSUPPORTED:GH_RESET_FAILED;
  }else{
   /* Cold host setup opts in after configuring the decoder. Shutdown
    * revoked that capability; re-enable it only after warm init completes. */
   detail=gh_bgm_event_enable_output(h->bgm);
   if(detail){*frontier=0x2ca220;result=GH_RESET_FAILED;}
  }
#ifdef GH_NATIVE_STARTUP_QA
  uint32_t core=0,player=0,music=0;
  gh_audio_startup_ready(h->audio,&core,&player,&music);
  fprintf(stderr,"QA_SOFT_RESET_WARM_SOUND {\"tick\":%llu,\"stage\":%u,\"frontier\":\"%08X\",\"banks\":[%u,%u,%u],\"closed\":[%u,%u,%u],\"group\":%d,\"muted\":%d}\n",
   (unsigned long long)h->ticks,(unsigned)h->warm_sound.stage,*frontier,core,player,music,
   (unsigned)h->sound_control.room_heaps[0].closed,(unsigned)h->sound_control.room_heaps[1].closed,
   (unsigned)h->sound_control.startup_heap.closed,h->sound_control.effects.group,(int)h->continuation.muted);
#endif
 }else if(pc==0x200ac0){
  if(!h->disc||h->dvd.disc!=h->disc)result=GH_RESET_FAILED;
  else gh_dvd_jobs_init(&h->dvd,h->disc);
 }else if(pc==0x2b4960){
  detail=gh_movie_pool_reinitialize_002b4960(h->movies);
  if(detail)result=detail==GH_MOVIE_BUSY?GH_RESET_UNSUPPORTED:GH_RESET_FAILED;
 }else if(pc==0x2962f0){
  result=soft_reset_event_module(h,&detail,frontier);*ready=result==GH_RESET_OK;
 }else if(pc==0x2be818){
  gh_game_services_scene_view scene;
  if(gh_game_services_get_scene_view(h->services,&scene)||!scene.module)result=GH_RESET_FAILED;
  else if(scene.module->bound){
   detail=gh_room_module_release(scene.module);
   if(detail)result=detail==GH_ROOM_MODULE_BUSY?GH_RESET_UNSUPPORTED:GH_RESET_FAILED;
  }
 }else if(pc==0x2c32c0){
  gh_game_services_scene_view scene;
  if(gh_game_services_get_scene_view(h->services,&scene))result=GH_RESET_FAILED;
  else{
   gh_scene_scenario_view view={scene.scenario_bytes,scene.scenario_bytes_size,scene.scenario};
   detail=gh_scenario_quit_002c32c0(view,scene.scenario_threads,frontier);
   if(detail)result=detail==GH_ROOM_UNSUPPORTED?GH_RESET_UNSUPPORTED:GH_RESET_FAILED;
  }
 }
 else if(pc==0x1ffbf0)result=gh_soft_reset_disc_step(&h->soft_reset_archive,h->disc,ready,&detail,frontier);
 else if(pc==0x30ecf8){
  detail=(int)gh_arena_default_begin_0030ecf8(&h->default_arena,h->heap,argument);
  if(detail){*frontier=0x30ecf8;result=GH_RESET_FAILED;}
  else result=gh_soft_reset_arenas_step(&h->soft_reset_arenas,argument,
   soft_reset_arena_owner,h,&detail,frontier);
  if(result==GH_RESET_OK){
   detail=(int)gh_arena_default_finish_0030edec(&h->default_arena);
   if(detail){*frontier=0x30edec;result=GH_RESET_FAILED;}
  }
 }
 else if(pc==0x30b618)h->soft_reset_clock.field_count=0;
 else if(pc==0x30b624)gh_reset_prepare_title_work(&h->work);
 else if(pc==0x2be200){
  gh_peripheral_status status=gh_peripheral_input_poll_002be200(&h->peripheral_input,&h->dvd,&h->work,h->ticks,&detail,frontier);
  if(status)result=status==GH_PERIPHERAL_NO_SAMPLE?GH_RESET_UNSUPPORTED:GH_RESET_FAILED;
 }
 else {result=GH_RESET_UNSUPPORTED;*frontier=pc;}
#ifdef GH_NATIVE_STARTUP_QA
 const int trace=1;
#else
 const char *setting=getenv("GODHAND_TRACE_NATIVE_INPUT");const int trace=setting&&!strcmp(setting,"1");
#endif
 if(trace&&pc==0x1ffbf0){
  gh_disc_partition_view archive={0};gh_disc_partition_snapshot(h->soft_reset_archive.partition,&archive);
  fprintf(stderr,"NATIVE_SOFT_RESET_ARCHIVE {\"tick\":%llu,\"attempted\":%d,\"state\":%u,\"generation\":%llu,\"members\":%u,\"polls\":%u,\"bytes_read\":%llu,\"reader_open\":%d,\"error\":%u,\"status\":%u,\"ready\":%d}\n",
   (unsigned long long)h->ticks,h->soft_reset_archive.attempted,(unsigned)archive.state,
   (unsigned long long)archive.generation,archive.members,archive.polls,
   (unsigned long long)archive.bytes_read,archive.reader_open,(unsigned)h->soft_reset_archive.error,(unsigned)result,*ready);
 }
 if(trace)fprintf(stderr,"NATIVE_SOFT_RESET_STEP {\"tick\":%llu,\"operation\":%u,\"pc\":\"%08X\",\"argument\":%u,\"status\":%u,\"detail\":%d,\"ready\":%d,\"sync_completed\":%u}\n",
  (unsigned long long)h->ticks,h->soft_reset.operation,pc,argument,(unsigned)result,detail,*ready,h->soft_reset.completed_sync);
 return result;
}
/* Native backend has no PS2 field interrupt. Use its existing independent
 * monotonic clock for one nominal NTSC field, never a30Hz GlobalTask visit.
 * This is elapsed-time adaptation, not verified display/GS vblank phase. */
static int soft_reset_elapsed_field(gh_startup_host *h)
{
 LARGE_INTEGER frequency,start,now;
 if(!QueryPerformanceFrequency(&frequency)||frequency.QuadPart<=0||
    !QueryPerformanceCounter(&start))return 0;
 uint64_t span;if(!gh_reset_elapsed_field_span((uint64_t)frequency.QuadPart,&span))return 0;
 do{Sleep(1);if(!QueryPerformanceCounter(&now)||now.QuadPart<start.QuadPart)return 0;}
 while((uint64_t)(now.QuadPart-start.QuadPart)<span);
#ifdef GH_NATIVE_STARTUP_QA
 const int trace=1;
#else
 const char *setting=getenv("GODHAND_TRACE_NATIVE_INPUT");const int trace=setting&&!strcmp(setting,"1");
#endif
 gh_reset_field_elapsed(&h->soft_reset_clock);
 if(trace)fprintf(stderr,"NATIVE_SOFT_RESET_SYNC {\"tick\":%llu,\"boundary\":%llu,\"field_count\":%u,\"clock\":\"host-elapsed-ntsc-field\",\"nominal_numerator\":1001,\"nominal_denominator\":60000,\"elapsed_us\":%llu}\n",
  (unsigned long long)h->ticks,(unsigned long long)h->soft_reset_clock.boundary,h->soft_reset_clock.field_count,
  (unsigned long long)((uint64_t)(now.QuadPart-start.QuadPart)*1000000/(uint64_t)frequency.QuadPart));
 return 1;
}
static gh_reset_status warm_root_print(gh_startup_host *h,uint32_t address,uint32_t *frontier)
{
 const uint8_t *text=gh_elf_file_span(h->boot_reference,h->boot_reference_bytes,address,24);
 const uint8_t *end=text?memchr(text,0,24):NULL;
 if(!end||memchr(text,'%',(size_t)(end-text))){*frontier=0x3a6a20;return GH_RESET_UNSUPPORTED;}
 (void)fwrite(text,1,(size_t)(end-text),stdout);
 return GH_RESET_OK;
}

/* 30AFA4 returns to 30ACD8, which invokes the outer warm entry. Its work
 * block and filter writes precede the packet reset and the RAM save resets. */
static gh_reset_status warm_root_advance(gh_startup_host *h,uint32_t *frontier)
{
 if(h->warm_root_stage==0){
  gh_reset_status printed=warm_root_print(h,0x450518,frontier);
  if(printed)return printed;
  gh_boot_work_system_start_0030b728(&h->work);
  h->warm_root_stage=1;
 }
 if(h->warm_root_stage==1){
  gh_game_services_scene_view scene;
  if(gh_game_services_get_scene_view(h->services,&scene)||!scene.filters){
   *frontier=0x299348;return GH_RESET_FAILED;
  }
  gh_scene_filter_system_reset_00299348(scene.filters);
  h->warm_root_stage=2;
 }
 if(h->warm_root_stage==2){
  gh_id_error error=gh_startup_host_render_warm_reset_0031a338(h,frontier);
  if(error==GH_ID_BUSY)return GH_RESET_PENDING;
  if(error)return error==GH_ID_UNSUPPORTED?GH_RESET_UNSUPPORTED:GH_RESET_FAILED;
  h->warm_root_stage=3;
 }
 /* The supplied ELF's intervening 306D10 returns without writes. */
 if(h->warm_root_stage==3){
  gh_id_error error=gh_startup_host_display_initialize_0030cf10(h,frontier);
  if(error==GH_ID_BUSY)return GH_RESET_PENDING;
  if(error)return error==GH_ID_UNSUPPORTED?GH_RESET_UNSUPPORTED:GH_RESET_FAILED;
  h->warm_root_stage=4;
 }
 if(h->warm_root_stage==4){
  /* In this image 3077B0 returns its fade argument without modifying it.
   * Reinitialize the existing subscreen manager in place. */
  if(gh_game_children_initialize_0015fd98(h->game_children)){
   *frontier=0x15fd98;return GH_RESET_FAILED;
  }
  gh_core_save_view ram={h->save_bytes,sizeof(h->save_bytes)};
  if(gh_core_save_system_init(ram)){*frontier=0x1f9848;return GH_RESET_FAILED;}
  h->warm_root_stage=5;
 }
 if(h->warm_root_stage==5){
  gh_game_services_scene_view scene;
  if(gh_game_services_get_scene_view(h->services,&scene)||!scene.prepare||!scene.room_state){
   *frontier=0x2beb80;return GH_RESET_FAILED;
  }
  gh_room_save_system_init_002beb80(scene.prepare);
  gh_room_state_forget_page(scene.room_state);
  h->warm_root_stage=6;
 }
 if(h->warm_root_stage==6){
  uint32_t debug_flags;memcpy(&debug_flags,h->work.pad590+4,sizeof(debug_flags));
  /* Patched 31C348 returns immediately. The optional debug manager at
   * 585038 needs a bound owner before its first two bytes can be cleared. */
  if(debug_flags&0x800u){*frontier=0x201ad0;return GH_RESET_UNSUPPORTED;}
  gh_reset_status printed=warm_root_print(h,0x450530,frontier);
  if(printed)return printed;
  h->warm_root_stage=7;
 }
 if(h->warm_root_stage==7){
  if(h->work.flags&0x80000u){
   if(register_task(h,0x2a5998,0)){*frontier=0x30b838;return GH_RESET_FAILED;}
   h->warm_root_stage=8;
  }else{
   if(register_task(h,0x30d358,3)){*frontier=0x30b818;return GH_RESET_FAILED;}
   h->startup_returned=0;
   h->warm_root_stage=9;
  }
 }
 if(h->warm_root_stage==8){
  if(register_task(h,0x30d5c8,3)){*frontier=0x30b84c;return GH_RESET_FAILED;}
  h->warm_root_stage=9;
 }
 if(h->warm_root_stage==9){
  gh_game_services_scene_view scene;
  if(!h->system_menu.initialized||gh_game_services_get_scene_view(h->services,&scene)||!scene.system_menu_enabled){
   *frontier=0x2b6598;return GH_RESET_FAILED;
  }
  *scene.system_menu_enabled=0;
  h->system_menu.active_3c2554=0;
  h->warm_root_stage=10;
 }
 if(h->warm_root_stage==10){
  /* This NTSC profile retains the ELF's interMode; its ResetGraph paths
   * select interlaced mode. The Windows provider supplies the host field. */
  const uint8_t *gparam=gh_elf_file_span(h->boot_reference,h->boot_reference_bytes,0x3f8560,2);
  if(!gparam){*frontier=0x395398;return GH_RESET_UNSUPPORTED;}
  gh_display_field_status synced=gh_startup_host_display_sync_0030ace4(h,(int16_t)gh_elf_le16(gparam),frontier);
  if(synced)return synced==GH_FIELD_UNAVAILABLE?GH_RESET_UNSUPPORTED:GH_RESET_FAILED;
  h->warm_root_stage=11;
 }
 if(h->warm_root_stage!=11){*frontier=0x30ace4;return GH_RESET_FAILED;}
 h->soft_reset_active=0;
 *frontier=0;
 return GH_RESET_OK;
}
static gh_host_phase soft_reset_advance(gh_startup_host *h)
{
 gh_reset_status status;
 do{
  status=gh_soft_reset_step(&h->soft_reset,h->soft_reset_clock.boundary,soft_reset_service,h);
  if(status==GH_RESET_PENDING&&!soft_reset_elapsed_field(h)){
   entry_frontier(h,0x395398,0,GH_GAME_UNAVAILABLE);h->phase=GH_HOST_FRONTIER;return h->phase;
  }
 }while(status==GH_RESET_PENDING);
 if(status==GH_RESET_OK)status=warm_root_advance(h,&h->soft_reset.frontier);
 if(status==GH_RESET_UNSUPPORTED||status==GH_RESET_FAILED){
#ifdef GH_NATIVE_STARTUP_QA
  trace_soft_reset_owners(h,"QA_TITLE_SOFT_RESET_STOP");
  if(h->warm_root_stage){
   gh_game_services_scene_view scene;
   if(!gh_game_services_get_scene_view(h->services,&scene)&&scene.room_state){
    fprintf(stderr,"QA_WARM_ROOT_STATE tick=%llu stage=%u display_ready=%u room_page=%u live_page=%d core_save_difficulty=%u slot0=%u slot3=%u loading_active=%u\n",
     (unsigned long long)h->ticks,h->warm_root_stage,(unsigned)h->screen_textures.initialized,
     scene.room_state->native_handle,scene.room_state->active!=NULL,h->save_bytes[0x1f],
     h->records[0].running,h->records[3].running,h->system_menu.active_3c2554);
   }
  }
  gh_heap_qa_trace_live(h->heap);
#endif
  entry_frontier(h,h->soft_reset.frontier?h->soft_reset.frontier:0x30b420,0,
   status==GH_RESET_UNSUPPORTED?GH_GAME_UNAVAILABLE:GH_GAME_ARGUMENT);h->phase=GH_HOST_FRONTIER;
 }
 return h->phase;
}

gh_host_phase gh_startup_host_tick(gh_startup_host *h)
{
    gh_task_run_result r;gh_dvd_error e;unsigned i;int active=0;
    if(!h)return GH_HOST_FAILED;
    if(!on_owner(h))return GH_HOST_FAILED;
    if(h->phase!=GH_HOST_RUNNING)return h->phase;
    if(h->soft_reset_active)return soft_reset_advance(h);
#ifdef GH_NATIVE_STARTUP_QA
    if(!h->qa_sound_exit_tape.initialized &&
       (!gh_qa_sound_exit_load(&h->qa_sound_exit_tape,getenv("GODHAND_QA_SOUND_EXIT_TAPE")) ||
        (h->qa_sound_exit_tape.enabled&&h->qa_title_audio_hold.tick))){
        fprintf(stderr,"QA_SOUND_EXIT_TAPE_ERROR reason=invalid-file-or-conflicting-hold\n");
        failure(h,GH_HOST_ARGUMENT,0);h->phase=GH_HOST_FAILED;return h->phase;
    }
    const char *qa_extend=getenv("GODHAND_QA_SOUND_EXIT_EXTEND");
    if(qa_extend){
        if(strcmp(qa_extend,"1")||!h->qa_sound_exit_tape.enabled){
            fprintf(stderr,"QA_SOUND_EXIT_TAPE_ERROR reason=invalid-extension-option\n");
            h->qa_sound_exit_tape.failed=1;failure(h,GH_HOST_ARGUMENT,0);h->phase=GH_HOST_FAILED;return h->phase;
        }
        h->qa_sound_exit_tape.extend=1;
    }
#endif
    if(h->continuation.enabled){
        /* Actual30AC40 relative order. Other outer-loop GS/OT/boot operations
         * are still outside this developer host, not successful empty calls. */
        gh_frame_clear_system_words_0030ad10(&h->work);
        if(gh_frame_rate_policy(&h->work)!=GH_FRAME_OK){
            failure(h,GH_HOST_ASSET,GH_FRAME_ARGUMENT);h->phase=GH_HOST_FAILED;return h->phase;
        }
        gh_movie_status movie=gh_movie_pool_update_002b4a50(h->movies,&h->work);
        if(movie){if(!h->error)failure(h,GH_HOST_ASSET,movie);h->phase=GH_HOST_FAILED;return h->phase;}
        if(gh_frame_counter_advance(&h->work)!=GH_FRAME_OK ||
           gh_frame_random_before_tasks_0030b008(&h->frame_random,&h->game_init.random,&h->work)!=GH_FRAME_OK){
            failure(h,GH_HOST_ASSET,GH_FRAME_RANDOM);h->phase=GH_HOST_FAILED;return h->phase;
        }
    }
    /* Outer-frame packet lifetime precedes EVERY GlobalTask visit. A loading
     * SystemMenu fiber may run before Main, including during state5 or I/O. */
    h->scene_frame_open=0;
    if(h->continuation.enabled&&h->services&&(h->game_loop.game_state[0]>=4||h->system_menu.task_live)){
        h->scene_frame_ready=0;
        if(h->scene_ui.begin){uint32_t frontier=0;gh_id_error id=h->scene_ui.begin(h->scene_ui.context,&frontier);
            if(id){entry_frontier(h,frontier?frontier:0x31a338,0,id);h->phase=GH_HOST_FRONTIER;return h->phase;}
            /* begin reset every previous-frame render queue. Deferred decoded
             * views from any same-frame asset retirement are now unborrowed. */
            (void)gh_stage_texture_collect_retired(h->game_stage.textures);}
        h->scene_frame_open=1;
    }
    r=gh_tasks_run_matching_002d52a0(&h->manager);
    if(r.status) {failure(h,GH_HOST_THREADS,r.platform_error);h->phase=GH_HOST_FAILED;return h->phase;}
    ++h->ticks;
    if(h->system_menu.error&&!h->error)entry_frontier(h,h->system_menu.frontier?h->system_menu.frontier:0x2b6600,0,h->system_menu.error);
    if(h->error)h->phase=h->error==GH_HOST_ENTRY_UNAVAILABLE?GH_HOST_FRONTIER:GH_HOST_FAILED;
    if(h->scene_frame_open&&h->game_loop.game_state[0]!=4&&!h->error)h->scene_frame_pending=1;
    if(h->continuation.enabled && !h->error){
        const gh_screen_fade_context context=host_fade_context(h);gh_fade_draw draw;
        gh_fade_error fade=gh_screen_fade_step_00307388(&h->fade,&context,&draw);
        if(fade || (draw.visible && (!h->fade_consumer || h->fade_consumer(h->fade_context,&draw)!=GH_ID_OK))){
            (void)entry_frontier(h,0x307388,0,fade?fade:GH_ID_UNSUPPORTED);
            h->phase=GH_HOST_FRONTIER;return h->phase;
        }
        if(draw.visible)++h->fade_draw_serial;
    }
    /* Fade adds to the SAME original OT after task jobs. Publish only after
     * that consumer succeeds, so a frontier cannot expose a partial frame. */
    if(h->mc_frame_pending && h->mc_slot>=0 && h->records[h->mc_slot].running==1 && !h->error){
        ++h->mc_frame_serial;h->mc_frame_ready=1;h->mc_frame_pending=0;
    }
    if(h->scene_frame_pending&&!h->error){++h->scene_frame_serial;h->scene_frame_ready=1;h->scene_frame_pending=0;}
    e=gh_dvd_pump(&h->dvd);
    if(e) {failure(h,GH_HOST_DISC,(int)e);h->phase=GH_HOST_FAILED;}
    host_update_sound(h);
    if(h->phase==GH_HOST_RUNNING && h->startup_returned) {
        for(i=0;i<4;++i)if(h->records[i].running)active=1;
        if(!active)h->phase=h->error==GH_HOST_ENTRY_UNAVAILABLE?GH_HOST_FRONTIER:GH_HOST_COMPLETE;
    }
    /* Original30AF88 enters reset after frame/task/audio work. The reset
     * continuation owns following host boundaries; never rerun released Main5. */
    if(h->phase==GH_HOST_RUNNING&&(h->work.flags&0x8000u)&&!(h->work.flags&0x4000u)){
#ifdef GH_NATIVE_STARTUP_QA
        trace_soft_reset_owners(h,"QA_TITLE_SOFT_RESET_BEGIN");
#endif
        h->soft_reset=(gh_soft_reset){0};h->warm_sound=(gh_sound_warm_start){0};
        h->soft_reset_clock=(gh_reset_field_clock){0};h->soft_reset_sound_started=0;
        h->warm_root_stage=0;
        h->soft_reset_arenas=(gh_soft_reset_arenas){0};
        gh_soft_reset_disc_begin(&h->soft_reset_archive);
        h->soft_reset_active=1;return soft_reset_advance(h);
    }
#ifdef GH_NATIVE_STARTUP_QA
    /* Renderer callbacks may take snapshots inside tasks, before ticks advances. */
    if(h->phase==GH_HOST_RUNNING || h->phase==GH_HOST_COMPLETE)
        {gh_game_services_qa_trace_r100_west(h->services,h->ticks);
         gh_game_services_qa_trace_door(h->services,h->ticks);}
#endif
    return h->phase;
}
static const uint8_t* diagnostic_hitarea_slot(const gh_game_init_state*s,unsigned slot)
{
    return slot<160?s->object_pool+(size_t)slot*0x60:slot<416?s->object_pool+0x3c00+(size_t)(slot-160)*0x70:NULL;
}
static void diagnostic_r100_opening_enemies(const gh_game_services_scene_view *scene,
    const gh_game_init_state *init,const gh_title_player_view *player,gh_startup_snapshot *out)
{
    const gh_room_state *room=scene->room_state;
    if(room&&room->record&&room->record->room==0x100&&room->active&&room->size>=12&&
       room->active[8]<=64&&12+(size_t)room->active[8]*24<=room->size){
        memcpy(&out->r100_scenario_flags,room->active+4,4);
        for(unsigned i=0;i<room->active[8];i++){
            const uint8_t *record=room->active+12+i*24;
            const unsigned stamp=record[0x13];
            if(stamp!=19&&stamp!=20)continue;
            const uint8_t bit=(uint8_t)(1u<<(stamp-19));
            out->r100_placement_known|=bit;
            if(record[0x14]==1)out->r100_placement_dead|=bit;
        }
    }
    const gh_room_pools *pools=scene->pools;
    const struct gh_hitarea_native *hitarea=init->hitarea_native;
    if(!pools||!pools->objects||!hitarea||hitarea->owner!=init)return;
    for(size_t i=0;i<pools->object_slots;i++){
        const gh_room_object_binding *entry=pools->objects+i;
        if(entry->kind!=GH_ROOM_OBJECT_ENEMY||!entry->object)continue;
        const gh_game_title_player *enemy=entry->object;
        const gh_title_player_view *view=&enemy->view;
        if(!enemy->ready||!view->bytes||view->size<0x642||!view->alias_f0)continue;
        uint16_t stamp;
        memcpy(&stamp,view->bytes+0x640,sizeof(stamp));
        if(stamp!=19&&stamp!=20)continue;
        const int first=stamp==19;
        uint16_t *hp=first?&out->r100_first_enemy_hp:&out->r100_second_enemy_hp;
        uint16_t *kind=first?&out->r100_first_enemy_player_hit_kind:&out->r100_second_enemy_player_hit_kind;
        int32_t *power=first?&out->r100_first_enemy_player_hit_power:&out->r100_second_enemy_player_hit_power;
        float *position=first?out->r100_first_enemy_position:out->r100_second_enemy_position;
        uint8_t *state=first?out->r100_first_enemy_state:out->r100_second_enemy_state;
        *(first?&out->r100_first_enemy_handle:&out->r100_second_enemy_handle)=entry->handle;
        memcpy(hp,view->bytes+0x54a,2);
        memcpy(position,view->alias_f0,3*sizeof(*position));
        memcpy(state,view->bytes+0x2f4,4);
        for(unsigned slot=160;slot<416;slot++){
            if(hitarea->actors[slot]!=view||hitarea->last_hit_actors[slot]!=player)continue;
            const uint8_t *take=diagnostic_hitarea_slot(init,slot);
            if(!(take[0x60]&1))continue;
            memcpy(kind,take+0x46,2);
            memcpy(power,take+0x4c,4);
            break;
        }
        if(out->r100_first_enemy_handle&&out->r100_second_enemy_handle)break;
    }
}
gh_host_error gh_startup_host_snapshot(const gh_startup_host *h,gh_startup_snapshot *out)
{
    if(!h || !out)return GH_HOST_ARGUMENT;
    memset(out,0,sizeof(*out));
    out->phase=h->phase;out->error=h->error;out->subsystem_error=h->subsystem_error;
    out->failed_operation=h->task.failed_operation;out->unavailable_entry=h->unavailable_entry;
    out->ticks=h->ticks;out->flags=h->work.flags;out->loaded_bundles=h->bundle_count;
    out->startup_returned=h->startup_returned;out->font=&h->font;out->menu=&h->menu;
    out->id=h->id_global;out->audio=h->audio;out->game_state=h->game_loop.game_state[0];
    out->game_assets_loaded=h->game_assets_loaded;out->game_rate=h->game_rate;
    out->gameplay_random_index=h->game_init.random.index;
    out->gameplay_random_block_word=h->game_init.random.words[0];
    out->frontier_module=h->frontier_module;
    const gh_mc_task_state *mc=h->mc_save_active?&h->mc_save_task.common:&h->mc;
    out->mc_ui=mc->ui_initialized?&mc->id_base:0;
    out->mc_messages=mc->ui_initialized?&h->mc_messages:0;
    out->mc_ui_epoch=h->mc_ui_epoch;out->mc_frame_serial=h->mc_frame_serial;
    out->mc_ui_live=mc->ui_initialized!=0;out->mc_frame_ready=h->mc_frame_ready;
    out->mc_phase=mc->checks.phase;out->mc_subphase=mc->checks.subphase;out->mc_done=mc->checks.done;
    out->mc_load_mode=mc->load_mode;out->mc_load_phase=mc->load_phase;
    out->mc_present_mask=mc->checks.present_mask;out->mc_error=mc->checks.error;
    out->normal_continuation=h->continuation.enabled;out->work=&h->work;
    out->sound_control=h->sound_control.initialized?&h->sound_control:0;
    gh_se_voice_last_attached_failure(h->voices,&out->attached_voice_failure);
    out->movie_pool=h->movies;out->movie_video=h->movie_video;
    out->fade=&h->fade;out->fade_draw_serial=h->fade_draw_serial;
    out->bgm=h->bgm;
    out->display=&h->display;
    out->scene_frame_serial=h->scene_frame_serial;out->scene_frame_ready=h->scene_frame_ready;
    out->ui_resource_epoch=gh_game_services_ui_resource_epoch(h->services);
    out->id_vertex_z=h->draw_env.scalar.clip;out->id_vertex_z_known=h->draw_env.ready;
    out->event_number=h->event.fields.data_number;out->event_flags=h->event.fields.flags;
    out->event_state=h->event.fields.state;out->event_phase=h->event.fields.phase;
    out->event_config_flags=h->event_config.flags;out->event_clear_stage=h->event_clear.stage;
    out->event_callee_error=h->event.callee_error;out->event_clear_detail=h->event_clear.detail;
    out->event_audio_flags=h->event_audio.flags;
    out->event_camera_cuts=h->event_data.camera_count;
    out->event_actor_records=h->event_data.actor_count;
    out->event_timing_rows=h->event_timing.count;
    out->event_actor_handle=h->event_actor_create.first_actor_handle;
    out->event_actor_parts=h->event_actor_rows[0].model.part_count;
    out->event_actors_initialized=(uint32_t)h->event_actor_create.actor_cursor;
    out->event_actor_accessory_handle=h->event_actor_extra.accessory_handle;
    out->event_actor_jacket_attached=h->event_actor_extra.retargeted;
    out->event_cut=-1;
    out->event_cut_frame=-1;
    const gh_event_components *event_components=&h->event_link.components;
    const gh_event_component_view *event_env=&event_components->components[0];
    if(h->event_play.next_initialization&&event_components->constructed&&event_env->bytes&&event_env->size>=0x18){
        memcpy(&out->event_cut,event_env->bytes+0x10,4);
        memcpy(&out->event_cut_frame,event_env->bytes+0x14,4);
    }
    out->event_motion_camera_active=h->game_init.active_camera==&h->event_camera.identity;
    if(h->game_children){
        gh_save_map_view map;
        const uint8_t *manager;
        size_t bytes;
        if(!gh_game_children_save_map_view(h->game_children,&map)&&map.active&&
           !gh_game_children_manager_view(h->game_children,&manager,&bytes)&&bytes>=0x52){
            out->save_map_active=1;
            out->save_map_selected=map.selected;
            memcpy(&out->save_map_phase,manager+0x50,sizeof(out->save_map_phase));
        }
    }
    const gh_game_effects_frame *effects_frame=&h->effects_frame;
    out->effect_frontier=effects_frame->frontier;
    out->effect_emitter_slot=UINT32_MAX;
    out->effect_esp_slot=UINT32_MAX;
    if(effects_frame->frontier&&effects_frame->stage==1&&effects_frame->emitter_stage){
        const gh_effect_emitter_view *emitter=&effects_frame->emitter;
        out->effect_emitter_slot=effects_frame->emitter_index;
        out->effect_emitter_serial=effects_frame->emitter_serial;
        out->effect_emitter_step=effects_frame->emitter_stage;
        if(emitter->payload&&emitter->payload_size>=0x1ed){
            memcpy(&out->effect_emitter_mode,emitter->payload+0x110,4);
            memcpy(&out->effect_emitter_flags,emitter->payload+0x118,4);
            out->effect_emitter_bank=emitter->payload[0x18c]|(uint32_t)emitter->payload[0x18d]<<8;
            out->effect_emitter_index=emitter->payload[0x18e]|(uint32_t)emitter->payload[0x18f]<<8;
            out->effect_emitter_part_override=emitter->payload[0x1ec];
        }
        if(emitter->record.bytes&&emitter->record.size>0x133){
            memcpy(&out->effect_emitter_est_flags,emitter->record.bytes+4,4);
            out->effect_emitter_class=emitter->record.bytes[0x133];
            out->effect_emitter_est_part=emitter->record.bytes[0xbe];
        }
        if(emitter->actor&&emitter->actor->bytes&&emitter->actor->size>=0x644){
            const uint8_t *actor=emitter->actor->bytes;
            out->effect_emitter_actor_kind=actor[0x2fe]|(uint32_t)actor[0x2ff]<<8;
            memcpy(&out->effect_emitter_actor_dependency,actor+0x564,4);
            out->effect_emitter_actor_stamp=actor[0x640]|(uint32_t)actor[0x641]<<8;
        }
        if(effects_frame->esp_started){
            out->effect_esp_step=effects_frame->esp_call.stage;
            if(effects_frame->esp_call.allocated)out->effect_esp_slot=effects_frame->esp_call.slot;
        }
    }else if(effects_frame->frontier&&effects_frame->stage==4){
        out->effect_esp_slot=effects_frame->esp_index;
        out->effect_esp_step=effects_frame->esp_update.stage;
    }
    out->current_room=(uint16_t)h->work.room;memcpy(&out->next_room,(const uint8_t*)&h->work+0x5b4,2);
    if(h->services){gh_game_update_diagnostic d={0};if(!gh_game_services_update_diagnostic(h->services,&d)){
        out->player_updates_completed=d.player_updates_completed;out->child_updates_completed=d.child_updates_completed;out->om_updates_completed=d.om_updates_completed;
        out->last_move_handle=d.last_move_handle;out->last_move_entry=d.last_move_entry;out->player_update_stage=d.player_stage;out->child_update_stage=d.child_stage;
        out->player_handle=d.player_handle;out->player_state_entry=d.player_state_entry;out->player_update_frontier=d.player_frontier;
        out->player_frontier_line=d.player_frontier_line;
        out->child_update_frontier=d.child_frontier;out->child_forces_complete=d.child_forces_complete;out->child_angles_complete=d.child_angles_complete;
        out->child_distances_complete=d.child_distances_complete;out->child_finish_complete=d.child_finish_complete;
        out->emitter_active=d.emitter_active;out->esp_active=d.esp_active;out->emitter_samples=d.emitter_samples;
        memcpy(out->emitter_slots,d.emitter_slots,sizeof(d.emitter_slots));memcpy(out->emitter_banks,d.emitter_banks,sizeof(d.emitter_banks));
        memcpy(out->emitter_kinds,d.emitter_kinds,sizeof(d.emitter_kinds));memcpy(out->emitter_flags,d.emitter_flags,sizeof(d.emitter_flags));
        memcpy(out->emitter_known,d.emitter_known,sizeof(d.emitter_known));memcpy(out->emitter_types,d.emitter_types,sizeof(d.emitter_types));}
    }
    if(h->services){gh_game_services_scene_view scene={0};
        if(!gh_game_services_get_scene_view(h->services,&scene)){
            const gh_hitarea_frame*c=&scene.step->hitarea_frame;
            const gh_action_button_frame *action=&scene.step->action_frame;
            out->r100_exit_prompt=(uint8_t)(out->current_room==0x100&&out->game_state==4&&
                action->complete&&action->bindings==&h->action_bindings&&action->callback_kind==2&&
                action->callback_entry==0x2c2138&&action->callback_argument&&
                h->action_bindings.callback==room_r100_action);
            out->scene_stage=scene.step->stage;out->hitarea_phase=c->phase;out->hitarea_slot=c->slot;out->hitarea_node=c->node;
            if(scene.step->scenario_status_pending){
                out->scenario_task_failed=1;
                out->scenario_task_stage=scene.step->scenario_stage;
                out->scenario_task_slot=scene.step->detail;
            }
            const gh_title_player_view *player=&scene.title_player->view;
            if(out->player_handle&&scene.title_player->ready&&player->bytes&&player->size>=0x644&&
               player->alias_f0==player->bytes+0xb0){
                out->player_pose_ready=1;
                memcpy(out->player_world_position,player->alias_f0,sizeof(out->player_world_position));
                memcpy(&out->player_yaw,player->bytes+0x104,sizeof(out->player_yaw));
                memcpy(out->player_state,player->bytes+0x2f4,sizeof(out->player_state));
                memcpy(&out->player_hp,player->bytes+0x54a,sizeof(out->player_hp));
                out->player_square_buffer=player->bytes[0x621];
                memcpy(&out->player_motion_sample,player->bytes+0x430,sizeof(out->player_motion_sample));
                memcpy(&out->player_attack_target,player->bytes+0x640,sizeof(out->player_attack_target));
                memcpy(&out->player_attack_skill,player->bytes+0x5e8,sizeof(out->player_attack_skill));
                if(out->current_room==0x100&&out->game_state==4)
                    diagnostic_r100_opening_enemies(&scene,&h->game_init,player,out);
            }
            const struct gh_hitarea_native*n=h->game_init.hitarea_native;
            gh_title_player_view current={0};
            if(n&&n->owner==&h->game_init&&!gh_game_services_actor_view(h->services,out->last_move_handle,&current)&&current.bytes&&current.size>=0x5cc){
                const uint8_t*p=current.bytes;out->current_actor_ready=1;out->current_actor_kind=(uint32_t)p[0x2fe]|(uint32_t)p[0x2ff]<<8;
                memcpy(&out->current_actor_flags,p+0x250,4);out->current_actor_state=(uint32_t)p[0x2f4]|(uint32_t)p[0x2f5]<<8;
                memcpy(&out->current_actor_5b0,p+0x5b0,4);memcpy(&out->current_actor_5b4,p+0x5b4,4);memcpy(&out->current_actor_5b8,p+0x5b8,4);
                out->current_actor_hp548=(uint32_t)p[0x548]|(uint32_t)p[0x549]<<8;out->current_actor_hp54a=(uint32_t)p[0x54a]|(uint32_t)p[0x54b]<<8;
                memcpy(&out->current_actor_54c,p+0x54c,4);memcpy(out->current_actor_5c0,p+0x5c0,12);
                if(out->last_move_entry==0x208be0&&current.size>=0x17d4){
                    out->current_enemy_placement_ready=1;
                    out->current_enemy_stamp=p[0x640];
                    out->current_enemy_appearance=p[0x1650];
                    out->current_enemy_phase=p[0x2f6];
                    out->current_enemy_variant=p[0x2f7];
                    memcpy(&out->current_enemy_dependency,p+0x564,4);
                    memcpy(&out->current_enemy_spawn_flags,p+0x1644,4);
                    memcpy(&out->current_enemy_serial,p+0x17d0,4);
                    memcpy(&out->current_enemy_distance_bits,p+0x618,4);
                    memcpy(&out->current_enemy_route_bits,p+0x510,4);
                    memcpy(&out->current_enemy_home_reason,p+0x16c4,4);
                    memcpy(&out->current_enemy_home_timer_bits,p+0x16c0,4);
                    out->current_enemy_flags_3ac=(uint32_t)p[0x3ac]|(uint32_t)p[0x3ad]<<8;
                    memcpy(&out->current_enemy_flags_16d0,p+0x16d0,4);
                    memcpy(&out->current_enemy_flags_16d4,p+0x16d4,4);
                    out->current_enemy_reaction_set_17bd=p[0x17bd];
                }
                for(unsigned j=0;j<672&&out->current_b_samples<4;j++){
                    const gh_native_hitarea_node*t=&n->nodes[j];unsigned index=t->object.index;
                    if(!t->associated||t->object.state!=&h->game_init||t->object.generation!=h->game_init.hitarea_generation||index<160||index>=416||
                       t->object.serial!=n->serials[index]||t->object.size<0x70||t->object.bytes!=diagnostic_hitarea_slot(&h->game_init,index))continue;
                    gh_title_player_view*owner=NULL;if(gh_hitarea_object_actor(&t->object,&owner)||!owner||owner->bytes!=current.bytes)continue;
                    unsigned at=out->current_b_samples;int duplicate=0;for(unsigned k=0;k<at;k++)if(out->current_b_index[k]==index)duplicate=1;if(duplicate)continue;
                    out->current_b_samples++;out->current_b_index[at]=index;out->current_b_group[at]=t->object.group;out->current_b_generation[at]=t->object.generation;out->current_b_serial[at]=t->object.serial;
                    memcpy(out->current_b_words[at],t->object.bytes,0x70);const gh_title_player_view*last=n->last_hit_actors[index];out->current_b_source_present[at]=last!=NULL;
                    if(last)for(unsigned q=0;q<672;q++){
                        const gh_native_hitarea_node*v=&n->nodes[q];unsigned other=v->object.index;
                        if(!v->associated||v->object.state!=&h->game_init||v->object.generation!=h->game_init.hitarea_generation||other>=416||v->object.serial!=n->serials[other]||
                           v->object.bytes!=diagnostic_hitarea_slot(&h->game_init,other))continue;
                        gh_title_player_view*source=NULL;if(!gh_hitarea_object_actor(&v->object,&source)&&source==last&&source->bytes&&source->size>=0x300){out->current_b_source_known[at]=1;out->current_b_source_kind[at]=(uint32_t)source->bytes[0x2fe]|(uint32_t)source->bytes[0x2ff]<<8;break;}
                    }
                }
            }
            if(c->active&&c->node&&c->node<=672&&n&&n->owner==&h->game_init){
                const gh_native_hitarea_node*node=&n->nodes[c->node-1];const uint8_t*position;
                if(node->associated&&node->object.state==&h->game_init&&node->object.generation==h->game_init.hitarea_generation&&
                   node->object.index<416&&node->object.bytes==diagnostic_hitarea_slot(&h->game_init,node->object.index)&&
                   !gh_collision_pair_shape_position(&node->shape,&position)){
                    out->hitarea_diagnostic_ready=1;out->hitarea_shape_index=node->shape.index;
                    memcpy(&out->hitarea_shape_flags,node->shape.record,4);memcpy(&out->hitarea_shape_kind,node->shape.record+0xe0,4);
                    memcpy(&out->hitarea_hit_count,node->shape.record+0xd8,4);
                    const gh_title_player_view*source_actor=node->object.index<416?n->actors[node->object.index]:NULL;
                    memcpy(&out->hitarea_source_unit_flags,node->object.bytes,4);memcpy(&out->hitarea_source_excluded_token,node->object.bytes+0x38,4);
                    if(source_actor&&source_actor->bytes&&source_actor->size>=0x300){uint16_t kind;memcpy(&kind,source_actor->bytes+0x2fe,2);out->hitarea_actor_present=1;out->hitarea_actor_kind=kind;
                        memcpy(&out->hitarea_actor_flags,source_actor->bytes+0x250,4);if(source_actor->size>=0x550)memcpy(&out->hitarea_actor_cooldown_bits,source_actor->bytes+0x54c,4);
                        out->hitarea_source_is_player=scene.title_player&&scene.title_player->view.bytes==source_actor->bytes;}
                    for(unsigned i=0;i<4&&out->hitarea_hit_count>0&&i<(uint32_t)out->hitarea_hit_count;i++){
                        gh_collision_pair_shape other;uint32_t distance;
                        if(gh_collision_pair_shape_hit_at(&node->shape,i,&other,&distance))break;
                        out->hitarea_hit_indices[i]=other.index;memcpy(out->hitarea_hit_kinds+i,other.record+0xe0,4);
                        out->hitarea_hit_distance_bits[i]=distance;out->hitarea_hit_samples++;
                        for(unsigned j=0;j<672;j++){const gh_native_hitarea_node*t=&n->nodes[j];
                            if(!t->associated||t->shape.record!=other.record||t->shape.manager!=other.manager||t->shape.index!=other.index||t->shape.serial!=other.serial||
                               t->object.state!=&h->game_init||t->object.generation!=h->game_init.hitarea_generation||t->object.index>=416||t->object.serial!=n->serials[t->object.index]||
                               t->object.bytes!=diagnostic_hitarea_slot(&h->game_init,t->object.index))continue;
                            out->hitarea_hit_unit_known[i]=1;out->hitarea_hit_unit_slots[i]=t->object.index;
                            memcpy(out->hitarea_hit_actor_tokens+i,t->object.bytes+0x30,4);
                            const gh_title_player_view*a=n->actors[t->object.index];
                            if(a&&a->bytes&&a->size>=0x300){uint16_t kind;memcpy(&kind,a->bytes+0x2fe,2);out->hitarea_hit_actor_present[i]=1;out->hitarea_hit_actor_kinds[i]=kind;
                                memcpy(out->hitarea_hit_actor_flags+i,a->bytes+0x250,4);if(a->size>=0x550)memcpy(out->hitarea_hit_actor_cooldown_bits+i,a->bytes+0x54c,4);
                                out->hitarea_hit_same_actor[i]=source_actor&&a->bytes==source_actor->bytes;}break;
                        }
                    }
                }
            }
        }
        if(scene.title){gh_r020_title_view title;
            if(!gh_r020_title_inspect(scene.title,&title)&&title.field_bytes>=0x20){
                out->title_live=1;out->title_mode=title.fields[0];out->title_phase=title.fields[1];out->title_subphase=title.fields[2];
                memcpy(&out->title_timer,title.fields+8,4);memcpy(&out->title_game_selection,title.fields+0x14,4);
                memcpy(&out->title_level,title.fields+0x1c,4);out->title_move_serial=title.move_serial;
            }
        }
    }
    if(h->game_stage.textures) {
        gh_stage_texture_cursor cursor;
        if(gh_stage_texture_cursor_get(h->game_stage.textures,&cursor)==GH_STAGE_OK)
            out->game_texture_banks=cursor.count;
    }
    return GH_HOST_OK;
}
gh_host_error gh_startup_host_destroy(gh_startup_host *h)
{
    unsigned i;
    if(!h)return GH_HOST_ARGUMENT;
    if(!on_owner(h))return GH_HOST_THREADS;
#ifdef GH_NATIVE_STARTUP_QA
    qa_report_cpu_scene_timing(h);
    int qa_tape_ok=1;
    if(!h->qa_sound_exit_tape.initialized)
        qa_tape_ok=gh_qa_sound_exit_load(&h->qa_sound_exit_tape,getenv("GODHAND_QA_SOUND_EXIT_TAPE"));
    size_t qa_expected=h->qa_sound_exit_tape.count,qa_matched=h->qa_sound_exit_tape.cursor;
    qa_tape_ok=gh_qa_sound_exit_finish(&h->qa_sound_exit_tape)&&qa_tape_ok;
    fprintf(stderr,"QA_SOUND_EXIT_TAPE_END {\"enabled\":%d,\"expected\":%llu,\"matched\":%llu,\"extra\":%llu,\"complete\":%d,\"extend\":%d}\n",
        h->qa_sound_exit_tape.enabled,(unsigned long long)qa_expected,(unsigned long long)qa_matched,
        (unsigned long long)h->qa_sound_exit_tape.extra,qa_tape_ok,h->qa_sound_exit_tape.extend);
    if(!qa_tape_ok)fprintf(stderr,"QA_SOUND_EXIT_TAPE_ERROR reason=unconsumed-or-failed\n");
#endif
    /* Cancel before freeing any views retained on a suspended C stack. */
    for(i=0;i<4;++i)if(gh_task_threads_cancel(h->threads,(int32_t)i)!=GH_THREAD_OK)
        return GH_HOST_THREADS;
    for(;;) {
        for(i=0;i<GH_DVD_JOB_COUNT;++i)if(h->dvd.jobs[i].state)break;
        if(i==GH_DVD_JOB_COUNT)break;
        if(!gh_dvd_cancel(&h->dvd,h->dvd.jobs[i].id))return GH_HOST_DISC;
    }
    /* A title Load panel takes its ID run above the title's own run. */
    h->mc_bindings.id_runtime=h->id_runtime;
    if(h->mc_save_active&&gh_mc_task_abort_save(&h->mc_save_task,&h->mc_bindings,h->heap)!=GH_MC_TASK_OK)
        return GH_HOST_ASSET;
    if(h->mc.load_mode&&h->mc.stage!=5&&gh_mc_control_title_abort_io(&h->mc_title_load,h->card)!=GH_MC_OK)
        return GH_HOST_ASSET;
    if(h->mc.stage && h->mc.stage!=5 && gh_mc_task_abort(&h->mc,&h->mc_bindings)!=GH_MC_TASK_OK)
        return GH_HOST_ASSET;
    /* Scenario/Cockpit hold the canonical runtime/assets and nested backend.
     * Cancel their parent first, then release these owners before root backend. */
    gh_scene_visibility_destroy(h->visibility);h->visibility=NULL;
    if(gh_event_actor_create_abort(&h->event_actor_create)!=GH_EVENT_OK)return GH_HOST_THREADS;
    if(gh_event_actor_extra_abort(&h->event_actor_extra)!=GH_EVENT_OK)return GH_HOST_ASSET;
    if(gh_event_actor_roster_abort(&h->event_actor_roster)!=GH_EVENT_OK)return GH_HOST_ASSET;
    if(h->game_children&&gh_game_children_pause_dispose(h->game_children)!=GH_CHILD_OK)return GH_HOST_ASSET;
    if(h->services){
        gh_save_map_view map;
        if(h->game_children&&gh_game_children_save_map_view(h->game_children,&map)==GH_CHILD_OK&&
           (map.active||map.resource_pending_or_owned)){
            gh_game_services_scene_view scene;
            if(gh_game_services_get_scene_view(h->services,&scene))return GH_HOST_ASSET;
            const gh_save_map_bindings bindings=scene_save_map_bindings(h,&scene);
            uint32_t frontier;
            if(gh_game_children_save_map_quit_0015ff10(h->game_children,&bindings,&frontier)!=GH_CHILD_OK)
                return GH_HOST_ASSET;
        }
        gh_game_services_status status=gh_game_services_destroy(h->services);
        if(status!=GH_SERVICES_OK){
            fprintf(stderr,"Native game services cleanup failed (%d, detail %d at %08X)\n",(int)status,
                gh_game_services_detail(h->services),gh_game_services_frontier(h->services));
            return GH_HOST_ASSET;
        }
        h->services=0;
    }
    if(event_abort_resources(h)!=GH_EVENT_OK)return GH_HOST_ASSET;
    /* Close actual BGM/Event requests before encoded source/heap/registry owners. */
    if(h->bgm){gh_bgm_requests_destroy(h->bgm);h->bgm=0;}
    if(gh_event_audio_channel1_shutdown(&h->event_audio)!=GH_EVENT_OK)return GH_HOST_AUDIO;
    if(h->enemy_banks){if(gh_enemy_se_banks_destroy(h->enemy_banks)!=GH_ENEMY_SE_OK)return GH_HOST_AUDIO;h->enemy_banks=0;}
    if(gh_sound_scene_release_loading(&h->sound_scene,&h->dvd,h->heap)!=GH_SOUND_SCENE_OK)return GH_HOST_AUDIO;
    if(h->id_runtime){if(gh_id_runtime_destroy(h->id_runtime)!=GH_ID_OK)return GH_HOST_ASSET;h->id_runtime=0;}
    for(i=0;i<h->bundle_count;++i)
        (void)gh_heap_release(h->heap,h->bundles[i].allocation);
    gh_stage_skills_clear(&h->game_stage.skills);
    gh_stage_textures_destroy(h->game_stage.textures);
    h->game_stage.textures=0;
    gh_game_children_destroy(h->game_children);
    h->game_children=0;
    if(gh_game_assets_release(&h->game_assets)!=GH_GAME_OK)return GH_HOST_MEMORY;
    if(h->voices){gh_se_voice_destroy(h->voices);h->voices=0;}
    if(h->audio_output){gh_audio_output_destroy(h->audio_output);h->audio_output=0;}
    if(h->movies){
        for(unsigned slot=0;slot<3;++slot){gh_movie_track_view track;
            if(gh_movie_pool_track_at(h->movies,slot,&track)!=GH_MOVIE_OK)return GH_HOST_ASSET;
            if(track.native_player){gh_video_close(track.native_player);
                if(gh_movie_pool_track_closed(h->movies,slot,track.native_player)!=GH_MOVIE_OK)return GH_HOST_ASSET;}
        }
        if(gh_movie_pool_destroy(h->movies)!=GH_MOVIE_OK)return GH_HOST_ASSET;h->movies=0;
    }
    gh_audio_registry_destroy(h->audio);h->audio=0;
    gh_memory_card_close(h->card);
    if(gh_heap_destroy(h->heap)!=GH_MEM_OK)return GH_HOST_MEMORY;
    if(gh_task_threads_destroy(h->threads)!=GH_THREAD_OK)return GH_HOST_THREADS;
    gh_soft_reset_disc_destroy(&h->soft_reset_archive);
    gh_disc_close(h->disc);free(h->boot_reference);free(h->ffmpeg_path);free(h->iso_path);free(h);
#ifdef GH_NATIVE_STARTUP_QA
    if(!qa_tape_ok)return GH_HOST_ARGUMENT;
#endif
    return GH_HOST_OK;
}

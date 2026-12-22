#include "../core/game_enemy_entry.h"
#include "../core/game_actor_motion_r805_attack.h"
#include "../core/game_actor_motion_r701_long.h"
#include "../core/game_actor_motion_r702_native.h"
#include "../core/game_actor_motion_r701_em26_pair.h"
#include "../core/game_enemy_r704.h"
#include "../core/game_actor_motion_r406_ranged.h"
#include "../core/game_actor_motion_r804_entry.h"
#include "../core/game_actor_motion_r203_shield_catch.h"
#include "../core/game_enemy_row2.h"
#include "roulette_r103_command7.h"
#include "roulette_r103_owner.h"
#include "default_room_work_owners.h"
#include "../core/game_scenario_soft_event.h"
#include "../core/game_scene_aux.h"
#include "../core/game_om300_retire.h"
#include "../core/game_object_sound.h"
#include "../core/game_player_square_frame.h"
#include "../core/game_player_attack_hitarea.h"
#include "../core/game_enemy_move.h"
#include "../core/room_save_reset.h"
#include "game_services.h"
#include "../core/game_actor_motion_r702_em25.h"
#include "../core/game_player_carry.h"
#include "../core/game_effects_frame.h"
#include "../core/game_enemy_2ad.h"
#include "../core/game_scene_message_create.h"
#include "../core/game_cockpit.h"
#include "../core/game_objects.h"
#include "../core/game_prepare.h"
#include "../core/game_room_state.h"
#include "../core/game_room_pack.h"
#include "../core/game_room_pools.h"
#include "../core/game_camera.h"
#include "../rooms/r100.h"
#include "../rooms/r100_init.h"
#include "../core/scene_at_units.h"
#include "../core/game_om_factory.h"
#include "../core/game_om_box_lottery.h"
#include "../core/game_om_frame.h"
#include "../core/game_om3bb.h"
#include "../core/game_om371.h"
#include "../core/game_om31f.h"
#include "../core/game_ol1b.h"
#include "../core/game_om_sub.h"
#include "../core/game_actor_model_nodes.h"
#include "../core/registered_em27_room363.h"
#include "../core/game_om35a.h"
#include "../core/game_om354.h"
#include "../core/game_om359.h"
#include "../core/game_om35ef.h"
#include "../core/game_om_plank.h"
#include "../core/game_om382.h"
#include "../core/game_om_r202_dagger.h"
#include "../core/game_player_factory.h"
#include "../core/game_actor_scroll_links.h"
#include "../core/game_ray_static.h"
#include "../core/game_player_init.h"
#include "../core/game_actor_model.h"
#include "../core/frame_state.h"
#include <fenv.h>
#include "../core/game_collision_solid_units.h"
#include "../core/game_player_init_tail.h"
#include "../core/game_player_springs.h"
#include "../core/game_player_spawn.h"
#include "../core/game_actor_matrix.h"
#include "../core/game_om_initialize.h"
#include "../core/game_scene_at_geometry.h"
#include "../core/sdk_rotation_trig.h"
#include "../core/game_hitarea_shapes.h"
#include "../core/game_actor_motion_step.h"
#include "../core/game_actor_motion_r202_grab_receiver.h"
#include <math.h>
#include "../core/game_actor_motion_call.h"
#include "../core/game_actor_motion_solve.h"
#include "../core/game_effect_release.h"
#include "../rooms/r100_roof_task.h"
#include "../rooms/r100_counter_task.h"
#include "../rooms/r100_live_tasks.h"
#include "../rooms/r100_init_tail.h"
#include "../rooms/r003_event.h"
#include "../rooms/r003_flags.h"
#include "../rooms/r105_room.h"
#include "../rooms/r102_room.h"
#include "../core/game_cockpit_tutorial.h"
#include "../core/game_player_abort.h"
#include "../core/game_om3eb.h"
#include "../core/game_enemy_request.h"
#include "../core/game_enemy_row2.h"
#include "../core/game_enemy_resources.h"
#include "../core/game_enemy_ems.h"
#include "../core/game_enemy_retire.h"
#include "../core/game_room_death_dispatch.h"
#include "../core/game_event_player_reset.h"
#include "../core/game_scenario_end_soft_event.h"
#include "../core/game_event_accessory_move.h"
#include "../core/game_event_actor_bust.h"
#include "../core/game_event_pendulum.h"
#include "../core/game_player_frame.h"
#include "../core/game_player_idle_input.h"
#include "../core/game_effect_create.h"
#include "../core/game_esp14.h"
#include "../core/game_player_door_probe.h"
#include "../core/game_action_button_set.h"
#include "../core/game_player_child_update.h"
#include "../core/game_cloth_wind.h"
#include "../core/game_actor_attached_sound.h"
#include "../core/game_om_sub.h"
#include "../core/game_actor_aux.h"
#include "../core/game_actor_model_light.h"
#include "../core/game_player_targets.h"
#include "../core/id_layout_rotation.h"
#include "../core/game_enemy_motion.h"
#include "../core/game_event_resource.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
typedef struct gh_services_esp14_slot {
    gh_game_services *services;
    struct gh_services_esp14_slot *retired_next;
    gh_esp14_instance instance;
    gh_effect_create_call nested_emitter;
    gh_actor_render_call render;
    uint32_t serial;
} gh_services_esp14_slot;

#include "game_services_deferred_types.inc"
#include "game_services_r101_deferred_types.inc"

typedef struct {
  uint32_t model, scrolls[8], count, state;
  float base_position[3], offset[3], initial_position[3], vertical_wave, opacity, scale, target_offset[3],
      rotation[3], speed;
  int32_t timer;
  uint8_t published, initial_bit, finished99, dead9a, complete9b, battle_ended98, cannon_enabled_a0;
  int32_t destroyed94;
} gh_r501_first_ship_state;
typedef struct {
  uint32_t model, state, mesh_sequence;
  int32_t mesh_cursor;
  float base_position[3], offset[3], yaw_phase, roll_phase, bob_phase, opacity, scale, ship_depth10,
      velocity[3], escape_velocity[3], timer70;
  uint8_t published, stop91, random90, dead92;
  int32_t escape_count60;
} gh_r501_first_ufo_state;

typedef struct {
  gh_soft_event_start soft_start;
  gh_soft_event_end soft_end;
  gh_id_entry *aim[3], *hud[15], *base0;
  gh_r207_allocation projectile[15];
  uint32_t cannon, dai;
  float pitch, yaw, pitch_speed, yaw_speed, aim_scale[2], aim_step, aim_alpha;
  int32_t cooldown, shot_delay, selected, result_score, input_state;
  uint8_t outcome, started, stage, shake60;
  float number_speed, number_offset;
  gh_effect_create_call impact_effect;
} gh_r501_cannon_task;

struct gh_game_services {
 gh_game_services_bindings b;gh_game_cockpit *cockpit;
 gh_game_objects *objects,*room_objects;gh_game_prepare prepare;
 gh_task_record32 scenario_records[16];gh_task_manager scenario;gh_task_threads *scenario_threads;
 uint8_t scenario_scalar[0x114]; /*canonical5FEB00scalarspan;managerhasitsowntypedowner*/
 gh_room_state room_state;gh_room_pack room_pack;gh_room_pools pools;gh_game_pl_camera camera;
 uint64_t observation_room_epoch; /*host diagnostic identity, not game state*/
 gh_room_module module;gh_collision_pairs collision_pairs;unsigned case3_stage;int sound_load_started;
 uint8_t case3_reloaded_player;
 unsigned saved_item_slot;
 gh_om_runtime_create saved_item_create;
 uint8_t saved_item_serial_written;
 gh_game_effects effects;gh_scene_filters filters;
 gh_game_world_light world_light;gh_game_model_packets model_packets;
 gh_game_collision_solids collision_solids;gh_game_scene_tables scene_tables;gh_game_title_player title_player;
 gh_game_checkpoint checkpoint;gh_game_scene_ui scene_ui;gh_scene_at_manager scene_at;gh_game_action_buttons action_buttons;
 gh_em_scene_placements em_placements;gh_om_scene_placements om_placements;gh_acd_scene_binding acd;
 gh_em_resource_prefix em_resources;gh_em_resource_bindings em_resource_bindings;
 gh_enemy_ems *enemies;gh_enemy_ems_bindings enemy_bindings;
 gh_enemy_node_names enemy_nodes;gh_enemy2a2_node_names enemy2a2_nodes;
 gh_object_opacity_environment enemy_opacity;
 gh_actor_render_call *enemy_renders;
 gh_actor_render_call devil_render;
 gh_game_devil_camera devil_camera;
 gh_game_fixed_camera fixed_camera;
 gh_soft_event_start lever_soft_start;gh_soft_event_end lever_soft_end;
 uint32_t lever_event_handle;uint8_t lever_event_stage;
 gh_game_scene_step step;gh_r020_title*title;gh_scene_hook scenario_exit,scenario_callback104;
 gh_id_base results_base;
 gh_id_entry *results_entries[34];
 uint16_t results_state,results_phase,results_clear_variant,results_save_target;
 uint8_t results_kills_skip_pending;
 uint8_t results_count_skip_pending; /* state+1 while original confirmation cue is suspended */
 uint32_t all_clear_wait;
 uint16_t all_clear_origin_state;uint8_t all_clear_tail_stage;
 uint8_t soft_reset_owners_stage;
 gh_id_draw_job all_clear_draws[80];size_t all_clear_draw_count,all_clear_draw_next;
 uint32_t results_time_bonus,results_continue_bonus,results_npc_fine,results_kill_bonus,results_total_bonus;
 gh_r207_allocation results_idd;
 uint32_t results_dvd_job;
 uint8_t results_pair_bound,results_bank;
 gh_scene_meshes meshes;
 gh_room_death_dispatch scene_death;
 gh_room_death_bindings scene_death_bindings;
 gh_r100_init r100;
 gh_r100_roof_task r100_roof;
 gh_r100_scripts r100_scripts;gh_r100_counter_task r100_counter;gh_r100_live_tasks r100_live;
 gh_soft_event_end r100_soft_end;
 gh_r003_event r003;gh_soft_event_end r003_soft_end;
 gh_r105_room r105;
#ifdef GH_NATIVE_STARTUP_QA
 uint8_t qa_r105_exit_fixture,qa_r105_exit_pose_applied;
 uint8_t qa_r100_west_observed;
 uint32_t qa_door_offer_handle;
 uint64_t qa_r103_epoch;
 unsigned qa_r103_known,qa_r103_dead,qa_r103_waves;
 uint64_t qa_r100_west_tick,qa_r100_west_signature,qa_r100_west_open_tick;
#endif
 gh_r102_room r102;
 gh_r207_allocation r202_work;
 uint32_t r202_task_frontier;
 uint8_t r202_init_stage;
 gh_r207_allocation r405_work;uint32_t r405_frontier;uint8_t r405_stage;
 gh_r207_allocation r500_work;uint32_t r500_frontier;uint8_t r500_stage;
 gh_object_resource_load r500_load;
 gh_r207_allocation r507_work;uint32_t r507_frontier;uint8_t r507_stage;gh_r507_wind r507_wind;
 gh_r207_allocation r700_work;uint32_t r700_frontier,r700_fake_mask;uint8_t r700_stage;
 gh_r207_allocation side_encounter_work;uint32_t side_encounter_frontier;uint8_t side_encounter_stage;
 gh_r207_allocation r501_work;
 gh_om_runtime_create r501_spawn[16];
 uint32_t r501_frontier;
 uint8_t r501_cursor, r501_stage;
 uint8_t r501_move_stage, r501_revisit_stage, r501_spawn_stage;
 gh_enemy_ems_set_call r501_spawn_call[4];
 uint32_t r501_battle_frontier;
 gh_r501_first_ship_state r501_first_ship;
 gh_r501_first_ufo_state r501_first_ufo;
 uint32_t r501_ship_task_slot68; /* Native retained task-local word; calloc first value=0. */
 gh_r501_cannon_task r501_cannon;
 gh_r207_allocation r505_work;
 gh_r207_allocation r501_cannon_idd;
 gh_id_base r501_cannon_base;
 gh_id_pair r501_cannon_pair;
 size_t r501_cannon_id_bytes;
 uint32_t r501_cannon_id_job;
 uint8_t r501_cannon_id_stage, r501_cannon_pair_bound;
 uint32_t r505_frontier,r505_scroll[4];
 uint8_t r505_stage;
 gh_r207_allocation r503_work;uint32_t r503_frontier;uint8_t r503_stage;
 gh_r207_allocation r506_work;uint32_t r506_frontier;uint8_t r506_stage;
 gh_r207_allocation r508_work;uint32_t r508_frontier;uint8_t r508_stage;
 gh_r207_allocation r404_work;uint32_t r404_initial_flags;uint8_t r404_init_stage,r404_door_cursor;
 gh_r207_allocation factory_encounter_work;uint32_t factory_encounter_frontier;uint8_t factory_encounter_stage;
 gh_r207_allocation r402_work;uint32_t r402_task_frontier;uint8_t r402_stage;
 gh_r207_allocation r701_work;uint32_t r701_frontier;uint8_t r701_stage,r701_cursor;
 gh_r207_allocation r408_work;uint32_t r408_task_frontier;uint8_t r408_stage,r408_task_stage;
 gh_r207_allocation r409_work;uint32_t r409_task_frontier;
 gh_om_sub_binding r409_stands[2];float r409_initial[2][3];
 uint8_t r409_stage,r409_task_stage[2];
 gh_r207_allocation r400_work;uint32_t r400_task_frontier;uint8_t r400_initialized;
 gh_r207_allocation r302_work;uint32_t r302_task_frontier;uint8_t r302_init_stage;
 gh_r207_allocation r303_work;
 gh_at_native_unit r303_message_area;
 gh_r207_allocation side_boss_work;gh_at_native_unit side_boss_message_area;
 uint32_t side_boss_frontier;uint8_t side_boss_stage;
 uint32_t r303_task_frontier;
 uint8_t r303_init_stage;
 gh_r207_allocation r203_work;
 uint32_t r203_task_frontier;
 uint8_t r203_init_stage;
 gh_r207_allocation r201_work;
 gh_object_resource_load r201_load[2];
 gh_om_runtime_create r201_machine[3];
 uint8_t r201_init_stage;
 gh_r207_allocation r205_work;
 gh_object_resource_load r205_load;
 uint8_t r205_init_stage;
 uint32_t r205_task_frontier;
 gh_r207_allocation r305_work;
 struct {gh_om_runtime_create create;gh_actor_motion_call wait;gh_om_object *actor;
  float position[4],yaw,scale;uint32_t motion_entry;
  uint16_t color;uint8_t init_phase,main_phase,bark;} r305_dogs[27];
 uint32_t r305_task_frontier;uint8_t r305_init_stage,r305_move_index;

 gh_r207_allocation r206_work;
 uint32_t r206_saved_flags,r206_gate_handle,r206_door_handle,r206_lever_handle;
 uint8_t r206_init_stage;
 uint32_t r206_task_frontier;
 gh_r207_allocation r304_work;gh_om_runtime_create r304_mount;
 uint8_t r304_init_stage;uint32_t r304_task_frontier;
 gh_r207_allocation r608_work;gh_object_resource_load r608_load;uint32_t r608_frontier;uint8_t r608_stage,r608_bridge_cursor,r608_bridge_pending,r608_area_cursor;
 uint8_t r608_float_cursor,r608_float_phase;float r608_float_start[3],r608_float_end[3],r608_float_duration;
 gh_r207_allocation r607_work;gh_enemy_ems_set_call r607_set;uint8_t r607_stage,r607_cursor,r607_spawn_phase,r607_door_cursor;
 gh_r207_allocation r601_work;gh_object_resource_load r601_load;gh_enemy_ems_set_call r601_set;gh_om_runtime_create r601_spawner;uint32_t r601_frontier;uint8_t r601_stage,r601_route,r601_release_cursor,r601_spawn_cursor;
 gh_r207_allocation r603_work;gh_om_box_item_drop r603_item;gh_at_native_unit r603_messages[5];uint32_t r603_frontier;uint8_t r603_stage,r603_battle_phase,r603_cursor,r603_seen,r603_last,r603_intro_pending,r603_start_done;
 gh_r207_allocation r606_work;uint32_t r606_frontier;uint8_t r606_stage,r606_cursor;
 gh_r207_allocation r600_work;gh_om_runtime_create r600_mount;
 gh_enemy_ems_set_call r600_mount_spawn;gh_game_title_player *r600_mount_enemy;uint8_t r600_mount_step;
 uint32_t r600_frontier;uint8_t r600_stage,r600_cursor;
 gh_r207_allocation r604_work;gh_enemy_ems_set_call r604_set;uint32_t r604_frontier;uint8_t r604_stage,r604_release_cursor;
 gh_r207_allocation r300_work;
 gh_object_resource_load r300_load;
 uint8_t r300_init_stage;
 uint32_t r300_task_frontier;
 gh_r207_allocation r204_work;
 gh_object_resource_load r204_load;
 uint8_t r204_init_stage;
 gh_r207_allocation r200_work;
 gh_object_resource_load r200_load;
 gh_om_runtime_create r200_catapult,r200_intermediate_catapult;
 uint8_t r200_init_stage,r200_entry_started;
 uint32_t r200_task_frontier,r201_task_frontier,r204_task_frontier;
 gh_om_runtime_create r204_bombs[2];
 gh_om_frame_runtime r204_bomb_runtime;
 gh_om3bb_fire_call r204_ignition;
 gh_r207_allocation r104_work;
 gh_om_runtime_create r104_reward;
 uint32_t r104_task_frontier;
 uint8_t r104_initialized;
 gh_r207_allocation r103_work;uint32_t r103_task_frontier;uint8_t r103_initialized;
 gh_at_native_unit r103_message_areas[2];
 gh_services_r101_deferred r101_deferred;
 gh_r207_allocation r101_work;uint8_t r101_init_stage,r101_gate_task_active,same_room_door_pose_stage,r101_side_door_entry_stage;uint32_t r101_task_frontier;
 uint8_t r101_layer_stage;
 gh_om376_paper r105_paper;
 gh_enemy2ad_action r105_scenery_action;
 gh_motion_sound_request r105_scenery_task_sound;
 uint32_t r105_scenery_handle,r105_scenery_task_frontier;
 gh_scene_step_status r105_scenery_task_status;
 gh_r100_init_tail r100_tail;gh_r100_init_tail_bindings r100_tail_bindings;
 gh_cockpit_tutorial tutorial;gh_cockpit_tutorial_action tutorial_action;gh_object_resource_load tutorial_load;
 gh_om_runtime_create tutorial_create[4];gh_om_object *tutorial_objects[4];
 gh_game_player_abort soft_player_abort;
 gh_player_devil_grab_call devil_player_grab;
 uint32_t player_grab_attacker;
 uint8_t player_grab_escape_stamp;
 gh_event_player_reset event_player_reset;gh_event_clear_bindings event_player_prefix;
 gh_player_abort_bindings event_player_abort;gh_event_weapon_slot player_weapon,event_paper_slot;
 gh_event_weapon_attachment event_paper_attachment;
 gh_om_factory om_factory;
 gh_om_runtime_create roulette_projectile_create;
 gh_om300_full_retirement om_retirement;gh_object_sound_binding om_retire_sound;
 struct {
  gh_om_object *object;
  gh_actor_model *model;
  gh_hitarea_object give;
  gh_actor_motion motion;
  gh_actor_motion_call idle_motion;
  uint32_t handle;
  int shape_index;
  uint8_t stage,give_created,move_stage;
  float flight_previous[3];
 } player_prop;
 gh_enemy_manager_remove enemy_removal;
 gh_enemy_full_retirement enemy_retirement;
 gh_services_deferred_enemy *deferred_enemies;
 gh_object_sound_binding enemy_retire_sound;
 const uint8_t *retiring_enemy_actor;
 unsigned retiring_enemy_row;uint8_t retiring_enemy_devil;
 gh_om_frame_state *om_frames;size_t om_frames_capacity;
 gh_actor_render_call player_render,child_render,*om_renders;size_t om_renders_capacity;
 gh_om_initializer_bindings om_initializer;
 gh_effect_create_bindings om_effects;
 gh_hitarea_shape_bindings om_shapes;gh_scene_dynamic_owner dynamic_objects;
 gh_game_player_factory player_factory;
 gh_object_resource_bindings object_resources;
 gh_event_actor_roster *event_actor_roster;
 gh_event_actor_extra *event_actor_extra;
 struct {
  gh_event_accessory_move move;
  gh_shadow_call shadow;
  gh_event_pendulum_call pendulum;
 } event_actor_move[GH_EVENT_ACTOR_ROSTER_CAPACITY + 1];
 gh_event_pendulum_call event_accessory_cloth[3];
 gh_actor_render_call event_actor_render[GH_EVENT_ACTOR_ROSTER_CAPACITY + 1];
 gh_actor_render_call event_accessory_render[3];
 gh_esp14_provider model_effect;
 gh_services_esp14_slot *esp14_slots[1024], *esp14_retired;
 size_t esp14_limit;
 gh_game_player_init player_init;gh_actor_model player_model;
 gh_game_player_init_tail player_tail;gh_game_player_child player_child;
 gh_player_child_attachment player_attachment;
 gh_player_child_tail child_tail;gh_game_player_child *work5f8;
 gh_game_player_spawn player_spawn;
 gh_player_square_frame player_square;
 gh_player_square_frame_bindings player_square_bindings;
 gh_player_target player_square_target;
 uint8_t player_square_camera_pose_done;
 uint32_t player_prompt_pending;
 gh_actor_motion player_motion;
 gh_actor_motion_call player_motion_call;
 gh_game_player_frame player_frame;gh_effect_release_bindings player_frame_effects;
 gh_player_idle_input player_idle_input;gh_player_idle_input_bindings player_idle_bindings;
 gh_effect_create_call player_effect_create;
 uint8_t player_damage_vibration[32][16];
 gh_effect_create_call om_break_effect;
 const gh_actor_model *om_break_effect_owner;
 gh_player_door_probe player_door;gh_player_door_bindings player_door_bindings;gh_bundle player_door_room;
 gh_child_wind_update child_update;
 gh_actor_attached_sound player_sound,enemy_sound,om_sound;gh_player_tail_target_slot player_target_644;
 gh_motion_sound_request ema2_near_sound;
 gh_game_update_diagnostic update_diagnostic;
 gh_motion_solve player_motion_solve;
 uint64_t ui_resource_epoch;
 gh_game_door door;uint8_t system_menu_enabled;uint32_t room_texture_channel;int room_texture_ready;
 gh_stage_object_init old_children,old_cockpit;void *old_context;
 int owns_children,owns_textures,owns_skills,stage_attempted,stage_completed,stage_reentry_armed;
 const void *stage_core_source,*stage_language_source;size_t stage_core_bytes,stage_language_bytes;
 gh_stage_textures *stage_texture_owner;gh_game_children *stage_children_owner;
 gh_game_children *created_children;gh_stage_textures *created_textures;
 uint32_t cockpit_pool_end,cockpit_jobs_end;int cockpit_snapshot;
 uint32_t frontier;int detail,frontier_module_code;gh_game_services_status status;uint32_t main_word4;
 gh_game_main_record main_records[32];
 uint8_t scene_buffer_a[0x100180],scene_buffer_b[0x26060];
};
static uint32_t u32(const uint8_t*p){return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
static void w32(uint8_t*p,uint32_t n){for(unsigned i=0;i<4;i++)p[i]=(uint8_t)(n>>(8*i));}
static gh_game_services_status fail(gh_game_services *s, gh_game_services_status status,
                                    uint32_t entry, int detail)
{
#ifdef GH_NATIVE_STARTUP_QA
 if(s->b.loop && s->b.work && s->b.loop->game_state[0]==3)
  fprintf(stderr,"QA_ROOM_SETUP_STOP {\"pc\":\"%08X\",\"room\":%u,\"stage\":%u,\"status\":%d,\"detail\":%d}\n",
          (unsigned)entry,(unsigned)s->b.work->room,(unsigned)s->case3_stage,(int)status,detail);
#endif
 if(s->frontier!=entry)s->frontier_module_code=0;
 s->frontier=entry;s->detail=detail;s->status=status;
 return status;
}
static int in_pack(const void*p,uintptr_t base,size_t bytes){uintptr_t v=(uintptr_t)p;return p&&v>=base&&v-base<bytes;}
static int detach_bundle(gh_bundle_entry*e,uintptr_t base,size_t bytes){if(!in_pack(e->bytes,base,bytes))return 0;*e=(gh_bundle_entry){0};return 1;}
static void detach_table(gh_scene_table_view*v,uintptr_t base,size_t bytes){if(in_pack(v->bytes,base,bytes))*v=(gh_scene_table_view){0};}
static int detach_effect(gh_effect_view*v,uintptr_t base,size_t bytes){if(!in_pack(v->bytes,base,bytes))return 0;*v=(gh_effect_view){0};return 1;}
static gh_game_services_status release_r104_room_init(gh_game_services *s)
{
 if(s->r104_work.pointer&&gh_heap_release(s->b.assets->heap,s->r104_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_ASSET,0x30ee08,0);
 s->r104_work=(gh_r207_allocation){0};
 s->r104_reward=(gh_om_runtime_create){0};
 s->r104_task_frontier=0;
 s->r104_initialized=0;
 return GH_SERVICES_OK;
}

static gh_game_services_status release_r103_room_init(gh_game_services *s)
{
 if(s->r103_work.pointer&&gh_heap_release(s->b.assets->heap,s->r103_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_ASSET,0x30ee08,0);
 s->r103_work=(gh_r207_allocation){0};s->r103_task_frontier=0;s->r103_initialized=0;
 memset(s->r103_message_areas,0,sizeof(s->r103_message_areas));
 return GH_SERVICES_OK;
}

static gh_game_services_status release_r101_room_init(gh_game_services *s)
{
 if(s->r101_work.pointer&&gh_heap_release(s->b.assets->heap,s->r101_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_ASSET,0x30ee08,0);
 s->r101_deferred=(gh_services_r101_deferred){0};
 s->r101_layer_stage=0;
 s->r101_work=(gh_r207_allocation){0};s->r101_init_stage=0;s->r101_gate_task_active=0;s->same_room_door_pose_stage=0;s->r101_side_door_entry_stage=0;s->r101_task_frontier=0;
 return GH_SERVICES_OK;
}
static gh_game_services_status release_stage2_room_init(gh_game_services *s)
{
 if(s->r201_work.pointer&&gh_heap_release(s->b.assets->heap,s->r201_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_ASSET,0x30ee08,0);
 s->r201_work=(gh_r207_allocation){0};
 memset(s->r201_load,0,sizeof(s->r201_load));
 memset(s->r201_machine,0,sizeof(s->r201_machine));
 s->r201_init_stage=0;
 if(s->r202_work.pointer&&gh_heap_release(s->b.assets->heap,s->r202_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_ASSET,0x30ee08,0);
 s->r202_work=(gh_r207_allocation){0};
 s->r202_task_frontier=0;
 s->r202_init_stage=0;
 if(s->r203_work.pointer&&gh_heap_release(s->b.assets->heap,s->r203_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_ASSET,0x30ee08,0);
 s->r203_work=(gh_r207_allocation){0};
 s->r203_task_frontier=0;
 s->r203_init_stage=0;
 if(s->r303_work.pointer&&gh_heap_release(s->b.assets->heap,s->r303_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_ASSET,0x30ee08,0);
 s->r303_work=(gh_r207_allocation){0};s->r303_message_area=(gh_at_native_unit){0};
 if(s->side_boss_work.pointer&&gh_heap_release(s->b.assets->heap,s->side_boss_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_ASSET,0x30ee08,0);
 s->side_boss_work=(gh_r207_allocation){0};s->side_boss_message_area=(gh_at_native_unit){0};
 s->side_boss_stage=0;s->side_boss_frontier=0;
 if(s->r500_work.pointer&&gh_heap_release(s->b.assets->heap,s->r500_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_ASSET,0x30ee08,0);
 s->r500_work=(gh_r207_allocation){0};s->r500_frontier=0;s->r500_stage=0;
 s->r500_load=(gh_object_resource_load){0};
 if(s->r507_work.pointer&&gh_heap_release(s->b.assets->heap,s->r507_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_ASSET,0x30ee08,0);
 s->r507_work=(gh_r207_allocation){0};s->r507_frontier=0;s->r507_stage=0;s->r507_wind=(gh_r507_wind){0};
 if(s->r508_work.pointer&&gh_heap_release(s->b.assets->heap,s->r508_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_ASSET,0x30ee08,0);
 s->r508_work=(gh_r207_allocation){0};s->r508_frontier=0;s->r508_stage=0;
 if(s->r700_work.pointer&&gh_heap_release(s->b.assets->heap,s->r700_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_ASSET,0x30ee08,0);
 s->r700_work=(gh_r207_allocation){0};s->r700_frontier=s->r700_fake_mask=0;s->r700_stage=0;
 if(s->side_encounter_work.pointer&&gh_heap_release(s->b.assets->heap,s->side_encounter_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_ASSET,0x30ee08,0);
 s->side_encounter_work=(gh_r207_allocation){0};s->side_encounter_frontier=0;s->side_encounter_stage=0;
 if(s->r701_work.pointer&&gh_heap_release(s->b.assets->heap,s->r701_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_ASSET,0x30ee08,0);
 s->r701_work=(gh_r207_allocation){0};s->r701_frontier=0;s->r701_stage=s->r701_cursor=0;
 if (s->r501_work.pointer && gh_heap_release(s->b.assets->heap, s->r501_work) != GH_MEM_OK)
   return fail(s, GH_SERVICES_ASSET, 0x30ee08, 0);
 s->r501_work = (gh_r207_allocation){0};
 memset(&s->r501_first_ship, 0, sizeof(s->r501_first_ship));
 memset(&s->r501_first_ufo, 0, sizeof(s->r501_first_ufo));
 /* Retain r501_ship_task_slot68 across scenario stack-slot reuse. */
 for (unsigned i = 0; i < 15; i++)
   if (s->r501_cannon.projectile[i].pointer) {
     if (gh_heap_release(s->b.assets->heap, s->r501_cannon.projectile[i]))
       return fail(s, GH_SERVICES_ASSET, 0x30ee08, 0);
     s->r501_cannon.projectile[i] = (gh_r207_allocation){0};
   }
 memset(&s->r501_cannon, 0, sizeof(s->r501_cannon));
 s->r501_cursor = s->r501_stage = 0;
 s->r501_frontier = 0;
 memset(s->r501_spawn, 0, sizeof(s->r501_spawn));
 if (s->r505_work.pointer && gh_heap_release(s->b.assets->heap, s->r505_work) != GH_MEM_OK)
   return fail(s, GH_SERVICES_ASSET, 0x30ee08, 0);
 s->r505_work = (gh_r207_allocation){0};
 s->r501_move_stage=s->r501_revisit_stage=s->r501_spawn_stage=0;
 memset(s->r501_spawn_call,0,sizeof(s->r501_spawn_call));
 s->r501_battle_frontier=0;
 s->r505_stage = 0;
 s->r505_frontier = 0;
 memset(s->r505_scroll, 0, sizeof(s->r505_scroll));
 /* R501's original Base borrower must retire before its bank18 IDD. */
 if (s->r501_cannon_base.entries || s->r501_cannon_base.owns_run) {
   int original = 0, reclaimed = 0;
   if (!s->b.runtime || !*s->b.runtime ||
       gh_id_base_release_002aa078(*s->b.runtime, &s->r501_cannon_base, &original, &reclaimed))
     return fail(s, GH_SERVICES_ASSET, 0x2aa078, 0);
 }
 if (s->r501_cannon_pair_bound) {
   const gh_id_pair *bound = &s->b.id->pair[0x18], *owner = &s->r501_cannon_pair;
   if (!bound->bound || bound->data.bytes != owner->data.bytes || bound->data.size != owner->data.size ||
       bound->texture_data.bytes != owner->texture_data.bytes ||
       bound->texture_data.size != owner->texture_data.size)
     return fail(s, GH_SERVICES_ASSET, 0x2accf8, 0);
   s->b.id->pair[0x18] = (gh_id_pair){0};
   s->r501_cannon_pair_bound = 0;
 }
 if (s->r501_cannon_idd.pointer) {
   if (gh_dvd_check(s->b.assets->dvd, s->r501_cannon_id_job))
     return fail(s, GH_SERVICES_ASSET, 0x201160, 0);
   if (gh_heap_release(s->b.assets->heap, s->r501_cannon_idd) != GH_MEM_OK)
     return fail(s, GH_SERVICES_ASSET, 0x2a9680, 0);
 }
 s->r501_cannon_idd = (gh_r207_allocation){0};
 gh_id_base_clear_002a9df8(&s->r501_cannon_base);
 s->r501_cannon_pair = (gh_id_pair){0};
 s->r501_cannon_id_job = 0;
 s->r501_cannon_id_bytes = 0;
 s->r501_cannon_id_stage = 0;

 if(s->r503_work.pointer&&gh_heap_release(s->b.assets->heap,s->r503_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_ASSET,0x30ee08,0);
 s->r503_work=(gh_r207_allocation){0};s->r503_frontier=0;s->r503_stage=0;
 if(s->r506_work.pointer&&gh_heap_release(s->b.assets->heap,s->r506_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_ASSET,0x30ee08,0);
 s->r506_work=(gh_r207_allocation){0};s->r506_frontier=0;s->r506_stage=0;
 if(s->r405_work.pointer&&gh_heap_release(s->b.assets->heap,s->r405_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_ASSET,0x30ee08,0);
 s->r405_work=(gh_r207_allocation){0};s->r405_frontier=0;s->r405_stage=0;
 if(s->r404_work.pointer&&gh_heap_release(s->b.assets->heap,s->r404_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_ASSET,0x30ee08,0);
 s->r404_work=(gh_r207_allocation){0};s->r404_initial_flags=0;s->r404_init_stage=s->r404_door_cursor=0;
 if(s->factory_encounter_work.pointer&&gh_heap_release(s->b.assets->heap,s->factory_encounter_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_ASSET,0x30ee08,0);
 s->factory_encounter_work=(gh_r207_allocation){0};s->factory_encounter_frontier=0;s->factory_encounter_stage=0;
 if(s->r402_work.pointer&&gh_heap_release(s->b.assets->heap,s->r402_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_ASSET,0x30ee08,0);
 s->r402_work=(gh_r207_allocation){0};s->r402_task_frontier=0;s->r402_stage=0;
 if(s->r408_work.pointer&&gh_heap_release(s->b.assets->heap,s->r408_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_MEMORY,0x30f8b0,0);
 s->r408_work=(gh_r207_allocation){0};s->r408_task_frontier=0;s->r408_stage=s->r408_task_stage=0;
 if(s->r409_work.pointer&&gh_heap_release(s->b.assets->heap,s->r409_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_MEMORY,0x30ee08,0);
 s->r409_work=(gh_r207_allocation){0};s->r409_task_frontier=0;s->r409_stage=0;
 memset(s->r409_stands,0,sizeof(s->r409_stands));memset(s->r409_initial,0,sizeof(s->r409_initial));
 memset(s->r409_task_stage,0,sizeof(s->r409_task_stage));
 if(s->r400_work.pointer&&gh_heap_release(s->b.assets->heap,s->r400_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_ASSET,0x30ee08,0);
 s->r400_work=(gh_r207_allocation){0};s->r400_task_frontier=0;s->r400_initialized=0;
 if(s->r302_work.pointer&&gh_heap_release(s->b.assets->heap,s->r302_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_ASSET,0x30ee08,0);
 s->r302_work=(gh_r207_allocation){0};s->r302_task_frontier=0;s->r302_init_stage=0;
 s->r303_task_frontier=0;
 s->r303_init_stage=0;
 if(s->r204_work.pointer&&gh_heap_release(s->b.assets->heap,s->r204_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_ASSET,0x30ee08,0);
 s->r204_work=(gh_r207_allocation){0};
 s->r204_load=(gh_object_resource_load){0};
 s->r204_init_stage=0;
 if(s->r205_work.pointer&&gh_heap_release(s->b.assets->heap,s->r205_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_ASSET,0x30ee08,0);
 s->r205_work=(gh_r207_allocation){0};
 s->r205_load=(gh_object_resource_load){0};
 s->r205_init_stage=0;
 s->r205_task_frontier=0;
 if(s->r305_work.pointer&&gh_heap_release(s->b.assets->heap,s->r305_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_ASSET,0x30ee08,0);
 s->r305_work=(gh_r207_allocation){0};memset(s->r305_dogs,0,sizeof(s->r305_dogs));
 s->r305_task_frontier=0;s->r305_init_stage=s->r305_move_index=0;

 if(s->r206_work.pointer&&gh_heap_release(s->b.assets->heap,s->r206_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_ASSET,0x30ee08,0);
 s->r206_work=(gh_r207_allocation){0};
 s->r206_saved_flags=s->r206_gate_handle=s->r206_door_handle=s->r206_lever_handle=0;
 s->r206_init_stage=0;s->r206_task_frontier=0;
 if(s->r300_work.pointer&&gh_heap_release(s->b.assets->heap,s->r300_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_ASSET,0x30ee08,0);
 s->r300_work=(gh_r207_allocation){0};
 if(s->r600_work.pointer&&gh_heap_release(s->b.assets->heap,s->r600_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_MEMORY,0x30ee08,0);
 s->r600_work=(gh_r207_allocation){0};s->r600_mount=(gh_om_runtime_create){0};
 s->r600_mount_spawn=(gh_enemy_ems_set_call){0};s->r600_mount_enemy=NULL;s->r600_mount_step=0;
 s->r600_frontier=0;s->r600_stage=s->r600_cursor=0;
 if(s->r606_work.pointer&&gh_heap_release(s->b.assets->heap,s->r606_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_MEMORY,0x30ee08,0);
 s->r606_work=(gh_r207_allocation){0};s->r606_frontier=0;s->r606_stage=s->r606_cursor=0;
 if(s->r603_work.pointer&&gh_heap_release(s->b.assets->heap,s->r603_work)!=GH_MEM_OK)return fail(s,GH_SERVICES_MEMORY,0x30ee08,0);
 s->r603_work=(gh_r207_allocation){0};s->r603_item=(gh_om_box_item_drop){0};memset(s->r603_messages,0,sizeof(s->r603_messages));s->r603_frontier=0;s->r603_stage=s->r603_battle_phase=s->r603_cursor=s->r603_seen=s->r603_last=s->r603_intro_pending=s->r603_start_done=0;
 if(s->r601_work.pointer&&gh_heap_release(s->b.assets->heap,s->r601_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_MEMORY,0x30ee08,0);
 s->r601_work=(gh_r207_allocation){0};s->r601_load=(gh_object_resource_load){0};s->r601_set=(gh_enemy_ems_set_call){0};s->r601_spawner=(gh_om_runtime_create){0};s->r601_frontier=0;s->r601_stage=s->r601_route=s->r601_release_cursor=s->r601_spawn_cursor=0;
 if(s->r607_work.pointer&&gh_heap_release(s->b.assets->heap,s->r607_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_MEMORY,0x30ee08,0);
 s->r607_work=(gh_r207_allocation){0};s->r607_set=(gh_enemy_ems_set_call){0};s->r607_stage=s->r607_cursor=s->r607_spawn_phase=s->r607_door_cursor=0;
 if(s->r608_work.pointer&&gh_heap_release(s->b.assets->heap,s->r608_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_MEMORY,0x30ee08,0);
 s->r608_work=(gh_r207_allocation){0};s->r608_load=(gh_object_resource_load){0};s->r608_frontier=0;s->r608_stage=s->r608_bridge_cursor=s->r608_bridge_pending=s->r608_area_cursor=0;s->r608_float_cursor=s->r608_float_phase=0;memset(s->r608_float_start,0,12);memset(s->r608_float_end,0,12);s->r608_float_duration=0;
 s->r300_load=(gh_object_resource_load){0};
 if(s->r604_work.pointer&&gh_heap_release(s->b.assets->heap,s->r604_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_MEMORY,0x30ee08,0);
 s->r604_work=(gh_r207_allocation){0};s->r604_set=(gh_enemy_ems_set_call){0};s->r604_frontier=0;s->r604_stage=s->r604_release_cursor=0;
 s->r300_init_stage=0;s->r300_task_frontier=0;
 if(s->r304_work.pointer&&gh_heap_release(s->b.assets->heap,s->r304_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_ASSET,0x30ee08,0);
 s->r304_work=(gh_r207_allocation){0};s->r304_mount=(gh_om_runtime_create){0};
 s->r304_init_stage=0;s->r304_task_frontier=0;
 if(s->r200_work.pointer&&gh_heap_release(s->b.assets->heap,s->r200_work)!=GH_MEM_OK)
  return fail(s,GH_SERVICES_ASSET,0x30ee08,0);
 s->r200_work=(gh_r207_allocation){0};
 s->r200_load=(gh_object_resource_load){0};
 s->r200_catapult=(gh_om_runtime_create){0};
 s->r200_intermediate_catapult=(gh_om_runtime_create){0};
 s->r200_init_stage=s->r200_entry_started=0;
 s->r200_task_frontier=0;
 s->r201_task_frontier=0;
 s->r204_task_frontier=0;
 memset(s->r204_bombs,0,sizeof(s->r204_bombs));
 s->r204_bomb_runtime=(gh_om_frame_runtime){0};
 s->r204_ignition=(gh_om3bb_fire_call){0};
 return GH_SERVICES_OK;
}
static gh_game_services_status cancel_item_benefits(gh_game_services *s)
{
 for(size_t i=0;i<s->om_frames_capacity;++i){
  uint32_t pc=0;
  if(gh_om_item_heat_benefit_abort(&s->om_frames[i].pickup.heat_benefit,&pc))
   return fail(s,GH_SERVICES_ASSET,pc?pc:0x2ce488,0);
 }
 return GH_SERVICES_OK;
}
static gh_scene_status room_all_clear_exit(void *context,uint32_t *frontier);
static gh_game_services_status finalize_room_lifetime(gh_game_services*s,int pending_754240){
 if(!s->room_pack.allocation.pointer)return GH_SERVICES_OK;
 if(s->enemies)return fail(s,GH_SERVICES_FRONTIER,0x290770,0);
 /* Actual2A6210 resets parentroomheap754220 immediately BEFORE31CC48.
  * Native allocations are split by owner: retire old bounded views here,
  * never destroy the host heap which also owns persistent/defaultheap data. */
 if(s->module.bound||s->title||(s->pools.initialized&&!pending_754240)||s->scenario_exit.kind!=GH_SCENE_HOOK_ABSENT)
  return fail(s,GH_SERVICES_BUSY,0x2a94f0,0);
 for(unsigned i=0;i<16;i++)if(s->scenario_records[i].running)return fail(s,GH_SERVICES_BUSY,0x2d59f0,0);
 for(size_t i=0;i<s->pools.object_slots;i++)if(s->pools.objects[i].object)return fail(s,GH_SERVICES_FRONTIER,0x30f8b0,0);
 if(s->meshes.descriptors)return fail(s,GH_SERVICES_FRONTIER,0x30f8b0,0);
 gh_scene_placement_status oms=gh_om_factory_release_retired(&s->om_factory);
 if(oms)return fail(s,GH_SERVICES_BUSY,0x30f8b0,oms);
 s->saved_item_slot=0;s->saved_item_create=(gh_om_runtime_create){0};s->saved_item_serial_written=0;
 if(cancel_item_benefits(s))return s->status;
 free(s->om_frames);s->om_frames=NULL;s->om_frames_capacity=0;
 free(s->om_renders);s->om_renders=NULL;s->om_renders_capacity=0;
 memset(s->tutorial_create,0,sizeof(s->tutorial_create));
 memset(s->tutorial_objects,0,sizeof(s->tutorial_objects));
 s->tutorial_action=(gh_cockpit_tutorial_action){0};
 s->tutorial_load=(gh_object_resource_load){0};
 gh_om_scene_construct_002a7308(&s->om_placements);
 if(s->r102.work.pointer){
  const gh_scene_status status=gh_r102_room_release_prefix(&s->r102);
  if(status)return fail(s,GH_SERVICES_BUSY,0x2a94f0,status);
 }
 if(s->r003.work.pointer){
  gh_r003_status status=gh_r003_event_release(&s->r003);
  if(status)return fail(s,GH_SERVICES_BUSY,0x2a94f0,status);
  s->r003_soft_end=(gh_soft_event_end){0};
 }
 if(s->r105.work.pointer){
  const gh_scene_status status=gh_r105_room_release(&s->r105);
  if(status)return fail(s,GH_SERVICES_BUSY,0x2a94f0,status);
 }
 if(gh_r100_init_release(&s->r100))return fail(s,GH_SERVICES_ASSET,0x208,0);
 if(release_r101_room_init(s)||release_r103_room_init(s)||release_r104_room_init(s)||
    release_stage2_room_init(s))return s->status;
 s->r105_paper=(gh_om376_paper){0};
 {gh_tutorial_status e=gh_cockpit_tutorial_release(&s->tutorial);if(e)return fail(s,GH_SERVICES_ASSET,s->tutorial.frontier?s->tutorial.frontier:0x147188,e);}
 if(s->b.id->pool_used!=s->cockpit_pool_end||s->b.id->job_count!=s->cockpit_jobs_end)return fail(s,GH_SERVICES_BUSY,0x2aa078,0);
 if(s->b.sound_scene->job||s->b.sound_scene->loading.pointer)return fail(s,GH_SERVICES_BUSY,0x2cabe8,0);
 uintptr_t base=(uintptr_t)s->room_pack.allocation.pointer;size_t bytes=s->room_pack.allocated_bytes;
 if(!bytes||base>UINTPTR_MAX-bytes)return fail(s,GH_SERVICES_ASSET,0x2a94f0,0);
 gh_stage_status ce=gh_stage_texture_forget_source_range(s->b.stage->textures,(const void*)base,bytes);
 if(ce)return fail(s,GH_SERVICES_ASSET,0x2a94f0,ce);
 for(unsigned i=0;i<5;i++){gh_font_slot*f=&s->b.font->slots[i];int changed=0;
  if(in_pack(f->mst,base,bytes)){f->mst=NULL;f->mst_size=0;changed=1;}
  if(in_pack(f->msa,base,bytes)){f->msa=NULL;f->msa_size=0;changed=1;}if(changed)f->bound=0;
 }
 int changed=detach_bundle(&s->b.menu->data,base,bytes);changed|=detach_bundle(&s->b.menu->texture_data,base,bytes);if(changed)s->b.menu->tables_bound=0;
 for(unsigned i=0;i<32;i++){changed=detach_bundle(&s->b.id->pair[i].data,base,bytes);changed|=detach_bundle(&s->b.id->pair[i].texture_data,base,bytes);if(changed)s->b.id->pair[i].bound=0;}
 if(detach_bundle(&s->scene_ui.room_data,base,bytes))s->scene_ui.ready=0;
 detach_table(&s->scene_tables.environment,base,bytes);detach_table(&s->scene_tables.scroll_texture,base,bytes);
 detach_bundle(&s->scene_tables.akt,base,bytes);detach_bundle(&s->scene_tables.akg,base,bytes);
 for(unsigned i=0;i<8;i++)detach_table(&s->scene_tables.actor_links[i].view,base,bytes);
 changed=0;for(unsigned i=0;i<4;i++){changed|=detach_bundle(&s->scene_at.headers[i],base,bytes);
  if(in_pack(s->scene_at.units[i].bytes,base,bytes)){s->scene_at.units[i]=(gh_at_unit_view){0};changed=1;}}
 for(unsigned i=0;i<8;i++)if(in_pack(s->scene_at.jump_slots[i].bytes,base,bytes)){s->scene_at.jump_slots[i]=(gh_at_unit_view){0};changed=1;}
 if(changed)s->scene_at.ready=0;
 detach_bundle(&s->em_placements.file,base,bytes);detach_bundle(&s->em_placements.source_entries,base,bytes);
 /* 137C1C compares an ACD record pointer. Its one-based native index
  * cannot refer to an unrelated record in the next room's pack. */
 if(in_pack(s->acd.records,base,bytes)){
  s->acd.records=NULL;s->acd.record_bytes=0;s->acd.field30=0;
 }
 s->em_resources=(gh_em_resource_prefix){0};
 s->em_resource_bindings=(gh_em_resource_bindings){0};
 s->enemy_bindings=(gh_enemy_ems_bindings){0};
 gh_scene_nearcheck_release(&s->step.nearcheck);
 changed=detach_effect(&s->effects.ear,base,bytes)|detach_effect(&s->effects.ssd,base,bytes);
 for(unsigned i=0;i<64;i++){changed|=detach_effect(&s->effects.resources[i].tbl0,base,bytes);changed|=detach_effect(&s->effects.resources[i].tbl1,base,bytes);changed|=detach_effect(&s->effects.emitter_entries[i],base,bytes);}
 for(unsigned i=0;i<1250;i++)changed|=detach_effect(&s->effects.emd_tables[i],base,bytes);if(changed)s->effects.ready=0;
 for(unsigned i=0;i<8;i++)detach_bundle(&s->world_light.slots[i],base,bytes);
 detach_bundle(&s->world_light.area,base,bytes);detach_bundle(&s->world_light.table,base,bytes);s->world_light.ready=0;
 detach_bundle(&s->b.sound_scene->seh,base,bytes);detach_bundle(&s->b.sound_scene->bmh,base,bytes);detach_bundle(&s->b.sound_scene->ts,base,bytes);
 if(s->b.motion_camera&&in_pack(s->b.motion_camera->motion.bytes,base,bytes)){
  s->b.motion_camera->motion=(gh_motion_view){0};
  s->b.motion_camera->move_stage=0;
 }
 for(unsigned i=0;i<sizeof(s->r100_live.tasks)/sizeof(s->r100_live.tasks[0]);i++)
  if(in_pack(s->r100_live.tasks[i].camera_start.bindings.room.bytes,base,bytes))
   s->r100_live.tasks[i].camera_start=(gh_room_camera_start){0};
 if(s->room_pack.room!=0x20){
  /* Room actors have already run their original destructors. The native
   * continuations hold borrowed state for those particular lifetimes. */
  if(s->player_factory.complete||s->player_model.ready||s->work5f8||s->player_attachment.attached||
     gh_game_player_reset_room_cursors(&s->player_init,&s->player_tail,&s->player_spawn,
      &s->title_player,&s->player_child))return fail(s,GH_SERVICES_BUSY,0x30f8b0,0);
  s->player_motion=(gh_actor_motion){0};
  s->player_motion_call=(gh_actor_motion_call){0};
  s->player_motion_solve=(gh_motion_solve){0};
  s->player_frame=(gh_game_player_frame){0};
  s->player_idle_input=(gh_player_idle_input){0};
  s->player_idle_bindings=(gh_player_idle_input_bindings){0};
  s->player_square=(gh_player_square_frame){0};
  s->player_square_bindings=(gh_player_square_frame_bindings){0};
  s->player_square_target=(gh_player_target){0};
  s->player_square_camera_pose_done=0;
  s->player_prompt_pending=0;
  s->player_target_644=(gh_player_tail_target_slot){0};
  s->player_door=(gh_player_door_probe){0};
  s->player_door_bindings=(gh_player_door_bindings){0};
  s->player_door_room=(gh_bundle){0};
  s->player_effect_create=(gh_effect_create_call){0};
  s->player_render=(gh_actor_render_call){0};
  s->child_render=(gh_actor_render_call){0};
  s->child_update=(gh_child_wind_update){0};
 }
 gh_room_pack_status pe=gh_game_room_pack_release(&s->room_pack);if(pe)return fail(s,GH_SERVICES_ASSET,0x2a94f0,pe);
 s->room_texture_ready=0;s->sound_load_started=0;++s->ui_resource_epoch;
 /* Defaultheap TitlePlayer is deliberately retained: its exact destructor
  * belongs to its own source lifecycle, not this roomheap reset. */
 return GH_SERVICES_OK;
}
gh_game_services_status gh_game_services_arena_phase_0030ecf8(gh_game_services *s,
 int init,uint32_t original_arena,uint32_t *frontier)
{
 if(!s||!frontier)return GH_SERVICES_ARGUMENT;
 *frontier=0;
 if(init!=1){*frontier=0x30ecf8;return GH_SERVICES_FRONTIER;}
 if(original_arena==0x754200)return GH_SERVICES_OK; /* actual warm skip */
 /* Default IO and module arenas are shared with owners outside services.
  * Even an empty room/module is not evidence that those Root owners ended. */
 if(original_arena==0x754210){*frontier=0x30ed5c;return GH_SERVICES_FRONTIER;}
 if(original_arena==0x754230){
  *frontier=s->module.bound?0x2be818:
   (s->module.input.allocation.pointer||s->module.input.job)?0x2be708:0x30ed74;
  return GH_SERVICES_FRONTIER;
 }
 if(original_arena!=0x754220&&original_arena!=0x754240&&
    original_arena!=0x754c10&&original_arena!=0x754c20)return GH_SERVICES_ARGUMENT;
 /* No clearing a registry beneath a live object, including an object whose
  * own arena allocation is already gone. Concrete destructors go first. */
 for(size_t i=0;i<s->pools.object_slots;i++)if(s->pools.objects[i].object){
  *frontier=0x30f8b0;return GH_SERVICES_BUSY;
 }
 if(original_arena==0x754220){
  /* Warm reset releases the room pack BEFORE resetting the independent
   * 754240 manager. Its empty backing survives until 30EDAC. Never apply
   * this exception to a normal scene exit or to an occupied allocation. */
  const int bulk=s->soft_reset_owners_stage==5;
  const int pending=bulk&&s->pools.arenas[1].allocation.pointer&&
     !s->pools.arenas[1].live_allocations;
  /* Soft reset unloaded the REL without dispatching its normal Fin. State
   * 9 already released the localized results screen. Retire only that exact
   * stale hook. Running Fin here would also clear the stage a second time. */
  const int stale=bulk&&!s->module.bound&&s->room_pack.room==0x22&&s->results_state==8&&
    s->scenario_exit.kind==GH_SCENE_HOOK_NATIVE&&s->scenario_exit.call==room_all_clear_exit&&
    s->scenario_exit.context==s&&!s->results_base.entries&&!s->results_pair_bound&&
    !s->results_idd.pointer&&!s->results_dvd_job;
  if(s->enemies||s->module.bound||s->title||(s->pools.initialized&&!pending)||
     (s->scenario_exit.kind!=GH_SCENE_HOOK_ABSENT&&!stale)){
   *frontier=s->enemies?0x290770:0x2a94f0;return GH_SERVICES_BUSY;
  }
  for(unsigned i=0;i<16;i++)if(s->scenario_records[i].running){
   *frontier=0x2d59f0;return GH_SERVICES_BUSY;
  }
  for(unsigned i=0;i<4;i++)if(s->pools.vectors[i].allocation.pointer){
   *frontier=0x2a94f0;return GH_SERVICES_BUSY;
  }
  for(unsigned i=0;i<3;i++)if(s->pools.arenas[i].allocation.pointer&&!(i==1&&pending)){
   *frontier=0x2a94f0;return GH_SERVICES_BUSY;
  }
  for(unsigned i=0;i<2;i++)if(s->pools.blocks[i].allocation.pointer){
   *frontier=0x2a94f0;return GH_SERVICES_BUSY;
  }
  if(s->room_pack.job&&gh_dvd_check(s->room_pack.dvd,s->room_pack.job)){
   *frontier=0x201108;return GH_SERVICES_BUSY;
  }
  /* No normal SceneExit ran on the bulk path. Drop the typed AT list
   * and any owned JMP slots before retiring the source room pack. */
  if(bulk&&gh_scene_at_quit_002c1270(&s->scene_at,frontier))return GH_SERVICES_BUSY;
  if(stale)s->scenario_exit=(gh_scene_hook){0};
  gh_game_services_status e=finalize_room_lifetime(s,pending);
  if(e)*frontier=s->frontier;
  return e;
 }
 if(!s->pools.heap)return GH_SERVICES_OK; /* no native backing exists */
 gh_room_pool_status e=gh_room_arena_clear_002a9528(&s->pools,original_arena);
 if(e){*frontier=s->pools.failed_entry?s->pools.failed_entry:0x2a9528;
  return e==GH_POOL_MEMORY?GH_SERVICES_ASSET:GH_SERVICES_BUSY;}
 return GH_SERVICES_OK;
}
static gh_scene_status room_init_native(void*p,uint32_t*frontier){
 gh_game_services*s=p;
 if(s->b.id->pool_used!=s->cockpit_pool_end||s->b.id->job_count!=s->cockpit_jobs_end){if(frontier)*frontier=0x2a9ea0;return GH_SCENE_CALLEE;}
 gh_r020_title_bindings b={.work=s->b.work,.save=s->b.save,.random=&s->b.init->random,
  .dvd=s->b.assets->dvd,.room_heap=s->b.assets->heap,.id=s->b.id,.runtime=*s->b.runtime,
  .bgm=s->b.bgm_requests,.fade=s->b.fade,.threads=s->b.threads,
  .room_jump={s->b.assets->room_jump.pointer,s->b.assets->room_jump_size,0},.scenario_exit=&s->scenario_exit,
  .display=s->b.display,.reference_profile=s->b.title_reference_profile};
 gh_r020_status e=gh_r020_title_init(&b,&s->title);if(e){gh_r020_title_view v;if(s->title&&!gh_r020_title_inspect(s->title,&v)){if(frontier)*frontier=v.frontier;s->frontier=v.frontier;s->frontier_module_code=v.frontier_relative;}else {if(frontier)*frontier=0x1a0;s->frontier=0x1a0;s->frontier_module_code=1;}return e==GH_R020_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;}if(frontier)*frontier=0;return GH_SCENE_OK;
}
static gh_scene_status room_move_native(void*p,uint32_t*frontier){
 gh_game_services*s=p;if(!s->title){if(frontier)*frontier=0x220;return GH_SCENE_UNSUPPORTED;}
 gh_r020_status e=gh_r020_title_move(s->title,&s->b.title_callbacks);gh_r020_title_view v;
 if(!gh_r020_title_inspect(s->title,&v)){if(frontier)*frontier=v.frontier;s->frontier=v.frontier;s->frontier_module_code=v.frontier_relative;}else {if(frontier)*frontier=0x650;s->frontier=0x650;s->frontier_module_code=1;}
 return e?(e==GH_R020_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE):GH_SCENE_OK;
}
static uint32_t room_results_random(void *context)
{
 uint32_t value=0;
 (void)gh_game_mt_next_0030f348(context,&value);
 return value;
}

static gh_scene_status room_results_release(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(s->results_base.entries){
  int original,freed;
  if(gh_id_base_release_002aa078(*s->b.runtime,&s->results_base,&original,&freed)){
   *frontier=0x2aa078;return GH_SCENE_CALLEE;
  }
  gh_id_base_clear_002a9df8(&s->results_base);
 }
 if(s->results_pair_bound){
  s->b.id->pair[s->results_bank]=(gh_id_pair){0};
  s->results_pair_bound=0;s->results_bank=0;
 }
 if(s->results_idd.pointer){
  if(gh_dvd_check(s->b.assets->dvd,s->results_dvd_job)){
   *frontier=0x201160;return GH_SCENE_CALLEE;
  }
  if(gh_heap_release(s->b.assets->heap,s->results_idd)){
   *frontier=0x2a9680;return GH_SCENE_CALLEE;
  }
  s->results_idd=(gh_r207_allocation){0};
 }
 memset(s->results_entries,0,sizeof(s->results_entries));
 s->results_dvd_job=0;
 *frontier=0;
 return GH_SCENE_OK;
}

/* Both results modules own a localized IDD, with distinct manager banks.
 * Keep the actual binding until the native base releases its last borrow. */
static gh_scene_status room_results_load(gh_game_services *s,const char *const paths[],
 size_t languages,unsigned bank,unsigned count,uint32_t *frontier)
{
 if(s->results_idd.pointer||s->b.id->pair[bank].bound||
    count>sizeof(s->results_entries)/sizeof(s->results_entries[0]))return GH_SCENE_ARGUMENT;
 gh_dvd_jobs *dvd=s->b.assets->dvd;
 size_t index=0;
 const unsigned language=(unsigned)s->b.work->language;
 const char *path=language<languages?paths[language]:paths[0];
 *frontier=0x2acfa8;
 gh_disc_error found=gh_disc_find(dvd->disc,path,&index);
 if(found==GH_DISC_NOT_FOUND){path=paths[0];found=gh_disc_find(dvd->disc,path,&index);}
 if(found)return GH_SCENE_CALLEE;
 gh_disc_entry entry;
 if(gh_disc_entry_at(dvd->disc,index,&entry)||entry.size>SIZE_MAX)return GH_SCENE_CALLEE;
 *frontier=0x200cb0;
 s->results_dvd_job=gh_dvd_read_alloc(dvd,path,&s->results_idd,s->b.assets->heap,0,0,0,0);
 if(!s->results_dvd_job)return GH_SCENE_CALLEE;
 *frontier=0x201160;
 while(gh_dvd_check(dvd,s->results_dvd_job)){
  if(gh_dvd_pump(dvd)!=GH_DVD_OK)return GH_SCENE_CALLEE;
 }
 if(dvd->failed_id==s->results_dvd_job)return GH_SCENE_CALLEE;
 const gh_bundle_entry image={.bytes=s->results_idd.pointer,.size=(size_t)entry.size};
 *frontier=0x2accf8;
 if(gh_id_set_data_002accf8(s->b.id,bank,&image))return GH_SCENE_CALLEE;
 s->results_pair_bound=1;s->results_bank=(uint8_t)bank;
 gh_id_base_clear_002a9df8(&s->results_base);
 int original;
 *frontier=0x2a9ea0;
 gh_id_error status=gh_id_base_initialize_002a9ea0(*s->b.runtime,&s->results_base,bank,0,
     room_results_random,&s->b.init->random,&original);
 if(status||original!=1){
  if(s->results_base.first_unported)*frontier=s->results_base.first_unported;
  return status==GH_ID_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
 }
 *frontier=0x2abbe8;
 if(gh_id_base_restart_anim(&s->results_base,room_results_random,&s->b.init->random))
  return GH_SCENE_CALLEE;
 *frontier=0x2aa410;
 for(unsigned i=0;i<count;++i){
  int fallback;
  if(gh_id_base_get_work_002aa410(*s->b.runtime,&s->results_base,(int)i,
       &s->results_entries[i],&fallback)||fallback)return GH_SCENE_CALLEE;
 }
 *frontier=0;
 return GH_SCENE_OK;
}

/* R022 Fin clears stage statistics and RoomSave after the ID work dies.
 * State 9 may have released the result screen already. */
static gh_scene_status room_all_clear_exit(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!frontier||!s->b.work||s->module.end_offset!=0x2f0)return GH_SCENE_ARGUMENT;
 uint8_t *work=(uint8_t *)s->b.work;
 w32(work+0x5d8,u32(work+0x5d8)&~0xf8040000u);
 w32(work+0x5e0,u32(work+0x5e0)&~0xfe200000u);
 gh_scene_status status=room_results_release(s,frontier);
 if(status)return status;
 if(gh_game_stage_clear_002bf8c8(&s->prepare,s->b.save,s->b.work->room)){
  *frontier=0x1f9b10;return GH_SCENE_CALLEE;
 }
 return GH_SCENE_OK;
}

static gh_scene_status room_all_clear_init(void *context,uint32_t *frontier)
{
 static const char *const paths[]={
  "id/idallclear.idd","id/local/US/idallclear_US.idd","id/local/EN/idallclear_EN.idd",
  "id/local/FR/idallclear_FR.idd","id/local/GE/idallclear_GE.idd","id/local/IT/idallclear_IT.idd",
  "id/local/SP/idallclear_SP.idd"
 };
 gh_game_services *s=context;
 if(!s||!frontier||!s->b.work||s->b.work->room!=0x22||!s->module.bound||
    s->module.init_offset!=0x1a0||!s->b.fade||!s->b.save.bytes||
    s->b.save.size<GH_CORE_SAVE_BYTES)return GH_SCENE_ARGUMENT;
 uint8_t *work=(uint8_t *)s->b.work;
 s->all_clear_wait=0;s->all_clear_tail_stage=0;
 gh_screen_fade_kill_003076e0(s->b.fade);
 if(!(u32(work+0x5e4)&0x40000u)){
  gh_scene_status status=room_results_load(s,paths,sizeof(paths)/sizeof(paths[0]),0x1a,26,frontier);
  if(status)return status;
  static const unsigned headings[]={1,2,3,4,5,22};
  for(unsigned i=0;i<sizeof(headings)/sizeof(headings[0]);++i)
   s->results_entries[headings[i]]->pos_x+=532.0f;
  const unsigned difficulty=gh_core_save_difficulty(s->b.save);
  if(difficulty==2){
   for(unsigned i=19;i<=21;++i)s->results_entries[i]->color_base=0x80262626u;
  }else if(!difficulty){
   s->results_entries[18]->color_base=0x80262626u;
   s->results_entries[19]->color_base=0x80262626u;
  }
  if(u32(work+0x594)&0x02000000u)w32(s->b.save.bytes+0x20,999999u);
  s->results_entries[17]->seed=u32(s->b.save.bytes+0x20);
  s->results_state=s->results_phase=0;
 }
 s->scenario_exit=(gh_scene_hook){GH_SCENE_HOOK_NATIVE,room_all_clear_exit,s};
 w32(work+0x5d8,u32(work+0x5d8)|0xf8044000u);
 w32(work+0x5e0,u32(work+0x5e0)|0xfe200000u);
 gh_scene_background_mode_0030e5c0(s->b.work,1,0,0,0);
 w32(work+0x5e4,u32(work+0x5e4)|0x40000u);
 *frontier=0;
 return GH_SCENE_OK;
}

/* Original R021 Init REL01A0 invokes 03E8 to prepare game-clear IDD. */
static gh_scene_status room_results_init(void *context,uint32_t *frontier)
{
 static const char *const paths[]={
  "id/idgameclear.idd","id/local/US/idgameclear_US.idd","id/local/EN/idgameclear_EN.idd",
  "id/local/FR/idgameclear_FR.idd","id/local/GE/idgameclear_GE.idd","id/local/IT/idgameclear_IT.idd",
  "id/local/SP/idgameclear_SP.idd"
 };
 gh_game_services *s=context;
 if(s->b.work->room!=0x21||s->module.init_offset!=0x1a0)return GH_SCENE_ARGUMENT;
 gh_scene_status status=room_results_load(s,paths,sizeof(paths)/sizeof(paths[0]),0x10,34,frontier);
 if(status)return status;
 for(unsigned i=1;i<=6;++i)s->results_entries[i]->pos_x=532.0f;
 const unsigned difficulty=gh_core_save_difficulty(s->b.save);
 if(difficulty==2){
  s->results_entries[30]->color_base=0x802e2e2eu;
  s->results_entries[31]->color_base=0x802e2e2eu;
  s->results_entries[32]->color_base=0x802e2e2eu;
 }else if(!difficulty){
  s->results_entries[32]->color_base=0x802e2e2eu;
  s->results_entries[33]->color_base=0x802e2e2eu;
 }
 uint8_t *work=(uint8_t *)s->b.work;
 if(u32(work+0x594)&0x02000000u)w32(s->b.save.bytes+0x20,999999u);
 s->results_entries[29]->seed=u32(s->b.save.bytes+0x20);
 /* REL0274 tests the persisted Results bit before setting it again.
  * Re-entry after the event starts the Save/Map branch at state 9. */
 s->results_state=(u32(work+0x5e4)&0x40000u)?9:0;
 s->results_phase=0;
 s->results_kills_skip_pending=0;
 s->results_count_skip_pending=0;
 if(s->results_state==9){
  if(!s->b.fade||!s->b.display)return GH_SCENE_ARGUMENT;
  const gh_screen_fade_context fade={s->b.display->screen_width,
   s->b.display->gs_y_origin,u32(work+0x564),u32(work+0x5e0)};
  if(gh_screen_fade_start_00307208(s->b.fade,&fade,0,10,0,0xff000000u,0xff000000u,0)){
   *frontier=0x307208;return GH_SCENE_UNSUPPORTED;
  }
 }
 s->scenario_exit=(gh_scene_hook){GH_SCENE_HOOK_NATIVE,room_results_release,s};
 w32(work+0x5d8,u32(work+0x5d8)|0xf8040000u);
 w32(work+0x5e0,u32(work+0x5e0)|0xfe200000u);
 w32(work+0x5e4,u32(work+0x5e4)|0x40000u);
 *frontier=0;
 return GH_SCENE_OK;
}

/* REL0BF8 counts stage HMS from the existing WorldTime+4 owner.
 * The nine 0x54-byte award records at REL2CF8 are identical. */
static void room_results_time_award(gh_game_services *s)
{
 const uint32_t minutes=s->results_entries[9]->seed+60*s->results_entries[10]->seed;
 const uint32_t payout=minutes<30?10000u:minutes<60?5000u:minutes<90?3000u:0;
 s->results_time_bonus=payout*s->results_clear_variant;

}

static void room_results_count_time(gh_game_services *s)
{
 const uint32_t seconds=s->prepare.global_0061a994/30;
 const uint32_t goal[]={seconds%60,seconds/60%60,seconds/3600};
 int completed=1;
 for(unsigned unit=0;unit<3;++unit){
  gh_id_entry *number=s->results_entries[8+unit];
  number->seed+=5;
  if(number->seed>goal[unit])number->seed=goal[unit];
  else if(goal[unit])completed=0;
 }
 if(completed){
  room_results_time_award(s);
  /* Only natural completion reaches REL D5C (addAllStageTime). */
  w32(s->b.save.bytes+0xbbc,u32(s->b.save.bytes+0xbbc)+s->prepare.global_0061a994);
  s->results_phase=3;
 }
}

static void room_results_slide_heading(gh_game_services *s,unsigned entry)
{
 gh_id_entry *heading=s->results_entries[entry];
 float origin;
 memcpy(&origin,heading->source+8,sizeof(origin));
 heading->pos_x-=80.0f;
 if(heading->pos_x<origin){
  heading->pos_x=origin;
  s->results_phase=2;
 }
}

static gh_scene_status room_results_effect(gh_game_services *s,unsigned program,uint32_t *frontier)
{
 const gh_r020_move_callbacks *callbacks=&s->b.title_callbacks;
 *frontier=0x2cb8a0;
 if(!callbacks->program_se||callbacks->program_se(callbacks->context,0,program,frontier))
  return GH_SCENE_UNSUPPORTED;
 return GH_SCENE_OK;
}

/* R022 REL1DA8, unlock notices. Prepare positions only after a
 * successful cue so retrying the sound cannot add another 50 pixels. */
static gh_scene_status room_all_clear_get(gh_game_services *s,uint32_t *frontier)
{
 const uint8_t *work=(const uint8_t *)s->b.work;
 const uint32_t clear=u32(work+0x588);
 const int first=(clear&0x80000000u)!=0,second=(clear&0x00200000u)!=0;
 if(first&&second){s->results_state=7;return GH_SCENE_OK;}
 if(!s->results_phase){
  gh_scene_status status=room_results_effect(s,0x161,frontier);
  if(status)return status;
  const unsigned difficulty=gh_core_save_difficulty(s->b.save);
  s->results_entries[24]->flags&=~0x08000000u;
  if(!difficulty||(difficulty==1&&!second)){
   gh_id_entry *line=s->results_entries[23];
   line->message=difficulty?0x1000:0x1001;
   if(difficulty&&!first){
    s->results_entries[25]->message=0x1001;
   }else{
    s->results_entries[25]->message=0x1002;
    line->pos_y+=50.0f;
   }
  }
  s->results_phase=1;
 }
 if(s->results_phase==1)room_results_slide_heading(s,22);
 else if(s->results_phase==2&&(u32(work+0x1a0)&0x10000000u)){
  gh_scene_status status=room_results_effect(s,0x15e,frontier);
  if(status)return status;
  s->results_phase=0;s->results_state=7;
 }
 return GH_SCENE_OK;
}

/* R022 REL1CD8 uses the save cursor directly with point 1, without
 * the travel map. Completion remains owned by the original menu. */
static gh_scene_status room_all_clear_save(gh_game_services *s,int *done,uint32_t *frontier)
{
 uint8_t *work=(uint8_t *)s->b.work;
 *done=1;
 if((u32(work+0x594)&0x800u)||(u32(work+0x598)&0x80000040u)||
    (u32(work+0x584)&2u))return GH_SCENE_OK;
 if(!s->results_phase){
  if(!s->b.save_cursor||
     gh_scene_cursor_open_save_002bf1a0(s->b.save_cursor,s->b.work,1)!=GH_AUX_OK){
   *frontier=0x2bf1a0;return GH_SCENE_CALLEE;
  }
  s->results_phase=1;
 }
 if(s->results_phase==1&&(u32(work+0x5e8)&0x40000000u)){
  *done=0;return GH_SCENE_OK;
 }
 w32(work+0x584,u32(work+0x584)&~2u);
 s->results_phase=0;
 return GH_SCENE_OK;
}

/* REL2228 advances by the largest increment that remains strictly
 * below the target, then plays the count sound before testing completion. */
static gh_scene_status room_results_tally_award(gh_game_services *s,unsigned entry,uint32_t award,
    int fine,unsigned next_phase,uint32_t *frontier)
{
 gh_id_entry *number=s->results_entries[entry];
 static const unsigned steps[]={100000,10000,1000,100,10};
 unsigned increment=1;
 for(unsigned i=0;i<sizeof(steps)/sizeof(steps[0]);++i){
  if(number->seed+steps[i]<award){increment=steps[i];break;}
 }
 const gh_scene_status status=room_results_effect(s,0x165,frontier);
 if(status)return status;
 number->seed+=increment;
 if(number->seed>award){
  number->seed=fine?0u-award:award;
  s->results_phase=(uint16_t)next_phase;
 }
 return GH_SCENE_OK;
}

static gh_scene_status room_results_count_continue_or_npc(gh_game_services *s,uint32_t *frontier)
{
 const int npc=s->results_state==3;
 const unsigned count_entry=npc?14:12;
 const unsigned award_entry=count_entry-1;
 const uint8_t *work=(const uint8_t *)s->b.work;
 if(!gh_game_stage_route(work[0x5b7])){
  *frontier=npc?0x19a8:0x16b4;
  s->frontier_module_code=1;
  return GH_SCENE_UNSUPPORTED;
 }
 uint32_t *award=npc?&s->results_npc_fine:&s->results_continue_bonus;
 if (s->results_count_skip_pending) {
   if (s->results_count_skip_pending != s->results_state + 1u)
     return GH_SCENE_ARGUMENT;
   goto confirm_count;
 }
 switch(s->results_phase){
 case 0:{
  const gh_scene_status status=room_results_effect(s,0x161,frontier);
  if(status)return status;
  s->results_entries[count_entry]->seed=0;
  s->results_entries[award_entry]->seed=0;
  s->results_phase=1;
 }
 /* fall through as the original jump-table leaf does */
 case 1:room_results_slide_heading(s,s->results_state);break;
 case 2:{
  uint16_t raw;
  memcpy(&raw,s->b.save.bytes+(npc?0x96:0x12),sizeof(raw));
  const int32_t count=npc?(int16_t)raw:raw;
  if(count<0)return GH_SCENE_ARGUMENT;
  gh_id_entry *number=s->results_entries[count_entry];
  number->seed+=5;
  if(number->seed<=(uint32_t)count)break;
  number->seed=(uint32_t)count;
  *award=npc?(uint32_t)count*3000u:
     count<=0?50000u:count<=3?30000u:count<=9?10000u:count<=15?5000u:0u;
  s->results_phase=3;
  break;
 }
 case 3: {
   const gh_scene_status status = room_results_tally_award(s, award_entry, *award, npc, 4, frontier);
   if (status)
     return status;
   break;
 }
 case 4:++s->results_state;s->results_phase=0;break;
 default:return GH_SCENE_ARGUMENT;
 }
 /*REL16B4/19A8 tests Cross AFTER the ordinary phase prefix. Once
  * phase4 was reached naturally, it does not replay the confirm cue. */
 if (!(u32(work + 0x1a0) & 0x10000000u) || !s->results_phase || s->results_phase >= 4)
   return GH_SCENE_OK;
 s->results_count_skip_pending = (uint8_t)(s->results_state + 1u);
confirm_count:
  {
    uint16_t raw;
    memcpy(&raw, s->b.save.bytes + (npc ? 0x96 : 0x12), sizeof(raw));
    const int32_t count = npc ? (int16_t)raw : raw;
    if (count < 0)
      return GH_SCENE_ARGUMENT;
    const gh_scene_status status = room_results_effect(s, 0x15e, frontier);
    if (status)
      return status;
    /*Original1708/19F8 restores the heading's authored X, then writes
   * the complete count and the exact original2CF8 award row. */
    gh_id_entry *heading = s->results_entries[s->results_state];
    memcpy(&heading->pos_x, heading->source + 8, sizeof(heading->pos_x));
    s->results_entries[count_entry]->seed = (uint32_t)count;
    *award = npc           ? (uint32_t)count * 3000u
             : count <= 0  ? 50000u
             : count <= 3  ? 30000u
             : count <= 9  ? 10000u
             : count <= 15 ? 5000u
                           : 0u;
    s->results_entries[award_entry]->seed = npc ? 0u - *award : *award;
    s->results_phase = 0;
    ++s->results_state;
    s->results_count_skip_pending = 0;
  }
  return GH_SCENE_OK;
}

static gh_scene_status room_results_tally_kills(gh_game_services *s,uint32_t *frontier)
{
 static const unsigned tiers[]={1,2,3,5};
 static const unsigned prices[]={100,150,200,300};
 if(s->results_kills_skip_pending){
  if(s->results_state!=4)return GH_SCENE_ARGUMENT;
  goto confirm_kills;
 }
 switch(s->results_phase){
 case 0:{
  const gh_scene_status status=room_results_effect(s,0x161,frontier);
  if(status)return status;
  for(unsigned i=16;i<=20;++i)s->results_entries[i]->seed=0;
  for(unsigned i=0;i<4;++i)
   s->results_entries[25+i]->seed=prices[i]*s->results_clear_variant;
  s->results_kill_bonus=0;
  s->results_phase=1;
 }
 /* fall through as the original jump-table leaf does */
 case 1:room_results_slide_heading(s,4);break;
 case 2:{
  int complete=1;
  uint32_t bonus=0;
  for(unsigned i=0;i<4;++i){
   int16_t count;
   memcpy(&count,s->b.save.bytes+0x8c+2*(tiers[i]-1),sizeof(count));
   if(count<0)return GH_SCENE_ARGUMENT;
   gh_id_entry *number=s->results_entries[16+i];
   number->seed+=5;
   if(number->seed>(uint32_t)count)number->seed=(uint32_t)count;
   complete&=number->seed==(uint32_t)count;
   bonus+=(uint32_t)count*prices[i]*s->results_clear_variant;
  }
  if(complete){s->results_kill_bonus=bonus;s->results_phase=3;}
  break;
 }
 case 3: {
   const gh_scene_status status = room_results_tally_award(s, 20, s->results_kill_bonus, 0, 4, frontier);
   if (status)
     return status;
   break;
 }
 case 4:++s->results_state;s->results_phase=0;break;
 default:return GH_SCENE_ARGUMENT;
 }
 /*REL1298 performs the Cross branch after the ordinary phase. */
 if (!(u32((const uint8_t *)s->b.work + 0x1a0) & 0x10000000u) || !s->results_phase || s->results_phase >= 4)
   return GH_SCENE_OK;
 s->results_kills_skip_pending = 1;
confirm_kills:
  {
    uint32_t counts[4], bonus = 0;
    for (unsigned i = 0; i < 4; i++) {
      int16_t raw;
      memcpy(&raw, s->b.save.bytes + 0x8c + 2 * (tiers[i] - 1), sizeof(raw));
      if (raw < 0)
        return GH_SCENE_ARGUMENT;
      counts[i] = (uint32_t)raw;
      bonus += counts[i] * prices[i] * s->results_clear_variant;
    }
    const gh_scene_status status = room_results_effect(s, 0x15e, frontier);
    if (status)
      return status;
    gh_id_entry *heading = s->results_entries[4];
    memcpy(&heading->pos_x, heading->source + 8, sizeof(heading->pos_x));
    for (unsigned i = 0; i < 4; i++)
      s->results_entries[16 + i]->seed = counts[i];
    s->results_kill_bonus = bonus;
    s->results_entries[20]->seed = bonus;
    s->results_phase = 0;
    ++s->results_state;
    s->results_kills_skip_pending = 0;
  }
  return GH_SCENE_OK;
}

/* REL09E4 slides the original TOTAL row and 0AD0 calls
 * cCoreSave::addGold(amount,1) only on the phase-three Cross edge. */
static gh_scene_status room_results_total(gh_game_services *s,uint32_t *frontier)
{
 const uint8_t *work=(const uint8_t *)s->b.work;
 const int confirm=(u32(work+0x1a0)&0x10000000u)!=0;
 switch(s->results_phase){
 case 0:{
  const gh_scene_status status=room_results_effect(s,0x161,frontier);
  if(status)return status;
  s->results_entries[15]->seed=0;
  s->results_phase=1;
 }
 /* fall through as the original jump-table leaf does */
 case 1:{
  const int32_t total=(int32_t)(s->results_continue_bonus+s->results_kill_bonus-s->results_npc_fine);
  s->results_total_bonus=total<0?0u:total>999999?999999u:(uint32_t)total;
  room_results_slide_heading(s,5);
  if(confirm){
   const gh_scene_status status=room_results_effect(s,0x15e,frontier);
   if(status)return status;
   gh_id_entry *heading=s->results_entries[5];
   memcpy(&heading->pos_x,heading->source+8,sizeof(heading->pos_x));
   s->results_phase=2;
  }
  break;
 }
 case 2:return room_results_tally_award(s,15,s->results_total_bonus,0,3,frontier);
 case 3:{
  if(!confirm)break;
  const gh_scene_status status=room_results_effect(s,0x15e,frontier);
  if(status)return status;
  uint8_t *save=s->b.save.bytes;
  s->results_entries[15]->seed=s->results_total_bonus;
  const uint32_t count=u32(save+0x24);
  if(count<16)w32(save+0x28+count*4,s->results_total_bonus);
  w32(save+0x24,0);
  const int32_t sum=(int32_t)(u32(save+0x20)+s->results_total_bonus);
  const uint32_t gold=(u32(work+0x594)&0x02000000u)||sum>999999?999999u:sum<0?0u:(uint32_t)sum;
  w32(save+0x20,gold);
  s->results_entries[29]->seed=gold;
  s->results_phase=4;
  break;
 }
 case 4:++s->results_state;s->results_phase=0;break;
 default:return GH_SCENE_ARGUMENT;
 }
 return GH_SCENE_OK;
}

static gh_scene_status room_results_open_save(gh_game_services *s,uint32_t *frontier)
{
 const uint8_t *work=(const uint8_t *)s->b.work;
 const uint32_t unlocked=u32(s->b.save.bytes+0xa4);
 unsigned stage=1;
 while(stage<9&&((u32(work+0x59c)&0x80000u)||(unlocked&(1u<<stage))))++stage;
 /* REL1C40 takes the last contiguous cleared stage. REL1FB0 reserves
  * its destination's pose, then points the card at the interlude room. */
 *frontier=0x1fb0;s->frontier_module_code=1;
 const gh_stage_route *route=gh_game_stage_route(stage-1);
 if(!route||(route->intro_event&&!s->b.event_reserve)||!s->b.children||!*s->b.children)
  return GH_SCENE_UNSUPPORTED;
 const uint16_t destination=route->destination;
 gh_game_assets *assets=s->b.assets;
 *frontier=0x2008b8;s->frontier_module_code=0;
 if(gh_game_door_set_casino_jump_point_002008b8(&s->door,assets->room_jump.pointer,
     assets->room_jump_size,destination,0))return GH_SCENE_CALLEE;
 /* REL 1FF0..2010 only redirects stages 2..7. Both R802 and R806
  * keep the pose and room from 2008B8, with no event reservation. */
 if(route->intro_event){
  gh_event_reserve_work reserve={.flags=3,.mode=route->intro_event,.destination_room=destination};
  memcpy(reserve.position,s->door.backup,12);
  memcpy(&reserve.yaw,s->door.backup+12,4);
  *s->b.event_reserve=reserve;
  s->door.backup[16]=route->interlude_room;
  s->door.backup[17]=0;
 }
 const gh_save_map_bindings map={.work=s->b.work,.player=&s->title_player,
  .map_room=destination,.target_room=route->intro_event?route->interlude_room:destination};
 int started=0;
 *frontier=0x160020;
 /* REL 071C selects the short menu only for the final arena. */
 if(gh_game_children_save_map_open_variant_00160020(*s->b.children,&map,destination==0x806?2:1,&started,frontier))
  return GH_SCENE_CALLEE;
 s->results_state=10;
 return GH_SCENE_OK;
}

static gh_scene_status room_results_finish_save(gh_game_services *s,uint32_t *frontier)
{
 if(!s->results_save_target){
  /* REL0794 resolves the separate casino entry table for this menu choice. */
  *frontier=0x0794;s->frontier_module_code=1;return GH_SCENE_UNSUPPORTED;
 }
 if(!s->b.begin_event_room_jump)return GH_SCENE_ARGUMENT;
 const uint16_t room=(uint16_t)(s->door.backup[16]|(uint16_t)s->door.backup[17]<<8);
 const gh_game_assets *assets=s->b.assets;
 float position[3],yaw;
 *frontier=0x2be998;s->frontier_module_code=0;
 if(gh_game_room_jump_set_next_pose_002be998(s->b.work,assets->room_jump.pointer,
    assets->room_jump_size,room,0,position,&yaw))return GH_SCENE_CALLEE;
 *frontier=0x2c4548;
 if(s->b.begin_event_room_jump(s->b.event_room_context,room,position,yaw,0,0,1,frontier))
  return GH_SCENE_CALLEE;
 uint8_t *work=(uint8_t *)s->b.work;
 w32(work+0x5e4,u32(work+0x5e4)&~0x40000u);
 *frontier=0;
 return GH_SCENE_OK;
}

/* R021 REL D98..EC0. A confirm during the heading or count fills in
 * the final time. Preserve a pending sound without advancing the count twice. */
static gh_scene_status room_results_confirm_time(gh_game_services *s, uint32_t *frontier)
{
  const uint8_t *work = (const uint8_t *)s->b.work;
  if (s->results_count_skip_pending != 2) {
    if (s->results_state != 1 || !s->results_phase || s->results_phase >= 4 ||
        !(u32(work + 0x1a0) & 0x10000000u))
      return GH_SCENE_OK;
    s->results_count_skip_pending = 2;
  }
  const gh_scene_status status = room_results_effect(s, 0x15e, frontier);
  if (status)
    return status;
  const uint32_t seconds = s->prepare.global_0061a994 / 30;
  s->results_entries[8]->seed = seconds % 60;
  s->results_entries[9]->seed = seconds / 60 % 60;
  s->results_entries[10]->seed = seconds / 3600;
  room_results_time_award(s);
  s->results_entries[15]->seed = s->results_time_bonus;
  gh_id_entry *heading = s->results_entries[1];
  memcpy(&heading->pos_x, heading->source + 8, sizeof(heading->pos_x));
  s->results_count_skip_pending = 0;
  s->results_phase = 0;
  s->results_state = 2;
  return GH_SCENE_OK;
}

static gh_scene_status room_results_move(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 const gh_r020_move_callbacks *callbacks=&s->b.title_callbacks;
 if(!s->b.screen_state_5cae40||
    (s->results_state<8&&!s->results_base.initialized)){
  *frontier=0x02e8;s->frontier_module_code=1;return GH_SCENE_UNSUPPORTED;
 }
 if(s->results_state==0){
  uint16_t clears;
  memcpy(&clears,s->b.save.bytes+0x10,sizeof(clears));
  const uint8_t *work=(const uint8_t *)s->b.work;
  if(!clears&&(u32(work+0x59c)&0x40000u))clears=1;
  s->results_clear_variant=clears?2:1;
  s->results_state=1;
 }else if(s->results_state==1&&s->results_count_skip_pending==2){
  const gh_scene_status status=room_results_confirm_time(s,frontier);
  if(status)return status;
 }else if(s->results_state==1&&s->results_phase<2){
  if(s->results_phase==0){
   *frontier=0x2cb8a0;
   if(!callbacks->program_se||callbacks->program_se(callbacks->context,0,0x161,frontier))
    return GH_SCENE_UNSUPPORTED;
   for(unsigned i=7;i<=10;++i)s->results_entries[i]->seed=0;
   s->results_phase=1;
  }
  room_results_slide_heading(s,1);
  const gh_scene_status status=room_results_confirm_time(s,frontier);
  if(status)return status;
 }else if(s->results_state==1){
  const uint8_t *work=(const uint8_t *)s->b.work;
  if(!gh_game_stage_route(work[0x5b7])){
   *frontier=0x0cec;s->frontier_module_code=1;return GH_SCENE_UNSUPPORTED;
  }
  switch(s->results_phase){
  case 2:room_results_count_time(s);break;
  case 3:++s->results_phase;break;
  case 4:++s->results_state;s->results_phase=0;break;
  default:*frontier=0x0b38;s->frontier_module_code=1;return GH_SCENE_UNSUPPORTED;
  }
  const gh_scene_status status=room_results_confirm_time(s,frontier);
  if(status)return status;
 }else if(s->results_state==2||s->results_state==3){
  const gh_scene_status status=room_results_count_continue_or_npc(s,frontier);
  if(status)return status;
 }else if(s->results_state==4){
  const gh_scene_status status=room_results_tally_kills(s,frontier);
  if(status)return status;
 }else if(s->results_state==5){
  const gh_scene_status status=room_results_total(s,frontier);
  if(status)return status;
 }else if(s->results_state==6){
  ++s->results_state;
 }else if(s->results_state==7){
  const uint8_t *work=(const uint8_t *)s->b.work;
  if(!s->b.fade||!s->b.display)return GH_SCENE_ARGUMENT;
  const gh_screen_fade_context fade={s->b.display->screen_width,
   s->b.display->gs_y_origin,u32(work+0x564),u32(work+0x5e0)};
  if(gh_screen_fade_start_00307208(s->b.fade,&fade,0,10,0,0,0xff000000u,15)){
   *frontier=0x307208;return GH_SCENE_UNSUPPORTED;
  }
  ++s->results_state;
 }else if(s->results_state==8&&(gh_screen_fade_status_00307718(s->b.fade)&4u)){
  const uint8_t *work=(const uint8_t *)s->b.work;
  uint8_t *save=s->b.save.bytes;
  /* REL06A4 resets per-stage data before releasing the results ID Base.
   * REL1D10 then records the cumulative clear mask via 1FBF90. */
  if(!s->results_phase){
   if(gh_game_stage_clear_002bf8c8(&s->prepare,s->b.save,s->b.work->room)){
    *frontier=0x2bf8c8;return GH_SCENE_UNSUPPORTED;
   }
   gh_room_state_forget_page(&s->room_state);
   w32(save+0xb8c,u32(save+0xb8c)|1u);
   s->results_phase=1;
  }
  const gh_scene_status status=room_results_release(s,frontier);
  if(status)return status;
  const unsigned cleared=work[0x5b7];
  const gh_stage_route *route=gh_game_stage_route(cleared);
  if(!route){
   *frontier=0x1d10;s->frontier_module_code=1;return GH_SCENE_UNSUPPORTED;
  }
  w32(save+0xa4,gh_game_stage_clear_mask_001fbf90(cleared));
  /* REL 1D54..1F88 enters state 9 directly for clears 7 and 8. */
  if(!route->outro_event){
   s->results_state=9;*frontier=0;return GH_SCENE_OK;
  }
  /* REL1D78..1EAC reserve the selected outro and request R002.
   * REL2A68 reads bit 3, clear in the newly authored flags, so force is 1. */
  *frontier=0x1d78;
  if(!s->b.event_reserve||!s->b.begin_event_room_jump)return GH_SCENE_UNSUPPORTED;
  *s->b.event_reserve=(gh_event_reserve_work){.flags=3,.mode=route->outro_event,.destination_room=0x21};
  if(s->b.work->room!=2){
   const float zero[3]={0};
   *frontier=0x2c4548;
   if(s->b.begin_event_room_jump(s->b.event_room_context,2,zero,0,0,0,1,frontier))
    return GH_SCENE_CALLEE;
  }
  *s->b.screen_state_5cae40=15;
  *frontier=0;
  return GH_SCENE_OK;
 }else if(s->results_state==9){
  const gh_scene_status status=room_results_open_save(s,frontier);
  if(status)return status;
 }else if(s->results_state==10){
  const uint8_t *manager;
  size_t bytes;
  *frontier=0x0760;s->frontier_module_code=1;
  if(gh_game_children_manager_view(*s->b.children,&manager,&bytes)||bytes<0x866)
   return GH_SCENE_ARGUMENT;
  if(u32(manager+0x48)==UINT32_MAX){
   s->results_save_target=(uint16_t)(manager[0x864]|(uint16_t)manager[0x865]<<8);
   s->results_state=11;
  }
 }else if(s->results_state==11){
  const gh_scene_status status=room_results_finish_save(s,frontier);
  if(status)return status;
 }
 *s->b.screen_state_5cae40=15;
 gh_id_frontier detail={0};
 gh_id_error id=gh_id_jobs_move(&s->results_base,NULL,NULL,&detail);
 if(id){*frontier=detail.address?detail.address:0x2aaa40;return GH_SCENE_UNSUPPORTED;}
 gh_id_draw_job jobs[80];
 size_t count;
 id=gh_id_jobs_collect_visible(&s->results_base,jobs,80,&count,&detail);
 if(id){*frontier=detail.address?detail.address:0x2aac28;return GH_SCENE_UNSUPPORTED;}
 for(size_t i=0;i<count;++i){
  *frontier=jobs[i].consumer_address;
  if(!callbacks->draw_entry||callbacks->draw_entry(callbacks->context,&s->results_base,&jobs[i],frontier))
   return GH_SCENE_UNSUPPORTED;
 }
 *frontier=0;
 return GH_SCENE_OK;
}

/* R104, R202 and R400 PreInit at REL01A0 request one skipped EMS bind for
 * the intro route. The other paths leave the reset byte untouched. */
/* R022 REL05D8 and its original statistics leaves. R021 awards stay separate. */
static uint16_t room_all_clear_half(const uint8_t *p)
{uint16_t n;memcpy(&n,p,2);return n;}

static void room_all_clear_hms(uint32_t ticks,uint32_t values[3])
{values[0]=ticks/30%60;values[1]=ticks/1800%60;values[2]=ticks/108000;}

static uint16_t room_all_clear_average(gh_game_services *s)
{
 const uint8_t *save=s->b.save.bytes;
 const uint32_t a=room_all_clear_half(save+0xbac),b=room_all_clear_half(save+0xbae);
 const uint32_t c=room_all_clear_half(save+0xbb0),d=room_all_clear_half(save+0xbb4);
 const uint16_t count=(uint16_t)(a+b+c+d);
 /* REL0F94..1008 has these exact binary32 boundaries, then fptoui.
  * Its zero/zero NaN converts to0; positive/zero Infinity toFFFFFFFF. */
 volatile float two=(float)b+(float)b,three=(float)c*3.0f,five=(float)d*5.0f;
 volatile float sum=(float)a+two;sum=sum+three;sum=sum+five;
 if(!count)return sum>0?UINT16_MAX:0;
 volatile float average=sum/(float)count;average=average*10.0f;
 return (uint16_t)(uint32_t)average;
}

static void room_all_clear_final_count(gh_game_services *s,unsigned state)
{
 const uint8_t *save=s->b.save.bytes;
 if(state==1){uint32_t value[3];room_all_clear_hms(u32(save+0xbbc),value);
  for(unsigned i=0;i<3;i++)s->results_entries[6+i]->seed=value[i];
 }else if(state==2)s->results_entries[9]->seed=room_all_clear_half(save+0xbb8);
 else if(state==3)s->results_entries[10]->seed=room_all_clear_half(save+0xbb6);
 else if(state==4){static const unsigned offsets[]={0xbac,0xbae,0xbb0,0xbb4};
  for(unsigned i=0;i<4;i++)s->results_entries[12+i]->seed=room_all_clear_half(save+offsets[i]);
  s->results_entries[11]->seed=room_all_clear_average(s);
 }
 gh_id_entry *heading=s->results_entries[state];memcpy(&heading->pos_x,heading->source+8,4);
}

static gh_scene_status room_all_clear_count(gh_game_services *s,unsigned state,uint32_t *frontier)
{
 if(s->results_phase==0){
  if(state==1)for(unsigned i=6;i<=8;i++)s->results_entries[i]->seed=0;
  else if(state==2||state==3)s->results_entries[state+7]->seed=0;
  else for(unsigned i=11;i<=15;i++)s->results_entries[i]->seed=0;
  const gh_scene_status e=room_results_effect(s,0x161,frontier);if(e)return e;
  s->results_phase=1;
 }
 switch(s->results_phase){
 case 1:room_results_slide_heading(s,state);break;
 case 2:
  if(state==1){
   uint32_t values[3];room_all_clear_hms(s->b.init->world_time,values);
   for(unsigned i=0;i<3;i++){
    gh_id_entry *number=s->results_entries[6+i];number->seed++;
    if(number->seed>values[i]){number->seed=values[i];values[i]=0;}
   }
   if(!(values[0]|values[1]|values[2]))s->results_phase=3;
  }else if(state==2||state==3){
   const uint32_t target=room_all_clear_half(s->b.save.bytes+(state==2?0xbb8:0xbb6));
   gh_id_entry *number=s->results_entries[state+7];number->seed+=state==2?5:2;
   if(number->seed>target){number->seed=target;s->results_phase=3;}
  }else{
   static const unsigned offsets[]={0xbac,0xbae,0xbb0,0xbb4};int complete=1;
   for(unsigned i=0;i<4;i++){
    const uint32_t target=room_all_clear_half(s->b.save.bytes+offsets[i]);
    gh_id_entry *number=s->results_entries[12+i];number->seed+=5;
    if(number->seed>target)number->seed=target;
    complete&=number->seed==target;
   }
   if(complete)s->results_phase=3;
  }
  break;
 case 3:
  if(state==4){gh_id_entry *number=s->results_entries[11];const uint16_t target=room_all_clear_average(s);
   number->seed++;if(number->seed>target){number->seed=target;s->results_phase=4;}
  }else s->results_phase=4;
  break;
 case 4:++s->results_state;s->results_phase=0;break;
 default:break; /* original unsigned jump-table default */
 }
 return GH_SCENE_OK;
}

static gh_scene_status room_all_clear_step(gh_game_services *s,uint32_t *frontier)
{
 switch(s->results_state){
 case 0:
  w32(s->b.save.bytes+0xbbc,u32(s->b.save.bytes+0xbbc)+s->prepare.global_0061a994);
  s->results_state=1;break;
 case 1:case 2:case 3:case 4:return room_all_clear_count(s,s->results_state,frontier);
 case 5:
  if(!s->results_phase){const gh_scene_status e=room_results_effect(s,0x161,frontier);if(e)return e;s->results_phase=1;}
  if(s->results_phase==1)room_results_slide_heading(s,5);
  else if(s->results_phase==2)++s->results_phase;
  else if(s->results_phase==3){
   if(u32((const uint8_t*)s->b.work+0x1a0)&0x10000000u){const gh_scene_status e=room_results_effect(s,0x15e,frontier);if(e)return e;++s->results_phase;}
  }else if(s->results_phase==4){++s->results_state;s->results_phase=0;}
  break;
 case 6:return room_all_clear_get(s,frontier);
 case 7:{
  if(!s->b.fade||!s->b.display)return GH_SCENE_ARGUMENT;
  const uint8_t *work=(const uint8_t*)s->b.work;
  const gh_screen_fade_context fade={s->b.display->screen_width,s->b.display->gs_y_origin,u32(work+0x564),u32(work+0x5e0)};
  if(gh_screen_fade_start_00307208(s->b.fade,&fade,0,10,0,0,0xff000000u,15)){*frontier=0x307208;return GH_SCENE_UNSUPPORTED;}
  s->results_state=9;break;
 }
 case 8:{
  s->all_clear_wait--;
  if(!s->b.fade)return GH_SCENE_ARGUMENT;
  if((gh_screen_fade_status_00307718(s->b.fade)&4u)&&(int32_t)s->all_clear_wait<0){
   uint8_t *work=(uint8_t*)s->b.work;w32(work+0x584,u32(work+0x584)|0x8000u);w32(work+0x5e4,u32(work+0x5e4)&~0x40000u);
  }
  break;
 }
 case 9:
  if(!s->b.fade)return GH_SCENE_ARGUMENT;
  if(gh_screen_fade_status_00307718(s->b.fade)&4u){
   const gh_scene_status e=room_results_release(s,frontier);if(e)return e;
   uint8_t *save=s->b.save.bytes,*work=(uint8_t*)s->b.work;
   uint16_t clears=room_all_clear_half(save+0x10);if(!clears&&(u32(work+0x59c)&0x40000u))clears=1;
   clears=(uint16_t)(clears+1);if(clears>99)clears=99;memcpy(save+0x10,&clears,2);
   uint32_t flags=u32(work+0x588)|0x80000000u;
   if(save[0x157])flags|=0x20000000u;
   if(save[0x1f]==1)flags|=0x00200000u;
   if(save[0x1f]==2)flags|=0x10000000u;
   if(clears>=99)flags|=0xbf600000u;
   w32(work+0x588,flags);s->results_state=10;
  }
  break;
 case 10:{
  int done=0;const gh_scene_status e=room_all_clear_save(s,&done,frontier);if(e)return e;
  if(done){gh_scene_background_mode_0030e5c0(s->b.work,1,0,0,0);s->results_state=11;}
  break;
 }
 case 11:
  *frontier=0x2d1498;s->frontier_module_code=0;
  if(!s->b.bgm_requests)return GH_SCENE_UNSUPPORTED;
  if(gh_bgm_requests_battle_pause_002d1498(s->b.bgm_requests,15)){*frontier=gh_bgm_requests_frontier(s->b.bgm_requests);return GH_SCENE_UNSUPPORTED;}
  s->all_clear_wait=15;s->results_state=8;break;
 default:break;
 }
 return GH_SCENE_OK;
}

static gh_scene_status room_all_clear_move(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!frontier||!s->b.work||!s->b.save.bytes||s->b.save.size<GH_CORE_SAVE_BYTES||!s->b.init||!s->b.screen_state_5cae40)return GH_SCENE_ARGUMENT;
 if(s->results_state<7&&(!s->results_base.initialized||!s->results_entries[25])){*frontier=0x5d8;s->frontier_module_code=1;return GH_SCENE_UNSUPPORTED;}
 if(!s->all_clear_tail_stage){
  s->all_clear_origin_state=s->results_state;
  const gh_scene_status e=room_all_clear_step(s,frontier);if(e)return e;
  s->all_clear_tail_stage=1;
 }
 if(s->all_clear_tail_stage==1){
  const unsigned state=s->all_clear_origin_state;
  if(state>=1&&state<=4&&s->results_phase&&s->results_phase!=4&&
     (u32((const uint8_t*)s->b.work+0x1a0)&0x10000000u)){
   const gh_scene_status e=room_results_effect(s,0x15e,frontier);if(e)return e;
   room_all_clear_final_count(s,state);s->results_phase=0;++s->results_state;
  }
  s->all_clear_tail_stage=2;
 }
 *s->b.screen_state_5cae40=15;s->frontier_module_code=0;
 gh_id_frontier detail={0};
 if(s->all_clear_tail_stage==2){
  if(gh_id_jobs_move(&s->results_base,NULL,NULL,&detail)){*frontier=detail.address?detail.address:0x2aaa40;return GH_SCENE_UNSUPPORTED;}
  s->all_clear_tail_stage=3;
 }
 if(s->all_clear_tail_stage==3){
  if(gh_id_jobs_collect_visible(&s->results_base,s->all_clear_draws,80,&s->all_clear_draw_count,&detail)){*frontier=detail.address?detail.address:0x2aac28;return GH_SCENE_UNSUPPORTED;}
  s->all_clear_draw_next=0;s->all_clear_tail_stage=4;
 }
 const gh_r020_move_callbacks *callbacks=&s->b.title_callbacks;
 while(s->all_clear_draw_next<s->all_clear_draw_count){
  const gh_id_draw_job *job=s->all_clear_draws+s->all_clear_draw_next;*frontier=job->consumer_address;
  if(!callbacks->draw_entry||callbacks->draw_entry(callbacks->context,&s->results_base,job,frontier))return GH_SCENE_UNSUPPORTED;
  ++s->all_clear_draw_next;
 }
 s->all_clear_tail_stage=0;*frontier=0;return GH_SCENE_OK;
}

static gh_scene_status room_boss_preinit(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!frontier||!s->module.bound||(s->module.room!=0x104&&s->module.room!=0x202&&s->module.room!=0x400)||
    !s->room_state.active||s->room_state.size<8||!s->b.em_set_first_byte)
  return GH_SCENE_ARGUMENT;
 *frontier=0;
 if(!(u32((const uint8_t *)s->b.work+0x590)&0x200000u)&&
    !(u32(s->room_state.active+4)&0x80000000u))
  *s->b.em_set_first_byte=1;
 return GH_SCENE_OK;
}

static gh_scene_status room_r100_preinit(void*p,uint32_t*frontier){
 gh_game_services*s=p;if(frontier)*frontier=0;
 return gh_r100_preinit_000001a0(s->b.work,&s->room_state,s->b.em_set_first_byte);
}
static gh_scene_status room_r100_move(void*p,uint32_t*frontier){
 (void)p;if(frontier)*frontier=0;return gh_r100_move_00000740();
}
static gh_r100_init_status room_r100_om_view(void*p,uint32_t handle,gh_r100_om_view*out,uint32_t*frontier){
 /* SearchOM walks the shared object vector. Resolve the actual actor,
  * including event and effect children, before the caller filters by ID. */
 gh_title_player_view v;
 const gh_game_services_status status=gh_game_services_actor_view(p,handle,&v);
 if(status){
  if(frontier)*frontier=0x14fd98;
  return status==GH_SERVICES_FRONTIER?GH_R100_INIT_UNSUPPORTED:GH_R100_INIT_CALLEE;
 }
 *out=(gh_r100_om_view){v.bytes,v.size,v.bytes};return GH_R100_INIT_OK;
}
static gh_player_init_status player_model_initialize(void*p,gh_game_title_player*player,gh_boot_work*work,
 const gh_bundle_entry*geometry,const gh_bundle_entry*texture,uint32_t mode,int*original,uint32_t*frontier){
 gh_game_services*s=p;
 if(player!=&s->title_player||work!=s->b.work)return GH_PLAYER_INIT_ARGUMENT;
 gh_actor_model_status bind=gh_actor_model_bind_packet_inputs(&s->player_model,s->b.assets->heap,s->world_light.scalar+4);
 if(bind)return GH_PLAYER_INIT_CALLEE;
 gh_actor_model_status e=gh_actor_model_initialize_00149738(&s->player_model,&player->view,work,&s->pools,geometry,texture,0,mode,GH_STATIC_BINARY32_REFERENCE,original);
 if(frontier)*frontier=s->player_model.frontier;
 return !e?GH_PLAYER_INIT_OK:e==GH_ACTOR_MODEL_UNSUPPORTED?GH_PLAYER_INIT_UNSUPPORTED:GH_PLAYER_INIT_CALLEE;
}
static gh_title_player_status player_child_initialize(void*p,gh_game_player_child*child,int*original,uint32_t*frontier){
 gh_game_services*s=p;
 if(child!=&s->player_child)return GH_PLAYER_ARGUMENT;
 /* Original default packet heap and 604704 are the same owners used by
  * the parent model and world light, borrowed through construction. */
 gh_actor_model_status bind=gh_actor_model_bind_packet_inputs(&child->model,s->b.assets->heap,s->world_light.scalar+4);
 if(bind)return GH_PLAYER_BOUNDS;
 gh_title_player_status e;
 if(!s->child_tail.complete)e=gh_game_player_child_initialize_00100378(child,original);
 else e=GH_PLAYER_UNSUPPORTED;
 if((e==GH_PLAYER_UNSUPPORTED&&child->frontier==0x100420)||s->child_tail.complete){
  if(!s->b.player_shared_vector){if(frontier)*frontier=0x100420;return GH_PLAYER_UNSUPPORTED;}
  e=gh_game_player_child_finish_00100420(&s->child_tail,child,s->b.player_shared_vector,&s->work5f8,s->b.save,
   s->b.boot_elf,s->b.boot_elf_bytes,GH_STATIC_BINARY32_REFERENCE,original);
 }
 if(frontier)*frontier=child->frontier;
 return e;
}
static gh_effect_release_bindings player_effect_storage(gh_game_services*s){
 return (gh_effect_release_bindings){.effects=&s->effects,.esp=s->scene_buffer_a,.emitters=s->scene_buffer_b,
  .esp_bytes=sizeof(s->scene_buffer_a),.emitter_bytes=sizeof(s->scene_buffer_b),.actor_match=gh_effect_create_actor_match,.context=&s->effects};
}
static gh_effect_status create_model_emitter(void *context,const gh_esp14_nested_request *request,
 const gh_actor_model *model,int *original_return,uint32_t *frontier)
{
 gh_services_esp14_slot *slot=context;
 gh_game_services *s=slot->services;
 gh_effect_create_call *call=&slot->nested_emitter;
 if(!request||!original_return||!frontier||model!=&slot->instance.child.model||
    request->request.actor!=&slot->instance.child.object.view)return GH_EFFECT_ARGUMENT;
 *frontier=0x306528;
 if(!call->active){
  gh_effect_status status=gh_effect_create_nested_begin_002f1d3c(call,&request->request,
   request->group_74,request->config_40,request->config_48);
  if(status)return status;
 }
 const gh_effect_create_bindings bindings={.storage=player_effect_storage(s),.work=s->b.work,
  .random=&s->b.init->random,.model=model};
 gh_effect_status status=gh_game_effect_create_00306528(call,&bindings);
 if(status){if(call->frontier)*frontier=call->frontier;return status;}
 if(!call->complete)return GH_EFFECT_ARGUMENT;
 *original_return=call->original_return;
 *frontier=0;
 return GH_EFFECT_OK;
}

static gh_esp14_bindings model_effect_bindings(gh_services_esp14_slot *slot)
{
 gh_game_services *s=slot->services;
 return (gh_esp14_bindings){
  .model={.pools=&s->pools,.work=s->b.work,.factory_serial=s->b.factory_serial,
   .packet_heap=s->b.assets->heap,.fog_rgb=s->world_light.scalar+4,
   .policy=GH_STATIC_BINARY32_REFERENCE,.canonical_rate=s->b.rate},
  .effects=&s->effects,.atan_coeff=s->b.camera_envelope?s->b.camera_envelope->atan_coeff:NULL,
  .nested_create=create_model_emitter,.context=slot
 };
}

static gh_services_esp14_slot *model_effect_slot(gh_game_services *s,const gh_effect_esp_view *view,unsigned index)
{
 if(index>=sizeof(s->esp14_slots)/sizeof(*s->esp14_slots)||(view->type!=4&&view->type!=0x14)||!view->serial)return NULL;
 gh_services_esp14_slot *slot=s->esp14_slots[index];
 return slot&&slot->serial==view->serial?slot:NULL;
}

static gh_effect_status initialize_model_effect(void *context,const gh_effect_esp_view *view,unsigned index,
 uint32_t parameter_40,int *original_return,uint32_t *frontier)
{
 gh_game_services *s=context;
 *frontier=view&&view->type==4?0x2e64b0:0x2f1d58;
 if(!view||(view->type!=4&&view->type!=0x14)||!view->serial||index>=sizeof(s->esp14_slots)/sizeof(*s->esp14_slots))
  return GH_EFFECT_ARGUMENT;
 if(!s->esp14_slots[index]){
  gh_services_esp14_slot *slot=calloc(1,sizeof(*slot));
  if(!slot)return GH_EFFECT_BOUNDS;
  slot->services=s;
  slot->serial=view->serial;
  s->esp14_slots[index]=slot;
  if(s->esp14_limit<=index)s->esp14_limit=(size_t)index+1;
 }
 gh_services_esp14_slot *slot=model_effect_slot(s,view,index);
 if(!slot)return GH_EFFECT_ARGUMENT;
 const gh_esp14_bindings bindings=model_effect_bindings(slot);
 if(view->type==4)
  return gh_esp04_initialize_002e64b0(&slot->instance,&bindings,view,index,parameter_40,original_return,frontier);
 return gh_esp14_initialize_002f1d58(&slot->instance,&bindings,view,index,parameter_40,original_return,frontier);
}

static gh_effect_status move_model_effect(void *context,const gh_effect_esp_view *view,unsigned index,
 int active,uint32_t *frontier)
{
 gh_services_esp14_slot *slot=model_effect_slot(context,view,index);
 if(!slot)return GH_EFFECT_ARGUMENT;
 const gh_esp14_bindings bindings=model_effect_bindings(slot);
 if(view->type==4)
  return gh_esp04_move_after_base_002e6868(&slot->instance,&bindings,view,active,frontier);
 return gh_esp14_move_after_base_002f2250(&slot->instance,&bindings,view,active,frontier);
}

static gh_effect_status trans_model_effect(void *context,const gh_effect_esp_view *view,unsigned index,uint32_t *frontier)
{
 gh_services_esp14_slot *slot=model_effect_slot(context,view,index);
 if(!slot)return GH_EFFECT_ARGUMENT;
 return gh_esp14_trans_002f2758(&slot->instance,view,frontier);
}

static gh_effect_status detach_model_effect_sound(void *context,gh_actor_model *model,uint32_t *frontier)
{
 gh_game_services *s=context;
 *frontier=0x2cbe18;
 if(!s->b.voices)return GH_EFFECT_UNSUPPORTED;
 gh_voice_status status=gh_se_voice_detach_actor_002ce488(s->b.voices,model);
 if(status){
  uint32_t detail=gh_se_voice_frontier(s->b.voices);
  if(detail)*frontier=detail;
  return GH_EFFECT_UNSUPPORTED;
 }
 *frontier=0;
 return GH_EFFECT_OK;
}

static gh_effect_status destroy_model_effect(void *context,const gh_effect_esp_view *view,
 unsigned index,uint32_t *frontier)
{
 gh_game_services *s=context;
 gh_services_esp14_slot *slot=model_effect_slot(s,view,index);
 if(!slot){*frontier=0x2f27e8;return GH_EFFECT_UNSUPPORTED;}
 gh_effect_status status=gh_esp14_destroy_hidden_002f27e8(&slot->instance,
     detach_model_effect_sound,s,frontier);
 if(status)return status;
 /* The current effect traversal clears the original active bit immediately
  * after returning. A new serial may then reuse the slot. */
 s->esp14_slots[index]=NULL;
 slot->retired_next=s->esp14_retired;
 s->esp14_retired=slot;
 while(s->esp14_limit&&!s->esp14_slots[s->esp14_limit-1])s->esp14_limit--;
 return GH_EFFECT_OK;
}

static gh_effect_status collect_model_effects(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 gh_services_esp14_slot **link=&s->esp14_retired;
 while(*link){
  gh_services_esp14_slot *slot=*link;
  int collected=0;
  gh_effect_status status=gh_esp14_collect_retired(&slot->instance,&collected,frontier);
  if(status)return status;
  if(collected){*link=slot->retired_next;free(slot);}
  else link=&slot->retired_next;
 }
 return GH_EFFECT_OK;
}

static int model_effect_registered(gh_game_services *s,gh_services_esp14_slot *slot,uint32_t handle)
{
 if(!slot||slot->instance.child.handle!=handle)return 0;
 gh_esp14_model *child=&slot->instance.child;
 void *registered=NULL;
 return gh_room_object_lookup(&s->pools,handle,GH_ESP_MODEL_KIND,child,&registered)==GH_POOL_OK&&
        registered==&child->object;
}

static gh_services_esp14_slot *model_effect_actor(gh_game_services *s,uint32_t handle)
{
 if(!handle)return NULL;
 for(size_t i=0;i<s->esp14_limit;i++){
  gh_services_esp14_slot *slot=s->esp14_slots[i];
  if(model_effect_registered(s,slot,handle))return slot;
 }
 for(gh_services_esp14_slot *slot=s->esp14_retired;slot;slot=slot->retired_next)
  if(model_effect_registered(s,slot,handle))return slot;
 return NULL;
}

static gh_effect_status shutdown_model_effect(gh_game_services *s,gh_services_esp14_slot *slot)
{
 if(slot->instance.child.model.sound_borrowers){
  uint32_t frontier;
  gh_effect_status status=detach_model_effect_sound(s,&slot->instance.child.model,&frontier);
  if(status)return status;
 }
 return gh_esp14_model_dispose(&slot->instance.child);
}
static gh_actor_motion_status release_actor_motion_effect(gh_game_services *s,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *frontier){
 gh_effect_release_bindings b=player_effect_storage(s);unsigned slot=0;
 gh_effect_status e=gh_game_effect_release_00306200(&b,actor,kind,mode,frontier,&slot);
 return !e?GH_ACTOR_MOTION_OK:e==GH_EFFECT_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE;
}
static gh_actor_motion_status om_motion_effect(void *context,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *frontier)
{
 return release_actor_motion_effect(context,actor,kind,mode,frontier);
}

static gh_actor_motion_status player_motion_effect(void*p,const gh_title_player_view*actor,int32_t kind,uint32_t mode,uint32_t*frontier){
 gh_game_services*s=p;if(!actor||actor->bytes!=s->title_player.view.bytes)return GH_ACTOR_MOTION_ARGUMENT;
 return release_actor_motion_effect(s,actor,kind,mode,frontier);
}
static gh_actor_motion_status west_devil_release_00290770(void *,const gh_enemy_entry *,uint32_t *);
static gh_player_frame_status devil_player_stop_002cbba0(void *,uint32_t,uint32_t *);
/* 112318/129630 retain the same native sound owner; never synthesize a stop. */
static gh_player_frame_status player_roulette_stop_sound(void *context,uint32_t handle,uint32_t *frontier)
{
 gh_game_services *s=context;if(!s||!s->b.sound_control)return GH_PLAYER_FRAME_ARGUMENT;
 const gh_player_frame_status status=devil_player_stop_002cbba0(context,handle,frontier);
 if(status)return status;
 s->b.sound_control->flags_ac&=~0x400000u;s->b.sound_control->flags_b0&=~0x400000u;
 return GH_PLAYER_FRAME_OK;
}

static gh_actor_motion_status west_devil_player_grab_00129718(void *,const gh_enemy_entry *,unsigned,uint32_t *);
static gh_actor_motion_status west_devil_drop_item_002923e8(void *,gh_om_box_item_drop *,
 const gh_title_player_view *,uint16_t,uint32_t *);

static gh_actor_motion_status enemy_motion_effect(void*p,const gh_title_player_view*actor,int32_t kind,uint32_t mode,uint32_t*frontier){
 gh_game_services*s=p;int owned=0;
 for(unsigned i=0;actor&&i<64;i++){
  const gh_game_title_player *enemy=s->b.init->enemy_actors[i];
  if(enemy&&enemy->view.bytes==actor->bytes){owned=1;break;}
 }
 if(!owned)return GH_ACTOR_MOTION_ARGUMENT;
 return release_actor_motion_effect(s,actor,kind,mode,frontier);
}
typedef struct {
 gh_game_services *services;
 const gh_title_player_view *registered;
} gh_held_weapon_effect_context;

static gh_actor_motion_status held_weapon_motion_effect(void *context,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *frontier){
 const gh_held_weapon_effect_context *binding=context;
 /* C1 releases through model.root, an alias of the registered weapon view. */
 if(!actor||!binding->registered||actor->bytes!=binding->registered->bytes||
    actor->size!=binding->registered->size)return GH_ACTOR_MOTION_ARGUMENT;
 return release_actor_motion_effect(binding->services,actor,kind,mode,frontier);
}
static gh_game_services_status enemy_place_error(gh_scene_placement_status e){
 return !e?GH_SERVICES_OK:e==GH_PLACE_UNSUPPORTED?GH_SERVICES_FRONTIER:
    e==GH_PLACE_MEMORY?GH_SERVICES_MEMORY:e==GH_PLACE_BUSY?GH_SERVICES_BUSY:GH_SERVICES_ASSET;
}
gh_game_services_status gh_game_services_enemy_set_all_00294ca0(gh_game_services*s,uint32_t*f,int*detail){
 if(!s||!f||!detail)return GH_SERVICES_ARGUMENT;*f=0;*detail=0;
 if(!s->em_placements.stop_flag||!s->room_state.active||!s->room_objects){
  *f=0x294ca0;return GH_SERVICES_FRONTIER;
 }
 if(!s->em_resources.bindings)s->em_resource_bindings=(gh_em_resource_bindings){
  .em=&s->em_placements,.room=&s->room_state,.room_objects=s->room_objects,.work=s->b.work,
  .scenario14=s->scenario_scalar+0x14,.banks=s->b.enemy_banks,.resources=s->object_resources,
  .frame_random=s->b.frame_random,.save=s->b.save,.elf=s->b.boot_elf,.elf_bytes=s->b.boot_elf_bytes};
 gh_scene_placement_status e=gh_em_resources_00294ca0(&s->em_resources,&s->em_resource_bindings);
 if(!e&&(!s->em_resources.prefix_complete||!s->room_state.active[8]))return GH_SERVICES_OK;
 if(e&&(e!=GH_PLACE_UNSUPPORTED||s->em_resources.frontier!=0x2905d0)){
  *f=s->em_resources.frontier?s->em_resources.frontier:0x294ca0;
  *detail=s->em_resources.detail;return enemy_place_error(e);
 }
 if(!s->enemy_nodes.initialized&&gh_enemy_node_names_from_elf(&s->enemy_nodes,s->b.boot_elf,s->b.boot_elf_bytes)){
  *f=0x14b730;return GH_SERVICES_FRONTIER;
 }
 if(!s->enemy2a2_nodes.initialized&&gh_enemy2a2_node_names_from_elf(&s->enemy2a2_nodes,s->b.boot_elf,s->b.boot_elf_bytes)){
  *f=0x14b730;return GH_SERVICES_FRONTIER;
 }
 /* EMS retirement forgets the actor's dynamic sphere bindings even in
  * rooms such as R402 where no OM factory has initialized the owner. */
 if (!s->enemy_bindings.actor.entry.init) {
   gh_scene_dynamic_status dynamic =
       gh_scene_dynamic_bind(&s->dynamic_objects, &s->scene_tables, s->b.assets->heap);
   if (dynamic) {
     *f = 0x12ead8;
     *detail = dynamic;
     return GH_SERVICES_ASSET;
   }
 }
 if(!s->enemy_bindings.actor.entry.init)s->enemy_bindings=(gh_enemy_ems_bindings){
  .actor={.entry={.init=s->b.init,.pools=&s->pools,.room_objects=s->room_objects,.global_objects=s->objects,
    .work=s->b.work,.room_heap=s->b.assets->heap,.packet_heap=s->b.assets->heap,.fog_rgb=s->world_light.scalar+4,
    .save=s->b.save,.scenario14=s->scenario_scalar+0x14,.borrowed586aa4=s->b.init->enemies+0x5b4,
    .factory_serial=s->b.factory_serial,.banks=s->b.enemy_banks,.resources=s->object_resources,
    .policy=GH_STATIC_BINARY32_REFERENCE,.effects=&s->effects,
    .boot_elf=s->b.boot_elf,.boot_elf_bytes=s->b.boot_elf_bytes},
   .cockpit=s->cockpit,.ik=s->b.motion_ik_globals,.actors=&s->scene_tables,
   .atan_coeff=s->b.camera_envelope?s->b.camera_envelope->atan_coeff:NULL,.canonical_rate=&s->b.work->canonical_rate574,
   .effect=enemy_motion_effect,.effect_context=s,.spawn_effect=&s->enemy_bindings.effects_2ad,
   .solids=&s->collision_solids,.default_heap=s->b.assets->heap,
   .node_names=&s->enemy_nodes,.shapes={&s->collision_pairs,s->b.math_globals,GH_STATIC_BINARY32_REFERENCE},
   .numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,.weapon_scroll=&s->r100.collision,.world_light=&s->world_light,.om_factory=&s->om_factory},
  .names_2a2=&s->enemy2a2_nodes,.action_buttons=&s->action_buttons,
  .projectile_factory=&s->om_factory,
  .devil_item_spawn=west_devil_drop_item_002923e8,.devil_item_context=s,
  .devil_release=west_devil_release_00290770,.devil_release_context=s,
  .devil_player_grab=west_devil_player_grab_00129718,.devil_grab_context=s,
  .effects_2ad={.storage=player_effect_storage(s),.work=s->b.work,.random=&s->b.init->random,
    .atan_coeff=s->b.camera_envelope?s->b.camera_envelope->atan_coeff:NULL}};
 return enemy_place_error(gh_enemy_ems_spawn_00294ca0(&s->enemies,&s->em_resources,&s->room_state,&s->enemy_bindings,f,detail));
}
static int original_em27_grab_attacker(const gh_game_services *s,const gh_enemy_actor *enemy)
{
 if(!enemy||!enemy->entry.published||enemy->entry.b.init!=s->b.init)return 0;
 const gh_title_player_view *actor=&enemy->entry.object.view;
 const uint8_t *raw=actor->bytes;
 if(!raw||actor->size<=0x1650||actor->original_vtable214!=0x4479c8||
    u32(raw+0x564)!=0x227||raw[0x641])return 0;
 return (s->b.work->room==0x105&&raw[0x640]==2&&!raw[0x1650])||
    (s->b.work->room==0x101&&gh_enemy202_is_r101_wave4_stamp(raw[0x640])&&raw[0x1650]==6)||
    (enemy->entry.b.work==s->b.work&&
     (gh_effect_registered_r101_em27_short_owner(&enemy->entry.initialize.model.model,actor)||
      gh_enemy_entry_model_is_r101_gate_guard(&enemy->entry.initialize.model.model)||
      (s->b.work->room==0x101&&gh_enemy_entry_model_is_placed_em27(&enemy->entry.initialize.model.model))));
}

/* The opening R102 EM00 uses the paired selector 2 grab. */
static int r102_em00_grab_attacker(const gh_game_services *s,const gh_enemy_actor *enemy)
{
 if(s->b.work->room!=0x102||!enemy||!enemy->entry.published||enemy->entry.b.init!=s->b.init)return 0;
 const gh_title_player_view *view=&enemy->entry.object.view;
 const uint8_t *actor=view->bytes;
 return actor&&view->size>0x1650&&view->original_vtable214==0x4479c8&&
    u32(actor+0x564)==0x200&&(u32(actor+0x640)&0xffffu)==11&&actor[0x1650]==5;
}

static int r103_grab_attacker(const gh_game_services *s,const gh_enemy_actor *enemy,uint16_t dependency)
{
 return enemy&&enemy->entry.published&&enemy->entry.b.init==s->b.init&&
    enemy->entry.request.dependency_kind==dependency&&
    gh_enemy204_is_r103_entry(&enemy->entry.request,s->b.work->room);
}

static int r102_east_grab_attacker(const gh_game_services *s,const gh_enemy_actor *enemy)
{
 if(s->b.work->room!=0x102||!enemy||!enemy->entry.published||enemy->entry.b.init!=s->b.init)return 0;
 const gh_title_player_view *view=&enemy->entry.object.view;
 const uint8_t *actor=view->bytes;
 return actor&&view->size>0x1650&&view->original_vtable214==0x4479c8&&
    u32(actor+0x564)==0x200&&(u32(actor+0x640)&0xffffu)==3&&actor[0x1650]==1;
}

static int r102_gate_em0a_grab_attacker(const gh_game_services *s,const gh_enemy_actor *enemy)
{
 if(s->b.work->room!=0x102||!enemy||!enemy->entry.published||enemy->entry.b.init!=s->b.init)return 0;
 const gh_title_player_view *view=&enemy->entry.object.view;
 const uint8_t *p=view->bytes;
 return p&&view->size>=0x16c8&&view->original_vtable214==0x4479c8&&u32(p+0x564)==0x20a&&
    (u32(p+0x640)&0xffffu)==2&&p[0x1650]==5&&!u32(p+0x16c4);
}

static int r102_area11_short_grab_attacker(const gh_game_services *s,const gh_enemy_actor *enemy)
{
 if(s->b.work->room!=0x102||!enemy||!enemy->entry.published||enemy->entry.b.init!=s->b.init)return 0;
 const gh_title_player_view *view=&enemy->entry.object.view;
 const uint8_t *p=view->bytes;
 return p&&view->size>=0x16c8&&view->original_vtable214==0x4479c8&&
    u32(p+0x564)==0x200&&(u32(p+0x640)&0xffffu)==7&&!p[0x1650]&&u32(p+0x16c4)==2;
}

static int r102_area11_grab_attacker(const gh_game_services *s,const gh_enemy_actor *enemy)
{
 if(s->b.work->room!=0x102||!enemy)return 0;
 const gh_title_player_view *view=&enemy->entry.object.view;
 const uint8_t *actor=view->bytes;
 return actor&&view->size>=0x16c8&&view->original_vtable214==0x4479c8&&
    u32(actor+0x564)==0x202&&(u32(actor+0x640)&0xffffu)==0x17&&!actor[0x1650]&&u32(actor+0x16c4)==2;
}

static int r100_west_em00_grab_attacker(const gh_game_services *s,const gh_enemy_actor *enemy)
{
 if(s->b.work->room!=0x100||!enemy||enemy->stage!=13||!enemy->entry.published||
    enemy->entry.b.init!=s->b.init||enemy->entry.b.work!=s->b.work)return 0;
 const gh_title_player_view *view=&enemy->entry.object.view;const uint8_t *p=view->bytes;
 if(!p||view->size<0x16c8||view->original_vtable214!=0x4479c8||
    (u32(p+0x2fc)>>16)!=0x202||u32(p+0x564)!=0x200||(u32(p+0x640)&0xffffu)!=31||
    p[0x1650]||u32(p+0x16c4))return 0;
 gh_enemy_ems_live live={0};
 return enemy->entry.handle&&!gh_enemy_ems_live_at(s->enemies,enemy->entry.handle,&live)&&
   !live.devil&&live.enemy202==enemy&&live.actor==&enemy->entry.object&&live.enemy202->entry.b.init==s->b.init&&
   live.model==&enemy->entry.initialize.model.model&&live.model->root.bytes==p;
}

#ifdef GH_NATIVE_STARTUP_QA
static void qa_r100_normal_grab_owner(gh_game_services *s,const gh_enemy_actor *enemy,unsigned argument,int accepted)
{
 if(s->b.work->room!=0x100||!enemy||(argument!=2&&argument!=3&&argument!=0x1d))return;
 const gh_title_player_view *view=&enemy->entry.object.view;const uint8_t *p=view->bytes;
 if(argument==3){if(enemy->entry.request.entry_number!=11)return;}
 else if(enemy->entry.request.entry_number!=31&&(!p||view->size<0x642||(u32(p+0x640)&0xffffu)!=31))return;
 const int complete=p&&view->size>=0x16c8;
 gh_enemy_ems_live live={0};const int status=gh_enemy_ems_live_at(s->enemies,enemy->entry.handle,&live);
 fprintf(stderr,"%s {\"argument\":%u,\"owner_accepted\":%d,\"stage\":%u,\"published\":%u,\"handle\":%u,"
   "\"request\":[%u,%u,%u,%u],\"view_bytes\":%zu,\"vtable\":%u,\"raw_vtable\":%u,\"raw_kind\":%u,"
   "\"dependency\":%u,\"stamp\":%u,\"appearance\":%u,\"home\":%u,\"state\":%u,\"mash_timer\":%u,\"seq_flags\":%u,"
   "\"entry_init_ok\":%u,\"entry_work_ok\":%u,\"live_status\":%d,\"live_row\":%u,\"live_devil\":%u,"
   "\"live_actor_ok\":%u,\"live_enemy_ok\":%u,\"live_init_present\":%u,\"live_init_ok\":%u,"
   "\"canonical_init_ok\":%u,\"live_model_ok\":%u,\"model_root_ok\":%u}\n",
   argument==3?"QA_R100_LONG_GRAB_ORIGIN":"QA_R100_NORMAL_GRAB",argument,accepted,enemy->stage,enemy->entry.published,enemy->entry.handle,
   enemy->entry.request.object_kind,enemy->entry.request.dependency_kind,enemy->entry.request.entry_number,enemy->entry.request.appearance,
   view->size,view->original_vtable214,complete?u32(p+0x214):0,complete?u32(p+0x2fc)>>16:0,
   complete?u32(p+0x564):0,complete?u32(p+0x640)&0xffffu:0,complete?p[0x1650]:0,
   complete?u32(p+0x16c4):0,complete?u32(p+0x2f4):0,complete?u32(p+0x568)&0xffffu:0,complete?u32(p+0x3ac)&0xffffu:0,
   enemy->entry.b.init==s->b.init,enemy->entry.b.work==s->b.work,status,live.physical_row,live.devil,
   live.actor==&enemy->entry.object,live.enemy202==enemy,live.init!=NULL,live.init==s->b.init,
   live.enemy202&&live.enemy202->entry.b.init==s->b.init,
   live.model==&enemy->entry.initialize.model.model,live.model&&live.model->root.bytes==p);
}
#endif

/* Authored appearance-five EM03 reinforcement keeps its canonical lender
 * after original home-mode changes. Reuse the published EMS unarmed owner. */
static int registered_default_long_grab_attacker(const gh_game_services *s,const gh_enemy_actor *enemy)
{
 if(!enemy)return 0;
 const gh_actor_model *model=gh_enemy_ems_default_long_grab_model(s->enemies,&enemy->entry.object.view);
 if(!model||model!=&enemy->entry.initialize.model.model||!gh_enemy_entry_model_is_long_grab_lender(model))return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 if (s->b.work->room == 0x701 && entry->request.dependency_kind == 0x216) {
   const gh_actor_motion *m = &enemy->motion.motion;
   const uint8_t *raw = entry->object.view.bytes;
   const uint8_t *r = entry->resource.bytes;
   if (!gh_actor_motion_matches_enemy_call(entry, m, 0, 1, 0))
     return 0;
   /* 129718 starts with the approach. During 2363E8 the player reuses
    * that same lender for the aligned, looping and release animations. */
   if (u32(raw + 0x2f4) == 0x4e00u && m->blend_frames == 10) {
     if (m->motion.offset != u32(r + 0x7cc) ||
         (m->sequence_offset != u32(r + 0x7d0) && m->sequence_offset != u32(r + 0x7d4)))
       return 0;
   } else {
     if (s->player_grab_attacker != entry->handle)
       return 0;
     /* 2363E8 sets both phases together before the enemy can swap C1.
      * PL00 may therefore request its release while the captor still
      * holds the final frame of the previous alignment or loop. */
     const uint32_t action = u32(raw + 0x2f4);
     const size_t previous = action == 0x24e00                          ? 0x7e8
                             : (action == 0x44e00 || action == 0x64e00) ? 0x7d8
                                                                        : 0;
     const int retained = previous && !m->blend_frames && gh_r701_em16_long_binding(&m->b) &&
                          m->motion.offset == u32(r + previous) &&
                          m->sequence_offset == u32(r + previous + 4);
     if (!retained && !gh_r701_em16_long_parameters(&m->b, m->motion.offset, m->sequence_offset,
                                                    m->start_frame_bits, m->blend_frames, m->flags))
       return 0;
   }
 }
 return entry==&enemy->entry&&entry->b.work==s->b.work&&entry->b.init==s->b.init&&
    (!entry->request.dependency_flags||gh_r702_plain_binding(&model->motion_owner->b))&&
    !u32(model->root.bytes+0x6e4)&&!u32(model->root.bytes+0x6e8)&&
    u32(model->root.bytes+0x214)==model->root.original_vtable214;
}

static int r100_wave_em02_grab_attacker(const gh_game_services *s,const gh_enemy_actor *enemy)
{
 if(s->b.work->room!=0x100||!enemy)return 0;
 const gh_title_player_view *view=&enemy->entry.object.view;
 const uint8_t *actor=view->bytes;
 if(!actor||view->size<0x16c8||view->original_vtable214!=0x4479c8||
    u32(actor+0x564)!=0x202||actor[0x1650])return 0;
 const unsigned stamp=u32(actor+0x640)&0xffffu;
 const uint32_t mode=u32(actor+0x16c4);
 return (stamp==29&&mode==2)||(stamp==32&&!mode);
}

static int r101_side_long_grab_attacker(const gh_game_services *s,const gh_enemy_actor *enemy)
{
 if(s->b.work->room!=0x101||!enemy||!enemy->entry.published||enemy->entry.b.init!=s->b.init)return 0;
 const gh_title_player_view *view=&enemy->entry.object.view;
 const uint8_t *actor=view->bytes;
 return actor&&view->size>0x1650&&view->original_vtable214==0x4479c8&&
    actor[0x1650]==6&&
    ((u32(actor+0x564)==0x202&&(u32(actor+0x640)&0xffffu)==0x27)||
     (u32(actor+0x564)==0x203&&(u32(actor+0x640)&0xffffu)==0x28));
}

/* 2358C4 passes a live attacker with type 2. The original receiver borrows
 * that attacker's 520/524 motion pair from the same resource in 23A300. */
static int registered_short_grab_owner(const gh_game_services *s,const gh_enemy_actor *enemy)
{
 if(!enemy||enemy->entry.b.init!=s->b.init||enemy->entry.b.work!=s->b.work)return 0;
 return gh_enemy_ems_unarmed_em00_take_model(s->enemies,&enemy->entry.object.view)==
     &enemy->entry.initialize.model.model ||
    ((s->b.work->room==0x402||s->b.work->room==0x802)&&gh_enemy_ems_default_short_grab_model(s->enemies,&enemy->entry.object.view)==
     &enemy->entry.initialize.model.model);
}

#include "../core/game_actor_motion_r203_shield_hold.h"
#include "../core/game_actor_motion_em42_hold.h"
static int player_motion_request_matches(gh_game_services*s,const gh_player_motion_request*r){
 if(!r||r->player!=&s->title_player||r->model!=&s->player_model||
    r->work!=s->b.work||r->rate!=s->b.rate)return 0;
 if(r->resource==s->player_factory.resource.bytes&&r->resource_bytes==s->player_factory.file_bytes)return 1;
 const uint8_t *p=s->title_player.view.bytes;
 gh_enemy_ems_live live={0};
 if(!p||!s->player_grab_attacker||
    gh_enemy_ems_live_at(s->enemies,s->player_grab_attacker,&live))return 0;
 const unsigned selector=p[0x2f5],phase=p[0x2f6];
 if (selector == 0xc && p[0x2f4] == 1 && !p[0x2f7] && live.enemy202) {
   const gh_enemy_entry *e = &live.enemy202->entry;
   gh_actor_motion_bindings pair = {.model = r->model,
                                    .work = r->work,
                                    .resource = r->resource,
                                    .resource_bytes = r->resource_bytes,
                                    .borrowed_resource_owner = live.model,
                                    .borrowed_resource_entry = e,
                                    .borrowed_resource_pools = e->b.pools,
                                    .borrowed_resource_handle = e->handle};
   return e->b.init == s->b.init && live.actor == &e->object && e->handle == s->player_grab_attacker &&
          r->release_previous_sequence == 1 &&
          gh_r701_em26_pair_parameters(&pair, r->motion_offset, r->sequence_candidate_offset,
                                       r->start_frame_bits, r->blend_frames, r->flags);
 }

 if(live.devil){
  const gh_enemy_entry *entry=live.devil_entry;
  if(!gh_enemy_entry_devil_hold_source(entry)||p[0x2f4]!=1||selector!=0xd||phase||p[0x2f7]||
     !entry||!entry->published||entry->handle!=s->player_grab_attacker||entry->b.work!=s->b.work||
     entry->b.init!=s->b.init||live.physical_row!=64||live.enemy202||live.actor!=&entry->object||
     live.init!=s->b.init||!live.model||live.model->root.bytes!=entry->object.view.bytes)
   return 0;
  const gh_title_player_view *attacker=&entry->object.view;
  const gh_object_view *resource=&entry->resource;
  return attacker->bytes&&attacker->size>=0x16c8&&attacker->original_vtable214==0x4479c8&&
    (u32(attacker->bytes+0x2fc)>>16)==0x220&&u32(attacker->bytes+0x564)==entry->request.dependency_kind&&
    (u32(attacker->bytes+0x640)&0xffffu)==0xff&&!attacker->bytes[0x1650]&&
    !u32(attacker->bytes+0x16c4)&&resource->bytes&&resource->file_extent_known&&
    resource->file_extent>=0x1da8&&resource->file_extent<=resource->size&&
    r->resource==resource->bytes&&r->resource_bytes==resource->size&&
    r->motion_offset==u32(resource->bytes+0x1da0)&&
    r->sequence_candidate_offset==u32(resource->bytes+0x1da4)&&!r->start_frame_bits&&
    !r->blend_frames&&!r->flags&&r->release_previous_sequence==1;
 }
 if ((selector == 0x13 || selector == 0x11) && p[0x2f4] == 1 && !p[0x2f7] && live.enemy202) {
   const gh_enemy_entry *e = &live.enemy202->entry;
   const size_t row = selector==0x11?gh_em79_hold17_row(phase):gh_em79_hold_row(phase);
   const gh_object_view *o = &e->resource;
   return row && e->handle == s->player_grab_attacker && live.actor == &e->object &&
          e->b.init == s->b.init && gh_em79_lender(e, s->b.work) && r->resource == o->bytes &&
          r->resource_bytes == o->size && r->motion_offset == u32(o->bytes + row) &&
          r->sequence_candidate_offset == u32(o->bytes + row + 4) && !r->start_frame_bits &&
          !r->blend_frames && !r->flags && r->release_previous_sequence == 1;
 }
 if (selector == 0x16 && p[0x2f4] == 1 && !p[0x2f7] && (phase == 0 || phase == 2) && live.enemy202) {
   const gh_enemy_entry *e = &live.enemy202->entry;
   const gh_object_view *o = &e->resource;
   const size_t row = phase ? 0x14b8 : 0x14b0;
   return gh_stage7_em25_paired_binding(&live.enemy202->motion.motion.b) && e->handle == s->player_grab_attacker &&
          live.model == &e->initialize.model.model && live.actor == &e->object && e->b.init == s->b.init &&
          r->resource == o->bytes && r->resource_bytes == o->size &&
          r->motion_offset == u32(o->bytes + row) &&
          r->sequence_candidate_offset == u32(o->bytes + row + 4) && !r->start_frame_bits &&
          !r->blend_frames && !r->flags && r->release_previous_sequence == 1;
 }
 if (selector == 0x19 && p[0x2f4] == 1 && !p[0x2f7] && live.enemy202) {
   const gh_enemy_entry *e = &live.enemy202->entry;
   const size_t row = gh_em42_hold_row(phase);
   const gh_object_view *o = &e->resource;
   return row && e->handle == s->player_grab_attacker && live.actor == &e->object &&
          e->b.init == s->b.init && gh_em42_lender(e, s->b.work) && r->resource == o->bytes &&
          r->resource_bytes == o->size && r->motion_offset == u32(o->bytes + row) &&
          r->sequence_candidate_offset == u32(o->bytes + row + 4) && !r->start_frame_bits &&
          !r->blend_frames && !r->flags && r->release_previous_sequence == 1;
 }
 if (selector == 0x18 && p[0x2f4] == 1 && phase == 2 && p[0x2f7] <= 1 && live.enemy202) {
   const gh_enemy_entry *e = &live.enemy202->entry;
   const gh_object_view *o = &e->resource;
   const size_t row = p[0x2f7] ? 0x2c50u : 0x2c58u;
   return e->published && e->handle == s->player_grab_attacker && live.actor == &e->object &&
          e->b.init == s->b.init && e->b.work == s->b.work &&
          gh_r406_ranged_binding(&live.enemy202->motion.motion.b) && o->file_extent_known &&
          o->file_extent >= row + 8 && o->file_extent <= o->size && r->resource == o->bytes &&
          r->resource_bytes == o->size && r->motion_offset == u32(o->bytes + row) &&
          r->sequence_candidate_offset == u32(o->bytes + row + 4) && !r->start_frame_bits &&
          !r->blend_frames && !r->flags && r->release_previous_sequence == 1;
 }
 if(!live.enemy202)return 0;
 if(selector==0x14&&p[0x2f4]==1&&!phase&&!p[0x2f7]){
  const gh_enemy_actor*a=live.enemy202;const gh_enemy_entry*e=&a->entry;const gh_object_view*o=&e->resource;
  return live.actor==&e->object&&e->handle==s->player_grab_attacker&&e->b.work==s->b.work&&
   e->b.init==s->b.init&&gh_r203_shield_hold_owner(a)&&u32(e->object.view.bytes+0x2f4)==0x5700&&
   o->bytes==r->resource&&o->size==r->resource_bytes&&r->motion_offset==u32(o->bytes+0x1558)&&
   r->sequence_candidate_offset==u32(o->bytes+0x155c)&&!r->start_frame_bits&&!r->blend_frames&&
   !r->flags&&r->release_previous_sequence==1;
 }
 if(selector==0x1b&&p[0x2f4]==1&&!phase&&!p[0x2f7]){
  const gh_enemy_entry*e=&live.enemy202->entry;const gh_object_view*o=&e->resource;
  return live.actor==&e->object&&e->handle==s->player_grab_attacker&&e->b.work==s->b.work&&
   e->b.init==s->b.init&&gh_actor_motion_r203_charge_owner(&live.enemy202->motion.motion.b)&&
   u32(e->object.view.bytes+0x2f4)==0x61b00u&&o->file_extent_known&&o->file_extent>=0x1e64&&
   o->file_extent<=o->size&&o->bytes==r->resource&&o->size==r->resource_bytes&&
   r->motion_offset==u32(o->bytes+0x1e5c)&&r->sequence_candidate_offset==u32(o->bytes+0x1e60)&&
   !r->start_frame_bits&&!r->blend_frames&&!r->flags&&r->release_previous_sequence==1;
 }
 if(selector==0xb&&live.enemy202->entry.request.dependency_kind==0x202&&
    !registered_default_long_grab_attacker(s,live.enemy202))return 0;
 if(p[0x2f4]==1&&selector==0xf&&!phase&&p[0x2f7]<=1&&
    r103_grab_attacker(s,live.enemy202,0x215)){
  const size_t row=p[0x2f7]?0x1bb0:0x1bb8;
  const gh_object_view *resource=&live.enemy202->entry.resource;
  return resource->bytes&&resource->file_extent_known&&resource->file_extent>=row+8&&
    resource->file_extent<=resource->size&&r->resource==resource->bytes&&
    r->resource_bytes==resource->size&&r->motion_offset==u32(resource->bytes+row)&&
    r->sequence_candidate_offset==u32(resource->bytes+row+4)&&!r->start_frame_bits&&
    !r->blend_frames&&!r->flags&&!r->release_previous_sequence;
 }
 const int long_grab=selector==0xb&&
     (registered_default_long_grab_attacker(s,live.enemy202)||r102_area11_grab_attacker(s,live.enemy202)||r101_side_long_grab_attacker(s,live.enemy202)||r103_grab_attacker(s,live.enemy202,0x203)||
      r103_grab_attacker(s,live.enemy202,0x214));
 const int arena=r103_grab_attacker(s,live.enemy202,0x200);
 const int registered_long_release=selector==0xb&&phase==4&&registered_default_long_grab_attacker(s,live.enemy202);
 const int west_death=selector==0xb&&phase==4&&r100_wave_em02_grab_attacker(s,live.enemy202);
 const int west_short_grab=selector==0xa&&r100_west_em00_grab_attacker(s,live.enemy202);
 const int short_grab=selector==0xa&&
     (original_em27_grab_attacker(s,live.enemy202)||r102_em00_grab_attacker(s,live.enemy202)||
      r102_east_grab_attacker(s,live.enemy202)||r102_area11_short_grab_attacker(s,live.enemy202)||arena||west_short_grab);
 const int owned_short=selector==0xa&&!short_grab&&registered_short_grab_owner(s,live.enemy202);
 const int em4f_borrow =
     selector == 8 && live.model && live.model->motion_owner && live.enemy202->entry.b.work == s->b.work &&
     live.enemy202->entry.b.init == s->b.init && gh_r805_em4f_attack_binding(&live.model->motion_owner->b);
 const int em0a_grab =
     selector == 8 &&
     (em4f_borrow || gh_enemy_entry_model_is_md2_grab_lender(live.model) ||
      r102_gate_em0a_grab_attacker(s, live.enemy202) || r103_grab_attacker(s, live.enemy202, 0x20a));
 const int r202_grab=selector==9&&live.model&&live.enemy202->entry.b.work==s->b.work&&live.enemy202->entry.b.init==s->b.init&&
     live.enemy202->entry.handle==s->player_grab_attacker&&gh_actor_motion_r202_paired_lender(live.model);
 const int r104_grab=selector==9&&
     (gh_enemy203_is_r104_entry(&live.enemy202->entry.request,s->b.work->room)||r202_grab);
 const int counter=p[0x2f4]==0&&selector==0x39&&phase==0;
 const int em27_counter=counter&&original_em27_grab_attacker(s,live.enemy202)&&
     (s->b.work->room==0x101||gh_enemy_ems_r105_escape(s->enemies,s->player_grab_attacker,
       &s->title_player.view,&live.enemy202->entry.object.view,&live.enemy202->entry.resource));
 const int canonical_counter=counter&&
     gh_enemy_ems_default_short_grab_model(s->enemies,&live.actor->view)==live.model;
 const int r102_counter=counter&&(r102_em00_grab_attacker(s,live.enemy202)||
     r102_east_grab_attacker(s,live.enemy202)||r102_area11_short_grab_attacker(s,live.enemy202));
 if(s->b.work->room!=0x100&&!long_grab&&!short_grab&&!owned_short&&!em0a_grab&&!r104_grab&&
    !canonical_counter&&!r102_counter&&!em27_counter&&!(arena&&counter))return 0;
 const int em0a_receiver=selector==8&&(s->b.work->room==0x100||em0a_grab);
 if(p[0x2f4]==1&&(phase==0||phase==2||phase==4)&&(em0a_receiver||r104_grab)){
  const size_t row=(r104_grab?0x1a7cu:0xc80u)+4u*phase;
  const gh_title_player_view *attacker=&live.enemy202->entry.object.view;
  const gh_object_view *resource=&live.enemy202->entry.resource;
  return attacker->bytes&&attacker->size>0x1650&&attacker->original_vtable214==0x4479c8&&
     u32(attacker->bytes+0x564)==(r104_grab?(r202_grab?0x251u:0x250u):em4f_borrow?live.enemy202->entry.request.dependency_kind:0x20au)&&
     (r104_grab||em0a_grab||(!attacker->bytes[0x640]&&!attacker->bytes[0x641]&&attacker->bytes[0x1650]==3))&&
     resource->bytes&&resource->file_extent_known&&
     resource->file_extent>=row+8&&resource->file_extent<=resource->size&&
     r->resource==resource->bytes&&r->resource_bytes==resource->size&&
     r->motion_offset==u32(resource->bytes+row)&&
     r->sequence_candidate_offset==u32(resource->bytes+row+4)&&!r->start_frame_bits&&
     r->blend_frames==(phase?3u:0u)&&!r->flags&&r->release_previous_sequence==1;
 }
 const int arena_death=selector==0xb&&phase==4&&r103_grab_attacker(s,live.enemy202,0x214);
 if(!counter&&(p[0x2f4]!=1||
     (selector!=0xa&&selector!=0xb)||
     (selector==0xa?phase!=0:(phase!=0&&phase!=2&&phase!=6&&!arena_death&&!west_death&&!registered_long_release))))return 0;
 const gh_object_view *resource=&live.enemy202->entry.resource;
 const size_t row=counter?0x538:selector==0xa?0x520:
     (arena_death||west_death||registered_long_release)&&(int16_t)(u32(p+0x548)>>16)<1?0x810:phase>=4?0x800:phase==2?0x7f8:0x808;
 return resource->bytes&&resource->file_extent_known&&resource->file_extent>=row+8&&
  resource->file_extent<=resource->size&&
  r->resource==resource->bytes&&r->resource_bytes==resource->size&&
  r->motion_offset==u32(resource->bytes+row)&&
  r->sequence_candidate_offset==u32(resource->bytes+row+4)&&
  !r->start_frame_bits&&r->blend_frames==(phase>=4?3u:0u)&&!r->flags&&
  r->release_previous_sequence==(s->b.work->room==0x100||owned_short||long_grab||canonical_counter||r102_counter||em27_counter||(arena&&counter));
}
static gh_player_init_status actor_sound_prepare(gh_game_services*s,gh_actor_attached_sound*sound,uint32_t*frontier){
 if(!s->b.voices)return GH_PLAYER_INIT_OK; /*unbound legacy fixture stays strict on real sound*/
 gh_actor_attached_sound_bindings b={s->b.voices,s->b.sound_control,s->b.sound_scene,s->b.work,&s->b.init->random};
 gh_voice_status e=gh_actor_attached_sound_bind(sound,&b);
 if(!e)e=gh_actor_attached_sound_bind_scene_tables(sound,&s->scene_tables);
 if(e){if(frontier)*frontier=sound->frontier?sound->frontier:0x2cba48;return GH_PLAYER_INIT_CALLEE;}return GH_PLAYER_INIT_OK;
}

static gh_actor_motion_status enemy_ema2_near_sound(void *context,const gh_game_title_player *target,
 uint32_t *frontier) {
 gh_game_services *s=context;
 if(!s||!target||!frontier)return GH_ACTOR_MOTION_ARGUMENT;
 *frontier=0x2cba48;
 if(!s->enemy_sound.bound)return GH_ACTOR_MOTION_UNSUPPORTED;
 gh_motion_sound_request *request=&s->ema2_near_sound;
 if(request->actor&&request->actor!=&target->view)return GH_ACTOR_MOTION_BUSY;
 if(!request->actor){
  uint32_t handle;
  gh_enemy_ems_live live;
  if(gh_enemy_ems_handle_for_actor(s->enemies,target,&handle)||!handle||
     gh_enemy_ems_live_at(s->enemies,handle,&live)||live.actor!=target||!live.model)
   return GH_ACTOR_MOTION_UNSUPPORTED;
  *request=(gh_motion_sound_request){.model=live.model,.actor=&target->view,.bank=0,.program=0x96};
 }
 uint32_t handle;
 gh_actor_motion_status status=gh_actor_attached_sound_motion(&s->enemy_sound,request,&handle,frontier);
 if(!status)*request=(gh_motion_sound_request){0};
 return status;
}

static const gh_object_view *player_borrowed_sequence_resource(void *context,const gh_actor_motion *motion)
{
 gh_game_services *s=context;
 gh_enemy_ems_live live={0};
 gh_bundle player_bundle;gh_bundle_entry player_md;
 if(motion!=&s->player_motion||motion->b.model!=&s->player_model||
    !s->player_factory.complete||s->player_model.root.bytes!=s->title_player.view.bytes||
    gh_bundle_open(s->player_factory.resource.bytes,s->player_factory.file_bytes,&player_bundle)||
    gh_bundle_find(&player_bundle,"MD",0,&player_md)||
    s->player_model.script.bytes!=player_md.bytes||s->player_model.script.size!=player_md.size||
    !s->player_grab_attacker||gh_enemy_ems_live_at(s->enemies,s->player_grab_attacker,&live)||
    !r102_gate_em0a_grab_attacker(s,live.enemy202)||!gh_enemy_entry_model_is_registered(live.model)||
    live.model->enemy_entry!=&live.enemy202->entry||
    motion->b.borrowed_resource_handle!=live.enemy202->entry.handle||
    motion->b.borrowed_resource_entry!=&live.enemy202->entry||
    motion->b.borrowed_resource_owner!=live.model||
    motion->b.borrowed_resource_pools!=live.enemy202->entry.b.pools)return NULL;
 return &live.enemy202->entry.resource;
}

static gh_player_init_status player_motion_initialize(void*p,const gh_player_motion_request*r,uint32_t*frontier){
 gh_game_services*s=p;if(!player_motion_request_matches(s,r))return GH_PLAYER_INIT_ARGUMENT;
 gh_player_init_status sound_ready=actor_sound_prepare(s,&s->player_sound,frontier);if(sound_ready)return sound_ready;
 gh_actor_motion_bindings b={.model=r->model,.resource=r->resource,.resource_bytes=r->resource_bytes,.work=r->work,
   .effect=player_motion_effect,.context=s,.ik_globals=s->b.motion_ik_globals,.save=s->b.save,.save_binding_known=1,
   .sound=s->player_sound.bound?gh_actor_attached_sound_motion:NULL,.sound_context=s->player_sound.bound?&s->player_sound:NULL,
   .sequence_random=s->b.frame_random};
  if(r->resource!=s->player_factory.resource.bytes&&s->player_grab_attacker){
   gh_enemy_ems_live source={0};
   /* 23A300 can lend PL00 an EM20 motion. Keep the actual factory entry
    * and its registry identity for D1/11C, including after the parent retires. */
   const gh_enemy_entry *lender=NULL;
   if(!gh_enemy_ems_live_at(s->enemies,s->player_grab_attacker,&source)){
    if(source.enemy202)lender=&source.enemy202->entry;
    else if(source.devil&&source.physical_row==64&&gh_enemy_entry_devil_hold_source(source.devil_entry)&&
            source.actor==&source.devil_entry->object&&source.init==s->b.init)
     lender=source.devil_entry;
   }
   if(lender&&source.model&&source.model->enemy_entry==lender&&gh_enemy_entry_model_is_registered(source.model)&&
      source.model->work==r->work&&lender->resource.bytes==r->resource&&lender->resource.size==r->resource_bytes){
    b.borrowed_resource_owner=source.model;
    b.borrowed_resource_entry=lender;
    b.borrowed_resource_pools=lender->b.pools;
    b.borrowed_resource_handle=lender->handle;
    if(source.enemy202)(void)gh_actor_motion_capture_borrowed_resource(&b,source.model);
    if(r102_gate_em0a_grab_attacker(s,source.enemy202)&&r->resource_bytes>=0xc90&&
       r->motion_offset==u32(r->resource+0xc88)&&r->sequence_candidate_offset==u32(r->resource+0xc8c))
     b.borrowed_sequence_resource=player_borrowed_sequence_resource;
   }
  }
  gh_actor_motion_status e;gh_actor_motion_call *call=&s->player_motion_call;
  if(call->active&&!call->complete){
   /* Retry the same original invocation after a late native frontier. */
   if(call->current!=&s->player_motion||call->motion_offset!=r->motion_offset||call->candidate_offset!=r->sequence_candidate_offset||
      call->start_frame_bits!=r->start_frame_bits||call->blend_frames!=r->blend_frames||call->flags!=r->flags||call->release_previous!=r->release_previous_sequence)
    return GH_PLAYER_INIT_ARGUMENT;
   e=gh_actor_motion_call_step_002a8578(call);if(frontier)*frontier=call->frontier;
  }else if(s->player_motion.bound&&s->player_motion.complete){
   e=gh_actor_motion_call_open_parameters_002a8578(call,&s->player_motion,&b,r->motion_offset,r->sequence_candidate_offset,
    r->start_frame_bits,r->blend_frames,r->flags,r->release_previous_sequence);
   if(!e)e=gh_actor_motion_call_step_002a8578(call);if(frontier)*frontier=call->frontier;
  }else{
   /* Constructor's first Begin has no old native sequence. */
   if(!r->release_previous_sequence){if(frontier)*frontier=0x2a8578;return GH_PLAYER_INIT_UNSUPPORTED;}
   e=gh_actor_motion_begin_parameters_002a8578(&s->player_motion,&b,r->motion_offset,r->sequence_candidate_offset,r->start_frame_bits,r->blend_frames,r->flags);
   if(frontier)*frontier=s->player_motion.frontier;
  }
 return !e?GH_PLAYER_INIT_OK:e==GH_ACTOR_MOTION_UNSUPPORTED?GH_PLAYER_INIT_UNSUPPORTED:e==GH_ACTOR_MOTION_BOUNDS?GH_PLAYER_INIT_BOUNDS:GH_PLAYER_INIT_CALLEE;
}
static gh_player_init_status player_motion_advance(void*p,const gh_player_motion_request*r,uint32_t*frontier){
 gh_game_services*s=p;if(!player_motion_request_matches(s,r)||!r->rate)return GH_PLAYER_INIT_ARGUMENT;
 int ended=0;gh_actor_motion_status e=gh_actor_motion_step_00157c18(&s->player_motion,*r->rate,GH_STATIC_BINARY32_REFERENCE,&ended,frontier);
 return !e?GH_PLAYER_INIT_OK:e==GH_ACTOR_MOTION_UNSUPPORTED?GH_PLAYER_INIT_UNSUPPORTED:e==GH_ACTOR_MOTION_BOUNDS?GH_PLAYER_INIT_BOUNDS:GH_PLAYER_INIT_CALLEE;
}
static gh_player_frame_status player_frame_motion_advance(void*p,const gh_player_motion_request*r,int*ended,uint32_t*frontier){
 gh_game_services*s=p;if(!ended||!player_motion_request_matches(s,r)||!r->rate)return GH_PLAYER_FRAME_ARGUMENT;
 gh_actor_motion_status e=gh_actor_motion_step_00157c18(&s->player_motion,*r->rate,GH_STATIC_BINARY32_REFERENCE,ended,frontier);
 return !e?GH_PLAYER_FRAME_OK:e==GH_ACTOR_MOTION_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE;
}
static gh_player_init_status player_motion_solve(void*p,const gh_player_motion_request*r,uint32_t*frontier){
 gh_game_services*s=p;if(!player_motion_request_matches(s,r)||!s->player_motion.complete)return GH_PLAYER_INIT_ARGUMENT;
 gh_motion_solve_bindings b={.model=&s->player_model,.work=s->b.work,.actors=&s->scene_tables,
  .ik_globals=s->b.motion_ik_globals,.atan_coeff=s->b.camera_envelope?s->b.camera_envelope->atan_coeff:NULL};
 gh_actor_motion_status e=gh_actor_motion_solve_00152a20(&s->player_motion_solve,&b,GH_STATIC_BINARY32_REFERENCE,frontier);
 return !e?GH_PLAYER_INIT_OK:e==GH_ACTOR_MOTION_UNSUPPORTED?GH_PLAYER_INIT_UNSUPPORTED:e==GH_ACTOR_MOTION_BOUNDS?GH_PLAYER_INIT_BOUNDS:GH_PLAYER_INIT_CALLEE;
}
static gh_r100_init_status room_r100_task_exec(void*,uint32_t,int32_t,uint32_t*);
static gh_player_abort_status stop_player_abort_voice(void *context,uint32_t handle,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s->b.voices||!frontier)return GH_PLAYER_ABORT_ARGUMENT;
 const gh_voice_status status=gh_se_voice_stop_actor_002cbba0(s->b.voices,handle);
 *frontier=status?gh_se_voice_frontier(s->b.voices):0;
 return !status?GH_PLAYER_ABORT_OK:status==GH_VOICE_UNSUPPORTED?GH_PLAYER_ABORT_UNSUPPORTED:GH_PLAYER_ABORT_CALLEE;
}

static gh_player_abort_status exit_player_roulette(void *context,uint32_t handle,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!handle||handle>8||!frontier)return GH_PLAYER_ABORT_ARGUMENT;
 const gh_action_prompt *prompt;
 if(gh_action_button_prompt(&s->action_buttons,(gh_action_link){GH_ACTION_LINK_PROMPT,handle-1},&prompt)||
    prompt->kind!=3||prompt->life!=0x32||(prompt->flags&0x201u)!=1)
  return GH_PLAYER_ABORT_UNSUPPORTED;
 if(prompt->unknown35==1)gh_game_cockpit_roulette_flag(s->cockpit,0x20000000u);
 const gh_action_set_status status=gh_action_button_reset_entry_001f7228(&s->action_buttons,handle-1,frontier);
 return !status?GH_PLAYER_ABORT_OK:GH_PLAYER_ABORT_CALLEE;
}

static gh_soft_event_status room_soft_player_abort(void*p,uint32_t*frontier){
 gh_game_services*s=p;gh_player_abort_bindings b={.player=&s->title_player,.sound=s->b.sound_control,
  .action_exit_001f6f10=exit_player_roulette,.se_stop_002cbba0=stop_player_abort_voice,.context=s};
 gh_player_abort_status e=gh_game_player_abort_00126770(&s->soft_player_abort,&b);
 if(frontier)*frontier=s->soft_player_abort.frontier;
 return !e?GH_SOFT_EVENT_OK:e==GH_PLAYER_ABORT_UNSUPPORTED?GH_SOFT_EVENT_UNSUPPORTED:GH_SOFT_EVENT_CALLEE;
}
static gh_r100_script_status room_r100_register_other(void*p,uint32_t entry,int32_t argument,uint32_t*frontier){
 gh_r100_init_status e=room_r100_task_exec(p,entry,argument,frontier);
 return !e?GH_R100_SCRIPT_OK:e==GH_R100_INIT_UNSUPPORTED?GH_R100_SCRIPT_UNSUPPORTED:GH_R100_SCRIPT_CALLEE;
}
static gh_game_event_status room_soft_end_camera_pose(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s->b.camera_follow){*frontier=0x13b9b8;return GH_EVENT_UNSUPPORTED;}
 gh_camera_status status=gh_game_camera_reset_pose_0013b9b8(s->b.camera_follow,s->b.init,frontier);
 return !status?GH_EVENT_OK:status==GH_CAMERA_UNSUPPORTED?GH_EVENT_UNSUPPORTED:GH_EVENT_CALLEE;
}
static gh_game_event_status room_soft_end_camera_switch(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 *frontier=0x138d40;
 gh_camera_status status=gh_game_camera_restore_00138d40(s->b.init);
 if(!status)*frontier=0;
 return status?GH_EVENT_CALLEE:GH_EVENT_OK;
}
static gh_game_event_status room_soft_end_camera_both(void *context,uint32_t *frontier)
{
 gh_game_event_status status=room_soft_end_camera_pose(context,frontier);
 return status?status:room_soft_end_camera_switch(context,frontier);
}
static gh_game_event_status room_soft_end_clear(void *context,const gh_title_player_view *player,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(player!=&s->title_player.view)return GH_EVENT_ARGUMENT;
 const gh_player_abort_bindings abort={.player=&s->title_player,.sound=s->b.sound_control};
 const gh_event_clear_bindings b={.event=s->b.event,.config=s->b.event_config,.init=s->b.init,
  .pools=&s->pools,.room_objects=s->room_objects,.player_abort=&abort,
  .camera_reset_0013b9b8_then_00138d40=room_soft_end_camera_both,.context=s};
 return gh_game_services_event_player_clear(s,&b,frontier);
}
static gh_game_event_status room_soft_end_enemies(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 gh_actor_motion_status status=gh_enemy_ems_unsuspend_002948e8(s->enemies,s->b.init,frontier);
 return !status?GH_EVENT_OK:status==GH_ACTOR_MOTION_UNSUPPORTED?GH_EVENT_UNSUPPORTED:GH_EVENT_CALLEE;
}
static gh_game_event_status room_soft_end_object(void *context,uint32_t handle,gh_title_player_view *out,uint32_t *frontier)
{
 gh_game_services *s=context;
 gh_game_services_status status=gh_game_services_actor_view(s,handle,out);
 *frontier=status?0x14fd98:0;
 return !status?GH_EVENT_OK:status==GH_SERVICES_FRONTIER?GH_EVENT_UNSUPPORTED:GH_EVENT_CALLEE;
}
static gh_event_start_bindings room_soft_objects(gh_game_services *s)
{
 return (gh_event_start_bindings){.event=s->b.event,.config=s->b.event_config,.work=s->b.work,
  .tables=&s->scene_tables,.pools=&s->pools,.meshes=&s->meshes,.object_view=room_soft_end_object,.context=s};
}

static gh_soft_event_status room_soft_start_enemies(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 gh_actor_motion_status status=gh_enemy_ems_set_suspend_002948e8(s->enemies,s->b.init,1,frontier);
 return !status?GH_SOFT_EVENT_OK:status==GH_ACTOR_MOTION_UNSUPPORTED?GH_SOFT_EVENT_UNSUPPORTED:GH_SOFT_EVENT_CALLEE;
}

static gh_soft_event_status room_soft_start_effects(void *context,uint32_t *frontier)
{
 const gh_event_start_bindings objects=room_soft_objects(context);
 return gh_soft_event_suspend_effects_002fa470(&objects,frontier);
}

static const gh_title_player_view *room_soft_player_weapon(gh_game_services *s)
{
 if(gh_om376_paper_room_supported(s->b.work->room)&&s->r105_paper.stage==6){
  const gh_om_object *paper=s->r105_paper.create.object;
  const gh_title_player_view *player=&s->title_player.view;
  if(paper&&paper->registered&&paper->runtime_created&&paper->runtime_kind==0x376&&
     player->bytes&&player->size>=0x6ac&&u32(player->bytes+0x6a8)==paper->handle)
   return &paper->view;
 }
 return s->player_weapon.current?s->player_weapon.current->weapon:NULL;
}

/* EventEnv update and release use the same hand-held OM as the soft-event
 * player path, including R002's room-local recreation from the paper flag. */
static const gh_event_weapon_slot *room_event_weapon_slot(gh_game_services *s)
{
 if(!s->player_weapon.known||s->player_weapon.current)return &s->player_weapon;
 gh_om_object *paper=s->r105_paper.create.object;
 if(!paper||room_soft_player_weapon(s)!=&paper->view||!paper->initialization||
    s->r105_paper.player!=&s->player_model)return &s->player_weapon;
 gh_actor_model *model=&paper->initialization->model;
 if(!model->ready||model->root.bytes!=paper->view.bytes||model->external_parent!=&s->player_model||
    model->external_owner!=paper||model->external_parent_index!=2)return &s->player_weapon;
 s->event_paper_attachment=(gh_event_weapon_attachment){.weapon=&paper->view,.weapon_model=model,
   .parent=&s->title_player.view,.parent_model=&s->player_model,.parent_part=2};
 s->event_paper_slot=(gh_event_weapon_slot){.known=1,.current=&s->event_paper_attachment};
 return &s->event_paper_slot;
}


static gh_soft_event_status room_soft_start_player(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 const gh_title_player_view *const links[4]={
  s->work5f8?&s->work5f8->object.view:NULL,NULL,NULL,
  room_soft_player_weapon(s)};
 const uint8_t known_mask=s->player_weapon.known?15:7;
 return gh_soft_event_suspend_player_0012c7d0(&s->title_player.view,links,known_mask,frontier);
}

static gh_r100_script_status room_r100_start_soft(void *context,gh_soft_event_start *state,
 unsigned kind,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!state||!frontier)return GH_R100_SCRIPT_ARGUMENT;
 *frontier=0x2c39b0;
 if(kind!=0&&kind!=4)return GH_R100_SCRIPT_UNSUPPORTED;
 const gh_event_start_bindings objects=room_soft_objects(s);
 const gh_soft_event_kind0_bindings kind0={.room_objects=&objects,.suspend_enemies=room_soft_start_enemies,
  .suspend_effects=room_soft_start_effects,.suspend_player=room_soft_start_player};
 const gh_soft_event_bindings bindings={
  .scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},.work=s->b.work,
  .player_abort_00126770=room_soft_player_abort,.context=s,.kind0=&kind0};
 gh_soft_event_status status=gh_scenario_start_soft_event_002c39b0(state,&bindings,(uint8_t)kind);
 *frontier=status?(state->frontier?state->frontier:0x2c39b0):0;
 return !status?GH_R100_SCRIPT_OK:status==GH_SOFT_EVENT_UNSUPPORTED?GH_R100_SCRIPT_UNSUPPORTED:GH_R100_SCRIPT_CALLEE;
}

static gh_r100_script_status room_r100_set_camera(void *context,gh_room_camera_start *state,
 const char *name,uint32_t *frontier)
{
 gh_game_services *s=context;
 *frontier=0x2c3ed8;
 if(!s->b.motion_camera||!s->b.display)return GH_R100_SCRIPT_UNSUPPORTED;
 gh_room_camera_bindings b={
  .scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},.init=s->b.init,
  .motion=s->b.motion_camera,.work=s->b.work,
  .display={&s->b.display->screen_width,&s->b.display->screen_height_bits,
   &s->b.display->pixel_aspect_bits,&s->b.display->initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE}};
 if(gh_game_room_pack_bundle(&s->room_pack,&b.room)){*frontier=0x31ce38;return GH_R100_SCRIPT_CALLEE;}
 if(!b.motion->camera.constructed){
  gh_camera_status status=gh_game_motion_camera_construct_00138be8(b.motion,GH_CAMERA_NATIVE_BINARY32_REFERENCE);
  if(status){*frontier=0x138be8;return GH_R100_SCRIPT_CALLEE;}
 }
 int started;
 gh_camera_status status=gh_game_room_camera_start_002c3ed8(state,&b,name,&started,frontier);
 /* Original REL2B18 ignores the returned started flag. */
 return !status?GH_R100_SCRIPT_OK:status==GH_CAMERA_UNSUPPORTED?GH_R100_SCRIPT_UNSUPPORTED:GH_R100_SCRIPT_CALLEE;
}

static gh_r100_script_status room_program_se_handle(gh_game_services *s,int16_t program,uint32_t *out,uint32_t *frontier)
{
 *frontier=0x2cb8a0;
 const gh_sound_scene *scene=s->b.sound_scene;
 if(!s->b.voices||!scene||!scene->ready||scene->control!=s->b.sound_control||
    scene->registry!=s->b.audio_registry||!gh_audio_token_complete(scene->registry,scene->bank2))
  return GH_R100_SCRIPT_UNSUPPORTED;
 gh_voice_status status=gh_se_voice_bind_external_adx(s->b.voices,s->b.assets->dvd->disc,
     scene->control,s->b.boot_elf,s->b.boot_elf_bytes);
 if(!status)status=gh_se_voice_bind_origin_seh(s->b.voices,scene->seh.bytes,scene->seh.size);
 uint32_t handle=0;
 /* R702 2:BE has one alternate (SES+21). Consume one 31CFE0
  * draw before resolving the mono AFD pair and waiting on its handle. */
 if (!status && s->b.work && s->b.work->room == 0x702 && program == 0xbe) {
   uint8_t entry[48];
   uint32_t choice;
   if (gh_audio_get_program(s->b.audio_registry, 2, program, 0, entry) != GH_AUDIO_OK || entry[0x21] != 1) {
     *frontier = 0x374cb8;
     return GH_R100_SCRIPT_UNSUPPORTED;
   }
   if (!s->b.init || gh_game_mt_next_0030f348(&s->b.init->random, &choice)) {
     *frontier = 0x31cfe0;
     return GH_R100_SCRIPT_CALLEE;
   }
   program = (int16_t)(program + (choice & 1));
 }
 if(!status)status=gh_se_voice_request_origin(s->b.voices,2,program,-1,-1,0,0,&handle);
#ifdef GH_NATIVE_STARTUP_QA
 if(s->qa_r105_exit_fixture&&s->b.work->room==0x105)
  fprintf(stderr,"CPU_R105_NATIVE_SE program=%04x handle=%u status=%d\n",(unsigned)program,handle,status);
#endif
 if(!status){*out=handle;*frontier=0;return GH_R100_SCRIPT_OK;}
 const uint32_t original=gh_se_voice_frontier(s->b.voices);
 if(original)*frontier=original;
 return status==GH_VOICE_UNSUPPORTED?GH_R100_SCRIPT_UNSUPPORTED:GH_R100_SCRIPT_CALLEE;
}

static gh_r100_script_status room_r100_program_se(void *context,int16_t program,uint32_t *frontier)
{
 uint32_t handle=0;
 return room_program_se_handle(context,program,&handle,frontier);
}

static gh_game_event_status room_soft_end_player(void *context,const gh_title_player_view *player,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(player!=&s->title_player.view||!s->player_weapon.known)return GH_EVENT_ARGUMENT;
 const gh_soft_player_suspend_links links={.child_5f8=s->work5f8?&s->work5f8->object.view:NULL,
  .weapon_6a8=room_soft_player_weapon(s),.known_mask=15};
 return gh_soft_player_unsuspend_0012c7d0(player,&links,frontier);
}
static gh_game_event_status room_soft_end_effects(void *context,uint32_t *frontier)
{
 const gh_event_start_bindings objects=room_soft_objects(context);
 gh_soft_event_status status=gh_soft_event_set_effect_suspend_002fa470(&objects,0,frontier);
 return !status?GH_EVENT_OK:status==GH_SOFT_EVENT_UNSUPPORTED?GH_EVENT_UNSUPPORTED:GH_EVENT_CALLEE;
}

static gh_r100_script_status room_r100_end_live_soft(void *context,gh_soft_event_end *state,uint32_t *frontier)
{
 gh_game_services *s=context;
 const gh_event_start_bindings objects=room_soft_objects(s);
 const gh_soft_end_bindings bindings={
  .scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},.work=s->b.work,
  .current_player=&s->title_player.view,.room_objects=&objects,.player_clear_0012c418=room_soft_end_clear,
  .camera_pose_0013b9b8=room_soft_end_camera_pose,.camera_switch_00138d40=room_soft_end_camera_switch,
  .effect_unsuspend_002fa470=room_soft_end_effects,.enemies_unsuspend_002948e8=room_soft_end_enemies,
  .player_unsuspend_0012c7d0=room_soft_end_player,.context=s};
 gh_game_event_status status=gh_scenario_end_soft_event_002c3c10(state,&bindings,frontier);
 return !status?GH_R100_SCRIPT_OK:status==GH_EVENT_UNSUPPORTED?GH_R100_SCRIPT_UNSUPPORTED:GH_R100_SCRIPT_CALLEE;
}

static gh_r100_script_status room_r100_end_soft(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 return room_r100_end_live_soft(s,&s->r100_soft_end,frontier);
}

static gh_game_event_status room_reserved_event_end_soft(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 gh_r100_script_status status=room_r100_end_live_soft(s,&s->r003_soft_end,frontier);
 return status==GH_R100_SCRIPT_OK?GH_EVENT_OK:
  status==GH_R100_SCRIPT_UNSUPPORTED?GH_EVENT_UNSUPPORTED:GH_EVENT_CALLEE;
}

static gh_door_status room_event_begin_jump(void *context,uint16_t room,const float position[3],
 float yaw,uint8_t kind,uint32_t flags,uint8_t force,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s->b.begin_event_room_jump){*frontier=0x2c4548;return GH_DOOR_UNSUPPORTED;}
 const gh_door_status status=s->b.begin_event_room_jump(s->b.event_room_context,room,position,yaw,kind,flags,force,frontier);
#ifdef GH_NATIVE_STARTUP_QA
 if(s->qa_r105_exit_fixture&&s->b.work->room==0x105&&room==2&&s->b.event_reserve){
  const gh_event_reserve_work *reserve=s->b.event_reserve;
  fprintf(stderr,"CPU_R105_JUMP_ROOM room=%u status=%d reserve=%04x/%u/%08x\n",
   room,status,reserve->destination_room,reserve->mode,reserve->flags);
 }
#endif
 return status;
}

/* R300 REL01A0 checks saved chair state before enemy placement. */
static gh_scene_status room_r300_preinit(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!frontier||!s->module.bound||s->module.room!=0x300)return GH_SCENE_ARGUMENT;
 const gh_r100_roof_bindings query={.pools=&s->pools,.room=&s->room_state,
  .object_view=room_r100_om_view,.context=s};
 static const char *const names[]={"chair2","chair3"};
 *frontier=0;
 for(unsigned i=0;i<2;++i){
  int broken;
  if(gh_r100_roof_is_broken_002c5168(&query,names[i],&broken,frontier)){
   if(!*frontier)*frontier=0x2c5168;
   return GH_SCENE_CALLEE;
  }
  if(broken&&gh_enemy_set_data_appearance_00295458(&s->room_state,(uint16_t)(11-i),0)){
   *frontier=0x295458;return GH_SCENE_CALLEE;
  }
 }
 return GH_SCENE_OK;
}

static gh_scene_status room_reserved_event_init(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 const gh_scene_scenario_view scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
 const gh_r003_bindings bindings={
  .module=&s->module,.heap=s->b.assets->heap,.disc=s->b.assets->dvd->disc,.scenario=scenario,
  .threads=s->scenario_threads,.reserve=s->b.event_reserve,
  .soft={.scenario=scenario,.work=s->b.work,.player_abort_00126770=room_soft_player_abort,.context=s},
  .play={.event=s->b.event,.config=s->b.event_config,.work=s->b.work,.player=&s->title_player.view,
   .fade=s->b.fade,.display=s->b.display,.elf=s->b.boot_elf,.elf_bytes=s->b.boot_elf_bytes},
  .end_soft=room_reserved_event_end_soft,.begin_jump=room_event_begin_jump,.context=s};
 const int r002=gh_r002_interlude_room(s->b.work->room),r110=s->b.work->room==0x110;
 gh_r003_status status=r110?gh_r110_event_init_000001a0(&s->r003,&bindings):r002?gh_r002_event_init_000001a0(&s->r003,&bindings):
  gh_r003_event_init_000001a0(&s->r003,&bindings);
 *frontier=status?(s->r003.frontier?s->r003.frontier:0x1a0):0;
 if(status){
  s->frontier=*frontier;
  s->frontier_module_code=s->r003.frontier?0:r110?14:r002?6:3;
 }
 return !status?GH_SCENE_OK:status==GH_R003_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
}

static gh_scene_status room_reserved_move(void *context,uint32_t *frontier)
{
 const gh_game_services *s=context;
 if(!s||!s->r003.initialized||(!gh_r002_interlude_room(s->module.room)&&s->module.room!=0x110)||s->module.move_offset!=0x208)
  return GH_SCENE_ARGUMENT;
 if(frontier)*frontier=0;
 /* R002/R004/R008/R110 Move entries return with JR RA / NOP. */
 return GH_SCENE_OK;
}

static gh_scene_status room_r003_move(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 const gh_r003_status status=gh_r003_move_flags_000003d8(&s->r003,&s->om_factory,
  &s->b.init->random,s->b.frame_random,room_r100_om_view,s,frontier);
 if(!status)return GH_SCENE_OK;
 s->frontier=*frontier?*frontier:s->module.move_offset;
 s->frontier_module_code=s->frontier<0x100000?3:0;
 return status==GH_R003_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
}

static gh_scene_status room_r105_status(gh_game_services *s,gh_scene_status status,uint32_t *frontier)
{
 if(!status)return GH_SCENE_OK;
 s->frontier=*frontier;
 s->frontier_module_code=*frontier&&*frontier<0x100000?4:0;
 return status;
}

static gh_player_frame_status release_player_paper(void *context,const gh_title_player_view *player,
 gh_core_save_view save,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||player!=&s->title_player.view||!gh_om376_paper_room_supported(s->b.work->room))
  return GH_PLAYER_FRAME_ARGUMENT;
 const gh_scene_placement_status status=gh_om376_release_paper_001cf6e0(&s->r105_paper,player,save,frontier);
 return !status?GH_PLAYER_FRAME_OK:status==GH_PLACE_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE;
}

static gh_game_services_status bind_scene_om_factory(gh_game_services *s)
{
 if(s->om_factory.bound)return GH_SERVICES_OK;
 gh_scene_dynamic_status dynamic=gh_scene_dynamic_bind(&s->dynamic_objects,&s->scene_tables,s->b.assets->heap);
 if(dynamic)return fail(s,GH_SERVICES_ASSET,0x12ead8,dynamic);
 s->om_shapes=(gh_hitarea_shape_bindings){.pairs=&s->collision_pairs,.math=s->b.math_globals,.policy=GH_STATIC_BINARY32_REFERENCE};
 s->om_effects=(gh_effect_create_bindings){.storage=player_effect_storage(s),.work=s->b.work,
  .random=s->b.init?&s->b.init->random:NULL,
  .atan_coeff=s->b.camera_envelope?s->b.camera_envelope->atan_coeff:NULL};
 s->om_initializer=(gh_om_initializer_bindings){.work=s->b.work,.packet_heap=s->b.assets->heap,
  .effects=&s->om_effects,
  .fog_rgb=s->world_light.scalar+4,.init=s->b.init,.elf=s->b.boot_elf,.elf_bytes=s->b.boot_elf_bytes,
  .shapes=&s->om_shapes,.dynamic=&s->dynamic_objects,.door_shared=s->b.door_shared,
  .player=&s->title_player.view,.solids=&s->collision_solids,.save=s->b.save,.room_state=&s->room_state};
 gh_om_factory_bindings bindings={.pools=&s->pools,.work=s->b.work,.room_state=&s->room_state,
  .objects=s->objects,.room_objects=s->room_objects,.factory_serial=s->b.factory_serial,
  .resources=&s->object_resources,.initializer=&s->om_initializer};
 const gh_room_vector *registry=NULL;
 if(gh_room_registry_view(&s->pools,0x754c58,&registry))
  return fail(s,GH_SERVICES_ASSET,0x30fb70,GH_POOL_ARGUMENT);
 gh_scene_placement_status status=gh_om_factory_bind(&s->om_factory,&bindings,registry->capacity);
 return status?fail(s,GH_SERVICES_ASSET,0x30fb70,status):GH_SERVICES_OK;
}

static gh_scene_status room_r105_paper(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 const gh_scene_placement_status status=gh_om376_set_paper_0012c8d8(&s->r105_paper,
  &s->om_factory,&s->player_model,s->b.save,&s->scene_tables,&s->r100.collision,frontier);
 if(!status)return GH_SCENE_OK;
 return status==GH_PLACE_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
}

static gh_player_init_status restore_player_paper(void *context,const gh_title_player_view *player,
 uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!frontier||!gh_om376_paper_room_supported(s->b.work->room)||player!=&s->title_player.view||
    s->player_model.root.bytes!=player->bytes)return GH_PLAYER_INIT_UNSUPPORTED;
 /* Original 107F58 can create paper before the OMS placement loop. The
  * typed factory has to own that same object through the later loop. */
 gh_game_services_status status=bind_scene_om_factory(s);
 if(status){*frontier=s->frontier;return GH_PLAYER_INIT_CALLEE;}
 const gh_scene_status paper=room_r105_paper(s,frontier);
 return !paper?GH_PLAYER_INIT_OK:paper==GH_SCENE_UNSUPPORTED?GH_PLAYER_INIT_UNSUPPORTED:GH_PLAYER_INIT_CALLEE;
}

static gh_r100_init_status room_r100_collision(void *,const char *,int,uint32_t *);

static gh_scene_status room_r105_omsub(void *context,uint8_t *room_work,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(room_work!=s->r105.work.pointer){*frontier=0x5f8;return GH_SCENE_ARGUMENT;}
 return gh_r105_gate_000005f8(&s->r105,&s->om_factory,room_r100_om_view,room_r100_collision,s,frontier);
}

static gh_r100_script_status room_r100_camera_ended(void *,int *,uint32_t *);
static gh_r100_script_status room_r100_checkpoint(void *,uint32_t *);
static gh_scene_status room_r105_tutorial(void *context,uint32_t *frontier);

static gh_scene_status room_r105_goto_player(void *context,uint8_t stamp,const float position[3],
 uint32_t *frontier)
{
 gh_game_services *s=context;
 const gh_actor_motion_status status=gh_enemy_ems_set_stamp_goto_00295f80(s->enemies,
  s->b.init,stamp,position,2,0,frontier);
 return !status?GH_SCENE_OK:status==GH_ACTOR_MOTION_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
}

static gh_scene_status room_r105_jump_unsuspend(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 const gh_game_event_status status=room_soft_end_player(s,&s->title_player.view,frontier);
 return status==GH_EVENT_OK?GH_SCENE_OK:
  status==GH_EVENT_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
}

static gh_scene_status room_r105_mount_player(void *context,const uint32_t position[3],
 uint32_t *frontier)
{
 gh_game_services *s=context;
 *frontier=0x12ce60;
 const gh_title_player_view *aux=s->player_tail.active_child&&s->player_tail.child_original_return?
  &s->player_child.object.view:NULL;
 if(gh_title_player_set_script_position_0012ce60(&s->title_player.view,aux,position))
  return GH_SCENE_UNSUPPORTED;
 *frontier=0;
 return GH_SCENE_OK;
}

static gh_scene_status room_r105_refresh_mounted_player(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 *frontier=0x149eb8;
 if(gh_actor_model_update_hierarchy_00149eb8(&s->player_model,GH_STATIC_BINARY32_REFERENCE)){
  if(s->player_model.frontier)*frontier=s->player_model.frontier;
  return GH_SCENE_CALLEE;
 }
 *frontier=0;
 return GH_SCENE_OK;
}

static gh_scene_status room_r105_init(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
#ifdef GH_NATIVE_STARTUP_QA
 /* The controlled exit starts from the original saved-open gate branch. */
 if(s->qa_r105_exit_fixture&&!s->qa_r105_exit_pose_applied&&!s->r105.stage&&
    s->room_state.active&&s->room_state.size>=8)
  s->room_state.active[7]|=0x10;
#endif
 const gh_r105_room_bindings bindings={
  .module=&s->module,.heap=s->b.assets->heap,.work=s->b.work,.room=&s->room_state,
  .scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},
  .threads=s->scenario_threads,.at=&s->scene_at,.init=s->b.init,
  .player=&s->title_player.view,.save=s->b.save,.paper_0012c8d8=room_r105_paper,
  .omsub_000005f8=room_r105_omsub,.tutorial_000003b8=room_r105_tutorial,
  .goto_player_00295f80=room_r105_goto_player,.context=s,.enemies=&s->enemies,
  .start_soft_event=room_r100_start_soft,.set_room_camera=room_r100_set_camera,
  .gate_factory=&s->om_factory,.object_view=room_r100_om_view,.program_se=room_r100_program_se,
  .random=&s->b.init->random,.camera_ended=room_r100_camera_ended,
  .end_soft_event=room_r100_end_live_soft,.collision=room_r100_collision,
  .buttons=&s->action_buttons,.jump_unsuspend_player=room_r105_jump_unsuspend,
  .place_mounted_player=room_r105_mount_player,.refresh_mounted_player=room_r105_refresh_mounted_player,
  .fade=s->b.fade,.display=s->b.display,.reserve=s->b.event_reserve,.request_room=room_event_begin_jump};
 const gh_scene_status result=gh_r105_initialize_000001a8(&s->r105,&bindings);
 *frontier=result?(s->r105.frontier?s->r105.frontier:0x1a8):0;
 return room_r105_status(s,result,frontier);
}

static gh_scene_status room_r102_status(gh_game_services *s,uint32_t *frontier,
 uint32_t entry,gh_scene_status status)
{
 *frontier=entry;s->frontier=entry;
 s->frontier_module_code=entry&&entry<0x100000?7:0;
 return status;
}

static gh_scene_status room_r102_register_followups(gh_game_services *s,uint32_t *frontier);
static gh_scene_status room_r102_prepare_om094(gh_game_services *s,uint32_t *frontier);
static gh_scene_status room_r102_finish_init(gh_game_services *s,uint32_t *frontier);
static gh_scene_status room_r102_start_task(gh_game_services *,gh_native_task_entry,int32_t,
 uint32_t callsite,int32_t *output_slot,uint32_t *frontier);
static void room_r102_area11_followup_23b8(void *,int32_t);

static gh_scene_status room_r102_init(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 gh_scene_status status=gh_r102_room_init_prefix_000001a8(&s->r102,&s->module,
  s->b.assets->heap,&s->om_factory,frontier);
 if(status)return room_r102_status(s,frontier,*frontier,status);
 status=gh_r102_room_prepare_om046_000002b8(&s->r102,
  room_r100_om_view,room_r100_collision,s,frontier);
 if(status==GH_SCENE_UNSUPPORTED&&*frontier==0x2f8){
  const gh_r102_om046_bindings task={
   .scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},
   .threads=s->scenario_threads,.room=&s->room_state,.object_view=room_r100_om_view,
   .set_collision=room_r100_collision,.context=s
  };
  status=gh_r102_room_register_om046_00000898(&s->r102,&task,frontier);
  if(!status){*frontier=0x348;status=GH_SCENE_UNSUPPORTED;}
 }
 if(status==GH_SCENE_UNSUPPORTED&&*frontier==0x348){
  status=gh_r102_room_hide_om095_00000348(&s->r102,room_r100_om_view,s,frontier);
  if(!status){*frontier=0x370;status=GH_SCENE_UNSUPPORTED;}
 }
 if(status==GH_SCENE_UNSUPPORTED&&*frontier==0x370){
  const gh_r102_area11_bindings task={
   .scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},
   .threads=s->scenario_threads,.room=&s->room_state,.init=s->b.init,.areas=&s->scene_at,
   .enemies=&s->enemies,.player=&s->title_player.view,
   .saved_route=room_r102_area11_followup_23b8,.saved_context=s
  };
  status=gh_r102_room_register_area11_00002508(&s->r102,&task,frontier);
  if(!status){*frontier=0x384;status=GH_SCENE_UNSUPPORTED;}
 }
 if(status==GH_SCENE_UNSUPPORTED&&*frontier==0x384){
  status=room_r102_register_followups(s,frontier);
  if(!status){*frontier=0x428;status=GH_SCENE_UNSUPPORTED;}
 }
 if(status==GH_SCENE_UNSUPPORTED&&*frontier==0x428){
  status=room_r102_prepare_om094(s,frontier);
  if(status)return room_r102_status(s,frontier,*frontier,status);
  status=gh_r102_room_create_mount_00000488(&s->r102,frontier);
  if(status)return room_r102_status(s,frontier,*frontier,status);
  status=gh_r102_room_preload_00000520(&s->r102,frontier);
  if(status)return room_r102_status(s,frontier,*frontier,status);
  status=room_r102_finish_init(s,frontier);
 }
 return room_r102_status(s,frontier,*frontier,status);
}

static gh_scene_status room_r102_move(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 gh_room_state *room=&s->room_state;
 if(!room->active||room->size<0x1610)
  return room_r102_status(s,frontier,0x670,GH_SCENE_ARGUMENT);
 if(!(u32(room->active+4)&0x00400000u)){
  const gh_r100_roof_bindings query={.pools=&s->pools,.room=room,
   .object_view=room_r100_om_view,.context=s};
  int broken;
  uint32_t pc=0;
  const gh_r100_script_status status=gh_r100_roof_is_broken_002c5168(&query,"om057",&broken,&pc);
  if(status)return room_r102_status(s,frontier,pc?pc:0x2c5168,
     status==GH_R100_SCRIPT_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE);
  if(broken==1){
   if(gh_enemy_set_data_appearance_00295458(room,0x0b,0))
    return room_r102_status(s,frontier,0x295458,GH_SCENE_CALLEE);
   w32(room->active+4,u32(room->active+4)|0x00400000u);
  }
 }
 return room_r102_status(s,frontier,0,GH_SCENE_OK);
}

static gh_scene_status r101_stop(gh_game_services *s,uint32_t *frontier,uint32_t pc)
{
 *frontier=pc;s->frontier=pc;s->frontier_module_code=pc<0x100000?5:0;
 return GH_SCENE_UNSUPPORTED;
}

/* Original displayOmLayer, following the canonical 754C58 identity. */
static gh_scene_status room_r101_om_layer(gh_game_services *s,unsigned layer,int show)
{
 const gh_room_vector *objects;
 if(gh_room_registry_view(&s->pools,0x754c58,&objects))return GH_SCENE_CALLEE;
 for(uint32_t i=0;i<objects->count;++i){
  uint32_t handle=u32((const uint8_t *)objects->allocation.pointer+4*i);
  gh_r100_om_view actor;
  if(room_r100_om_view(s,handle,&actor,NULL)||actor.size<0x300)
   return GH_SCENE_CALLEE;
  const unsigned type=actor.bytes[0x2fe]|(unsigned)actor.bytes[0x2ff]<<8;
  if(type>=0x300&&type<0x500&&actor.bytes[0x2fd]==layer){
   const uint32_t flags=u32(actor.bytes+0x250);
   w32((uint8_t *)actor.bytes+0x250,show?flags&~2u:flags|2u);
  }
 }
 return GH_SCENE_OK;
}

static int room_live_enemy_count(gh_game_services *s,uint32_t *count)
{
 const gh_game_init_state *init=s->b.init;
 *count=0;
 if(!init->enemy_top)return 0;
 unsigned index=0;
 while(index<64&&init->enemy_top!=init->enemies+index*20)++index;
 uint64_t visited=0;
 while(index!=UINT8_MAX){
  if(index>=64||(visited&(UINT64_C(1)<<index)))return 1;
  visited|=UINT64_C(1)<<index;
  const gh_game_title_player *actor=init->enemy_actors[index];
  index=init->enemy_next[index];
  if(!actor)continue;
  if(!actor->view.bytes||actor->view.size<0x642)return 1;
  const uint8_t *raw=actor->view.bytes;
  const unsigned kind=raw[0x2fe]|(unsigned)raw[0x2ff]<<8;
  if(kind<0x200||kind>=0x2a0)continue;
  if((s->b.work->room==0x300||s->b.work->room==0x304)&&raw[0x614]==1)continue; /* R300 REL1950/R304 REL3F8 */
  int dead;
  if(gh_r100_enemy_dead_0028fb38(&s->room_state,actor,&dead))return 1;
  *count+=!dead;
 }
 return 0;
}

static void room_count_defeated_opponents(gh_game_services *s,void *work,uint32_t *fault)
{
 if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK)return;
 uint32_t count;
 if(room_live_enemy_count(s,&count)){
  *fault=0x28fb38;return;
 }
 uint8_t *saved_count=s->room_state.active+0x1610;
 const uint32_t initial=count+u32(saved_count);
 w32(work,initial);
 for(;;){
  if(room_live_enemy_count(s,&count)){
   *fault=0x28fb38;return;
  }
  w32(saved_count,u32(work)-count);
  if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK)return;
 }
}

static void room_r101_counter(void *context,int32_t argument)
{
 gh_game_services *s=context;
 (void)argument;
 room_count_defeated_opponents(s,s->r101_work.pointer,&s->r101_task_frontier);
}

static void room_r102_counter(void *context,int32_t argument)
{
 gh_game_services *s=context;
 (void)argument;
 /* REL2A50/2B00 use the same list, exclusion range and RoomSave free[0]. */
 room_count_defeated_opponents(s,s->r102.work.pointer,&s->r102.task_frontier);
}

static int room_r102_area_inside(gh_game_services *s,uint32_t area,int *inside)
{
 gh_at_native_unit unit;
 if(gh_scene_at_find_id_002c3118(&s->scene_at,area,&unit)){
  s->r102.task_frontier=0x2c3118;return 1;
 }
 if(unit.bytes&&unit.size<0x54){s->r102.task_frontier=0x2c0ed0;return 1;}
 *inside=unit.bytes&&(u32(unit.bytes+0x50)&0x80000000u);
 return 0;
}

static int room_r102_sleep(gh_game_services *s)
{
 if(gh_task_threads_sleep(s->scenario_threads,1)==GH_THREAD_OK)return 0;
 s->r102.task_frontier=0x2d5aa0;
 return 1;
}

static void room_r102_reinforce_2720(void *context,int32_t argument)
{
 gh_game_services *s=context;
 (void)argument;
 for(;;){
  int inside;
  if(room_r102_area_inside(s,0x14,&inside))return;
  if(inside&&(u32(s->room_state.active+4)&0x80000000u))break;
  if(room_r102_sleep(s))return;
 }
 const uint8_t stamps[]={0x15,0x16};
 for(unsigned i=0;i<2;++i){
  gh_enemy_ems_set_call call={0};
  gh_game_title_player *actor;
  uint32_t frontier=0;
  if(gh_enemy_ems_set_002952d0(s->enemies,&call,stamps[i],&actor,&frontier)){
   s->r102.task_frontier=frontier?frontier:0x2952d0;return;
  }
  w32(s->r102.work.pointer,u32(s->r102.work.pointer)+1);
 }
 if(!s->title_player.view.alias_f0){s->r102.task_frontier=0x27f0;return;}
 float position[3];
 memcpy(position,s->title_player.view.alias_f0,sizeof(position));
 for(unsigned i=0;i<2;++i){
  uint32_t frontier=0;
  if(gh_enemy_ems_set_stamp_goto_00295f80(s->enemies,s->b.init,stamps[i],position,2,0,&frontier)){
   s->r102.task_frontier=frontier?frontier:0x295f80;return;
  }
 }
}

static void room_r102_mount_2868(void *context,int32_t argument)
{
 gh_game_services *s=context;
 (void)argument;
 uint8_t *flags=s->room_state.active+4;
 for(;;){
  if(u32(flags)&0x10000000u){
   int inside;
   if(room_r102_area_inside(s,0x15,&inside))return;
   if(inside)break;
  }
  if(room_r102_sleep(s))return;
 }
 w32(flags,u32(flags)|0x00800000u);
 (void)gh_r102_room_mount_reinforcements_00002900(&s->r102,&s->r102.task_frontier);
}

static int room_r600_mount_registered(gh_game_services *,gh_om_object *);
static gh_object_step_status room_mount_spawn(gh_game_services *s,uint8_t stamp,
 const float position[3],const float ground[3],uint32_t *frontier)
{
  /* Both rooms use 1A7F58. Keep resumable EMS work with the owner of the queue. */
  const int reinforcement = s->b.work->room == 0x600;
  gh_enemy_ems_set_call *spawn = reinforcement ? &s->r600_mount_spawn : &s->r102.mount_spawn;
  gh_game_title_player **pending = reinforcement ? &s->r600_mount_enemy : &s->r102.mount_enemy;
  uint8_t *step = reinforcement ? &s->r600_mount_step : &s->r102.mount_spawn_step;
  if (!*step) {
    gh_game_title_player *spawned;
    if (gh_enemy_ems_set_002952d0(s->enemies, spawn, stamp, &spawned, frontier)) {
      if (!*frontier)
        *frontier = 0x2952d0;
      return GH_OBJSTEP_UNSUPPORTED;
    }
    if (gh_enemy_manager_get_00290868(s->b.init, stamp, pending)) {
      *frontier = 0x290868;
      return GH_OBJSTEP_UNSUPPORTED;
    }
    *step = 1;
  }
 if(spawn->stamp!=stamp){*frontier=0x1a7f58;return GH_OBJSTEP_ARGUMENT;}
 gh_game_title_player *actor=*pending;
 if(*step==1){
  if(actor){
   uint32_t handle=0;
   if(gh_enemy_ems_handle_for_actor(s->enemies,actor,&handle)||!handle){
    *frontier=0x2959b0;return GH_OBJSTEP_UNSUPPORTED;
   }
   if(gh_enemy_ems_set_position_00276228(s->enemies,handle,position,frontier))return GH_OBJSTEP_UNSUPPORTED;
   gh_enemy_ems_live live;
   if(gh_enemy_ems_live_at(s->enemies,handle,&live)||live.actor!=actor||!live.model||
      gh_actor_model_update_hierarchy_00149eb8(live.model,GH_STATIC_BINARY32_REFERENCE)){
    *frontier=0x149eb8;return GH_OBJSTEP_UNSUPPORTED;
   }
  }
  *step=2;
 }
 if(*step==2){
  if(gh_enemy_ems_start_stamp_action_00295ce8(s->enemies,s->b.init,stamp,frontier))
   return GH_OBJSTEP_UNSUPPORTED;
  *step=3;
 }
 if(*step==3){
  if(gh_enemy_ems_set_stamp_keep_00296070(s->enemies,s->b.init,stamp,ground,frontier))
   return GH_OBJSTEP_UNSUPPORTED;
  *step=4;
 }
 if(actor){
  if(!actor->view.bytes||actor->view.size<0x550){*frontier=0x295b80;return GH_OBJSTEP_ARGUMENT;}
  w32(actor->view.bytes+0x54c,0x41f00000u);
 }
 if(gh_enemy_set_data_position_00295380(&s->room_state,stamp,ground)){
  *frontier=0x295380;return GH_OBJSTEP_UNSUPPORTED;
 }
 if(gh_enemy_set_data_appearance_00295458(&s->room_state,stamp,0)){
  *frontier=0x295458;return GH_OBJSTEP_UNSUPPORTED;
 }
 *spawn=(gh_enemy_ems_set_call){0};
 *pending=NULL;
 *step=0;
 return GH_OBJSTEP_OK;
}

static gh_object_step_status room_mount_release_001a7f58(void *context,gh_om_object *mount,
 uint8_t *stage,uint32_t *frontier)
{
 gh_game_services *s=context;
 *frontier=0;
 const int reinforcement = s->b.work->room == 0x600;
 if (!mount || !mount->view.alias_f0 ||
     (reinforcement ? !room_r600_mount_registered(s, mount)
                    : (s->b.work->room != 0x102 || s->r102.mount.object != mount))) {
   *frontier = 0x1a7f58;
   return GH_OBJSTEP_ARGUMENT;
 }
 uint8_t *bytes=mount->view.bytes;
 const unsigned first=bytes[0x611];
 if(first>=16){*frontier=0x1a7f58;return GH_OBJSTEP_ARGUMENT;}
 if(!bytes[0x612]||!bytes[0x615])return GH_OBJSTEP_OK;
 if(!*stage){
  if(room_r100_program_se(s,0x33,frontier))return GH_OBJSTEP_UNSUPPORTED;
  *stage=1;
 }
 float position[3],ground[3];
 memcpy(position,mount->view.alias_f0,sizeof(position));
 memcpy(ground,position,sizeof(ground));
 memcpy(ground+1,bytes+0x61c,4);
 for(unsigned i=0;i<16&&bytes[0x612]&&bytes[0x615];++i){
  const unsigned index=(first+i)%16;
  uint8_t *stamp=bytes+0x600+index;
  if(*stamp==UINT8_MAX)continue;
  /* REL1578 queues four passes over stamps 1B..1E. Do not collapse
   * duplicates here. 2952D0 decides whether the actor already exists. */
  if (reinforcement ? (*stamp < 0x1b || *stamp > 0x1e) : (*stamp < 0x20 || *stamp > 0x22)) {
    *frontier = 0x2952d0;
    return GH_OBJSTEP_UNSUPPORTED;
  }
  const gh_object_step_status status = room_mount_spawn(s, *stamp, position, ground, frontier);
  if(status)return status;
  *stamp=UINT8_MAX;
  bytes[0x611]=(uint8_t)index;
  --bytes[0x612];
  --bytes[0x615];
 }
 return GH_OBJSTEP_OK;
}

static void room_r102_start_action_0798(void *context,int32_t argument)
{
 gh_game_services *s=context;
 (void)argument;
 do {
  if(room_r102_sleep(s))return;
  int inside;
  if(room_r102_area_inside(s,0x1b,&inside))return;
  if(inside)break;
 }while(1);
 gh_game_title_player *actor;
 if(gh_enemy_manager_get_00290868(s->b.init,10,&actor)){
  s->r102.task_frontier=0x295978;return;
 }
 if(!actor)return;
 int dead;
 if(gh_r100_enemy_dead_0028fb38(&s->room_state,actor,&dead)){
  s->r102.task_frontier=0x28fb38;return;
 }
 if(dead)return;
 if(actor->view.original_kind4ac==0x42c7f0){
  if(!actor->view.bytes||actor->view.size<0x16d4){s->r102.task_frontier=0x295f28;return;}
  if(u32(actor->view.bytes+0x16d0)&2u)return;
 }
 uint32_t frontier=0;
 if(gh_enemy_ems_start_stamp_action_00295ce8(s->enemies,s->b.init,10,&frontier))
  s->r102.task_frontier=frontier?frontier:0x295ce8;
}

static int room_r102_dead_stamp(gh_game_services *s,uint8_t stamp,int *dead)
{
 gh_game_title_player *actor;
 if(gh_enemy_manager_get_00290868(s->b.init,stamp,&actor)){
  s->r102.task_frontier=0x295978;return 1;
 }
 *dead=1;
 if(actor&&gh_r100_enemy_dead_0028fb38(&s->room_state,actor,dead)){
  s->r102.task_frontier=0x28fb38;return 1;
 }
 return 0;
}

/* SearchOM returns the canonical raw actor. Recover its registered handle
 * for the native model and ReleaseObj providers. */
/* 2C3E88 polls 2C3E40 before sleeping. Preserve the short circuit
 * on the system flag before reading the player's 12BAF0 state. */
static int room_wait_event_start_interval(gh_game_services *s,uint16_t frames,uint32_t *pc)
{
 for(;;){
  if(!(u32((const uint8_t *)s->b.work+0x5e4)&0x40000000u)){
   const gh_title_player_view *v=&s->title_player.view;
   if(!v->bytes||v->size<0x15f8){*pc=0x12baf0;return 1;}
   const uint8_t *actor=v->bytes;
   if((u32(actor+0x15f4)&0x400u)||(!actor[0x2f4]&&actor[0x2f5]<4))return 0;
  }
  if(gh_task_threads_sleep(s->scenario_threads,frames)!=GH_THREAD_OK){*pc=0x2d5aa0;return 1;}
 }
}

static int room_wait_event_start_ok_002c3e88(gh_game_services *s,uint32_t *pc)
{
 return room_wait_event_start_interval(s,1,pc);
}

static gh_om_object *room_registered_om(const gh_game_services *s,const gh_r100_om_view *actor)
{
 for(size_t i=0;i<s->om_factory.count;++i){
  gh_om_object *object=s->om_factory.objects+i;
  if(object->registered&&object->view.bytes==actor->bytes)return object;
 }
 return NULL;
}

static gh_actor_model *room_r102_om_model(gh_game_services *s,const gh_r100_om_view *actor)
{
 const gh_om_object *object=room_registered_om(s,actor);
 gh_actor_model *model=NULL;
 return object&&!gh_om_factory_model_at(&s->om_factory,object->handle,&model)?model:NULL;
}

static gh_scene_status room_r102_release_om094(gh_game_services *s,const gh_r100_om_view *actor,
 uint32_t call_address,uint32_t *frontier)
{
 const gh_om_object *object=room_registered_om(s,actor);
 if(!object||object->runtime_created||object->source.type!=0x356){
  *frontier=call_address;
  return GH_SCENE_UNSUPPORTED;
 }
 const gh_room_pool_status status=gh_om_retire_mark_00312708(&s->om_factory,object->handle,s->b.voices,frontier);
 if(status&&!*frontier)*frontier=call_address;
 return status?(status==GH_POOL_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE):GH_SCENE_OK;
}

#include "game_services_r102_gate_trace.inc"
static void room_r102_split_om094_0938(void *context,int32_t argument)
{
 gh_game_services *s=context;
 (void)argument;
 QA_R102_GATE(s,"split_begin",0,0,NULL);
 gh_r100_om_view found;
 uint32_t pc=0;
 if(gh_r100_find_om_0014fd98(&s->pools,room_r100_om_view,s,"om094",&found,&pc)){
  s->r102.task_frontier=pc?pc:0x14fd98;QA_R102_GATE(s,"split_exit",s->r102.task_frontier,-1,NULL);return;
 }
 if(room_r100_program_se(s,0x0e,&pc)){
  s->r102.task_frontier=pc?pc:0x2cb8a0;QA_R102_GATE(s,"split_exit",s->r102.task_frontier,-1,NULL);return;
 }
 if(!found.bytes){QA_R102_GATE(s,"split_no_om",0,0,NULL);return;}
 if(found.size<0x5bc){s->r102.task_frontier=0x1b7680;QA_R102_GATE(s,"split_exit",s->r102.task_frontier,-1,NULL);return;}
 uint8_t *actor=(uint8_t *)found.bytes;
 uint64_t key;
 memcpy(&key,actor+0x540,sizeof(key));
 uint32_t changed;
 if(gh_collision_scroll_set_key_enabled_001331b8(&s->scene_tables,&s->r100.collision,key,0,&changed)){
  s->r102.task_frontier=0x1331b8;QA_R102_GATE(s,"split_exit",s->r102.task_frontier,-1,NULL);return;
 }
 QA_R102_GATE(s,"collision_disabled",0,0,",\"key\":%llu,\"changed_triangles\":%u",(unsigned long long)key,changed);
 if(actor[0x2b4]>=2){
  gh_actor_model *model=room_r102_om_model(s,&found);
  const gh_actor_part *parts[2];
  if(!model||gh_actor_model_part_at(model,0,parts)||gh_actor_model_part_at(model,1,parts+1)||
     !parts[0]->bytes||!parts[1]->bytes||!parts[0]->alias_f0||!parts[1]->alias_f0){
   s->r102.task_frontier=0x14bfe0;QA_R102_GATE(s,"split_exit",s->r102.task_frontier,-1,NULL);return;
  }
  for(size_t i=0;i<2;++i)w32(parts[i]->bytes+0x154,u32(parts[i]->bytes+0x154)|0x10u);
  w32(actor+0x5b8,u32(actor+0x5b8)|8u);
  float initial;
  memcpy(&initial,parts[1]->alias_f0,sizeof(initial));
#ifdef GH_NATIVE_STARTUP_QA
  unsigned qa_step=0;
#endif
  QA_R102_GATE(s,"panels_begin",0,0,",\"left_x_bits\":%u,\"right_x_bits\":%u",u32(parts[0]->alias_f0),u32(parts[1]->alias_f0));
  for(;;){
   float left,right;
   memcpy(&left,parts[0]->alias_f0,sizeof(left));
   memcpy(&right,parts[1]->alias_f0,sizeof(right));
   if(!isfinite(left)||!isfinite(right)){s->r102.task_frontier=0xb10;QA_R102_GATE(s,"split_exit",s->r102.task_frontier,-1,NULL);return;}
   volatile const float distance=right-initial;
   if(distance>5.0f){QA_R102_GATE(s,"panels_end",0,0,",\"step\":%u,\"left_x_bits\":%u,\"right_x_bits\":%u",qa_step,u32(parts[0]->alias_f0),u32(parts[1]->alias_f0));break;}
   volatile const float next_left=left-0.1f,next_right=right+0.1f;
   left=next_left;right=next_right;
   memcpy(parts[0]->alias_f0,&left,sizeof(left));
   memcpy(parts[1]->alias_f0,&right,sizeof(right));
   QA_R102_GATE(s,"panels_move",0,0,",\"step\":%u,\"left_x_bits\":%u,\"right_x_bits\":%u",++qa_step,u32(parts[0]->alias_f0),u32(parts[1]->alias_f0));
   if(room_r102_sleep(s)){QA_R102_GATE(s,"split_exit",s->r102.task_frontier,-1,NULL);return;}
  }
 }
 w32(actor+0x5a0,u32(actor+0x5a0)|1u);
 const gh_scene_status retired=room_r102_release_om094(s,&found,0xbb8,&s->r102.task_frontier);
 QA_R102_GATE(s,"retire_mark",s->r102.task_frontier,retired,NULL);
 (void)retired;
 QA_R102_GATE(s,"split_end",s->r102.task_frontier,retired,NULL);
}

static void room_r102_gate_bf8(void *context,int32_t argument)
{
 gh_game_services *s=context;
 (void)argument;
 for(;;){
  int dead2,dead16;
  if(room_r102_dead_stamp(s,2,&dead2)||room_r102_dead_stamp(s,0x10,&dead16)){QA_R102_GATE(s,"gate_exit",s->r102.task_frontier,-1,NULL);return;}
  const uint32_t defeated=u32(s->room_state.active+0x1610);
  if(defeated>5&&defeated<=INT32_MAX&&(dead2||dead16)&&
     !(u32((const uint8_t*)s->b.work+0x5e4)&0x40000000u)){
   const gh_title_player_view *player=&s->title_player.view;
   if(!player->bytes||player->size<0x15f8){s->r102.task_frontier=0x12baf0;QA_R102_GATE(s,"gate_exit",s->r102.task_frontier,-1,NULL);return;}
   const uint8_t *actor=player->bytes;
   if((u32(actor+0x15f4)&0x400u)||(!actor[0x2f4]&&actor[0x2f5]<4)){
    int inside;
    if(room_r102_area_inside(s,0x0f,&inside)){QA_R102_GATE(s,"gate_exit",s->r102.task_frontier,-1,NULL);return;}
    if(inside){QA_R102_GATE(s,"trigger",0,0,",\"defeated\":%u,\"dead2\":%d,\"dead16\":%d,\"area_id\":15,\"player_state\":%u,\"player15f4\":%u",defeated,dead2,dead16,u32(actor+0x2f4),u32(actor+0x15f4));break;}
   }
  }
  if(room_r102_sleep(s)){QA_R102_GATE(s,"gate_exit",s->r102.task_frontier,-1,NULL);return;}
 }
 uint32_t pc=0;
 if(room_r100_checkpoint(s,&pc)){s->r102.task_frontier=pc?pc:0x2c05b0;QA_R102_GATE(s,"gate_exit",s->r102.task_frontier,-1,NULL);return;}
 uint8_t *flags=s->room_state.active+4;
 w32(flags,u32(flags)|0x20000000u);
 if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,10,1,&pc)){
  s->r102.task_frontier=pc?pc:0x2db2b0;QA_R102_GATE(s,"gate_exit",s->r102.task_frontier,-1,NULL);return;
 }
 gh_soft_event_start start={0};
 if(room_r100_start_soft(s,&start,0,&pc)){s->r102.task_frontier=pc?pc:0x2c39b0;QA_R102_GATE(s,"gate_exit",s->r102.task_frontier,-1,NULL);return;}
 gh_room_camera_start camera={0};
 if(room_r100_set_camera(s,&camera,"A00",&pc)){s->r102.task_frontier=pc?pc:0x2c3ed8;QA_R102_GATE(s,"gate_exit",s->r102.task_frontier,-1,NULL);return;}
 if(room_r102_start_task(s,room_r102_split_om094_0938,0,0xd54,NULL,&s->r102.task_frontier)){QA_R102_GATE(s,"gate_exit",s->r102.task_frontier,-1,NULL);return;}
 QA_R102_GATE(s,"split_task_started",0,0,NULL);
 if(room_r100_program_se(s,0x32,&pc)){s->r102.task_frontier=pc?pc:0x2cb8a0;QA_R102_GATE(s,"gate_exit",s->r102.task_frontier,-1,NULL);return;}
 const uint8_t stamps[]={0x19,0x1a,0x0a,0x13,0x3f};
 for(size_t i=0;i<sizeof(stamps);++i){
  gh_enemy_ems_set_call call={0};
  gh_game_title_player *actor;
  if(gh_enemy_ems_set_002952d0(s->enemies,&call,stamps[i],&actor,&pc)){
   s->r102.task_frontier=pc?pc:0x2952d0;QA_R102_GATE(s,"gate_exit",s->r102.task_frontier,-1,NULL);return;
  }
  QA_R102_GATE(s,"stamp_set",0,0,",\"stamp\":%u,\"actor_present\":%d",(unsigned)stamps[i],actor!=NULL);
  if(i<4)w32(s->r102.work.pointer,u32(s->r102.work.pointer)+1);
 }
 if(!s->title_player.view.alias_f0){s->r102.task_frontier=0x2db6b0;QA_R102_GATE(s,"gate_exit",s->r102.task_frontier,-1,NULL);return;}
 for(size_t i=0;i<2;++i){
  float destination[3];
  memcpy(destination,s->title_player.view.alias_f0,sizeof(destination));
  if(gh_enemy_ems_set_stamp_goto_00295f80(s->enemies,s->b.init,stamps[i],destination,2,0,&pc)){
   s->r102.task_frontier=pc?pc:0x295f80;QA_R102_GATE(s,"gate_exit",s->r102.task_frontier,-1,NULL);return;
  }
 }
 for(;;){
  int ended;
  if(room_r100_camera_ended(s,&ended,&pc)){s->r102.task_frontier=pc?pc:0x2c4040;QA_R102_GATE(s,"gate_exit",s->r102.task_frontier,-1,NULL);return;}
  if(ended)break;
  if(room_r102_sleep(s)){QA_R102_GATE(s,"gate_exit",s->r102.task_frontier,-1,NULL);return;}
 }
 gh_soft_event_end end={0};
 const gh_r100_script_status ended=room_r100_end_live_soft(s,&end,&pc);
 if(ended)s->r102.task_frontier=pc?pc:0x2c3c10;
 QA_R102_GATE(s,"gate_end",s->r102.task_frontier,ended,NULL);
}

static gh_scene_status room_r102_start_task(gh_game_services *s,gh_native_task_entry entry,
 int32_t argument,uint32_t callsite,int32_t *output_slot,uint32_t *frontier)
{
 const gh_scene_scenario_view scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
 int32_t slot;
 uint32_t pc=0;
 const gh_scenario_exec_status status=gh_scenario_exec_002c3890(scenario,s->scenario_threads,
  -1,entry,s,argument,&slot,&pc);
 if(!status){
  if(output_slot)*output_slot=slot;
  *frontier=0;return GH_SCENE_OK;
 }
 *frontier=pc?pc:callsite;
 return status==GH_SCENARIO_EXEC_MISSING?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
}

/* REL1E00 refreshes cEmWrap::setMutekiTimer(5.0) once per Scenario visit. */
static void room_r102_invincible_1e00(void *context,int32_t stamp)
{
 gh_game_services *s=context;
 for(;;){
  gh_game_title_player *actor;
  if(gh_enemy_manager_get_00290868(s->b.init,(uint8_t)stamp,&actor)){
   s->r102.task_frontier=0x295978;return;
  }
  if(actor){
   if(!actor->view.bytes||actor->view.size<0x550){s->r102.task_frontier=0x295b80;return;}
   w32(actor->view.bytes+0x54c,0x40a00000);
  }
  if(room_r102_sleep(s))return;
 }
}

static int room_r102_intro_om099(gh_game_services *s,int beginning)
{
 gh_r100_om_view placed;
 uint32_t frontier=0;
 const gh_r100_script_status status=gh_r100_find_om_0014fd98(&s->pools,room_r100_om_view,s,
  "om099",&placed,&frontier);
 if(status){s->r102.task_frontier=frontier?frontier:0x14fd98;return 1;}
 if(!placed.bytes)return 0;
 const uint32_t offset=beginning?0x5b8:0x250;
 if(placed.size<offset+4){s->r102.task_frontier=beginning?0x1f00:0x21cc;return 1;}
 uint8_t *flags=(uint8_t *)placed.bytes+offset;
 w32(flags,u32(flags)|2u);
 return 0;
}

static int room_r102_set_lock_off(gh_game_services *s,uint8_t stamp,int enabled)
{
 uint32_t frontier;
 if(!gh_enemy_ems_set_stamp_lock_off_00295c10(s->b.init,stamp,enabled,&frontier))return 0;
 s->r102.task_frontier=frontier;
 return 1;
}

static int room_r102_intro_near(gh_game_services *s,int *near)
{
 gh_game_title_player *actor;
 if(gh_enemy_manager_get_00290868(s->b.init,2,&actor)){
  s->r102.task_frontier=0x295978;return 1;
 }
 const gh_title_player_view *player=&s->title_player.view;
 if(!player->bytes||player->size<0x108||!player->alias_f0||(actor&&!actor->view.alias_f0)){
  s->r102.task_frontier=0x1fb0;return 1;
 }
 gh_scene_ray_request ray={.mask=7};
 if(actor)memcpy(ray.from,actor->view.alias_f0,16); /* Otherwise original zero vector at 747B00. */
 memcpy(ray.to,player->alias_f0,16);
 const float x=ray.from[0]-ray.to[0],y=ray.from[1]-ray.to[1],z=ray.from[2]-ray.to[2];
 const float square=(x*x+y*y)+z*z;
 *near=0;
 if(square<900.0f){
  float yaw;
  memcpy(&yaw,player->bytes+0x104,sizeof(yaw));
  float threshold;
  const uint32_t threshold_bits=0x3dfa35dd;
  memcpy(&threshold,&threshold_bits,sizeof(threshold));
  int inside;
  uint32_t arc_frontier=0;
  if(gh_player_target_inside_arc_002da2d0(s->b.boot_elf,s->b.boot_elf_bytes,ray.to,ray.from,
    yaw,threshold,&inside,&arc_frontier)){
   s->r102.task_frontier=arc_frontier?arc_frontier:0x2da2d0;return 1;
  }
  if(inside){
   int hit;
   uint32_t frontier=0;
   if(gh_scene_ray_query_00131e10(&s->scene_tables,&ray,&hit,&frontier)){
    s->r102.task_frontier=frontier?frontier:0x131e10;return 1;
   }
   if(!hit){*near=1;return 0;}
  }
 }
 if(square<196.0f){
  ray.flags=0x14;
  int hit;
  uint32_t frontier=0;
  if(gh_scene_ray_query_00131e10(&s->scene_tables,&ray,&hit,&frontier)){
   s->r102.task_frontier=frontier?frontier:0x131e10;return 1;
  }
  *near=!hit;
 }
 return 0;
}

/* 296370 finds the authentic event, enters soft event kind4, then lets the
 * scene scheduler drive cEvent until the original bit0 clears. */
static int room_play_event_wait(gh_game_services *s,int32_t number,uint32_t *frontier)
{
 char path[32];
 if(gh_game_event_resource_path_00297540(number,path)){*frontier=0x296370;return 1;}
 size_t index;
 const gh_disc_error found=gh_disc_find(s->b.assets->dvd->disc,path,&index);
 if(found==GH_DISC_NOT_FOUND)return 0;
 if(found){*frontier=0x2011f8;return 1;}
 while(u32((const uint8_t *)s->b.work+0x5e4)&0x10u)if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK){*frontier=0x2d5aa0;return 1;}
 const gh_soft_event_bindings soft={
  .scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},.work=s->b.work,
  .player_abort_00126770=room_soft_player_abort,.context=s};
 gh_soft_event_start start={0};
 if(gh_scenario_start_soft_event_002c39b0(&start,&soft,4)){
  *frontier=start.frontier?start.frontier:0x2c39b0;return 1;
 }
 const gh_event_play_start_bindings play={.event=s->b.event,.config=s->b.event_config,
  .work=s->b.work,.player=&s->title_player.view,.fade=s->b.fade,.display=s->b.display,
  .elf=s->b.boot_elf,.elf_bytes=s->b.boot_elf_bytes};
 uint32_t pc=0;
 if(gh_game_event_play_start_00296458(&play,number,&pc)){
  *frontier=pc?pc:0x296458;return 1;
 }
 while(s->b.event->fields.flags&1u)if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK){*frontier=0x2d5aa0;return 1;}
 gh_soft_event_end end={0};
 if(room_r100_end_live_soft(s,&end,&pc)){
  *frontier=pc?pc:0x2c3c10;return 1;
 }
 return 0;
}

static int room_r102_play_event_wait(gh_game_services *s,int32_t number)
{
 return room_play_event_wait(s,number,&s->r102.task_frontier);
}

static void room_r102_area11_followup_23b8(void *context,int32_t argument)
{
 gh_game_services *s=context;
 (void)argument;
 uint8_t *flags=s->room_state.active+4;
 if(!(u32(flags)&0x01000000u))return;
 for(;;){
  int inside;
  if(room_r102_area_inside(s,0x0b,&inside))return;
  if(inside)break;
  if(room_r102_sleep(s))return;
 }
 w32(flags,u32(flags)|0x01000000u);
 gh_at_native_unit unit;
 float destination[3]={0};
 if(gh_scene_at_find_id_002c3118(&s->scene_at,0x19,&unit)||
    gh_scene_at_center_002c0e78(unit,destination)){
  s->r102.task_frontier=0x2c2a48;return;
 }
 uint32_t pc=0;
 if(gh_enemy_ems_set_stamp_goto_00295f80(s->enemies,s->b.init,0x17,destination,2,0,&pc)){
  s->r102.task_frontier=pc?pc:0x295f80;return;
 }
 if(gh_task_threads_sleep(s->scenario_threads,30)){
  s->r102.task_frontier=0x2d5aa0;return;
 }
 if(!s->title_player.view.alias_f0){s->r102.task_frontier=0x2db6b0;return;}
 memcpy(destination,s->title_player.view.alias_f0,sizeof(destination));
 if(gh_enemy_ems_set_stamp_goto_00295f80(s->enemies,s->b.init,7,destination,2,0,&pc))
  s->r102.task_frontier=pc?pc:0x295f80;
}

static void room_r102_poison_0ff8(void *context,int32_t argument)
{
 gh_game_services *s=context;
 (void)argument;
 int32_t defense_slot;
 uint32_t *frontier=&s->r102.task_frontier;
 if(room_r102_start_task(s,room_r102_invincible_1e00,0x11,0x1044,&defense_slot,frontier))return;
 gh_game_title_player *actor;
 if(gh_enemy_manager_get_00290868(s->b.init,0x11,&actor)){
  *frontier=0x290868;return;
 }
 if(actor){
  if(!actor->view.bytes||actor->view.size<0x54c||actor->view.original_vtable214!=0x448ca0){
   *frontier=0x289068;return;
  }
  memcpy(actor->view.bytes+0x2f4,(const uint8_t[4]){0,5,0,0},4);
 }
 if(s->room_state.size<0x1618){*frontier=0x2bf108;return;}
 uint8_t *counter=s->room_state.active+0x1614;
 uint8_t *flags=s->room_state.active+4;
 w32(counter,0);
 for(;;){
  const uint32_t elapsed=u32(counter)+1;
  w32(counter,elapsed);
  if(elapsed>=12600)break;
  gh_game_title_player *live;
  if(gh_enemy_manager_get_00290868(s->b.init,0x11,&live)){
   *frontier=0x295978;return;
  }
  if(live){
   if(!live->view.bytes||live->view.size<0x54c){*frontier=0x295e00;return;}
   int16_t maximum;
   memcpy(&maximum,live->view.bytes+0x548,sizeof(maximum));
   volatile const float factor=(float)(12600u-elapsed)/12600.0f;
   int16_t remaining=(int16_t)((float)maximum*factor);
   if(remaining>=maximum)remaining=maximum;
   memcpy(live->view.bytes+0x54a,&remaining,sizeof(remaining));
  }
  if(u32(flags)&0x04000000u)break;
  if(room_r102_sleep(s))return;
 }
 if(!(u32(flags)&0x04000000u)){
  if(gh_enemy_manager_get_00290868(s->b.init,0x11,&actor)){
   *frontier=0x290868;return;
  }
  if(actor){
   if(!actor->view.bytes||actor->view.size<0x54c||actor->view.original_vtable214!=0x448ca0){
    *frontier=0x289080;return;
   }
   memcpy(actor->view.bytes+0x54a,(const uint8_t[2]){0,0},2);
   memcpy(actor->view.bytes+0x2f4,(const uint8_t[4]){0,5,2,0},4);
  }
  w32(flags,u32(flags)|0x08000000u);
 }
 if(defense_slot>=0&&gh_task_threads_cancel(s->scenario_threads,defense_slot))
  *frontier=0x2d59f0;
}

static int room_r102_area_center(gh_game_services *s,uint32_t id,float center[3])
{
 gh_at_native_unit unit;
 if(gh_scene_at_find_id_002c3118(&s->scene_at,id,&unit)||gh_scene_at_center_002c0e78(unit,center)){
  s->r102.task_frontier=0x2c2a48;return 1;
 }
 return 0;
}

static int room_r102_set_scroll_collision(gh_game_services *s,uint8_t stamp,int enabled)
{
 gh_game_title_player *actor;
 if(gh_enemy_manager_get_00290868(s->b.init,stamp,&actor)){
  s->r102.task_frontier=0x295978;return 1;
 }
 if(actor){
  if(!actor->view.bytes||actor->view.size<0x5a4){s->r102.task_frontier=0x295e78;return 1;}
  uint8_t *flags=actor->view.bytes+0x5a0;
  w32(flags,enabled?u32(flags)&~4u:u32(flags)|4u);
 }
 return 0;
}

static int room_r102_goto_area(gh_game_services *s,uint32_t area,uint32_t mode,uint32_t timer)
{
 float center[3]={0};
 if(room_r102_area_center(s,area,center))return 1;
 uint32_t pc=0;
 if(gh_enemy_ems_set_stamp_goto_timed_00295f80(s->enemies,s->b.init,0x12,center,mode,1,timer,&pc)){
  s->r102.task_frontier=pc?pc:0x295f80;return 1;
 }
 return 0;
}

static int room_r102_wait_goto(gh_game_services *s,int check_om046)
{
 for(;;){
  int finished;
  if(gh_enemy_ems_check_stamp_goto_00296018(s->b.init,0x12,&finished)){
   s->r102.task_frontier=0x296018;return 1;
  }
  if(finished)return 0;
  if(check_om046){
   uint32_t pc=0;
   const gh_r100_roof_bindings query={.pools=&s->pools,.room=&s->room_state,
    .object_view=room_r100_om_view,.context=s};
   if(gh_r100_roof_is_broken_002c5168(&query,"om046",&finished,&pc)){
    s->r102.task_frontier=pc?pc:0x2c5168;return 1;
   }
   if(finished)return 0;
  }
  if(room_r102_sleep(s))return 1;
 }
}

static int room_r102_wait_route_area(gh_game_services *s,uint32_t area,uint32_t flag)
{
 for(;;){
  int inside;
  if(room_r102_area_inside(s,area,&inside))return 1;
  if(inside||(u32((const uint8_t *)s->b.work+0x5ec)&flag))return 0;
  if(room_r102_sleep(s))return 1;
 }
}

/* Original OM094 part2 angular step in REL1220; the normal OM dispatcher
 * consumes the same part transform after each Scenario visit. */
static void room_r102_turn_om094_1220(void *context,int32_t opening)
{
 gh_game_services *s=context;
 gh_r100_om_view found;
 uint32_t pc=0;
 if(gh_r100_find_om_0014fd98(&s->pools,room_r100_om_view,s,"om094",&found,&pc)){
  s->r102.task_frontier=pc?pc:0x14fd98;return;
 }
 if(!found.bytes)return;
 if(found.size<0x2b5){s->r102.task_frontier=0x12b0;return;}
 if(found.bytes[0x2b4]<3)return;
 const uint32_t step_bits=opening==1?0xbeb2b8c2u:0x3eb2b8c2u;
 const uint32_t limit_bits=opening==1?0xbfc90fdbu:0;
 float delta,limit;
 memcpy(&delta,&step_bits,sizeof(delta));memcpy(&limit,&limit_bits,sizeof(limit));
 for(;;){
  gh_actor_model *model=room_r102_om_model(s,&found);
  const gh_actor_part *part;
  if(!model||gh_actor_model_part_at(model,2,&part)||!part->bytes){
   s->r102.task_frontier=0x14bfe0;return;
  }
  uint8_t *rotation=part->bytes+0x100;
  float angle;
  memcpy(&angle,rotation,sizeof(angle));
  if(!isfinite(angle)){s->r102.task_frontier=0x1300;return;}
  volatile float next=angle+delta;
  if(opening==1?next<limit:next>limit){w32(rotation,limit_bits);return;}
  angle=next;
  memcpy(rotation,&angle,sizeof(angle));
  if(room_r102_sleep(s))return;
 }
}

/* REL1BDC checks the original chair's break state before positioning the
 * runner. The retail caller measures horizontal distance only. */
static int room_r102_finish_route_chair(gh_game_services *s)
{
 uint32_t pc=0;
 int broken;
 const gh_r100_roof_bindings query={.pools=&s->pools,.room=&s->room_state,
  .object_view=room_r100_om_view,.context=s};
 if(gh_r100_roof_is_broken_002c5168(&query,"om058",&broken,&pc)){
  s->r102.task_frontier=pc?pc:0x2c5168;return 1;
 }
 if(broken)return 0;
 gh_game_title_player *runner;
 if(gh_enemy_manager_get_00290868(s->b.init,0x12,&runner)){
  s->r102.task_frontier=0x290868;return 1;
 }
 if(!runner)return 0;
 gh_r100_om_view chair;
 if(gh_r100_find_om_0014fd98(&s->pools,room_r100_om_view,s,"om058",&chair,&pc)){
  s->r102.task_frontier=pc?pc:0x14fd98;return 1;
 }
 const gh_om_object *object=room_registered_om(s,&chair);
 const gh_title_player_view *actor=&runner->view;
 if(!object||!object->view.alias_f0||!actor->alias_f0){s->r102.task_frontier=0x1c5c;return 1;}
 float origin[3],position[3];
 memcpy(origin,actor->alias_f0,sizeof(origin));
 memcpy(position,object->view.alias_f0,sizeof(position));
 const volatile float x=position[0]-origin[0],z=position[2]-origin[2];
 const volatile float xx=x*x,zz=z*z,distance=xx+zz;
 if(!isfinite(distance)){s->r102.task_frontier=0x1f7e28;return 1;}
 if(distance>2.25f)return 0;
 if(!actor->bytes||actor->size<0x16f0||actor->original_kind4ac!=0x42c7f0||
    u32(actor->bytes+0x564)!=0x20f||actor->bytes[0x640]!=0x12){
  s->r102.task_frontier=0x273678;return 1;
 }
 w32(actor->bytes+0x16ec,0);
 w32(actor->bytes+0x16d0,u32(actor->bytes+0x16d0)&~0x20000000u);
 memcpy(actor->bytes+0x490,position,sizeof(position));
 memcpy(actor->alias_f0,position,sizeof(position));
 w32(actor->bytes+0x104,u32(object->view.bytes+0x104));
 actor->bytes[0x1650]=5;
 w32(actor->bytes+0x2f4,0x00000100u);
 return 0;
}

static void room_r102_run_route_1710(gh_game_services *s)
{
 uint32_t pc=0;
 if(gh_enemy_ems_set_stamp_alpha_00296230(s->enemies,s->b.init,0x12,0,&pc)){
  s->r102.task_frontier=pc?pc:0x296230;return;
 }
 gh_game_title_player *actor;
 if(gh_enemy_manager_get_00290868(s->b.init,0x12,&actor)){
  s->r102.task_frontier=0x295978;return;
 }
 if(actor){
  if(!actor->view.bytes||actor->view.size<0x564){s->r102.task_frontier=0x295e38;return;}
  w32(actor->view.bytes+0x560,0x3bc);
 }
 if(gh_enemy_set_data_flags_00295498(&s->room_state,0x12,0)){
  s->r102.task_frontier=0x295498;return;
 }
 const uint32_t full_timer=0x497423feu;
 if(room_r102_goto_area(s,4,11,full_timer)||room_r102_wait_route_area(s,0x0c,0x80000000u)||
    room_r102_set_scroll_collision(s,0x12,1)||room_r102_goto_area(s,5,11,full_timer)||
    room_r102_wait_route_area(s,0x0e,0x40000000u)||room_r102_goto_area(s,0x0d,0,full_timer)||
    room_r102_wait_goto(s,1)||room_r102_goto_area(s,6,10,full_timer)||room_r102_wait_goto(s,0))return;
 int left;
 for(;;){
  int right;
  if(room_r102_area_inside(s,0x12,&right))return;
  if(right){left=0;break;}
  if(room_r102_area_inside(s,0x11,&left))return;
  if(left)break;
  if(room_r102_sleep(s))return;
 }
 const uint8_t first_stamp=left?0x1c:0x1e;
 for(uint8_t i=0;i<2;++i){
  gh_enemy_ems_set_call call={0};
  gh_game_title_player *spawned;
  if(gh_enemy_ems_set_002952d0(s->enemies,&call,(uint8_t)(first_stamp+i),&spawned,&pc)){
   s->r102.task_frontier=pc?pc:0x2952d0;return;
  }
  w32(s->r102.work.pointer,u32(s->r102.work.pointer)+1);
 }
 if(!left&&(room_r102_goto_area(s,8,0,full_timer)||room_r102_wait_goto(s,0)||
    room_r102_goto_area(s,9,0,full_timer)||room_r102_wait_goto(s,0)))return;
 if(room_r102_goto_area(s,7,11,full_timer)||room_r102_wait_goto(s,0)||
    room_r102_wait_route_area(s,0x13,0)||room_r102_goto_area(s,10,11,full_timer)||
    room_r102_wait_goto(s,0)||room_r102_finish_route_chair(s))return;
 uint8_t *flags=s->room_state.active+4;
 w32(flags,u32(flags)|0x10000000u);
 for(;;){
  int dead;
  if(room_r102_dead_stamp(s,0x12,&dead)||dead||room_r102_sleep(s))return;
 }
}

static void room_r102_saved_followup_1690(void *context,int32_t argument)
{
 gh_game_services *s=context;
 (void)argument;
 if(room_r102_sleep(s))return;
 uint32_t pc=0;
 if(gh_enemy_ems_set_stamp_alpha_00296230(s->enemies,s->b.init,0x12,0,&pc)){
  s->r102.task_frontier=pc?pc:0x296230;return;
 }
 float center[3]={0};
 if(room_r102_area_center(s,4,center))return;
 gh_game_title_player *actor;
 if(gh_enemy_manager_get_00290868(s->b.init,0x12,&actor)){
  s->r102.task_frontier=0x295978;return;
 }
 if(actor){
  uint32_t handle;
  if(gh_enemy_ems_handle_for_actor(s->enemies,actor,&handle)||!handle||
     gh_enemy_ems_set_position_00276228(s->enemies,handle,center,&pc)){
   s->r102.task_frontier=pc?pc:0x2959b0;return;
  }
  gh_enemy_ems_live live;
  if(gh_enemy_ems_live_at(s->enemies,handle,&live)||live.actor!=actor||!live.model||
     gh_actor_model_update_hierarchy_00149eb8(live.model,GH_STATIC_BINARY32_REFERENCE)){
   s->r102.task_frontier=0x149eb8;return;
  }
  if(!actor->view.bytes||actor->view.size<0x532){s->r102.task_frontier=0x295ee0;return;}
  actor->view.bytes[0x531]=4;
 }
 room_r102_run_route_1710(s);
}

static void room_r102_opening_followup_14c8(void *context,int32_t argument)
{
 gh_game_services *s=context;
 (void)argument;
 gh_game_title_player *actor;
 if(gh_enemy_manager_get_00290868(s->b.init,0x12,&actor)){
  s->r102.task_frontier=0x295978;return;
 }
 if(actor){
  if(!actor->view.bytes||actor->view.size<0x532){s->r102.task_frontier=0x295ee0;return;}
  actor->view.bytes[0x531]=4;
 }
 uint32_t pc=0;
 if(gh_enemy_ems_set_stamp_alpha_00296230(s->enemies,s->b.init,0x12,0,&pc)){
  s->r102.task_frontier=pc?pc:0x296230;return;
 }
 if(actor){
  if(actor->view.size<0x564){s->r102.task_frontier=0x295e38;return;}
  w32(actor->view.bytes+0x560,0x3bc);
 }
 if(room_r102_set_lock_off(s,0x12,1))return;
 if(gh_enemy_set_data_flags_00295498(&s->room_state,0x12,0)){
  s->r102.task_frontier=0x295498;return;
 }
 int32_t defense_slot;
 if(room_r102_start_task(s,room_r102_invincible_1e00,0x12,0x1544,&defense_slot,&s->r102.task_frontier))return;
 if(room_r102_goto_area(s,3,0,0x497423feu)||room_r102_set_scroll_collision(s,0x12,0)||
    room_r102_wait_goto(s,0))return;
 if(room_r102_start_task(s,room_r102_turn_om094_1220,1,0x15d0,NULL,&s->r102.task_frontier)||
    room_r102_goto_area(s,0x17,12,0x41f00000u)||room_r102_wait_goto(s,0))return;
 if(room_r102_start_task(s,room_r102_turn_om094_1220,0,0x1638,NULL,&s->r102.task_frontier))return;
 if(defense_slot>=0&&gh_task_threads_cancel(s->scenario_threads,defense_slot)){
  s->r102.task_frontier=0x2d59f0;return;
 }
 if(room_r102_set_lock_off(s,0x12,0))return;
 room_r102_run_route_1710(s);
}

static void room_r102_intro_1e40(void *context,int32_t argument)
{
 gh_game_services *s=context;
 (void)argument;
 if(room_r102_sleep(s)||room_r102_intro_om099(s,1))return;
 const uint8_t locked[]={2,0x10,0x12};
 for(size_t i=0;i<sizeof(locked);++i)if(room_r102_set_lock_off(s,locked[i],1))return;
 const uint8_t stamps[]={2,0x10,0x11,0x12};
 const uint32_t registrations[]={0x1f50,0x1f68,0x1f80,0x1f98};
 int32_t defense_slots[sizeof(stamps)];
 for(size_t i=0;i<sizeof(stamps);++i)
  if(room_r102_start_task(s,room_r102_invincible_1e00,stamps[i],registrations[i],&defense_slots[i],
     &s->r102.task_frontier))return;
 for(;;){
  int inside,near;
  if(room_r102_area_inside(s,0,&inside))return;
  if(inside)break;
  if(room_r102_intro_near(s,&near))return;
  if(near)break;
  if(room_r102_sleep(s))return;
 }
 if(gh_task_threads_sleep(s->scenario_threads,13)){
  s->r102.task_frontier=0x2d5aa0;return;
 }
 if(room_wait_event_start_ok_002c3e88(s,&s->r102.task_frontier))return;
 if(room_r102_intro_om099(s,0))return;
 if(!(u32((const uint8_t *)s->b.work+0x590)&0x200000u)&&room_r102_play_event_wait(s,0x1b))return;
 gh_r100_om_view placed;
 uint32_t frontier=0;
 if(gh_r100_find_om_0014fd98(&s->pools,room_r100_om_view,s,"om099",&placed,&frontier)){
  s->r102.task_frontier=frontier?frontier:0x2250;return;
 }
 if(placed.bytes){
  if(placed.size<0x5bc){s->r102.task_frontier=0x2260;return;}
  uint8_t *flags=(uint8_t *)placed.bytes;
  w32(flags+0x250,u32(flags+0x250)&~2u);
  w32(flags+0x5b8,u32(flags+0x5b8)&~2u);
 }
 if(gh_enemy_set_data_appearance_00295458(&s->room_state,2,0)){
  s->r102.task_frontier=0x295458;return;
 }
 if(room_r102_start_task(s,room_r102_area11_followup_23b8,0,0x22ac,NULL,&s->r102.task_frontier))return;
 uint8_t *flags=s->room_state.active+4;
 w32(flags,u32(flags)|0x80000000u);
 for(size_t i=0;i<sizeof(stamps);++i){
  if(defense_slots[i]>=0&&gh_task_threads_cancel(s->scenario_threads,defense_slots[i])){
   s->r102.task_frontier=0x2d59f0;return;
  }
 }
 for(size_t i=0;i<2;++i)if(room_r102_set_lock_off(s,stamps[i],0))return;
 for(size_t i=0;i<2;++i){
  gh_game_title_player *actor;
  if(gh_enemy_manager_get_00290868(s->b.init,stamps[i],&actor)){
   s->r102.task_frontier=0x295978;return;
  }
  if(actor&&actor->view.original_kind4ac==0x42c7f0&&
     gh_enemy_clear_set_flags_002736f8(&actor->view,&s->room_state,&s->r102.task_frontier))return;
 }
 if(room_r102_start_task(s,room_r102_opening_followup_14c8,0,0x2360,NULL,&s->r102.task_frontier))return;
 (void)room_r102_start_task(s,room_r102_poison_0ff8,0,0x2374,NULL,&s->r102.task_frontier);
}

static void room_r102_ticket_wait_1d48(void *context,int32_t argument)
{
 gh_game_services *s=context;
 (void)argument;
 while(u32((const uint8_t *)s->b.work+0x610)!=0x3bc)if(room_r102_sleep(s))return;
 uint8_t *flags=s->room_state.active+4;
 w32(flags,u32(flags)|0x12000000u);
 if(gh_game_cockpit_set_ticket_visible(s->cockpit,1))s->r102.task_frontier=0x1da8;
}

static int room_message_inline_002c41c8(gh_game_services *s,uint16_t message,uint32_t *frontier)
{
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
 /* 2C40C8 with a NULL camera and inline mode0. 2C41C8 opens the room
  * message, enters mode2, then waits for the normal menu task to close it. */
 memcpy(scene.bytes+0xd8,&message,sizeof(message));
 w32(scene.bytes+0xdc,0);scene.bytes[0xe4]=scene.bytes[0xe5]=0;
 uint32_t pc=0;
 if(gh_scenario_message_open_002c42e0(scene,&s->scene_ui,s->b.work,message,&pc)){
  *frontier=pc?pc:0x2c42e0;return 1;
 }
 const gh_soft_event_bindings soft={.scenario=scene,.work=s->b.work,
  .player_abort_00126770=room_soft_player_abort,.context=s};
 gh_soft_event_start start={0};
 if(gh_scenario_start_soft_event_002c39b0(&start,&soft,2)){
  *frontier=start.frontier?start.frontier:0x2c39b0;return 1;
 }
 for(;;){
  int active;
  if(gh_scenario_message_active_002c4350(scene,&s->scene_ui,&active,&pc)){
   *frontier=pc?pc:0x2c4350;return 1;
  }
  if(!active)break;
  if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK){
   *frontier=0x2d5aa0;return 1;
  }
 }
 if(gh_scenario_message_close_002c4390(scene,&s->scene_ui,&pc)){
  *frontier=pc?pc:0x2c4390;return 1;
 }
 gh_soft_event_end end={0};
 if(room_r100_end_live_soft(s,&end,&pc)){
  *frontier=pc?pc:0x2c3c10;return 1;
 }
 return 0;
}

static int room_r102_create_ticket_0f7c(gh_game_services *s,const uint8_t *position)
{
 gh_om_object *ticket;
 uint32_t pc=0;
 if(gh_om_factory_create_0030fa98(&s->om_factory,&s->r102.ticket,0x3da,0xffff,&ticket)){
  s->r102.task_frontier=s->om_factory.frontier?s->om_factory.frontier:0x30fa98;return 1;
 }
 if(!ticket){s->r102.task_frontier=0x292650;return 1;}
 if(gh_om_factory_initialize_runtime_ticket_001c0128(&s->om_factory,ticket)){
  s->r102.task_frontier=s->om_factory.frontier?s->om_factory.frontier:0x1c0128;return 1;
 }
 float spawn[4];
 memcpy(spawn,position,sizeof(spawn));
 const volatile float raised=spawn[1]+0.5f;
 spawn[1]=raised;
 if(gh_om_r101_item_position_001c2630(ticket->initialization,(const uint8_t *)spawn)){
  s->r102.task_frontier=ticket->initialization->frontier?ticket->initialization->frontier:0x1c2630;return 1;
 }
 const gh_title_player_view *player=&s->title_player.view;
 if(!player->bytes||player->size<0x10c){s->r102.task_frontier=0x2db6b0;return 1;}
 memcpy(ticket->view.bytes+0x100,player->bytes+0x100,12);
 gh_actor_model *model;
 if(gh_om_factory_model_at(&s->om_factory,ticket->handle,&model)||
    gh_actor_model_update_hierarchy_00149eb8(model,GH_STATIC_BINARY32_REFERENCE)){
  s->r102.task_frontier=0x149eb8;return 1;
 }
 if(actor_sound_prepare(s,&s->om_sound,&pc)||!s->om_sound.bound){
  s->r102.task_frontier=pc?pc:0x2cba48;return 1;
 }
 const gh_motion_sound_request sound={.model=model,.actor=&ticket->view,.bank=0,.program=0xfa};
 uint32_t handle;
 if(gh_actor_attached_sound_motion(&s->om_sound,&sound,&handle,&pc)){
  s->r102.task_frontier=pc?pc:0x2cba48;return 1;
 }
 return 0;
}

static int room_r102_retire_ticket_source(gh_game_services *s,gh_game_title_player *source)
{
 uint8_t *room=s->room_state.active;
 if(!room||s->room_state.size<12||room[8]>64||12+(size_t)room[8]*24>s->room_state.size){
  s->r102.task_frontier=0x2befe8;return 1;
 }
 for(unsigned i=0;i<room[8];++i){
  uint8_t *row=room+12+(size_t)i*24;
  if(row[0x13]==0x11){row[0x14]=1;break;}
 }
 uint32_t handle,pc=0;
 if(gh_enemy_ems_handle_for_actor(s->enemies,source,&handle)||!handle){s->r102.task_frontier=0x295b38;return 1;}
 int removed;
 if(gh_enemy_ems_remove_00290770(s->enemies,&s->enemy_removal,handle,s->b.voices,&removed,&pc)){
  s->r102.task_frontier=pc?pc:0x290770;return 1;
 }
 s->enemy_removal=(gh_enemy_manager_remove){0};
 return 0;
}

static void room_r102_ticket_area_0eb8(void *context,int32_t argument)
{
 gh_game_services *s=context;
 (void)argument;
 uint8_t *flags=s->room_state.active+4;
 if(u32(flags)&0x08000000u){(void)room_message_inline_002c41c8(s,0x1001,&s->r102.task_frontier);return;}
 if(!(u32(flags)&0x02000000u)){(void)room_message_inline_002c41c8(s,0x1000,&s->r102.task_frontier);return;}
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
 uint32_t pc=0;
 if(gh_scenario_message_close_002c4390(scene,&s->scene_ui,&pc)){
  s->r102.task_frontier=pc?pc:0x2c4390;return;
 }
 if(gh_game_cockpit_set_ticket_visible(s->cockpit,0)){
  s->r102.task_frontier=0xf28;return;
 }
 w32(flags,u32(flags)|0x04000000u);
 if(room_r102_play_event_wait(s,0x1c))return;
 gh_game_title_player *source;
 if(gh_enemy_manager_get_00290868(s->b.init,0x11,&source)||!source||!source->view.alias_f0){
  s->r102.task_frontier=0x295ab8;return;
 }
 if(room_r102_create_ticket_0f7c(s,source->view.alias_f0)||room_r102_retire_ticket_source(s,source))return;
 gh_at_native_unit unit;
 if(gh_scene_at_find_id_002c3118(&s->scene_at,0x1a,&unit)||
    (unit.bytes&&unit.size<0x4f)){s->r102.task_frontier=0x2c2838;return;}
 if(unit.bytes){
  if(unit.bytes[0x4e])unit.bytes[0x3b]=unit.bytes[0x4e];
  unit.bytes[0x4e]=0;
  w32(unit.bytes+0x3c,0);
  unit.bytes[0x44]=0;
 }
}

static gh_scene_at_status room_r102_ticket_unit(gh_game_services *s,gh_at_native_unit *unit,uint32_t *frontier)
{
 if(s->b.work->room!=0x102){*frontier=0x2c2138;return GH_AT_UNSUPPORTED;}
 const gh_scene_at_status status=gh_scene_at_find_id_002c3118(&s->scene_at,0x1a,unit);
 if(status){*frontier=0x2c3118;return status;}
 if(!unit->bytes||unit->size!=0x9c||unit->bytes[0x35]!=2||unit->bytes[0x39]!=4||
    unit->bytes[0x3a]!=2||unit->bytes[0x3b]!=8||unit->bytes[0x44]!=0xff||
    u32(unit->bytes+0x3c)!=0xeb8||u32(unit->bytes+0x40)){
  *frontier=0x2c2138;return GH_AT_UNSUPPORTED;
 }
 return GH_AT_OK;
}

/* REL1208 and REL1340 use the same two outcomes. The second gate stores
 * the full carried balance in RoomSave free[2], independently of free[1]. */
typedef struct {
 uint16_t room,callback,message,deposit,save_call;
 uint8_t jump,required;
 uint32_t flag;
} stage2_gate;
static const stage2_gate stage2_gates[]={
 {0x200,0x1208,0x1000,0x1614,0x12b8,3,2,0x04000000u},
 {0x200,0x1340,0x1002,0x1618,0x13f0,2,3,0x02000000u},
 {0x204,0x17a8,0x1000,0,0x1878,2,1,0x40000000u},
 {0x205,0x300,0x1000,0x1610,0x3a4,1,2,0x80000000u},
 {0x300,0xc90,0x1000,0,0xce8,1,1,0x00800000u},
 {0x304,0x1788,0x1000,0,0x17e8,1,1,0},
 {0x303,0x2a8,0x1000,0,0x300,1,1,0}
};

/* R800 has generated default doors1/3/5 and an authored JMP7 which REL
 * replaces with328. Resolve the canonical unit before interpreting a button. */
static gh_scene_at_status room_r800_unit(gh_game_services *s,const void *identity,
 int gondola,gh_at_native_unit *unit,uint32_t *pc)
{
 *pc=0x2c2078;
 if(!s->b.work||s->b.work->room!=0x800||!s->module.bound||s->module.room!=0x800||
    !s->side_encounter_work.pointer||s->side_encounter_stage!=2)return GH_AT_UNSUPPORTED;
 for(unsigned index=0;index<8;index++){
  gh_at_native_unit u;if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,index,&u)){*pc=0x2c2ae0;return GH_AT_UNSUPPORTED;}
  const uint8_t *p=u.bytes;if(!p||p!=identity)continue;
  if((index==7)!=gondola||u.size!=0x9c||!(p[0x34]&1)||p[0x35]!=1||p[0x39]!=4||p[0x3a]!=0x20||p[0x3b]!=8||
     p[0x5e]||u32(p+0x70)||u32(p+0x74)||p[0x79]!=index||p[0x7a]||u32(p+0x40))return GH_AT_UNSUPPORTED;
  if(gondola){if(p[0x36]||p[0x37]||u32(p+0x3c)!=0x328||p[0x44]!=0xff)return GH_AT_UNSUPPORTED;}
  else if(p[0x36]!=0xff||p[0x37]!=0xff||u32(p+0x3c))return GH_AT_UNSUPPORTED;
  *unit=u;*pc=0;return GH_AT_OK;
 }
 return GH_AT_UNSUPPORTED;
}

static gh_scene_at_status room_r605_gate_unit(gh_game_services *s,const void *identity,gh_at_native_unit *unit,uint32_t *pc)
{
 *pc=0x2c2138;
 if(!s->b.work||s->b.work->room!=0x605||!s->module.bound||s->module.room!=0x605||
    s->side_boss_stage!=2||(!s->side_boss_work.pointer&&!s->side_boss_message_area.bytes))return GH_AT_UNSUPPORTED;
 if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,1,unit)){*pc=0x2c2ae0;return GH_AT_UNSUPPORTED;}
 const uint8_t *p=unit->bytes;
 if(!p||p!=identity||unit->size!=0x9c||!(p[0x34]&1)||p[0x35]!=1||p[0x36]||p[0x37]||
    p[0x39]!=4||p[0x3a]!=0x20||p[0x3b]!=8||u32(p+0x3c)!=0x540||u32(p+0x40)||p[0x44]!=0xff||
    p[0x5e]||p[0x5f]||u32(p+0x70)||u32(p+0x74)||p[0x79]!=1||p[0x7a])return GH_AT_UNSUPPORTED;
 *pc=0;return GH_AT_OK;
}
static void room_r605_closed_gate(void *context,int32_t argument)
{
 gh_game_services *s=context;uint32_t pc=0;
 if(argument||!s->room_state.active||s->room_state.size<8){pc=0x540;goto stopped;}
 if(!(u32(s->room_state.active+4)&0x40000000u))(void)room_message_inline_002c41c8(s,0x1000,&pc);
 stopped:if(pc&&!s->side_boss_frontier)s->side_boss_frontier=pc;
}
gh_scene_at_status gh_game_services_r605_action_offer(void *context,const gh_scene_at_task_request *request,uint32_t *pc)
{
 gh_game_services *s=context;if(!s||!request||!pc)return GH_AT_ARGUMENT;
 *pc=0x1f7858;if(!s->b.work||s->b.work->room!=0x605||!s->module.bound||s->module.room!=0x605)return GH_AT_UNSUPPORTED;
 if(request->entry_address!=0x2c2138)return gh_game_services_r103_action_offer(context,request,pc);
 *pc=0x1f7858;gh_at_native_unit unit;
 if(request->argument_mode!=2||request->raw_argument||request->group!=4||request->mode!=0x20||
    room_r605_gate_unit(s,request->unit.bytes,&unit,pc)||unit.handle!=request->unit.handle||unit.size!=request->unit.size)return GH_AT_UNSUPPORTED;
 const gh_action_set_request action={.priority=4,.life=0x20,.callback_id=0x2c2138,.argument=unit.bytes,.kind=2};int emitted;unsigned index;
 if(gh_action_button_set_001f7858(&s->action_buttons,&action,&emitted,&index,pc)){
  if(!*pc)*pc=0x1f7858;return GH_AT_UNSUPPORTED;
 }
 return GH_AT_OK;
}
gh_action_step_status gh_game_services_r605_gate_action(void *context,uint32_t entry,void *argument,uint32_t *pc)
{
 gh_game_services *s=context;if(!s||!pc)return GH_ACTION_STEP_ARGUMENT;*pc=0x2c2138;gh_at_native_unit unit;
 if(entry!=0x2c2138||room_r605_gate_unit(s,argument,&unit,pc))return GH_ACTION_STEP_UNSUPPORTED;
 if(gh_scenario_clear_pad_0031b410(s->b.work)){*pc=0x31b410;return GH_ACTION_STEP_CALLEE;}
 w32((uint8_t *)s->b.work+8,0);w32(unit.bytes+0x50,u32(unit.bytes+0x50)|0x02000000u);
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};int32_t slot;
 if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r605_closed_gate,s,0,&slot,pc))return GH_ACTION_STEP_CALLEE;
 if(slot>=0)w32(scene.bytes+0x58+(size_t)slot*8,unit.handle);*pc=0;return GH_ACTION_STEP_OK;
}

static gh_scene_at_status room_action_jump_unit(gh_game_services *services,const void *identity,
 gh_at_native_unit *unit,uint32_t *frontier)
{
 *frontier=0x2c2078;
 const uint16_t room=services->b.work->room;
 if(room==0x800)return room_r800_unit(services,identity,0,unit,frontier);
 uint8_t index=1;
 const int exit_index=gh_room_exit_jump_index(room);
 if(room==0x606){
  if(services->r606_stage!=9||!services->r606_work.pointer)return GH_AT_UNSUPPORTED;
  const unsigned indices[]={1,4};for(unsigned n=0;n<2;n++){
   const unsigned i=indices[n];gh_at_native_unit candidate;if(gh_scene_at_get_jump_002c2ae0(&services->scene_at,i,&candidate))return GH_AT_UNSUPPORTED;
   if(!candidate.bytes||(identity?candidate.bytes!=identity:n!=0))continue;const uint8_t*p=candidate.bytes;
   if((n&&!(u32(services->room_state.active+4)&0x80000000u))||candidate.size!=0x9c||!(p[0x34]&1)||p[0x35]!=1||
      (p[0x36]|(unsigned)p[0x37]<<8)!=(n?1u:0xffffu)||p[0x39]!=4||p[0x3a]!=0x20||p[0x3b]!=8||u32(p+0x3c)||u32(p+0x40)||p[0x5e]||u32(p+0x70)||u32(p+0x74)||p[0x79]!=i||p[0x7a])return GH_AT_UNSUPPORTED;
   *unit=candidate;*frontier=0;return GH_AT_OK;
  }return GH_AT_UNSUPPORTED;
 }
 if(room==0x600){
  if(services->r600_stage!=19||!services->r600_work.pointer)return GH_AT_UNSUPPORTED;
  for(unsigned i=0;i<1;i++){
   gh_at_native_unit candidate;if(gh_scene_at_get_jump_002c2ae0(&services->scene_at,i,&candidate))return GH_AT_UNSUPPORTED;
   if(!candidate.bytes||(identity?candidate.bytes!=identity:i!=0))continue;
   const uint8_t*p=candidate.bytes;const unsigned id=i?1:9;
   if((!i&&!(u32((uint8_t*)services->b.work+0x5ec)&0x20000000u))||candidate.size!=0x9c||!(p[0x34]&1)||p[0x35]!=1||(p[0x36]|(unsigned)p[0x37]<<8)!=id||
      p[0x39]!=4||p[0x3a]!=0x20||p[0x3b]!=8||u32(p+0x3c)||u32(p+0x40)||p[0x5e]||u32(p+0x70)||u32(p+0x74)||p[0x79]!=i||p[0x7a])return GH_AT_UNSUPPORTED;
   *unit=candidate;*frontier=0;return GH_AT_OK;
  }return GH_AT_UNSUPPORTED;
 }
 if(exit_index>=0){
  switch(room){
  case 0x608:if(services->r608_stage!=12||!services->r608_work.pointer)return GH_AT_UNSUPPORTED;break;
  case 0x601:if(services->r601_stage!=9||!services->r601_work.pointer)return GH_AT_UNSUPPORTED;break;
  case 0x604:if(services->r604_stage!=18||!services->r604_work.pointer)return GH_AT_UNSUPPORTED;break;
  case 0x607:if(services->r607_stage!=8||!services->r607_work.pointer)return GH_AT_UNSUPPORTED;break;
  case 0x505:if(services->r505_stage!=6||!services->r505_work.pointer)return GH_AT_UNSUPPORTED;break;
  case 0x503:if(services->r503_stage!=5||!services->r503_work.pointer)return GH_AT_UNSUPPORTED;break;
  case 0x509:if(services->side_encounter_stage!=2||!services->side_encounter_work.pointer)return GH_AT_UNSUPPORTED;break;
  case 0x802:if(services->side_encounter_stage!=2||!services->side_encounter_work.pointer)return GH_AT_UNSUPPORTED;break;
  case 0x605:if(services->side_boss_stage!=2||(!services->side_boss_work.pointer&&!services->side_boss_message_area.bytes)||!services->room_state.active||services->room_state.size<8||!(u32(services->room_state.active+4)&0x40000000u))return GH_AT_UNSUPPORTED;break;
  case 0x803:case 0x805:case 0x804:if(services->side_boss_stage!=2||(!services->side_boss_work.pointer&&!services->side_boss_message_area.bytes))return GH_AT_UNSUPPORTED;break;
  case 0x506:
   if(services->r506_stage!=3||!services->r506_work.pointer||!services->room_state.active||
      services->room_state.size<8||!(u32(services->room_state.active+4)&0x80000000u))return GH_AT_UNSUPPORTED;
   break;
  case 0x507:if(services->r507_stage!=7||!services->r507_work.pointer)return GH_AT_UNSUPPORTED;break;
  case 0x500:if(services->r500_stage!=4||!services->r500_work.pointer)return GH_AT_UNSUPPORTED;break;
  case 0x400:if(!services->r400_initialized||!services->r400_work.pointer)return GH_AT_UNSUPPORTED;break;
  case 0x402:if(services->r402_stage!=5||!services->r402_work.pointer)return GH_AT_UNSUPPORTED;break;
  case 0x403:case 0x406:case 0x407:
   if(services->factory_encounter_stage!=2||!services->factory_encounter_work.pointer)return GH_AT_UNSUPPORTED;
   break;
  case 0x405:
    if (services->r405_stage != 8 || !services->r405_work.pointer || !services->room_state.active ||
        services->room_state.size < 8 || !(u32(services->room_state.active + 4) & 0x10000000u))
      return GH_AT_UNSUPPORTED;
    break;
  case 0x404:if(services->r404_init_stage!=23||!services->r404_work.pointer)return GH_AT_UNSUPPORTED;break;
  case 0x408:if(services->r408_stage!=3||!services->r408_work.pointer)return GH_AT_UNSUPPORTED;break;
  case 0x409:if(services->r409_stage!=18||!services->r409_work.pointer)return GH_AT_UNSUPPORTED;break;
  default:return GH_AT_UNSUPPORTED;
  }
  index=(uint8_t)exit_index;
 }else if(room==0x200||room==0x204||room==0x300){
  if(!services->room_state.active||services->room_state.size<8)return GH_AT_UNSUPPORTED;
  /* R204 JMP1 is an ordinary exit. JMP2 and R200 JMP3 change areas in place. */
  index=0;
  if(room==0x204&&identity&&!gh_scene_at_get_jump_002c2ae0(&services->scene_at,1,unit)&&
     unit->bytes==identity)index=1;
  for(size_t i=0;i<sizeof(stage2_gates)/sizeof(stage2_gates[0]);++i){
   const stage2_gate *gate=&stage2_gates[i];
   if(gate->room!=room||(!identity&&gate->jump!=(room==0x204?2:room==0x300?1:3)))continue;
   if((u32(services->room_state.active+4)&gate->flag)&&
      !gh_scene_at_get_jump_002c2ae0(&services->scene_at,gate->jump,unit)&&
      (!identity||unit->bytes==identity)){index=gate->jump;break;}
  }
  if(!index)return GH_AT_UNSUPPORTED;
 }else if(room!=0x101&&room!=0x102&&room!=0x103&&room!=0x201&&room!=0x203&&room!=0x206&&room!=0x303&&room!=0x304&&room!=0x305)return GH_AT_UNSUPPORTED;
 const uint8_t kind=(room==0x103||gh_room_side_boss_message(room))?1:0;
 gh_scene_at_status status=gh_scene_at_get_jump_002c2ae0(&services->scene_at,index,unit);
 /* 2C20A8 takes the jump number from the triggering unit. R102 has
  * two default exits, SCA JMP1 to R101 and the generated JMP2 to R103.
  * Resolve only owned records before reading any callback argument. */
 if(!status&&room==0x102&&unit->bytes!=identity){
  index=2;
  status=gh_scene_at_get_jump_002c2ae0(&services->scene_at,index,unit);
 }
 if(status){*frontier=0x2c2ae0;return status;}
 const uint8_t *bytes=unit->bytes;
 if(!bytes||unit->size!=0x9c||bytes[0x35]!=1||bytes[0x39]!=4||
    bytes[0x3a]!=0x20||bytes[0x3b]!=8||u32(bytes+0x3c)||u32(bytes+0x40)||
    bytes[0x5e]!=kind||u32(bytes+0x70)||u32(bytes+0x74)||bytes[0x79]!=index||bytes[0x7a])
  return GH_AT_UNSUPPORTED;
 if(exit_index>=0){
  /* Stage 4 uses generated units. Stage 5 uses authored SCA ids. */
  const unsigned id = room == 0x505 ? 2
                      : (room == 0x405 || room == 0x605 || gh_room_side_boss_message(room) ||
                         room == 0x802 || room == 0x509 || room == 0x503)
                          ? 0
                      : (room == 0x500 || room == 0x506 || room == 0x507) ? 1
                                                                          : 0xffff;
  if(!(bytes[0x34]&1)||((unsigned)bytes[0x36]|((unsigned)bytes[0x37]<<8))!=id)
   return GH_AT_UNSUPPORTED;
 }
 if(room==0x305&&(!(bytes[0x34]&1)||!services->r305_work.pointer||services->r305_init_stage!=30))return GH_AT_UNSUPPORTED;
 if(room==0x102&&(!(bytes[0x34]&1)||bytes[0x36]!=(index==1?1:0xff)||bytes[0x37]!=(index==1?0:0xff)))
  return GH_AT_UNSUPPORTED;
 *frontier=0;
 return GH_AT_OK;
}

/* R101 Init attaches REL 06E8 to the closed JMP1. The same authored
 * volume uses the default 2C2078 door when the original save bit is set. */
static gh_scene_at_status r101_gate_unit(gh_game_services *s,gh_at_native_unit *unit,
 uint32_t *frontier)
{
 if(s->b.work->room!=0x101)return GH_AT_UNSUPPORTED;
 gh_scene_at_status status=gh_scene_at_get_jump_002c2ae0(&s->scene_at,1,unit);
 if(status){*frontier=0x2c2ae0;return status;}
 const uint8_t *row=unit->bytes;
 if(!row||unit->size!=0x9c||row[0x35]!=1||row[0x39]!=4||row[0x3a]!=0x20||
    row[0x3b]!=8||u32(row+0x3c)!=0x6e8||u32(row+0x40)||row[0x44]!=0xff||
    row[0x79]!=1||row[0x7a])return GH_AT_UNSUPPORTED;
 return GH_AT_OK;
}

static gh_scene_at_status r101_side_door_unit(gh_game_services *s,const void *identity,
 gh_at_native_unit *unit,uint32_t *frontier)
{
 *frontier=0x2c2078;
 if(s->b.work->room!=0x101||!identity)return GH_AT_UNSUPPORTED;
 for(unsigned index=2;index<=3;++index){
  gh_at_native_unit candidate;
  if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,index,&candidate)){
   *frontier=0x2c2ae0;
   return GH_AT_UNSUPPORTED;
  }
  if(!candidate.bytes||candidate.bytes!=identity||candidate.size!=0x9c)continue;
  const uint8_t *row=candidate.bytes;
  uint32_t callback,argument;
  if(row[0x35]!=1||row[0x39]!=4||row[0x3a]!=0x20||row[0x3b]!=8||
     u32(row+0x3c)||u32(row+0x40)||row[0x5e]||row[0x79]!=index||row[0x7a]||
     gh_scene_at_door_func(&s->scene_at,candidate,&callback,&argument)||
     callback!=0x1490||argument!=index)return GH_AT_UNSUPPORTED;
  *unit=candidate;
  *frontier=0;
  return GH_AT_OK;
 }
 return GH_AT_UNSUPPORTED;
}

gh_scene_at_status gh_game_services_r101_action_offer(void *context,
 const gh_scene_at_task_request *request,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!request||!frontier)return GH_AT_ARGUMENT;
 *frontier=0x1f7858;
 const int closed=request->entry_address==0x2c2138;
 if(s->b.work->room!=0x101||(!closed&&request->entry_address!=0x2c2078)||
    request->argument_mode!=2||request->raw_argument||request->group!=4||request->mode!=0x20)
  return GH_AT_UNSUPPORTED;
 gh_at_native_unit unit;
 gh_scene_at_status status=closed?r101_gate_unit(s,&unit,frontier):room_action_jump_unit(s,request->unit.bytes,&unit,frontier);
 if(!closed&&(status||unit.bytes!=request->unit.bytes))
  status=r101_side_door_unit(s,request->unit.bytes,&unit,frontier);
 if(status)return status;
 if(request->unit.bytes!=unit.bytes||request->unit.size!=unit.size||request->unit.handle!=unit.handle){
  *frontier=0x1f7858;
  return GH_AT_UNSUPPORTED;
 }
 const gh_action_set_request action={.priority=request->group,.life=request->mode,
    .callback_id=request->entry_address,.argument=unit.bytes,.kind=2};
 int emitted;
 unsigned index;
 if(gh_action_button_set_001f7858(&s->action_buttons,&action,&emitted,&index,frontier)){
  if(!*frontier)*frontier=0x1f7858;
  return GH_AT_UNSUPPORTED;
 }
 return GH_AT_OK;
}

/* REL0528 activates five authored EMS stamps, then reapplies native escape
 * and drop fields because these enemies may have just been instantiated. */
static void room_r101_reinforce_00000528(void *context,int32_t argument)
{
 gh_game_services *s=context;
 gh_at_native_unit area;
 if(argument||gh_scene_at_find_id_002c3118(&s->scene_at,0,&area)||!area.bytes||area.size<0x4f){
  s->r101_task_frontier=0x2c2838;
  return;
 }
 uint8_t *flags=s->room_state.active+4;
 w32(flags,u32(flags)|0x01000000u);
 if(area.bytes[0x4e])area.bytes[0x3b]=area.bytes[0x4e];
 area.bytes[0x4e]=area.bytes[0x44]=0;
 w32(area.bytes+0x3c,0);
 static const uint8_t stamps[]={7,10,11,16,17};
 for(unsigned i=0;i<sizeof(stamps);++i){
  gh_enemy_ems_set_call call={0};
  gh_game_title_player *actor;
  uint32_t pc=0;
  if(gh_enemy_ems_set_002952d0(s->enemies,&call,stamps[i],&actor,&pc)){
   s->r101_task_frontier=pc?pc:0x2952d0;
   return;
  }
 }
 static const float escape[4]={-.53f,0,-49.22f,1};
 for(unsigned stamp=16;stamp<=17;++stamp){
  gh_game_title_player *actor=NULL;
  if(gh_enemy_manager_get_00290868(s->b.init,(uint8_t)stamp,&actor)||
     (actor&&gh_enemy2a2_set_escape_position_00289038(actor,escape))){
   s->r101_task_frontier=0x289038;
   return;
  }
 }
 static const uint8_t card_stamps[]={9,7};
 for(unsigned i=0;i<sizeof(card_stamps);++i){
  gh_game_title_player *actor=NULL;
  if(gh_enemy_manager_get_00290868(s->b.init,card_stamps[i],&actor)){
   s->r101_task_frontier=0x295e38;
   return;
  }
  if(actor)w32(actor->view.bytes+0x560,0x3e3);
 }
}

gh_scene_at_status gh_game_services_r101_area_dispatch(void *context,uint32_t entry,
 gh_at_native_unit area,uint8_t trigger,int *original_return,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!original_return||!frontier)return GH_AT_ARGUMENT;
 *frontier=0x2c2138;
 if(s->b.work->room!=0x101||entry!=0x2c2138||!area.bytes||area.size!=0x9c||
    area.bytes[0x35]!=2||area.bytes[0x36]||area.bytes[0x3b]!=1||
    u32(area.bytes+0x3c)!=0x528||u32(area.bytes+0x40)||area.bytes[0x44]!=0xff)
  return GH_AT_UNSUPPORTED;
 gh_at_native_unit canonical;
 if(gh_scene_at_find_id_002c3118(&s->scene_at,0,&canonical)||
    canonical.handle!=area.handle||canonical.bytes!=area.bytes)
  return GH_AT_UNSUPPORTED;
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
 int32_t slot;
 if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r101_reinforce_00000528,s,0,&slot,frontier))
  return GH_AT_UNSUPPORTED;
 if(slot>=0)w32(scene.bytes+0x58+(size_t)slot*8,trigger);
 *original_return=1;
 *frontier=0;
 return GH_AT_OK;
}

/* 2DB3E8 uses bit index 1 for the original gate seal scroll flag.
 * 2DB370 writes both RGB copies when the seals are made visible. */
static uint32_t room_r101_gate_seal_style(gh_game_services *s,unsigned layer,int enabled)
{
 const gh_room_vector *meshes;
 if(gh_room_registry_view(&s->pools,0x754c38,&meshes))return 0x2db3e8;
 for(uint32_t i=0;i<meshes->count;++i){
  const uint32_t handle=u32((const uint8_t *)meshes->allocation.pointer+4u*i);
  void *object=NULL;
  if(gh_room_object_lookup(&s->pools,handle,GH_ROOM_OBJECT_SCROLL_MESH,&s->meshes,&object))
   return 0x2db3e8;
  const gh_scene_mesh_object *mesh=object;
  if(!mesh->allocation.pointer||!mesh->constructor_complete)return 0x2db3e8;
  uint8_t *record=mesh->allocation.pointer;
  if(record[0x2fd]!=layer)continue;
  const uint32_t flags=u32(record+0x350);
  w32(record+0x350,enabled?flags|0x40000000u:flags&~0x40000000u);
  if(enabled)for(unsigned i=0;i<3;++i){
   w32(record+0x240+4*i,0x3f800000);
   w32(record+0x310+4*i,0x3f800000);
  }
 }
 return 0;
}

static int room_r101_gate_sleep(gh_game_services *s,int frames)
{
 if(gh_task_threads_sleep(s->scenario_threads,frames)==GH_THREAD_OK)return 0;
 s->r101_task_frontier=0x2d5aa0;
 return 1;
}

static int room_r101_gate_fade_seal(gh_game_services *s,unsigned layer,float amount)
{
 float alpha=1.0f;
 do{
  alpha-=amount;
  uint32_t pc;
  if(gh_r100_scroll_layer_alpha_002db318(&s->pools,&s->meshes,layer,alpha,&pc)){
   s->r101_task_frontier=pc?pc:0x2db318;return 1;
  }
  if(room_r101_gate_sleep(s,1))return 1;
 }while(alpha>0.1f);
 return 0;
}

/* REL06E8 card consumption, from the original camera A01 branch. */
static int room_r101_apply_gate_cards(gh_game_services *s,uint32_t cards)
{
 static const uint32_t seal_bits[]={0x08000000u,0x04000000u,0x02000000u};
 const uint32_t seals=0x0e000000u;
 uint8_t *flags=s->room_state.active+4;
 uint8_t *deposited=s->room_state.active+0x1614; /* 2BF108 free[1] */
 uint32_t pc=0;
 for(unsigned i=0;i<3;++i){
  const unsigned layer=0x1f+i;
  if(u32(flags)&seal_bits[i]){
   if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,layer,0,&pc)){
    s->r101_task_frontier=pc?pc:0x2db2b0;return 1;
   }
   continue;
  }
  pc=room_r101_gate_seal_style(s,layer,1);
  if(pc){s->r101_task_frontier=pc;return 1;}
  if(gh_r100_scroll_layer_alpha_002db318(&s->pools,&s->meshes,layer,1.0f,&pc)){
   s->r101_task_frontier=pc?pc:0x2db318;return 1;
  }
 }
 if(room_message_inline_002c41c8(s,0x3002,&s->r101_task_frontier))return 1;
 const uint32_t total=u32(deposited)+cards;
 w32(deposited,total);
 w32(s->b.save.bytes+0x68,0); /* 1FA908 argument 0 is within the clamp. */
 if(room_r101_gate_sleep(s,15))return 1;
 if(total>=1&&total<=3)for(unsigned i=3-total;i<3;++i){
  const unsigned layer=0x1f+i;
  if(!(u32(flags)&seal_bits[i])){
   w32(flags,u32(flags)|seal_bits[i]);
   if(room_r100_program_se(s,(u32(flags)&seals)==seals?0x29:0x28,&pc)){
    s->r101_task_frontier=pc?pc:0x2cb8a0;return 1;
   }
   if(room_r101_gate_fade_seal(s,layer,0.03f))return 1;
  }
  if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,layer,0,&pc)){
   s->r101_task_frontier=pc?pc:0x2db2b0;return 1;
  }
 }
 if(total>2){
  if(room_r101_gate_fade_seal(s,0x1e,0.02f))return 1;
  if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,0x1e,0,&pc)){
   s->r101_task_frontier=pc?pc:0x2db2b0;return 1;
  }
 }
 if(room_r101_gate_sleep(s,15))return 1;
 for(;;){
  int ended;
  if(room_r100_camera_ended(s,&ended,&pc)){
   s->r101_task_frontier=pc?pc:0x2c4040;return 1;
  }
  if(ended)break;
  if(room_r101_gate_sleep(s,1))return 1;
 }
 for(unsigned layer=0x1f;layer<=0x21;++layer){
  pc=room_r101_gate_seal_style(s,layer,0);
  if(pc){s->r101_task_frontier=pc;return 1;}
 }
 if(total>2){
  gh_at_native_unit jump;
  if(r101_gate_unit(s,&jump,&pc)){
   s->r101_task_frontier=pc?pc:0x2c2ae0;return 1;
  }
  w32(flags,u32(flags)|0x10000000u);
  if(gh_scene_at_reset_unit_002c2808(&s->scene_at,jump)){
   s->r101_task_frontier=0x2c2808;return 1;
  }
 }
 return 0;
}

/* REL 06E8 applies the carried cards or plays camera A01 with message 3003. */
static void room_r101_gate_message_000006e8(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t pc=0;
 gh_soft_event_start outer={0};
 gh_room_camera_start camera={0};
 gh_soft_event_end end={0};
 const uint16_t message=0x3003;
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
 const gh_soft_event_bindings soft={.scenario=scene,.work=s->b.work,
  .player_abort_00126770=room_soft_player_abort,.context=s};
 gh_soft_event_start nested={0};
 if(argument){s->r101_task_frontier=0x6e8;return;}
 if(room_r100_start_soft(s,&outer,0,&pc)){s->r101_task_frontier=pc?pc:0x2c39b0;return;}
 if(room_r100_set_camera(s,&camera,"A01",&pc)){s->r101_task_frontier=pc?pc:0x2c3f10;return;}
 const uint32_t cards=u32(s->b.save.bytes+0x68);
 if(cards){
  if(room_r101_apply_gate_cards(s,cards))return;
  if(room_r100_end_live_soft(s,&end,&pc)){
   s->r101_task_frontier=pc?pc:0x2c3c10;return;
  }
  s->r101_gate_task_active=0;
  return;
 }
 memcpy(scene.bytes+0xd8,&message,sizeof(message));
 scene.bytes[0xe4]=scene.bytes[0xe5]=0;
 if(gh_scenario_message_open_002c42e0(scene,&s->scene_ui,s->b.work,message,&pc)){
  s->r101_task_frontier=pc?pc:0x2c42e0;return;
 }
 if(gh_scenario_start_soft_event_002c39b0(&nested,&soft,1)){
  s->r101_task_frontier=nested.frontier?nested.frontier:0x2c39b0;return;
 }
 for(;;){
  int active;
  if(gh_scenario_message_active_002c4350(scene,&s->scene_ui,&active,&pc)){
   s->r101_task_frontier=pc?pc:0x2c4350;return;
  }
  if(!active)break;
  if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK){
   s->r101_task_frontier=0x2d5aa0;return;
  }
 }
 if(gh_scenario_message_close_002c4390(scene,&s->scene_ui,&pc)){
  s->r101_task_frontier=pc?pc:0x2c4390;return;
 }
 if(room_r100_end_live_soft(s,&end,&pc)){
  s->r101_task_frontier=pc?pc:0x2c3c10;return;
 }
 end=(gh_soft_event_end){0};
 if(room_r100_end_live_soft(s,&end,&pc)){
  s->r101_task_frontier=pc?pc:0x2c3c10;return;
 }
 s->r101_gate_task_active=0;
}

gh_action_step_status gh_game_services_r101_gate_action(gh_game_services *s,void *argument,
 uint32_t *frontier)
{
 if(!s||!frontier)return GH_ACTION_STEP_ARGUMENT;
 *frontier=0x2c2138;
 gh_at_native_unit unit;
 if(r101_gate_unit(s,&unit,frontier)||unit.bytes!=argument)return GH_ACTION_STEP_UNSUPPORTED;
 *frontier=0x6e8;
 if(!s->b.save.bytes||s->b.save.size<0x6c||u32(s->b.save.bytes+0x68)>9||
    !s->room_state.active||s->room_state.size<0x1618)
  return GH_ACTION_STEP_UNSUPPORTED;
 if(!s->r101_gate_task_active){
  const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
  int32_t slot;
  /* 2C215C sign-extends the JMP hook's signed FF task selector. */
  if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,
     room_r101_gate_message_000006e8,s,0,&slot,frontier))
   return GH_ACTION_STEP_CALLEE;
  s->r101_gate_task_active=slot>=0;
 }
 *frontier=0;
 return GH_ACTION_STEP_OK;
}

#ifdef GH_NATIVE_STARTUP_QA
static void qa_door_event(const gh_game_services *,const char *,int);
#endif

gh_scene_at_status gh_game_services_r102_action_offer(void *context,
 const gh_scene_at_task_request *request,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!request||!frontier)return GH_AT_ARGUMENT;
 *frontier=0;
 const int jump=request->entry_address==0x2c2078;
 if(s->b.work->room!=0x102||(!jump&&request->entry_address!=0x2c2138)||request->argument_mode!=2||request->raw_argument||
    request->group!=4||request->mode!=(jump?0x20:2)){*frontier=0x1f7858;return GH_AT_UNSUPPORTED;}
 gh_at_native_unit unit;
 const gh_scene_at_status resolved=jump?room_action_jump_unit(s,request->unit.bytes,&unit,frontier):
    room_r102_ticket_unit(s,&unit,frontier);
 if(resolved)return resolved;
 if(request->unit.bytes!=unit.bytes||request->unit.size!=unit.size||request->unit.handle!=unit.handle){
  *frontier=0x1f7858;return GH_AT_UNSUPPORTED;
 }
#ifdef GH_NATIVE_STARTUP_QA
 if(jump&&(s->qa_door_offer_handle!=unit.handle||(u32((const uint8_t *)s->b.work+0x1a0)&1u))){
  qa_door_event(s,"offer",0);s->qa_door_offer_handle=unit.handle;
 }
#endif
 const gh_action_set_request action={.priority=request->group,.life=request->mode,
    .callback_id=request->entry_address,.argument=unit.bytes,.kind=2};
 int emitted;
 unsigned index;
 if(gh_action_button_set_001f7858(&s->action_buttons,&action,&emitted,&index,frontier)){
  if(!*frontier)*frontier=0x1f7858;
  return GH_AT_UNSUPPORTED;
 }
 return GH_AT_OK;
}

gh_action_step_status gh_game_services_r102_ticket_action(void *context,uint32_t entry,
 void *argument,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!frontier)return GH_ACTION_STEP_ARGUMENT;
 *frontier=entry;
 if(entry!=0x2c2138)return GH_ACTION_STEP_UNSUPPORTED;
 gh_at_native_unit unit;
 if(room_r102_ticket_unit(s,&unit,frontier)||unit.bytes!=argument)return GH_ACTION_STEP_UNSUPPORTED;
 if(gh_scenario_clear_pad_0031b410(s->b.work)){
  *frontier=0x31b410;return GH_ACTION_STEP_CALLEE;
 }
 w32((uint8_t *)s->b.work+8,0);
 w32(unit.bytes+0x50,u32(unit.bytes+0x50)|0x02000000u);
 int32_t slot;
 if(room_r102_start_task(s,room_r102_ticket_area_0eb8,0,0x2c38d8,&slot,frontier))
  return GH_ACTION_STEP_CALLEE;
 const size_t caller=slot<0?0x50:0x58+(size_t)slot*8;
 if(caller>sizeof(s->scenario_scalar)-4){*frontier=0x2c2180;return GH_ACTION_STEP_BOUNDS;}
 w32(s->scenario_scalar+caller,0x747618);
 *frontier=0;
 return GH_ACTION_STEP_OK;
}

/* 2C2080 reads 00747A24 = Work007474A0 +584. The original
 * dsrl3/andi1 tests bit3 for every room, including R102. */
static int room_jump_locked_002c2078(const gh_boot_work *work)
{
 return (u32((const uint8_t *)work+0x584)&8u)!=0;
}

#ifdef GH_NATIVE_STARTUP_QA
/* CPU-only diagnostics; never clear pad, advance a task, or alter a door. */
static void qa_door_event(const gh_game_services *s,const char *event,int status)
{
 const char *enabled=getenv("GODHAND_TRACE_NATIVE_INPUT");
 if(!s||!enabled||strcmp(enabled,"1"))return;
 const uint8_t *w=(const uint8_t *)s->b.work;
 fprintf(stderr,"QA_DOOR_EVENT {\"event\":\"%s\",\"room\":%u,\"status\":%d,"
  "\"work584\":%u,\"work5d8\":%u,\"work5e0\":%u,\"work5e4\":%u,"
  "\"target_room\":%d,\"begin_stage\":%u,\"step_stage\":%u,\"phase\":%u,"
  "\"fade_state\":%u,\"fade_count\":%u,\"fade_time\":%u,\"door_wait\":%u}\n",event,(unsigned)s->b.work->room,status,
  u32(w+0x584),u32(w+0x5d8),u32(w+0x5e0),u32(w+0x5e4),(int)s->door.target_room,
  (unsigned)s->door.begin_stage,(unsigned)s->door.step_stage,(unsigned)s->door.phase38,
  s->b.fade?(unsigned)s->b.fade->state:0,s->b.fade?(unsigned)s->b.fade->count:0,
  s->b.fade?(unsigned)s->b.fade->time:0,(unsigned)s->door.wait);
}
#define QA_DOOR_EVENT(s,event,status) qa_door_event(s,event,status)
#else
#define QA_DOOR_EVENT(s,event,status) ((void)0)
#endif

gh_action_step_status gh_game_services_room_jump_action(gh_game_services *services,
 const gh_game_door_bindings *bindings,void *argument,uint32_t *frontier)
{
 if(!services||!bindings||bindings->work!=services->b.work||!frontier)
  return GH_ACTION_STEP_ARGUMENT;
 gh_at_native_unit unit;
 gh_scene_at_status resolved=room_action_jump_unit(services,argument,&unit,frontier);
 int side_door=0;
 if((resolved||unit.bytes!=argument)&&bindings->work->room==0x101){
  resolved=r101_side_door_unit(services,argument,&unit,frontier);
  side_door=resolved==GH_AT_OK;
 }
 if(resolved||unit.bytes!=argument){*frontier=0x2c2078;return GH_ACTION_STEP_UNSUPPORTED;}
 QA_DOOR_EVENT(services,"action_enter",0);
 gh_boot_work *work=bindings->work;
 if(gh_scenario_clear_pad_0031b410(work)){*frontier=0x31b410;return GH_ACTION_STEP_CALLEE;}
 w32((uint8_t *)work+8,0);
 w32(unit.bytes+0x50,u32(unit.bytes+0x50)|0x02000000u);
 if(room_jump_locked_002c2078(work)){QA_DOOR_EVENT(services,"locked",0);return GH_ACTION_STEP_OK;}

 /* The default door units resolve the current authored JMP bundle. */
 gh_bundle room;
 gh_bundle_entry jump;
 if(gh_game_room_pack_bundle(&services->room_pack,&room)||gh_bundle_find(&room,"JMP",0,&jump)){
  *frontier=0x31ccf0;
  return GH_ACTION_STEP_CALLEE;
 }
 const gh_door_status status=gh_game_door_request_jump_002004c8(&services->door,bindings,
    &jump,unit.bytes[0x79],unit.bytes[0x5e],2,0);
 QA_DOOR_EVENT(services,"request_result",(int)status);
 if(status){
  *frontier=services->door.frontier?services->door.frontier:0x2004c8;
  return status==GH_DOOR_UNSUPPORTED?GH_ACTION_STEP_UNSUPPORTED:GH_ACTION_STEP_CALLEE;
 }
 if(side_door){
  /* Original 2C4DD0 retains the REL callback on a same-room request. */
  w32(services->scenario_scalar+0xf4,0x1490);
  w32(services->scenario_scalar+0xf8,unit.bytes[0x79]);
 }
 return GH_ACTION_STEP_OK;
}

static gh_at_native_unit room_r103_message_area(gh_game_services *s,const void *argument)
{
 const int street=s->b.work->room==0x303,boss=gh_room_boss_message(s->b.work->room);
 if(boss&&(!s->module.bound||s->module.room!=s->b.work->room||s->side_boss_stage!=2))return (gh_at_native_unit){0};
 for(unsigned i=0;i<((street||boss)?1u:2u);++i){
  const gh_at_native_unit unit=boss?s->side_boss_message_area:street?s->r303_message_area:s->r103_message_areas[i];
  if(!unit.bytes||unit.bytes!=argument||unit.size!=0x9c)continue;
  const uint8_t *row=unit.bytes;
  if((row[0x34]&1)&&row[0x35]==4&&row[0x39]==1&&row[0x3a]==2&&row[0x3b]==8&&
     !u32(row+0x3c)&&row[0x5e]==(street?3u:boss&&s->b.work->room==0x605?1u:i)&&row[0x5f]==0x10&&!u32(row+0x68))return unit;
 }
 return (gh_at_native_unit){0};
}

gh_scene_at_status gh_game_services_r103_action_offer(void *context,
 const gh_scene_at_task_request *request,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!request||!frontier)return GH_AT_ARGUMENT;
 *frontier=0x1f7858;
 if((s->b.work->room!=0x103&&s->b.work->room!=0x303&&!gh_room_boss_message(s->b.work->room))||request->argument_mode!=2||request->raw_argument)
  return GH_AT_UNSUPPORTED;
 gh_at_native_unit unit;
 if(request->entry_address==0x2c2078&&request->group==4&&request->mode==0x20){
  const gh_scene_at_status status=room_action_jump_unit(s,request->unit.bytes,&unit,frontier);
  if(status)return status;
 }else if(request->entry_address==0x2c2330&&request->group==1&&request->mode==2){
  unit=room_r103_message_area(s,request->unit.bytes);
 }else return GH_AT_UNSUPPORTED;
 if(!unit.bytes||unit.bytes!=request->unit.bytes||unit.size!=request->unit.size||
    unit.handle!=request->unit.handle){
  *frontier=0x1f7858;return GH_AT_UNSUPPORTED;
 }
 const gh_action_set_request action={.priority=request->group,.life=request->mode,
  .callback_id=request->entry_address,.argument=unit.bytes,.kind=2};
 int emitted;
 unsigned index;
 *frontier=0;
 if(gh_action_button_set_001f7858(&s->action_buttons,&action,&emitted,&index,frontier)){
  if(!*frontier)*frontier=0x1f7858;
  return GH_AT_UNSUPPORTED;
 }
 return GH_AT_OK;
}

static void room_r103_message_task_002c2368(void *context,int32_t message)
{
 gh_game_services *s=context;
 (void)room_message_inline_002c41c8(s,(uint16_t)message,
  s->b.work->room==0x303?&s->r303_task_frontier:gh_room_boss_message(s->b.work->room)?&s->side_boss_frontier:&s->r103_task_frontier);
}

gh_action_step_status gh_game_services_r103_message_action(void *context,void *argument,
 uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!frontier)return GH_ACTION_STEP_ARGUMENT;
 *frontier=0x2c2330;
 if(s->b.work->room!=0x103&&s->b.work->room!=0x303&&!gh_room_boss_message(s->b.work->room))return GH_ACTION_STEP_UNSUPPORTED;
 const gh_at_native_unit unit=room_r103_message_area(s,argument);
 if(!unit.bytes)return GH_ACTION_STEP_UNSUPPORTED;
 if(gh_scenario_clear_pad_0031b410(s->b.work)){
  *frontier=0x31b410;return GH_ACTION_STEP_CALLEE;
 }
 w32((uint8_t *)s->b.work+8,0);
 w32(unit.bytes+0x50,u32(unit.bytes+0x50)|0x02000000u);
 /* 2C2330 schedules slot 1 via 2D5580, then clears its Scenario metadata. */
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
 const uint16_t message=(uint16_t)(unit.bytes[0x5e]|(unsigned)unit.bytes[0x5f]<<8);
 int32_t slot;
 uint32_t pc=0;
 if(gh_scenario_exec_002c3890(scene,s->scenario_threads,1,room_r103_message_task_002c2368,
    s,message,&slot,&pc)){
  *frontier=pc?pc:0x2c3920;return GH_ACTION_STEP_CALLEE;
 }
 *frontier=0;
 return GH_ACTION_STEP_OK;
}

static gh_scene_status room_r102_set_escape_position(gh_game_services *s,int start,uint32_t *frontier)
{
 gh_game_title_player *actor;
 if(gh_enemy_manager_get_00290868(s->b.init,0x0e,&actor)){
  *frontier=0x295978;return GH_SCENE_CALLEE;
 }
 if(actor&&actor->view.original_kind4ac==0x448a00){ /* Original 44A878 has the same cEma2 name. */
  if(!actor->view.alias_f0){*frontier=0x295ab8;return GH_SCENE_ARGUMENT;}
  float pos[4];
  memcpy(pos,actor->view.alias_f0,sizeof(pos));
  if(gh_enemy2a2_set_escape_position_00289038(actor,pos)){
   *frontier=0x289038;return GH_SCENE_CALLEE;
  }
  if(start){
   uint8_t *flags=actor->view.bytes+0x15b0;
   w32(flags,u32(flags)|8u); /* 296180 -> 289028. */
  }
 }
 *frontier=0;
 return GH_SCENE_OK;
}

static void room_r102_escape_wait_29a0(void *context,int32_t argument)
{
 gh_game_services *s=context;
 (void)argument;
 for(;;){
  int dead;
  if(room_r102_dead_stamp(s,0x0f,&dead))return;
  if(dead)break;
  if(room_r102_dead_stamp(s,0x0e,&dead))return;
  if(dead)break;
  if(room_r102_sleep(s))return;
 }
 int dead;
 if(room_r102_dead_stamp(s,0x0e,&dead)||dead)return;
 (void)room_r102_set_escape_position(s,1,&s->r102.task_frontier);
}

static gh_scene_status room_r102_exit_0700(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 *frontier=0;
 uint8_t *page=s->room_state.active;
 if(!page||s->room_state.size<0x60c)return GH_SCENE_ARGUMENT;
 const uint32_t flags=u32(page+4);
 if((s->b.work->flags&0x04000000u)||!(flags&0x80000000u))return GH_SCENE_OK;
 if(page[8]>64){*frontier=0x2bef08;return GH_SCENE_ARGUMENT;}
 if(!s->b.save.bytes||s->b.save.size<GH_CORE_SAVE_BYTES)return GH_SCENE_ARGUMENT;
 w32(page+4,flags|0x40000000u);
 for(unsigned i=0;i<page[8];++i){
  uint8_t *enemy=page+0xc+(size_t)i*24;
  if(enemy[0x13]!=0x11)continue;
  enemy[0x14]=1;
  break;
 }
 if(!(flags&0x0c000000u)){
  w32(page+4,flags|0x48000000u);
  uint16_t killed;
  static const unsigned counters[]={0x96,0xbb6};
  for(size_t i=0;i<sizeof(counters)/sizeof(*counters);++i){
   uint8_t *value=s->b.save.bytes+counters[i];
   memcpy(&killed,value,sizeof(killed));
   ++killed;
   memcpy(value,&killed,sizeof(killed));
  }
 }
 return GH_SCENE_OK;
}

static gh_scene_status room_r102_finish_init(gh_game_services *s,uint32_t *frontier)
{
 if(!s->r102.item3bc_complete||!s->room_state.active||s->room_state.size<8)return GH_SCENE_ARGUMENT;
 const uint32_t flags=u32(s->room_state.active+4);
 if(s->r102.tail_stage==0){
  if(!(flags&0x80000000u)){
   const gh_scene_status status=room_r102_start_task(s,room_r102_intro_1e40,0,0x540,NULL,frontier);
   if(status)return status;
  }else if(!(flags&0x40000000u)){
   if(!s->r102.saved_intro_registered){
    const gh_scene_status status=room_r102_start_task(s,room_r102_saved_followup_1690,0,0x568,NULL,frontier);
    if(status)return status;
    s->r102.saved_intro_registered=1;
   }
   const gh_scene_status status=room_r102_start_task(s,room_r102_poison_0ff8,0,0x57c,NULL,frontier);
   if(status)return status;
  }
  s->r102.tail_stage=1;
 }
 if(s->r102.tail_stage==1){
  s->scenario_exit=(gh_scene_hook){GH_SCENE_HOOK_NATIVE,room_r102_exit_0700,s};
  w32(s->scenario_scalar+0xec,0x700);w32(s->scenario_scalar+0xf0,0);
  s->r102.tail_stage=2;
 }
 if(s->r102.tail_stage==2){
  const gh_scene_status status=room_r102_start_task(s,room_r102_ticket_wait_1d48,0,0x5a4,NULL,frontier);
  if(status)return status;
  s->r102.tail_stage=3;
 }
 if(s->r102.tail_stage==3){
  if(!(flags&0x40000000u)){
   gh_at_native_unit unit;
   if(gh_scene_at_find_id_002c3118(&s->scene_at,0x1a,&unit)||
      gh_scene_at_set_jump_info_002c2750(&s->scene_at,unit,0xff,0xeb8,0,0)){
    *frontier=0x2c2790;return GH_SCENE_CALLEE;
   }
  }
  s->r102.tail_stage=4;
 }
 if(s->r102.tail_stage==4){
  const gh_id_error status=gh_game_cockpit_load_ticket_0013e418(s->cockpit,s->b.id,
   s->b.assets->dvd,s->b.assets->heap,s->b.work->language);
  if(status){
   *frontier=gh_game_cockpit_frontier(s->cockpit);
   if(!*frontier)*frontier=0x13e418;
   return status==GH_ID_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
  }
  s->r102.tail_stage=5;
 }
 if(s->r102.tail_stage==5){
  const gh_scene_status status=room_r102_set_escape_position(s,0,frontier);
  if(status)return status;
  s->r102.tail_stage=6;
 }
 if(s->r102.tail_stage==6){
  int dead;
  if(room_r102_dead_stamp(s,0x0f,&dead)){
   *frontier=s->r102.task_frontier;return GH_SCENE_CALLEE;
  }
  if(!dead){
   const gh_scene_status status=room_r102_start_task(s,room_r102_escape_wait_29a0,0,0x634,NULL,frontier);
   if(status)return status;
  }
  s->r102.tail_stage=7;
 }
 if(s->r102.tail_stage==7){
  if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,10,(flags&0x20000000u)!=0,frontier))
   return GH_SCENE_CALLEE;
  s->r102.tail_stage=8;
 }
 *frontier=0;
 return GH_SCENE_OK;
}

static gh_scene_status room_r102_prepare_om094(gh_game_services *s,uint32_t *frontier)
{
 if(s->r102.om094_complete){*frontier=0;return GH_SCENE_OK;}
 *frontier=0x428;
 if(!s->room_state.active||s->room_state.size<0x1614)return GH_SCENE_ARGUMENT;
 gh_r100_om_view placed;
 const gh_r100_script_status lookup=gh_r100_find_om_0014fd98(&s->pools,room_r100_om_view,s,
  "om094",&placed,frontier);
 if(lookup)return lookup==GH_R100_SCRIPT_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
 if(u32(s->room_state.active+4)&0x20000000u){
  if(placed.bytes){
   const gh_scene_status status=room_r102_release_om094(s,&placed,0x47c,frontier);
   if(status)return status;
  }
 }else{
  if(placed.bytes&&(placed.size<0x5bc||placed.bytes[0x2fe]!=0x56||placed.bytes[0x2ff]!=3)){
   *frontier=0x460;return GH_SCENE_UNSUPPORTED;
  }
  const gh_scene_scenario_view scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
  int32_t slot;
  uint32_t pc=0;
  const gh_scenario_exec_status status=gh_scenario_exec_002c3890(scenario,s->scenario_threads,
   -1,room_r102_gate_bf8,s,0,&slot,&pc);
  if(status){
   *frontier=pc?pc:0x454;
   return status==GH_SCENARIO_EXEC_MISSING?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
  }
  if(placed.bytes){
   uint8_t *flags=(uint8_t*)placed.bytes+0x5b8;
   w32(flags,u32(flags)|8u);
  }
 }
 s->r102.om094_complete=1;
 *frontier=0;
 return GH_SCENE_OK;
}

static gh_scene_status room_r102_register_followups(gh_game_services *s,uint32_t *frontier)
{
 if(!s->r102.work.pointer||!s->room_state.active||s->room_state.size<0x1614)
  return GH_SCENE_ARGUMENT;
 const gh_scene_scenario_view scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
 static const gh_native_task_entry entries[]={
  room_r102_reinforce_2720,room_r102_mount_2868,room_r102_counter,room_r102_start_action_0798
 };
 static const uint32_t callsites[]={0x384,0x3ac,0x3c0,0x3d4};
 for(;s->r102.followup_stage<4;++s->r102.followup_stage){
  const unsigned stage=s->r102.followup_stage;
  if(stage==1&&(u32(s->room_state.active+4)&0x00800000u))continue;
  int32_t slot;
  uint32_t pc=0;
  gh_scenario_exec_status status=gh_scenario_exec_002c3890(scenario,s->scenario_threads,
   -1,entries[stage],s,0,&slot,&pc);
  if(status){
   *frontier=pc?pc:callsites[stage];
   return status==GH_SCENARIO_EXEC_MISSING?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
  }
 }
 *frontier=0;
 return GH_SCENE_OK;
}

#include "game_services_r101_deferred.inc"


static gh_r100_script_status room_r100_checkpoint(void *context,uint32_t *frontier);

static gh_scene_status room_r103_status(gh_game_services *s,uint32_t *frontier,
 uint32_t address,gh_scene_status status)
{
 *frontier=address;
 s->frontier=address;s->frontier_module_code=address&&address<0x100000?8:0;
 return status;
}

static int room_r103_sleep(gh_game_services *s,int32_t frames)
{
 if(gh_task_threads_sleep(s->scenario_threads,frames)==GH_THREAD_OK)return 0;
 s->r103_task_frontier=0x2d5aa0;
 return 1;
}

static int room_r103_set_lock(gh_game_services *s,uint8_t stamp,int enabled)
{
 uint32_t pc=0;
 if(!gh_enemy_ems_set_stamp_lock_off_00295c10(s->b.init,stamp,enabled,&pc))return 0;
 s->r103_task_frontier=pc?pc:0x295c10;
 return 1;
}

static int room_stamp_muteki(gh_game_services *s,uint8_t stamp,uint32_t timer,uint32_t *pc)
{
 gh_game_title_player *actor;
 if(gh_enemy_manager_get_00290868(s->b.init,stamp,&actor)){
  *pc=0x295978;return 1;
 }
 if(actor){
  if(!actor->view.bytes||actor->view.size<0x550){
   *pc=0x295b80;return 1;
  }
  w32(actor->view.bytes+0x54c,timer);
 }
 return 0;
}

static int room_r103_set_muteki(gh_game_services *s,uint8_t stamp,uint32_t timer)
{
 return room_stamp_muteki(s,stamp,timer,&s->r103_task_frontier);
}

#include "game_services_r103_wave_trace.inc"

/* REL0258 refreshes protection until each wave's bit opens. */
static const uint8_t r103_waves[][2]={{2,3},{6,7},{4,5},{0,1}};

static void room_r103_protection_0258(void *context,int32_t argument)
{
 gh_game_services *s=context;
 (void)argument;
 for(;;){
  const uint32_t flags=u32((const uint8_t *)s->b.work+0x5ec);
  for(unsigned wave=0;wave<4;++wave){
   if(flags&(0x80000000u>>wave))continue;
   const uint8_t *stamps=r103_waves[wave];
   if(room_r103_set_muteki(s,stamps[0],0x41a00000u)||room_r103_set_muteki(s,stamps[1],0x41a00000u)||
      room_r103_set_lock(s,stamps[0],1)||room_r103_set_lock(s,stamps[1],1))return;
  }
  if((flags&0x10000000u)||room_r103_sleep(s,1))return;
 }
}

static int room_r103_wave_centers(gh_game_services *s,unsigned first,float centers[2][3])
{
 for(unsigned i=0;i<2;++i){
  gh_at_native_unit unit;
  if(gh_scene_at_find_id_002c3118(&s->scene_at,first+i,&unit)||
     gh_scene_at_center_002c0e78(unit,centers[i])){
   s->r103_task_frontier=0x2c2a48;return 1;
  }
 }
 return 0;
}

static int room_r103_wave_begin(gh_game_services *s,unsigned wave,float centers[2][3])
{
 uint8_t *flags=(uint8_t *)s->b.work+0x5ec;
 w32(flags,u32(flags)|(0x80000000u>>wave));
 const uint8_t *stamps=r103_waves[wave];
 for(unsigned i=0;i<2;++i){
  uint32_t pc=0;
  if(gh_enemy_ems_set_stamp_goto_timed_00295f80(s->enemies,s->b.init,
     stamps[i],centers[i],2,0,0x43160000u,&pc)){
   s->r103_task_frontier=pc?pc:0x295f80;return 1;
  }
 }
 if(room_r103_set_lock(s,stamps[0],0)||room_r103_set_lock(s,stamps[1],0))return 1;
 uint32_t pc=0;
 if(room_r100_program_se(s,(int16_t)(0x32+wave),&pc)){
  s->r103_task_frontier=pc?pc:0x2cb8a0;return 1;
 }
 QA_R103_WAVE(s,"wave_begin",(int)wave,-1,0);
 return 0;
}

static int room_r103_dead(gh_game_services *s,uint8_t stamp,int *dead)
{
 gh_game_title_player *actor;
 if(gh_enemy_manager_get_00290868(s->b.init,stamp,&actor)){
  s->r103_task_frontier=0x295978;return 1;
 }
 *dead=1;
 if(actor&&gh_r100_enemy_dead_0028fb38(&s->room_state,actor,dead)){
  s->r103_task_frontier=0x28fb38;return 1;
 }
 QA_R103_WAVE(s,"dead_poll",-1,(int)stamp,*dead);
 return 0;
}

/* REL0448 starts the two positional room-bank lines 30 and 120 ticks in. */
static void room_r103_dialogue_0448(void *context,int32_t argument)
{
 gh_game_services *s=context;
 (void)argument;
 for(unsigned stamp=0;stamp<2;++stamp){
  if(room_r103_sleep(s,stamp?0x5a:0x1e))return;
  gh_game_title_player *actor=NULL;
  if(gh_enemy_manager_get_00290868(s->b.init,(uint8_t)stamp,&actor)){
   s->r103_task_frontier=0x295978;return;
  }
  if(!actor)continue;
  uint32_t handle=0,pc=0;
  gh_enemy_ems_live live;
  if(gh_enemy_ems_handle_for_actor(s->enemies,actor,&handle)||!handle||
     gh_enemy_ems_live_at(s->enemies,handle,&live)||live.actor!=actor||!live.model){
   s->r103_task_frontier=0x295978;return;
  }
  const gh_motion_sound_request request={.model=live.model,.actor=&actor->view,
      .bank=2,.program=(int16_t)(0x39+stamp)};
  if(gh_actor_attached_sound_motion(&s->enemy_sound,&request,&handle,&pc)){
   s->r103_task_frontier=pc?pc:0x2cba48;return;
  }
 }
}

/* REL0E54 releases the two protected middle bosses after the six reinforcements. */
static int room_r103_wait_camera(gh_game_services *s)
{
 uint32_t pc=0;
 for(;;){
  int ended;
  if(room_r100_camera_ended(s,&ended,&pc)){
   s->r103_task_frontier=pc?pc:0x2c4040;return 1;
  }
  if(ended)return 0;
  if(room_r103_sleep(s,1))return 1;
 }
}

/* REL0BC0 and 0CF0 query the saved break state first. The OM326
 * virtual call at +A4 (1BFFE0) requests state 2. The regular object
 * Move owns the actual break, collision change and removal. */
static int room_r103_open_panel(gh_game_services *s,const char *name)
{
 uint32_t pc=0;
 const gh_r100_roof_bindings query={.pools=&s->pools,.room=&s->room_state,
  .object_view=room_r100_om_view,.context=s};
 int broken;
 if(gh_r100_roof_is_broken_002c5168(&query,name,&broken,&pc)){
  s->r103_task_frontier=pc?pc:0x2c5168;return 1;
 }
 if(broken)return 0;
 gh_r100_om_view placed;
 if(gh_r100_find_om_0014fd98(&s->pools,room_r100_om_view,s,name,&placed,&pc)){
  s->r103_task_frontier=pc?pc:0x14fd98;return 1;
 }
 const gh_om_object *object=room_registered_om(s,&placed);
 if(!object||object->source.type!=0x326||object->view.original_vtable214!=0x4251c0||
    !object->view.bytes||object->view.size<0x5b4){s->r103_task_frontier=0x1bffe0;return 1;}
 uint8_t *p=object->view.bytes;
 if(!(u32(p+0x5b0)&2u)){
  w32(p+0x5b0,u32(p+0x5b0)|1u);
  w32(p+0x2f4,2);
 }
 if(room_r100_program_se(s,0xc,&pc)){s->r103_task_frontier=pc?pc:0x2cb8a0;return 1;}
 return 0;
}

/* REL0B08..0E38. Stamps 0/1 act during A00 only. Stamps 8/9
 * are new EMS entries and stay suspended after their respective shots
 * until endSoftEvent resumes the room. */
static int room_r103_reinforcements(gh_game_services *s)
{
 uint32_t *pc=&s->r103_task_frontier;
 if(room_wait_event_start_ok_002c3e88(s,pc))return 1;
 gh_soft_event_start start={0};
 if(room_r100_start_soft(s,&start,0,pc))return 1;
 gh_room_camera_start opening={0};
 if(room_r100_set_camera(s,&opening,"A00",pc))return 1;
 for(uint8_t i=0;i<2;++i)
  if(gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies,s->b.init,i,0,pc))return 1;
 if(room_r100_program_se(s,0x37,pc)||
    gh_enemy_ems_start_stamp_action_00295ce8(s->enemies,s->b.init,0,pc)||
    room_r103_sleep(s,3)||
    gh_enemy_ems_start_stamp_action_00295ce8(s->enemies,s->b.init,1,pc)||
    room_r103_wait_camera(s))return 1;
 for(uint8_t i=0;i<2;++i)
  if(gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies,s->b.init,i,1,pc))return 1;
 for(uint8_t i=0;i<2;++i){
  if(room_r103_open_panel(s,i?"om25":"om26"))return 1;
  if(!i){
   uint8_t *flags=(uint8_t *)s->b.work+0x5e4;
   w32(flags,u32(flags)&~0x04010000u);
  }
  gh_room_camera_start shot={0};
  if(room_r100_set_camera(s,&shot,i?"A02":"A01",pc))return 1;
  gh_enemy_ems_set_call call={0};
  gh_game_title_player *spawned;
  const uint8_t stamp=8+i;
  if(gh_enemy_ems_set_002952d0(s->enemies,&call,stamp,&spawned,pc)||
     gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies,s->b.init,stamp,0,pc)||
     room_r100_program_se(s,0x35+i,pc)||room_r103_wait_camera(s)||
     gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies,s->b.init,stamp,1,pc))return 1;
 }
 gh_soft_event_end end={0};
 if(room_r100_end_live_soft(s,&end,pc))return 1;
 QA_R103_WAVE(s,"reinforcements_ready",4,-1,0);
 for(;;){
  int dead;
  if(room_r103_dead(s,8,&dead))return 1;
  if(dead){
   if(room_r103_dead(s,9,&dead))return 1;
   if(dead)return 0;
  }
  if(room_r103_sleep(s,1))return 1;
 }
}

static int room_r103_boss_wave(gh_game_services *s)
{
 uint8_t *flags=(uint8_t *)s->b.work+0x5ec;
 s->b.sound_control->bgm_state_13c=1;
 w32(flags,u32(flags)|0x10000000u);

 uint32_t pc=0;
 gh_soft_event_start start={0};
 if(room_r100_start_soft(s,&start,0,&pc)){
  s->r103_task_frontier=pc?pc:0x2c39b0;return 1;
 }
 gh_room_camera_start camera={0};
 if(room_r100_set_camera(s,&camera,"A03",&pc)){
  s->r103_task_frontier=pc?pc:0x2c3ed8;return 1;
 }

 const uint8_t *stamps=r103_waves[3];
 const uint32_t drops[]={0x3d1,0x3d7};
 for(unsigned i=0;i<2;++i){
  gh_game_title_player *actor;
  if(gh_enemy_manager_get_00290868(s->b.init,stamps[i],&actor)){
   s->r103_task_frontier=0x295978;return 1;
  }
  if(!actor)continue;
  if(!actor->view.bytes||actor->view.size<0x564){
   s->r103_task_frontier=0x295e38;return 1;
  }
  w32(actor->view.bytes+0x560,drops[i]);
 }
 for(unsigned i=0;i<2;++i){
  if(gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies,s->b.init,stamps[i],0,&pc)){
   s->r103_task_frontier=pc?pc:0x295bc0;return 1;
  }
 }
 for(unsigned i=0;i<2;++i){
  if(room_r103_set_muteki(s,stamps[i],0x42700000u))return 1;
 }
 float centers[2][3];
 if(room_r103_wave_centers(s,2,centers))return 1;
 for(unsigned i=0;i<2;++i){
  if(gh_enemy_ems_set_stamp_goto_timed_00295f80(s->enemies,s->b.init,
     stamps[i],centers[i],3,0,0x43160000u,&pc)){
   s->r103_task_frontier=pc?pc:0x295f80;return 1;
  }
 }
 if(room_r103_set_lock(s,stamps[0],0)||room_r103_set_lock(s,stamps[1],0))return 1;
 if(room_r100_program_se(s,0x38,&pc)){
  s->r103_task_frontier=pc?pc:0x2cb8a0;return 1;
 }
 if(room_r103_wait_camera(s))return 1;
 gh_soft_event_end end={0};
 if(room_r100_end_live_soft(s,&end,&pc)){
  s->r103_task_frontier=pc?pc:0x2c3c10;return 1;
 }
 if(gh_game_cockpit_show_middle_boss(s->cockpit)){
  s->r103_task_frontier=0xf88;return 1;
 }
 QA_R103_WAVE(s,"boss_ready",3,-1,0);
 return 0;
}

static int room_r103_outro_1000(gh_game_services *s)
{
 float positions[2][3];
 for(uint8_t stamp=0;stamp<2;++stamp){
  gh_game_title_player *actor=NULL;
  if(gh_enemy_manager_get_00290868(s->b.init,stamp,&actor)){
   s->r103_task_frontier=0x295978;return 1;
  }
  if(actor&&actor->view.alias_f0)memcpy(positions[stamp],actor->view.alias_f0,12);
  else if(!actor&&s->b.math_globals&&s->b.math_globals->loaded)
   memcpy(positions[stamp],s->b.math_globals->zero_vector,12);
  else{
   s->r103_task_frontier=0x295ab8;return 1;
  }
 }
 if(gh_scene_at_add_r103_messages_002c2f90(&s->scene_at,s->r103_work,positions,s->r103_message_areas)){
  s->r103_task_frontier=s->scene_at.frontier?s->scene_at.frontier:0x2c2f90;return 1;
 }
 s->r103_work=(gh_r207_allocation){0};

 float alpha=1.0f;
 uint32_t pc=0;
 do {
  fenv_t saved;
  if(feholdexcept(&saved)){
   s->r103_task_frontier=0x1124;return 1;
  }
  if(fesetround(FE_TONEAREST)){
   (void)fesetenv(&saved);
   s->r103_task_frontier=0x1124;return 1;
  }
  volatile float next=alpha-0.02f;
  alpha=next;
  if(fesetenv(&saved)){
   s->r103_task_frontier=0x1124;return 1;
  }
  if(gh_r100_scroll_layer_alpha_002db318(&s->pools,&s->meshes,1,alpha,&pc)){
   s->r103_task_frontier=pc?pc:0x2db318;return 1;
  }
  if(room_r103_sleep(s,1))return 1;
 } while(alpha>0.1f);
 if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,1,0,&pc)){
  s->r103_task_frontier=pc?pc:0x2db2b0;return 1;
 }
 gh_at_native_unit jump;
 if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,1,&jump)){
  s->r103_task_frontier=0x2c2ae0;return 1;
 }
 int enabled;
 if(!jump.bytes||gh_scene_at_set_enabled(&s->scene_at,jump,1,&enabled)||!enabled){
  s->r103_task_frontier=s->scene_at.frontier?s->scene_at.frontier:0x2c28f8;return 1;
 }
 QA_R103_WAVE(s,"return_jump_enabled",-1,-1,0);
 return 0;
}

/* REL0670 starts the arena BGM and closes the return jump. */
static void room_r103_arena_0670(void *context,int32_t argument)
{
 gh_game_services *s=context;
 (void)argument;
 if(!s->b.sound_control||!s->b.sound_control->initialized){
  s->r103_task_frontier=0x2d0ab8;return;
 }
 s->b.sound_control->bgm_state_13c=2;
 gh_at_native_unit jump;
 if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,1,&jump)){
  s->r103_task_frontier=0x2c2ae0;return;
 }
 int original;
 if(!jump.bytes||gh_scene_at_set_enabled(&s->scene_at,jump,0,&original)||!original){
  s->r103_task_frontier=s->scene_at.frontier?s->scene_at.frontier:0x2c29a0;return;
 }
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
 int32_t slot;
 uint32_t pc=0;
 if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r103_protection_0258,s,-1,&slot,&pc)){
  s->r103_task_frontier=pc?pc:0x6ec;return;
 }
 if(room_r103_sleep(s,30))return;

 float centers[2][3];
 if(room_r103_wave_centers(s,0,centers))return;
 if(room_r103_wave_begin(s,0,centers))return;
 uint32_t elapsed=0;
 for(;elapsed<0x709;++elapsed){
  int dead;
  if(room_r103_dead(s,2,&dead))return;
  if(dead)break;
  if(room_r103_dead(s,3,&dead))return;
  if(dead)break;
  if(room_r103_sleep(s,1))return;
 }
 if(room_r103_wave_begin(s,1,centers))return;
 for(;;){
  unsigned dead_count=0;
  for(unsigned wave=0;wave<2;++wave){
   for(unsigned i=0;i<2;++i){
    int dead;
    if(room_r103_dead(s,r103_waves[wave][i],&dead))return;
    dead_count+=(unsigned)dead;
   }
  }
  uint8_t *flags=(uint8_t *)s->b.work+0x5ec;
  if(dead_count>=2&&!(u32(flags)&0x04000000u)){
   w32(flags,u32(flags)|0x04000000u);
   if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r103_dialogue_0448,s,0,&slot,&pc)){
    s->r103_task_frontier=pc?pc:0x974;return;
   }
  }
  if(dead_count==4)break;
  ++elapsed;
  if(room_r103_sleep(s,1))return;
 }
 if(room_r103_wave_begin(s,2,centers))return;
 for(;;){
  int all_dead=1;
  for(unsigned wave=0;wave<3&&all_dead;++wave){
   for(unsigned i=0;i<2&&all_dead;++i)
    if(room_r103_dead(s,r103_waves[wave][i],&all_dead))return;
  }
  if(all_dead)break;
  ++elapsed;
  if(room_r103_sleep(s,1))return;
 }
 unsigned level;
 if(gh_core_save_game_level_001fa010(s->b.save,s->b.boot_elf,s->b.boot_elf_bytes,&level)){
  s->r103_task_frontier=0x1fa010;return;
 }
 if(((elapsed<0xb23&&level>2)||level>4)&&room_r103_reinforcements(s))return;
 if(room_r103_boss_wave(s))return;
 for(;;){
  int dead;
  if(room_r103_dead(s,0,&dead))return;
  if(dead){
   if(room_r103_dead(s,1,&dead))return;
   if(dead)break;
  }
  if(room_r103_sleep(s,1))return;
 }
 uint8_t *saved=s->room_state.active+4;
 w32(saved,u32(saved)|0x40000000u);
 if(room_r103_sleep(s,30))return;
 s->b.sound_control->bgm_state_13c=0;
 (void)room_r103_outro_1000(s);
}

static void room_r103_entry_0538(void *context,int32_t argument)
{
 gh_game_services *s=context;
 (void)argument;
 const uint32_t position[]={0x41a00000,0x3cf5c28f,0xc2b8bd71};
 const uint32_t rotation[]={0,0xbfcccccd,0};
 uint8_t *flags=s->room_state.active+4;
 w32(flags,u32(flags)|0x80000000u);
 const gh_title_player_view *child=s->player_tail.active_child&&s->player_tail.child_original_return?
  &s->player_child.object.view:NULL;
 if(gh_title_player_set_script_pose_0012ce60(&s->title_player.view,child,position,rotation)){
  s->r103_task_frontier=0x12ce60;return;
 }
 if(!(u32((const uint8_t *)s->b.work+0x590)&0x200000u)&&
    room_play_event_wait(s,0x1a,&s->r103_task_frontier))return;
 uint32_t pc=0;
 if(room_r100_checkpoint(s,&pc)){
  s->r103_task_frontier=pc?pc:0x2c05b0;return;
 }
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
 int32_t slot;
 if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r103_arena_0670,s,0,&slot,&pc))
  s->r103_task_frontier=pc?pc:0x644;
}

static gh_scene_status room_r103_init(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!frontier||!s->module.bound||s->module.room!=0x103||s->b.work->room!=0x103||
    !s->room_state.active||s->room_state.size<8)return GH_SCENE_ARGUMENT;
 if(s->r103_initialized)return room_r103_status(s,frontier,0,GH_SCENE_OK);
 gh_heap *heap=s->b.assets->heap;
 if(!s->r103_work.pointer&&gh_heap_allocate(heap,0x138,16,&s->r103_work)!=GH_MEM_OK)
  return room_r103_status(s,frontier,0x30ee08,GH_SCENE_CALLEE);
 gh_id_error hud=gh_game_cockpit_load_middle_boss_0013f330(s->cockpit,s->b.id,s->b.assets->dvd,heap);
 if(!hud)hud=gh_game_cockpit_hide_middle_boss(s->cockpit);
 if(hud){
  const uint32_t pc=gh_game_cockpit_frontier(s->cockpit);
  return room_r103_status(s,frontier,pc?pc:0x13f330,
    hud==GH_ID_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE);
 }
 const uint32_t flags=u32(s->room_state.active+4);
 gh_native_task_entry task=NULL;
 if(!(flags&0x80000000u))task=room_r103_entry_0538;
 else if(!(flags&0x40000000u))task=room_r103_arena_0670;
 if(task){
  const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
  int32_t slot;
  uint32_t pc=0;
  if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,task,s,0,&slot,&pc))
   return room_r103_status(s,frontier,pc?pc:task==room_r103_entry_0538?0x204:0x234,GH_SCENE_CALLEE);
 }
 s->r103_initialized=1;
 QA_R103_WAVE(s,"room_ready",-1,-1,0);
 return room_r103_status(s,frontier,0,GH_SCENE_OK);
}

/* R103Move is the pinned module's 0250 JR RA / NOP. */
static gh_scene_status room_r103_move(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!frontier||!s->module.bound||s->module.room!=0x103||!s->r103_initialized)
  return GH_SCENE_ARGUMENT;
 return room_r103_status(s,frontier,0,GH_SCENE_OK);
}

/* R104 REL04B8 sets the persistent win flag before EV06, then REL0518
 * requests the original results room independently of the local JMP table. */
static void room_r104_victory_04b8(void *context,int32_t argument)
{
 gh_game_services *s=context;
 (void)argument;
 uint8_t *saved=s->room_state.active+4;
 const uint32_t flags=u32(saved);
 if(!(flags&0x40000000u)){
  w32(saved,flags|0x40000000u);
  if(room_play_event_wait(s,6,&s->r104_task_frontier))return;
 }
 const float position[3]={0.0f,0.0f,0.0f};
 uint32_t pc=0;
 if(room_event_begin_jump(s,0x21,position,0.0f,0,0,1,&pc))
  s->r104_task_frontier=pc?pc:0x2c4548;
}

static void room_r104_loop_0540(void *context,int32_t argument)
{
 gh_game_services *s=context;
 (void)argument;
 gh_om_object *reward;
 if(gh_om_factory_create_0030fa98(&s->om_factory,&s->r104_reward,0x3da,0xffff,&reward)||
    !reward){
  s->r104_task_frontier=s->om_factory.frontier?s->om_factory.frontier:0x30fa98;
  return;
 }
 if(gh_om_factory_initialize_runtime_ticket_001c0128(&s->om_factory,reward)){
  s->r104_task_frontier=s->om_factory.frontier?s->om_factory.frontier:0x1c0128;
  return;
 }
 const uint32_t reward_position[]={0xc17b3333,0x3e4ccccd,0xbe19999a};
 const uint32_t reward_rotation[]={0,0xbfc90fdb,0};
 if(gh_om_r101_item_position_001c2630(reward->initialization,(const uint8_t *)reward_position)){
  s->r104_task_frontier=reward->initialization->frontier;
  return;
 }
 memcpy(reward->view.bytes+0x100,reward_rotation,sizeof(reward_rotation));
 w32(reward->view.bytes+0x5b8,u32(reward->view.bytes+0x5b8)|0x10u);
 w32(reward->view.bytes+0x560,0xa5d);
 reward->view.bytes[0x676]|=2;

 const uint32_t player_position[]={0xbfb851ec,0,0x3e99999a};
 const uint32_t player_rotation[]={0,0xbfbc28f6,0};
 const gh_title_player_view *child=s->player_tail.active_child&&s->player_tail.child_original_return?
  &s->player_child.object.view:NULL;
 if(gh_title_player_set_script_pose_0012ce60(&s->title_player.view,child,player_position,player_rotation)){
  s->r104_task_frontier=0x12ce60;
  return;
 }
 if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK){
  s->r104_task_frontier=0x2d5aa0;
  return;
 }
 uint32_t pc=0;
 if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,3,1,&pc)){
  s->r104_task_frontier=pc?pc:0x2db2b0;
  return;
 }
 float alpha=0.1f;
 do{
  const volatile float step=alpha+0.04f;
  alpha=step;
  if(gh_r100_scroll_layer_alpha_002db318(&s->pools,&s->meshes,3,alpha,&pc)){
   s->r104_task_frontier=pc?pc:0x2db318;
   return;
  }
  if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK){
   s->r104_task_frontier=0x2d5aa0;
   return;
  }
 }while(alpha<1.0f);
 if(gh_r100_scroll_layer_alpha_002db318(&s->pools,&s->meshes,3,1.0f,&pc)){
  s->r104_task_frontier=pc?pc:0x2db318;
  return;
 }
 for(;;){
  gh_game_title_player *boss;
  if(gh_enemy_manager_get_00290868(s->b.init,0,&boss)){
   s->r104_task_frontier=0x295978;
   return;
  }
  int dead=1;
  if(boss&&gh_r100_enemy_dead_0028fb38(&s->room_state,boss,&dead)){
   s->r104_task_frontier=0x28fb38;
   return;
  }
  if(dead)break;
  if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK){
   s->r104_task_frontier=0x2d5aa0;
   return;
  }
 }
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
 int32_t slot;
 if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r104_victory_04b8,s,0,&slot,&pc))
  s->r104_task_frontier=pc?pc:0x760;
}

static void room_r104_intro_0380(void *context,int32_t argument)
{
 gh_game_services *s=context;
 (void)argument;
 if(room_play_event_wait(s,5,&s->r104_task_frontier))return;
 if(u32((const uint8_t *)s->b.work+0x594)&0x800u){
  s->r104_task_frontier=0x3c4; /* setEnding__3cE3b(0) */
  return;
 }
 const uint32_t position[]={0xbfb851ec,0,0x3e99999a};
 const uint32_t rotation[]={0,0xbfbc28f6,0};
 const gh_title_player_view *child=s->player_tail.active_child&&s->player_tail.child_original_return?
  &s->player_child.object.view:NULL;
 if(gh_title_player_set_script_pose_0012ce60(&s->title_player.view,child,position,rotation)){
  s->r104_task_frontier=0x12ce60;
  return;
 }
 uint32_t pc=0;
 if(room_r100_checkpoint(s,&pc)){
  s->r104_task_frontier=pc?pc:0x2c05b0;
  return;
 }
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
 int32_t slot;
 if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r104_loop_0540,s,0,&slot,&pc))
  s->r104_task_frontier=pc?pc:0x488;
}

static gh_scene_status room_r104_init(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!frontier||!s->module.bound||s->module.room!=0x104||s->b.work->room!=0x104||
    !s->room_state.active||s->room_state.size<8)return GH_SCENE_ARGUMENT;
 *frontier=0;
 if(s->r104_initialized)return GH_SCENE_OK;
 gh_heap *heap=s->b.assets->heap;
 if(!s->r104_work.pointer&&gh_heap_allocate(heap,4,16,&s->r104_work)!=GH_MEM_OK){
  *frontier=0x30ee08;
  return GH_SCENE_CALLEE;
 }
 const unsigned jump_index=(u32((const uint8_t *)s->b.work+0x594)&0x800u)!=0;
 gh_at_native_unit jump;
 int original;
 for(unsigned i=0;i<2;++i){
  if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,i,&jump)){
   *frontier=0x2c2ae0;
   return GH_SCENE_CALLEE;
  }
  if(gh_scene_at_set_enabled(&s->scene_at,jump,i==jump_index,&original)){
   *frontier=s->scene_at.frontier;
   return GH_SCENE_CALLEE;
  }
 }
 w32(s->r104_work.pointer,jump_index);
 if(!jump_index){
  if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,2,0,frontier))
   return GH_SCENE_CALLEE;
  const gh_id_error hud=gh_game_cockpit_load_boss_0013c818(s->cockpit,s->b.id,s->b.assets->dvd,heap);
  if(hud){
   *frontier=gh_game_cockpit_frontier(s->cockpit);
   if(!*frontier)*frontier=0x13c818;
   return hud==GH_ID_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
  }
 }
 if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,jump_index,&jump)){
  *frontier=0x2c2ae0;
  return GH_SCENE_CALLEE;
 }
 if(gh_scene_at_set_enabled(&s->scene_at,jump,0,&original)){
  *frontier=s->scene_at.frontier;
  return GH_SCENE_CALLEE;
 }
 if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,3,0,frontier)||
    gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,11,0,frontier))
  return GH_SCENE_CALLEE;
 s->b.sound_control->bgm_state_13c=1;
 uint8_t *room_flags=s->room_state.active+4;
 const uint32_t flags=u32(room_flags);
 const int reentry=(flags&0x80000000u)!=0;
 if(!reentry)w32(room_flags,flags|0x80000000u);
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
 int32_t slot;
 if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,
    reentry?room_r104_loop_0540:room_r104_intro_0380,s,0,&slot,frontier)){
  w32(room_flags,flags);
  if(!*frontier)*frontier=0x2c3890;
  return GH_SCENE_CALLEE;
 }
 s->r104_initialized=1;
 return GH_SCENE_OK;
}

/* R104Move at REL0378 is JR RA / NOP. */
typedef struct {uint16_t id,entry;uint8_t argument;} room_area_callback;

/* AtDataSet_exec uses each existing area's own trigger when given zero.
 * Advance the cursor only after the manager accepted the current row. */
static gh_scene_status bind_room_area_callbacks(gh_game_services *s,
 const room_area_callback *rows,size_t count,uint8_t *cursor,uint32_t *frontier)
{
 if(!*cursor)return GH_SCENE_ARGUMENT;
 while(*cursor<=count){
  const room_area_callback *row=rows+(*cursor-1);
  gh_at_native_unit unit;
  if(gh_scene_at_find_id_002c3118(&s->scene_at,row->id,&unit)||
     gh_scene_at_set_jump_info_002c2750(&s->scene_at,unit,0xff,row->entry,row->argument,0)){
   *frontier=0x2c2790;
   return GH_SCENE_CALLEE;
  }
  ++*cursor;
 }
 return GH_SCENE_OK;
}

/* R206 REL01A0/0778 and its actual scenario tasks. Object words in the
 * four-word room allocation are canonical registered handles, never EE pointers. */
static void room_r206_monitor_00000780(void *,int32_t);
static void room_r206_puzzle_00000990(void *,int32_t);
static void room_r206_lever_00000dc0(void *,int32_t);
static void room_r206_wave_00000fa0(void *,int32_t);
static void room_r206_gate_00001150(void *,int32_t);
static void room_r206_entry_00000850(void *,int32_t);
static int room_set_area_enabled(gh_game_services *,uint8_t,int,uint32_t *);
static void room_r206_stop(gh_game_services*s,uint32_t pc){if(!s->r206_task_frontier)s->r206_task_frontier=pc;}
static gh_scene_status room_r206_error(gh_game_services*s,uint32_t*pc,uint32_t at,gh_scene_status status){*pc=at;s->frontier_module_code=at<0x100000?17:0;return status;}
static int room_r206_schedule(gh_game_services*s,gh_native_task_entry entry,int32_t arg,uint32_t*pc){
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};int32_t slot;
 if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,entry,s,arg,&slot,pc)){if(!*pc)*pc=0x2c3890;return 1;}return 0;
}
static int room_r206_find(gh_game_services*s,const char*name,uint32_t kind,gh_om_object**out,uint32_t*pc){
 gh_r100_om_view view={0};*out=NULL;
 if(gh_r100_find_om_0014fd98(&s->pools,room_r100_om_view,s,name,&view,pc))return 1;
 if(!view.identity)return 0;const gh_om_object*o=room_registered_om(s,&view);
 if(!o||view.identity!=o->view.bytes||o->runtime_created||o->source.type!=kind||!o->initialization||
    gh_om_registered_model_owner(&o->initialization->model,NULL)!=o){*pc=0x14fd98;return 1;}
 if((kind==0x35e||kind==0x35f)&&gh_om35ef_registered_owner(&o->initialization->model,NULL)!=o){*pc=0x14fd98;return 1;}
 if(kind==0x34f&&gh_om34f_registered_owner(&o->initialization->model,NULL)!=o){*pc=0x14fd98;return 1;}
 *out=(gh_om_object*)o;return 0;
}
static int room_r206_resolve(gh_game_services*s,uint32_t handle,uint32_t kind,gh_om_object**out,uint32_t*pc){
 *out=NULL;if(!handle)return 0;void*registered=NULL;
 if(gh_room_object_lookup(&s->pools,handle,GH_ROOM_OBJECT_OM,&s->om_factory,&registered)){*pc=0x14fd98;return 1;}
 gh_om_object*o=registered;
 if(!o||!o->registered||o->handle!=handle||o->runtime_created||o->source.type!=kind||!o->initialization||
    gh_om_registered_model_owner(&o->initialization->model,NULL)!=o){*pc=0x14fd98;return 1;}
 if((kind==0x35e||kind==0x35f)&&gh_om35ef_registered_owner(&o->initialization->model,NULL)!=o){*pc=0x14fd98;return 1;}
 if(kind==0x34f&&gh_om34f_registered_owner(&o->initialization->model,NULL)!=o){*pc=0x14fd98;return 1;}
 *out=o;return 0;
}
static int room_r206_slot(gh_game_services*s,unsigned index,gh_om_object**out,uint32_t*pc){
 if(!s->r206_work.pointer||index>=4){*pc=0x1a0;return 1;}
 return room_r206_resolve(s,u32((const uint8_t*)s->r206_work.pointer+4*index),index<2?0x34e:0x35e,out,pc);
}
static int room_r206_position(gh_game_services*s,gh_om_object*o,const float position[4],uint32_t*pc){
 gh_om_object*live=NULL;if(!o||room_r206_resolve(s,o->handle,o->source.type,&live,pc)||live!=o)return 1;
 /* Base virtual+74 (1B7E50): XYZ copy to cached490/F0 and dirty10. */
 memcpy(o->view.bytes+0x490,position,12);memcpy(o->view.alias_f0,position,12);w32(o->view.bytes+0x5b8,u32(o->view.bytes+0x5b8)|0x10u);return 0;
}
static int room_r206_set_layer(gh_game_services*s,unsigned layer,int enabled,uint32_t*pc){
 uint32_t changed;if(gh_collision_scroll_set_layer_enabled_00133330(&s->scene_tables,&s->r100.collision,layer,enabled,&changed)){*pc=0x133330;return 1;}return 0;
}
static int room_r206_gate_collision(gh_game_services*s,gh_om_object*gate,uint32_t*pc){
 uint64_t key;memcpy(&key,gate->view.bytes+0x540,8);uint32_t changed;
 if(gh_collision_scroll_set_key_enabled_001331b8(&s->scene_tables,&s->r100.collision,key,0,&changed)){*pc=0x1331b8;return 1;}return 0;
}
static gh_scene_status room_r206_init(void*context,uint32_t*pc){
 gh_game_services*s=context;if(!s||!pc||!s->b.work||s->b.work->room!=0x206||!s->module.bound||s->module.room!=0x206||s->module.init_offset!=0x1a0||!gh_room_module_r206_globals(&s->module)||!s->room_state.active||s->room_state.size<0x1650)return GH_SCENE_ARGUMENT;
 *pc=0;
 if(!s->r206_work.pointer){if(!s->b.assets||gh_heap_allocate(s->b.assets->heap,16,16,&s->r206_work))return room_r206_error(s,pc,0x30f550,GH_SCENE_CALLEE);s->r206_init_stage=1;}
 static const room_area_callback areas[]={{3,0x1600,0},{4,0x1638,0},{5,0x1678,0}};
 if(s->r206_init_stage<=3){gh_scene_status status=bind_room_area_callbacks(s,areas,3,&s->r206_init_stage,pc);if(status)return room_r206_error(s,pc,*pc?*pc:0x2c2790,status);}
 if(s->r206_init_stage==4){s->r206_saved_flags=u32(s->room_state.active+4);if(!(s->r206_saved_flags&0x80000000u)&&room_r206_schedule(s,room_r206_monitor_00000780,0,pc))return room_r206_error(s,pc,*pc,GH_SCENE_CALLEE);++s->r206_init_stage;}
 while(s->r206_init_stage<=7){unsigned id=s->r206_init_stage-2;if(room_set_area_enabled(s,(uint8_t)id,!(s->r206_saved_flags&0x80000000u),pc))return room_r206_error(s,pc,*pc?*pc:0x2c0e20,GH_SCENE_CALLEE);++s->r206_init_stage;}
 if(s->r206_init_stage==8){gh_om_object*gate=NULL;if(room_r206_find(s,"gate_01",0x356,&gate,pc))return room_r206_error(s,pc,*pc,GH_SCENE_UNSUPPORTED);s->r206_gate_handle=gate?gate->handle:0;++s->r206_init_stage;}
 if(s->r206_init_stage==9){gh_om_object*gate=NULL;if(room_r206_resolve(s,s->r206_gate_handle,0x356,&gate,pc))return room_r206_error(s,pc,*pc,GH_SCENE_UNSUPPORTED);
  if(gate){if(s->r206_saved_flags&0x40000000u){if(room_r206_gate_collision(s,gate,pc))return room_r206_error(s,pc,*pc,GH_SCENE_UNSUPPORTED);}else w32(gate->view.bytes+0x5b8,u32(gate->view.bytes+0x5b8)|8u);}++s->r206_init_stage;}
 if(s->r206_init_stage==10){if((s->r206_saved_flags&0x40000000u)&&s->r206_gate_handle){gh_om_object*gate=NULL;if(room_r206_resolve(s,s->r206_gate_handle,0x356,&gate,pc)||!gate)return room_r206_error(s,pc,*pc?*pc:0x410,GH_SCENE_UNSUPPORTED);w32(gate->view.bytes+0x5a0,u32(gate->view.bytes+0x5a0)|1u);
   if(gh_om_retire_mark_00312708(&s->om_factory,gate->handle,s->b.voices,pc))return room_r206_error(s,pc,*pc?*pc:0x312708,GH_SCENE_UNSUPPORTED);}++s->r206_init_stage;}
 if(s->r206_init_stage==11){if(!(s->r206_saved_flags&0x40000000u)&&room_r206_schedule(s,room_r206_puzzle_00000990,0,pc))return room_r206_error(s,pc,*pc,GH_SCENE_CALLEE);++s->r206_init_stage;}
 if(s->r206_init_stage==12){gh_om_object*door=NULL,*lever=NULL;if(room_r206_find(s,"door_1",0x35f,&door,pc)||room_r206_find(s,"lever_1",0x34f,&lever,pc))return room_r206_error(s,pc,*pc,GH_SCENE_UNSUPPORTED);s->r206_door_handle=door?door->handle:0;s->r206_lever_handle=lever?lever->handle:0;++s->r206_init_stage;}
 if(s->r206_init_stage==13){if(s->r206_door_handle&&s->r206_lever_handle){gh_om_object*lever=NULL;if(room_r206_resolve(s,s->r206_lever_handle,0x34f,&lever,pc)||gh_om34f_close_fix_001a4e88(lever,pc))return room_r206_error(s,pc,*pc?*pc:0x1a4e88,GH_SCENE_UNSUPPORTED);}++s->r206_init_stage;}
 if(s->r206_init_stage==14){if(s->r206_door_handle&&s->r206_lever_handle){gh_om_object*lever=NULL,*door=NULL;if(room_r206_resolve(s,s->r206_lever_handle,0x34f,&lever,pc)||room_r206_resolve(s,s->r206_door_handle,0x35f,&door,pc)||gh_om34f_connect_door_001a4f30(lever,door,pc))return room_r206_error(s,pc,*pc?*pc:0x1a4f30,GH_SCENE_UNSUPPORTED);}++s->r206_init_stage;}
 static const char*const names[]={"sw_1","sw_2","st_1","st_2"};
 while(s->r206_init_stage<=18){const unsigned i=s->r206_init_stage-15;gh_om_object*o=NULL;if(room_r206_find(s,names[i],i<2?0x34e:0x35e,&o,pc))return room_r206_error(s,pc,*pc,GH_SCENE_UNSUPPORTED);w32((uint8_t*)s->r206_work.pointer+4*i,o?o->handle:0);++s->r206_init_stage;}
 while(s->r206_init_stage<=20){const unsigned i=s->r206_init_stage-19;if(s->r206_saved_flags&0x40000000u){gh_om_object*sw=NULL;if(room_r206_slot(s,i,&sw,pc))return room_r206_error(s,pc,*pc,GH_SCENE_UNSUPPORTED);if(sw)w32(sw->view.alias_f0+4,0xbe4ccccd);}++s->r206_init_stage;}
 while(s->r206_init_stage<=24){const unsigned i=(s->r206_init_stage-21)/2;if(s->r206_saved_flags&0x40000000u){gh_om_object*stone=NULL;if(room_r206_slot(s,i+2,&stone,pc))return room_r206_error(s,pc,*pc,GH_SCENE_UNSUPPORTED);if(stone){if(s->r206_init_stage&1u){const gh_room_r206_globals*g=gh_room_module_r206_globals(&s->module);if(!g||room_r206_position(s,stone,g->vectors_1c00_1c10[i],pc))return room_r206_error(s,pc,*pc?*pc:0x6c8,GH_SCENE_UNSUPPORTED);}else if(gh_om35e_set_stop_001b0b08(stone))return room_r206_error(s,pc,0x1b0b08,GH_SCENE_UNSUPPORTED);}}++s->r206_init_stage;}
 if(s->r206_init_stage==25){if((s->r206_saved_flags&0x40000000u)&&room_r206_set_layer(s,1,0,pc))return room_r206_error(s,pc,*pc,GH_SCENE_UNSUPPORTED);++s->r206_init_stage;}
 if(s->r206_init_stage==26){if(room_r206_schedule(s,room_r206_lever_00000dc0,0,pc))return room_r206_error(s,pc,*pc,GH_SCENE_CALLEE);++s->r206_init_stage;}
 return GH_SCENE_OK;
}
static gh_scene_status room_r206_move(void*context,uint32_t*pc){
 gh_game_services*s=context;if(!s||!pc||!s->module.bound||s->module.room!=0x206||s->module.move_offset!=0x778||!s->r206_work.pointer||s->r206_init_stage!=27||!s->b.work||s->b.work->room!=0x206)return GH_SCENE_ARGUMENT;
 *pc=0;return GH_SCENE_OK; /* Original Move778 is JR RA/NOP. */
}
static int room_r206_sleep(gh_game_services*s,unsigned ticks,uint32_t*pc){if(gh_task_threads_sleep(s->scenario_threads,(uint16_t)ticks)){*pc=0x2d5aa0;return 1;}return 0;}
static int room_r206_count_live(gh_game_services*s,unsigned*out,uint32_t*pc){
 const gh_game_init_state*init=s->b.init;if(!init){*pc=0x14c8;return 1;}*out=0;
 if(!init->enemy_top){if(u32(init->enemies+0x500)){*pc=0x14c8;return 1;}return 0;}
 unsigned slot=64;for(unsigned i=0;i<64;++i)if(init->enemy_top==init->enemies+i*20){slot=i;break;}
 uint64_t visited=0;while(slot!=UINT8_MAX){
  if(slot>=64||(visited&(UINT64_C(1)<<slot))||init->enemies[slot*20+16]!=1||!init->enemy_actors[slot]){*pc=0x14c8;return 1;}visited|=UINT64_C(1)<<slot;
  const gh_game_title_player*actor=init->enemy_actors[slot];if(!actor->view.bytes||actor->view.size<0x642){*pc=0x14c8;return 1;}
  const unsigned kind=(unsigned)(u32(actor->view.bytes+0x2fc)>>16);if(kind>=0x200&&kind<0x2a0){int dead=1;if(gh_r100_enemy_dead_0028fb38(&s->room_state,actor,&dead)){*pc=0x28fb38;return 1;}if(!dead)++*out;}
  slot=init->enemy_next[slot];
 }return 0;
}
static void room_r206_monitor_00000780(void*context,int32_t arg){
 gh_game_services*s=context;uint32_t pc=0;int remaining=1;if(arg||s->b.work->room!=0x206||s->room_state.size<0x1614){room_r206_stop(s,0x780);return;}
 while(u32(s->room_state.active+0x1610)<4&&!(u32(s->room_state.active+4)&0x80000000u)){
  if(u32((const uint8_t*)s->b.work+0x5ec)&0x80000000u){unsigned live;if(room_r206_count_live(s,&live,&pc)){room_r206_stop(s,pc);return;}
   if(live<8){const int prior=remaining;--remaining;if(prior<0){if(room_r206_schedule(s,room_r206_wave_00000fa0,0,&pc)){room_r206_stop(s,pc);return;}remaining=360;}}}
  if(room_r206_sleep(s,1,&pc)){room_r206_stop(s,pc);return;}
 }
}
static int room_r206_near_stone(gh_game_services*s,unsigned index,const float target[4],int*near,uint32_t*pc){
 gh_om_object*stone=NULL;*near=0;if(room_r206_slot(s,index+2,&stone,pc)||!stone){if(!*pc)*pc=0x1570;return 1;}
 const uint8_t*p=stone->view.bytes;if(p[0x624])return 0;
 float x,z;memcpy(&x,stone->view.alias_f0,4);memcpy(&z,stone->view.alias_f0+8,4);
 if(!isfinite(x)||!isfinite(z)){*pc=0x1570;return 1;}
 fenv_t saved;if(fegetenv(&saved)||fesetround(FE_TOWARDZERO)){*pc=0x1570;return 1;}
 const volatile float dx=target[0]-x,dz=target[2]-z,xx=dx*dx,zz=dz*dz,squared=xx+zz;
 const float distance=sqrtf(squared);*near=distance<=3.0f;if(fesetenv(&saved)){*pc=0x1570;return 1;}return 0;
}
static int room_r206_puzzle_sample(gh_game_services*s,int*complete,uint32_t*pc){
 const gh_room_r206_globals*g=gh_room_module_r206_globals(&s->module);if(!g){*pc=0x990;return 1;}int covered[2]={0};
 for(unsigned target=0;target<2;++target){for(unsigned stone=0;stone<2;++stone){int near;if(room_r206_near_stone(s,stone,g->vectors_1c00_1c10[target],&near,pc))return 1;if(near){covered[target]=1;break;}}
  gh_om_object*sw=NULL;if(room_r206_slot(s,1-target,&sw,pc))return 1;if(sw)w32(sw->view.alias_f0+4,covered[target]?0xbe4ccccd:0);}
 *complete=covered[0]&&covered[1];return 0;
}
static int room_checkpoint_pose(gh_game_services *s,const uint32_t position[3],
 const uint32_t angles[3],uint32_t *pc)
{
 const gh_checkpoint_bindings bindings={s->b.work,s->b.save,&s->prepare,s->b.init,
  &s->title_player.view,s->b.stage->work_area,sizeof(s->b.stage->work_area)};
 const gh_checkpoint_status status=gh_game_checkpoint_pose_002c05b0(&s->checkpoint,&bindings,position,angles);
 *pc=status?(s->checkpoint.frontier?s->checkpoint.frontier:0x2c05b0):0;
 return status!=GH_CHECKPOINT_OK;
}
static int room_r206_checkpoint_pose(gh_game_services*s,uint32_t*pc){
 const uint32_t position[]={0xc190cccd,0x3e9eb852,0x42926666},angles[]={0,0x4046d3f2,0};
 return room_checkpoint_pose(s,position,angles,pc);
}
static void room_r206_puzzle_00000990(void*context,int32_t arg){
 gh_game_services*s=context;uint32_t pc=0;if(arg||s->b.work->room!=0x206||!s->r206_work.pointer){room_r206_stop(s,0x990);return;}
 if(u32(s->room_state.active+4)&0x40000000u)return;
 if(room_r206_set_layer(s,1,1,&pc)){room_r206_stop(s,pc);return;}
 for(;;){int complete;if(room_r206_puzzle_sample(s,&complete,&pc)){room_r206_stop(s,pc);return;}
  if(complete||(u32(s->room_state.active+4)&0x40000000u))break;if(room_r206_sleep(s,1,&pc)){room_r206_stop(s,pc);return;}}
 if(room_wait_event_start_ok_002c3e88(s,&pc)){room_r206_stop(s,pc);return;}
 w32(s->room_state.active+4,u32(s->room_state.active+4)|0x40000000u);
 gh_soft_event_start start={0};gh_room_camera_start camera={0};if(room_r100_start_soft(s,&start,0,&pc)||room_r100_set_camera(s,&camera,"A01",&pc)){room_r206_stop(s,pc);return;}
 for(uint8_t stamp=0;stamp<3;++stamp){if(gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies,s->b.init,stamp,0,&pc)||gh_enemy_ems_set_stamp_alpha_00296230(s->enemies,s->b.init,stamp,0,&pc)){room_r206_stop(s,pc?pc:0x295bc0);return;}}
 if(room_r100_program_se(s,0xe,&pc)||room_r206_schedule(s,room_r206_gate_00001150,0,&pc)){room_r206_stop(s,pc);return;}
 for(;;){int ended;if(room_r100_camera_ended(s,&ended,&pc)){room_r206_stop(s,pc);return;}if(ended)break;if(room_r206_sleep(s,1,&pc)){room_r206_stop(s,pc);return;}}
 gh_soft_event_end end={0};if(room_r100_end_live_soft(s,&end,&pc)||room_r206_set_layer(s,1,0,&pc)){room_r206_stop(s,pc);return;}
 for(unsigned i=2;i<4;++i){gh_om_object*stone=NULL;if(room_r206_slot(s,i,&stone,&pc)){room_r206_stop(s,pc);return;}if(stone&&gh_om35e_set_stop_001b0b08(stone)){room_r206_stop(s,0x1b0b08);return;}}
 if(room_r206_checkpoint_pose(s,&pc))room_r206_stop(s,pc?pc:0x1700);
}
static void room_r206_lever_00000dc0(void*context,int32_t arg){
 gh_game_services*s=context;uint32_t pc=0;gh_om_object*door=NULL,*lever=NULL;
 if(arg||s->b.work->room!=0x206||room_r206_find(s,"door_1",0x35f,&door,&pc)||room_r206_find(s,"lever_1",0x34f,&lever,&pc)){room_r206_stop(s,pc?pc:0xdc0);return;}
 if(!door||!lever)return;
 const uint32_t door_handle=door->handle,lever_handle=lever->handle;
 if(gh_om34f_close_fix_001a4e88(lever,&pc)||gh_om34f_connect_door_001a4f30(lever,door,&pc)){room_r206_stop(s,pc);return;}
 for(;;){if(room_r206_resolve(s,lever_handle,0x34f,&lever,&pc)){room_r206_stop(s,pc);return;}int open;if(gh_om34f_is_open_001a4f10(lever,&open,&pc)){room_r206_stop(s,pc);return;}if(open)break;if(room_r206_sleep(s,1,&pc)){room_r206_stop(s,pc);return;}}
 if(gh_om34f_set_lock_001a4f28(lever,1,&pc)||room_wait_event_start_ok_002c3e88(s,&pc)){room_r206_stop(s,pc);return;}
 gh_soft_event_start start={0};gh_room_camera_start camera={0};if(room_r100_start_soft(s,&start,0,&pc)||room_r100_program_se(s,0xba,&pc)||room_r100_set_camera(s,&camera,"A02",&pc)){room_r206_stop(s,pc);return;}
 for(;;){int ended;if(room_r100_camera_ended(s,&ended,&pc)){room_r206_stop(s,pc);return;}if(ended)break;if(room_r206_sleep(s,1,&pc)){room_r206_stop(s,pc);return;}}
 gh_soft_event_end end={0};if(room_r100_end_live_soft(s,&end,&pc)||room_r206_resolve(s,door_handle,0x35f,&door,&pc)||!door){room_r206_stop(s,pc?pc:0xf6c);return;}
 w32(door->view.bytes+0x250,2); /* OriginalF70 replaces the word, not OR80000000. */
}
static void room_r206_wave_00000fa0(void*context,int32_t arg){
 gh_game_services*s=context;uint32_t pc=0;if(arg||s->b.work->room!=0x206||s->room_state.size<0x1614){room_r206_stop(s,0xfa0);return;}
 const uint32_t wave=u32(s->room_state.active+0x1610);if(wave>=4)return;const uint8_t stamp=(uint8_t)(wave+7);
 if(room_wait_event_start_ok_002c3e88(s,&pc)){room_r206_stop(s,pc);return;}
 gh_soft_event_start start={0};gh_room_camera_start camera={0};if(room_r100_start_soft(s,&start,0,&pc)||room_r100_set_camera(s,&camera,"A00",&pc)||gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies,s->b.init,stamp,0,&pc)){room_r206_stop(s,pc);return;}
 gh_enemy_ems_set_call set={0};gh_game_title_player*actor=NULL;if(gh_enemy_ems_set_002952d0(s->enemies,&set,stamp,&actor,&pc)){room_r206_stop(s,pc?pc:0x2952d0);return;}
 if(!s->title_player.view.alias_f0||gh_enemy_ems_set_stamp_goto_timed_00295f80(s->enemies,s->b.init,stamp,(const float*)s->title_player.view.alias_f0,2,0,0x497423fe,&pc)){room_r206_stop(s,pc?pc:0x295f80);return;}
 const uint32_t counter=u32(s->room_state.active+0x1610);if(room_r100_program_se(s,(counter&1)?0x33:0x32,&pc)){room_r206_stop(s,pc);return;}w32(s->room_state.active+0x1610,u32(s->room_state.active+0x1610)+1u);
 for(;;){int ended;if(room_r100_camera_ended(s,&ended,&pc)){room_r206_stop(s,pc);return;}if(ended)break;if(room_r206_sleep(s,1,&pc)){room_r206_stop(s,pc);return;}}
 gh_soft_event_end end={0};if(room_r100_end_live_soft(s,&end,&pc))room_r206_stop(s,pc);
}
static void room_r206_entry_00000850(void*context,int32_t arg){
 gh_game_services*s=context;uint32_t pc=0;int remaining=0;
 if(arg||!s->b.work||s->b.work->room!=0x206||!s->b.init||!s->room_state.active||s->room_state.size<0x1618){room_r206_stop(s,0x850);return;}
 static const uint8_t stamps[]={6,0x17};
 while(u32(s->room_state.active+0x1614)<2){
  const int prior=remaining;--remaining;
  if(prior<0){
   const uint32_t index=u32(s->room_state.active+0x1614);if(index>=2){room_r206_stop(s,0x8bc);return;}
   gh_game_title_player*actor=NULL;if(gh_enemy_manager_get_00290868(s->b.init,stamps[index],&actor)){room_r206_stop(s,0x295978);return;}
   int active=0;
   if(actor){
    uint32_t handle=0;gh_enemy_ems_live live;
    if(gh_enemy_ems_handle_for_actor(s->enemies,actor,&handle)||!handle||gh_enemy_ems_live_at(s->enemies,handle,&live)||live.actor!=actor||!actor->view.bytes||actor->view.size<0x4b0||u32(actor->view.bytes+0x4ac)!=actor->view.original_kind4ac){room_r206_stop(s,0x295f28);return;}
    /* CkActive295F28 strcmp cEm00 (44A870), then26ECC0 reads16D0 bit2.
     * Native entered cEm00 carries the canonical identical name42C7F0. */
    if(actor->view.original_kind4ac==0x42c7f0){if(actor->view.size<0x16d4){room_r206_stop(s,0x26ecc0);return;}active=(u32(actor->view.bytes+0x16d0)&2u)!=0;}
   }
   if(!active){if(!s->title_player.view.alias_f0||gh_enemy_ems_set_stamp_goto_timed_00295f80(s->enemies,s->b.init,stamps[index],(const float*)s->title_player.view.alias_f0,2,0,0x497423fe,&pc)){room_r206_stop(s,pc?pc:0x295f80);return;}}
   w32(s->room_state.active+0x1614,u32(s->room_state.active+0x1614)+1u);remaining=900;
  }
  if(room_r206_sleep(s,1,&pc)){room_r206_stop(s,pc);return;}
 }
}
static int room_r206_gate_step(gh_game_services*s,uint32_t handle,float start_x,int*done,uint32_t*pc){
 gh_om_object*gate=NULL;*done=0;if(room_r206_resolve(s,handle,0x356,&gate,pc)||!gate){if(!*pc)*pc=0x1308;return 1;}
 gh_actor_model*model=&gate->initialization->model;const gh_actor_part*left,*right;
 if(gh_actor_model_part_at(model,0,&left)||gh_actor_model_part_at(model,1,&right)||!left->alias_d0||!right->alias_d0){*pc=0x14bfe0;return 1;}
 float x;memcpy(&x,right->alias_d0,4);fenv_t saved;if(fegetenv(&saved)||fesetround(FE_TOWARDZERO)){*pc=0x1308;return 1;}
 const volatile float moved=x-start_x;if(moved>5){*done=1;if(fesetenv(&saved)){*pc=0x1308;return 1;}return 0;}
 float l;memcpy(&l,left->alias_d0,4);const volatile float next_left=l-.1f,next_right=x+.1f;
 if(fesetenv(&saved)||!isfinite(next_left)||!isfinite(next_right)){*pc=0x1370;return 1;}
 const float publish_left=next_left,publish_right=next_right;
 memcpy(left->alias_d0,&publish_left,4);memcpy(right->alias_d0,&publish_right,4);return 0;
}
static void room_r206_gate_00001150(void*context,int32_t arg){
 gh_game_services*s=context;uint32_t pc=0;gh_om_object*gate=NULL;
 if(arg||s->b.work->room!=0x206||room_r206_find(s,"gate_01",0x356,&gate,&pc)){room_r206_stop(s,pc?pc:0x1150);return;}
 if(room_r100_program_se(s,0xe,&pc)){room_r206_stop(s,pc);return;}if(!gate)return;
 const uint32_t handle=gate->handle;if(room_r206_gate_collision(s,gate,&pc)){room_r206_stop(s,pc);return;}
 gh_actor_model*model=&gate->initialization->model;
 if(model->part_count>=2){const gh_actor_part*left,*right;if(gh_actor_model_part_at(model,0,&left)||gh_actor_model_part_at(model,1,&right)){room_r206_stop(s,0x14bfe0);return;}
  w32(left->bytes+0x154,u32(left->bytes+0x154)|0x10u);w32(right->bytes+0x154,u32(right->bytes+0x154)|0x10u);w32(gate->view.bytes+0x5b8,u32(gate->view.bytes+0x5b8)|8u);
  float start_x;memcpy(&start_x,right->alias_d0,4);for(;;){int done;if(room_r206_gate_step(s,handle,start_x,&done,&pc)){room_r206_stop(s,pc);return;}if(done)break;if(room_r206_sleep(s,1,&pc)){room_r206_stop(s,pc);return;}}
 }
 if(room_r206_resolve(s,handle,0x356,&gate,&pc)||!gate){room_r206_stop(s,pc?pc:0x13c4);return;}
 w32(gate->view.bytes+0x5a0,u32(gate->view.bytes+0x5a0)|1u);if(gh_om_retire_mark_00312708(&s->om_factory,handle,s->b.voices,&pc))room_r206_stop(s,pc?pc:0x312708);
}
static void room_r206_area_task(void*context,int32_t relative){
 gh_game_services*s=context;uint32_t pc=0;if(!s->b.work||s->b.work->room!=0x206){room_r206_stop(s,(uint32_t)relative);return;}
 uint8_t*bits=(uint8_t*)s->b.work+0x5ec;
 if(relative==0x1600){w32(bits,u32(bits)|0x80000000u);return;}
 if(relative==0x1638){w32(bits,u32(bits)&0x7fffffffu);return;}
 if(relative!=0x1678||!s->room_state.active||s->room_state.size<0x1614){room_r206_stop(s,(uint32_t)relative);return;}
 w32(bits,u32(bits)&0x7fffffffu);w32(s->room_state.active+4,u32(s->room_state.active+4)|0x80000000u);
 static const uint8_t stamps[]={6,0x17,0x18,0x19};
 for(unsigned i=0;i<4;++i){gh_enemy_ems_set_call set={0};gh_game_title_player*actor=NULL;if(gh_enemy_ems_set_002952d0(s->enemies,&set,stamps[i],&actor,&pc)){room_r206_stop(s,pc?pc:0x2952d0);return;}}
 if(room_set_area_enabled(s,5,0,&pc)||room_r206_schedule(s,room_r206_entry_00000850,0,&pc))room_r206_stop(s,pc?pc:0x2c3890);
}
gh_scene_at_status gh_game_services_r206_area_dispatch(void*context,uint32_t entry,
 gh_at_native_unit area,uint8_t trigger,int*original_return,uint32_t*pc){
 gh_game_services*s=context;if(!s||!s->b.work||!original_return||!pc)return GH_AT_ARGUMENT;*pc=0x2c2138;
 if(s->b.work->room!=0x206||entry!=0x2c2138||!s->r206_work.pointer||s->r206_init_stage!=27||!area.bytes||area.size!=0x9c||area.bytes[0x35]!=2||area.bytes[0x37]||!(area.bytes[0x34]&1u)||area.bytes[0x3b]!=1||!(trigger&1u)||u32(area.bytes+0x40)||area.bytes[0x44]!=0xff)return GH_AT_UNSUPPORTED;
 /* 2C1618 tests the unit bit against a mask. 2C2180 forwards the
  * entire mask, including the entry edge and any button bits. */
 const unsigned id=area.bytes[0x36];const uint32_t rel=id==3?0x1600:id==4?0x1638:id==5?0x1678:0;
 if(!rel||u32(area.bytes+0x3c)!=rel)return GH_AT_UNSUPPORTED;
 gh_at_native_unit canonical;if(gh_scene_at_find_id_002c3118(&s->scene_at,id,&canonical)||canonical.bytes!=area.bytes||canonical.handle!=area.handle)return GH_AT_UNSUPPORTED;
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};int32_t slot;
 if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r206_area_task,s,(int32_t)rel,&slot,pc))return GH_AT_UNSUPPORTED;
 if(slot>=0)w32(scene.bytes+0x58+(size_t)slot*8,trigger);*original_return=1;*pc=0;return GH_AT_OK;
}

/* R305 REL1A0:27 real cR305_Chihuahua records. Host companions retain
 * invocations across frontiers; the original 90-byte records hold handles. */
static int room_stamp_zero_dead(gh_game_services*s,int*dead,uint32_t*pc){
 gh_game_title_player*actor=NULL;if(gh_enemy_manager_get_00290868(s->b.init,0,&actor)){*pc=0x295978;return 1;}
 *dead=1;if(actor&&gh_r100_enemy_dead_0028fb38(&s->room_state,actor,dead)){*pc=0x28fb38;return 1;}return 0;
}
static int room_r305_reset(gh_game_services*s,uint32_t*pc){
 gh_at_native_unit area;if(gh_scene_at_find_id_002c3118(&s->scene_at,1,&area)||gh_scene_at_reset_unit_002c2808(&s->scene_at,area)){*pc=0x2c2808;return 1;}return 0;
}
static void room_r305_monitor(void*context,int32_t arg){
 gh_game_services*s=context;if(!s||arg!=-1){if(s)s->r305_task_frontier=0x588;return;}
 for(;;){int dead;if(room_stamp_zero_dead(s,&dead,&s->r305_task_frontier))return;if(dead)break;
  if(gh_task_threads_sleep(s->scenario_threads,1)){s->r305_task_frontier=0x2d5aa0;return;}}
 (void)room_r305_reset(s,&s->r305_task_frontier);
}
static void room_r305_area(void*context,int32_t arg){
 gh_game_services*s=context;if(!s||arg){if(s)s->r305_task_frontier=0x508;return;}int dead;
 if(room_stamp_zero_dead(s,&dead,&s->r305_task_frontier))return;
 if(dead){(void)room_r305_reset(s,&s->r305_task_frontier);return;}
 /* Live original execUpCut1000 is a separate event operation. */
 s->r305_task_frontier=0x560;
}
static gh_scene_status room_r305_init_body(void*context,uint32_t*pc){
 gh_game_services*s=context;if(!s||!pc||!s->module.bound||s->module.room!=0x305||s->module.init_offset!=0x1a0||s->module.move_offset!=0x4b8||!s->b.work||s->b.work->room!=0x305||!s->b.init||!s->b.assets)return GH_SCENE_ARGUMENT;*pc=0;
 if(!s->r305_work.pointer){if(gh_heap_allocate(s->b.assets->heap,0xf30,16,&s->r305_work)){*pc=0x30f550;return GH_SCENE_CALLEE;}
  memset(s->r305_work.pointer,0,0xf30);for(unsigned i=0;i<27;i++){uint8_t*p=(uint8_t*)s->r305_work.pointer+i*0x90;const unsigned rows[]={0x20,0x30,0x40,0x50,0x70};for(unsigned j=0;j<5;j++)w32(p+rows[j]+12,0x3f800000);}
  s->r305_init_stage=1;
 }
 while(s->r305_init_stage<=27){unsigned i=s->r305_init_stage-1;uint8_t*p=(uint8_t*)s->r305_work.pointer+i*0x90;
  if(!s->r305_dogs[i].init_phase){gh_at_native_unit unit;
   if(gh_scene_at_find_id_002c3118(&s->scene_at,i+2,&unit)){*pc=0x2c3118;return GH_SCENE_CALLEE;}
   if(!unit.bytes){s->r305_init_stage++;continue;}
   float position[4]={0,0,0,1};if(gh_scene_at_center_002c0e78(unit,position)){*pc=0x2c0e78;return GH_SCENE_CALLEE;}
   /* REL370/398 import Rnd, the independent 747B10 byte stream. */
   uint8_t r1,r2;
   if(gh_frame_random_byte_0031cef8(s->b.frame_random,&r1)||
      gh_frame_random_byte_0031cef8(s->b.frame_random,&r2)){*pc=0x31cef8;return GH_SCENE_CALLEE;}
   float degree=(float)(2*(int)(int8_t)unit.bytes[0x45]),coefficient,step;const uint32_t radians=0x3c8efa35,small=0x3c23d70a;memcpy(&coefficient,&radians,4);memcpy(&step,&small,4);
   volatile float yaw=degree*coefficient,amount=(float)(r1%20)*step,scale=1.0f-amount;
   memcpy(s->r305_dogs[i].position,position,16);s->r305_dogs[i].yaw=yaw;s->r305_dogs[i].scale=scale;s->r305_dogs[i].color=(uint16_t)(r2%5);
   s->r305_dogs[i].init_phase=1;
  }
  if(s->r305_dogs[i].init_phase==1){
   gh_scene_placement_status e=gh_om_factory_create_0030fa98(&s->om_factory,&s->r305_dogs[i].create,0x371,0xffff,&s->r305_dogs[i].actor);
   if(e){*pc=s->om_factory.frontier?s->om_factory.frontier:0x30fa98;return GH_SCENE_CALLEE;}
   w32(p,s->r305_dogs[i].actor?s->r305_dogs[i].actor->handle:0);s->r305_dogs[i].init_phase=2;
  }
  gh_om_object*o=s->r305_dogs[i].actor;
  if(o&&s->r305_dogs[i].init_phase==2){if(gh_om_factory_initialize_runtime_371(&s->om_factory,o)){*pc=s->om_factory.frontier;return GH_SCENE_CALLEE;}s->r305_dogs[i].init_phase=3;}
  if(o&&s->r305_dogs[i].init_phase==3){
   if(gh_om371_registered_owner(&o->initialization->model,NULL)!=o){*pc=0x1b2118;return GH_SCENE_CALLEE;}
   memcpy(o->view.alias_f0,s->r305_dogs[i].position,12);memcpy(o->view.bytes+0x490,s->r305_dogs[i].position,12);memcpy(o->view.bytes+0x104,&s->r305_dogs[i].yaw,4);
   for(unsigned j=0;j<3;j++)memcpy(o->view.bytes+0x110+j*4,&s->r305_dogs[i].scale,4);
   if(gh_om371_texture_001b2118(o,s->r305_dogs[i].color,pc))return GH_SCENE_CALLEE;
   memcpy(p+0x70,s->r305_dogs[i].position,12);w32(o->view.bytes+0x600,u32(o->view.bytes+0x600)|0x70u);s->r305_dogs[i].init_phase=4;
  }
  s->r305_init_stage++;
 }
 if(s->r305_init_stage==28){const room_area_callback row={1,0x508,0};uint8_t cursor=1;gh_scene_status e=bind_room_area_callbacks(s,&row,1,&cursor,pc);if(e)return e;s->r305_init_stage=29;}
 if(s->r305_init_stage==29){const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};int32_t slot;
  if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r305_monitor,s,-1,&slot,pc))return GH_SCENE_CALLEE;s->r305_init_stage=30;
 }
 return GH_SCENE_OK;
}
static gh_scene_status room_r305_init(void*context,uint32_t*pc){
 fenv_t env;if(feholdexcept(&env))return GH_SCENE_CALLEE;if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return GH_SCENE_CALLEE;}
 gh_scene_status e=room_r305_init_body(context,pc);if(fesetenv(&env))return GH_SCENE_CALLEE;return e;
}
static float room_r305_mul(float a,float b){volatile float n=a*b;return n;}
static float room_r305_add(float a,float b){volatile float n=a+b;return n;}
static int room_r305_vector(gh_game_services*s,uint8_t*p,unsigned destination,unsigned length,unsigned dot,uint32_t*pc){
 float target[3],position[3],direction[3];memcpy(target,p+destination,12);memcpy(position,p+0x40,12);
 float sq=0;for(unsigned j=0;j<3;j++){direction[j]=room_r305_add(target[j],-position[j]);sq=room_r305_add(sq,room_r305_mul(direction[j],direction[j]));}
 const float distance=sqrtf(sq);if(!isfinite(distance)){*pc=0x1518;return 1;}memcpy(p+length,&distance,4);
 if(distance>0){const float reciprocal=1.0f/distance;for(unsigned j=0;j<3;j++)direction[j]=room_r305_mul(direction[j],reciprocal);}
 float yaw;memcpy(&yaw,p+0x54,4);const float angles[4]={0,yaw,0,1};float matrix[16];
 if(gh_actor_matrix_rotation_00147728(angles,0,matrix,GH_STATIC_BINARY32_REFERENCE,pc))return 1;
 const float value=room_r305_add(room_r305_add(room_r305_mul(direction[0],matrix[8]),room_r305_mul(direction[1],matrix[9])),room_r305_mul(direction[2],matrix[10]));
 memcpy(p+dot,&value,4);(void)s;return 0;
}
/* REL12F8 chooses exactly once after a timer or motion requests a transition.
 * 133C/1374 import irand (MT), 13A4 imports Rnd (the frame byte stream). */
static int room_r305_choose(gh_game_services *s,uint8_t *p,uint32_t *pc)
{
 const uint32_t flags=u32(p+0x14);
 if(!(flags&1u))return 0;
 float distance;memcpy(&distance,p+0x60,4);
 if(!isfinite(distance)){*pc=0x1318;return 1;}
 unsigned state;
 if(distance<8.0f){
  uint32_t choice;
  if(gh_game_mt_next_0030f348(&s->b.init->random,&choice)){*pc=0x30f348;return 1;}
  state=distance<3.0f?((choice&1u)?0:3):(choice%3u?2:0);
 }else{
  uint8_t choice;
  if(gh_frame_random_byte_0031cef8(s->b.frame_random,&choice)){*pc=0x31cef8;return 1;}
  state=choice%3u?3:5;
 }
 w32(p+0x14,flags&~1u);w32(p+4,state);w32(p+8,0);
 return 0;
}

static int room_r305_random(gh_game_services *s,uint8_t *value,uint32_t *pc)
{
 if(!gh_frame_random_byte_0031cef8(s->b.frame_random,value))return 0;
 *pc=0x31cef8;return 1;
}

/* 2A7498 receives pi/8 or pi/16 and applies the work rate once. */
static int room_r305_turn(gh_game_services *s,gh_om_object *o,const uint8_t *target,float dot,uint32_t *pc)
{
 float from[3],to[3],yaw,rate,delta,next;
 memcpy(from,o->view.alias_f0,12);memcpy(to,target,12);
 memcpy(&yaw,o->view.bytes+0x104,4);memcpy(&rate,(const uint8_t*)s->b.work+0x55c,4);
 const float limit=room_r305_mul(dot<0?0x1.921fb6p-2f:0x1.921fb6p-3f,rate);
 if(gh_player_target_angle_002da038(s->b.boot_elf,s->b.boot_elf_bytes,from,to,yaw,limit,&delta,pc)){
  if(!*pc)*pc=0x2da038;
  return 1;
 }
 if(gh_id_angle_reference_001f7d48(room_r305_add(yaw,delta),&next)){*pc=0x1f7d48;return 1;}
 memcpy(o->view.bytes+0x104,&next,4);
 return 0;
}

/* REL998/C18 chase the player or return to the authored home point.
 * REL7D8/F28 share the wait timer. Preserve selection, draws and yaw on
 * suspension so re-entering a pending SE or motion does not advance twice. */
static gh_scene_status room_r305_action(gh_game_services *s,unsigned i,uint8_t *p,
 gh_om_object *o,uint32_t *pc)
{
 const uint32_t state=u32(p+4),sub=u32(p+8),timer=u32(p+0xc);
 uint8_t random;
 if(s->r305_dogs[i].main_phase==1){
  uint32_t motion=0;
  if(state==0||state==5){
   if(!sub){
    if(state==5){
     if(room_r305_random(s,&random,pc))return GH_SCENE_CALLEE;
     w32(p+0xc,((random&3u)+3u)*30u);
    }
    motion=state?0x1b2018:0x1b1f00;
   }else if(sub==1){
    if(timer)w32(p+0xc,timer-1);
    else{w32(p+8,2);w32(p+0x14,u32(p+0x14)|1u);}
   }
  }else if(state==2||state==3){
   const int chase=state==2;
   float dot,range;
   memcpy(&dot,p+(chase?0x64:0x84),4);memcpy(&range,p+(chase?0x60:0x80),4);
   if(sub==0){
    if(chase){
     if(room_r305_random(s,&random,pc))return GH_SCENE_CALLEE;
     const float radius=room_r305_add(1.0f,room_r305_mul((float)(random%6u),0.1f));
     memcpy(p+0x10,&radius,4);
     if(room_r305_random(s,&random,pc))return GH_SCENE_CALLEE;
     w32(p+0xc,(random%3u+3u)*30u);
    }
    const uint32_t bits=0x401c61aa;float angle,threshold;
    memcpy(&angle,&bits,4);
    if(gh_id_cos_reference_001f7fb8(angle,&threshold)){*pc=0x1f7fb8;return GH_SCENE_CALLEE;}
    motion=dot<threshold?0x1b1fe0:0x1b1f58;
   }else if(sub==1){
    if(o->view.bytes[0x601]&1u)motion=0x1b1f58;
   }else if(sub==2){
    if(room_r305_turn(s,o,p+(chase?0x20:0x70),dot,pc))return GH_SCENE_CALLEE;
    float radius=1.0f;
    if(chase)memcpy(&radius,p+0x10,4);
    if(range<radius||(chase&&!timer))motion=0x1b1f00;
    else if(chase)w32(p+0xc,timer-1);
   }else if(sub==3){
    if(timer)w32(p+0xc,timer-1);
    else{
     if(!chase&&room_r305_random(s,&random,pc))return GH_SCENE_CALLEE;
     if(!chase&&!random){w32(p+4,5);w32(p+8,0);w32(p+0x14,u32(p+0x14)&~1u);}
     else{w32(p+8,4);w32(p+0x14,u32(p+0x14)|1u);}
    }
   }
   if(chase&&motion==0x1b1f58){
    if(room_r305_random(s,&random,pc))return GH_SCENE_CALLEE;
    s->r305_dogs[i].bark=random%7u==0;
   }
  }else{*pc=state==1?0x888:state==4?0xdc0:0x79c;return GH_SCENE_UNSUPPORTED;}
  if(!motion)return GH_SCENE_OK;
  s->r305_dogs[i].motion_entry=motion;
  s->r305_dogs[i].wait=(gh_actor_motion_call){0};
  s->r305_dogs[i].main_phase=2;
 }
 if(s->r305_dogs[i].main_phase==2){
  if(s->r305_dogs[i].bark){
   if(actor_sound_prepare(s,&s->om_sound,pc)||!s->om_sound.bound){if(!*pc)*pc=0x2cba48;return GH_SCENE_CALLEE;}
   const gh_motion_sound_request sound={.model=&o->initialization->model,.actor=&o->view,.bank=2,.program=0xc8};
   uint32_t handle;
   if(gh_actor_attached_sound_motion(&s->om_sound,&sound,&handle,pc)){
    if(!*pc)*pc=0x2cba48;
    return GH_SCENE_CALLEE;
   }
   s->r305_dogs[i].bark=0;
  }
  s->r305_dogs[i].main_phase=3;
 }
 const uint32_t motion=s->r305_dogs[i].motion_entry;
 if(s->r305_dogs[i].main_phase==3){
  const gh_actor_motion_bindings b={.model=&o->initialization->model,.work=s->b.work,
   .resource=o->resource.bytes,.resource_bytes=o->resource.file_extent,
   .ik_globals=s->b.motion_ik_globals,.effect=om_motion_effect,.context=s};
  if(gh_om371_set_motion(o,&s->r305_dogs[i].wait,&b,motion,pc))return GH_SCENE_CALLEE;
  s->r305_dogs[i].main_phase=4;
 }
 if(motion==0x1b1f00){
  if(room_r305_random(s,&random,pc))return GH_SCENE_CALLEE;
  w32(p+0xc,state==0?(random%3u+1u)*20u:(random&3u)*30u);
 }
 w32(p+8,motion==0x1b1f58?2:sub+1);
 return GH_SCENE_OK;
}

static gh_scene_status room_r305_move_body(gh_game_services*s,uint32_t*pc){
 while(s->r305_move_index<27){const unsigned i=s->r305_move_index;uint8_t*p=(uint8_t*)s->r305_work.pointer+i*0x90;gh_om_object*o=s->r305_dogs[i].actor;
  if(!u32(p)){s->r305_move_index++;continue;}
  if(!o||!o->initialization||u32(p)!=o->handle||gh_om371_registered_owner(&o->initialization->model,NULL)!=o){*pc=0x770;return GH_SCENE_CALLEE;}
  if(!s->r305_dogs[i].main_phase){
   memcpy(p+0x40,o->view.alias_f0,12);memcpy(p+0x50,o->view.bytes+0x100,12);
   if(room_r305_vector(s,p,0x70,0x80,0x84,pc))return GH_SCENE_CALLEE;
   const gh_title_player_view*player=s->title_player.view.bytes?&s->title_player.view:NULL;
   if(player){if(!player->alias_f0||player->size<0x10c){*pc=0x1160;return GH_SCENE_CALLEE;}
    memcpy(p+0x20,player->alias_f0,12);memcpy(p+0x30,player->bytes+0x100,12);if(room_r305_vector(s,p,0x20,0x60,0x64,pc))return GH_SCENE_CALLEE;}
   if(room_r305_choose(s,p,pc))return GH_SCENE_CALLEE;
   s->r305_dogs[i].main_phase=1;
  }
  gh_scene_status status=room_r305_action(s,i,p,o,pc);
  if(status)return status;
  s->r305_move_index++;
 }
 s->r305_move_index=0;for(unsigned i=0;i<27;i++)s->r305_dogs[i].main_phase=0;return GH_SCENE_OK;
}
static gh_scene_status room_r305_move(void*context,uint32_t*pc){
 gh_game_services*s=context;if(!s||!pc||!s->module.bound||s->module.room!=0x305||s->module.move_offset!=0x4b8||!s->b.work||s->b.work->room!=0x305||!s->r305_work.pointer||s->r305_init_stage!=30)return GH_SCENE_ARGUMENT;*pc=0;
 fenv_t env;if(feholdexcept(&env))return GH_SCENE_CALLEE;if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return GH_SCENE_CALLEE;}
 gh_scene_status e=room_r305_move_body(s,pc);if(fesetenv(&env))return GH_SCENE_CALLEE;return e;
}


/* R201 REL01A0. Each slot holds a registered handle in place of the EE
 * pointer. The HUD, preloads and door mutations precede runtime creation. */
static gh_scene_status room_r201_init(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!frontier||!s->module.bound||s->module.room!=0x201||
    s->module.init_offset!=0x1a0||s->b.work->room!=0x201)return GH_SCENE_ARGUMENT;
 *frontier=0;
 if(!s->r201_work.pointer){
  if(gh_heap_allocate(s->b.assets->heap,0x1c,16,&s->r201_work)!=GH_MEM_OK){
   *frontier=0x30f550;return GH_SCENE_CALLEE;
  }
  memset(s->r201_work.pointer,0,0x1c);
 }
 uint8_t *work=s->r201_work.pointer;
 if(!s->r201_init_stage){
  const gh_id_error hud=gh_game_cockpit_load_middle_boss_0013f330(
    s->cockpit,s->b.id,s->b.assets->dvd,s->b.assets->heap);
  if(hud){
   *frontier=gh_game_cockpit_frontier(s->cockpit);
   if(!*frontier)*frontier=0x13f330;
   return hud==GH_ID_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
  }
  s->r201_init_stage=1;
 }
 static const char *const names[]={"door_55","dr_01","dr_02"};
 while(s->r201_init_stage<=3){
  const unsigned i=s->r201_init_stage-1;
  gh_r100_om_view door={0};
  if(gh_r100_find_om_0014fd98(&s->pools,room_r100_om_view,s,names[i],&door,frontier))
   return GH_SCENE_CALLEE;
  if(door.bytes){
   const gh_om_object *o=room_registered_om(s,&door);
   if(!o||door.size<0x254){*frontier=0x14fd98;return GH_SCENE_CALLEE;}
   w32(work+0x10+i*4,o->handle);
   if(!i&&(o->source.type!=0x35a||
      gh_om35a_set_fix((gh_om35a_state *)o->initialization,1))){
    *frontier=0x1ad918;return GH_SCENE_CALLEE;
   }
   w32(door.bytes+0x250,u32(door.bytes+0x250)|2u);
  }
  ++s->r201_init_stage;
 }
 while(s->r201_init_stage<=5){
  const unsigned i=s->r201_init_stage-4;
  gh_object_view view={0};
  const gh_object_status status=gh_game_objects_load_wait_001fe8a0(&s->r201_load[i],
    s->objects,i?0x35c:0x359,&s->object_resources,1,&view,frontier);
  if(status)return status==GH_OBJECT_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
  ++s->r201_init_stage;
 }
 while(s->r201_init_stage<=8){
  const unsigned i=s->r201_init_stage-6;
  gh_om_object *object=NULL;
  const gh_scene_placement_status status=gh_om_factory_create_0030fa98(
   &s->om_factory,&s->r201_machine[i],i?0x359:0x35c,0xffff,&object);
  if(status||!object){
   *frontier=s->om_factory.frontier?s->om_factory.frontier:0x30fa98;
   return status==GH_PLACE_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
  }
  w32(work+(i?i*4:12),object->handle);
  ++s->r201_init_stage;
 }
 /* REL0444..04D8 initializes the children before their common parent.
  * An effect may pause Init. Do not recreate the other arm on retry. */
 const gh_effect_create_bindings effects={.storage=player_effect_storage(s),.work=s->b.work,
    .random=&s->b.init->random,
    .atan_coeff=s->b.camera_envelope?s->b.camera_envelope->atan_coeff:NULL};
 while(s->r201_init_stage<=10){
  gh_om_object *arm=s->r201_machine[s->r201_init_stage-8].object;
  if(!arm||arm->view.size<0x9fc){*frontier=0x444;return GH_SCENE_CALLEE;}
  static const uint32_t banks[]={1,3,1,0xb};
  if(!arm->initialization)memcpy(arm->view.bytes+0x9ec,banks,sizeof(banks));
  const gh_scene_placement_status status=gh_om_factory_initialize_runtime_359(&s->om_factory,arm,&effects);
  if(status){
   *frontier=s->om_factory.frontier?s->om_factory.frontier:0x1a9a30;
   return status==GH_PLACE_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
  }
  ++s->r201_init_stage;
 }
 gh_om_object *parent=s->r201_machine[0].object;
 if(s->r201_init_stage==11){
  const gh_scene_placement_status status=gh_om_factory_initialize_runtime_35c(&s->om_factory,parent);
  if(status){
   *frontier=s->om_factory.frontier?s->om_factory.frontier:0x1adbe8;
   return status==GH_PLACE_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
  }
  static const uint32_t position[]={0x3d13dd98,0x40097f63,0x420302de,0x3f800000};
  static const uint32_t rotation[]={0,0x3fc90fdb,0,0x3f800000};
  memcpy(parent->view.alias_f0,position,sizeof(position));
  memcpy(parent->view.bytes+0x100,rotation,sizeof(rotation));
  ++s->r201_init_stage;
 }
 while(s->r201_init_stage<=13){
  const unsigned i=s->r201_init_stage-12;
  const float zero[4]={0,0,0,1},opposite[4]={0,0x1.921fb6p+1f,0,1};
  if(gh_om35c_set_arm_001ae5b0(parent,i,s->r201_machine[1+i].object,zero,i?opposite:zero)){
   *frontier=0x1ae5b0;return GH_SCENE_CALLEE;
  }
  ++s->r201_init_stage;
 }
 if(s->r201_init_stage==14){
  w32(parent->view.bytes+0x250,u32(parent->view.bytes+0x250)|2u);
  if(gh_game_cockpit_hide_middle_boss(s->cockpit)){*frontier=0x624;return GH_SCENE_CALLEE;}
  ++s->r201_init_stage;
 }
 static const room_area_callback rows[]={
  {0,0x828,0},{2,0x828,1},{1,0xa88,0},{3,0xa88,1},
  {5,0x1248,0},{7,0x21b0,0},{6,0x27b0,0},{10,0x2810,0}
 };
 uint8_t cursor=(uint8_t)(s->r201_init_stage-14);
 const gh_scene_status binding=bind_room_area_callbacks(s,rows,sizeof(rows)/sizeof(rows[0]),&cursor,frontier);
 s->r201_init_stage=(uint8_t)(cursor+14);
 if(binding)return binding;
 gh_at_native_unit unit;
 int original;
 if(gh_scene_at_find_id_002c3118(&s->scene_at,9,&unit)||
    gh_scene_at_set_enabled(&s->scene_at,unit,0,&original)){
  *frontier=0x2c29f8;return GH_SCENE_CALLEE;
 }
 return GH_SCENE_OK;
}

static gh_scene_status room_r201_move(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!frontier||!s->r201_work.pointer||s->b.work->room!=0x201)return GH_SCENE_ARGUMENT;
 *frontier=0;
 if(u32(s->r201_work.pointer)!=1||(u32(s->room_state.active+4)&0x08000000u))return GH_SCENE_OK;
 *frontier=0x78c;
 return GH_SCENE_UNSUPPORTED;
}

/* REL0A18. Search both placed actors before changing the live collision
 * layers. The switch is sampled every scenario tick, independent of Move. */
static void room_r205_lever_00000a18(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *pc=&s->r205_task_frontier;
 if(argument||s->b.work->room!=0x205||!s->r205_work.pointer){*pc=0xa18;return;}
 gh_r100_om_view lever={0},door={0};
 if(gh_r100_find_om_0014fd98(&s->pools,room_r100_om_view,s,"lv_01",&lever,pc)||
    gh_r100_find_om_0014fd98(&s->pools,room_r100_om_view,s,"dr_01",&door,pc))return;
 uint32_t changed;
 if(gh_collision_scroll_set_layer_enabled_00133330(&s->scene_tables,&s->r100.collision,2,1,&changed)||
    gh_collision_scroll_set_layer_enabled_00133330(&s->scene_tables,&s->r100.collision,1,0,&changed)){
  *pc=0x133330;return;
 }
 uint8_t *flags=s->room_state.active+4;
 if(!lever.bytes)w32(flags,u32(flags)|0x40000000u);
 if(u32(flags)&0x40000000u){*pc=0xd68;return;}
 if(lever.size<0x764||u32(lever.bytes+0x214)!=0x427230){*pc=0x1a4f10;return;}
 while(!lever.bytes[0x761]){
  if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK){*pc=0x2d5aa0;return;}
 }
 ((uint8_t *)lever.bytes)[0x762]=1;
 *pc=0xc08;
}

static gh_scene_status room_r205_init(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!frontier||!s->module.bound||s->module.room!=0x205||
    s->module.init_offset!=0x1a0||s->b.work->room!=0x205||
    !s->room_state.active||s->room_state.size<8)return GH_SCENE_ARGUMENT;
 *frontier=0;
 if(!s->r205_work.pointer){
  if(gh_heap_allocate(s->b.assets->heap,0x9c,16,&s->r205_work)!=GH_MEM_OK){
   *frontier=0x30f550;return GH_SCENE_CALLEE;
  }
  memset(s->r205_work.pointer,0,0x9c);
 }
 if(!s->r205_init_stage){
  gh_object_view view={0};
  const gh_object_status status=gh_game_objects_load_wait_001fe8a0(&s->r205_load,
   s->objects,0x3b6,&s->object_resources,1,&view,frontier);
  if(status)return status==GH_OBJECT_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
  s->r205_init_stage=1;
 }
 static const room_area_callback rows[]={{4,0x5c0,0},{0,0x6c8,0},{3,0x870,0}};
 const gh_scene_status binding=bind_room_area_callbacks(s,rows,sizeof(rows)/sizeof(rows[0]),
   &s->r205_init_stage,frontier);
 if(binding)return binding;
 if(s->r205_init_stage==4){
  gh_at_native_unit jump;
  const uint32_t callback=(u32(s->room_state.active+4)&0x80000000u)?0x440:0x300;
  if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,1,&jump)||!jump.bytes||
     gh_scene_at_set_jump_info_002c2750(&s->scene_at,jump,0xff,callback,0,0)){
   *frontier=0x2c2750;return GH_SCENE_CALLEE;
  }
  ++s->r205_init_stage;
 }
 if(s->r205_init_stage==5){
  int32_t slot;
  const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
  if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r205_lever_00000a18,s,0,&slot,frontier)){
   if(!*frontier)*frontier=0x2c3890;
   return GH_SCENE_CALLEE;
  }
  ++s->r205_init_stage;
 }
 while(s->r205_init_stage<=7){
  gh_game_title_player *actor=NULL;
  if(gh_enemy_manager_get_00290868(s->b.init,(uint8_t)(s->r205_init_stage-6),&actor)){
   *frontier=0x295e38;return GH_SCENE_CALLEE;
  }
  if(actor){
   if(!actor->view.bytes||actor->view.size<0x564){*frontier=0x295e38;return GH_SCENE_CALLEE;}
   w32(actor->view.bytes+0x560,0x3d9);
  }
  ++s->r205_init_stage;
 }
 if(s->r205_init_stage==8){
  if(room_r100_checkpoint(s,frontier)){
   if(!*frontier)*frontier=0x2c05b0;
   return GH_SCENE_CALLEE;
  }
  ++s->r205_init_stage;
 }
 return GH_SCENE_OK;
}

/* R205Move is jr ra / nop at REL02F8. */
static gh_scene_status room_r205_move(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!frontier||!s->module.bound||s->module.room!=0x205||s->module.move_offset!=0x2f8||
    !s->r205_work.pointer||s->r205_init_stage!=9||s->b.work->room!=0x205)return GH_SCENE_ARGUMENT;
 *frontier=0;
 return GH_SCENE_OK;
}

/* R202 runs the intro, defeat watcher and result handoff in separate
 * scenario slots. A restart at the intro checkpoint schedules only the watcher. */
static int room_stage2_schedule(gh_game_services *s,gh_native_task_entry entry,uint32_t *pc)
{
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
 int32_t slot;
 if(!gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,entry,s,0,&slot,pc))return 0;
 if(!*pc)*pc=0x2c3890;
 return 1;
}

static void room_r202_exit_00000348(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *pc=&s->r202_task_frontier;
 if(argument||s->b.work->room!=0x202||!s->r202_work.pointer){*pc=0x348;return;}
 if(room_wait_event_start_ok_002c3e88(s,pc))return;
 uint8_t *flags=s->room_state.active+4;
 w32(flags,u32(flags)|0x40000000u);
 if(room_play_event_wait(s,0x10,pc))return;
 const float zero[3]={0};
 if(room_event_begin_jump(s,0x21,zero,0,0,0,1,pc)&&!*pc)*pc=0x2c4548;
}

static void room_r202_watch_00000400(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *pc=&s->r202_task_frontier;
 if(argument||s->b.work->room!=0x202||!s->r202_work.pointer){*pc=0x400;return;}
 uint8_t *started=s->room_state.active+0x1610;
 if(u32(started))return;
 w32(started,1);
 for(;;){
  if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK){*pc=0x2d5aa0;return;}
  gh_game_title_player *boss=NULL;
  if(gh_enemy_manager_get_00290868(s->b.init,0,&boss)){*pc=0x295978;return;}
  /* 295CA8 returns one when the stamp has already been unlinked. */
  int dead=1;
  if(boss&&gh_r100_enemy_dead_0028fb38(&s->room_state,boss,&dead)){*pc=0x28fb38;return;}
  if(dead==1)break;
 }
 if(gh_task_threads_sleep(s->scenario_threads,30)!=GH_THREAD_OK){*pc=0x2d5aa0;return;}
 (void)room_stage2_schedule(s,room_r202_exit_00000348,pc);
}

static void room_r202_intro_00000258(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *pc=&s->r202_task_frontier;
 if(argument||s->b.work->room!=0x202||!s->r202_work.pointer){*pc=0x258;return;}
 uint8_t *flags=s->room_state.active+4;
 if(!(u32(flags)&0x80000000u)){
  if(room_wait_event_start_ok_002c3e88(s,pc))return;
  w32(flags,u32(flags)|0x80000000u);
  if(room_play_event_wait(s,9,pc))return;
  if(room_r100_checkpoint(s,pc)){if(!*pc)*pc=0x2c05b0;return;}
 }
 (void)room_stage2_schedule(s,room_r202_watch_00000400,pc);
}

static gh_scene_status room_r202_init(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!frontier||!s->module.bound||s->module.room!=0x202||s->b.work->room!=0x202||
    s->module.init_offset!=0x1e8||!s->b.sound_control||
    !s->room_state.active||s->room_state.size<0x1614)return GH_SCENE_ARGUMENT;
 *frontier=0;
 if(!s->r202_work.pointer&&gh_heap_allocate(s->b.assets->heap,1,16,&s->r202_work)!=GH_MEM_OK){
  *frontier=0x30f550;return GH_SCENE_CALLEE;
 }
 if(!s->r202_init_stage){
  const gh_id_error hud=gh_game_cockpit_load_boss_0013c818(
    s->cockpit,s->b.id,s->b.assets->dvd,s->b.assets->heap);
  if(hud){
   *frontier=gh_game_cockpit_frontier(s->cockpit);
   if(!*frontier)*frontier=0x13c818;
   return hud==GH_ID_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
  }
  s->b.sound_control->bgm_state_13c=1;
  s->r202_init_stage=1;
 }
 if(s->r202_init_stage==1){
  if(room_stage2_schedule(s,room_r202_intro_00000258,frontier))return GH_SCENE_CALLEE;
  s->r202_init_stage=2;
 }
 return GH_SCENE_OK;
}

/* R202 REL0250 is JR RA / NOP. */
static gh_scene_status room_r202_move(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!frontier||!s->module.bound||s->module.room!=0x202||s->module.move_offset!=0x250||
    !s->r202_work.pointer||s->r202_init_stage!=2||s->b.work->room!=0x202)return GH_SCENE_ARGUMENT;
 *frontier=0;
 return GH_SCENE_OK;
}

static gh_scene_status room_r204_init(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!frontier||s->module.room!=0x204||s->module.init_offset!=0x1a0||
    !s->module.bound||s->b.work->room!=0x204)return GH_SCENE_ARGUMENT;
 *frontier=0;
 if(!s->r204_work.pointer){
  if(gh_heap_allocate(s->b.assets->heap,12,16,&s->r204_work)!=GH_MEM_OK){
   *frontier=0x30f550;
   return GH_SCENE_CALLEE;
  }
 }
 if(!s->r204_init_stage){
  gh_r100_om_view poll={0};
  if(gh_r100_find_om_0014fd98(&s->pools,room_r100_om_view,s,"poll_31",&poll,frontier))
   return GH_SCENE_CALLEE;
  if(poll.bytes){
   if(poll.size<0x254){*frontier=0x14fd98;return GH_SCENE_CALLEE;}
   uint8_t *flags=(uint8_t *)poll.bytes+0x250;
   w32(flags,u32(flags)|0x10000u);
  }
  gh_object_view view={0};
  const gh_object_status status=gh_game_objects_load_wait_001fe8a0(&s->r204_load,
   s->objects,0x3bb,&s->object_resources,1,&view,frontier);
  if(status)return status==GH_OBJECT_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
  s->r204_init_stage=1;
 }
 if(s->r204_init_stage==1&&gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,1,1,frontier))
  return GH_SCENE_CALLEE;
 static const room_area_callback rows[]={
  {0,0x348,0},{1,0x348,1},{2,0x648,0},{3,0x648,1},{15,0x648,1},{5,0x1000,0}
 };
 return bind_room_area_callbacks(s,rows,sizeof(rows)/sizeof(rows[0]),&s->r204_init_stage,frontier);
}

/* R204Move is jr ra / nop at REL0340. The active work is in the area tasks. */
static gh_scene_status room_r204_move(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!frontier||!s->module.bound||s->module.room!=0x204||s->module.move_offset!=0x340||
    !s->r204_work.pointer||s->r204_init_stage!=7||s->b.work->room!=0x204)return GH_SCENE_ARGUMENT;
 *frontier=0;
 return GH_SCENE_OK;
}

static gh_scene_status room_r200_init(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!frontier||s->module.room!=0x200||s->module.init_offset!=0x1a0||
    !s->module.bound||s->b.work->room!=0x200)return GH_SCENE_ARGUMENT;
 *frontier=0;
 if(!s->r200_work.pointer){
  if(gh_heap_allocate(s->b.assets->heap,0x24,16,&s->r200_work)!=GH_MEM_OK){
   *frontier=0x30f550;
   return GH_SCENE_CALLEE;
  }
  w32(s->r200_work.pointer,0);
  w32((uint8_t *)s->r200_work.pointer+0x10,0);
 }
 if(!s->r200_init_stage){
  gh_object_view view={0};
  const gh_object_status status=gh_game_objects_load_wait_001fe8a0(&s->r200_load,
   s->objects,0x3bd,&s->object_resources,1,&view,frontier);
  if(status)return status==GH_OBJECT_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
  s->r200_init_stage=1;
 }
 /* Original 022C through 0308 replace each existing area callback. The
  * paired ID rows share a callback but pass its second endpoint as arg1. */
 static const room_area_callback rows[]={
  {0,0x510,0},{2,0x510,1},{1,0x830,0},{3,0x830,1},
  {4,0xbe0,0},{6,0xc90,0},{7,0xf00,0},{8,0xe88,0}
 };
 const gh_scene_status binding=bind_room_area_callbacks(s,rows,sizeof(rows)/sizeof(rows[0]),
  &s->r200_init_stage,frontier);
 if(binding)return binding;
 gh_at_native_unit unit;
 int original;
 if(gh_scene_at_find_id_002c3118(&s->scene_at,4,&unit)||
    gh_scene_at_set_enabled(&s->scene_at,unit,0,&original)){
  *frontier=0x2c29f8;
  return GH_SCENE_CALLEE;
 }
 return GH_SCENE_OK;
}

static gh_scene_status room_r200_move(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!frontier||s->module.room!=0x200||s->module.move_offset!=0x338||
    !s->r200_work.pointer)return GH_SCENE_ARGUMENT;
 uint8_t *rows=s->r200_work.pointer;
 for(size_t i=0;i<2;++i){
  uint8_t *row=rows+i*0x10;
  const uint32_t handle=u32(row);
  if(!handle)continue;
  gh_title_player_view view;
  if(gh_om_factory_object_view(&s->om_factory,handle,&view)||
     view.size!=0x640||view.original_vtable214!=0x428c20){
   *frontier=0x1878;
   return GH_SCENE_UNSUPPORTED;
  }
  uint8_t *actor=view.bytes;
  const uint32_t flags=u32(actor+0x5b8);
  const int active=(flags&1u)!=0;
  const uint32_t bit=u32(row+(active?12:8));
  if(bit>=64)continue;
  uint8_t *sys=(uint8_t *)s->b.work+0x5ec+(bit/32)*4;
  const uint32_t mask=0x80000000u>>(bit%32);
  if(!(u32(sys)&mask)||(active&&actor[0x2f5]>=2))continue;
  w32(sys,u32(sys)&~mask);
  w32(actor+0x5b8,active?flags&~1u:flags|1u);
  if(active){
   actor[0x2f4]=3;
   actor[0x2f5]=actor[0x2f6]=actor[0x2f7]=0;
   w32(row,0);
  }
 }
 *frontier=0;
 return GH_SCENE_OK;
}

static gh_scene_status room_r104_move(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!frontier||!s->r104_initialized)return GH_SCENE_ARGUMENT;
 *frontier=0;
 return GH_SCENE_OK;
}

static gh_door_status room_r101_layers_00001580(gh_game_services *,uint32_t *);

static gh_scene_status room_r101_init(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!frontier||s->b.work->room!=0x101||!s->scene_at.ready||!s->room_state.active||s->room_state.size<0x1614)
  return GH_SCENE_ARGUMENT;
 *frontier=0;
 if(!s->r101_work.pointer&&gh_heap_allocate(s->b.assets->heap,4,16,&s->r101_work)!=GH_MEM_OK)
  return r101_stop(s,frontier,0x30ee08);
 while(s->r101_init_stage<2){
  const uint32_t index=2+s->r101_init_stage;
  gh_at_native_unit jump;
  if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,index,&jump))return r101_stop(s,frontier,0x2c2ae0);
  if(gh_scene_at_set_door_func_002c2728(&s->scene_at,jump,0x1490,index))
   return r101_stop(s,frontier,0x2c2728);
  ++s->r101_init_stage;
 }
 const uint32_t flags=u32(s->room_state.active+4);
 if(s->r101_init_stage==2){
  if(room_r101_layers_00001580(s,frontier))return r101_stop(s,frontier,*frontier);
  s->r101_init_stage=3;
 }
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
 if(s->r101_init_stage==3){
  int32_t slot;
  if(!(flags&0x80000000u)&&gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r101_wait_area,s,0,&slot,frontier))
   return r101_stop(s,frontier,*frontier?*frontier:0x1698);
  s->r101_init_stage=4;
 }
 if(s->r101_init_stage==4){
  int32_t slot;
  if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r101_counter,s,0,&slot,frontier))
   return r101_stop(s,frontier,*frontier?*frontier:0x18b0);
  s->r101_init_stage=5;
 }
 if(s->r101_init_stage==5){
  static const uint8_t stamps[]={9,7};
  for(unsigned i=0;i<2;++i){
   gh_game_title_player *enemy=NULL;
   if(gh_enemy_manager_get_00290868(s->b.init,stamps[i],&enemy))return r101_stop(s,frontier,0x295e38);
   if(enemy)w32(enemy->view.bytes+0x560,0x3e3);
  }
  if(!(flags&0x01000000u)){
   gh_at_native_unit unit;
   if(gh_scene_at_find_id_002c3118(&s->scene_at,0,&unit)||
      gh_scene_at_set_jump_info_002c2750(&s->scene_at,unit,0xff,0x528,0,0))
    return r101_stop(s,frontier,0x2c2790);
  }
  if(!(flags&0x10000000u)){
   gh_at_native_unit jump;
   if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,1,&jump)||
      gh_scene_at_set_jump_info_002c2750(&s->scene_at,jump,0xff,0x6e8,0,0))
    return r101_stop(s,frontier,0x2c2750);
  }
  static const uint32_t layer_flags[]={0x08000000u,0x04000000u,0x02000000u};
  for(unsigned i=0;i<3;++i)
   if((flags&layer_flags[i])&&gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,0x1f+i,0,frontier))
    return r101_stop(s,frontier,*frontier?*frontier:0x2db2b0);
  if((flags&0x0e000000u)==0x0e000000u&&gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,0x1e,0,frontier))
   return r101_stop(s,frontier,*frontier?*frontier:0x2db2b0);
  static const float escape[4]={-.53f,0,-49.22f,1};
  for(unsigned stamp=0x10;stamp<=0x11;++stamp){
   gh_game_title_player *enemy=NULL;
   if(gh_enemy_manager_get_00290868(s->b.init,(uint8_t)stamp,&enemy)||
      (enemy&&gh_enemy2a2_set_escape_position_00289038(enemy,escape)))
    return r101_stop(s,frontier,0x289038);
  }
  static const uint64_t pickup_keys[]={0x656e,0x7262,0x656d};
  static const uint64_t block_keys[]={0x3334306d6f,0x3434306d6f,0x3234306d6f};
  for(unsigned i=0;i<3;++i){
   int used;
   if(gh_om_room_slot_used_002bed08(&s->room_state,pickup_keys[i],&used))
    return r101_stop(s,frontier,0x2c5168);
   if(used)continue;
   for(size_t k=0;k<s->om_factory.count;++k){
    gh_om_object *object=s->om_factory.objects+k;
    if(object->source.type!=0x3d3+i)continue;
    uint64_t key;
    memcpy(&key,object->view.bytes+0x538,8);
    if(key==pickup_keys[i]){memcpy(object->view.bytes+0x668,&block_keys[i],8);break;}
   }
  }
  s->r101_init_stage=6;
 }
 *frontier=0;return GH_SCENE_OK;
}

static gh_scene_status room_r101_move(void *context,uint32_t *frontier)
{
 const gh_game_services *s=context;
 if(!s||!frontier||!s->module.bound||s->module.room!=0x101||s->module.move_offset!=0x520)
  return GH_SCENE_ARGUMENT;
 *frontier=0; /* Version-pinned REL0520 is JR RA / NOP. */
 return GH_SCENE_OK;
}

static gh_scene_status room_r105_move(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 const gh_scene_status result=gh_r105_move_00000398(&s->r105,&s->om_factory,
  &s->b.init->random,s->b.frame_random,room_r100_om_view,s,frontier);
#ifdef GH_NATIVE_STARTUP_QA
 if(s->qa_r105_exit_fixture&&!s->qa_r105_exit_pose_applied&&!result&&s->r105.watcher_slot[1]<0){
  gh_at_native_unit jump;
  *frontier=0x2c28f8;
  if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,1,&jump)||!jump.bytes||
     !(jump.bytes[0x34]&1))return GH_SCENE_CALLEE;
  static const uint32_t pos[]={0x414c28f6u,0xbfa147aeu,0xc1e6e148u},angles[]={0,0x3fd1ff7eu,0};
  const gh_title_player_view *aux=s->player_tail.active_child&&s->player_tail.child_original_return?
   &s->player_child.object.view:NULL;
  if(gh_title_player_set_script_pose_0012ce60(&s->title_player.view,aux,pos,angles)||
     gh_actor_model_update_hierarchy_00149eb8(&s->player_model,GH_STATIC_BINARY32_REFERENCE))
   return GH_SCENE_CALLEE;
  fprintf(stderr,"CPU_R105_JUMP_FIXTURE at_authored_JMP1_center=1 facing=94 saved_flag=1\n");
  s->qa_r105_exit_pose_applied=1;
  *frontier=0;
 }
#endif
 return room_r105_status(s,result,frontier);
}

static gh_r100_script_status room_r100_camera_ended(void *context,int *ended,uint32_t *frontier)
{
 gh_game_services *s=context;
 *frontier=0x2c4040;
 const gh_scene_scenario_view scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
 gh_camera_status status=gh_game_room_camera_ended_002c4040(scenario,s->b.motion_camera,ended);
 if(!status)*frontier=0;
 return status?GH_R100_SCRIPT_CALLEE:GH_R100_SCRIPT_OK;
}

static gh_r100_script_status room_r100_enemy(void*p,uint8_t entry,const void**identity,uint32_t*f){
 gh_game_services*s=p;gh_game_title_player *actor=NULL;
 gh_actor_motion_status e=gh_enemy_manager_get_00290868(s->b.init,entry,&actor);
 if(e){*f=0x290868;return GH_R100_SCRIPT_CALLEE;}
 *identity=actor;return GH_R100_SCRIPT_OK;
}
static gh_r100_script_status room_r100_enemy_escape(void*p,const void*identity,const float position[4],uint32_t*f){
 gh_game_services*s=p;gh_game_title_player *actor=NULL;
 for(unsigned i=0;i<64;i++)if(s->b.init->enemy_actors[i]==identity){actor=s->b.init->enemy_actors[i];break;}
 if(!actor||gh_enemy2a2_set_escape_position_00289038(actor,position)){
  *f=0x289038;return GH_R100_SCRIPT_UNSUPPORTED;
 }
 return GH_R100_SCRIPT_OK;
}
static gh_r100_init_status room_r100_collision(void *context,const char *name,int enabled,uint32_t *frontier)
{
 gh_game_services *s=context;
 uint32_t changed;
 gh_scene_table_status status=gh_collision_scroll_set_enabled_001332d0(
     &s->scene_tables,&s->r100.collision,name,enabled,&changed);
 *frontier=status?0x1331b8:0;
 return status?GH_R100_INIT_CALLEE:GH_R100_INIT_OK;
}
static gh_r100_script_status room_r100_checkpoint(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 const gh_checkpoint_bindings b={s->b.work,s->b.save,&s->prepare,s->b.init,
  &s->title_player.view,s->b.stage->work_area,sizeof(s->b.stage->work_area)};
 gh_checkpoint_status status=gh_game_checkpoint_002c05b0(&s->checkpoint,&b);
 *frontier=s->checkpoint.frontier;
 return !status?GH_R100_SCRIPT_OK:
  status==GH_CHECKPOINT_UNSUPPORTED?GH_R100_SCRIPT_UNSUPPORTED:GH_R100_SCRIPT_CALLEE;
}
static gh_r100_script_status room_r100_door(void *context,const void *identity,
 unsigned operation,int arg0,int arg1,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!frontier)return GH_R100_SCRIPT_ARGUMENT;
 *frontier=operation==0?0x1bd178:operation==1?0x1bd3f0:operation==3?0x1bd228:operation==4?0x1bd120:0x1bcfb0;
 if(!identity)return GH_R100_SCRIPT_ARGUMENT;
 for(size_t i=0;i<s->om_factory.count;i++){
  gh_om_object *o=&s->om_factory.objects[i];
  if(o->view.bytes!=identity)continue;
  if((o->source.type!=0x300&&o->source.type!=0x354)||!o->registered||
     !o->initialization||o->initialization->geometry_state.object!=o)
   return GH_R100_SCRIPT_UNSUPPORTED;
  gh_title_player_view view;
  if(gh_om_factory_object_view(&s->om_factory,o->handle,&view)||view.bytes!=identity)
   return GH_R100_SCRIPT_CALLEE;
  gh_scene_placement_status e;
  if(operation==0&&!arg1)e=gh_om_door_set_lock_001bd178(&o->initialization->geometry_state,arg0);
  else if(operation==1&&!arg0&&!arg1)e=gh_om_door_release_collision_001bd3f0(&o->initialization->geometry_state);
  else if(operation==2)e=gh_om_door_set_open_001bcfb0(&o->initialization->geometry_state,arg0,arg1);
  else if(operation==4&&!arg0&&!arg1)e=gh_om_door_set_close_001bd120(&o->initialization->geometry_state);
  else if(operation==3&&!arg0&&!arg1)e=gh_om_door_rebuild_collision_001bd228(
   &o->initialization->geometry_state,s->b.door_shared,GH_STATIC_BINARY32_REFERENCE);
  else return GH_R100_SCRIPT_UNSUPPORTED;
  if(!e){*frontier=0;return GH_R100_SCRIPT_OK;}
  return e==GH_PLACE_UNSUPPORTED?GH_R100_SCRIPT_UNSUPPORTED:GH_R100_SCRIPT_CALLEE;
 }
 return GH_R100_SCRIPT_UNSUPPORTED;
}
static gh_r100_script_status room_r100_successor_player(void *context,const uint32_t xyz[3],
 const uint32_t euler[3],uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!frontier)return GH_R100_SCRIPT_ARGUMENT;
 *frontier=0x12ce60;
 if(!s||!s->title_player.ready)return GH_R100_SCRIPT_UNSUPPORTED;
 const gh_title_player_view *aux=s->player_tail.active_child&&s->player_tail.child_original_return?
  &s->player_child.object.view:NULL;
 gh_title_player_status result=gh_title_player_set_script_pose_0012ce60(&s->title_player.view,aux,xyz,euler);
 if(result)return result==GH_PLAYER_UNSUPPORTED?GH_R100_SCRIPT_UNSUPPORTED:GH_R100_SCRIPT_CALLEE;
 *frontier=0;
 return GH_R100_SCRIPT_OK;
}

/* R300 REL 18C8/1988 uses the street counter with an additional
 * exclusion for actor+614. Keep the original save free[0] and work+114. */
static void room_r300_counter(void *context,int32_t argument)
{
 gh_game_services *s=context;
 if(argument||!s->r300_work.pointer){s->r300_task_frontier=0x1988;return;}
 room_count_defeated_opponents(s,(uint8_t *)s->r300_work.pointer+0x114,&s->r300_task_frontier);
}

static void room_r300_trigger(void *context,int32_t area)
{
 gh_game_services *s=context;
 if(area!=2&&area!=5){s->r300_task_frontier=0x2c2a98;return;}
 for(;;){
  if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK)return;
  gh_at_native_unit unit;
  if(gh_scene_at_find_id_002c3118(&s->scene_at,(unsigned)area,&unit)||
     (unit.bytes&&unit.size<0x54)){s->r300_task_frontier=0x2c2a98;return;}
  if(unit.bytes&&(u32(unit.bytes+0x50)&0x80000000u))break;
 }
 /* Preserve the first unresolved Goto or ticket creation call. */
 s->r300_task_frontier=area==2?0xe2c:0x700;
}

static int room_street_doors(gh_game_services *s,const char *first,const char *second,int open,uint32_t *pc)
{
 /* R300 REL1668 and R304 REL11A0/1380 take both references first.
  * Immediate opening uses opposite directions on the two leaves. */
 gh_r100_om_view doors[2]={{0}};
 for(unsigned i=0;i<2;i++){
  if(gh_r100_find_om_0014fd98(&s->pools,room_r100_om_view,s,i?second:first,doors+i,pc)){
   if(!*pc)*pc=0x14fd98;
   return 1;
  }
 }
 if(!doors[0].identity||!doors[1].identity)return 0;
 for(unsigned i=0;i<2;i++){
  const void *door=doors[i].identity;
  if(room_r100_door(s,door,0,0,0,pc)||
     room_r100_door(s,door,open?2:4,open&&!i,open,pc)||
     room_r100_door(s,door,0,1,0,pc))return 1;
 }
 return 0;
}

static void room_r300_roofs(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *pc=&s->r300_task_frontier;
 if(argument){*pc=0x1210;return;}
 if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK)return;
 if(room_street_doors(s,"door00","door01",0,pc))return;
 if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,1,0,pc)){
  if(!*pc)*pc=0x2db2b0;
  return;
 }
 while((int32_t)u32(s->room_state.active+0x1610)<7)
  if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK)return;
 if(gh_task_threads_sleep(s->scenario_threads,15)!=GH_THREAD_OK)return;
 *pc=0x12dc;
}

static gh_scene_status room_r300_init(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x300||s->module.init_offset!=0x210||
    !s->b.work||s->b.work->room!=0x300||!s->room_state.active||s->room_state.size<0x1614)
  return GH_SCENE_ARGUMENT;
 *pc=0;
 if(!s->r300_work.pointer){
  if(gh_heap_allocate(s->b.assets->heap,0x120,16,&s->r300_work)!=GH_MEM_OK){
   *pc=0x30f550;return GH_SCENE_CALLEE;
  }
  memset(s->r300_work.pointer,0,0x120);
 }
 const uint32_t flags=u32(s->room_state.active+4);
 if(!s->r300_init_stage){
  int enabled=0;gh_at_native_unit jump;
  if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,1,&jump)||!jump.bytes||
     gh_scene_at_set_enabled(&s->scene_at,jump,1,&enabled)||!enabled){
   *pc=0x2c2ae0;return GH_SCENE_CALLEE;
  }
  if(!(flags&0x800000u)&&gh_scene_at_set_jump_info_002c2750(&s->scene_at,jump,0xff,0xc90,0,0)){
   *pc=0x2c2750;return GH_SCENE_CALLEE;
  }
  s->r300_init_stage=1;
 }
 if(s->r300_init_stage==1){
  gh_object_view view={0};
  const gh_object_status status=gh_game_objects_load_wait_001fe8a0(&s->r300_load,
   s->objects,0x3b3,&s->object_resources,1,&view,pc);
  if(status)return status==GH_OBJECT_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
  s->r300_init_stage=2;
 }
 gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
 int32_t slot;
 if(s->r300_init_stage==2){
  if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r300_counter,s,0,&slot,pc))
   return GH_SCENE_CALLEE;
  s->r300_init_stage=3;
 }
 if(s->r300_init_stage==3){
  gh_game_title_player *actor=NULL;
  const float escape[]={42.0f,0.1f,156.0f,1.0f};
  if(gh_enemy_manager_get_00290868(s->b.init,14,&actor)){*pc=0x290868;return GH_SCENE_CALLEE;}
  if(actor&&gh_enemy2a2_set_escape_position_00289038(actor,escape)){
   *pc=0x289038;return GH_SCENE_CALLEE;
  }
  s->r300_init_stage=4;
 }
 if(u32((const uint8_t *)s->b.work+0x584)&0x1000000u){*pc=0x418;return GH_SCENE_UNSUPPORTED;}
 if(flags&0x3000000u){*pc=0x1558;return GH_SCENE_UNSUPPORTED;}
 static const struct {gh_native_task_entry call;int32_t argument;} tasks[]={
  {room_r300_trigger,2},{room_r300_roofs,0},{room_r300_trigger,5}};
 while(s->r300_init_stage<7){
  const unsigned i=s->r300_init_stage-4;
  if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,tasks[i].call,s,tasks[i].argument,&slot,pc))
   return GH_SCENE_CALLEE;
  s->r300_init_stage++;
 }
 static const char *const names[]={"roof2","roof3","roof0","roof1"};
 while(s->r300_init_stage<11){
  const unsigned i=s->r300_init_stage-7;
  gh_r100_om_view roof={0};
  if(gh_r100_find_om_0014fd98(&s->pools,room_r100_om_view,s,names[i],&roof,pc))
   return GH_SCENE_CALLEE;
  if(roof.bytes){
   if(roof.size<0x5f4){*pc=0x14fd98;return GH_SCENE_CALLEE;}
   w32((uint8_t *)roof.bytes+0x5ec,i+1);
   w32((uint8_t *)roof.bytes+0x5f0,1);
  }
  s->r300_init_stage++;
 }
 return GH_SCENE_OK;
}

/* The exported Move at REL6F8 returns immediately. Scenario tasks own updates. */
static gh_scene_status room_r300_move(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x300||s->module.move_offset!=0x6f8||
    s->r300_init_stage!=11||s->b.work->room!=0x300)return GH_SCENE_ARGUMENT;
 *pc=0;
 return GH_SCENE_OK;
}

/* R304 REL370/430: same original street counter and actor614 exclusion. */
static void room_r304_counter(void *context,int32_t argument)
{
 gh_game_services *s=context;
 if(argument||!s->r304_work.pointer){s->r304_task_frontier=0x430;return;}
 room_count_defeated_opponents(s,(uint8_t *)s->r304_work.pointer+4,&s->r304_task_frontier);
}

static int room_r304_area(gh_game_services *s,unsigned id,int enable,int *inside)
{
 gh_at_native_unit unit;
 if(gh_scene_at_find_id_002c3118(&s->scene_at,id,&unit)||
    (unit.bytes&&unit.size<0x54)){s->r304_task_frontier=0x2c3118;return 1;}
 if(inside)*inside=unit.bytes&&(u32(unit.bytes+0x50)&0x80000000u);
 if(enable>=0&&unit.bytes){int applied;
  if(gh_scene_at_set_enabled(&s->scene_at,unit,enable,&applied)){
   s->r304_task_frontier=enable?0x2c0e20:0x2c0e60;return 1;
  }
 }
 return 0;
}

/* REL0A08 delays virtual Init until the frame after taskExec. */
static void room_r304_mount_task(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *pc=&s->r304_task_frontier;
 if(argument||!s->r304_work.pointer){*pc=0xa08;return;}
 if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK)return;
 const uint32_t handle=u32(s->r304_work.pointer);
 if(!handle)return;
 gh_om_object *mount=s->r304_mount.object;
 if(!mount||mount->handle!=handle||!gh_om_pending_mount(mount,s->b.work)){*pc=0xa7c;return;}
 if(gh_om_factory_initialize_runtime_mount_001a7820(&s->om_factory,mount)){
  *pc=s->om_factory.frontier?s->om_factory.frontier:0x1a7820;return;
 }
 const uint32_t position[]={0x419d999a,0x41200000,0xc2c80000},angles[]={0,0x4096cbe4,0};
 memcpy(mount->view.alias_f0,position,12);
 memcpy(mount->view.bytes+0x100,angles,12);
 for(;;){
  if(u32(s->room_state.active+4)&0x40000000u){
   uint32_t count;
   if(room_live_enemy_count(s,&count)){*pc=0x370;return;}
   if(count<6){
    int inside;
    if(room_r304_area(s,2,-1,&inside))return;
    if(inside)break;
   }
  }
  if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK)return;
 }
 *pc=0xb30;
}

static int room_r304_center(gh_game_services *s,unsigned id,float center[4])
{
 gh_at_native_unit area;
 if(gh_scene_at_find_id_002c3118(&s->scene_at,id,&area)||
    gh_scene_at_center_002c0e78(area,center)){s->r304_task_frontier=0x2c2a48;return 1;}
 center[3]=1;
 return 0;
}

static void room_r304_wave(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *pc=&s->r304_task_frontier;
 if(argument||!s->r304_work.pointer){*pc=0xc20;return;}
 if(!(u32(s->room_state.active+4)&0x40000000u)){
  while((int32_t)u32(s->room_state.active+0x1610)<8)
   if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK)return;
  w32(s->room_state.active+4,u32(s->room_state.active+4)|0x40000000u);
  float center[4];uint32_t position[3],rotation[]={0,0xbfbde44e,0};
  if(room_r304_area(s,9,1,NULL)||room_r304_center(s,9,center)||room_r304_area(s,9,0,NULL))return;
  memcpy(position,center,12);
  if(room_checkpoint_pose(s,position,rotation,pc))return;
 }
 if(gh_task_threads_sleep(s->scenario_threads,5)!=GH_THREAD_OK)return;
 *pc=0xd4c;
}

static int room_r304_face_close(gh_om_object *door,uint32_t *pc)
{
 gh_om35a_state *state=(gh_om35a_state *)door->initialization;
 if(gh_om35a_set_fix(state,0)){*pc=0x1ad9c8;return 1;}
 if(gh_om35a_set_face_001adae8(state,0)){*pc=0x1adaf8;return 1;}
 return 0;
}

static void room_r304_lever(void *context,int32_t argument)
{
 gh_game_services *s=context;uint32_t *pc=&s->r304_task_frontier;
 gh_om_object *lever=NULL,*door=NULL;
 if(argument||!s->r304_work.pointer){*pc=0x1560;return;}
 if(room_r206_find(s,"lever1",0x34f,&lever,pc)||room_r206_find(s,"door00",0x35a,&door,pc))return;
 if(!lever||!door)return;
 if(u32((uint8_t *)s->b.work+0x5ec)&0x20000000u){*pc=0x1664;return;}
 /* 1A4FE0 sets both stop angles, then the current first-part angle. */
 uint8_t *p=lever->view.bytes;
 w32(p+0x794,0);w32(p+0x798,0xbf860a92);
 if(p[0x2b4]){
  const gh_actor_part *part;
  if(gh_actor_model_part_at(&lever->initialization->model,0,&part)){*pc=0x1a4fe0;return;}
  w32(part->bytes+0x100,u32(p+(p[0x761]==1?0x794:0x798)));
  w32(part->bytes+0x104,0);w32(part->bytes+0x108,0);
 }
 if(gh_om34f_close_fix_001a4e88(lever,pc)||room_r304_face_close(door,pc))return;
 const uint32_t handle=lever->handle;
 for(;;){
  int open;
  if(room_r206_resolve(s,handle,0x34f,&lever,pc)||gh_om34f_is_open_001a4f10(lever,&open,pc))return;
  if(open)break;
  if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK)return;
 }
 if(gh_om34f_set_lock_001a4f28(lever,1,pc))return;
 *pc=0x170c;
}

/* REL1030 enters the two deferred rows before returning to the counter. */
static void room_r304_side_wave(void *context,int32_t argument)
{
 gh_game_services *s=context;
 if(argument||!s->r304_work.pointer){s->r304_task_frontier=0x1030;return;}
 uint8_t *counter=(uint8_t *)s->r304_work.pointer+4;
 for(unsigned stamp=21;stamp<=22;stamp++){
  gh_enemy_ems_set_call call={0};gh_game_title_player *actor=NULL;uint32_t pc=0;
  if(gh_enemy_ems_set_002952d0(s->enemies,&call,(uint8_t)stamp,&actor,&pc)){
   s->r304_task_frontier=pc?pc:0x2952d0;return;
  }
  w32(counter,u32(counter)+1u);
 }
}

static int room_r304_escape(gh_game_services *s,unsigned branch,uint32_t *pc)
{
 for(unsigned i=0;i<2;i++){
  float position[4];gh_game_title_player *actor=NULL;
  if(room_r304_center(s,6+i,position))return 1;
  if(gh_enemy_manager_get_00290868(s->b.init,i?15:9,&actor)){*pc=0x290868;return 1;}
  if(!actor)continue;
  if(branch==1&&!i){
   /* REL848 -> 2959B0 dispatches 2A93D0 then refreshes the hierarchy. */
   uint32_t handle;gh_enemy_ems_live live;
   if(gh_enemy_ems_handle_for_actor(s->enemies,actor,&handle)||!handle||
      gh_enemy_ems_live_at(s->enemies,handle,&live)||live.actor!=actor||!live.enemy2a2||
      !live.model||!live.model->ready||live.model->root.bytes!=actor->view.bytes||
      actor->view.size<0x49c||!actor->view.alias_f0||actor->view.original_vtable214!=0x448ca0){
    *pc=0x2959b0;return 1;
   }
   memcpy(actor->view.bytes+0x490,position,12);memcpy(actor->view.alias_f0,position,12);
   if(gh_actor_model_update_hierarchy_00149eb8(live.model,GH_STATIC_BINARY32_REFERENCE)){
    *pc=live.model->frontier?live.model->frontier:0x149eb8;return 1;
   }
  }else{
   if(branch==1&&actor->view.original_kind4ac!=0x448a00)continue;
   if(gh_enemy2a2_set_escape_position_00289038(actor,position)){*pc=0x289038;return 1;}
   if(branch==1)w32(actor->view.bytes+0x15b0,u32(actor->view.bytes+0x15b0)|8u);
  }
 }
 return 0;
}

/* 0698/07A8/08A8 share the two door pairs and differ in spawn and escape orders. */
static void room_r304_encounter(void *context,int32_t branch)
{
 gh_game_services *s=context;uint32_t *pc=&s->r304_task_frontier;
 if((unsigned)branch>=3||!s->r304_work.pointer){*pc=0x698;return;}
 if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK)return;
 if(room_street_doors(s,"door03","door02",branch==2,pc)||
    room_street_doors(s,"door01","door04",branch==2,pc))return;
 if(branch==2){
  if(room_stage2_schedule(s,room_r304_side_wave,pc))return;
 }else if(room_stage2_schedule(s,room_r304_mount_task,pc)||room_stage2_schedule(s,room_r304_wave,pc)||
           room_stage2_schedule(s,room_r304_lever,pc))return;
 if(room_r304_escape(s,branch,pc))return;
 if(branch==2){
  gh_om_object *door=NULL;
  if(room_r206_find(s,"door00",0x35a,&door,pc))return;
  if(door)(void)room_r304_face_close(door,pc);
 }
}

static void room_r304_watch(void *context,int32_t argument)
{
 gh_game_services *s=context;
 if(argument||!s->r304_work.pointer){s->r304_task_frontier=0x4e0;return;}
 if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK)return;
 if(room_r304_area(s,8,1,NULL)||room_r304_area(s,9,1,NULL)||room_r304_area(s,5,1,NULL))return;
 for(;;){
  static const unsigned ids[]={8,9,5};
  static const uint32_t bits[]={0x80000000u,0x40000000u,0x20000000u};
  for(unsigned i=0;i<3;i++){
   int inside;
   if(room_r304_area(s,ids[i],-1,&inside))return;
   if(inside){
    w32((uint8_t *)s->b.work+0x5ec,u32((const uint8_t *)s->b.work+0x5ec)|bits[i]);
    if(i==2&&room_r304_area(s,1,0,NULL))return;
    if(room_r206_schedule(s,room_r304_encounter,(int32_t)i,&s->r304_task_frontier))return;
    for(unsigned j=0;j<3;j++)if(room_r304_area(s,ids[j],0,NULL))return;
    return;
   }
  }
  if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK)return;
 }
}

static gh_scene_status room_r304_init(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x304||s->module.init_offset!=0x1a0||
    !s->b.work||s->b.work->room!=0x304||!s->b.assets||!s->room_state.active||s->room_state.size<0x1614)
  return GH_SCENE_ARGUMENT;
 *pc=0;
 if(!s->r304_work.pointer){
  if(gh_heap_allocate(s->b.assets->heap,8,16,&s->r304_work)!=GH_MEM_OK){*pc=0x30f550;return GH_SCENE_CALLEE;}
  memset(s->r304_work.pointer,0,8);
 }
 if(!s->r304_init_stage){
  gh_om_object *mount=NULL;
  gh_scene_placement_status status=gh_om_factory_create_0030fa98(&s->om_factory,&s->r304_mount,0x353,0xffff,&mount);
  if(status){*pc=s->om_factory.frontier?s->om_factory.frontier:0x30fa98;return status==GH_PLACE_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;}
  /* REL1D4 only creates/registers; its later encounter owns virtual Init. */
  w32(s->r304_work.pointer,mount?mount->handle:0);s->r304_init_stage=1;
 }
 while(s->r304_init_stage<3){
  gh_at_native_unit jump;int applied;
  if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,s->r304_init_stage,&jump)||!jump.bytes||
     gh_scene_at_set_enabled(&s->scene_at,jump,1,&applied)||!applied){*pc=0x2c2ae0;return GH_SCENE_CALLEE;}
  s->r304_init_stage++;
 }
 if(s->r304_init_stage==3){
  gh_at_native_unit jump;
  if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,1,&jump)||!jump.bytes||
     gh_scene_at_set_jump_info_002c2750(&s->scene_at,jump,0xff,0x1788,0,0)){
   *pc=0x2c2750;return GH_SCENE_CALLEE;
  }
  s->r304_init_stage=4;
 }
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
 static const gh_native_task_entry tasks[]={room_r304_counter,room_r304_watch};
 while(s->r304_init_stage<6){
  int32_t slot;
  if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,tasks[s->r304_init_stage-4],s,0,&slot,pc))
   return GH_SCENE_CALLEE;
  s->r304_init_stage++;
 }
 static const char *const names[]={"yane1","yane2"};
 while(s->r304_init_stage<8){
  const unsigned i=s->r304_init_stage-6;gh_r100_om_view roof={0};
  if(gh_r100_find_om_0014fd98(&s->pools,room_r100_om_view,s,names[i],&roof,pc))return GH_SCENE_CALLEE;
  if(roof.bytes){
   if(roof.size<0x5f4){*pc=0x14fd98;return GH_SCENE_CALLEE;}
   w32((uint8_t *)roof.bytes+0x5ec,i+1);w32((uint8_t *)roof.bytes+0x5f0,1);
  }
  s->r304_init_stage++;
 }
 return GH_SCENE_OK;
}

/* Actual REL368 is JR RA / NOP; task430/4E0 own room updates. */
static gh_scene_status room_r304_move(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x304||s->module.move_offset!=0x368||
    s->r304_init_stage!=8||!s->b.work||s->b.work->room!=0x304)return GH_SCENE_ARGUMENT;
 *pc=0;return GH_SCENE_OK;
}

static int room_r203_jump(gh_game_services *s,int enabled,uint32_t *pc)
{
 gh_at_native_unit jump;
 int applied;
 if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,1,&jump)||!jump.bytes){
  *pc=0x2c2ae0;return 1;
 }
 if(gh_scene_at_set_enabled(&s->scene_at,jump,enabled,&applied)||!applied){
  *pc=enabled?0x2c0e20:0x2c0e60;return 1;
 }
 return 0;
}

static int room_r203_layers(gh_game_services *s,int cleared,uint32_t *pc)
{
 return gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,1,cleared,pc)||
        gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,2,!cleared,pc);
}

/* R302 REL1A0/370. WorkF00 contains two original OM borrows, represented
 * by canonical native handles. The exported Move has no gameplay body. */
static int room_schedule_minus_one(gh_game_services *s,gh_native_task_entry entry,uint32_t *pc)
{
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
 int32_t slot;
 if(!gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,entry,s,-1,&slot,pc))return 0;
 if(!*pc)*pc=0x2c3890;
 return 1;
}
static int room_script_sleep(gh_game_services *s,unsigned ticks,uint32_t *pc)
{
 if(!gh_task_threads_sleep(s->scenario_threads,(uint16_t)ticks))return 0;
 *pc=0x2d5aa0;return 1;
}
static int room_enemy_stamp_dead(gh_game_services *s,uint8_t stamp,int *dead,uint32_t *pc)
{
 gh_game_title_player *actor=NULL;
 if(gh_enemy_manager_get_00290868(s->b.init,stamp,&actor)){*pc=0x295978;return 1;}
 *dead=1;
 if(actor&&gh_r100_enemy_dead_0028fb38(&s->room_state,actor,dead)){*pc=0x28fb38;return 1;}
 return 0;
}
/* REL9B0 selects one of four Door2 commands. 310F48 constructs OL0A
 * through 316D20. State belongs to the door, independent of adjacent actors. */
static int room_r302_doors(gh_game_services *s,unsigned mode,uint32_t *pc)
{
 static const uint32_t entries[]={0x1bdce8,0x1bdc20,0x1bdc48,0x1bdbf8};
 if(mode>3){*pc=0;return 0;}
 if(!s||!s->r302_work.pointer){*pc=0x9b0;return 1;}
 const uint8_t *work=s->r302_work.pointer;
 if(!u32(work)||!u32(work+4)){*pc=0;return 0;}
 for(unsigned i=0;i<2;i++){
  gh_r100_om_view found;
  gh_om_object *door=NULL;
  if(room_r100_om_view(s,u32(work+i*4),&found,pc)||!(door=room_registered_om(s,&found))){
   *pc=0x14fd98;return 1;
  }
  static gh_scene_placement_status (*const command[])(gh_om_object *,uint32_t *)={
   gh_om_door2_set_close_fix_001bdce8,gh_om_door2_set_close_001bdc20,
   gh_om_door2_set_open_fix_001bdc48,gh_om_door2_set_open_001bdbf8
  };
  if(door->source.type!=0x40a||door->allocation.pools!=&s->pools||
     command[mode](door,pc)){
   *pc=entries[mode];return 1;
  }
 }
 *pc=0;return 0;
}
static void room_r302_result(void *context,int32_t argument)
{
 gh_game_services *s=context;uint32_t *pc=&s->r302_task_frontier;
 if(argument!=-1||!s->r302_work.pointer||s->b.work->room!=0x302){*pc=0x5b0;return;}
 uint8_t *flags=s->room_state.active+4;
 if(u32(flags)&0x20000000u)return;
 if(room_wait_event_start_interval(s,3,pc))return;
 w32(flags,u32(flags)|0x20000000u);
 if(room_play_event_wait(s,0x14,pc))return;
 if(!s->b.sound_control){*pc=0x2d0ab8;return;}
 s->b.sound_control->bgm_state_13c=0;
 w32(flags,u32(flags)|0x80000000u);
}
static void room_r302_watch(void *context,int32_t argument)
{
 gh_game_services *s=context;uint32_t *pc=&s->r302_task_frontier;
 if(argument!=-1||!s->r302_work.pointer||s->b.work->room!=0x302){*pc=0x378;return;}
 if(u32(s->room_state.active+4)&0x80000000u)return;
 if(room_script_sleep(s,1,pc))return;
 for(;;){int dead;if(room_enemy_stamp_dead(s,0,&dead,pc))return;if(dead==1)break;
  if(room_script_sleep(s,1,pc))return;}
 if(room_schedule_minus_one(s,room_r302_result,pc)||room_script_sleep(s,30,pc))return;
 while(!(u32(s->room_state.active+4)&0x80000000u))if(room_script_sleep(s,1,pc))return;
 const float zero[3]={0};
 if(room_event_begin_jump(s,0x21,zero,0,0,0,1,pc)&&!*pc)*pc=0x2c4548;
}
/* REL918 walks all live manager nodes; +614 is not an HP or kind filter. */
static int room_r302_busy(gh_game_services *s,int *busy,uint32_t *pc)
{
 const gh_game_init_state *m=s->b.init;*busy=0;
 if(!m){*pc=0x918;return 1;}
 if(!m->enemy_top){if(u32(m->enemies+0x500)){*pc=0x918;return 1;}return 0;}
 unsigned slot=64;for(unsigned i=0;i<64;i++)if(m->enemy_top==m->enemies+i*20){slot=i;break;}
 uint64_t visited=0;
 while(slot!=UINT8_MAX){
  if(slot>=64||(visited&(UINT64_C(1)<<slot))||m->enemies[slot*20+16]!=1){*pc=0x918;return 1;}
  visited|=UINT64_C(1)<<slot;
  const gh_game_title_player *actor=m->enemy_actors[slot];
  if(actor){if(!actor->view.bytes||actor->view.size<0x615){*pc=0x918;return 1;}
   if(actor->view.bytes[0x614])*busy=1;}
  slot=m->enemy_next[slot];
 }
 return 0;
}
static void room_r302_reclose(void *context,int32_t argument)
{
 gh_game_services *s=context;uint32_t *pc=&s->r302_task_frontier;
 if(argument!=-1||!s->r302_work.pointer||s->b.work->room!=0x302){*pc=0x888;return;}
 for(;;){int a,b;if(room_enemy_stamp_dead(s,1,&a,pc))return;
  if(a==1){if(room_enemy_stamp_dead(s,2,&b,pc))return;if(b==1)break;}
  if(room_script_sleep(s,1,pc))return;}
 if(room_script_sleep(s,15,pc))return;
 for(;;){int busy;if(room_r302_busy(s,&busy,pc))return;if(!busy)break;
  if(room_script_sleep(s,1,pc))return;}
 if(room_script_sleep(s,15,pc)||room_r302_doors(s,1,pc))return;
 gh_game_title_player *actor=NULL;
 if(gh_enemy_manager_get_00290868(s->b.init,0,&actor)){*pc=0x290868;return;}
 if(actor&&gh_enemy_ems_start_stamp_action_00295ce8(s->enemies,s->b.init,0,pc)&&!*pc)*pc=0x295ce8;
}
static void room_r302_switch(void *context,int32_t argument)
{
 gh_game_services *s=context;uint32_t *pc=&s->r302_task_frontier;
 if(argument!=-1||!s->r302_work.pointer||s->b.work->room!=0x302){*pc=0x688;return;}
 for(;;){
  gh_at_native_unit area;
  if(gh_scene_at_find_id_002c3118(&s->scene_at,0,&area)||(area.bytes&&area.size<0x54)){*pc=0x2c3118;return;}
  if(area.bytes&&(u32(area.bytes+0x50)&0x80000000u)&&!s->b.init->enemies[0x53c]&&
     (int32_t)u32(s->b.init->enemies+0x514)<=0)break;
  if(room_script_sleep(s,1,pc))return;
 }
 gh_game_title_player *actor=NULL;
 if(gh_enemy_manager_get_00290868(s->b.init,0,&actor)){*pc=0x290868;return;}
 if(!actor)return;
 if(!actor->view.bytes||actor->view.size<0x568){*pc=0x738;return;}
 int16_t hp;memcpy(&hp,actor->view.bytes+0x54a,2);if(hp<=0)return;
 gh_soft_event_start start={0};
 if(room_r100_start_soft(s,&start,0,pc))return;
 if(gh_enemy_manager_get_00290868(s->b.init,0,&actor)){*pc=0x290868;return;}
 if(!actor)return;
 if(gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies,s->b.init,0,0,pc))return;
 gh_at_native_unit center_area;float center[3];
 if(gh_scene_at_find_id_002c3118(&s->scene_at,1,&center_area)||
    gh_scene_at_center_002c0e78(center_area,center)){*pc=0x2c2a48;return;}
 const gh_game_title_player *retained=actor;
 gh_enemy_stamp_pose pose={0};
 if(gh_enemy_ems_set_stamp_pose_00295a08(s->enemies,s->b.init,&pose,0,center,-0x1.921fb6p+0f,pc))return;
 if(gh_enemy_manager_get_00290868(s->b.init,0,&actor)||actor!=retained||
    !actor->view.bytes||actor->view.size<0x568){*pc=0x2751c8;return;}
 /* Original2751C8 is exactly dependency252 -> selector8F, phase0. */
 if(u32(actor->view.bytes+0x564)==0x252)w32(actor->view.bytes+0x2f4,0x8f00);
 gh_room_camera_start camera={0};
 if(room_r100_set_camera(s,&camera,"A00",pc))return;
 for(;;){int ended;if(room_r100_camera_ended(s,&ended,pc))return;if(ended)break;
  if(room_script_sleep(s,1,pc))return;}
 gh_soft_event_end end={0};
 if(room_r100_end_live_soft(s,&end,pc)||room_r302_doors(s,3,pc))return;
 for(uint8_t i=1;i<=2;i++){gh_enemy_ems_set_call call={0};
  if(gh_enemy_ems_set_002952d0(s->enemies,&call,i,&actor,pc))return;}
 for(uint8_t i=1;i<=2;i++)if(gh_enemy_ems_start_stamp_action_00295ce8(s->enemies,s->b.init,i,pc))return;
 (void)room_schedule_minus_one(s,room_r302_reclose,pc);
}
static void room_r302_intro(void *context,int32_t argument)
{
 gh_game_services *s=context;uint32_t *pc=&s->r302_task_frontier;
 if(argument!=-1||!s->r302_work.pointer||s->b.work->room!=0x302){*pc=0x490;return;}
 uint8_t *flags=s->room_state.active+4;
 if(!(u32(flags)&0x40000000u)){
  if(room_wait_event_start_interval(s,3,pc))return;
  w32(flags,u32(flags)|0x40000000u);
  if(room_play_event_wait(s,0x13,pc)||room_r100_checkpoint(s,pc))return;
 }
 if(room_schedule_minus_one(s,room_r302_switch,pc))return;
 (void)room_schedule_minus_one(s,room_r302_watch,pc);
}
static gh_scene_status room_r302_init(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x302||s->module.init_offset!=0x1a0||
    !s->b.work||s->b.work->room!=0x302||!s->b.init||!s->b.assets||!s->b.assets->heap||
    !s->room_state.active||s->room_state.size<8)return GH_SCENE_ARGUMENT;
 *pc=0;
 if(!s->r302_work.pointer){
  if(gh_heap_allocate(s->b.assets->heap,8,16,&s->r302_work)){*pc=0x30f550;return GH_SCENE_CALLEE;}
  memset(s->r302_work.pointer,0,8);
 }
 while(s->r302_init_stage<3){const unsigned i=s->r302_init_stage;
  if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,2+i,i==0,pc))return GH_SCENE_CALLEE;
  ++s->r302_init_stage;
 }
 if(s->r302_init_stage==3){if(!s->b.sound_control){*pc=0x2d0ab8;return GH_SCENE_CALLEE;}
  s->b.sound_control->bgm_state_13c=1;s->r302_init_stage=4;}
 if(s->r302_init_stage==4){if(room_schedule_minus_one(s,room_r302_intro,pc))return GH_SCENE_CALLEE;s->r302_init_stage=5;}
 if(s->r302_init_stage==5){
  const gh_id_error hud=gh_game_cockpit_load_boss_0013c818(s->cockpit,s->b.id,s->b.assets->dvd,s->b.assets->heap);
  if(hud){*pc=gh_game_cockpit_frontier(s->cockpit);if(!*pc)*pc=0x13c818;
   return hud==GH_ID_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;}
  s->r302_init_stage=6;
 }
 static const char *const names[]={"door00","door01"};
 while(s->r302_init_stage<8){const unsigned i=s->r302_init_stage-6;gh_r100_om_view found;
  if(gh_r100_find_om_0014fd98(&s->pools,room_r100_om_view,s,names[i],&found,pc))return GH_SCENE_CALLEE;
  const gh_om_object *object=found.bytes?room_registered_om(s,&found):NULL;
  if(found.bytes&&!object){*pc=0x14fd98;return GH_SCENE_UNSUPPORTED;}
  w32((uint8_t *)s->r302_work.pointer+4*i,object?object->handle:0);++s->r302_init_stage;
 }
 if(s->r302_init_stage==8){if(room_r302_doors(s,0,pc))return GH_SCENE_UNSUPPORTED;s->r302_init_stage=9;}
 if(s->r302_init_stage==9){gh_r100_om_view found;
  if(gh_r100_find_om_0014fd98(&s->pools,room_r100_om_view,s,"tre",&found,pc))return GH_SCENE_CALLEE;
  if(found.bytes){if(found.size<0x564||!room_registered_om(s,&found)){*pc=0x34c;return GH_SCENE_UNSUPPORTED;}
   w32((uint8_t *)found.bytes+0x560,0xa2a);}
  s->r302_init_stage=10;
 }
 return GH_SCENE_OK;
}
static gh_scene_status room_r302_move(void *context,uint32_t *pc)
{
 const gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x302||s->module.move_offset!=0x370||
    s->r302_init_stage!=10||!s->r302_work.pointer||!s->b.work||s->b.work->room!=0x302)return GH_SCENE_ARGUMENT;
 *pc=0;return GH_SCENE_OK;
}

/* R400 REL0248 startEvent40. Both optional drums are looked up before
 * the wait. Use the original registrations again when the task resumes. */
static const gh_om_object *room_r400_drum(gh_game_services *s,const gh_r100_om_view *view,uint32_t *pc)
{
 if(!view->bytes)return NULL;
 const gh_om_object *om=room_registered_om(s,view);
 if(!om||view->size<0x5bc){*pc=0x14fd98;return NULL;}
 return om;
}
static void room_r400_intro(void *context,int32_t argument)
{
 gh_game_services *s=context;uint32_t *pc=&s->r400_task_frontier;
 if(argument!=-1||!s->r400_work.pointer||s->b.work->room!=0x400){*pc=0x248;return;}
 uint8_t *flags=s->room_state.active+4;
 w32(flags,u32(flags)|0x80000000u);
 static const char *const names[]={"FxDrm0","FxDrm1"};
 gh_r100_om_view views[2];const gh_om_object *drums[2];
 for(unsigned i=0;i<2;i++){
  if(gh_r100_find_om_0014fd98(&s->pools,room_r100_om_view,s,names[i],&views[i],pc))return;
  drums[i]=room_r400_drum(s,&views[i],pc);if(*pc)return;
 }
 for(unsigned i=0;i<2;i++)if(drums[i]){
  uint8_t *p=drums[i]->view.bytes+0x5b8;w32(p,u32(p)&~0x40u);
 }
 if(room_play_event_wait(s,0x40,pc))return;
 for(unsigned i=0;i<2;i++)if(drums[i]){
  if(room_r400_drum(s,&views[i],pc)!=drums[i]){*pc=0x14fd98;return;}
  uint8_t *p=drums[i]->view.bytes+0x5b8;w32(p,u32(p)|0x40u);
 }
 if(room_r100_checkpoint(s,pc)&&!*pc)*pc=0x2c05b0;
}
static gh_scene_status room_r400_init(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x400||s->module.init_offset!=0x1e8||
    !s->b.work||s->b.work->room!=0x400||!s->b.assets||!s->b.assets->heap||
    !s->room_state.active||s->room_state.size<8)return GH_SCENE_ARGUMENT;
 *pc=0;
 if(!s->r400_work.pointer&&gh_heap_allocate(s->b.assets->heap,1,16,&s->r400_work)){
  *pc=0x30f550;return GH_SCENE_CALLEE;
 }
 if(!s->r400_initialized&&!(u32(s->room_state.active+4)&0x80000000u)&&
    room_schedule_minus_one(s,room_r400_intro,pc))return GH_SCENE_CALLEE;
 s->r400_initialized=1;
 return GH_SCENE_OK;
}
static gh_scene_status room_r400_move(void *context,uint32_t *pc)
{
 const gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x400||s->module.move_offset!=0x240||
    !s->r400_initialized||!s->r400_work.pointer||!s->b.work||s->b.work->room!=0x400)return GH_SCENE_ARGUMENT;
 *pc=0;return GH_SCENE_OK;
}

/* R404's REL1A0 configures the factory's five real presses and three
 * scroll lamps. RELAF0 is empty; pad-driven area tasks are separate. */
static int room_r404_front_doors(gh_game_services *s,int open,uint32_t *pc)
{
 gh_om_object *doors[2];
 if(room_r206_find(s,"fndor0",0x314,doors,pc)||room_r206_find(s,"fndor1",0x314,doors+1,pc))return 1;
 if(!doors[0]||!doors[1])return 0;
 for(unsigned i=0;i<2;i++){
  const gh_om_object *o=doors[i];const gh_actor_model *m=&o->initialization->model;
  if(o->view.size!=0x6b0||o->view.original_vtable214!=0x4241f0||u32(o->view.bytes+0x214)!=0x4241f0||
     o->view.bytes[0x2fe]!=0x14||o->view.bytes[0x2ff]!=3||!m->parts_ready||m->root.alias_f0!=o->view.alias_f0||
     !o->resource_manager||gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent)){
   *pc=0x14fd98;return 1;
  }
  if(!o->initialization->geometry_state.complete||o->initialization->geometry_state.object!=o){*pc=0x1bd228;return 1;}
 }
 /* E08 executes the pair in this precise order, always locking them last. */
 while(s->r404_door_cursor<(open?6:4)){
  const unsigned n=s->r404_door_cursor;unsigned i;gh_scene_placement_status e;
  if(open){i=n<4?n%2:n-4;
   if(n<2)e=gh_om_door_set_lock_001bd178(&doors[i]->initialization->geometry_state,0);
   else if(n<4)e=gh_om_door_set_open_001bcfb0(&doors[i]->initialization->geometry_state,i,1);
   else e=gh_om_door_set_lock_001bd178(&doors[i]->initialization->geometry_state,1);
  }else{i=n%2;
   if(n<2)e=gh_om_door_set_close_001bd120(&doors[i]->initialization->geometry_state);
   else e=gh_om_door_set_lock_001bd178(&doors[i]->initialization->geometry_state,1);
  }
  if(e){*pc=open&&n>=2&&n<4?0x1bcfb0:!open&&n<2?0x1bd120:0x1bd178;return 1;}
  ++s->r404_door_cursor;
 }
 return 0;
}
static int room_scroll_by_name(gh_game_services *s,const char name[8],uint8_t **bytes,uint32_t *pc)
{
 *bytes=NULL;
 const gh_room_vector *v;
 if(gh_room_registry_view(&s->pools,0x754c38,&v)){*pc=0x2c5420;return 1;}
 uint8_t key[8]={0};for(unsigned i=0;i<8&&name[i];i++)key[i]=(uint8_t)name[i];
 for(uint32_t i=0;i<v->count;i++){
  const uint32_t handle=u32((const uint8_t *)v->allocation.pointer+i*4);void *found=NULL;
  if(gh_room_object_lookup(&s->pools,handle,GH_ROOM_OBJECT_SCROLL_MESH,&s->meshes,&found)){
   *pc=0x2c5420;return 1;
  }
  gh_scene_mesh_object *mesh=found;
  if(!mesh||!mesh->constructor_complete||!mesh->allocation.pointer){*pc=0x2c5420;return 1;}
  if(memcmp(mesh->descriptor.mesh.name,key,8))continue;
  *bytes=mesh->allocation.pointer;
  break; /* Original SearchScroll returns the first matching descriptor. */
 }
 return 0;
}
static int room_r404_lamp(gh_game_services *s,const char name[8],int visible,uint32_t *pc)
{
 uint8_t *p;
 if(room_scroll_by_name(s,name,&p,pc))return 1;
 if(p)w32(p+0x250,visible?u32(p+0x250)&~2u:u32(p+0x250)|2u);
 return 0;
}

/* R401 and R403 share the same REL01A0 Init and REL0228 Move.
 * Their tasks differ in the layer operation, stamp timer and event. */
static void room_factory_boss_start(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *pc=&s->factory_encounter_frontier;
 const int screen=s->b.work->room==0x403;
 if(argument!=-1||!s->factory_encounter_work.pointer||(!screen&&s->b.work->room!=0x401)){
  *pc=0x230;return;
 }
 if(screen&&gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,3,0,pc)){
  if(!*pc)*pc=0x2db2b0;
  return;
 }
 if(u32(s->room_state.active+4)&0x80000000u){
  *pc=screen?0x3bc:0x3fc;return;
 }
 for(;;){
  gh_at_native_unit unit;
  if(gh_scene_at_find_id_002c3118(&s->scene_at,0,&unit)||(unit.bytes&&unit.size<0x54)){
   *pc=0x2c2a98;return;
  }
  if(unit.bytes&&(u32(unit.bytes+0x50)&0x80000000u))break;
  if(!screen&&room_stamp_muteki(s,2,0x40000000u,pc))return;
  if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK){*pc=0x2d5aa0;return;}
 }
 if(room_wait_event_start_ok_002c3e88(s,pc)||room_play_event_wait(s,screen?0x4a:0x36,pc))return;
 if(screen)w32(s->room_state.active+4,u32(s->room_state.active+4)|0x80000000u);
 *pc=screen?0x334:0x328; /* post-event player placement */
}
/* R406 REL 0250. A missing cEmWrap returns zero from both vital
 * accessors and enters the same half-health branch as a depleted boss. */
/* REL 4D4..814. Each platform owns its own motion record. */
static void room_r406_open_slopes(gh_game_services *s,uint32_t *pc)
{
 uint8_t *roots[2];
 if(room_scroll_by_name(s,"Slope0",roots,pc)||room_scroll_by_name(s,"Slope1",roots+1,pc))return;
 if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,1,1,pc)){
  if(!*pc)*pc=0x2db2b0;
  return;
 }
 if(roots[0]&&roots[1]){
  uint32_t handles[2]={0};
  for(size_t i=0;i<s->meshes.constructed_count;i++){
   const gh_scene_mesh_object *mesh=NULL;
   if(gh_scene_meshes_object_at(&s->meshes,i,&mesh)){*pc=0x2c5420;return;}
   for(unsigned j=0;j<2;j++)if(mesh->allocation.pointer==roots[j])handles[j]=mesh->handle;
  }
  if(!handles[0]||!handles[1]){*pc=0x2c5420;return;}
  const float offset[3]={0,-5,0};
  uint8_t records[2][GH_OM_SUB_BYTES]={{0}};
  gh_om_sub_scroll_binding motion[2]={{0}};
  for(unsigned i=0;i<2;i++){
   if(gh_om_sub_scroll_init_position_001c6898(motion+i,records[i],sizeof(records[i]),&s->meshes,
        handles[i],100,offset,.2f,.2f,pc)||
      gh_om_sub_vibration_001c7d50(records[i],sizeof(records[i]),8,8,2,.5f,2,pc)||
      gh_om_sub_scroll_reverse_position_001c7ca0(motion+i,1,pc)){
    if(!*pc)*pc=0x1c6898;
    return;
   }
  }
  for(;;){
   int moving[2];
   for(unsigned i=0;i<2;i++)
    if(gh_om_sub_scroll_move_001c3f38(motion+i,s->b.work->canonical_rate574,&s->b.init->random,moving+i,pc)){
     if(!*pc)*pc=0x1c3f38;
     return;
    }
   if(!moving[0]&&!moving[1])break;
   if(room_script_sleep(s,1,pc))return;
  }
 }
 const char *const names[]={"stextw","stentw"};
 for(unsigned i=0;i<2;i++){
  uint32_t changed=0;
  if(gh_collision_scroll_set_enabled_001332d0(&s->scene_tables,&s->r100.collision,names[i],0,&changed)){
   *pc=0x1332d0;return;
  }
 }
}

static void room_r406_fight(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *pc=&s->factory_encounter_frontier;
 if(argument!=-1||!s->factory_encounter_work.pointer||s->b.work->room!=0x406){*pc=0x250;return;}
 uint8_t *flags=s->room_state.active+4;
 if(!(u32(flags)&0x80000000u)){
  const uint32_t pos[]={0x3f4f5c29,0x40a00000,0x3f051eb8},rot[]={0,0xbfc147ae,0};
  if(room_r100_successor_player(s,pos,rot,pc)||room_play_event_wait(s,0x17,pc))return;
  w32(flags,u32(flags)|0x80000000u);
  if(room_r100_checkpoint(s,pc))return;
 }
 if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,1,0,pc)){
  if(!*pc)*pc=0x2db2b0;
  return;
 }
 if(!s->b.sound_control){*pc=0x2d0ab8;return;}
 s->b.sound_control->bgm_state_13c=1;
 for(;;){
  gh_game_title_player *boss=NULL;
  if(gh_enemy_manager_get_00290868(s->b.init,0,&boss)){*pc=0x295978;return;}
  if(!boss)break;
  if(!boss->view.bytes||boss->view.size<0x54c){*pc=0x295dc8;return;}
  int16_t now,maximum;
  memcpy(&now,boss->view.bytes+0x54a,2);memcpy(&maximum,boss->view.bytes+0x548,2);
  if(now<=maximum/2)break;
  if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK){*pc=0x2d5aa0;return;}
 }
 /* REL 3E8. Slow the simulation during the 75-tick wait, then
  * play EV18 before opening the two slopes. */
 uint8_t *sys=(uint8_t *)s->b.work;
 gh_title_player_view *pl=&s->title_player.view;
 if(!pl->bytes||pl->size<0x550||!s->cockpit||!s->b.init){*pc=0x3e8;return;}
 w32(sys+0x5d8,u32(sys+0x5d8)|0x00500000u);
 w32(sys+0x5e4,u32(sys+0x5e4)|0x40020040u);
 s->step.cooldown_1b0=90;
 w32(pl->bytes+0x54c,0x42b40000);
 s->b.work->canonical_rate574=.1f;
 if(room_script_sleep(s,75,pc))return;
 s->b.work->canonical_rate574=1;
 w32(sys+0x5e4,u32(sys+0x5e4)&~0x20000u);
 w32(flags,u32(flags)|0x40000000u);
 gh_game_cockpit_hide_single_boss(s->cockpit);
 if(room_play_event_wait(s,0x18,pc))return;
 s->b.sound_control->bgm_state_13c=0;
 room_r406_open_slopes(s,pc);
}

/* R407 REL 01F0 / 0568. The first three defeats launch a separate
 * shutter task and enable the reserve enemy in placement stamp 4. */
static void room_r407_shutter(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *pc=&s->factory_encounter_frontier;
 if(argument!=-1||!s->factory_encounter_work.pointer||s->b.work->room!=0x407){*pc=0x1f0;return;}
 uint8_t *first,*second;
 if(room_scroll_by_name(s,"shutter0",&first,pc)||room_scroll_by_name(s,"shutter1",&second,pc))return;
 if(!first||!second)return;
 uint32_t handles[2]={0};
 for(size_t i=0;i<s->meshes.constructed_count;i++){const gh_scene_mesh_object*mesh=NULL;if(gh_scene_meshes_object_at(&s->meshes,i,&mesh)){*pc=0x2c5420;return;}
  if(mesh->allocation.pointer==first)handles[0]=mesh->handle;if(mesh->allocation.pointer==second)handles[1]=mesh->handle;
 }
 if(!handles[0]||!handles[1]){*pc=0x2c5420;return;}
 uint8_t records[2][0x160]={{0}};gh_om_sub_scroll_binding motion[2]={{0}};uint32_t sound_handle=0;
 if(actor_sound_prepare(s,&s->om_sound,pc)||!s->om_sound.bound){if(!*pc)*pc=0x2cba48;return;}
 if(gh_actor_attached_sound_r407_shutter(&s->om_sound,&s->meshes,handles[0],records,&sound_handle,pc)){
  (void)gh_se_voice_abort_attached_request(s->b.voices,&s->om_sound,records);if(!*pc)*pc=0x2cba48;return;
 }
 for(unsigned i=0;i<2;i++){
  /* Original two inline cOmSub constructors: VF0 W components are one. */
  for(unsigned off=0x50;off<=0x120;off+=16)w32(records[i]+off+12,0x3f800000);
  const float offset[3]={0,i?1.5f:3.0f,0};
  if(gh_om_sub_scroll_init_position_001c6898(&motion[i],records[i],sizeof(records[i]),&s->meshes,handles[i],45,offset,.2f,.2f,pc))return;
 }
 for(;;){int moving[2]={0};
  for(unsigned i=0;i<2;i++)if(gh_om_sub_scroll_move_001c3f38(&motion[i],s->b.work->canonical_rate574,&s->b.init->random,&moving[i],pc))return;
  if(!moving[0]&&!moving[1])break;
  if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK){*pc=0x2d5aa0;return;}
 }
 uint32_t changed=0;if(gh_collision_scroll_set_enabled_001332d0(&s->scene_tables,&s->r100.collision,"shutter",0,&changed)){*pc=0x1332d0;return;}
 *pc=0;
}

static void room_r407_watch(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *pc=&s->factory_encounter_frontier;
 if(argument!=-1||!s->factory_encounter_work.pointer||s->b.work->room!=0x407){*pc=0x568;return;}
 static const uint8_t stamps[]={0,1,2,3,5};
 for(;;){
  unsigned defeats=0;
  for(unsigned i=0;i<sizeof(stamps);i++){
   int dead;
   if(room_enemy_stamp_dead(s,stamps[i],&dead,pc))return;
   defeats+=dead==1;
  }
  if(defeats>=3)break;
  if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK){*pc=0x2d5aa0;return;}
 }
 if(room_schedule_minus_one(s,room_r407_shutter,pc))return;
 gh_enemy_ems_set_call call={0};
 gh_game_title_player *actor=NULL;
 if(gh_enemy_ems_set_002952d0(s->enemies,&call,4,&actor,pc)&&!*pc)*pc=0x2952d0;
}

static gh_scene_status room_factory_encounter_init(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||(s->module.room!=0x401&&s->module.room!=0x403&&s->module.room!=0x406&&s->module.room!=0x407)||
    s->module.init_offset!=0x1a0||!s->b.work||s->b.work->room!=s->module.room||
    !s->b.assets||!s->b.assets->heap||!s->b.init||!s->room_state.active||
    s->room_state.size<8||!s->cockpit)return GH_SCENE_ARGUMENT;
 *pc=0;
 if(!s->factory_encounter_work.pointer&&gh_heap_allocate(s->b.assets->heap,1,16,&s->factory_encounter_work)){
  *pc=0x30f550;return GH_SCENE_CALLEE;
 }
 if(s->module.room==0x407){
  if(!s->factory_encounter_stage&&room_schedule_minus_one(s,room_r407_watch,pc))return GH_SCENE_CALLEE;
  s->factory_encounter_stage=2;
  return GH_SCENE_OK;
 }
 if(s->module.room==0x406){
  if(u32(s->room_state.active+4)&0x40000000u){
   const char *const names[]={"stextw","stentw"};
   while(s->factory_encounter_stage<2){
    uint32_t changed=0;
    if(gh_collision_scroll_set_enabled_001332d0(&s->scene_tables,&s->r100.collision,
       names[s->factory_encounter_stage],0,&changed)){*pc=0x1332d0;return GH_SCENE_CALLEE;}
    ++s->factory_encounter_stage;
   }
  }else{
   if(!s->factory_encounter_stage){
    gh_id_error hud=gh_game_cockpit_load_boss_0013c818(s->cockpit,s->b.id,s->b.assets->dvd,s->b.assets->heap);
    if(hud){*pc=gh_game_cockpit_frontier(s->cockpit);if(!*pc)*pc=0x13c818;
     return hud==GH_ID_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;}
    s->factory_encounter_stage=1;
   }
   if(s->factory_encounter_stage==1){
    if(room_schedule_minus_one(s,room_r406_fight,pc))return GH_SCENE_CALLEE;
    s->factory_encounter_stage=2;
   }
  }
  return GH_SCENE_OK;
 }
 if(!s->factory_encounter_stage){
  gh_id_error hud=gh_game_cockpit_load_middle_boss_0013f330(s->cockpit,s->b.id,
     s->b.assets->dvd,s->b.assets->heap);
  if(!hud)hud=gh_game_cockpit_hide_middle_boss(s->cockpit);
  if(hud){
   *pc=gh_game_cockpit_frontier(s->cockpit);
   if(!*pc)*pc=0x13f330;
   return hud==GH_ID_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
  }
  s->factory_encounter_stage=1;
 }
 if(s->factory_encounter_stage==1){
  if(!(u32(s->room_state.active+4)&0x40000000u)&&
     room_schedule_minus_one(s,room_factory_boss_start,pc))return GH_SCENE_CALLEE;
  s->factory_encounter_stage=2;
 }
 return GH_SCENE_OK;
}
static gh_scene_status room_factory_encounter_move(void *context,uint32_t *pc)
{
 const gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||(s->module.room!=0x401&&s->module.room!=0x403&&s->module.room!=0x406&&s->module.room!=0x407)||
    s->module.move_offset!=(s->module.room==0x406?0x248:s->module.room==0x407?0x1e8:0x228)||!s->b.work||s->b.work->room!=s->module.room||
    s->factory_encounter_stage!=2||!s->factory_encounter_work.pointer)return GH_SCENE_ARGUMENT;
 *pc=0;return GH_SCENE_OK;
}

/* REL0770 uses the same live-enemy delta as R101. Unlike R300 it
 * includes suspended actors and keeps the initial value at work+0. */
static void room_r402_counter(void *context,int32_t argument)
{
 gh_game_services *s=context;
 if(argument!=-1||!s->r402_work.pointer){s->r402_task_frontier=0x770;return;}
 room_count_defeated_opponents(s,s->r402_work.pointer,&s->r402_task_frontier);
}
static int room_r402_wait_count(gh_game_services *s,int32_t target)
{
 while((int32_t)u32(s->room_state.active+0x1610)<target){
  if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK){
   s->r402_task_frontier=0x2d5aa0;return 1;
  }
 }
 return 0;
}
static void room_r402_pair(void *context,int32_t argument)
{
 gh_game_services *s=context;uint32_t *pc=&s->r402_task_frontier;
 if(argument!=-1||!s->r402_work.pointer){*pc=0x2e8;return;}
 if(room_r402_wait_count(s,2))return;
 for(unsigned stamp=4;stamp<=5;stamp++){
  if(!s->title_player.view.alias_f0){*pc=0x2db6b0;return;}
  float position[3];
  memcpy(position,s->title_player.view.alias_f0,sizeof(position));
  if(gh_enemy_ems_set_stamp_goto_00295f80(s->enemies,s->b.init,(uint8_t)stamp,position,2,0,pc)){
   if(!*pc)*pc=0x295f80;
   return;
  }
 }
}
static void room_r402_ambush(void *context,int32_t argument)
{
 gh_game_services *s=context;uint32_t *pc=&s->r402_task_frontier;
 if(argument!=-1||!s->r402_work.pointer){*pc=0x3e0;return;}
 if(room_r402_wait_count(s,4)||room_wait_event_start_ok_002c3e88(s,pc))return;
 /* REL0470 starts the original A00 camera sequence for stamps 6..8. */
 *pc=0x470;
}
static gh_scene_status room_r402_init(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x402||s->module.init_offset!=0x1a0||
    !s->b.work||s->b.work->room!=0x402||!s->b.init||!s->b.assets||!s->b.assets->heap||
    !s->room_state.active||s->room_state.size<0x1614)return GH_SCENE_ARGUMENT;
 *pc=0;
 if(!s->r402_work.pointer&&gh_heap_allocate(s->b.assets->heap,4,16,&s->r402_work)){
  *pc=0x30f550;return GH_SCENE_CALLEE;
 }
 static const gh_native_task_entry tasks[]={room_r402_counter,room_r402_ambush,room_r402_pair};
 while(s->r402_stage<3){
  if(room_schedule_minus_one(s,tasks[s->r402_stage],pc))return GH_SCENE_CALLEE;
  ++s->r402_stage;
 }
 if(s->r402_stage==3){
  uint8_t *mesh;
  if(room_scroll_by_name(s,"Z_Evcap0",&mesh,pc))return GH_SCENE_CALLEE;
  if(mesh)mesh[0x2b5]=0xfc;
  s->r402_stage=4;
 }
 if(s->r402_stage==4){
  const room_area_callback area={1,0x2a0,0};
  uint8_t cursor=1;
  gh_scene_status e=bind_room_area_callbacks(s,&area,1,&cursor,pc);
  if(e)return e;
  s->r402_stage=5;
 }
 return GH_SCENE_OK;
}
static gh_scene_status room_r402_move(void *context,uint32_t *pc)
{
 const gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x402||s->module.move_offset!=0x298||
    s->r402_stage!=5||!s->r402_work.pointer||!s->b.work||s->b.work->room!=0x402)return GH_SCENE_ARGUMENT;
 *pc=0;return GH_SCENE_OK;
}
/* Original R408 REL1A0/210/218. Allocation1080 is the actual one-byte
 * room object; the task's native C stack owns the original local wrappers. */
static gh_scene_status room_r408_exit(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->b.work||s->b.work->room!=0x408||!s->module.bound||s->module.room!=0x408||
    s->r408_stage!=3||!s->r408_work.pointer||!s->room_state.active||s->room_state.size<8||!s->b.init)return GH_SCENE_ARGUMENT;
 *pc=0;
 if(u32(s->room_state.active+4)&0x80000000u)return GH_SCENE_OK;
 int dead=1;if(room_enemy_stamp_dead(s,0,&dead,pc))return GH_SCENE_CALLEE;
 if(dead)return GH_SCENE_OK;
 /* Original1FBEE8 has a genuine absent-CoreSave no-op. Both halfwords
  * increment modulo16bits, in stage then whole-game order. */
 if(!s->b.save.bytes)return GH_SCENE_OK;
 if(s->b.save.size<0xbb8){*pc=0x1fbee8;return GH_SCENE_ARGUMENT;}
 static const unsigned counters[]={0x96,0xbb6};
 for(unsigned i=0;i<2;i++){uint16_t value;memcpy(&value,s->b.save.bytes+counters[i],2);value++;memcpy(s->b.save.bytes+counters[i],&value,2);}
 return GH_SCENE_OK;
}
static void room_r408_event(void *context,int32_t argument)
{
 gh_game_services *s=context;uint32_t *pc=&s->r408_task_frontier;
 if(argument!=-1||!s->r408_work.pointer||!s->b.work||s->b.work->room!=0x408){*pc=0x260;return;}
 uint32_t changed=0;
 if(gh_collision_scroll_set_enabled_001332d0(&s->scene_tables,&s->r100.collision,"crenpas",0,&changed)){
  *pc=0x1332d0;return;}
 s->r408_task_stage=1;
 if(gh_collision_scroll_set_enabled_001332d0(&s->scene_tables,&s->r100.collision,"hg_la3",1,&changed)){
  *pc=0x1332d0;return;}
 s->r408_task_stage=2;
 for(;;){gh_at_native_unit area;
  if(gh_scene_at_find_id_002c3118(&s->scene_at,0,&area)||(area.bytes&&area.size<0x54)){*pc=0x2c2a98;return;}
  if(area.bytes&&(u32(area.bytes+0x50)&0x80000000u))break;
  if(room_script_sleep(s,1,pc))return;
 }
 s->r408_task_stage=3;
 if(room_wait_event_start_ok_002c3e88(s,pc))return;
 /* REL388 next searches real dor1 then sets its Door2 open type1.
  * Keep this precise frontier until that complete event branch is supplied. */
 s->r408_task_stage=4;*pc=0x388;
}
/* R405. The two platform tasks poll independent levers. The gate
 * task reads free[0] one tick before the counter updates it. */
/* REL250..2E4: one-shot event4C followed by the original jump1.
 * The original rewriteDataSet uses the native294B98 save-page loader. */
static int room_r405_rewrite_event_ems(gh_game_services *s, uint32_t *pc)
{
  if (!s || !s->b.work || s->b.work->room != 0x405 || !s->room_state.active || s->room_state.size < 12) {
    *pc = 0x294b60;
    return 1;
  }
  gh_bundle room;
  gh_bundle_entry ems = {0};
  if (gh_game_room_pack_bundle(&s->room_pack, &room) || gh_bundle_find(&room, "EMS", 0, &ems)) {
    *pc = 0x31ccf0;
    return 1;
  }
  /* Actual294B60 clears only RoomSave's loaded bit, then calls294B98.
  * The native loader validates and rewrites the save rows, resets the
  * EmSet scratch, and sets loaded again. It does not retire live actors. */
  w32(s->room_state.active, u32(s->room_state.active) & ~0x80000000u);
  int result = 0;
  gh_scene_placement_status status = gh_em_scene_load_native_00294b98(
      &s->em_placements, &s->room_state, &ems, s->b.work, s->scenario_scalar[0x14],
      GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE, &result);
  if (status) {
    *pc = s->em_placements.frontier ? s->em_placements.frontier : 0x294b98;
    return 1;
  }
  *pc = 0;
  return 0;
}
static void room_r405_start_event4c(void *context, int32_t argument)
{
  gh_game_services *s = context;
  uint32_t pc = 0;
  if (argument || !s->room_state.active || s->room_state.size < 8) {
    pc = 0x250;
    goto stopped;
  }
  w32(s->room_state.active + 4, u32(s->room_state.active + 4) | 0x10000000u);
  if (room_r405_rewrite_event_ems(s, &pc) || room_play_event_wait(s, 0x4c, &pc))
    goto stopped;
  gh_at_native_unit unit;
  if (gh_scene_at_get_jump_002c2ae0(&s->scene_at, 1, &unit) ||
      gh_scene_at_reset_unit_002c2808(&s->scene_at, unit)) {
    pc = 0x2c2808;
    goto stopped;
  }
  /* The original beginRoomJump overload takes jump index1, not room1. */
  gh_bundle room;
  gh_bundle_entry jump;
  if (gh_game_room_pack_bundle(&s->room_pack, &room) || gh_bundle_find(&room, "JMP", 0, &jump)) {
    pc = 0x31ccf0;
    goto stopped;
  }
  if (!s->b.begin_indexed_jump || s->b.begin_indexed_jump(s->b.event_room_context, &jump, 1, 0, 0, &pc)) {
    if (!pc)
      pc = 0x2004c8;
    goto stopped;
  }
stopped:
  if (pc && !s->r405_frontier)
    s->r405_frontier = pc;
}
static void room_r405_count(void *context,int32_t argument)
{
 gh_game_services *s=context;
 if(argument!=-1||!s->r405_work.pointer){s->r405_frontier=0x11d0;return;}
 room_count_defeated_opponents(s,s->r405_work.pointer,&s->r405_frontier);
}

static void room_r405_gate(void *context,int32_t argument)
{
 gh_game_services *s=context;uint32_t *pc=&s->r405_frontier;
 if(argument!=-1||!s->r405_work.pointer){*pc=0x2e8;return;}
 do{
  if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK){*pc=0x2d5aa0;return;}
 }while((int32_t)u32(s->room_state.active+0x1610)<8);
 if(room_wait_event_start_ok_002c3e88(s,pc))return;
 w32(s->room_state.active+4,u32(s->room_state.active+4)|0x20000000u);
 *pc=0x3d4; /* A02 camera and gate wave */
}

static void room_r405_watch(gh_game_services *s,int32_t argument,unsigned side)
{
 uint32_t *pc=&s->r405_frontier;
 if(argument!=-1||!s->r405_work.pointer){*pc=side?0x820:0x620;return;}
 const uint32_t handle=u32((uint8_t *)s->r405_work.pointer+12+side*4);
 gh_om_object *lever=NULL;
 for(;;){
  int open;
  if(room_r206_resolve(s,handle,0x34f,&lever,pc)||gh_om34f_is_open_001a4f10(lever,&open,pc))return;
  if(open)break;
  if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK){*pc=0x2d5aa0;return;}
 }
 if(gh_om34f_set_lock_001a4f28(lever,1,pc))return;
 w32(s->room_state.active+4,u32(s->room_state.active+4)|(0x80000000u>>side));
 *pc=side?0x8e0:0x6d0; /* A01/A00 camera before the platform movement */
}
static void room_r405_left(void *context,int32_t argument){room_r405_watch(context,argument,0);}
static void room_r405_right(void *context,int32_t argument){room_r405_watch(context,argument,1);}

static int room_r405_platforms(gh_game_services *s,uint32_t *pc)
{
 uint8_t *work=s->r405_work.pointer;
 static const char *const names[]={"crn2","crn3","swch2","swch3"};
 gh_om_object *parts[4]={0};
 for(unsigned i=0;i<4;i++){
  if(room_r206_find(s,names[i],i<2?0x40b:0x34f,&parts[i],pc))return 1;
  w32(work+4+i*4,parts[i]?parts[i]->handle:0);
 }
 for(unsigned i=0;i<4;i++)if(!parts[i])return 0;
 work[0x14]=1;
 for(unsigned side=0;side<2;side++){
  /* 1A4FE0 sets both limits, then synchronizes part zero to the
   * current open flag. A model without parts only receives the limits. */
  gh_om_object *lever=parts[2+side];uint8_t *p=lever->view.bytes;
  gh_actor_model *m=&lever->initialization->model;
  w32(p+0x794,0x3e32b8c2);w32(p+0x798,0xbfc90fdb);
  if(m->part_count){
   const gh_actor_part *part;
   if(gh_actor_model_part_at(m,0,&part)){*pc=0x14bfe0;return 1;}
   w32(part->bytes+0x100,u32(p+(p[0x761]==1?0x794:0x798)));
   w32(part->bytes+0x104,0);w32(part->bytes+0x108,0);
  }
 }
 for(unsigned side=0;side<2;side++){
  uint8_t *p=parts[side]->view.bytes;w32(p+0x250,u32(p+0x250)|0x10000u);
 }
 for(unsigned side=0;side<2;side++){
  gh_actor_model *m=&parts[side]->initialization->model;
  for(unsigned layer=1;layer<=2;layer++)for(unsigned i=0;i<m->script.mesh_count;i++){
   const gh_actor_node_packets *node;
   if(gh_actor_model_packet_at(m,i,&node)){*pc=0x14b6f8;return 1;}
   if(node->node[0x40c]==layer&&gh_actor_model_node_mask_flags(m,i,0x380,~1u,layer==1)){
    *pc=0x1b7280;return 1;
   }
  }
 }
 return 0;
}

static gh_scene_status room_r405_init(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x405||s->module.init_offset!=0x1a8||
    !s->b.work||s->b.work->room!=0x405||!s->b.init||!s->b.assets||!s->b.assets->heap||
    !s->room_state.active||s->room_state.size<0x1614)return GH_SCENE_ARGUMENT;
 *pc=0;
 if(!s->r405_work.pointer){
  if(gh_heap_allocate(s->b.assets->heap,0x190,16,&s->r405_work)){*pc=0x30f550;return GH_SCENE_CALLEE;}
  memset(s->r405_work.pointer,0,0x190);
 }
 uint8_t *work=s->r405_work.pointer;
 if(!s->r405_stage){
  if(room_r405_platforms(s,pc))return GH_SCENE_CALLEE;
  s->r405_stage=work[0x14]?1:5;
 }
 while(s->r405_stage<5){
  const unsigned side=(s->r405_stage-1)/2;
  if(s->r405_stage&1){
   if(u32(s->room_state.active+4)&(0x80000000u>>side)){
    *pc=side?0xd58:0xce0;return GH_SCENE_UNSUPPORTED;
   }
   if(room_schedule_minus_one(s,side?room_r405_right:room_r405_left,pc))return GH_SCENE_CALLEE;
  }else{
   uint32_t changed=0;
   if(gh_collision_scroll_set_enabled_001332d0(&s->scene_tables,&s->r100.collision,
        side?"brgha1":"brgha0",0,&changed)){*pc=0x1332d0;return GH_SCENE_CALLEE;}
  }
  ++s->r405_stage;
 }
 if(s->r405_stage==5){
  gh_om_object *gate=NULL;
  if(room_r206_find(s,"shut1",0x40d,&gate,pc))return GH_SCENE_CALLEE;
  w32(work+0x180,gate?gate->handle:0);
  if(gate){
   if(u32(s->room_state.active+4)&0x20000000u)w32(gate->view.bytes+0x250,u32(gate->view.bytes+0x250)|2);
   else if(room_schedule_minus_one(s,room_r405_gate,pc))return GH_SCENE_CALLEE;
  }
  s->r405_stage=6;
 }
 if(s->r405_stage==6){
  if(!(u32(s->room_state.active+4)&0x10000000u)){
   const room_area_callback row={0,0x250,0};uint8_t cursor=1;
   gh_scene_status e=bind_room_area_callbacks(s,&row,1,&cursor,pc);if(e)return e;
  }
  s->r405_stage=7;
 }
 if(s->r405_stage==7){
  if(room_schedule_minus_one(s,room_r405_count,pc))return GH_SCENE_CALLEE;
  s->r405_stage=8;
 }
 return GH_SCENE_OK;
}
static gh_scene_status room_r405_move(void *context,uint32_t *pc)
{
 const gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x405||s->module.move_offset!=0x248||
    !s->b.work||s->b.work->room!=0x405||s->r405_stage!=8||!s->r405_work.pointer)return GH_SCENE_ARGUMENT;
 *pc=0;return GH_SCENE_OK;
}

/* R500 REL. Each original task owns a stack. The one-byte room object
 * itself has no Move logic. Keep checkpoint state in the shared save. */
static int room_script_area_hit(gh_game_services *s,uint8_t id,int *hit,uint32_t *pc)
{
 gh_at_native_unit unit;
 if(gh_scene_at_find_id_002c3118(&s->scene_at,id,&unit)||(unit.bytes&&unit.size<0x54)){
  *pc=0x2c2a98;return 1;
 }
 *hit=unit.bytes&&(u32(unit.bytes+0x50)&0x80000000u);
 return 0;
}

static int room_r500_event(gh_game_services *s,int number,uint32_t *pc)
{
 if(room_wait_event_start_ok_002c3e88(s,pc)||room_play_event_wait(s,number,pc))return 1;
 const int won=number==0x5e;
 if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,11,won,pc)||
    gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,10,!won,pc)){
  if(!*pc)*pc=0x2db2b0;
  return 1;
 }
 return 0;
}

/* 02A0. The opening award is checkpointed before waiting for AT0. */
static void room_r500_intro(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t *pc=&s->r500_frontier;
 if(arg!=-1||!s->r500_work.pointer){*pc=0x2a0;return;}
 uint8_t *flags=s->room_state.active+4;
 if(room_script_sleep(s,1,pc))return;
 if(!(u32(flags)&0x10000000u)){
  /* Same getClearNum, 10,000/20,000 and addGold(amount,false) as the item helper. */
  if(gh_om_item_gold_001c2408(s->b.save,s->b.work,10000)){*pc=0x1fa750;return;}
  w32(flags,u32(flags)|0x10000000u);
  if(room_r100_checkpoint(s,pc))return;
 }
 for(;;){
  int hit;
  if(room_script_area_hit(s,0,&hit,pc))return;
  if(hit)break;
  if(room_script_sleep(s,1,pc))return;
 }
 if(room_r500_event(s,0x5d,pc))return;
 w32(flags,u32(flags)|0x80000000u);
 (void)room_r100_checkpoint(s,pc);
}

static void room_r500_loss(void *context,int32_t arg)
{
 gh_game_services *s=context;
 if(arg!=-1||!s->r500_work.pointer){s->r500_frontier=0x958;return;}
 (void)room_r500_event(s,0x5f,&s->r500_frontier);
}

static void room_r500_rescue(void *context,int32_t arg)
{
 gh_game_services *s=context;
 if(arg!=-1||!s->r500_work.pointer){s->r500_frontier=0x7f8;return;}
 if(room_r500_event(s,0x5e,&s->r500_frontier))return;
 s->r500_frontier=0x84c; /* release stamp A, then CreateObj(3DA). */
}

/* 03F8 checks the hostage first even if the attackers just died. */
static void room_r500_hostage(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t *pc=&s->r500_frontier;
 if(arg!=-1||!s->r500_work.pointer){*pc=0x3f8;return;}
 uint8_t *flags=s->room_state.active+4;
 while(!(u32(flags)&0x80000000u))if(room_script_sleep(s,1,pc))return;
 for(;;){
  int dead;
  if(room_enemy_stamp_dead(s,10,&dead,pc))return;
  if(dead){w32(flags,u32(flags)|0x40000000u);break;}
  if(u32(flags)&0x20000000u)break;
  if(room_script_sleep(s,1,pc))return;
 }
 if(u32(flags)&0x40000000u)(void)room_schedule_minus_one(s,room_r500_loss,pc);
}

static int room_r500_goto_self(gh_game_services *s,uint8_t stamp,uint32_t *pc)
{
 gh_game_title_player *actor=NULL;
 if(gh_enemy_manager_get_00290868(s->b.init,stamp,&actor)){*pc=0x295978;return 1;}
 if(!actor)return 0;
 if(!actor->view.alias_f0){*pc=0x295ab8;return 1;}
 float pos[3];memcpy(pos,actor->view.alias_f0,sizeof(pos));
 if(!gh_enemy_ems_set_stamp_goto_timed_00295f80(s->enemies,s->b.init,stamp,pos,2,0,0x497423fe,pc))return 0;
 if(!*pc)*pc=0x295f80;
 return 1;
}

/* 04F8. Hold the three attackers until the intro ends. Stamps 3/5
 * receive the first orders at AT2, then 4 when the first pair is dead. */
static void room_r500_attackers(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t *pc=&s->r500_frontier;
 if(arg!=-1||!s->r500_work.pointer){*pc=0x4f8;return;}
 uint8_t *flags=s->room_state.active+4;
 for(;;){
  const int hold=!(u32(flags)&0x80000000u);
  for(uint8_t i=3;i<=5;i++){
   if(hold&&room_stamp_muteki(s,i,0x40000000u,pc))return;
   if(gh_enemy_ems_set_stamp_lock_off_00295c10(s->b.init,i,hold,pc)){
    if(!*pc)*pc=0x295c10;
    return;
   }
  }
  if(!hold)break;
  if(room_script_sleep(s,1,pc))return;
 }
 for(uint8_t i=3;i<=5;i++){
  if(gh_enemy_ems_start_stamp_action_00295ce8(s->enemies,s->b.init,i,pc)){
   if(!*pc)*pc=0x295ce8;
   return;
  }
 }
 while(!(u32(flags)&0x40000000u)){
  int hit;
  if(room_script_area_hit(s,2,&hit,pc))return;
  if(hit)break;
  if(room_script_sleep(s,1,pc))return;
 }
 if(room_set_area_enabled(s,2,0,pc)||room_r500_goto_self(s,3,pc)||room_r500_goto_self(s,5,pc))return;
 while(!(u32(flags)&0x40000000u)){
  int dead;
  if(room_enemy_stamp_dead(s,3,&dead,pc))return;
  if(dead&&room_enemy_stamp_dead(s,5,&dead,pc))return;
  if(dead)break;
  if(room_script_sleep(s,1,pc))return;
 }
 if(room_r500_goto_self(s,4,pc))return;
 for(;;){
  if(!(u32(flags)&0x40000000u)){
   int dead=1;
   for(uint8_t i=3;i<=5&&dead;i++)if(room_enemy_stamp_dead(s,i,&dead,pc))return;
   if(dead){w32(flags,u32(flags)|0x20000000u);break;}
  }
  if(room_script_sleep(s,1,pc))return;
 }
 if(u32(flags)&0x20000000u)(void)room_schedule_minus_one(s,room_r500_rescue,pc);
}

static gh_scene_status room_r500_init(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x500||s->module.init_offset!=0x1a0||
    !s->b.work||s->b.work->room!=0x500||!s->b.init||!s->b.assets||!s->b.assets->heap||
    !s->room_state.active||s->room_state.size<8)return GH_SCENE_ARGUMENT;
 *pc=0;
 if(!s->r500_work.pointer&&gh_heap_allocate(s->b.assets->heap,1,16,&s->r500_work)){
  *pc=0x30f550;return GH_SCENE_CALLEE;
 }
 if(!s->r500_stage){
  gh_object_view view={0};
  const gh_object_status e=gh_game_objects_load_wait_001fe8a0(&s->r500_load,
   s->objects,0x3b1,&s->object_resources,1,&view,pc);
  if(e)return e==GH_OBJECT_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
  s->r500_stage=1;
 }
 if(s->r500_stage==1){
  if(!(u32(s->room_state.active+4)&0x80000000u)&&room_schedule_minus_one(s,room_r500_intro,pc))
   return GH_SCENE_CALLEE;
  s->r500_stage=2;
 }
 if(s->r500_stage==2){
  if(room_schedule_minus_one(s,room_r500_attackers,pc))return GH_SCENE_CALLEE;
  s->r500_stage=3;
 }
 if(s->r500_stage==3){
  if(room_schedule_minus_one(s,room_r500_hostage,pc))return GH_SCENE_CALLEE;
  s->r500_stage=4;
 }
 return GH_SCENE_OK;
}

static gh_scene_status room_r500_move(void *context,uint32_t *pc)
{
 const gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x500||s->module.move_offset!=0x1d8||
    s->r500_stage!=4||!s->r500_work.pointer||!s->b.work||s->b.work->room!=0x500)return GH_SCENE_ARGUMENT;
 *pc=0;return GH_SCENE_OK;
}

/* R506 REL02D8. Preserve the native task stack across each one-frame wait.
 * Dynamic post-fight key/message construction begins at REL0470. */
static void room_r506_drop(void *context,int32_t argument)
{
 gh_game_services *s=context;uint32_t *pc=&s->r506_frontier;
 if(argument!=-1||!s->r506_work.pointer){*pc=0x2d8;return;}
 uint8_t *flags=s->room_state.active+4;
 if(!(u32(flags)&0x40000000u)&&room_play_event_wait(s,0x5c,pc))return;
 w32(flags,u32(flags)|0x40000000u);
 if(!s->b.stage){*pc=0x2c05b0;return;}
 if(room_r100_checkpoint(s,pc)){if(!*pc)*pc=0x2c05b0;return;}
 if(!s->b.sound_control){*pc=0x368;return;}
 s->b.sound_control->bgm_state_13c=1;
 for(uint8_t stamp=0;stamp<2;stamp++){
  gh_game_title_player *actor=NULL;
  if(gh_enemy_manager_get_00290868(s->b.init,stamp,&actor)){*pc=0x295978;return;}
  if(actor){
   if(!actor->view.bytes||actor->view.size<0x564){*pc=0x295978;return;}
   w32(actor->view.bytes+0x560,stamp?0x3d7:0x3c8);
  }
 }
 gh_at_native_unit area;float last_position[3]={0};
 if(gh_scene_at_find_id_002c3118(&s->scene_at,1,&area)||
    gh_scene_at_center_002c0e78(area,last_position)){*pc=0x2c0e78;return;}
 for(;;){
  int dead[2];
  if(room_enemy_stamp_dead(s,0,dead,pc)||room_enemy_stamp_dead(s,1,dead+1,pc))return;
  if(dead[0]&&dead[1])break;
  for(uint8_t stamp=0;stamp<2;stamp++)if(!dead[stamp]){
   gh_game_title_player *actor=NULL;
   if(gh_enemy_manager_get_00290868(s->b.init,stamp,&actor)||!actor||!actor->view.alias_f0){
    *pc=0x295ca8;return;
   }
   memcpy(last_position,actor->view.alias_f0,sizeof(last_position));
  }
  if(room_script_sleep(s,1,pc))return;
 }
 (void)last_position;
 *pc=0x470; /* CreateObj(OM3D9,FFFF), Init, SetPosition: not yet recovered. */
}

static void room_r506_brother_event(void *context,int32_t argument)
{
 gh_game_services *s=context;
 s->r506_frontier=argument==-1&&s->r506_work.pointer?0x8d4:0x8a8;
 /* SetEm(stamp3) is the next original operation. No fabricated actor. */
}

static gh_scene_status room_r506_init(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x506||s->module.init_offset!=0x1a0||
    !s->b.work||s->b.work->room!=0x506||!s->b.assets||!s->b.assets->heap||
    !s->b.init||!s->room_state.active||s->room_state.size<8)return GH_SCENE_ARGUMENT;
 *pc=0;
 if(!s->r506_work.pointer){
  if(gh_heap_allocate(s->b.assets->heap,0x1d4,16,&s->r506_work)){
   *pc=0x30f550;return GH_SCENE_CALLEE;
  }
  memset(s->r506_work.pointer,0,0x1d4);
 }
 if(!s->r506_stage){
  const uint32_t flags=u32(s->room_state.active+4);
  gh_native_task_entry task=NULL;
  if(flags&0x10000000u){if(!(flags&0x08000000u))task=room_r506_brother_event;}
  else if(!(flags&0x20000000u))task=room_r506_drop;
  if(task&&room_schedule_minus_one(s,task,pc))return GH_SCENE_CALLEE;
  s->r506_stage=1;
 }
 if(s->r506_stage==1){
  if(!(u32(s->room_state.active+4)&0x80000000u)){
   gh_at_native_unit jump;
   if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,1,&jump)||
      gh_scene_at_set_jump_info_002c2750(&s->scene_at,jump,0xff,0x628,0,0)){
    *pc=0x2c2750;return GH_SCENE_CALLEE;
   }
  }
  s->r506_stage=2;
 }
 if(s->r506_stage==2){
  const gh_id_error hud=gh_game_cockpit_load_middle_boss_0013f330(
   s->cockpit,s->b.id,s->b.assets->dvd,s->b.assets->heap);
  if(hud){*pc=gh_game_cockpit_frontier(s->cockpit);if(!*pc)*pc=0x13f330;
   return hud==GH_ID_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;}
  s->r506_stage=3;
 }
 return GH_SCENE_OK;
}

static gh_scene_status room_r506_move(void *context,uint32_t *pc)
{
 const gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x506||s->module.move_offset!=0x1e8||
    !s->b.work||s->b.work->room!=0x506||!s->r506_work.pointer||s->r506_stage!=3)return GH_SCENE_ARGUMENT;
 *pc=0;return GH_SCENE_OK;
}

/* R508 REL 480. AtExecute(0) uses the SCA record directly, without
 * pressing a button or asking the action HUD to publish an offer. */
static void room_r508_ship(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t *pc=&s->r508_frontier;
 if(arg!=-1||!s->r508_work.pointer){*pc=0x480;return;}
 for(;;){
  int hit;
  if(room_script_area_hit(s,0,&hit,pc))return;
  if(hit)break;
  if(room_script_sleep(s,1,pc))return;
 }
 if(room_wait_event_start_ok_002c3e88(s,pc))return;
 gh_at_native_unit unit;
 if(gh_scene_at_find_id_002c3118(&s->scene_at,0,&unit)){*pc=0x2c3118;return;}
 if(!unit.bytes)return;
 const uint8_t *p=unit.bytes;
 if(unit.size!=0x9c||p[0x35]!=1||p[0x79]!=1||p[0x5e]||p[0x7a]||
    u32(p+0x70)||u32(p+0x74)){*pc=0x2c28b0;return;}
 if(room_jump_locked_002c2078(s->b.work))return;
 gh_bundle room;gh_bundle_entry jump;
 if(gh_game_room_pack_bundle(&s->room_pack,&room)||gh_bundle_find(&room,"JMP",0,&jump)){
  *pc=0x31ccf0;return;
 }
 if(!s->b.begin_indexed_jump||s->b.begin_indexed_jump(s->b.event_room_context,&jump,p[0x79],p[0x5e],2,pc)){
  if(!*pc)*pc=0x2004c8;
 }
}

static int room_r508_leaf(gh_game_services *s,unsigned side,gh_om_object **out,uint32_t *pc)
{
 if(room_r206_find(s,side?"DRWBRD2":"DRWBRD01",0x41b,out,pc))return 1;
 if(!*out||(*out)->handle!=u32((uint8_t*)s->r508_work.pointer+side*4)){
  *pc=0x14fd98;return 1;
 }
 return 0;
}

/* 3A0. Check the first leaf every frame, then close its partner and
 * wait for the first to stop moving before releasing the blocking mesh. */
static void room_r508_bridge(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t *pc=&s->r508_frontier;
 if(arg!=-1||!s->r508_work.pointer){*pc=0x3a0;return;}
 gh_om_object *leaf;
 for(;;){
  if(room_r508_leaf(s,0,&leaf,pc))return;
  if(leaf->view.bytes[0x600]==1)break;
  if(room_script_sleep(s,1,pc))return;
 }
 uint8_t *flags=s->room_state.active+4;
 w32(flags,u32(flags)|0x80000000u);
 if(room_r508_leaf(s,1,&leaf,pc))return;
 uint8_t *p=leaf->view.bytes;
 if(p[0x601]==1){p[0x600]=1;w32(p+0x2f4,2);}
 for(;;){
  if(room_r508_leaf(s,0,&leaf,pc))return;
  if(!leaf->view.bytes[0x600])break;
  if(room_script_sleep(s,1,pc))return;
 }
 (void)room_r100_collision(s,"MOV_BRD1",0,pc);
}

static gh_scene_status room_r508_init(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x508||s->module.init_offset!=0x1a0||
    !s->b.work||s->b.work->room!=0x508||!s->b.assets||!s->b.assets->heap||
    !s->room_state.active||s->room_state.size<8)return GH_SCENE_ARGUMENT;
 *pc=0;
 if(!s->r508_work.pointer){
  if(gh_heap_allocate(s->b.assets->heap,8,16,&s->r508_work)){*pc=0x30f550;return GH_SCENE_CALLEE;}
  memset(s->r508_work.pointer,0,8);
 }
 if(!s->r508_stage){
  if(room_schedule_minus_one(s,room_r508_ship,pc))return GH_SCENE_CALLEE;
  s->r508_stage=1;
 }
 if(s->r508_stage==1){
  gh_om_object *leaf[2]={0};
  for(unsigned i=0;i<2;i++){
   if(room_r206_find(s,i?"DRWBRD2":"DRWBRD01",0x41b,leaf+i,pc))return GH_SCENE_CALLEE;
   w32((uint8_t*)s->r508_work.pointer+4*i,leaf[i]?leaf[i]->handle:0);
  }
  if(leaf[0]&&leaf[1]){
   if(!(u32(s->room_state.active+4)&0x80000000u)){
    if(room_schedule_minus_one(s,room_r508_bridge,pc))return GH_SCENE_CALLEE;
   }else{
    for(unsigned i=0;i<2;i++){
     if(gh_ol1b_close_fix_0017b718(leaf[i],pc))return GH_SCENE_CALLEE;
    }
    if(room_r100_collision(s,"MOV_BRD1",0,pc))return GH_SCENE_CALLEE;
   }
  }
  s->r508_stage=2;
 }
 return GH_SCENE_OK;
}

static gh_scene_status room_r508_move(void *context,uint32_t *pc)
{
 const gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x508||s->module.move_offset!=0x1e0||
    s->r508_stage!=2||!s->r508_work.pointer||!s->b.work||s->b.work->room!=0x508)return GH_SCENE_ARGUMENT;
 *pc=0;return GH_SCENE_OK;
}

/* R507 REL 328 / 5C8 / 870 share the three one-shot work bytes.
 * The first two sequences cut between the actors. The third spawns both
 * first and keeps the camera on the pair, in reversed approach order. */
static int room_r507_trigger(gh_game_services *s,int32_t arg,uint8_t id,uint32_t *pc)
{
 const uint8_t *work=s->r507_work.pointer;
 if(arg!=-1||!work){*pc=0x200;return 1;}
 for(;;){
  int hit;
  if(room_script_area_hit(s,id,&hit,pc))return 1;
  if(hit&&(id>=4||!(work[0]|work[1]|work[2])))return 0;
  if(room_script_sleep(s,1,pc))return 1;
 }
}
static int room_script_spawn_stamp(gh_game_services *s,uint8_t stamp,uint32_t *pc)
{
 gh_enemy_ems_set_call call={0};
 gh_game_title_player *actor=NULL;
 /* The constructor can Sleep while DAT/SE jobs are pending. Its current
  * callee address is local progress, published only on a returned error. */
 uint32_t call_frontier=0;
 if(!gh_enemy_ems_set_002952d0(s->enemies,&call,stamp,&actor,&call_frontier))return 0;
 *pc=call_frontier?call_frontier:0x2952d0;
 return 1;
}
static int room_script_wait_camera(gh_game_services *s,uint32_t *pc)
{
 for(;;){
  int ended;
  if(room_r100_camera_ended(s,&ended,pc))return 1;
  if(ended)return 0;
  if(room_script_sleep(s,1,pc))return 1;
 }
}
static int room_script_enemy_goto(gh_game_services *s,uint8_t stamp,const float *pos,uint32_t *pc)
{
 const uint32_t mode=pos?4:2;
 if(!pos)pos=(const float *)s->title_player.view.alias_f0;
 if(!pos){*pc=0x295f80;return 1;}
 return gh_enemy_ems_set_stamp_goto_timed_00295f80(s->enemies,s->b.init,stamp,pos,mode,0,0x497423fe,pc)!=0;
}
static void room_r507_ambush(gh_game_services *s,int32_t arg,unsigned i)
{
 static const struct {
  uint8_t area,stamp;
  const char *camera[2];
  float target[2][3];
 } cue[]={
  {0,0,{"A01","A00"},{{-20.6f,.06f,-3.68f},{-12.99f,.06f,-10.45f}}},
  {2,10,{"A03","A02"},{{-52.34f,.07f,-37.98f},{-60.08f,.07f,-33.24f}}},
  {3,2,{"A04",NULL},{{-9.42f,.07f,-17.21f},{-11.23f,.07f,-17.21f}}}
 };
 uint32_t *pc=&s->r507_frontier;
 gh_soft_event_start start={0};gh_soft_event_end end={0};
 if(room_r507_trigger(s,arg,cue[i].area,pc)||room_wait_event_start_ok_002c3e88(s,pc)||
    room_r100_start_soft(s,&start,0,pc))return;
 const uint8_t first=cue[i].stamp;
 if(i<2){
  if(room_r100_program_se(s,0x32,pc))return;
  for(unsigned n=0;n<2;n++){
   gh_room_camera_start camera={0};
   const uint8_t stamp=(uint8_t)(first+n);
   if(room_script_spawn_stamp(s,stamp,pc)||room_script_enemy_goto(s,stamp,cue[i].target[n],pc)||
      room_r100_set_camera(s,&camera,cue[i].camera[n],pc)||room_script_wait_camera(s,pc))return;
   if(!n&&gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies,s->b.init,stamp,1,pc))return;
  }
 }else{
  gh_room_camera_start camera={0};
  if(room_script_spawn_stamp(s,2,pc)||room_script_spawn_stamp(s,3,pc)||
     room_script_enemy_goto(s,3,cue[i].target[0],pc)||room_r100_set_camera(s,&camera,cue[i].camera[0],pc)||
     room_script_sleep(s,10,pc)||room_script_enemy_goto(s,2,cue[i].target[1],pc)||
     room_script_wait_camera(s,pc)||room_script_sleep(s,40,pc))return;
 }
 if(room_script_enemy_goto(s,first+(i==2),NULL,pc)||room_script_enemy_goto(s,first+(i!=2),NULL,pc)||
    room_r100_end_live_soft(s,&end,pc))return;
 ((uint8_t*)s->r507_work.pointer)[i]=1;
 while(i<2){
  int dead;
  if(room_script_sleep(s,1,pc)||room_enemy_stamp_dead(s,first,&dead,pc))return;
  if(!dead)continue;
  if(room_enemy_stamp_dead(s,first+1,&dead,pc)||dead)return;
 }
}
static void room_r507_first(void *p,int32_t a){room_r507_ambush(p,a,0);}
static void room_r507_second(void *p,int32_t a){room_r507_ambush(p,a,1);}
static void room_r507_third(void *p,int32_t a){room_r507_ambush(p,a,2);}
static void room_r507_chase(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t *pc=&s->r507_frontier;
 if(room_r507_trigger(s,arg,5,pc)||room_script_enemy_goto(s,6,NULL,pc))return;
 (void)room_script_enemy_goto(s,8,NULL,pc);
}
static void room_r507_reinforcements(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t *pc=&s->r507_frontier;
 if(room_r507_trigger(s,arg,4,pc))return;
 for(uint8_t stamp=12;stamp<=14;stamp++)if(room_script_spawn_stamp(s,stamp,pc))return;
}
static void room_r507_wind(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t *pc=&s->r507_frontier;
 if(arg!=-1){*pc=0xcf0;return;}
 do{
  if(gh_r507_move_wind_00000cf0(&s->r507_wind,s->b.work,s->r507_work.pointer,0x190,
     &s->om_factory,&s->b.init->random,s->b.motion_ik_globals,room_r100_om_view,s,pc)){
   if(!*pc)*pc=0xcf0;
   return;
  }
 }while(!room_script_sleep(s,1,pc));
}
static gh_scene_status room_r507_init(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x507||s->module.init_offset!=0x1a0||
    !s->b.work||s->b.work->room!=0x507||!s->b.init||!s->b.assets||!s->b.assets->heap||
    !s->room_state.active||s->room_state.size<8)return GH_SCENE_ARGUMENT;
 *pc=0;
 if(!s->r507_work.pointer){
  if(gh_heap_allocate(s->b.assets->heap,0x190,16,&s->r507_work)){*pc=0x30f550;return GH_SCENE_CALLEE;}
  uint8_t *work=s->r507_work.pointer;
  memset(work,0,0x190);
  for(unsigned i=0;i<8;i++){
   w32(work+0x1c+i*0x30,0x3f800000u);
   w32(work+0x2c+i*0x30,0x3f800000u);
  }
  s->r507_stage=1;
 }
 static const gh_native_task_entry tasks[]={room_r507_first,room_r507_second,room_r507_third,
  room_r507_chase,room_r507_reinforcements,room_r507_wind};
 while(s->r507_stage<=sizeof(tasks)/sizeof(*tasks)){
  if(room_schedule_minus_one(s,tasks[s->r507_stage-1],pc))return GH_SCENE_CALLEE;
  ++s->r507_stage;
 }
 return GH_SCENE_OK;
}
static gh_scene_status room_r507_move(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x507||s->module.move_offset!=0x1d8||
    s->r507_stage!=7||!s->r507_work.pointer||!s->b.work||s->b.work->room!=0x507)return GH_SCENE_ARGUMENT;
 /* REL AC0 walks living enemies. Its only consumer is the empty debug print at 12E8. */
 uint32_t live;
 if(room_live_enemy_count(s,&live)){*pc=0xac0;return GH_SCENE_CALLEE;}
 *pc=0;return GH_SCENE_OK;
}

static int room_script_wait_area(gh_game_services *s,uint8_t id,uint32_t *pc)
{
 for(;;){
  int hit;
  if(room_script_area_hit(s,id,&hit,pc))return 1;
  if(hit)return 0;
  if(room_script_sleep(s,1,pc))return 1;
 }
}

static int room_script_full_checkpoint(gh_game_services *s,const uint32_t position[3],
 const uint32_t angles[3],uint32_t *pc)
{
 if(!s->b.stage||!s->b.sound_control){*pc=0x2c05b0;return 1;}
 const gh_checkpoint_bindings b={s->b.work,s->b.save,&s->prepare,s->b.init,
  &s->title_player.view,s->b.stage->work_area,sizeof(s->b.stage->work_area)};
 if(!gh_game_checkpoint_full_pose_002c05b0(&s->checkpoint,&b,s->door.backup,
    s->b.sound_control->output_mode,position,angles))return 0;
 *pc=s->checkpoint.frontier?s->checkpoint.frontier:0x2c05b0;return 1;
}

/* R509 REL 570. Unlike most room checkpoints this asks for both the
 * full door/time snapshot and a separate, explicitly placed retry pose. */
static void room_r509_checkpoint(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t *pc=&s->side_encounter_frontier;
 if(arg!=-1||!s->side_encounter_work.pointer){*pc=0x570;return;}
 if(room_script_wait_area(s,10,pc))return;
 uint8_t *flags=s->room_state.active+4;
 w32(flags,u32(flags)|0x80000000u);
 const uint32_t position[]={0x40070a3d,0x409c28f6,0x42833333},angles[]={0,0,0};
 (void)room_script_full_checkpoint(s,position,angles,pc);
}

/* REL B90 copies RelOM01..27 from the previous ship deck. 2BED60
 * selects R501's persistent table and then restores the current handle. */
/* Ship decks and the two final arenas share the same object-break
 * transfer. 2BEBC8 selects the source temporarily, then we restore the
 * destination page before the first mark. */
static gh_scene_status room_transfer_preinit(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||!s->b.work||s->b.work->room!=s->module.room||
    (s->module.room!=0x503&&s->module.room!=0x801)||
    !s->room_state.active||s->room_state.size<0x1610)return GH_SCENE_ARGUMENT;
 *pc=0;
 const int arena=s->module.room==0x801;
 const uint16_t from=arena?0x806:0x501;
 if(arena&&(!s->b.math_globals||!s->b.math_globals->initialized))return GH_SCENE_ARGUMENT;
 gh_room_state source;
 if(gh_room_state_select_002bebc8(&s->prepare,from,s->b.work->flags,&source)){
  *pc=0x2bebc8;return GH_SCENE_CALLEE;
 }
 w32(s->prepare.fields,s->room_state.native_handle);
 /* R801 REL 700 names a1..a6. R503 names RelOM01..RelOM27. */
 for(unsigned i=1;i<=(arena?6u:27u);i++){
  const uint64_t key=arena?(UINT64_C(0x61)|((uint64_t)('0'+i)<<8)):
   (UINT64_C(0x4d4f6c6552)|((uint64_t)('0'+i/10)<<40)|((uint64_t)('0'+i%10)<<48));
  int used;
  if(gh_om_room_slot_used_002bed08(&source,key,&used)){*pc=0x2bed08;return GH_SCENE_CALLEE;}
  if(used&&gh_room_state_mark_object_broken_002becb0(&s->room_state,key)){*pc=0x2becb0;return GH_SCENE_CALLEE;}
 }
 float m[16];
 if(arena)memcpy(m,s->b.math_globals->identity,sizeof(m));
 else{
  const uint32_t position[]={0xc18dd70a,0,0xc2b63333},rotation[]={0,0x3f060a92,0};
  float p[3],e[3];const float scale[]={1,1,1};
  memcpy(p,position,sizeof(p));memcpy(e,rotation,sizeof(e));
  if(gh_actor_matrix_compose_00147a48(p,e,scale,0,m,GH_STATIC_BINARY32_REFERENCE,pc))return GH_SCENE_CALLEE;
 }
 if(gh_core_save_translate_items_001fb4d8(s->b.save,s->module.room,from,m,pc)){
  if(!*pc)*pc=0x1fb4d8;
  return GH_SCENE_CALLEE;
 }
 return GH_SCENE_OK;
}

static void room_r503_escape(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t *pc=&s->r503_frontier;
 if(arg!=-1||!s->b.save.bytes||s->b.save.size<0x18){*pc=0x3b0;return;}
 if(u32(s->b.save.bytes+0x14)&0x20000000u)return;
 if(room_script_spawn_stamp(s,22,pc))return;
 gh_game_title_player *actor=NULL;
 if(gh_enemy_manager_get_00290868(s->b.init,22,&actor)){*pc=0x295978;return;}
 if(!actor)return;
 if(!actor->view.bytes||actor->view.size<0x564){*pc=0x295e38;return;}
 w32(actor->view.bytes+0x560,0x3d0);
 const float escape[]={-26.3f,1.07f,-82.0f,1.0f};
 if(gh_enemy2a2_set_escape_position_00289038(actor,escape)){*pc=0x289038;return;}
 w32(actor->view.bytes+0x15b0,u32(actor->view.bytes+0x15b0)|8);
}

static void room_r503_checkpoint(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t *pc=&s->r503_frontier;
 if(arg!=-1){*pc=0xa80;return;}
 if(room_script_wait_area(s,11,pc))return;
 uint8_t *flags=s->room_state.active+4;
 w32(flags,u32(flags)|0x20000000u);
 const uint32_t pos[]={0xc2556666,0x40e6b852,0xc1f08f5c},rot[]={0,0x3fef0a51,0};
 (void)room_script_full_checkpoint(s,pos,rot,pc);
}

static void room_r503_wave(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t *pc=&s->r503_frontier;
 if(arg!=-1||!s->b.save.bytes||s->b.save.size<0x70){*pc=0x468;return;}
 uint8_t *flags=s->room_state.active+4;
 if(u32(flags)&0x40000000u)return;
 for(;;){
  if(room_script_wait_area(s,2,pc))return;
  if((int32_t)u32(s->b.save.bytes+0x6c)>0)break;
  if(room_script_sleep(s,1,pc))return;
 }
 gh_soft_event_start start={0};gh_soft_event_end end={0};gh_room_camera_start camera={0};
 if(room_wait_event_start_ok_002c3e88(s,pc)||room_r100_start_soft(s,&start,0,pc)||
    room_r100_set_camera(s,&camera,"A00",pc)||room_r100_program_se(s,0x32,pc))return;
 for(uint8_t i=3;i<=5;i++)if(room_script_spawn_stamp(s,i,pc))return;
 /* The fourth, third and fifth stamps move in this order. */
 static const struct {uint8_t stamp,delay;uint32_t pose[3];} wave[]={
  {4,5,{0xc204cccd,0x3ffc28f6,0xc17ee148}},
  {3,12,{0xc1e5999a,0x3ffc28f6,0xc1b1c28f}},
  {5,12,{0xc1b70a3d,0x3ffc28f6,0xc199851f}}
 };
 for(unsigned i=0;i<3;i++){
  const uint8_t stamp=wave[i].stamp;
  float p[3];memcpy(p,wave[i].pose,sizeof(p));
  if(room_script_sleep(s,wave[i].delay,pc))return;
  if(gh_enemy_set_data_position_00295380(&s->room_state,stamp,p)){*pc=0x295380;return;}
  if(gh_enemy_set_data_flags_00295498(&s->room_state,stamp,0)){*pc=0x295498;return;}
  if(gh_enemy_ems_set_stamp_keep_00296070(s->enemies,s->b.init,stamp,p,pc)||room_script_enemy_goto(s,stamp,p,pc))return;
 }
 if(room_script_wait_camera(s,pc)||room_r100_end_live_soft(s,&end,pc))return;
 w32(flags,u32(flags)|0x40000000u);
 for(unsigned i=3;i<=5;i++)if(gh_enemy_set_data_appearance_00295458(&s->room_state,i,0)){
  *pc=0x295458;return;
 }
}

static void room_r503_chase(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t *pc=&s->r503_frontier;
 if(arg!=-1){*pc=0x920;return;}
 if(room_script_wait_area(s,6,pc)||room_script_enemy_goto(s,0,NULL,pc)||room_script_enemy_goto(s,1,NULL,pc))return;
 const float keep[2][3]={{-22.75f,1.87f,-57.19f},{-21.78f,1.87f,-58.29f}};
 for(uint8_t i=0;i<2;i++)if(gh_enemy_ems_set_stamp_keep_00296070(s->enemies,s->b.init,i,keep[i],pc))return;
}

static gh_scene_status room_r503_init(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x503||s->module.init_offset!=0x248||
    !s->b.work||s->b.work->room!=0x503||!s->b.init||!s->b.assets||!s->b.assets->heap||
    !s->room_state.active||s->room_state.size<8)return GH_SCENE_ARGUMENT;
 *pc=0;
 if(!s->r503_work.pointer&&gh_heap_allocate(s->b.assets->heap,1,16,&s->r503_work)){
  *pc=0x30f550;return GH_SCENE_CALLEE;
 }
 const uint32_t flags=u32(s->room_state.active+4);
 static const gh_native_task_entry tasks[]={room_r503_escape,room_r503_checkpoint,room_r503_wave};
 while(s->r503_stage<3){
  if((s->r503_stage!=1||!(flags&0x20000000u))&&room_schedule_minus_one(s,tasks[s->r503_stage],pc))
   return GH_SCENE_CALLEE;
  ++s->r503_stage;
 }
 if(s->r503_stage==3){
  int applied;gh_at_native_unit jump;
  if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,1,&jump)||gh_scene_at_set_enabled(&s->scene_at,jump,0,&applied)){
   *pc=0x2c29f8;return GH_SCENE_CALLEE;
  }
  if(!(flags&0x80000000u)&&(gh_scene_at_get_jump_002c2ae0(&s->scene_at,2,&jump)||
     gh_scene_at_set_jump_info_002c2750(&s->scene_at,jump,0xff,0x828,0,0))){
   *pc=0x2c2750;return GH_SCENE_CALLEE;
  }
  s->r503_stage=4;
 }
 if(s->r503_stage==4){
  if(room_schedule_minus_one(s,room_r503_chase,pc))return GH_SCENE_CALLEE;
  s->r503_stage=5;
 }
 return GH_SCENE_OK;
}
static gh_scene_status room_r503_move(void *context,uint32_t *pc)
{
 const gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x503||s->module.move_offset!=0x280||
    s->r503_stage!=5||!s->r503_work.pointer||!s->b.work||s->b.work->room!=0x503)return GH_SCENE_ARGUMENT;
 *pc=0;return GH_SCENE_OK;
}

/* REL 2F0. Only check the save bit at entry, before the first sleep. */
static void room_r509_ambush(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t *pc=&s->side_encounter_frontier;
 if(arg!=-1||!s->side_encounter_work.pointer){*pc=0x2f0;return;}
 if(!(u32(s->room_state.active+4)&0x80000000u)){
  gh_soft_event_start start={0};gh_soft_event_end end={0};gh_room_camera_start camera={0};
  if(room_script_wait_area(s,12,pc)||room_wait_event_start_ok_002c3e88(s,pc)||
     room_r100_start_soft(s,&start,0,pc)||
     gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies,s->b.init,11,0,pc)||
     gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies,s->b.init,14,0,pc)||
     room_r100_set_camera(s,&camera,"A01",pc)||room_script_wait_camera(s,pc)||
     room_r100_end_live_soft(s,&end,pc))return;
 }
 static const struct {uint8_t area,stamp;float target[3];} orders[]={
  {7,12,{-9.6f,4.86f,56.5f}},{0,13,{-9.6f,4.86f,54.5f}},{8,17,{-25.3f,4.86f,55.5f}}
 };
 for(unsigned i=0;i<sizeof(orders)/sizeof(*orders);i++){
  if(orders[i].area&&room_script_wait_area(s,orders[i].area,pc))return;
  if(gh_enemy_ems_set_stamp_goto_timed_00295f80(s->enemies,s->b.init,orders[i].stamp,
     orders[i].target,0,0,0x497423fe,pc))return;
 }
}

static int room_script_release_stamp(gh_game_services *s,uint8_t stamp,uint32_t *pc)
{
 gh_game_title_player *actor=NULL;
 if(gh_enemy_manager_get_00290868(s->b.init,stamp,&actor)){*pc=0x295978;return 1;}
 if(!actor)return 0;
 uint32_t handle;int removed;
 if(gh_enemy_ems_handle_for_actor(s->enemies,actor,&handle)||!handle){*pc=0x295b38;return 1;}
 /* The R604 boss entry and R606 reentry release earlier placements. The manager
  * still checks the live owner against the authored placement. */
 if ((s->b.work->room == 0x604 && s->r604_stage == 12 && stamp >= 1 && stamp <= 3) ||
     (s->b.work->room == 0x606 && s->r606_stage == 1 && stamp < 14))
   s->enemy_removal.r200_release_all = 1;
 if(gh_enemy_ems_remove_00290770(s->enemies,&s->enemy_removal,handle,s->b.voices,&removed,pc)){
  if(!*pc)*pc=0x290770;
  return 1;
 }
 s->enemy_removal=(gh_enemy_manager_remove){0};
 return 0;
}

/* R504 REL 258. The spectator (1) is released before activating the
 * boss (0). REL 4A0 counts only non-dead 200..29F actors. */
static void room_r504_boss(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t *pc=&s->side_encounter_frontier;
 if(arg!=-1||!s->side_encounter_work.pointer){*pc=0x258;return;}
 uint8_t *flags=s->room_state.active+4;
 if(!(u32(flags)&0x80000000u)){
  if(room_script_wait_area(s,0,pc)||room_wait_event_start_ok_002c3e88(s,pc))return;
  if(!(u32((const uint8_t*)s->b.work+0x590)&0x200000u)&&room_play_event_wait(s,0x21,pc))return;
  w32(flags,u32(flags)|0x80000000u);
 }
 const uint32_t position[]={0x3ca3d70a,0x3fcb851f,0xc1107ae1},angles[]={0,0x403cc65a,0};
 if(!s->b.stage||!s->b.sound_control){*pc=0x2c05b0;return;}
 if(room_checkpoint_pose(s,position,angles,pc))return;
 s->b.sound_control->bgm_state_13c=1;
 if(room_script_release_stamp(s,1,pc)||room_script_spawn_stamp(s,0,pc))return;
 for(;;){
  uint32_t live;
  if(room_live_enemy_count(s,&live)){*pc=0x4a0;return;}
  if(!live)break;
  if(room_script_sleep(s,1,pc))return;
 }
 if(room_wait_event_start_ok_002c3e88(s,pc)||room_script_sleep(s,30,pc)||
    room_play_event_wait(s,0x22,pc))return;
 const float zero[3]={0};
 if(room_event_begin_jump(s,0x21,zero,0,0,0,1,pc)&&!*pc)*pc=0x2c4548;
}

static gh_scene_status room_r602_exit(void *context,uint32_t *pc)
{
 const gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x602||
    s->module.end_offset!=0x228||s->side_encounter_stage!=3)return GH_SCENE_ARGUMENT;
 *pc=0;return GH_SCENE_OK;
}

/* R602 REL 230. The checkpoint suppresses only the intro. Scroll hiding,
 * the live stamp-0 wait and EV26 still run on a retry. */
static void room_r602_boss(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t *pc=&s->side_encounter_frontier;
 if(arg!=-1||!s->side_encounter_work.pointer){*pc=0x230;return;}
 uint8_t *flags=s->room_state.active+4;
 if(!(u32(flags)&0x80000000u)){
  if(room_wait_event_start_ok_002c3e88(s,pc)||room_play_event_wait(s,0x25,pc))return;
  w32(flags,u32(flags)|0x80000000u);
  if(room_r100_checkpoint(s,pc)){if(!*pc)*pc=0x2c05b0;return;}
 }
 if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,1,0,pc)){
  if(!*pc)*pc=0x2db2b0;return;
 }
 for(;;){
  int dead;
  if(room_enemy_stamp_dead(s,0,&dead,pc))return;
  if(dead==1)break;
  if(room_script_sleep(s,1,pc))return;
 }
 if(room_play_event_wait(s,0x26,pc))return;
 const float zero[3]={0};
 if(room_event_begin_jump(s,0x21,zero,0,0,0,1,pc)&&!*pc)*pc=0x2c4548;
}

/* R700 native REL. RoomSave.free[] remains canonical; the one-byte room
 * allocation has no host gameplay fields. Stage/cursors retain completed calls. */
static int room_r700_scroll(gh_game_services *s,const char *name,gh_title_player_view *out,uint32_t *pc)
{
 uint64_t key=0;for(unsigned i=0;i<8&&name[i];i++)key|=(uint64_t)(uint8_t)name[i]<<(i*8);
 uint32_t handle=0;*out=(gh_title_player_view){0};
 if(gh_scene_search_scroll_002c5420(&s->pools,&s->meshes,key,&handle)){*pc=0x2c5420;return 1;}
 if(handle){const gh_scene_mesh_object *object;
  if(gh_scene_meshes_registered_root(&s->meshes,handle,&object,out)){*pc=0x2c5420;return 1;}}
 return 0;
}
static int room_r700_tower(gh_game_services *s,unsigned i,uint32_t *pc)
{
 static const char *const names[]={"k00","k01","k02","k03","k04"};gh_om_object *o=NULL;
 if(i>=5){*pc=0x14fd98;return 1;}
 if(room_r206_find(s,names[i],0x40e,&o,pc))return 1;
 return o&&gh_ol0e_set_fake_00173820(o,1,pc);
}
static int room_r700_count(gh_game_services *s,unsigned *count,uint32_t *pc)
{
 const gh_game_init_state *m=s->b.init;*count=0;
 if(!m->enemy_top){if(u32(m->enemies+0x500)){*pc=0x2030;return 1;}return 0;}
 unsigned index=0;while(index<64&&m->enemy_top!=m->enemies+index*20)index++;
 uint64_t visited=0;
 while(index!=UINT8_MAX){
  if(index>=64||(visited&(UINT64_C(1)<<index))){*pc=0x2030;return 1;}visited|=UINT64_C(1)<<index;
  const gh_game_title_player *actor=m->enemy_actors[index];index=m->enemy_next[index];
  if(!actor)continue;
  if(!actor->view.bytes||actor->view.size<0x568){*pc=0x2030;return 1;}
  int dead;if(gh_r100_enemy_dead_0028fb38(&s->room_state,actor,&dead)){*pc=0x28fb38;return 1;}
  if(dead!=1&&(u32(actor->view.bytes+0x564)==0x226||u32(actor->view.bytes+0x564)==0x20f))(*count)++;
 }
 return 0;
}
/* RELA10, through the real delayed reinforcement call. */
static void room_r700_reinforce_body(gh_game_services *s,int32_t arg,uint32_t *pc)
{
 uint8_t *free=s->room_state.active+0x1610;
 if(arg!=-1||!s->r700_work.pointer){*pc=0xa10;return;}
 if(u32(free+28))return;w32(free+28,1);w32(free+24,0);
 unsigned state=0;int timer=0;
 while(u32(free+16)<20){
  const uint8_t *work=(const uint8_t*)s->b.work;
  if((u32(work+0x5e4)&0x20000000u)||(u32(work+0x5ec)&0x80000000u))break;
  unsigned count;if(room_r700_count(s,&count,pc))return;
  if(count>=2)state=0;
  if(!state){if(count<2){timer=750;state=1;}}
  else if(state==1){const int before=timer--;if(before<0){timer=0;state=2;}}
  else { /* RELB60 chooses the nearest of the32 real32D0 points, then
          * 1ED8 consumes MT/setPos/SetEm/StartAction. Keep that real frontier. */
   *pc=0x1ed8;return;
  }
  if(room_script_sleep(s,1,pc))return;
 }
 w32(free+28,0);
}
static void room_r700_reinforce(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t pc=0;room_r700_reinforce_body(s,arg,&pc);
 if(pc&&!s->r700_frontier)s->r700_frontier=pc;
}
static void room_r700_boss_intro_body(gh_game_services *s,int32_t arg,uint32_t *pc)
{

 if(arg!=-1||!s->r700_work.pointer){*pc=0xf28;return;}
 if(u32(s->room_state.active+4)&0x10000000u){*pc=0x22f8;return;}
 if(!(u32((const uint8_t*)s->b.work+0x5ec)&0x10000000u)){
  if(room_wait_event_start_ok_002c3e88(s,pc)||room_play_event_wait(s,0x7b,pc))return;
 }else {
  static const char *const names[]={"k00","k01","k02","k03","k04"};
  const unsigned selected=s->room_state.active[0x161c];gh_om_object *o=NULL;
  if(selected>=5){*pc=0x1050;return;}
  if(room_r206_find(s,names[selected],0x40e,&o,pc))return;
  if(o&&gh_om_retire_mark_00312708(&s->om_factory,o->handle,s->b.voices,pc))return;
  uint8_t *f=(uint8_t*)s->b.work+0x5ec;w32(f,u32(f)|0xc0000000u);
  *pc=0x1b50;return;
 }
 gh_soft_event_start start={0};
 if(room_r100_start_soft(s,&start,0,pc)||room_soft_end_player(s,&s->title_player.view,pc))return;
 *pc=0x1150;
}
static void room_r700_boss_intro(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t pc=0;room_r700_boss_intro_body(s,arg,&pc);
 if(pc&&!s->r700_frontier)s->r700_frontier=pc;
}
/* RELC68 watches only the two randomly selected real towers, not every OM. */
static void room_r700_towers_body(gh_game_services *s,int32_t arg,uint32_t *pc)
{
 uint8_t *free=s->room_state.active+0x1610;
 if(arg!=-1||!s->r700_work.pointer){*pc=0xc68;return;}
 if(u32(free+32))return;w32(free+32,1);
 const unsigned selected[2]={u32(free),u32(free+4)};
 if(selected[0]>=5||selected[1]>=5){*pc=0xd90;return;}
 static const char *const names[]={"k00","k01","k02","k03","k04"};
 const gh_r100_roof_bindings b={.room=&s->room_state,.pools=&s->pools,.object_view=room_r100_om_view,.context=s};
 for(;;){
  uint32_t mask=u32(free+8);const uint8_t *work=(const uint8_t*)s->b.work;
  if((u32(work+0x5e4)&0x20000000u)||(u32(work+0x5ec)&0x40000000u))break;
  for(unsigned i=0;i<2;i++){int broken;
   if(gh_r100_roof_is_broken_002c5168(&b,names[selected[i]],&broken,pc))return;
   const uint32_t bit=0x80000000u>>selected[i];
   if(broken&&!(mask&bit)){
    mask|=bit;w32(free+12,selected[i]);uint8_t *saved=s->room_state.active+4;
    if(!(u32(saved)&0x40000000u)){
     w32(saved,u32(saved)|0x40000000u);
     if(room_script_sleep(s,45,pc)||room_schedule_minus_one(s,room_r700_boss_intro,pc))return;
    }else{
     if(room_script_sleep(s,45,pc))return;
     if(u32(saved)&0x10000000u){*pc=0x1378;return;}
     mask&=~bit;
    }
   }
  }
  w32(free+8,mask);if(room_script_sleep(s,1,pc))return;
 }
 w32(free+32,0);
}
static void room_r700_towers(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t pc=0;room_r700_towers_body(s,arg,&pc);
 if(pc&&!s->r700_frontier)s->r700_frontier=pc;
}
static void room_r700_area_task_body(gh_game_services *s,int32_t rel,uint32_t *pc)
{

 if(rel==0x20d8){static const uint8_t stamps[]={5,7,8};
  for(unsigned i=0;i<3;i++)if(room_script_spawn_stamp(s,stamps[i],pc)||
    gh_enemy_ems_start_stamp_action_00295ce8(s->enemies,s->b.init,stamps[i],pc))return;
  (void)room_set_area_enabled(s,9,0,pc);return;
 }
 if(rel==0x2470){if(room_wait_event_start_ok_002c3e88(s,pc))return;*pc=0x2c40c8;return;}
 if(rel!=0x24c0){*pc=(uint32_t)rel;return;}
 gh_at_native_unit at;float pos[3]={0};
 if(gh_scene_at_find_id_002c3118(&s->scene_at,13,&at)||gh_scene_at_center_002c0e78(at,pos)){
  *pc=0x2c0e78;return;}
 const gh_title_player_view *player=&s->title_player.view;
 if(!s->title_player.ready||!player->bytes||player->size<GH_TITLE_PLAYER_BYTES||!player->alias_f0){*pc=0x24ec;return;}
 w32(player->bytes+0x54c,0x42b40000);s->b.init->enemies[0x5b5]=1;memcpy(player->alias_f0,pos,12);
 if(s->work5f8){gh_title_player_view *jacket=&s->work5f8->object.view;
  if(!jacket->bytes||jacket->size<0x2f4){*pc=0x2530;return;}w32(jacket->bytes+0x2f0,u32(jacket->bytes+0x2f0)|2u);}
 gh_soft_event_start start={0};if(room_r100_start_soft(s,&start,0,pc)||room_r100_program_se(s,0x101,pc))return;
 *pc=0x306528; /* REL259C SetEffect(1,6,NULL,NULL,-1,-1). */
}
static void room_r700_area_task(void *context,int32_t rel)
{
 gh_game_services *s=context;uint32_t pc=0;room_r700_area_task_body(s,rel,&pc);
 if(pc&&!s->r700_frontier)s->r700_frontier=pc;
}
static gh_scene_status room_r700_init(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x700||s->module.init_offset!=0x1a0||
    !s->b.work||s->b.work->room!=0x700||!s->b.assets||!s->b.assets->heap||!s->b.init||
    !s->room_state.active||s->room_state.size<0x1634)return GH_SCENE_ARGUMENT;
 *pc=0;
 if(!s->r700_work.pointer){if(gh_heap_allocate(s->b.assets->heap,1,16,&s->r700_work)){*pc=0x30f550;return GH_SCENE_CALLEE;}s->r700_stage=1;}
 static const char *const light[]={"light1","light2","light3","light4"};
 while(s->r700_stage<=4){gh_title_player_view v;
  if(room_r700_scroll(s,light[s->r700_stage-1],&v,pc))return GH_SCENE_CALLEE;
  if(v.bytes)w32(v.bytes+0x250,u32(v.bytes+0x250)|0x10000u);s->r700_stage++;
 }
 uint8_t *free=s->room_state.active+0x1610;const uint32_t flags=u32(s->room_state.active+4);
 if(s->r700_stage==5){w32(free+28,0);w32(free+32,0);s->r700_stage++;}
 if(s->r700_stage==6){
  gh_id_error e=gh_game_cockpit_load_middle_boss_0013f330(s->cockpit,s->b.id,s->b.assets->dvd,s->b.assets->heap);
  if(e){*pc=s->cockpit?gh_game_cockpit_frontier(s->cockpit):0;if(!*pc)*pc=0x13f330;return GH_SCENE_CALLEE;}s->r700_stage++;
 }
 static const room_area_callback callbacks[]={{9,0x20d8,0},{13,0x24c0,0},{14,0x2470,0}};
 while(s->r700_stage<=9){uint8_t cursor=1;gh_scene_status e=bind_room_area_callbacks(s,callbacks+(s->r700_stage-7),1,&cursor,pc);if(e)return e;s->r700_stage++;}
 if(s->r700_stage==10){if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,100,0,pc))return GH_SCENE_CALLEE;s->r700_stage++;}
 if(s->r700_stage==11){if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,1,1,pc))return GH_SCENE_CALLEE;s->r700_stage++;}
 if(s->r700_stage==12){if(room_r206_set_layer(s,1,1,pc))return GH_SCENE_CALLEE;s->r700_stage++;}
 if(s->r700_stage==13){if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,2,0,pc))return GH_SCENE_CALLEE;s->r700_stage++;}
 if(s->r700_stage==14){if(room_r206_set_layer(s,2,0,pc))return GH_SCENE_CALLEE;s->r700_stage++;}
 while(s->r700_stage<=29){if(room_set_area_enabled(s,s->r700_stage-15,1,pc))return GH_SCENE_CALLEE;s->r700_stage++;}
 static const uint8_t layers[]={30,40,50,20,10};
 while(s->r700_stage<=34){unsigned layer=layers[s->r700_stage-30];if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,layer,0,pc)||room_r206_set_layer(s,layer,0,pc))return GH_SCENE_CALLEE;s->r700_stage++;}
 if(s->r700_stage==35){
  if(!(flags&0x60000000u)){w32(free+8,0);uint32_t a,b;
   if(gh_game_mt_next_0030f348(&s->b.init->random,&a)){*pc=0x31cfe0;return GH_SCENE_CALLEE;}a%=5;
   do{if(gh_game_mt_next_0030f348(&s->b.init->random,&b)){*pc=0x31cfe0;return GH_SCENE_CALLEE;}b%=5;}while(a==b);
   w32(free,a);w32(free+4,b);
  }
  s->r700_fake_mask=u32(free+8);s->r700_stage++;
 }
 while(s->r700_stage<=40){unsigned i=s->r700_stage-36;
  if((flags&0x20000000u)||(i!=u32(free)&&i!=u32(free+4))){
   if(!(flags&0x20000000u))s->r700_fake_mask|=0x80000000u>>i;
   if(room_r700_tower(s,i,pc))return GH_SCENE_CALLEE;
  }s->r700_stage++;
 }
 if(s->r700_stage==41){if(!(flags&0x20000000u))w32(free+8,s->r700_fake_mask);if(room_set_area_enabled(s,13,!!(flags&0x20000000u),pc))return GH_SCENE_CALLEE;s->r700_stage++;}
 if(s->r700_stage==42){if(room_set_area_enabled(s,14,!(flags&0x20000000u),pc))return GH_SCENE_CALLEE;s->r700_stage++;}
 if(s->r700_stage==43){if((flags&0x20000000u)&&gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,100,1,pc))return GH_SCENE_CALLEE;s->r700_stage++;}
 static const char *const podiums[]={"_p00","_p01","_p02","_p03"};
 while(s->r700_stage<=47){if(flags&0x20000000u){gh_title_player_view v;if(room_r700_scroll(s,podiums[s->r700_stage-44],&v,pc))return GH_SCENE_CALLEE;
   if(v.bytes){const uint32_t position[]={0xc0e00000,0x42340000,0x42456666};memcpy(v.alias_f0,position,12);}}
  s->r700_stage++;
 }
 if(s->r700_stage==48){if(flags&0x20000000u){*pc=0x306528;return GH_SCENE_UNSUPPORTED;}s->r700_stage++;}
 if(s->r700_stage==49){if(gh_game_cockpit_hide_middle_boss(s->cockpit)){*pc=0x7fc;return GH_SCENE_CALLEE;}
  uint8_t *f=(uint8_t*)s->b.work+0x5ec;w32(f,u32(f)&~0x10000000u);s->r700_stage++;}
 const int intro=(flags&0x40000000u)&&!(flags&0x10000000u);
 if(s->r700_stage==50){
  if(intro){uint8_t *f=(uint8_t*)s->b.work+0x5ec;w32(f,u32(f)|0x10000000u);}
  if(room_schedule_minus_one(s,intro?room_r700_boss_intro:room_r700_reinforce,pc))return GH_SCENE_CALLEE;s->r700_stage++;
 }
 if(s->r700_stage==51){if(!intro&&room_schedule_minus_one(s,room_r700_towers,pc))return GH_SCENE_CALLEE;s->r700_stage++;}
 if(s->r700_stage==52){gh_r100_om_view object;
  if(gh_r100_find_om_0014fd98(&s->pools,room_r100_om_view,s,"omda",&object,pc))return GH_SCENE_CALLEE;
  if(object.bytes){if(object.size<0x564){*pc=0x14fd98;return GH_SCENE_CALLEE;}w32((uint8_t*)object.bytes+0x560,0x908);}s->r700_stage++;
 }
 return GH_SCENE_OK;
}
static gh_scene_status room_r700_move(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x700||s->module.move_offset!=0x950||
    !s->b.work||s->b.work->room!=0x700||s->r700_stage!=53||!s->r700_work.pointer)return GH_SCENE_ARGUMENT;
 *pc=0;
 if(u32((const uint8_t*)s->b.work+0x5ec)&0x20000000u){*pc=0x294ca0;return GH_SCENE_UNSUPPORTED;}
 return GH_SCENE_OK;
}


static int room_r700_unit(gh_game_services *s,const void *identity,gh_at_native_unit *unit)
{
 if(!s->b.work||s->b.work->room!=0x700||!s->module.bound||s->module.room!=0x700||
    s->r700_stage!=53||!s->r700_work.pointer)return 1;
 for(unsigned i=0;i<3;i++){const unsigned id=i==0?9:i==1?13:14;
  if(gh_scene_at_find_id_002c3118(&s->scene_at,id,unit))return 1;
  const uint8_t *p=unit->bytes;if(!p||p!=identity)continue;
  const uint32_t rel=id==9?0x20d8:id==13?0x24c0:0x2470;
  return unit->size!=0x9c||p[0x35]!=2||p[0x36]!=id||p[0x37]||!(p[0x34]&1)||
    p[0x3b]!=(id==14?8:1)||u32(p+0x3c)!=rel||u32(p+0x40)||p[0x44]!=0xff;
 }return 1;
}
gh_scene_at_status gh_game_services_r700_area_dispatch(void *context,uint32_t entry,
 gh_at_native_unit area,uint8_t trigger,int *original_return,uint32_t *pc)
{
 gh_game_services *s=context;if(!s||!pc||!original_return)return GH_AT_ARGUMENT;*pc=0x2c2138;gh_at_native_unit unit;
 if(entry!=0x2c2138||room_r700_unit(s,area.bytes,&unit)||unit.handle!=area.handle||
    area.size!=unit.size||unit.bytes[0x36]==14||!(trigger&1))return GH_AT_UNSUPPORTED;
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};int32_t slot;
 if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r700_area_task,s,(int32_t)u32(unit.bytes+0x3c),&slot,pc))return GH_AT_UNSUPPORTED;
 if(slot>=0)w32(scene.bytes+0x58+(size_t)slot*8,trigger);*original_return=1;*pc=0;return GH_AT_OK;
}
gh_scene_at_status gh_game_services_r700_action_offer(void *context,const gh_scene_at_task_request *r,uint32_t *pc)
{
 gh_game_services *s=context;if(!s||!r||!pc)return GH_AT_ARGUMENT;*pc=0x1f7858;gh_at_native_unit u;
 if(r->entry_address!=0x2c2138||r->argument_mode!=2||r->raw_argument||room_r700_unit(s,r->unit.bytes,&u)||
    u.bytes[0x36]!=14||r->unit.handle!=u.handle||r->unit.size!=u.size||r->group!=u.bytes[0x39]||r->mode!=u.bytes[0x3a])return GH_AT_UNSUPPORTED;
 const gh_action_set_request q={.priority=r->group,.life=r->mode,.callback_id=r->entry_address,.argument=u.bytes,.kind=2};int emitted;unsigned index;
 if(gh_action_button_set_001f7858(&s->action_buttons,&q,&emitted,&index,pc)){if(!*pc)*pc=0x1f7858;return GH_AT_UNSUPPORTED;}return GH_AT_OK;
}
gh_action_step_status gh_game_services_r700_area_action(void *context,uint32_t entry,void *argument,uint32_t *pc)
{
 gh_game_services *s=context;if(!s||!pc)return GH_ACTION_STEP_ARGUMENT;*pc=entry;gh_at_native_unit u;
 if(entry!=0x2c2138||room_r700_unit(s,argument,&u)||u.bytes[0x36]!=14)return GH_ACTION_STEP_UNSUPPORTED;
 if(gh_scenario_clear_pad_0031b410(s->b.work)){*pc=0x31b410;return GH_ACTION_STEP_CALLEE;}
 w32((uint8_t*)s->b.work+8,0);w32(u.bytes+0x50,u32(u.bytes+0x50)|0x02000000u);
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};int32_t slot;
 if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r700_area_task,s,0x2470,&slot,pc))return GH_ACTION_STEP_CALLEE;
 if(slot>=0)w32(scene.bytes+0x58+(size_t)slot*8,u.handle);*pc=0;return GH_ACTION_STEP_OK;
}

static gh_scene_status room_side_encounter_init(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||(s->module.room!=0x504&&s->module.room!=0x509&&s->module.room!=0x602)||
    s->module.init_offset!=0x1a0||!s->b.work||s->b.work->room!=s->module.room||
    !s->b.assets||!s->b.assets->heap||!s->b.init||!s->room_state.active||
    s->room_state.size<8)return GH_SCENE_ARGUMENT;
 *pc=0;
 if(!s->side_encounter_work.pointer&&gh_heap_allocate(s->b.assets->heap,1,16,&s->side_encounter_work)){
  *pc=0x30f550;return GH_SCENE_CALLEE;
 }
 if(!s->side_encounter_stage){
  if(s->module.room==0x602){
   if(!s->b.sound_control||s->module.end_offset!=0x228)return GH_SCENE_ARGUMENT;
   s->b.sound_control->bgm_state_13c=1;
  }else if(s->module.room==0x504){
   if(room_schedule_minus_one(s,room_r504_boss,pc))return GH_SCENE_CALLEE;
  }else if(u32(s->room_state.active+4)&0x80000000u){
   gh_om_object *door=NULL;
   if(room_r206_find(s,"Door001",0x35a,&door,pc))return GH_SCENE_CALLEE;
   if(door&&gh_om35a_set_fix((gh_om35a_state*)door->initialization,1)){
    *pc=0x1ad918;return GH_SCENE_CALLEE;
   }
  }else if(room_schedule_minus_one(s,room_r509_checkpoint,pc))return GH_SCENE_CALLEE;
  s->side_encounter_stage=1;
 }
 if(s->side_encounter_stage==1){
  if(s->module.room==0x504||s->module.room==0x602){
   if(!s->cockpit){*pc=0x13c818;return GH_SCENE_ARGUMENT;}
   const gh_id_error hud=gh_game_cockpit_load_boss_0013c818(s->cockpit,s->b.id,s->b.assets->dvd,s->b.assets->heap);
   if(hud){*pc=gh_game_cockpit_frontier(s->cockpit);if(!*pc)*pc=0x13c818;
    return hud==GH_ID_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;}
  }else if(room_schedule_minus_one(s,room_r509_ambush,pc))return GH_SCENE_CALLEE;
  s->side_encounter_stage=2;
 }
 /* R602 schedules the battle after the HUD. The registered End at 228
  * returns immediately, as does Move at 220. */
 if(s->module.room==0x602&&s->side_encounter_stage==2){
  if(room_schedule_minus_one(s,room_r602_boss,pc))return GH_SCENE_CALLEE;
  s->scenario_exit=(gh_scene_hook){GH_SCENE_HOOK_NATIVE,room_r602_exit,s};
  w32(s->scenario_scalar+0xec,0x228);w32(s->scenario_scalar+0xf0,0);
  s->side_encounter_stage=3;
 }
 return GH_SCENE_OK;
}
/* R703 and R704 share an intro, a slot-zero battle and a result task.
 * Their HUD setup order, event IDs, half-health action and exits differ. */
static void room_stage7_result(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t *pc=&s->side_encounter_frontier;
 if(arg!=-1||!s->side_encounter_work.pointer){*pc=0x300;return;}
 if(room_wait_event_start_ok_002c3e88(s,pc))return;
 uint8_t *flags=s->room_state.active+4;
 w32(flags,u32(flags)|0x40000000u);
 if(s->module.room==0x703){
  const float pos[]={0,.02f,142.0f};
  if(room_event_begin_jump(s,0x701,pos,0x1.921fb6p+1f,0,2,0,pc)&&!*pc)*pc=0x2c4548;
  return;
 }
 if(room_play_event_wait(s,0x30,pc))return;
 const float zero[3]={0};
 if(room_event_begin_jump(s,0x21,zero,0,0,0,1,pc)&&!*pc)*pc=0x2c4548;
}

static int room_boss_vital(gh_game_services *s,unsigned offset,int *value,uint32_t *pc)
{
 gh_game_title_player *actor=NULL;
 if(gh_enemy_manager_get_00290868(s->b.init,0,&actor)){*pc=0x295978;return 1;}
 if(!actor){*value=0;return 0;}
 if(!actor->view.bytes||actor->view.size<offset+2){*pc=offset==0x548?0x295e00:0x295dc8;return 1;}
 int16_t v;memcpy(&v,actor->view.bytes+offset,sizeof(v));*value=v;return 0;
}

static void room_stage7_battle(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t *pc=&s->side_encounter_frontier;
 if(arg!=-1||!s->side_encounter_work.pointer){*pc=0x3b8;return;}
 uint8_t *active=s->room_state.active+0x1610;
 if(u32(active))return;
 w32(active,1);
 s->b.sound_control->bgm_state_13c=1;
 if(room_script_sleep(s,1,pc))return;
 const int boss=s->module.room==0x704;
 int maximum=0;
 if(boss&&room_boss_vital(s,0x548,&maximum,pc))return;
 for(;;){
  if(boss&&!(u32((const uint8_t*)s->b.work+0x5ec)&0x40000000u)){
   int hp;
   if(room_boss_vital(s,0x54a,&hp,pc))return;
   if(hp>0&&2*hp<=maximum){
    if(room_wait_event_start_ok_002c3e88(s,pc)||room_boss_vital(s,0x54a,&hp,pc))return;
    if (hp > 0) {
      /* R704 REL4B0..4F8: kind0 soft event, own stamp unsuspend,
      *2761D0, original work latch,191 task ticks, then endSoftEvent. */
      gh_game_title_player *actor = NULL;
      gh_enemy_ems_live live = {0};
      uint32_t handle = 0;
      if (gh_enemy_manager_get_00290868(s->b.init, 0, &actor) || !actor ||
          gh_enemy_ems_handle_for_actor(s->enemies, actor, &handle) || !handle ||
          gh_enemy_ems_live_at(s->enemies, handle, &live) || live.actor != actor ||
          !gh_enemy_r704_model(live.model) || live.model->root.bytes != actor->view.bytes) {
        *pc = 0x2761d0;
        return;
      }
      gh_soft_event_start start = {0};
      if (room_r100_start_soft(s, &start, 0, pc) ||
          gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies, s->b.init, 0, 0, pc))
        return;
      uint8_t *em65 = actor->view.bytes;
      /* Original setEm65Separate__5cEm00,2761D0. */
      em65[0x2f7] = 0;
      w32(em65 + 0x54c, 0x40400000u);
      em65[0x2f5] = 0x9a;
      em65[0x2f4] = em65[0x2f6] = 0;
      w32((uint8_t *)s->b.work + 0x5ec, u32((uint8_t *)s->b.work + 0x5ec) | 0x40000000u);
      if (room_script_sleep(s, 191, pc))
        return;
      gh_soft_event_end end = {0};
      if (room_r100_end_live_soft(s, &end, pc))
        return;
    }
   }
  }
  int dead;
  if(room_enemy_stamp_dead(s,0,&dead,pc))return;
  if(dead==1)break;
  if(room_script_sleep(s,1,pc))return;
 }
 if(room_script_sleep(s,30,pc))return;
 (void)room_schedule_minus_one(s,room_stage7_result,pc);
}

static void room_stage7_intro(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t *pc=&s->side_encounter_frontier;
 if(arg!=-1||!s->side_encounter_work.pointer){*pc=0x210;return;}
 uint8_t *flags=s->room_state.active+4;
 if(!(u32(flags)&0x80000000u)){
  if(room_wait_event_start_ok_002c3e88(s,pc))return;
  w32(flags,u32(flags)|0x80000000u);
  if(room_play_event_wait(s,s->module.room==0x703?0x7a:0x29,pc))return;
  if(room_r100_checkpoint(s,pc)){if(!*pc)*pc=0x2c05b0;return;}
 }
 (void)room_schedule_minus_one(s,room_stage7_battle,pc);
}

static gh_scene_status room_stage7_arena_init(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||(s->module.room!=0x703&&s->module.room!=0x704)||
    s->module.init_offset!=0x1a0||!s->b.work||s->b.work->room!=s->module.room||
    !s->b.assets||!s->b.assets->heap||!s->b.init||!s->room_state.active||
    s->room_state.size<0x1614||!s->b.sound_control||!s->cockpit)return GH_SCENE_ARGUMENT;
 *pc=0;
 const int boss=s->module.room==0x704;
 if(!s->side_encounter_work.pointer){
  if(gh_heap_allocate(s->b.assets->heap,1,16,&s->side_encounter_work)){
   *pc=0x30f550;return GH_SCENE_CALLEE;
  }
  if(boss)w32(s->room_state.active+0x1610,0);
 }
 if(!s->side_encounter_stage){
  const gh_id_error hud=boss?
   gh_game_cockpit_load_boss_0013c818(s->cockpit,s->b.id,s->b.assets->dvd,s->b.assets->heap):
   gh_game_cockpit_load_middle_boss_0013f330(s->cockpit,s->b.id,s->b.assets->dvd,s->b.assets->heap);
  if(hud){
   *pc=gh_game_cockpit_frontier(s->cockpit);if(!*pc)*pc=boss?0x13c818:0x13f330;
   return hud==GH_ID_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
  }
  if(!boss)w32(s->room_state.active+0x1610,0);
  s->side_encounter_stage=1;
 }
 if(s->side_encounter_stage==1){
  if(room_schedule_minus_one(s,room_stage7_intro,pc))return GH_SCENE_CALLEE;
  s->side_encounter_stage=2;
 }
 return GH_SCENE_OK;
}

/* R806 REL 220 and 488 select the same pair of scroll layers. */
static int room_r806_layers(gh_game_services *s,int visible,uint32_t *pc)
{
 const int alternate=u32(s->b.save.bytes+0xbc0)!=0;
 if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,30,visible&&!alternate,pc)||
    gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,31,visible&&alternate,pc)){
  if(!*pc)*pc=0x2db2b0;
  return 1;
 }
 return 0;
}

/* R806 REL 4F4/5CC. The room emitter and bank 2 loop start together,
 * once on each side of EV8A. Only the first SeCall result is retained. */
static int room_r806_start_loop(gh_game_services *s,uint32_t *handle,uint32_t *pc)
{
 gh_effect_create_call call={0};
 const gh_effect_create_request request={.bank=1,.index=1,.mode=-1,.selector=-1};
 const gh_effect_create_bindings bindings={.storage=player_effect_storage(s),
  .work=s->b.work,.random=&s->b.init->random,
  .atan_coeff=s->b.camera_envelope?s->b.camera_envelope->atan_coeff:NULL};
 if(gh_effect_create_begin(&call,&request)||gh_game_effect_create_00306528(&call,&bindings)||!call.complete){
  *pc=call.frontier?call.frontier:0x306528;return 1;
 }
 return room_program_se_handle(s,0x109,handle,pc)!=GH_R100_SCRIPT_OK;
}

/* 2760C0. The boolean parameter is unused in this original EM56 body. */
static int room_r806_remove_glasses(gh_game_services *s,uint32_t *pc)
{
 gh_game_title_player *boss=NULL;
 if(gh_enemy_manager_get_00290868(s->b.init,0,&boss)){*pc=0x290868;return 1;}
 if(!boss)return 0;
 uint8_t *p=boss->view.bytes;
 if(!p||boss->view.size<0x1754){*pc=0x2760c0;return 1;}
 if(u32(p+0x564)!=0x256)return 0;
 uint32_t handle;gh_enemy_ems_live live;
 if(gh_enemy_ems_handle_for_actor(s->enemies,boss,&handle)||!handle||
    gh_enemy_ems_live_at(s->enemies,handle,&live)||live.actor!=boss||!live.model){
  *pc=0x290868;return 1;
 }
 unsigned rank=0;
 if(gh_core_save_game_level_001fa010(s->b.save,s->b.boot_elf,s->b.boot_elf_bytes,&rank)){
  *pc=0x1fa010;return 1;
 }
 static const uint8_t mesh[8]="z_05";
 int found=0;
 if(gh_actor_model_set_mesh_visible_0014a338(live.model,mesh,sizeof(mesh),0,&found)){
  *pc=0x14b730;return 1;
 }
 w32(p+0x16d4,u32(p+0x16d4)|0x04000000u);
 w32(p+0x174c,0);
 /* 4479B0 dispatch. Rank two exits at 276170. */
 w32(p+0x1750,rank==2?0x43e10000u:rank>=3&&rank<=5?0x44160000u:0x43960000u);
 w32(p+0x2f4,0x8d00);
 return 0;
}

static void room_r806_battle(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t *pc=&s->side_encounter_frontier;
 if(arg!=-1||!s->side_encounter_work.pointer){*pc=0x458;return;}
 if(room_r806_layers(s,1,pc))return;
 s->b.sound_control->bgm_state_13c=1;
 uint32_t loop=0;
 if(room_r806_start_loop(s,&loop,pc))return;
 for(;;){
  int hp,maximum;
  if(room_boss_vital(s,0x54a,&hp,pc)||room_boss_vital(s,0x548,&maximum,pc))return;
  if(hp<=maximum/2)break;
  if(room_script_sleep(s,1,pc))return;
 }
 /* REL 588 KillEffect(1,1,2) precedes the sound stop and EV8A. */
 const gh_effect_release_bindings storage=player_effect_storage(s);
 unsigned next_esp=0;
 if(gh_effect_r806_kill_00306168(&storage,&next_esp,pc)){
  if(!*pc)*pc=0x306168;
  return;
 }
 if(loop&&gh_se_voice_stop_actor_002cbba0(s->b.voices,loop)){*pc=0x2cbba0;return;}
 if(room_play_event_wait(s,0x8a,pc)||room_r806_start_loop(s,&loop,pc)||
    room_r806_remove_glasses(s,pc))return;
 size_t field_bytes=0;
 uint8_t *fields=(uint8_t*)(void*)gh_game_cockpit_fields(s->cockpit,&field_bytes);
 if(!fields||field_bytes<0x1e7c){*pc=0x62c;return;}
 w32(fields+0x1e78,8);
 s->b.sound_control->bgm_state_13c=2;
 for(;;){
  int dead;
  if(room_stamp_zero_dead(s,&dead,pc))return;
  if(dead)break;
  if(room_script_sleep(s,1,pc))return;
 }
 if(room_script_sleep(s,30,pc))return;
 const uint8_t *work=(const uint8_t*)s->b.work;
 const gh_screen_fade_context fade={s->b.display->screen_width,s->b.display->gs_y_origin,
  u32(work+0x564),u32(work+0x5e0)};
 if(gh_screen_fade_start_00307208(s->b.fade,&fade,0,10,0,0,0xff000000u,30)){*pc=0x307208;return;}
 if(room_script_sleep(s,30,pc))return;
 uint8_t *save=s->b.save.bytes;
 const unsigned costume=gh_core_save_costume(s->b.save);
 save[0xaf]=save[0xae];
 save[0xae]=(uint8_t)((costume==2||costume==4||costume==6)?costume+1:1);
 if(!(u32(work+0x590)&0x200000u)){
  const float position[]={0.23f,2.72f,5.35f};
  if(room_event_begin_jump(s,0x801,position,3.1f,1,0,1,pc)&&!*pc)*pc=0x2c4548;
 }
}

static void room_r806_intro(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t *pc=&s->side_encounter_frontier;
 if(arg!=-1||!s->side_encounter_work.pointer){*pc=0x278;return;}
 if(room_script_wait_area(s,0,pc)||room_r806_layers(s,0,pc)||room_play_event_wait(s,0x32,pc))return;
 uint8_t *room=s->room_state.active+4,*game=s->b.save.bytes+0x14;
 w32(room,u32(room)|0x80000000u);w32(game,u32(game)|0x10000u);
 const uint32_t position[]={0xbca3d70a,0x402e147b,0xc0e3d70a},rotation[]={0,0x3de147ae,0};
 const gh_title_player_view *child=s->player_tail.active_child&&s->player_tail.child_original_return?
  &s->player_child.object.view:NULL;
 if(gh_title_player_set_script_pose_0012ce60(&s->title_player.view,child,position,rotation)){
  *pc=0x12ce60;return;
 }
 if(room_script_spawn_stamp(s,0,pc))return;
 if(room_r100_checkpoint(s,pc)){if(!*pc)*pc=0x2c05b0;return;}
 (void)room_schedule_minus_one(s,room_r806_battle,pc);
}

/* R801 REL 2A0. The intro awards a full health and heat refill plus
 * six attempts to fill empty roulette slots. Retry skips those awards. */
/* R801 and R023 both sample Getplayer slots +80/+88 after the movie. */
static void room_jump_at_player(gh_game_services *s,uint16_t room,uint32_t *pc)
{
 const gh_title_player_view *player=&s->title_player.view;
 if(!player->bytes||player->size<0x108||!player->alias_f0){*pc=0x12ce60;return;}
 float pos[3],yaw;
 memcpy(pos,player->alias_f0,sizeof(pos));memcpy(&yaw,player->bytes+0x104,4);
 if(room_event_begin_jump(s,room,pos,yaw,0,0,1,pc)&&!*pc)*pc=0x2c4548;
}

static int room_staff_fade(gh_game_services *s,uint32_t *pc)
{
 if(!s->b.display||!s->b.fade){*pc=0x307208;return 1;}
 const uint8_t *work=(const uint8_t *)s->b.work;
 const gh_screen_fade_context fade={s->b.display->screen_width,
  s->b.display->gs_y_origin,u32(work+0x564),u32(work+0x5e0)};
 if(!gh_screen_fade_start_00307208(s->b.fade,&fade,0,10,0,0,0xff000000u,0))return 0;
 *pc=0x307208;return 1;
}

/* R023 REL 02D8. Main owns the movie pool, so a sleeping room task
 * only checks its handle and never advances the decoder itself. */
static void room_staff_roll(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t *pc=&s->side_encounter_frontier;
 if(arg!=-1||!s->side_encounter_work.pointer){*pc=0x2d8;return;}
 uint8_t *work=(uint8_t *)s->b.work;
 const gh_movie_platform *movie=&s->b.room_movie;
 int32_t handle=0;
 if(!movie->start||!movie->status||!movie->stop||
    movie->start(movie->context,1,1,&handle)){*pc=0x2b4be8;return;}
 for(;;){
  int32_t status=0;
  w32(work+0x5e0,u32(work+0x5e0)|0x02000000u);
  if(movie->status(movie->context,handle,&status)){*pc=0x2b4ec8;return;}
  if(!status)break;
  if(room_script_sleep(s,1,pc))return;
 }
 if(room_staff_fade(s,pc)||room_script_sleep(s,2,pc))return;
 if(movie->stop(movie->context,handle)){*pc=0x2b4d68;return;}
 if(u32(work+0x590)&0x200000u)return;
 w32(work+0x5e0,u32(work+0x5e0)|0x80000000u);
 gh_scene_background_mode_0030e5c0(s->b.work,1,0,0,0);
 if(!room_staff_fade(s,pc))room_jump_at_player(s,0x22,pc);
}

static gh_scene_status room_staff_init(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x23||s->module.init_offset!=0x1a0||
    !s->b.work||s->b.work->room!=0x23||!s->b.assets||!s->b.assets->heap)return GH_SCENE_ARGUMENT;
 *pc=0;
 if(!s->side_encounter_work.pointer&&gh_heap_allocate(s->b.assets->heap,1,16,&s->side_encounter_work)){
  *pc=0x30f550;return GH_SCENE_CALLEE;
 }
 if(!s->side_encounter_stage){
  uint8_t *work=(uint8_t *)s->b.work;
  w32(work+0x5d8,u32(work+0x5d8)|0xf00c6000u);
  w32(work+0x5e0,u32(work+0x5e0)|0xff800000u);
  if(gh_scenario_stop_input_0031afa0(s->b.work)){*pc=0x31afa0;return GH_SCENE_CALLEE;}
  gh_scene_background_mode_0030e5c0(s->b.work,1,0,0,0);
  if(room_schedule_minus_one(s,room_staff_roll,pc))return GH_SCENE_CALLEE;
  s->side_encounter_stage=1;
 }
 return GH_SCENE_OK;
}

static gh_scene_status room_staff_move(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x23||s->module.move_offset!=0x288||
    !s->b.work||s->b.work->room!=0x23||!s->side_encounter_work.pointer||
    s->side_encounter_stage!=1)return GH_SCENE_ARGUMENT;
 *pc=0;
 uint8_t *work=(uint8_t *)s->b.work;
 gh_scene_background_mode_0030e5c0(s->b.work,1,0,0,0);
 w32(work+0x5d8,u32(work+0x5d8)|0x4000u);
 w32(work+0x5e0,u32(work+0x5e0)|0x80000000u);
 return GH_SCENE_OK;
}

static void room_r801_final(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t *pc=&s->side_encounter_frontier;
 if(arg!=-1||!s->side_encounter_work.pointer){*pc=0x2a0;return;}
 if(room_r806_layers(s,0,pc))return;
 uint8_t *flags=s->room_state.active+4,*save=s->b.save.bytes;
 gh_title_player_view *player=&s->title_player.view;
 if(!player->bytes||player->size<0x54c||!player->alias_f0){*pc=0x12ce60;return;}
 if(!(u32(flags)&0x80000000u)){
  if(room_play_event_wait(s,0x33,pc))return;
  w32(flags,u32(flags)|0x80000000u);
  if(gh_game_cockpit_on_scroll_00146978(s->cockpit,0x18,0)){*pc=0x146978;return;}
  memcpy(player->bytes+0x54a,player->bytes+0x548,2);
  uint8_t *heat=s->b.init->heat;
  /* 2A9C58 receives the maximum itself, so 2A9B50 sees 1 or 0. */
  memcpy(heat+4,heat,4);w32(heat+0x14,(u32(heat)&0x7fffffffu)?2:0);
  for(unsigned i=0;i<6&&i<save[0x156];++i)if(!save[0xa8+i])save[0xa8+i]=1;
  if(room_r100_checkpoint(s,pc)){if(!*pc)*pc=0x2c05b0;return;}
 }
 if(room_r806_layers(s,1,pc)||
    gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,1,0,pc)||
    gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,3,0,pc)||
    gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,2,1,pc))return;
 for(;;){
  int hp;
  if(room_boss_vital(s,0x54a,&hp,pc))return;
  if(hp<=0)break;
  if(room_script_sleep(s,1,pc))return;
 }
 unsigned rank;
 if(gh_core_save_game_level_001fa010(s->b.save,s->b.boot_elf,s->b.boot_elf_bytes,&rank)){
  *pc=0x1fa010;return;
 }
 if(rank>=1&&rank<=5){
  const unsigned offsets[]={0x8c,0xbac};
  for(unsigned i=0;i<2;++i){
   uint8_t *counter=save+offsets[i]+2*(rank-1);
   uint16_t count;memcpy(&count,counter,2);++count;memcpy(counter,&count,2);
  }
 }
 if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,1,0,pc)||
    gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,3,1,pc)||
    gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,2,0,pc)||
    room_play_event_wait(s,0x34,pc)||room_r806_layers(s,0,pc))return;
 save[0xaf]=save[0xae];save[0xae]=0;
 if(!(u32((const uint8_t*)s->b.work+0x590)&0x200000u)){
  room_jump_at_player(s,0x23,pc);
 }
}

static gh_scene_status room_final_arena_init(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 const int final=s&&s->module.room==0x801;
 if(!s||!pc||!s->module.bound||(!final&&s->module.room!=0x806)||
    s->module.init_offset!=(final?0x230:0x1a0)||
    !s->b.work||s->b.work->room!=s->module.room||!s->b.init||!s->cockpit||!s->b.sound_control||
    !s->b.assets||!s->b.assets->heap||!s->room_state.active||s->room_state.size<8||
    !s->b.save.bytes||s->b.save.size<GH_CORE_SAVE_BYTES)return GH_SCENE_ARGUMENT;
 *pc=0;
 if(!s->side_encounter_work.pointer&&gh_heap_allocate(s->b.assets->heap,1,16,&s->side_encounter_work)){
  *pc=0x30f550;return GH_SCENE_CALLEE;
 }
 if(!s->side_encounter_stage){
  const gh_id_error hud=final?
   gh_game_cockpit_load_last_boss_0013e7e8(s->cockpit,s->b.id,s->b.assets->dvd,s->b.assets->heap):
   gh_game_cockpit_load_boss_0013c818(s->cockpit,s->b.id,s->b.assets->dvd,s->b.assets->heap);
  if(hud){
   *pc=gh_game_cockpit_frontier(s->cockpit);if(!*pc)*pc=final?0x13e7e8:0x13c818;
   return hud==GH_ID_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
  }
  s->side_encounter_stage=1;
 }
 if(s->side_encounter_stage==1){
  if(final){
   s->b.sound_control->bgm_state_13c=1;
   if(room_schedule_minus_one(s,room_r801_final,pc))return GH_SCENE_CALLEE;
   s->side_encounter_stage=3;return GH_SCENE_OK;
  }
  if(room_schedule_minus_one(s,(u32(s->b.save.bytes+0x14)&0x10000u)?
     room_r806_battle:room_r806_intro,pc))return GH_SCENE_CALLEE;
  s->side_encounter_stage=2;
 }
 if(s->side_encounter_stage==2){
  if(room_r806_layers(s,1,pc))return GH_SCENE_CALLEE;
  s->side_encounter_stage=3;
 }
 return GH_SCENE_OK;
}

/* R702 REL250: the original comparison is squared XZ distance >=85,
 * not an area hit or radius85. The one-byte room allocation has no fields. */
/* R600 REL01A0/0648/0650. The exported Move and End are genuine
 * JR RA/NOP; scenario threads below own the room's gameplay. */
/* R606 REL1A0/2B8/2C0, original allocation32C and task graph.
 * Move/End are genuinely empty; original attached HmMess and UpCut calls
 * remain explicit frontiers instead of unbound area/message substitutes. */
/* R607 REL1A0/318/320. Post-puzzle10000000 still issues the nine
 * original SetEm/StartAction calls; genuine killed rows return NULL. */
/* R608 REL1A0/280/288. The named-object early returns are original.
 * Active bridge/Float choreography stays at its first unrecovered call. */
static void room_r608_task(void*,int32_t);
static int room_r608_bridge(gh_game_services*s,uint32_t*pc)
{
 gh_om_object *lever=NULL,*bridge=NULL,*chair=NULL;
 if(room_r206_find(s,"Lever",0x34f,&lever,pc))return 1;
 w32(s->r608_work.pointer,lever?lever->handle:0);
 if(!lever)return 0;
 if(!s->r608_bridge_cursor){float angle;uint32_t bits=0xbf9c61aa;memcpy(&angle,&bits,4);
  if(gh_om34f_set_angles_001a4fe0(lever,angle,0,pc)||gh_om34f_set_event_mode_001a4f20(lever,0,pc))return 1;
  w32(s->r608_work.pointer,lever->handle);s->r608_bridge_cursor=1;
 }
 if(room_r206_find(s,"bridge",0x422,&bridge,pc))return 1;
 w32((uint8_t*)s->r608_work.pointer+4,bridge?bridge->handle:0);
 if(!bridge)return 0;
 if(room_r206_find(s,"isu001",0x304,&chair,pc))return 1;
 if(!chair)return 0;
 w32(chair->view.bytes+0x5b8,u32(chair->view.bytes+0x5b8)|2);
 const int open=(u32(s->room_state.active+4)&0x40000000u)!=0;
 if(s->r608_bridge_cursor==1){
  if(open){if(gh_om34f_set_lock_001a4f28(lever,1,pc)||gh_om34f_open_fix_001a4e00(lever,pc))return 1;}
  else if(gh_om34f_close_fix_001a4e88(lever,pc))return 1;
  s->r608_bridge_cursor=2;
 }
 if(s->r608_bridge_cursor==2){if(gh_ol22_set_fix(bridge,open,pc))return 1;s->r608_bridge_cursor=3;}
 static const char*names[]={"STOP_001","Bridge_W","Bridge_F"};
 while(s->r608_bridge_cursor<6){const unsigned i=s->r608_bridge_cursor-3;uint32_t changed;
  if(gh_collision_scroll_set_enabled_001332d0(&s->scene_tables,&s->r100.collision,names[i],i?open:!open,&changed)){*pc=0x1332d0;return 1;}s->r608_bridge_cursor++;
 }
 if(s->r608_bridge_cursor==6){
  if(!open){if(room_schedule_minus_one(s,room_r608_task,pc))return 1;s->r608_bridge_pending=1;}
  else{gh_game_title_player*actor=NULL;uint32_t handle=0;
   if(gh_enemy_manager_get_00290868(s->b.init,0,&actor)||!actor||
      gh_enemy_ems_handle_for_actor(s->enemies,actor,&handle)||!handle||!gh_enemy_ems_cem00_take_model(s->enemies,&actor->view)){*pc=0x2761b0;return 1;}
   w32(actor->view.bytes+0x2f4,0x00046800);
  }s->r608_bridge_cursor=7;
 }
 if(s->r608_bridge_cursor==7&&open){if(room_script_release_stamp(s,1,pc))return 1;s->r608_bridge_cursor=8;}
 return 0;
}
static void room_r608_checkpoint(void*context,int32_t arg)
{
 gh_game_services*s=context;uint32_t*pc=&s->r608_frontier;
 if(arg!=-1||!s->r608_work.pointer){*pc=0x440;return;}
 static const uint32_t bits[]={0x80000000u,0x40000000u};static const uint8_t areas[]={11,14};
 for(unsigned i=0;i<2;i++)if(!(u32(s->room_state.active+4)&bits[i])){
  if(room_script_wait_area(s,areas[i],pc))return;
  w32(s->room_state.active+4,u32(s->room_state.active+4)|bits[i]);
  if(room_r100_checkpoint(s,pc))return;
 }
 (void)room_set_area_enabled(s,14,0,pc);
}
static int room_r802_active(gh_game_services *,uint8_t,int *,uint32_t *);
/* R608 REL 0290. Until the checkpoint at AT14, the bridge group
 * cannot be targeted. Once 2..4 fall, order 5 to its own position. */
static void room_r608_enemies(void*context,int32_t arg)
{
 gh_game_services*s=context;uint32_t*pc=&s->r608_frontier;
 if(arg!=-1||!s->r608_work.pointer){*pc=0x290;return;}
 for (;;) {
   uint8_t alive = 0;
   for (uint8_t stamp = 2; stamp <= 5; stamp++) {
     int dead;
     if (room_enemy_stamp_dead(s, stamp, &dead, pc))
       return;
     if (!dead)
       alive |= (uint8_t)(1u << stamp);
   }
   if (!alive)
     return;
   const int hold = !(u32(s->room_state.active + 4) & 0x40000000u);
   for (uint8_t stamp = 2; stamp <= 5; stamp++) {
     if (hold && room_stamp_muteki(s, stamp, 0x40000000u, pc))
       return;
     if (gh_enemy_ems_set_stamp_lock_off_00295c10(s->b.init, stamp, hold, pc)) {
       if (!*pc)
         *pc = 0x295c10;
       return;
     }
   }
   int active;
   if (room_r802_active(s, 5, &active, pc))
     return;
   if (!active && alive == (1u << 5) && room_r500_goto_self(s, 5, pc))
     return;
   if (room_script_sleep(s, 1, pc))
     return;
 }
}
/* Shared original12BF50 eligibility, also used by R600's action task. */
static int room_player_attack_action_enabled(gh_game_services*s,int*out,uint32_t*pc)
{
 const gh_title_player_view*v=&s->title_player.view;
 if(!v->bytes||v->size<0x15f8||u32(v->bytes+0x214)!=v->original_vtable214||!s->b.init){*pc=0x12bf50;return 1;}
 int16_t hp;memcpy(&hp,v->bytes+0x54a,2);
 *out=!u32(v->bytes+0x6a0)&&hp>0&&!(u32(v->bytes+0x15f4)&0x400000u)&&!s->b.init->enemies[0x53c]&&(v->bytes[0x15f5]&1);
 return 0;
}
static float room_r608_float_number(const uint8_t*p){float f;memcpy(&f,p,4);return f;}
static int room_r608_float_prepare_body(gh_game_services*s,uint32_t*pc)
{
 static const char*names[]={"Float01","Float02","Float03"};uint8_t*work=s->r608_work.pointer;
 while(s->r608_float_cursor<3){const unsigned i=s->r608_float_cursor;gh_om_object*o=NULL;
  if(room_r206_find(s,names[i],0x421,&o,pc))return 1;
  if(s->r608_float_phase&&(!o||o->handle!=u32(work+8+4*i))){*pc=0x14fd98;return 1;}
  w32(work+8+4*i,o?o->handle:0);
  if(!o){s->r608_float_cursor++;s->r608_float_phase=0;continue;}
  if(!o->initialization||gh_ol21_registered_owner(&o->initialization->model,NULL)!=o){*pc=0x14fd98;return 1;}
  if(!s->r608_float_phase){gh_at_native_unit area,a,b;
   if(gh_scene_at_find_id_002c3118(&s->scene_at,8+i,&area)||!area.bytes||area.size!=0x9c||u32(area.bytes+0x48)||
      gh_scene_at_find_id_002c3118(&s->scene_at,2+2*i,&a)||!a.bytes||
      gh_scene_at_find_id_002c3118(&s->scene_at,3+2*i,&b)||!b.bytes){*pc=0x2c3118;return 1;}
   /* Original one shared four-vertex offset table, overwritten for each OM. */
   for(unsigned j=0;j<4;j++)for(unsigned k=0;k<2;k++){
    volatile float offset=room_r608_float_number(area.bytes+0x14+8*j+4*k)-room_r608_float_number(o->view.alias_f0+8*k);
    memcpy(work+0x14+8*j+4*k,(const void*)&offset,4);
   }
   memset(s->r608_float_start,0,12);memset(s->r608_float_end,0,12);
   if(gh_scene_at_center_002c0e78(a,s->r608_float_start)||gh_scene_at_center_002c0e78(b,s->r608_float_end)){*pc=0x2c0e78;return 1;}
   s->r608_float_phase=1;
  }
  if(s->r608_float_phase==1){uint32_t draw;if(gh_game_mt_next_0030f348(&s->b.init->random,&draw)){*pc=0x31d020;return 1;}
   const uint32_t bits=gh_frame_jitter_bits_0031d020_word(draw);float jitter;memcpy(&jitter,&bits,4);
   volatile float value=jitter*30.0f;value=value+240.0f;s->r608_float_duration=value;s->r608_float_phase=2;
  }
  if(gh_ol21_init_move_0017db60(o,s->r608_float_start,s->r608_float_end,s->r608_float_duration,s->b.frame_random,pc))return 1;
  s->r608_float_cursor++;s->r608_float_phase=0;
 }
 return 0;
}
static int room_r608_float_prepare(gh_game_services*s,uint32_t*pc)
{
 fenv_t env;if(feholdexcept(&env)){*pc=0xc94;return 1;}
 if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);*pc=0xc94;return 1;}
 const int result=room_r608_float_prepare_body(s,pc);if(fesetenv(&env)){*pc=0xc94;return 1;}return result;
}
static int room_r608_float_follow(gh_game_services*s,uint32_t*pc)
{
 static const char*names[]={"Float01","Float02","Float03"};const uint8_t*work=s->r608_work.pointer;
 fenv_t env;if(feholdexcept(&env)){*pc=0xe48;return 1;}
 if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);*pc=0xe48;return 1;}
 int result=0;
 for(unsigned i=0;i<3;i++)if(u32(work+8+4*i)){
  gh_om_object*o=NULL;gh_at_native_unit area;
  if(room_r206_find(s,names[i],0x421,&o,pc)||!o||o->handle!=u32(work+8+4*i)||!o->initialization||
     gh_ol21_registered_owner(&o->initialization->model,NULL)!=o){*pc=0x14fd98;result=1;break;}
  if(gh_scene_at_find_id_002c3118(&s->scene_at,8+i,&area)||!area.bytes||area.size!=0x9c||u32(area.bytes+0x48)){*pc=0x2c3118;result=1;break;}
  for(unsigned j=0;j<4;j++)for(unsigned k=0;k<2;k++){
   volatile float value=room_r608_float_number(o->view.alias_f0+8*k)+room_r608_float_number(work+0x14+8*j+4*k);
   memcpy(area.bytes+0x14+8*j+4*k,(const void*)&value,4);
  }
 }
 if(fesetenv(&env)){*pc=0xe48;return 1;}return result;
}
static void room_r608_float_areas(void*context,int32_t arg)
{
 gh_game_services*s=context;uint32_t*pc=&s->r608_frontier;
 if(arg!=-1||!s->r608_work.pointer){*pc=0xe48;return;}
 for(;;){uint32_t follow_pc=0;if(room_r608_float_follow(s,&follow_pc)){*pc=follow_pc;return;}int enable;if(room_player_attack_action_enabled(s,&enable,pc))return;
  for(unsigned id=8;id<14;id++)if(room_set_area_enabled(s,(uint8_t)id,enable,pc))return;
  if(room_script_sleep(s,1,pc))return;
 }
}
static void room_r608_task(void*context,int32_t arg)
{
 gh_game_services*s=context;if(arg==-1&&s->r608_bridge_pending){s->r608_frontier=0x830;return;}
 s->r608_frontier=arg==0x1408?0x142c:arg==0x1450?0x1474:(uint32_t)arg;
}
gh_scene_at_status gh_game_services_r608_area_dispatch(void*context,uint32_t entry,gh_at_native_unit area,uint8_t trigger,int*returned,uint32_t*pc)
{
 gh_game_services*s=context;if(!s||!pc||!returned)return GH_AT_ARGUMENT;*pc=0x2c2138;
 if(entry!=0x2c2138||!s->b.work||s->b.work->room!=0x608||s->r608_stage!=12||!s->r608_work.pointer||!area.bytes||!(trigger&1))return GH_AT_UNSUPPORTED;
 for(unsigned id=8;id<=17;id++){if(id==14||id==15)continue;gh_at_native_unit u;
  if(gh_scene_at_find_id_002c3118(&s->scene_at,id,&u))return GH_AT_UNSUPPORTED;
  if(!u.bytes||u.bytes!=area.bytes)continue;
  const uint32_t rel=id<14?0xfb0:id==16?0x1408:0x1450;const uint8_t*p=u.bytes;
  if(u.handle!=area.handle||u.size!=area.size||u.size!=0x9c||!(p[0x34]&1)||p[0x35]||p[0x36]!=id||p[0x37]||p[0x39]!=4||p[0x3b]!=8||u32(p+0x3c)!=rel||p[0x44]!=0xff)return GH_AT_UNSUPPORTED;
  const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};int32_t slot;
  if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r608_task,s,(int32_t)rel,&slot,pc))return GH_AT_UNSUPPORTED;
  if(slot>=0)w32(scene.bytes+0x58+(size_t)slot*8,trigger);*returned=1;*pc=0;return GH_AT_OK;
 }return GH_AT_UNSUPPORTED;
}
static gh_scene_status room_r608_exit(void*context,uint32_t*pc)
{const gh_game_services*s=context;if(!s||!pc||s->module.room!=0x608||s->module.end_offset!=0x288)return GH_SCENE_ARGUMENT;*pc=0;return GH_SCENE_OK;}
static gh_scene_status room_r608_init(void*context,uint32_t*pc)
{
 gh_game_services*s=context;if(!s||!pc||!s->b.work||s->b.work->room!=0x608||!s->module.bound||s->module.room!=0x608||s->module.init_offset!=0x1a0||!s->b.assets||!s->b.assets->heap||!s->b.init||!s->room_state.active||s->room_state.size<8)return GH_SCENE_ARGUMENT;
 *pc=0;if(!s->r608_work.pointer){if(gh_heap_allocate(s->b.assets->heap,0x34,16,&s->r608_work)){*pc=0x30f550;return GH_SCENE_CALLEE;}s->r608_stage=1;}
 if(s->r608_stage==1){gh_object_view view={0};gh_object_status e=gh_game_objects_load_wait_001fe8a0(&s->r608_load,s->objects,0x3af,&s->object_resources,1,&view,pc);if(e)return GH_SCENE_CALLEE;s->r608_stage=2;}
 if(s->r608_stage==2){if(room_schedule_minus_one(s,room_r608_checkpoint,pc))return GH_SCENE_CALLEE;s->r608_stage=3;}
 if(s->r608_stage==3){if(room_r608_bridge(s,pc)){s->frontier_module_code=*pc<0x100000?60:0;return GH_SCENE_UNSUPPORTED;}s->r608_stage=4;}
 if(s->r608_stage==4){
  if(u32(s->room_state.active+4)&0x80000000u){gh_om_object*door=NULL;if(room_r206_find(s,"door",0x35a,&door,pc))return GH_SCENE_CALLEE;
   if(door){if(gh_om35a_set_fix((gh_om35a_state*)door->initialization,1)){*pc=0x1ad918;return GH_SCENE_CALLEE;}w32(door->view.bytes+0x250,u32(door->view.bytes+0x250)|2);}
  }else {s->r608_frontier=0x1270;*pc=0x1270;s->frontier_module_code=60;return GH_SCENE_UNSUPPORTED;}
  s->r608_stage=5;
 }
 if(s->r608_stage==5){if(room_r608_float_prepare(s,pc)){s->frontier_module_code=*pc<0x100000?60:0;return GH_SCENE_CALLEE;}s->r608_stage=6;}
 while(s->r608_stage<12){const unsigned phase=s->r608_stage;
  if(phase==6){static const room_area_callback rows[]={{8,0xfb0,0},{9,0xfb0,1},{10,0xfb0,2},{11,0xfb0,3},{12,0xfb0,4},{13,0xfb0,5}};
   uint8_t cursor=(uint8_t)(s->r608_area_cursor+1);gh_scene_status e=bind_room_area_callbacks(s,rows,6,&cursor,pc);s->r608_area_cursor=(uint8_t)(cursor-1);if(e)return e;
  }else if(phase==7){if(room_schedule_minus_one(s,room_r608_float_areas,pc))return GH_SCENE_CALLEE;}
  else if(phase==8){if(room_schedule_minus_one(s,room_r608_enemies,pc))return GH_SCENE_CALLEE;}
  else if(phase==9||phase==10){const room_area_callback row={phase==9?16:17,phase==9?0x1408:0x1450,0};uint8_t cursor=1;gh_scene_status e=bind_room_area_callbacks(s,&row,1,&cursor,pc);if(e)return e;}
  else{ s->scenario_exit=(gh_scene_hook){GH_SCENE_HOOK_NATIVE,room_r608_exit,s};w32(s->scenario_scalar+0xec,0x288);w32(s->scenario_scalar+0xf0,0);}
  s->r608_stage++;
 }
 return GH_SCENE_OK;
}
static gh_scene_status room_r608_move(void*context,uint32_t*pc)
{const gh_game_services*s=context;if(!s||!pc||!s->module.bound||s->module.room!=0x608||s->module.move_offset!=0x280||s->r608_stage!=12||!s->r608_work.pointer)return GH_SCENE_ARGUMENT;*pc=0;return GH_SCENE_OK;}

static int room_r607_open_doors(gh_game_services*s,uint32_t*pc)
{
 gh_om_object*door[2];if(room_r206_find(s,"DoorL",0x420,door,pc)||room_r206_find(s,"DoorR",0x420,door+1,pc))return 1;
 if(!door[0]||!door[1]){s->r607_door_cursor=5;return 0;}
 for(unsigned i=0;i<2;i++)if(door[i]->view.size!=0x6b0||door[i]->view.original_vtable214!=0x421e38||u32(door[i]->view.bytes+0x214)!=0x421e38||!door[i]->initialization||gh_ol20_registered_owner(&door[i]->initialization->model,NULL)!=door[i]||door[i]->initialization->geometry_state.object!=door[i]){*pc=0x14fd98;return 1;}
 while(s->r607_door_cursor<4){const unsigned n=s->r607_door_cursor&1;
  gh_scene_placement_status e=s->r607_door_cursor<2?gh_om_door_set_open_001bcfb0(&door[n]->initialization->geometry_state,n?0:1,1):gh_om_door_set_lock_001bd178(&door[n]->initialization->geometry_state,1);
  if(e){*pc=s->r607_door_cursor<2?0x1bcfb0:0x1bd178;return 1;}s->r607_door_cursor++;
 }
 if(s->r607_door_cursor==4){uint32_t changed;if(gh_collision_scroll_set_enabled_001332d0(&s->scene_tables,&s->r100.collision,"EX_DOOR",0,&changed)){*pc=0x1332d0;return 1;}s->r607_door_cursor=5;}
 return 0;
}
/* R601 REL1A0. Initialize470, Move460 and End468 are original no-ops. */
static void room_r601_spawner(void*context,int32_t arg)
{
 gh_game_services*s=context;uint32_t*pc=&s->r601_frontier;
 if(arg!=-1||!s->r601_work.pointer){*pc=0x478;return;}
 if(room_script_sleep(s,30,pc))return;
 for(;;){
  gh_om_object*o=NULL;gh_scene_placement_status e=gh_om_factory_create_0030fa98(&s->om_factory,&s->r601_spawner,0x350,0xffff,&o);
  if(e){*pc=s->om_factory.frontier?s->om_factory.frontier:0x30fa98;return;}
  if(o&&gh_om_factory_initialize_runtime_350(&s->om_factory,o)){*pc=s->om_factory.frontier?s->om_factory.frontier:0x1a5208;return;}
  s->r601_spawner=(gh_om_runtime_create){0};
  float remaining=280;
  for(;;){float rate;if(gh_enemy_manager_speed_rate_00292f50(s->b.init,s->b.work,&rate)){*pc=0x292f50;return;}
   fenv_t saved;if(fegetenv(&saved)||fesetround(FE_TONEAREST)){*pc=0x292f50;return;}
   volatile float next=remaining-rate;const int done=next<=0;if(fesetenv(&saved)){*pc=0x292f50;return;}remaining=next;
   if(done)break;if(room_script_sleep(s,1,pc))return;
  }
 }
}

static void room_r601_encounter(void*context,int32_t arg)
{gh_game_services*s=context;if(arg!=-1||!s->r601_work.pointer){s->r601_frontier=0x520;return;}s->r601_frontier=0x520;}
static gh_scene_status room_r601_exit(void*context,uint32_t*pc)
{const gh_game_services*s=context;if(!s||!pc||s->module.room!=0x601||s->module.end_offset!=0x468)return GH_SCENE_ARGUMENT;*pc=0;return GH_SCENE_OK;}
static gh_scene_status room_r601_init(void*context,uint32_t*pc)
{
 gh_game_services*s=context;if(!s||!pc||!s->b.work||s->b.work->room!=0x601||!s->module.bound||s->module.room!=0x601||s->module.init_offset!=0x1a0||!s->b.assets||!s->b.assets->heap||!s->b.init||!s->room_state.active||s->room_state.size<8)return GH_SCENE_ARGUMENT;
 *pc=0;if(!s->r601_work.pointer){if(gh_heap_allocate(s->b.assets->heap,0x18,16,&s->r601_work)){*pc=0x30f550;return GH_SCENE_CALLEE;}s->r601_stage=1;}
 if(s->r601_stage==1){gh_object_view view={0};gh_object_status e=gh_game_objects_load_wait_001fe8a0(&s->r601_load,s->objects,0x350,&s->object_resources,1,&view,pc);if(e)return GH_SCENE_CALLEE;
  const uint32_t flags=u32(s->room_state.active+4);s->r601_route=(flags&0x40000000u)?2:(flags&0x80000000u)?1:0;s->r601_stage=2;
 }
 if(s->r601_stage==2){
  if(!s->r601_route){*pc=0xe80;s->frontier_module_code=62;return GH_SCENE_UNSUPPORTED;}
  while(s->r601_release_cursor<3){if(room_script_release_stamp(s,(uint8_t)(s->r601_release_cursor+2),pc))return GH_SCENE_CALLEE;s->r601_release_cursor++;}
  s->r601_stage=3;
 }
 if(s->r601_stage==3){gh_om_object*gate=NULL;if(room_r206_find(s,"gate01",0x424,&gate,pc))return GH_SCENE_CALLEE;
  /* REL1E48 returns when gate01 is absent; it is never substituted. */
  if(gate){gh_scene_placement_status e=s->r601_route==2?gh_om_door2_set_close_fix_001bdce8(gate,pc):gh_om_door2_set_open_fix_001bdc48(gate,pc);if(e)return GH_SCENE_CALLEE;}
  s->r601_stage=4;
 }
 if(s->r601_stage==4){uint32_t changed;if(gh_collision_scroll_set_enabled_001332d0(&s->scene_tables,&s->r100.collision,"EX_WAL01",s->r601_route==2,&changed)){*pc=0x1332d0;return GH_SCENE_CALLEE;}s->r601_stage=5;}
 if(s->r601_stage==5){if(s->r601_route==2&&room_schedule_minus_one(s,room_r601_spawner,pc))return GH_SCENE_CALLEE;s->r601_stage=6;}
 if(s->r601_stage==6){while(s->r601_spawn_cursor<4){gh_game_title_player*actor=NULL;
   gh_scene_placement_status e=gh_enemy_ems_set_002952d0(s->enemies,&s->r601_set,(uint8_t)(15+s->r601_spawn_cursor),&actor,pc);
   if(e){if(!*pc)*pc=0x2952d0;return GH_SCENE_CALLEE;}s->r601_set=(gh_enemy_ems_set_call){0};s->r601_spawn_cursor++;
  }s->r601_stage=7;
 }
 if(s->r601_stage==7){if(s->r601_route==1&&room_schedule_minus_one(s,room_r601_encounter,pc))return GH_SCENE_CALLEE;s->r601_stage=8;}
 if(s->r601_stage==8){s->scenario_exit=(gh_scene_hook){GH_SCENE_HOOK_NATIVE,room_r601_exit,s};w32(s->scenario_scalar+0xec,0x468);w32(s->scenario_scalar+0xf0,0);s->r601_stage=9;}
 return GH_SCENE_OK;
}
static gh_scene_status room_r601_move(void*context,uint32_t*pc)
{const gh_game_services*s=context;if(!s||!pc||!s->module.bound||s->module.room!=0x601||s->module.move_offset!=0x460||s->r601_stage!=9||!s->r601_work.pointer)return GH_SCENE_ARGUMENT;*pc=0;return GH_SCENE_OK;}

static gh_scene_status room_r607_exit(void*context,uint32_t*pc)
{const gh_game_services*s=context;if(!s||!pc||s->module.room!=0x607||s->module.end_offset!=0x320)return GH_SCENE_ARGUMENT;*pc=0;return GH_SCENE_OK;}
static gh_scene_status room_r607_init(void*context,uint32_t*pc)
{
 gh_game_services*s=context;if(!s||!pc||!s->b.work||s->b.work->room!=0x607||!s->module.bound||s->module.room!=0x607||s->module.init_offset!=0x1a0||!s->b.assets||!s->b.assets->heap||!s->b.init||!s->room_state.active||s->room_state.size<8)return GH_SCENE_ARGUMENT;
 *pc=0;if(!s->r607_work.pointer){if(gh_heap_allocate(s->b.assets->heap,0x38,16,&s->r607_work)){*pc=0x30f550;return GH_SCENE_CALLEE;}s->r607_stage=1;}
 if(s->r607_stage==1){
  if(!(u32(s->room_state.active+4)&0x10000000u)){
   uint8_t*w=s->r607_work.pointer;w32(w+8,0);w32(w+0x18,0);w32(w+0x10,0x43e10000);w32(w,0);w32(w+0xc,13);
   /* REL0B7C ->04A0 draws MT and constructs an inline242. No copied
    * placement or empty callback stands in for that real item/spawn path. */
   *pc=0x4a0;s->frontier_module_code=57;return GH_SCENE_UNSUPPORTED;
  }
  static const uint8_t stamps[]={0,2,4,6,7,8,10,11,12};
  while(s->r607_cursor<9){const uint8_t stamp=s->r607_cursor==5&&(u32(s->room_state.active+4)&0x08000000u)?9:stamps[s->r607_cursor];
   if(!s->r607_spawn_phase){gh_game_title_player*actor=NULL;gh_scene_placement_status e=gh_enemy_ems_set_002952d0(s->enemies,&s->r607_set,stamp,&actor,pc);if(e){if(!*pc)*pc=0x2952d0;return GH_SCENE_CALLEE;}s->r607_spawn_phase=1;}
   if(gh_enemy_ems_start_stamp_action_00295ce8(s->enemies,s->b.init,stamp,pc))return GH_SCENE_CALLEE;
   s->r607_cursor++;s->r607_spawn_phase=0;s->r607_set=(gh_enemy_ems_set_call){0};
  }s->r607_stage=2;
 }
 if(s->r607_stage==2){if(room_r607_open_doors(s,pc))return GH_SCENE_CALLEE;s->r607_stage=3;}
 while(s->r607_stage<7){if(room_set_area_enabled(s,(uint8_t)(s->r607_stage-1),0,pc))return GH_SCENE_CALLEE;s->r607_stage++;}
 if(s->r607_stage==7){s->scenario_exit=(gh_scene_hook){GH_SCENE_HOOK_NATIVE,room_r607_exit,s};w32(s->scenario_scalar+0xec,0x320);w32(s->scenario_scalar+0xf0,0);s->r607_stage=8;}
 return GH_SCENE_OK;
}
static gh_scene_status room_r607_move(void*context,uint32_t*pc)
{const gh_game_services*s=context;if(!s||!pc||!s->module.bound||s->module.room!=0x607||s->module.move_offset!=0x318||s->r607_stage!=8||!s->r607_work.pointer)return GH_SCENE_ARGUMENT;*pc=0;return GH_SCENE_OK;}

static int room_r606_actor(gh_game_services*s,uint8_t stamp,gh_game_title_player**out,uint32_t*pc)
{if(gh_enemy_manager_get_00290868(s->b.init,stamp,out)){*pc=0x295978;return 1;}return 0;}
static int room_r606_drop(gh_game_services*s,uint8_t stamp,uint32_t kind,uint32_t*pc)
{gh_game_title_player*a=NULL;if(room_r606_actor(s,stamp,&a,pc))return 1;if(a){if(!a->view.bytes||a->view.size<0x564){*pc=0x295e38;return 1;}w32(a->view.bytes+0x560,kind);}return 0;}
static int room_r606_setup(gh_game_services*s,uint8_t*cursor,uint32_t*pc)
{
 if(u32(s->room_state.active+4)&0x80000000u){while(*cursor<14){if(room_script_release_stamp(s,*cursor,pc))return 1;++*cursor;}return 0;}
 if(!*cursor){if(room_r606_drop(s,6,0x3d9,pc))return 1;*cursor=1;}
 if(*cursor==1){if(gh_enemy_ems_set_stamp_radar_type_00295ee0(s->enemies,s->b.init,6,4,pc))return 1;*cursor=2;}
 if(*cursor==2){if(room_r606_drop(s,14,0x3d0,pc))return 1;*cursor=3;}
 if(*cursor==3){int dead;if(room_enemy_stamp_dead(s,14,&dead,pc))return 1;
  if(!dead){/* Original message1002 is bound to the real EMA2, stored at
             * work+8 and watched by1500. No zero-position fake area. */
   *pc=0x1428;return 1;}*cursor=14;}
 return 0;
}
static int room_r606_wait(gh_game_services*s,unsigned id,uint32_t*pc)
{for(;;){int hit;if(room_script_area_hit(s,id,&hit,pc))return 1;if(hit)return 0;if(room_script_sleep(s,1,pc))return 1;}}
static void room_r606_guard(void*context,int32_t arg)
{
 gh_game_services*s=context;uint32_t*pc=&s->r606_frontier;
 if(arg!=-1||!s->r606_work.pointer){*pc=0x388;return;}
 if(room_r606_wait(s,7,pc))return;int dead;if(room_enemy_stamp_dead(s,3,&dead,pc)||dead)return;
 if(gh_enemy_ems_start_stamp_action_00295ce8(s->enemies,s->b.init,3,pc))return;
 (void)room_set_area_enabled(s,7,0,pc);
}
static void room_r606_escapees(void*context,int32_t arg)
{
 gh_game_services*s=context;uint32_t*pc=&s->r606_frontier;
 if(arg!=-1||!s->r606_work.pointer){*pc=0x428;return;}
 const uint32_t drops[]={0x3d6,0x3d0,0x3d7};
 for(unsigned i=0;i<3;i++){gh_game_title_player*a=NULL;float pos[4]={0,0,0,1};if(room_r606_actor(s,(uint8_t)(10+i),&a,pc))return;
  if(a){if(!a->view.alias_f0){*pc=0x295ab8;return;}memcpy(pos,a->view.alias_f0,12);if(gh_enemy2a2_set_escape_position_00289038(a,pos)){*pc=0x2961d0;return;}}
  if(room_r606_drop(s,(uint8_t)(10+i),drops[i],pc))return;
 }
 for(;;){unsigned count=0;for(uint8_t stamp=5;stamp<10;stamp++){int dead;if(room_enemy_stamp_dead(s,stamp,&dead,pc))return;count+=!!dead;}if(count==5)break;if(room_script_sleep(s,1,pc))return;}
 for(uint8_t stamp=10;stamp<13;stamp++){gh_game_title_player*a=NULL;if(room_r606_actor(s,stamp,&a,pc))return;
  if(a){*pc=0x296180;return;} /* Original StartEscape, not a death flag. */
 }
 /* No living/null-safe wrapper remains to receive an escape message. */
}
static void room_r606_shield(void*context,int32_t arg)
{
 gh_game_services*s=context;uint32_t*pc=&s->r606_frontier;
 if(arg!=-1||!s->r606_work.pointer){*pc=0x668;return;}
 for(;;){int hit;if(room_script_area_hit(s,4,&hit,pc))return;if(hit)break;
  for(uint8_t stamp=7;stamp<10;stamp++){gh_game_title_player*a=NULL;if(room_r606_actor(s,stamp,&a,pc))return;
   if(a){if(!a->view.bytes||a->view.size<0x550){*pc=0x295b80;return;}w32(a->view.bytes+0x54c,0x42700000);}
   if(gh_enemy_ems_set_stamp_lock_off_00295c10(s->b.init,stamp,1,pc))return;
  }if(room_script_sleep(s,1,pc))return;
 }
 if(room_set_area_enabled(s,4,0,pc)||room_script_sleep(s,60,pc)||room_wait_event_start_ok_002c3e88(s,pc))return;
 *pc=0x780; /* Original kind0 soft event, three mode3 Gotos, cameraA00. */
}
static void room_r606_ambush(void*context,int32_t arg)
{
 gh_game_services*s=context;uint32_t*pc=&s->r606_frontier;
 if(arg!=-1||!s->r606_work.pointer){*pc=0x848;return;}
 if(room_r606_wait(s,0,pc)||room_script_spawn_stamp(s,13,pc)||gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies,s->b.init,13,0,pc))return;
 *pc=0x296130; /* clearNoMove, setNoLost and the original cameraA01 follow. */
}
static void room_r606_reentry(void*context,int32_t arg)
{
 gh_game_services*s=context;uint32_t*pc=&s->r606_frontier;
 if(arg!=-1||!s->r606_work.pointer){*pc=0xaa0;return;}
 if(room_r606_wait(s,5,pc)||room_script_sleep(s,30,pc))return;
 for(uint8_t stamp=16;stamp<18;stamp++)if(gh_enemy_ems_start_stamp_action_00295ce8(s->enemies,s->b.init,stamp,pc)||room_script_enemy_goto(s,stamp,NULL,pc))return;
 for(;;){unsigned dead=0;for(uint8_t stamp=16;stamp<18;stamp++){int d;if(room_enemy_stamp_dead(s,stamp,&d,pc))return;dead+=!!d;}
  int hit;if(room_script_area_hit(s,5,&hit,pc)||!hit||dead)return;
  if(room_script_sleep(s,1,pc))return;
 }
}
static void room_r606_area_body(gh_game_services*s,int32_t rel,uint32_t*pc)
{
 if(rel==0xbd8){
  if(u32(s->room_state.active+4)&0x80000000u)return;
  int32_t keys;memcpy(&keys,s->b.save.bytes+0x6c,4);
  if(keys<=0){*pc=0xc4c;return;} /* execUpCut1000, no consumption. */
  if(room_r100_program_se(s,0x14,pc))return;
  *pc=0xc98; /* execUpCut1001 precedes key--/flag80000000/reset1. */
  return;
 }
 if(rel!=0xd00){*pc=(uint32_t)rel;return;}
 if(!s->b.sound_control){*pc=0x2d0ab8;return;}s->b.sound_control->bgm_state_13c=0;
 uint8_t cursor=0;if(room_r606_setup(s,&cursor,pc)||room_r100_checkpoint(s,pc)||room_set_area_enabled(s,6,0,pc)||room_schedule_minus_one(s,room_r606_reentry,pc))return;
 /* 2C2FD8 ->2C3058 compares identities before dereferencing a target.
  * The original no-match branch returns without changing the list. */
 gh_at_native_unit u;if(gh_scene_at_first_unit_002c30c0(&s->scene_at,&u)){*pc=0x2c2fd8;return;}
 size_t n=0,limit=gh_scene_at_native_unit_count(&s->scene_at);const void*embedded=(uint8_t*)s->r606_work.pointer+0x290;
 while(u.bytes){if(++n>limit||u.bytes==embedded){*pc=0x2c2fd8;return;}gh_at_native_unit next;if(gh_scene_at_next_unit_002c30c8(&s->scene_at,u,&next)){*pc=0x2c2fd8;return;}u=next;}
}
static void room_r606_area_task(void*context,int32_t rel)
{gh_game_services*s=context;uint32_t pc=0;room_r606_area_body(s,rel,&pc);if(pc&&!s->r606_frontier)s->r606_frontier=pc;}
static int room_r606_unit(gh_game_services*s,const void*identity,gh_at_native_unit*out)
{
 if(!s||!s->b.work||s->b.work->room!=0x606||s->r606_stage!=9||!s->r606_work.pointer)return 1;
 static const uint8_t id[]={1,6};for(unsigned i=0;i<2;i++){if(gh_scene_at_find_id_002c3118(&s->scene_at,id[i],out))return 1;
  if(!out->bytes||out->bytes!=identity)continue;const uint8_t*p=out->bytes;
  return out->size!=0x9c||!(p[0x34]&1)||p[0x35]!=(i?0:1)||p[0x36]!=id[i]||p[0x37]||p[0x39]!=4||p[0x3a]!=(i?0:0x20)||p[0x3b]!=(i?1:8)||u32(p+0x3c)!=(i?0xd00u:0xbd8u)||u32(p+0x40)||p[0x44]!=0xff;
 }return 1;
}
gh_scene_at_status gh_game_services_r606_area_dispatch(void*context,uint32_t entry,gh_at_native_unit area,uint8_t trigger,int*returned,uint32_t*pc)
{
 gh_game_services*s=context;if(!s||!pc||!returned)return GH_AT_ARGUMENT;*pc=0x2c2138;gh_at_native_unit u;
 if(entry!=0x2c2138||room_r606_unit(s,area.bytes,&u)||u.bytes[0x36]!=6||u.handle!=area.handle||u.size!=area.size||!(trigger&1))return GH_AT_UNSUPPORTED;
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};int32_t slot;
 if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r606_area_task,s,0xd00,&slot,pc))return GH_AT_UNSUPPORTED;
 if(slot>=0)w32(scene.bytes+0x58+(size_t)slot*8,trigger);*returned=1;*pc=0;return GH_AT_OK;
}
gh_scene_at_status gh_game_services_r606_action_offer(void*context,const gh_scene_at_task_request*r,uint32_t*pc)
{
 gh_game_services*s=context;if(!s||!r||!pc)return GH_AT_ARGUMENT;
 if(r->entry_address==0x2c2078)return gh_game_services_stage2_action_offer(context,r,pc);
 *pc=0x1f7858;gh_at_native_unit u;
 if(r->entry_address!=0x2c2138||r->argument_mode!=2||r->raw_argument||room_r606_unit(s,r->unit.bytes,&u)||u.bytes[0x36]!=1||u.handle!=r->unit.handle||u.size!=r->unit.size||r->group!=u.bytes[0x39]||r->mode!=u.bytes[0x3a])return GH_AT_UNSUPPORTED;
 const gh_action_set_request q={.priority=r->group,.life=r->mode,.callback_id=r->entry_address,.argument=u.bytes,.kind=2};int emitted;unsigned index;
 if(gh_action_button_set_001f7858(&s->action_buttons,&q,&emitted,&index,pc))return GH_AT_UNSUPPORTED;return GH_AT_OK;
}
gh_action_step_status gh_game_services_r606_area_action(void*context,uint32_t entry,void*argument,uint32_t*pc)
{
 gh_game_services*s=context;if(!s||!pc)return GH_ACTION_STEP_ARGUMENT;*pc=entry;gh_at_native_unit u;
 if(entry!=0x2c2138||room_r606_unit(s,argument,&u)||u.bytes[0x36]!=1)return GH_ACTION_STEP_UNSUPPORTED;
 if(gh_scenario_clear_pad_0031b410(s->b.work)){*pc=0x31b410;return GH_ACTION_STEP_CALLEE;}
 w32((uint8_t*)s->b.work+8,0);w32(u.bytes+0x50,u32(u.bytes+0x50)|0x02000000u);
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};int32_t slot;
 if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r606_area_task,s,0xbd8,&slot,pc))return GH_ACTION_STEP_CALLEE;
 if(slot>=0)w32(scene.bytes+0x58+(size_t)slot*8,u.handle);*pc=0;return GH_ACTION_STEP_OK;
}
/* Shared original cEmWrap::CkActive295F28 decoder is defined below. */
/* CoreSave1FABB0: inspect at most six enabled roulette slots. */
static int room_script_god_item_num(const gh_game_services*s,unsigned*out,uint32_t*pc)
{
 if(!s->b.save.bytes||s->b.save.size<0x157){*pc=0x1fabb0;return 1;}
 unsigned count=0,slots=s->b.save.bytes[0x156];if(slots>6)slots=6;
 for(unsigned i=0;i<slots;i++)if(s->b.save.bytes[0xa8+i])count++;
 *out=count;return 0;
}
/* R604 REL1A0/2C0/350. No substitute arm or Zippo object. */
static void room_r604_boss(void*context,int32_t arg)
{
 gh_game_services*s=context;uint32_t*pc=&s->r604_frontier;
 if(arg!=-1||!s->r604_work.pointer){*pc=0x878;return;}
 gh_game_title_player*actor=NULL;
 if(gh_enemy_ems_set_002952d0(s->enemies,&s->r604_set,0,&actor,pc)){if(!*pc)*pc=0x2952d0;return;}
 /* cEmWrap::setDropItem re-queries the canonical stamp and skips NULL. */
 if(gh_enemy_manager_get_00290868(s->b.init,0,&actor)){*pc=0x295e38;return;}
 if(actor){uint32_t handle;
  if(gh_enemy_ems_handle_for_actor(s->enemies,actor,&handle)||!handle||!actor->view.bytes||actor->view.size<0x564){*pc=0x295e38;return;}
  w32(actor->view.bytes+0x560,0xa23);
 }
 /* Original8D4 setNoLost is274140 OR1000 into16D4 on the real actor. */
 if(!actor){*pc=0x8d4;return;}
 const gh_actor_model*model=gh_enemy_ems_cem00_take_model(s->enemies,&actor->view);
 if(!model||!gh_enemy225_is_r604_entry(&model->enemy_entry->request,0x604)||gh_enemy_set_no_lost_00274140(model,pc)){if(!*pc)*pc=0x274140;return;}
 if(room_script_wait_area(s,2,pc)||room_wait_event_start_ok_002c3e88(s,pc))return;
 gh_soft_event_start start={0};
 if(room_r100_start_soft(s,&start,0,pc))return;
 if(!s->b.sound_control){*pc=0x2d0ab8;return;}s->b.sound_control->bgm_state_13c=1;
 if(gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies,s->b.init,0,0,pc))return;
 gh_room_camera_start camera={0};
 /* Original REL23F8 contains A08, a 90-frame room camera motion. */
 if(room_r100_set_camera(s,&camera,"A08",pc)||room_script_sleep(s,15,pc))return;
 int active;if(room_r802_active(s,0,&active,pc))return;
 if(!active){
  static const uint32_t point_bits[3]={0xbd8f5c29u,0xc0c66666u,0xc3283333u};
  float point[3];memcpy(point,point_bits,sizeof(point));
  if(gh_enemy_ems_set_stamp_goto_timed_00295f80(s->enemies,s->b.init,0,point,2,0,0x497423feu,pc))return;
 }
 if(room_script_wait_camera(s,pc))return;
 gh_soft_event_end end={0};if(room_r100_end_live_soft(s,&end,pc))return;
 unsigned maximum;if(room_script_god_item_num(s,&maximum,pc))return;int used=0;
 for(;;){
  int dead;if(room_enemy_stamp_dead(s,0,&dead,pc))return;if(dead)break;
  if(!used){unsigned current;if(room_script_god_item_num(s,&current,pc))return;
   if(s->b.init->heat[0x10]||current<maximum)used=1;if(maximum<current)maximum=current;}
  if(room_script_sleep(s,1,pc))return;
 }
 *pc=0xa60; /* Actual getPos and later dynamicAT4 registration remain pending. */
}
static void room_r604_message(void*context,int32_t arg)
{
 gh_game_services*s=context;uint32_t*pc=&s->r604_frontier;
 if(arg!=-1||!s->r604_work.pointer){*pc=0xd20;return;}
 if(room_script_wait_area(s,7,pc)||room_wait_event_start_ok_002c3e88(s,pc))return;
 *pc=0xd7c; /* original startSoftEvent before A03 camera */
}
static gh_scene_status room_r604_exit(void*context,uint32_t*pc)
{const gh_game_services*s=context;if(!s||!pc||s->module.room!=0x604||s->module.end_offset!=0x350)return GH_SCENE_ARGUMENT;*pc=0;return GH_SCENE_OK;}
static gh_scene_status room_r604_init(void*context,uint32_t*pc)
{
 gh_game_services*s=context;if(!s||!pc||!s->b.work||s->b.work->room!=0x604||!s->module.bound||s->module.room!=0x604||s->module.init_offset!=0x1a0||!s->b.assets||!s->b.assets->heap||!s->b.init||!s->room_state.active||s->room_state.size<8)return GH_SCENE_ARGUMENT;
 *pc=0;if(!s->r604_work.pointer){if(gh_heap_allocate(s->b.assets->heap,0xa0,16,&s->r604_work)){*pc=0x30f550;return GH_SCENE_CALLEE;}s->r604_stage=1;}
 if(s->r604_stage==1){if(!(u32(s->room_state.active+4)&0x80000000u)){*pc=0x390;s->frontier_module_code=64;return GH_SCENE_UNSUPPORTED;}s->r604_stage=2;}
 while(s->r604_stage<6){const unsigned phase=s->r604_stage;gh_om_object*lever=NULL;
  if(room_r206_find(s,(phase==2||phase==4)?"Lever01":"Lever02",0x34f,&lever,pc))return GH_SCENE_CALLEE;
  if(lever){
   if(phase<4){const uint32_t a=phase==2?0x3f860a92u:0xbfc90fdbu,b=phase==2?0xbf860a92u:0;float open,close;memcpy(&open,&a,4);memcpy(&close,&b,4);
    if(gh_om34f_set_angles_001a4fe0(lever,open,close,pc)||(phase==2?gh_om34f_close_fix_001a4e88(lever,pc):gh_om34f_open_fix_001a4e00(lever,pc)))return GH_SCENE_CALLEE;
   }else if(gh_om34f_set_lock_001a4f28(lever,1,pc))return GH_SCENE_CALLEE;
  }s->r604_stage++;
 }
 if(s->r604_stage==6){gh_om_object*arm=NULL;if(room_r206_find(s,"arm",0x42b,&arm,pc))return GH_SCENE_CALLEE;
  if(arm){uint32_t changed;if(gh_collision_scroll_set_enabled_001332d0(&s->scene_tables,&s->r100.collision,"EX_WAL02",1,&changed)){*pc=0x1332d0;return GH_SCENE_CALLEE;}if(gh_ol2b_control(arm,0x1804f8,pc))return GH_SCENE_CALLEE;}
  s->r604_stage=7;
 }
 if(s->r604_stage==7){if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,10,1,pc))return GH_SCENE_CALLEE;s->r604_stage=8;}
 if(s->r604_stage==8){if(gh_r100_scroll_layer_alpha_002db318(&s->pools,&s->meshes,10,1,pc))return GH_SCENE_CALLEE;s->r604_stage=9;}
 static const char*collisions[]={"EX_FLR01","EX_WAL01","ST_WAL01"};
 while(s->r604_stage<12){const unsigned i=s->r604_stage-9;uint32_t changed;
  if(gh_collision_scroll_set_enabled_001332d0(&s->scene_tables,&s->r100.collision,collisions[i],i<2,&changed)){*pc=0x1332d0;return GH_SCENE_CALLEE;}s->r604_stage++;
 }
 if(s->r604_stage==12){while(s->r604_release_cursor<3){if(room_script_release_stamp(s,(uint8_t)(s->r604_release_cursor+1),pc))return GH_SCENE_CALLEE;s->r604_release_cursor++;}s->r604_stage=13;}
 if(s->r604_stage==13){if(room_schedule_minus_one(s,room_r604_boss,pc))return GH_SCENE_CALLEE;s->r604_stage=14;}
 if(s->r604_stage==14){if(!(u32(s->room_state.active+4)&0x40000000u)&&room_schedule_minus_one(s,room_r604_message,pc))return GH_SCENE_CALLEE;s->r604_stage=15;}
 while(s->r604_stage<17){const int green=s->r604_stage==15;gh_om_object*casket=NULL;
  if(room_r206_find(s,green?"CasketG":"CasketR",green?0x3dc:0x3da,&casket,pc))return GH_SCENE_CALLEE;
  if(casket)w32(casket->view.bytes+0x560,green?0x3d0:0xa3a);s->r604_stage++;
 }
 if(s->r604_stage==17){s->scenario_exit=(gh_scene_hook){GH_SCENE_HOOK_NATIVE,room_r604_exit,s};w32(s->scenario_scalar+0xec,0x350);w32(s->scenario_scalar+0xf0,0);s->r604_stage=18;}
 return GH_SCENE_OK;
}
static gh_scene_status room_r604_move(void*context,uint32_t*pc)
{
 gh_game_services*s=context;if(!s||!pc||!s->module.bound||s->module.room!=0x604||s->module.move_offset!=0x2c0||s->r604_stage!=18||!s->r604_work.pointer)return GH_SCENE_ARGUMENT;
 *pc=0;if(u32((uint8_t*)s->b.work+0x5ec)&0x20000000u)return GH_SCENE_OK;
 gh_om_object*arm=NULL;if(room_r206_find(s,"arm",0x42b,&arm,pc))return GH_SCENE_CALLEE;
 if(arm){int state;if(gh_ol2b_get_state_00180688(arm,&state,pc))return GH_SCENE_CALLEE;if(state!=1)return GH_SCENE_OK;}
 /* Original15E0 absent-arm getState is1, then16F0 tests Zippo.isFire.
  * A missing Zippo returns0; the work counter is not initialized or reset. */
 gh_om_object*zippo=NULL;if(room_r206_find(s,"Zippo",0x42c,&zippo,pc))return GH_SCENE_CALLEE;
 if(zippo){int fire;if(gh_ol2c_fire_flag(zippo,0,&fire,pc))return GH_SCENE_CALLEE;if(fire){*pc=0x310;s->frontier_module_code=64;return GH_SCENE_UNSUPPORTED;}}
 return GH_SCENE_OK;
}

static gh_scene_status room_r606_exit(void*context,uint32_t*pc)
{const gh_game_services*s=context;if(!s||!pc||s->module.room!=0x606||s->module.end_offset!=0x2c0)return GH_SCENE_ARGUMENT;*pc=0;return GH_SCENE_OK;}
static gh_scene_status room_r606_init(void*context,uint32_t*pc)
{
 gh_game_services*s=context;if(!s||!pc||!s->b.work||s->b.work->room!=0x606||!s->module.bound||s->module.room!=0x606||s->module.init_offset!=0x1a0||!s->b.assets||!s->b.assets->heap||!s->b.init||!s->room_state.active||s->room_state.size<8||!s->b.save.bytes||s->b.save.size<GH_CORE_SAVE_BYTES)return GH_SCENE_ARGUMENT;
 *pc=0;if(!s->r606_work.pointer){if(gh_heap_allocate(s->b.assets->heap,0x32c,16,&s->r606_work)){*pc=0x30f550;return GH_SCENE_CALLEE;}s->r606_stage=1;}
 if(s->r606_stage==1){if(room_r606_setup(s,&s->r606_cursor,pc)){s->frontier_module_code=*pc<0x100000?55:0;return GH_SCENE_UNSUPPORTED;}s->r606_stage=2;}
 while(s->r606_stage<6){const gh_native_task_entry fresh[]={room_r606_shield,room_r606_escapees,room_r606_guard,room_r606_ambush};
  if(u32(s->room_state.active+4)&0x80000000u){if(room_schedule_minus_one(s,room_r606_reentry,pc))return GH_SCENE_CALLEE;s->r606_stage=6;}
  else {if(room_schedule_minus_one(s,fresh[s->r606_stage-2],pc))return GH_SCENE_CALLEE;s->r606_stage++;}}
 while(s->r606_stage<8){if(!(u32(s->room_state.active+4)&0x80000000u)){const room_area_callback row={s->r606_stage==6?1:6,s->r606_stage==6?0xbd8:0xd00,0};uint8_t cursor=1;gh_scene_status e=bind_room_area_callbacks(s,&row,1,&cursor,pc);if(e)return e;}s->r606_stage++;}
 if(s->r606_stage==8){s->scenario_exit=(gh_scene_hook){GH_SCENE_HOOK_NATIVE,room_r606_exit,s};w32(s->scenario_scalar+0xec,0x2c0);w32(s->scenario_scalar+0xf0,0);s->r606_stage=9;}
 return GH_SCENE_OK;
}
static gh_scene_status room_r606_move(void*context,uint32_t*pc)
{const gh_game_services*s=context;if(!s||!pc||!s->module.bound||s->module.room!=0x606||s->module.move_offset!=0x2b8||s->r606_stage!=9||!s->r606_work.pointer)return GH_SCENE_ARGUMENT;*pc=0;return GH_SCENE_OK;}

static int room_r600_error(gh_game_services*s,uint32_t*pc,uint32_t at)
{*pc=at;s->frontier_module_code=at<0x100000?53:0;return 1;}
static int room_r600_gate(gh_game_services*s,unsigned mode,uint32_t*pc)
{
 gh_om_object *door[2];
 if(room_r206_find(s,"gate02",0x42d,door,pc)||room_r206_find(s,"gate01",0x42d,door+1,pc))return 1;
 if(!door[0]||!door[1])return 0;
 for(unsigned i=0;i<2;i++)if(gh_ol2d_registered_owner(&door[i]->initialization->model,NULL)!=door[i])return room_r600_error(s,pc,0x14fd98);
 if(mode>1)return 0; /* REL1888 has no mode2 command. */
 if(!mode&&room_r100_program_se(s,0xb9,pc))return 1;
 if(!mode)for(unsigned i=0;i<2;i++)if(gh_om_door_set_lock_001bd178(&door[i]->initialization->geometry_state,0))return room_r600_error(s,pc,0x1bd178);
 for(unsigned i=0;i<2;i++){
  gh_scene_placement_status e=mode?gh_om_door_set_close_001bd120(&door[i]->initialization->geometry_state):
   gh_om_door_set_open_001bcfb0(&door[i]->initialization->geometry_state,i?0:1,0);
  if(e)return room_r600_error(s,pc,mode?0x1bd120:0x1bcfb0);
 }
 for(unsigned i=0;i<2;i++)if(gh_om_door_set_lock_001bd178(&door[i]->initialization->geometry_state,1))return room_r600_error(s,pc,0x1bd178);
 return 0;
}
static int room_r600_wait_area(gh_game_services*s,unsigned id,uint32_t*pc)
{
 for(;;){int hit;if(room_script_area_hit(s,id,&hit,pc))return 1;if(hit)return 0;
  if(room_script_sleep(s,1,pc))return 1;}
}
static void room_r600_wave(void*context,int32_t arg)
{
 gh_game_services*s=context;uint32_t*pc=&s->r600_frontier;
 if(arg!=-1||!s->r600_work.pointer){*pc=0xd18;return;}
 /* REL0DA0 next reads all eight original enemy positions and area4.
  * Leave this authored reinforcement sequence explicit until recovered. */
 *pc=0xda0;
}
static void room_r600_checkpoint2(void*context,int32_t arg)
{
 gh_game_services*s=context;uint32_t*pc=&s->r600_frontier;
 if(arg!=-1||!s->r600_work.pointer){*pc=0xc40;return;}
 if(room_r600_wait_area(s,2,pc)||room_set_area_enabled(s,2,0,pc))return;
 w32(s->room_state.active+4,u32(s->room_state.active+4)|0x80000000u);
 if(room_r100_checkpoint(s,pc))return;
 (void)room_schedule_minus_one(s,room_r600_wave,pc);
}
static void room_r600_checkpoint8(void*context,int32_t arg)
{
 gh_game_services*s=context;uint32_t*pc=&s->r600_frontier;
 if(arg!=-1||!s->r600_work.pointer){*pc=0x1310;return;}
 if(room_r600_wait_area(s,8,pc)||room_set_area_enabled(s,8,0,pc))return;
 w32(s->room_state.active+4,u32(s->room_state.active+4)|0x40000000u);
 (void)room_r100_checkpoint(s,pc);
}
static void room_r600_outer_guards(void*context,int32_t arg)
{
 gh_game_services*s=context;uint32_t*pc=&s->r600_frontier;
 if(arg!=-1||!s->r600_work.pointer){*pc=0x658;return;}
 if(room_r600_wait_area(s,6,pc))return;
 if(gh_enemy_ems_start_stamp_action_00295ce8(s->enemies,s->b.init,0x3d,pc))return;
 /* REL0708 is SeCall(2,69,GetEm(3D),NULL,NULL,0,0,0),
  * not the unrelated unbound global voice overload. */
 *pc=0x708;
}
static int room_r600_active(gh_game_services*s,uint8_t stamp,int*out,uint32_t*pc)
{
 gh_game_title_player*actor=NULL;*out=0;
 if(gh_enemy_manager_get_00290868(s->b.init,stamp,&actor)){*pc=0x295978;return 1;}
 if(!actor||actor->view.original_vtable214!=0x4479c8)return 0;
 if(!actor->view.bytes||actor->view.size<0x16d4){*pc=0x26ecc0;return 1;}
 *out=!!(u32(actor->view.bytes+0x16d0)&2u);return 0;
}
static void room_r600_entry(void*context,int32_t arg)
{
 gh_game_services*s=context;uint32_t*pc=&s->r600_frontier;
 if(arg!=-1||!s->r600_work.pointer){*pc=0x7f8;return;}
 if(room_r600_wait_area(s,0,pc)||room_set_area_enabled(s,0,0,pc))return;
 for(uint8_t stamp=0;stamp<2;stamp++){
  int active;if(room_r600_active(s,stamp,&active,pc))return;
  if(active)continue;
  if(gh_enemy_ems_start_stamp_action_00295ce8(s->enemies,s->b.init,stamp,pc))return;
  gh_game_title_player*actor=NULL;float position[3]={0};
  if(gh_enemy_manager_get_00290868(s->b.init,stamp,&actor)){*pc=0x295978;return;}
  if(actor){if(!actor->view.alias_f0){*pc=0x295a08;return;}memcpy(position,actor->view.alias_f0,12);}
  if(gh_enemy_ems_set_stamp_goto_timed_00295f80(s->enemies,s->b.init,stamp,position,2,0,0x497423fe,pc))return;
 }
 for(;;){int dead[2],hit;
  if(room_enemy_stamp_dead(s,0,dead,pc)||room_enemy_stamp_dead(s,1,dead+1,pc)||room_script_area_hit(s,5,&hit,pc))return;
  if((dead[0]&&dead[1])||hit)break;
  if(room_script_sleep(s,1,pc))return;
 }
 if(u32(s->room_state.active+4)&0x80000000u)return;
 if(room_wait_event_start_ok_002c3e88(s,pc))return;
 /* REL09A4 starts the first scripted camera/reinforcement soft event. */
 *pc=0x9a4;
}
static void room_r600_action_enable(void*context,int32_t arg)
{
 gh_game_services*s=context;uint32_t*pc=&s->r600_frontier;
 if(arg!=-1||!s->r600_work.pointer){*pc=0x1c50;return;}
 for(;;){int enable;if(room_player_attack_action_enabled(s,&enable,pc))return;
  if(room_set_area_enabled(s,11,enable,pc)||room_script_sleep(s,1,pc))return;
 }
}
static int room_exec_up_cut_sync_002c40c8(gh_game_services *, uint16_t, const char *, uint32_t *);
/* R600 REL1F88 counts the actual canonical list, including 2A0..2FF;
 * this is the original byte614==1 predicate, not an enemy/death counter. */
static int room_r600_escaping(gh_game_services *s, unsigned *count, uint32_t *pc)
{
  const gh_game_init_state *init = s->b.init;
  *count = 0;
  if (!init || !init->enemy_top)
    return 0;
  unsigned index = 0;
  while (index < 64 && init->enemy_top != init->enemies + index * 20)
    index++;
  uint64_t visited = 0;
  while (index != UINT8_MAX) {
    if (index >= 64 || (visited & (UINT64_C(1) << index))) {
      *pc = 0x1f88;
      return 1;
    }
    visited |= UINT64_C(1) << index;
    const gh_game_title_player *actor = init->enemy_actors[index];
    index = init->enemy_next[index];
    if (!actor)
      continue;
    if (!actor->view.bytes || actor->view.size < 0x615) {
      *pc = 0x1f88;
      return 1;
    }
    const uint8_t *p = actor->view.bytes;
    const unsigned kind = p[0x2fe] | (unsigned)p[0x2ff] << 8;
    if (kind >= 0x200 && kind < 0x300 && p[0x614] == 1)
      (*count)++;
  }
  return 0;
}
/* Original OM53 1A7EC0/1A7F20 are queue leaves. The real mount Move,
 * not this task, consumes these stamps and creates the actual passengers. */
static int room_r600_mount_registered(gh_game_services *s, gh_om_object *o)
{
  void *registered = NULL;
  if (s->r600_mount.object != o || !s->r600_work.pointer || !o || !o->runtime_created || o->runtime_kind != 0x353 || o->stage != 4 ||
      !o->registered || !o->initialization || o->initialization->stage != 4 || !o->view.bytes ||
      o->view.size < 0x62a || o->view.original_vtable214 != 0x4275c8 ||
      u32(o->view.bytes + 0x214) != 0x4275c8 || u32((uint8_t *)s->r600_work.pointer + 0x14c) != o->handle ||
      gh_room_object_lookup(&s->pools, o->handle, GH_ROOM_OBJECT_OM, &s->om_factory, &registered) ||
      registered != o || !o->resource_manager || !o->resource.file_extent_known ||
      gh_game_objects_validate_source(o->resource_manager, &o->resource.source, o->resource.bytes,
                                      o->resource.file_extent)) {
    return 0;
  }
  return 1;
}

static int room_r600_mount_queue(gh_game_services *s, unsigned stamp, int release, uint32_t *pc)
{
  gh_om_object *o = s->r600_mount.object;
  if (!room_r600_mount_registered(s, o)) {
    *pc = release ? 0x1a7f20 : 0x1a7ec0;
    return 1;
  }
  uint8_t *p = o->view.bytes;
  if (release) {
    if (p[0x612] && stamp)
      p[0x615] = (uint8_t)(p[0x615] + stamp);
    return 0;
  }
  /* 1A7EDC/1A7EE0 SLTIU and EE MULT select the original bounded index.
  * This task issues its sixteen queue writes without a coroutine yield. */
  for (unsigned i = 0; i < 16; i++) {
    const unsigned sum = (unsigned)p[0x610] + i, index = (sum < 16) * sum;
    if (p[0x600 + index] != 255)
      continue;
    p[0x600 + index] = (uint8_t)stamp;
    p[0x612] = (uint8_t)(p[0x612] + 1);
    break;
  }
  return 0; /* Original full-queue return0 is ignored by REL1578. */
}
static void room_r600_id9_reinforcements(void *context, int32_t arg)
{
  gh_game_services *s = context;
  uint32_t *pc = &s->r600_frontier;
  if (arg != -1 || !s->r600_work.pointer) {
    *pc = 0x13c8;
    return;
  }
  if (room_wait_event_start_ok_002c3e88(s, pc))
    return;
  gh_soft_event_start start = {0};
  if (room_r100_start_soft(s, &start, 0, pc) || room_r100_program_se(s, 0x34, pc))
    return;
  for (uint8_t stamp = 0x14; stamp <= 0x19; stamp++) {
    gh_enemy_ems_set_call call = {0};
    gh_game_title_player *spawned = NULL;
    if (gh_enemy_ems_set_002952d0(s->enemies, &call, stamp, &spawned, pc) ||
        gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies, s->b.init, stamp, 0, pc))
      return;
    gh_game_title_player *actor = NULL;
    float position[3] = {0};
    if (gh_enemy_manager_get_00290868(s->b.init, stamp, &actor)) {
      *pc = 0x295978;
      return;
    }
    if (actor) {
      if (!actor->view.alias_f0) {
        *pc = 0x295a08;
        return;
      }
      memcpy(position, actor->view.alias_f0, 12);
    }
    if (gh_enemy_ems_set_stamp_goto_timed_00295f80(s->enemies, s->b.init, stamp, position, 2, 0, 0x497423fe,
                                                   pc))
      return;
  }
  gh_room_camera_start camera = {0};
  if (room_r100_set_camera(s, &camera, "A02", pc))
    return;
  for (;;) {
    int ended;
    if (room_r100_camera_ended(s, &ended, pc))
      return;
    if (ended)
      break;
    if (room_script_sleep(s, 1, pc))
      return;
  }
  gh_soft_event_end end = {0};
  if (room_r100_end_live_soft(s, &end, pc))
    return;
  for (;;) {
    unsigned dead = 0;
    for (uint8_t stamp = 0x14; stamp <= 0x19; stamp++) {
      int value;
      if (room_enemy_stamp_dead(s, stamp, &value, pc))
        return;
      if (value)
        dead++;
    }
    if (dead >= 4)
      break;
    if (room_script_sleep(s, 1, pc))
      return;
  }
  if (room_wait_event_start_ok_002c3e88(s, pc))
    return;
  gh_soft_event_start second = {0};
  if (room_r100_start_soft(s, &second, 0, pc))
    return;
  for (unsigned i = 0; i < 4; i++) {
    for (unsigned stamp = 0x1b; stamp <= 0x1e; stamp++)
      if (room_r600_mount_queue(s, stamp, 0, pc))
        return;
    if (room_r600_mount_queue(s, 4, 1, pc))
      return;
  }
  gh_room_camera_start second_camera = {0};
  if (room_r100_set_camera(s, &second_camera, "A03", pc))
    return;
  for (;;) {
    int ended;
    if (room_r100_camera_ended(s, &ended, pc))
      return;
    if (ended)
      break;
    if (room_script_sleep(s, 1, pc))
      return;
  }
  gh_soft_event_end second_end = {0};
  if (room_r100_end_live_soft(s, &second_end, pc))
    return;
  static const uint8_t stamps[10] = {0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1b, 0x1c, 0x1d, 0x1e};
  for (;;) {
    unsigned dead = 0, escaping = 0;
    for (unsigned i = 0; i < 10; i++) {
      int value;
      if (room_enemy_stamp_dead(s, stamps[i], &value, pc))
        return;
      if (value)
        dead++;
    }
    if (dead == 10) {
      if (room_r600_escaping(s, &escaping, pc))
        return;
      if (!escaping)
        break;
    }
    if (room_script_sleep(s, 1, pc))
      return;
  }
  w32((uint8_t *)s->b.work + 0x5ec, u32((uint8_t *)s->b.work + 0x5ec) | 0x20000000u);
}
static void room_r600_area_body(gh_game_services*s,int32_t rel,uint32_t*pc)
{
 if(rel==0x1bd0){*pc=0x12ce20;return;} /* true pl00::lookCliff */
 if(rel!=0x1688){*pc=(uint32_t)rel;return;}
 gh_om_object*slide=NULL;
 if(room_r206_find(s,"slide01",0x429,&slide,pc))return;
 if(slide&&gh_ol29_control(slide,0,pc))return;
 if(room_set_area_enabled(s,9,0,pc))return;
 for(;;){int open=1;
  if(room_r206_find(s,"slide01",0x429,&slide,pc)||(slide&&gh_ol29_is_open_0017faf0(slide,&open,pc)))return;
  if(open)break;if(room_script_sleep(s,1,pc))return;
 }
 const uint32_t f=u32((uint8_t*)s->b.work+0x5ec);
 const uint16_t message = (f & 0x20000000u) ? 0x1002 : (f & 0x40000000u) ? 0x1001 : 0x1000;
 if (room_exec_up_cut_sync_002c40c8(s, message, NULL, pc))
   return;
 if (!(f & 0x60000000u)) {
   if (room_schedule_minus_one(s, room_r600_id9_reinforcements, pc))
     return;
   w32((uint8_t *)s->b.work + 0x5ec, u32((uint8_t *)s->b.work + 0x5ec) | 0x40000000u);
 }
 if (room_r206_find(s, "slide01", 0x429, &slide, pc) || (slide && gh_ol29_control(slide, 1, pc)))
   return;
 for (;;) {
   int open = 1;
   if (room_r206_find(s, "slide01", 0x429, &slide, pc) ||
       (slide && gh_ol29_is_open_0017faf0(slide, &open, pc)))
     return;
   if (!open)
     break;
   if (room_script_sleep(s, 1, pc))
     return;
 }
 if (room_set_area_enabled(s, 9, 1, pc))
   return;
 if (!(u32((uint8_t *)s->b.work + 0x5ec) & 0x20000000u))
   return;
 if (room_r100_program_se(s, 0x14, pc) || room_exec_up_cut_sync_002c40c8(s, 0x1003, NULL, pc))
   return;
 gh_at_native_unit unit;
 if (gh_scene_at_find_id_002c3118(&s->scene_at, 9, &unit) ||
     gh_scene_at_reset_unit_002c2808(&s->scene_at, unit)) {
   *pc = 0x2c2808;
   return;
 }
}
static void room_r600_area_task(void*context,int32_t rel)
{gh_game_services*s=context;uint32_t pc=0;room_r600_area_body(s,rel,&pc);if(pc&&!s->r600_frontier)s->r600_frontier=pc;}
static int room_r600_unit(gh_game_services*s,const void*identity,gh_at_native_unit*out)
{
 if(!s||!s->b.work||s->b.work->room!=0x600||s->r600_stage!=19||!s->r600_work.pointer)return 1;
 const unsigned ids[]={9,11};for(unsigned i=0;i<2;i++){
  if(gh_scene_at_find_id_002c3118(&s->scene_at,ids[i],out))return 1;
  if(!out->bytes||out->bytes!=identity)continue;const uint8_t*p=out->bytes;
  return out->size!=0x9c||p[0x35]!=(i?0:1)||p[0x36]!=ids[i]||p[0x37]||!(p[0x34]&1)||p[0x39]!=4||
   p[0x3a]!=(i?2:0x20)||p[0x3b]!=8||u32(p+0x3c)!=(i?0x1bd0u:0x1688u)||u32(p+0x40)||p[0x44]!=0xff;
 }return 1;
}
gh_scene_at_status gh_game_services_r600_action_offer(void*context,const gh_scene_at_task_request*r,uint32_t*pc)
{
 gh_game_services*s=context;if(!s||!r||!pc)return GH_AT_ARGUMENT;
 if(r->entry_address==0x2c2078)return gh_game_services_stage2_action_offer(context,r,pc);
 *pc=0x1f7858;gh_at_native_unit u;
 if(r->entry_address!=0x2c2138||r->argument_mode!=2||r->raw_argument||room_r600_unit(s,r->unit.bytes,&u)||u.handle!=r->unit.handle||u.size!=r->unit.size||r->group!=u.bytes[0x39]||r->mode!=u.bytes[0x3a])return GH_AT_UNSUPPORTED;
 const gh_action_set_request q={.priority=r->group,.life=r->mode,.callback_id=r->entry_address,.argument=u.bytes,.kind=2};int emitted;unsigned index;
 if(gh_action_button_set_001f7858(&s->action_buttons,&q,&emitted,&index,pc))return GH_AT_UNSUPPORTED;return GH_AT_OK;
}
gh_action_step_status gh_game_services_r600_area_action(void*context,uint32_t entry,void*argument,uint32_t*pc)
{
 gh_game_services*s=context;if(!s||!pc)return GH_ACTION_STEP_ARGUMENT;*pc=entry;gh_at_native_unit u;
 if(entry!=0x2c2138||room_r600_unit(s,argument,&u) )return GH_ACTION_STEP_UNSUPPORTED;
 if(gh_scenario_clear_pad_0031b410(s->b.work)){*pc=0x31b410;return GH_ACTION_STEP_CALLEE;}
 w32((uint8_t*)s->b.work+8,0);w32(u.bytes+0x50,u32(u.bytes+0x50)|0x02000000u);
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};int32_t slot;
 if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r600_area_task,s,(int32_t)u32(u.bytes+0x3c),&slot,pc))return GH_ACTION_STEP_CALLEE;
 if(slot>=0)w32(scene.bytes+0x58+(size_t)slot*8,u.handle);*pc=0;return GH_ACTION_STEP_OK;
}
static gh_scene_status room_r600_exit(void*context,uint32_t*pc)
{const gh_game_services*s=context;if(!s||!pc||s->module.room!=0x600||s->module.end_offset!=0x650)return GH_SCENE_ARGUMENT;*pc=0;return GH_SCENE_OK;}
/* R505 uses the original OMS ball as both an actor and a solid owner. */
static int gh_om3b0_set_collision_001b35d0(gh_om_object *o, uint32_t *pc)
{
  *pc = 0x1b35d0;
  if (!o || !o->initialization || !o->initialization->bindings || !o->initialization->bindings->solids ||
      gh_om3b0_registered_owner(&o->initialization->model, NULL) != o)
    return 1;
  const uint32_t center[3] = {0, 0x3fe00000u, 0};
  gh_collision_native_sphere *sphere = NULL;
  o->view.bytes[0x62c] = 1;
  if (gh_collision_solid_create_sphere_00134880(o->initialization->bindings->solids, &o->view,
                                                o->view.bytes + 0x80, center, 0x3fe00000u, &sphere, pc)) {
    if (!*pc)
      *pc = 0x134880;
    return 1;
  }
  *pc = 0;
  return 0;
}
static int gh_om3b0_release_collision_001b3628(gh_om_object *o, uint32_t *pc)
{
  *pc = 0x1b3628;
  if (!o || !o->initialization || !o->initialization->bindings || !o->initialization->bindings->solids ||
      gh_om3b0_registered_owner(&o->initialization->model, NULL) != o)
    return 1;
  o->view.bytes[0x62c] = 0;
  if (gh_collision_solid_release_unit_001347e8(o->initialization->bindings->solids, &o->view, pc)) {
    if (!*pc)
      *pc = 0x1347e8;
    return 1;
  }
  *pc = 0;
  return 0;
}
#include "game_services_r501_id.inc"
static int room_r501_cannon_12a0(gh_game_services *, uint32_t *);
#include "game_services_r501_scroll.inc"
static int room_stamp_pose(gh_game_services *, uint8_t, float[3], float *, uint32_t *);
#include "game_services_r501_first.inc"
#include "game_services_r501_cannon.inc"
#include "game_services_r501_move.inc"
#include "game_services_r501_entry.inc"
#include "game_services_r505_move.inc"
#include "game_services_r505_electric.inc"
#include "game_services_r505_hole.inc"

static gh_scene_status room_r505_init(void *context, uint32_t *pc)
{
  gh_game_services *s = context;
  if (!s || !pc || !s->module.bound || s->module.room != 0x505 || s->module.init_offset != 0x1a0 ||
      !s->b.work || s->b.work->room != 0x505 || !s->b.init || !s->b.assets || !s->b.assets->heap ||
      !s->room_state.active || s->room_state.size < 8)
    return GH_SCENE_ARGUMENT;
  *pc = 0;
  if (!s->r505_work.pointer) {
    if (gh_heap_allocate(s->b.assets->heap, 0x48, 16, &s->r505_work)) {
      *pc = 0x30f550;
      return GH_SCENE_CALLEE;
    }
    memset(s->r505_work.pointer, 0, 0x48);
  }
  if (!s->r505_stage) {
    gh_r100_om_view placed = {0};
    if (gh_r100_find_om_0014fd98(&s->pools, room_r100_om_view, s, "oms000", &placed, pc))
      return GH_SCENE_CALLEE;
    if (placed.identity) {
      const gh_om_object *object = room_registered_om(s, &placed);
      if (!object || !object->initialization ||
          gh_om3b0_registered_owner(&object->initialization->model, NULL) != object) {
        *pc = 0x14fd98;
        return GH_SCENE_UNSUPPORTED;
      }
      w32(s->r505_work.pointer, object->handle);
    }
    const uint8_t ids[] = {1, 3, 4};
    for (unsigned i = 0; i < 3; i++)
      if (room_set_area_enabled(s, ids[i], 0, pc))
        return GH_SCENE_CALLEE;
    unsigned count = 0;
    for (size_t i = 0; i < s->meshes.constructed_count && count < 4; ++i) {
      const gh_scene_mesh_object *root;
      if (gh_scene_meshes_object_at(&s->meshes, i, &root) || !root->allocation.pointer) {
        *pc = 0x2c5420;
        return GH_SCENE_CALLEE;
      }
      if (((const uint8_t *)root->allocation.pointer)[0x2fd] == 5)
        s->r505_scroll[count++] = root->handle;
    }
    s->r505_stage = 1;
  }
  if (s->r505_stage == 1) {
    if (room_schedule_minus_one(s, room_r505_demo, pc))
      return GH_SCENE_CALLEE;
    ++s->r505_stage;
  }
  if (s->r505_stage == 2) {
    const gh_scene_scenario_view scene = {s->scenario_scalar, sizeof(s->scenario_scalar), &s->scenario};
    int32_t slot = -1;
    if (gh_scenario_exec_002c3890(scene, s->scenario_threads, -1, room_r505_electric, s, -1, &slot, pc)) {
      if (!*pc)
        *pc = 0x2c3890;
      return GH_SCENE_CALLEE;
    }
    if (slot >= 0) {
      if ((size_t)slot >= s->scenario.capacity) {
        *pc = 0x380;
        return GH_SCENE_UNSUPPORTED;
      }
      s->scenario.records[slot].attributes |= 1;
    }
    ++s->r505_stage;
  }
  if (s->r505_stage == 3) {
    if (room_schedule_minus_one(s, room_r505_hole, pc))
      return GH_SCENE_CALLEE;
    ++s->r505_stage;
  }
  static const char *const names[] = {"EX_WAL01", "EX_FLR01"};
  while (s->r505_stage < 6) {
    uint32_t changed;
    if (gh_collision_scroll_set_enabled_001332d0(&s->scene_tables, &s->r100.collision,
                                                 names[s->r505_stage - 4], 0, &changed)) {
      *pc = 0x1332d0;
      return GH_SCENE_CALLEE;
    }
    ++s->r505_stage;
  }
  *pc = 0;
  return GH_SCENE_OK;
}

static gh_scene_status room_r505_move(void *context, uint32_t *pc)
{
  gh_game_services *s = context;
  if (!s || !pc || !s->module.bound || s->module.room != 0x505 || s->module.move_offset != 0x1d8 ||
      s->r505_stage != 6 || !s->r505_work.pointer || !s->b.work || s->b.work->room != 0x505)
    return GH_SCENE_ARGUMENT;
  *pc = 0;
  return room_r505_player(s, pc) ? GH_SCENE_CALLEE : GH_SCENE_OK;
}

static gh_scene_status room_r600_init(void*context,uint32_t*pc)
{
 gh_game_services*s=context;
 if(!s||!pc||!s->b.work||s->b.work->room!=0x600||!s->module.bound||s->module.room!=0x600||s->module.init_offset!=0x1a0||
  !s->b.assets||!s->b.assets->heap||!s->b.init||!s->room_state.active||s->room_state.size<8||!s->b.save.bytes||s->b.save.size<GH_CORE_SAVE_BYTES)return GH_SCENE_ARGUMENT;
 *pc=0;
 if(!s->r600_work.pointer){if(gh_heap_allocate(s->b.assets->heap,0x150,16,&s->r600_work)){*pc=0x30f550;return GH_SCENE_CALLEE;}s->r600_stage=1;}
 uint8_t*flags=s->room_state.active+4;uint8_t*save=s->b.save.bytes;
 if(s->r600_stage==1){s->r600_stage=((u32(flags)&0x10000000u)||(u32(save+0x130)&0x10000000u))?5:2;}
 if(s->r600_stage==2){if(gh_game_cockpit_on_scroll_00146978(s->cockpit,0x1c,0)){*pc=0x146978;return GH_SCENE_CALLEE;}s->r600_stage=3;}
 if(s->r600_stage==3){w32(save+0x130,u32(save+0x130)|0x10000000u);for(unsigned i=0;i<10;i++)if(save[0x98+i]==0x1f){save[0x98+i]=0x1c;break;}w32(flags,u32(flags)|0x10000000u);s->r600_stage=4;}
 if(s->r600_stage==4){if(room_r100_checkpoint(s,pc))return GH_SCENE_CALLEE;s->r600_stage=5;}
 if(s->r600_stage==5){
  static const uint8_t stamps[]={0,1,2,3,4,6,15,16};
  if(u32(flags)&0x80000000u)while(s->r600_cursor<8){if(room_script_release_stamp(s,stamps[s->r600_cursor],pc))return GH_SCENE_CALLEE;s->r600_cursor++;}
  s->r600_cursor=0;s->r600_stage=6;
 }
 if(s->r600_stage==6){
  static const gh_native_task_entry first[]={room_r600_outer_guards,room_r600_entry,room_r600_checkpoint2,room_r600_checkpoint8};
  static const gh_native_task_entry resumed[]={room_r600_wave,room_r600_checkpoint8};
  const uint32_t f=u32(flags);const unsigned n=!(f&0x80000000u)?4:!(f&0x40000000u)?2:0;
  while(s->r600_cursor<n){const gh_native_task_entry task=!(f&0x80000000u)?first[s->r600_cursor]:resumed[s->r600_cursor];
   if(room_schedule_minus_one(s,task,pc))return GH_SCENE_CALLEE;s->r600_cursor++;}
  s->r600_stage=7;
 }
 if(s->r600_stage==7){if(room_r600_gate(s,(u32(flags)&0xc0000000u)==0xc0000000u?2:1,pc))return GH_SCENE_CALLEE;s->r600_stage=8;}
 if(s->r600_stage==8){uint8_t*w=(uint8_t*)s->b.work;w32(w+0x5ec,u32(w+0x5ec)&~0x60000000u);s->r600_stage=9;}
 while(s->r600_stage<11){const room_area_callback row={s->r600_stage==9?9:11,s->r600_stage==9?0x1688:0x1bd0,0};uint8_t cursor=1;
  gh_scene_status e=bind_room_area_callbacks(s,&row,1,&cursor,pc);if(e)return e;s->r600_stage++;}
 if(s->r600_stage==11){if(room_schedule_minus_one(s,room_r600_action_enable,pc))return GH_SCENE_CALLEE;s->r600_stage=12;}
 if(s->r600_stage==12){gh_om_object*o=NULL;if(room_r206_find(s,"pan001",0x3dd,&o,pc))return GH_SCENE_CALLEE;if(o)w32(o->view.bytes+0x560,0xa50);s->r600_stage=13;}
 if(s->r600_stage==13){gh_om_object*o=NULL;if(room_r206_find(s,"door01",0x41d,&o,pc))return GH_SCENE_CALLEE;w32((uint8_t*)s->r600_work.pointer+0x148,o?o->handle:0);s->r600_stage=14;}
 if(s->r600_stage==14){gh_om_object*o=NULL;if(room_r206_resolve(s,u32((uint8_t*)s->r600_work.pointer+0x148),0x41d,&o,pc))return GH_SCENE_CALLEE;
  if(o){if(u32(flags)&0x20000000u){if(gh_om_retire_mark_00312708(&s->om_factory,o->handle,s->b.voices,pc))return GH_SCENE_CALLEE;}
   else if(gh_om_door2_set_close_fix_001bdce8(o,pc))return GH_SCENE_CALLEE;}s->r600_stage=15;}
 if(s->r600_stage==15){gh_om_object*o=NULL;gh_scene_placement_status e=gh_om_factory_create_0030fa98(&s->om_factory,&s->r600_mount,0x353,0xffff,&o);
  if(e){*pc=s->om_factory.frontier?s->om_factory.frontier:0x30fa98;return GH_SCENE_CALLEE;}w32((uint8_t*)s->r600_work.pointer+0x14c,o?o->handle:0);s->r600_stage=16;}
 if(s->r600_stage==16){if(s->r600_mount.object&&gh_om_factory_initialize_runtime_mount_001a7820(&s->om_factory,s->r600_mount.object)){*pc=s->om_factory.frontier?s->om_factory.frontier:0x1a7820;return GH_SCENE_CALLEE;}s->r600_stage=17;}
 if(s->r600_stage==17){gh_om_object*o=s->r600_mount.object;if(o){const uint32_t xyz[]={0x40a80000,0xc2358f5c,0x428d8a3d},yaw=0xc01e147b;
  w32(o->view.bytes+0x620,0xc2620000);memcpy(o->view.alias_f0,xyz,12);memset(o->view.bytes+0x100,0,12);w32(o->view.bytes+0x104,yaw);w32(o->view.bytes+0x628,60);}s->r600_stage=18;}
 if(s->r600_stage==18){s->scenario_exit=(gh_scene_hook){GH_SCENE_HOOK_NATIVE,room_r600_exit,s};w32(s->scenario_scalar+0xec,0x650);w32(s->scenario_scalar+0xf0,0);s->r600_stage=19;}
 return GH_SCENE_OK;
}
static gh_scene_status room_r600_move(void*context,uint32_t*pc)
{const gh_game_services*s=context;if(!s||!pc||!s->module.bound||s->module.room!=0x600||s->module.move_offset!=0x648||s->r600_stage!=19||!s->r600_work.pointer)return GH_SCENE_ARGUMENT;*pc=0;return GH_SCENE_OK;}

static int room_r702_outer(gh_game_services *s,int *outer,uint32_t *pc)
{
 const gh_title_player_view *p=&s->title_player.view;
 if(!s->title_player.ready||!p->bytes||!p->alias_f0){*pc=0x290;return 1;}
 float position[3];memcpy(position,p->alias_f0,sizeof(position));
 if(!isfinite(position[0])||!isfinite(position[2])){*pc=0x1f7eb0;return 1;}
 fenv_t saved;
 if(fegetenv(&saved)||fesetround(FE_TONEAREST)){*pc=0x1f7eb0;return 1;}
 const volatile float xx=position[0]*position[0],zz=position[2]*position[2],squared=xx+zz;
 *outer=squared>=85.0f;
 if(fesetenv(&saved)){*pc=0x1f7eb0;return 1;}
 return 0;
}
/* REL2F0 states0..2. Later states run the 0..2,3..5,6..10 waves and
 * stamp11; the first real dependency is room SetEffect(1,1,NULL,NULL,-1,-1).
 * Preserve all native waits before that request, without acknowledging it. */
#include "room_r702_performance.inc"
static void room_r702_performance(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t *pc=&s->side_encounter_frontier;
 if(arg!=-1||!s->side_encounter_work.pointer){*pc=0x2f0;return;}
 gh_at_native_unit unit;float center[3]={0};
 if(gh_scene_at_find_id_002c3118(&s->scene_at,0,&unit)||
    (unit.bytes&&gh_scene_at_center_002c0e78(unit,center))){*pc=0x2c0e78;return;}
 gh_soft_event_start start={0};
 if(room_wait_event_start_ok_002c3e88(s,pc)||room_r100_start_soft(s,&start,0,pc))return;
 const gh_event_start_bindings objects=room_soft_objects(s);
 if(gh_event_hide_scenario_objects_002c5068(&objects,0,pc)||
    room_soft_end_player(s,&s->title_player.view,pc))return;
 if(!s->b.display||!s->b.fade){*pc=0x307208;return;}
 const uint8_t *work=(const uint8_t*)s->b.work;
 const gh_screen_fade_context fade={s->b.display->screen_width,
  s->b.display->gs_y_origin,u32(work+0x564),u32(work+0x5e0)};
 if(gh_screen_fade_start_00307208(s->b.fade,&fade,0,10,0,0,0xff000000u,10)){
  *pc=0x307208;return;
 }
 /* The switch's common tail sleeps once, even when the fade is complete. */
 do{if(room_script_sleep(s,1,pc))return;}while(!(gh_screen_fade_status_00307718(s->b.fade)&4));
 if(room_soft_start_player(s,pc)||gh_event_hide_scenario_objects_002c5068(&objects,1,pc)||
    room_script_sleep(s,1,pc))return;
 gh_room_camera_start camera={0};
 if(room_r100_set_camera(s,&camera,"A01",pc))return;
 room_r702_performance_tail(s,pc);
}
static void room_r702_entry(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t *pc=&s->side_encounter_frontier;
 if(arg!=-1||!s->side_encounter_work.pointer){*pc=0x250;return;}
 for(;;){int outer;
  if(room_r702_outer(s,&outer,pc))return;
  if(outer)break;
  if(room_script_sleep(s,1,pc))return;
 }
 (void)room_schedule_minus_one(s,room_r702_performance,pc);
}
static void room_r702_exit_task(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t *pc=&s->side_encounter_frontier;
 if(arg||!s->side_encounter_work.pointer){*pc=0xf58;return;}
 const uint32_t words[]={0,0x4226ce3c,0xc28075d0};float position[3];
 memcpy(position,words,sizeof(position));
 if(room_event_begin_jump(s,0x703,position,0,0,2,0,pc)&&!*pc)*pc=0x2c4548;
}
static gh_scene_status room_r702_init(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x702||s->module.init_offset!=0x1a0||
    !s->b.work||s->b.work->room!=0x702||!s->b.assets||!s->b.assets->heap||!s->b.init||
    !s->room_state.active||s->room_state.size<0x1614)return GH_SCENE_ARGUMENT;
 *pc=0;
 if(!s->side_encounter_work.pointer&&gh_heap_allocate(s->b.assets->heap,1,16,&s->side_encounter_work)){
  *pc=0x30f550;return GH_SCENE_CALLEE;
 }
 if(!s->side_encounter_stage){w32(s->room_state.active+0x1610,0);s->side_encounter_stage=1;}
 if(s->side_encounter_stage==1){
  if(room_schedule_minus_one(s,room_r702_entry,pc))return GH_SCENE_CALLEE;
  s->side_encounter_stage=2;
 }
 if(s->side_encounter_stage==2){
  const room_area_callback row={3,0xf58,0};uint8_t cursor=1;
  gh_scene_status e=bind_room_area_callbacks(s,&row,1,&cursor,pc);if(e)return e;
  s->side_encounter_stage=3;
 }
 while(s->side_encounter_stage<6){
  if(room_set_area_enabled(s,(uint8_t)(s->side_encounter_stage-2),0,pc))return GH_SCENE_CALLEE;
  s->side_encounter_stage++;
 }
 return GH_SCENE_OK;
}
static gh_scene_status room_r702_move(void *context,uint32_t *pc)
{
 const gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x702||s->module.move_offset!=0x248||
    !s->b.work||s->b.work->room!=0x702||!s->side_encounter_work.pointer||s->side_encounter_stage!=6)
  return GH_SCENE_ARGUMENT;
 *pc=0;return GH_SCENE_OK;
}
/* RELF58 is bound to the authored type0, action-button trigger8 area. */
static int room_r702_exit_unit(gh_game_services *s,const void *identity,gh_at_native_unit *unit)
{
 if(!s->b.work||s->b.work->room!=0x702||!s->module.bound||s->module.room!=0x702||
    s->side_encounter_stage!=6||!s->side_encounter_work.pointer||
    gh_scene_at_find_id_002c3118(&s->scene_at,3,unit))return 1;
 const uint8_t *p=unit->bytes;
 return !p||p!=identity||unit->size!=0x9c||p[0x35]||p[0x36]!=3||p[0x37]||
    !(p[0x34]&1)||p[0x3b]!=8||u32(p+0x3c)!=0xf58||u32(p+0x40)||p[0x44]!=0xff;
}
gh_scene_at_status gh_game_services_r702_action_offer(void *context,
 const gh_scene_at_task_request *request,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!request||!pc)return GH_AT_ARGUMENT;
 *pc=0x1f7858;gh_at_native_unit unit;
 if(request->entry_address!=0x2c2138||request->argument_mode!=2||request->raw_argument||
    room_r702_exit_unit(s,request->unit.bytes,&unit)||request->unit.size!=unit.size||
    request->unit.handle!=unit.handle||request->group!=unit.bytes[0x39]||
    request->mode!=unit.bytes[0x3a])return GH_AT_UNSUPPORTED;
 const gh_action_set_request action={.priority=request->group,.life=request->mode,
    .callback_id=request->entry_address,.argument=unit.bytes,.kind=2};
 int emitted;unsigned index;
 if(gh_action_button_set_001f7858(&s->action_buttons,&action,&emitted,&index,pc)){
  if(!*pc)*pc=0x1f7858;return GH_AT_UNSUPPORTED;
 }
 return GH_AT_OK;
}
gh_action_step_status gh_game_services_r702_area_action(void *context,uint32_t entry,
 void *argument,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc)return GH_ACTION_STEP_ARGUMENT;
 *pc=entry;gh_at_native_unit unit;
 if(entry!=0x2c2138||room_r702_exit_unit(s,argument,&unit))return GH_ACTION_STEP_UNSUPPORTED;
 if(gh_scenario_clear_pad_0031b410(s->b.work)){*pc=0x31b410;return GH_ACTION_STEP_CALLEE;}
 w32((uint8_t*)s->b.work+8,0);w32(unit.bytes+0x50,u32(unit.bytes+0x50)|0x02000000u);
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};int32_t slot;
 if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r702_exit_task,s,0,&slot,pc)){
  if(!*pc)*pc=0x2c38d8;return GH_ACTION_STEP_CALLEE;
 }
 if(slot>=0)w32(scene.bytes+0x58+(size_t)slot*8,unit.handle);
 *pc=0;return GH_ACTION_STEP_OK;
}

/* R802 original tasks own their coroutine stack; no script bytes live in
 * the one-byte room allocation. Polling errors cannot erase another task's stop. */
static int room_r802_event_ready(gh_game_services *s,int *ready,uint32_t *pc)
{
 *ready=0;if(u32((const uint8_t*)s->b.work+0x5e4)&0x40000000u)return 0;
 const gh_title_player_view *v=&s->title_player.view;
 if(!v->bytes||v->size<0x15f8){*pc=0x12baf0;return 1;}
 *ready=(u32(v->bytes+0x15f4)&0x400u)||(!v->bytes[0x2f4]&&v->bytes[0x2f5]<4);
 return 0;
}
static int room_r802_wait_empty(gh_game_services *s,uint32_t *pc)
{
 for(;;){uint32_t live;int ready;
  if(room_live_enemy_count(s,&live)){*pc=0x278;return 1;}
  if(!live){if(room_r802_event_ready(s,&ready,pc))return 1;if(ready)return 0;}
  if(room_script_sleep(s,1,pc))return 1;
 }
}
static int room_r802_active(gh_game_services *s,uint8_t stamp,int *active,uint32_t *pc)
{
 gh_game_title_player *actor=NULL;*active=0;
 if(gh_enemy_manager_get_00290868(s->b.init,stamp,&actor)){*pc=0x295978;return 1;}
 if(!actor)return 0;
 uint32_t handle;gh_enemy_ems_live live;
 if(gh_enemy_ems_handle_for_actor(s->enemies,actor,&handle)||!handle||
    gh_enemy_ems_live_at(s->enemies,handle,&live)||live.actor!=actor||!actor->view.bytes||
    actor->view.size<0x4b0||u32(actor->view.bytes+0x4ac)!=actor->view.original_kind4ac){*pc=0x295f28;return 1;}
 if(actor->view.original_kind4ac==0x42c7f0){
  if(actor->view.size<0x16d4){*pc=0x26ecc0;return 1;}*active=(u32(actor->view.bytes+0x16d0)&2u)!=0;
 }
 return 0;
}
static int room_r802_scrolls(gh_game_services *s,unsigned group,uint32_t handles[4],uint32_t *pc)
{
 static const char *const names[2][4]={{"_23r","_23l","_23r1","_23l1"},{"_24r","_24l","_24r1","_24l1"}};
 for(unsigned i=0;i<4;i++){uint8_t *bytes;
  if(room_scroll_by_name(s,names[group][i],&bytes,pc))return 1;
  handles[i]=0;
  if(bytes)for(size_t n=0;n<s->meshes.constructed_count;n++){const gh_scene_mesh_object *o;
   if(gh_scene_meshes_object_at(&s->meshes,n,&o)){*pc=0x2c5420;return 1;}
   if(o->allocation.pointer==bytes){handles[i]=o->handle;break;}
  }
 }
 return 0;
}
static int room_r802_gate(gh_game_services *s,unsigned group,int restored,uint32_t *pc)
{
 uint32_t handles[4];if(room_r802_scrolls(s,group,handles,pc))return 1;
 /* Original1550 checks only its first r/l pair; actual R802 has all four.
  * Unresolved required siblings keep the angular call's genuine frontier. */
 if(!handles[0]||!handles[1])return 0;
 if(!handles[2]||!handles[3]){if(!restored)return 0;*pc=0x1c6988;return 1;}
 uint8_t records[4][0x160]={{0}};gh_om_sub_scroll_binding motion[4]={{0}};
 const uint32_t turn[2]={0xbfc90fdb,0x3fc90fdb};
 for(unsigned i=0;i<4;i++){
  for(unsigned off=0x50;off<=0x120;off+=16)w32(records[i]+off+12,0x3f800000);
  float rotation[3]={0};memcpy(rotation+1,turn+(i&1),4);
  if(gh_om_sub_scroll_init_rotation_001c6988(motion+i,records[i],sizeof(records[i]),&s->meshes,handles[i],45,rotation,.2f,0,pc))return 1;
 }
 if(restored){
  for(unsigned i=0;i<4;i++)if(gh_om_sub_scroll_reverse_rotation_001c7ca0(motion+i,1,pc))return 1;
  return 0;
 }
 for(unsigned i=0;i<4;i++)if(gh_om_sub_vibration_001c7d50(records[i],sizeof(records[i]),6,6,0,.5f,0,pc))return 1;
 for(;;){int moving[4];
  for(unsigned i=0;i<4;i++)if(gh_om_sub_scroll_move_001c3f38(motion+i,s->b.work->canonical_rate574,&s->b.init->random,moving+i,pc))return 1;
  if(!(moving[0]||moving[1]||moving[2]||moving[3]))return 0;
  if(room_script_sleep(s,1,pc))return 1;
 }
}
static int room_r802_collision(gh_game_services *s,unsigned layer,int enabled,uint32_t *pc)
{
 uint32_t changed;
 if(gh_collision_scroll_set_layer_enabled_00133330(&s->scene_tables,&s->r100.collision,(uint8_t)layer,enabled,&changed)){
  *pc=0x133330;return 1;
 }
 return 0;
}
static int room_r802_after_second(gh_game_services *s,uint32_t *pc)
{
 return room_r802_gate(s,1,1,pc)||room_r802_collision(s,2,0,pc);
}
static void room_r802_first_body(gh_game_services *s,int32_t arg,uint32_t *pc)
{
 if(arg!=-1||!s->side_encounter_work.pointer){*pc=0x320;return;}
 for(;;){int dead;
  if(room_enemy_stamp_dead(s,3,&dead,pc))return;if(dead==1)break;
  if(room_enemy_stamp_dead(s,4,&dead,pc))return;if(dead==1)break;
  if(room_script_sleep(s,1,pc))return;
 }
 int skip=0;
 for(uint8_t stamp=5;stamp<=7&&!skip;stamp++){int active,dead;
  if(room_r802_active(s,stamp,&active,pc))return;
  if(active){skip=1;break;}
  if(room_enemy_stamp_dead(s,stamp,&dead,pc))return;skip=dead;
 }
 if(!skip){
  gh_soft_event_start start={0};gh_soft_event_end end={0};gh_room_camera_start camera={0};
  if(room_r100_start_soft(s,&start,0,pc)||room_r100_set_camera(s,&camera,"A00",pc)||room_r100_program_se(s,0x32,pc))return;
  for(uint8_t stamp=5;stamp<=7;stamp++)if(gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies,s->b.init,stamp,0,pc))return;
  for(uint8_t stamp=5;stamp<=7;stamp++)if(room_script_enemy_goto(s,stamp,NULL,pc))return;
  if(room_script_wait_camera(s,pc)||room_r100_end_live_soft(s,&end,pc))return;
 }
 if(room_r802_wait_empty(s,pc))return;
 w32(s->room_state.active+4,u32(s->room_state.active+4)|0x80000000u);
 gh_soft_event_start start={0};gh_soft_event_end end={0};gh_room_camera_start camera={0};
 if(room_r100_start_soft(s,&start,0,pc)||room_r100_set_camera(s,&camera,"A05",pc)||
    room_r100_program_se(s,0x36,pc)||room_r802_gate(s,0,0,pc)||room_script_wait_camera(s,pc)||
    room_r100_end_live_soft(s,&end,pc)||room_r802_collision(s,1,0,pc))return;
}
static void room_r802_first(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t pc=0;room_r802_first_body(s,arg,&pc);
 if(pc&&!s->side_encounter_frontier)s->side_encounter_frontier=pc;
}
static void room_r802_second_body(gh_game_services *s,int32_t arg,uint32_t *pc)
{
 if(arg!=-1||!s->side_encounter_work.pointer){*pc=0xcc8;return;}
 if(room_r802_collision(s,1,1,pc)||room_script_sleep(s,30,pc))return;
 static const uint8_t order[]={8,9,10,13,11,14,12,15};
 gh_soft_event_start start={0};gh_soft_event_end end={0};
 if(room_r100_start_soft(s,&start,0,pc))return;
 for(unsigned i=0;i<8;i++)if(gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies,s->b.init,order[i],0,pc))return;
 if(room_r100_program_se(s,0x34,pc))return;
 static const char *const cameras[]={"A01","A02","A03"};
 for(unsigned i=0;i<3;i++){gh_room_camera_start camera={0};
  if(room_r100_set_camera(s,&camera,cameras[i],pc)||room_script_wait_camera(s,pc))return;
 }
 if(room_r100_end_live_soft(s,&end,pc))return;
 for(unsigned i=0;i<8;i++){uint32_t random;
  if(gh_game_mt_next_0030f348(&s->b.init->random,&random)){*pc=0x31cfe0;return;}
  if(room_script_sleep(s,(random&7u)+1,pc)||room_script_enemy_goto(s,order[i],NULL,pc))return;
 }
 if(room_r802_wait_empty(s,pc)||room_script_sleep(s,30,pc))return;
 w32(s->room_state.active+4,u32(s->room_state.active+4)|0x40000000u);
 start=(gh_soft_event_start){0};end=(gh_soft_event_end){0};gh_room_camera_start camera={0};
 if(room_r100_start_soft(s,&start,0,pc)||room_r100_set_camera(s,&camera,"A04",pc)||
    room_r100_program_se(s,0x36,pc)||room_r802_gate(s,1,0,pc)||room_script_wait_camera(s,pc)||
    room_r100_end_live_soft(s,&end,pc)||room_r802_collision(s,2,0,pc)||room_play_event_wait(s,0x31,pc))return;
}
static void room_r802_second(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t pc=0;room_r802_second_body(s,arg,&pc);
 if(pc&&!s->side_encounter_frontier)s->side_encounter_frontier=pc;
}
static void room_r802_start_second(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t pc=0;
 if(arg){pc=0xbb0;goto stopped;}
 w32(s->room_state.active+4,u32(s->room_state.active+4)|0x20000000u);
 if(room_set_area_enabled(s,2,0,&pc))goto stopped;
 for(uint8_t stamp=8;stamp<=15;stamp++)if(room_script_spawn_stamp(s,stamp,&pc))goto stopped;
 if(room_r100_checkpoint(s,&pc)){if(!pc)pc=0x2c05b0;goto stopped;}
 (void)room_schedule_minus_one(s,room_r802_second,&pc);
 stopped:if(pc&&!s->side_encounter_frontier)s->side_encounter_frontier=pc;
}
/* R800 REL230 stores its flag before EV8B, even if that event cannot run. */
static void room_r800_intro(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t pc=0;
 if(arg!=-1||!s->side_encounter_work.pointer){pc=0x230;goto stopped;}
 const uint32_t position[]={0x3efae148,0x3ca3d70a,0x41fa147b},angles[]={0,0x40400000,0};
 const gh_title_player_view *child=s->player_tail.active_child&&s->player_tail.child_original_return?
  &s->player_child.object.view:NULL;
 if(gh_title_player_set_script_pose_0012ce60(&s->title_player.view,child,position,angles)){pc=0x12ce60;goto stopped;}
 w32(s->room_state.active+4,u32(s->room_state.active+4)|0x80000000u);
 (void)room_play_event_wait(s,0x8b,&pc);
 stopped:if(pc&&!s->side_encounter_frontier)s->side_encounter_frontier=pc;
}
static int room_r800_mount_prefix(gh_game_services *s,uint32_t *pc)
{
 static const char *const names[]={"_8a","_8b","_8d","_8e","_8f","_8g"};uint32_t handles[6]={0};
 for(unsigned i=0;i<6;i++){uint8_t *bytes;if(room_scroll_by_name(s,names[i],&bytes,pc))return 1;
  if(bytes)for(size_t n=0;n<s->meshes.constructed_count;n++){const gh_scene_mesh_object *o;
   if(gh_scene_meshes_object_at(&s->meshes,n,&o)){*pc=0x2c5420;return 1;}
   if(o->allocation.pointer==bytes){handles[i]=o->handle;break;}
  }
 }
 for(unsigned i=0;i<6;i++)if(!handles[i])return 0; /* actual REL618..644 */
 uint8_t record[0x160]={0};gh_om_sub_scroll_binding motion={0};
 for(unsigned off=0x50;off<=0x120;off+=16)w32(record+off+12,0x3f800000);
 const float offset[]={0,6,0};
 if(gh_om_sub_scroll_init_position_001c6898(&motion,record,sizeof(record),&s->meshes,handles[0],90,offset,.2f,.2f,pc)||
    gh_om_sub_vibration_001c7d50(record,sizeof(record),6,6,1,.3f,1,pc))return 1;
 /* REL750..8D8 mounts the real player followed by the five original
  * canonical scrolls. The child shares pl00 script-position refresh. */
 const gh_title_player_view *child = s->player_tail.active_child && s->player_tail.child_original_return
                                         ? &s->player_child.object.view
                                         : NULL;
 /* Original8DC..908 always performs sixty Move/sleep calls, independent
  * of the Move return. The fade then overlaps thirty further calls. */
 for (unsigned frame = 0; frame < 60; frame++) {
   int moving;
   if (gh_om_sub_scroll_ride_001c3f38(&motion, &s->title_player.view, child, handles + 1,
                                      s->b.work->canonical_rate574, &s->b.init->random, &moving, pc))
     return 1;
   if (room_script_sleep(s, 1, pc))
     return 1;
 }
 if (!s->b.fade || !s->b.display) {
   *pc = 0x307208;
   return 1;
 }
 const uint8_t *work = (const uint8_t *)s->b.work;
 const gh_screen_fade_context fade = {s->b.display->screen_width, s->b.display->gs_y_origin,
                                      u32(work + 0x564), u32(work + 0x5e0)};
 if (gh_screen_fade_start_00307208(s->b.fade, &fade, 0, 10, 0, 0, 0xff000000u, 30)) {
   *pc = 0x307208;
   return 1;
 }
 for (unsigned frame = 0; frame < 30; frame++) {
   int moving;
   if (gh_om_sub_scroll_ride_001c3f38(&motion, &s->title_player.view, child, handles + 1,
                                      s->b.work->canonical_rate574, &s->b.init->random, &moving, pc))
     return 1;
   if (room_script_sleep(s, 1, pc))
     return 1;
 }
 /* REL95C..984: the caller ends the same live soft event and begins
  * the original room21 jump after these ninety scheduled updates. */
 return 0;
}
static void room_r800_gondola(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t pc=0;
 if(arg||!s->side_encounter_work.pointer){pc=0x328;goto stopped;}
 gh_soft_event_start start={0};gh_soft_event_end end={0};gh_room_camera_start camera={0};
 if(room_r100_start_soft(s,&start,0,&pc)||room_r100_program_se(s,0x10e,&pc)||
    room_r100_set_camera(s,&camera,"A00",&pc))goto stopped;
 const gh_title_player_view *player=&s->title_player.view;
 if(!s->title_player.ready||!player->bytes||player->size<GH_TITLE_PLAYER_BYTES||
    player->original_vtable214!=0x41d220||u32(player->bytes+0x214)!=0x41d220){pc=0x12c0d8;goto stopped;}
 player->bytes[0x2f4]=0;player->bytes[0x2f5]=0x45;player->bytes[0x2f6]=player->bytes[0x2f7]=0;
 if(room_soft_end_player(s,player,&pc))goto stopped;
 /* The original calls both leaves if either raw slot is non-null; each
  * absent-owner leaf returns immediately. Positive owners remain strict. */
 if(u32(player->bytes+0x698)){pc=0x12ac60;goto stopped;}
 if(u32(player->bytes+0x6a0)){pc=0x12b9f0;goto stopped;}
 if(room_r800_mount_prefix(s,&pc)||room_r100_end_live_soft(s,&end,&pc))goto stopped;
 const float zero[3]={0};
 if(room_event_begin_jump(s,0x21,zero,0,0,0,1,&pc)&&!pc)pc=0x2c4548;
 stopped:if(pc&&!s->side_encounter_frontier)s->side_encounter_frontier=pc;
}
static gh_scene_status room_r800_init(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x800||s->module.init_offset!=0x1a0||
    !s->b.work||s->b.work->room!=0x800||!s->b.assets||!s->b.assets->heap||!s->b.init||
    !s->room_state.active||s->room_state.size<8)return GH_SCENE_ARGUMENT;
 *pc=0;
 if(!s->side_encounter_work.pointer&&gh_heap_allocate(s->b.assets->heap,1,16,&s->side_encounter_work)){
  *pc=0x30f550;return GH_SCENE_CALLEE;
 }
 if(!s->side_encounter_stage){
  if(!(u32(s->room_state.active+4)&0x80000000u)&&room_schedule_minus_one(s,room_r800_intro,pc))return GH_SCENE_CALLEE;
  s->side_encounter_stage=1;
 }
 if(s->side_encounter_stage==1){gh_at_native_unit at;
  if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,7,&at)||
     gh_scene_at_set_jump_info_002c2750(&s->scene_at,at,0xff,0x328,0,0)){
   *pc=0x2c2750;return GH_SCENE_CALLEE;
  }
  s->side_encounter_stage=2;
 }
 return GH_SCENE_OK;
}
gh_scene_at_status gh_game_services_r800_action_offer(void *context,const gh_scene_at_task_request *r,uint32_t *pc)
{
 gh_game_services *s=context;if(!s||!r||!pc)return GH_AT_ARGUMENT;*pc=0x1f7858;
 if((r->entry_address!=0x2c2078&&r->entry_address!=0x2c2138)||r->argument_mode!=2||r->raw_argument)return GH_AT_UNSUPPORTED;
 gh_at_native_unit u;
 if(room_r800_unit(s,r->unit.bytes,r->entry_address==0x2c2138,&u,pc)||u.handle!=r->unit.handle||u.size!=r->unit.size||
    r->group!=u.bytes[0x39]||r->mode!=u.bytes[0x3a])return GH_AT_UNSUPPORTED;
 const gh_action_set_request q={.priority=r->group,.life=r->mode,.callback_id=r->entry_address,.argument=u.bytes,.kind=2};int emitted;unsigned index;
 if(gh_action_button_set_001f7858(&s->action_buttons,&q,&emitted,&index,pc)){if(!*pc)*pc=0x1f7858;return GH_AT_UNSUPPORTED;}return GH_AT_OK;
}
gh_action_step_status gh_game_services_r800_gondola_action(void *context,uint32_t entry,void *argument,uint32_t *pc)
{
 gh_game_services *s=context;if(!s||!pc)return GH_ACTION_STEP_ARGUMENT;*pc=entry;gh_at_native_unit u;
 if(entry!=0x2c2138||room_r800_unit(s,argument,1,&u,pc))return GH_ACTION_STEP_UNSUPPORTED;
 if(gh_scenario_clear_pad_0031b410(s->b.work)){*pc=0x31b410;return GH_ACTION_STEP_CALLEE;}
 w32((uint8_t*)s->b.work+8,0);w32(u.bytes+0x50,u32(u.bytes+0x50)|0x02000000u);
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};int32_t slot;
 if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r800_gondola,s,0,&slot,pc))return GH_ACTION_STEP_CALLEE;
 if(slot>=0)w32(scene.bytes+0x58+(size_t)slot*8,u.handle);*pc=0;return GH_ACTION_STEP_OK;
}

static gh_scene_status room_r802_init(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x802||s->module.init_offset!=0x1a0||
    !s->b.work||s->b.work->room!=0x802||!s->b.assets||!s->b.assets->heap||!s->b.init||
    !s->room_state.active||s->room_state.size<8)return GH_SCENE_ARGUMENT;
 *pc=0;
 if(!s->side_encounter_work.pointer&&gh_heap_allocate(s->b.assets->heap,1,16,&s->side_encounter_work)){
  *pc=0x30f550;return GH_SCENE_CALLEE;
 }
 if(!s->side_encounter_stage){
  if(!(u32(s->room_state.active+4)&0x80000000u)&&room_schedule_minus_one(s,room_r802_first,pc))return GH_SCENE_CALLEE;
  s->side_encounter_stage=1;
 }
 if(s->side_encounter_stage==1){const uint32_t flags=u32(s->room_state.active+4);
  if(!(flags&0x20000000u)){
   const room_area_callback row={2,0xbb0,0};uint8_t cursor=1;gh_scene_status e=bind_room_area_callbacks(s,&row,1,&cursor,pc);if(e)return e;
  }else if(!(flags&0x40000000u)){
   if(room_schedule_minus_one(s,room_r802_second,pc))return GH_SCENE_CALLEE;
  }else if(room_r802_after_second(s,pc))return GH_SCENE_CALLEE;
  s->side_encounter_stage=2;
 }
 return GH_SCENE_OK;
}
gh_scene_at_status gh_game_services_r802_area_dispatch(void *context,uint32_t entry,
 gh_at_native_unit area,uint8_t trigger,int *original_return,uint32_t *pc)
{
 gh_game_services *s=context;if(!s||!pc||!original_return)return GH_AT_ARGUMENT;*pc=0x2c2138;
 if(!s->b.work||s->b.work->room!=0x802||!s->module.bound||s->module.room!=0x802||
    s->side_encounter_stage!=2||!s->side_encounter_work.pointer||entry!=0x2c2138||
    !area.bytes||area.size!=0x9c||area.bytes[0x35]!=2||area.bytes[0x36]!=2||area.bytes[0x37]||
    !(area.bytes[0x34]&1)||area.bytes[0x3b]!=1||!(trigger&1)||u32(area.bytes+0x3c)!=0xbb0||
    u32(area.bytes+0x40)||area.bytes[0x44]!=0xff)return GH_AT_UNSUPPORTED;
 gh_at_native_unit canonical;if(gh_scene_at_find_id_002c3118(&s->scene_at,2,&canonical)||
    canonical.handle!=area.handle||canonical.bytes!=area.bytes)return GH_AT_UNSUPPORTED;
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};int32_t slot;
 if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r802_start_second,s,0,&slot,pc))return GH_AT_UNSUPPORTED;
 if(slot>=0)w32(scene.bytes+0x58+(size_t)slot*8,trigger);
 *original_return=1;*pc=0;return GH_AT_OK;
}

static gh_scene_status room_side_encounter_move(void *context,uint32_t *pc)
{
 const gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||!s->b.work||s->module.room!=s->b.work->room||
    !s->side_encounter_work.pointer||s->side_encounter_stage!=((s->module.room==0x602||s->module.room==0x801||s->module.room==0x806)?3:2)||
    !((s->module.room==0x800&&s->module.move_offset==0x228)||
      (s->module.room==0x801&&s->module.move_offset==0x298)||
      ((s->module.room==0x802||s->module.room==0x806)&&s->module.move_offset==0x270)||
      ((s->module.room==0x703||s->module.room==0x704)&&s->module.move_offset==0x208)||
      (s->module.room==0x602&&s->module.move_offset==0x220)||
      (s->module.room==0x504&&s->module.move_offset==0x1e8)||
      (s->module.room==0x509&&s->module.move_offset==0x1d8)))return GH_SCENE_ARGUMENT;
 *pc=0;return GH_SCENE_OK;
}

/* Actual R701 REL1A0/538. The one-byte allocation is task lifetime work;
 * RoomSave free[0..5] retain their original distinct persistent meanings. */
static uint8_t *room_r701_free(gh_game_services *s,unsigned index)
{return s->room_state.active+0x1610+index*4;}
static int room_r701_drop(gh_game_services *s,uint8_t stamp,uint32_t *pc)
{
 gh_game_title_player *actor=NULL;
 if(gh_enemy_manager_get_00290868(s->b.init,stamp,&actor)){*pc=0x295e38;return 1;}
 if(actor){if(!actor->view.bytes||actor->view.size<0x564){*pc=0x295e38;return 1;}w32(actor->view.bytes+0x560,0x3e3);}
 return 0;
}
/* Original REL7C0..A98; locals belong to the original task stack and
 * therefore survive room_script_sleep. Commit no wave counters before
 * every real effect, sound and EMS invocation has succeeded. */
static int room_r701_spawn_wave(gh_game_services *s, const float center[4], uint32_t *pc)
{
  const unsigned wave = u32(room_r701_free(s, 5));
  if (wave >= 6)
    return 0;
  const unsigned count = wave == 5 ? 3u : 2u, first = u32(room_r701_free(s, 0)) + 10u;
  if (first < 10 || first + count > 23) {
    *pc = 0x7c0;
    return 1;
  }
  static const float offsets[3][3] = {{-.5f, 0, .5f}, {.5f, 0, .5f}, {0, 0, -.5f}};
  float positions[3][3];
  fenv_t saved;
  if (feholdexcept(&saved) || fesetround(FE_TONEAREST)) {
    *pc = 0x7c0;
    return 1;
  }
  int finite = 1;
  for (unsigned i = 0; i < count; i++)
    for (unsigned j = 0; j < 3; j++) {
      volatile float next = center[j] + offsets[i][j];
      positions[i][j] = next;
      finite &= isfinite(next);
    }
  if (fesetenv(&saved) || !finite) {
    *pc = 0x7c0;
    return 1;
  }
  for (unsigned i = 0; i < count; i++) {
    uint32_t position[3];
    memcpy(position, positions[i], 12);
    gh_effect_create_call call = {0};
    const gh_effect_create_bindings bindings = {
        .storage = player_effect_storage(s),
        .work = s->b.work,
        .random = &s->b.init->random,
        .atan_coeff = s->b.camera_envelope ? s->b.camera_envelope->atan_coeff : NULL};
    gh_effect_status status = gh_effect_create_r701_wave_begin_00306838(&call, position);
    if (!status)
      status = gh_game_effect_create_00306528(&call, &bindings);
    if (status || !call.complete) {
      *pc = call.frontier ? call.frontier : 0x306838;
      return 1;
    }
  }
  float elapsed = 0;
  for (;;) {
    float rate;
    if (gh_enemy_manager_speed_rate_00292f50(s->b.init, s->b.work, &rate)) {
      *pc = 0x292f50;
      return 1;
    }
    if (feholdexcept(&saved) || fesetround(FE_TONEAREST)) {
      *pc = 0x950;
      return 1;
    }
    /* REL958..960 multiplies GetSpeedRate by Sys574 again. */
    volatile float step = rate * s->b.work->canonical_rate574;
    volatile float next = elapsed + step;
    elapsed = next;
    finite = isfinite(elapsed);
    const int done = elapsed >= 30.0f;
    if (fesetenv(&saved) || !finite) {
      *pc = 0x950;
      return 1;
    }
    if (done)
      break;
    if (room_script_sleep(s, 1, pc))
      return 1;
  }
  uint32_t sound_handle = 0;
  if (room_program_se_handle(s, 0x104, &sound_handle, pc) != GH_R100_SCRIPT_OK)
    return 1;
  uint32_t mask = u32(room_r701_free(s, 1));
  for (unsigned i = 0; i < count; i++) {
    const uint8_t stamp = (uint8_t)(first + i);
    if (gh_enemy_set_data_position_00295380(&s->room_state, stamp, positions[i])) {
      *pc = 0x295380;
      return 1;
    }
    if (room_script_spawn_stamp(s, stamp, pc) ||
        gh_enemy_ems_start_stamp_action_00295ce8(s->enemies, s->b.init, stamp, pc))
      return 1;
    mask |= UINT32_C(0x80000000) >> stamp;
  }
  w32(room_r701_free(s, 0), first - 10u + count);
  w32(room_r701_free(s, 1), mask);
  w32(room_r701_free(s, 5), wave + 1u);
  return 0;
}
static void room_r701_waves(void *context,int32_t argument)
{
 gh_game_services *s=context;uint32_t *pc=&s->r701_frontier;
 if(argument!=-1||!s->r701_work.pointer){*pc=0x540;return;}
 uint8_t *busy=room_r701_free(s,3);
 if(u32(busy))return;
 w32(busy,1);w32(room_r701_free(s,2),0);
 unsigned phase=0;int timer=0;
 while(u32(room_r701_free(s,5))<6){
  const uint8_t *sys=(const uint8_t *)s->b.work;
  if((u32(sys+0x5e4)&0x20000000u)||(int32_t)u32(sys+0x5ec)<0)break;
  unsigned live=0;const uint32_t mask=u32(room_r701_free(s,1));
  for(unsigned stamp=10;stamp<23;stamp++)if(mask&(0x80000000u>>stamp)){
   int dead;if(room_enemy_stamp_dead(s,(uint8_t)stamp,&dead,pc))return;
   live+=!dead;
  }
  if(phase&&live)phase=0;
  if(!phase){if(!live){timer=450;phase=1;}}
  else if(phase==1){if(timer--<0){timer=0;phase=2;}}
  else{
   if(!s->title_player.view.alias_f0||!s->module.vector_constructors){*pc=0x1f7eb0;return;}
   float nearest=65535.0f;int selected=-1;
   fenv_t saved;if(feholdexcept(&saved)){*pc=0x1f7eb0;return;}
   if(fesetround(FE_TONEAREST)){(void)fesetenv(&saved);*pc=0x1f7eb0;return;}
   const float *player=(const float*)s->title_player.view.alias_f0;
   for(unsigned i=0;i<21;i++){
    const float *p=s->module.vectors.r701_1a80[i];volatile float dx=player[0]-p[0],dz=player[2]-p[2];
    volatile float xx=dx*dx,zz=dz*dz,distance=xx+zz;
    if(distance<nearest&&i!=u32(room_r701_free(s,2))){nearest=distance;selected=(int)i;}
   }
   if(fesetenv(&saved)){*pc=0x1f7eb0;return;}
   if(selected>=0&&nearest<=1000.0f){
     if (room_r701_spawn_wave(s, s->module.vectors.r701_1a80[selected], pc))
       return;
     /* REL72C resets the scan phase and remembers the selected position,
     * even when7C0 returns zero because all six waves already exist. */
     phase = 0;
     w32(room_r701_free(s, 2), (uint32_t)selected);
   }
  }
  if(room_script_sleep(s,1,pc))return;
 }
 w32(busy,0);
}
static void room_r701_gate_watch(void *context,int32_t argument)
{
 gh_game_services *s=context;uint32_t *pc=&s->r701_frontier;
 if(argument!=-1||!s->r701_work.pointer){*pc=0xca8;return;}
 uint8_t *flags=s->room_state.active+4;if(u32(flags)&0x08000000u)return;
 gh_om_object *door=NULL;if(room_r206_find(s,"om5a",0x35a,&door,pc))return;
 if(door){const uint32_t handle=door->handle;
  for(;;){if(room_r206_resolve(s,handle,0x35a,&door,pc)||!door){if(!*pc)*pc=0x1ada80;return;}
   if(door->view.bytes[0x60e])break;
   if(room_script_sleep(s,1,pc))return;
  }
  w32(flags,u32(flags)|0x08000000u);
 }
 static const uint8_t stamps[]={3,7,8};
 for(unsigned i=0;i<3;i++)if(room_script_spawn_stamp(s,stamps[i],pc))return;
}
static int room_exec_up_cut_sync_002c40c8(gh_game_services *s, uint16_t message, const char *camera_name, uint32_t *frontier)
{
  const gh_scene_scenario_view scene = {s->scenario_scalar, sizeof(s->scenario_scalar), &s->scenario};
  /* REL E28 uses inline ExecUpCut(message,"A00",0,0,1).
  * 2C41F4 starts the authored camera before opening the message; with
  * both present, 2C4244 starts nested soft mode1 (not message-only mode2). */
  gh_room_camera_start camera = {0};
  if (camera_name && room_r100_set_camera(s, &camera, camera_name, frontier))
    return 1;
  memcpy(scene.bytes + 0xd8, &message, sizeof(message));
  w32(scene.bytes + 0xdc, 0);
  scene.bytes[0xe4] = scene.bytes[0xe5] = 0;
  uint32_t pc = 0;
  if (gh_scenario_message_open_002c42e0(scene, &s->scene_ui, s->b.work, message, &pc)) {
    *frontier = pc ? pc : 0x2c42e0;
    return 1;
  }
  const gh_soft_event_bindings soft = {
      .scenario = scene, .work = s->b.work, .player_abort_00126770 = room_soft_player_abort, .context = s};
  gh_soft_event_start start = {0};
  if (gh_scenario_start_soft_event_002c39b0(&start, &soft, camera_name ? 1 : 2)) {
    *frontier = start.frontier ? start.frontier : 0x2c39b0;
    return 1;
  }
  for (;;) {
    int active;
    if (gh_scenario_message_active_002c4350(scene, &s->scene_ui, &active, &pc)) {
      *frontier = pc ? pc : 0x2c4350;
      return 1;
    }
    if (!active)
      break;
    if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK) {
      *frontier = 0x2d5aa0;
      return 1;
    }
  }
  if (gh_scenario_message_close_002c4390(scene, &s->scene_ui, &pc)) {
    *frontier = pc ? pc : 0x2c4390;
    return 1;
  }
  gh_soft_event_end end = {0};
  if (room_r100_end_live_soft(s, &end, &pc)) {
    *frontier = pc ? pc : 0x2c3c10;
    return 1;
  }
  return 0;
}

static int room_r701_up_cut_002c40c8(gh_game_services *s,uint16_t message,uint32_t *pc)
{return room_exec_up_cut_sync_002c40c8(s,message,"A00",pc);}

/* REL 1058/1154/1250/1300: each subtraction and task yield is observable. */
static int room_r701_gate_fade(gh_game_services *s, unsigned layer, float amount, uint32_t *pc)
{
  float alpha = 1.0f;
  do {
    alpha -= amount;
    if (gh_r100_scroll_layer_alpha_002db318(&s->pools, &s->meshes, layer, alpha, pc) ||
        room_script_sleep(s, 1, pc))
      return 1;
  } while (alpha > 0.1f);
  return gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, layer, 0, pc) != 0;
}

static void room_r701_area_task(void *context,int32_t relative)
{
 gh_game_services *s=context;uint32_t *pc=&s->r701_frontier;
 if(!s->r701_work.pointer||s->r701_stage!=11||s->b.work->room!=0x701){*pc=(uint32_t)relative;return;}
 if(relative==0x1410){
  const float position[]={0,.02f,17};
  if(room_event_begin_jump(s,0x704,position,0x1.921fb6p+1f,0,2,0,pc)&&!*pc)*pc=0x2c4548;
  return;
 }
 if(relative==0xc30){
  if(room_script_spawn_stamp(s,4,pc)||room_script_spawn_stamp(s,5,pc)||room_r701_drop(s,5,pc))return;
  (void)room_set_area_enabled(s,2,0,pc);return;
 }
 if(relative==0xe28){
  gh_soft_event_start start={0};gh_soft_event_end end={0};
  if(room_r100_start_soft(s,&start,0,pc))return;
  if(!s->b.save.bytes||s->b.save.size<0x6c){*pc=0x1fa8d8;return;}
  if (!u32(s->b.save.bytes + 0x68)) {
    if (room_r701_up_cut_002c40c8(s, 0x3003, pc))
      return;
    (void)room_r100_end_live_soft(s, &end, pc);
    return;
  }
  for (unsigned layer = 10; layer < 13; layer++) {
    const uint32_t at = room_r101_gate_seal_style(s, layer, 1);
    if (at) {
      *pc = at;
      return;
    }
    if (gh_r100_scroll_layer_alpha_002db318(&s->pools, &s->meshes, layer, 1, pc))
      return;
  }
  if (room_r701_up_cut_002c40c8(s, 0x3002, pc))
    return;
  /* F70..F9C deliberately re-read the carried count after ExecUpCut. */
  uint8_t *deposited = room_r701_free(s, 4), *flags = s->room_state.active + 4;
  w32(deposited, u32(deposited) + u32(s->b.save.bytes + 0x68));
  w32(s->b.save.bytes + 0x68, 0); /* Original setKeyCardNum(0), within its clamp. */
  if (room_script_sleep(s, 15, pc))
    return;
  const uint32_t total = u32(deposited);
  if (total >= 1 && total <= 3)
    for (unsigned left = total; left; --left) {
      const unsigned layer = 9 + left;
      const uint32_t bit = 0x10000000u << (left - 1);
      if (!(u32(flags) & bit)) {
        w32(flags, u32(flags) | bit);
        if (room_r100_program_se(s, (u32(flags) & 0x70000000u) == 0x70000000u ? 0x29 : 0x28, pc) ||
            room_r701_gate_fade(s, layer, 0.03f, pc))
          return;
      } else if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, layer, 0, pc))
        return;
    }
  if (u32(deposited) >= 3 && room_r701_gate_fade(s, 13, 0.02f, pc))
    return;
  for (unsigned layer = 10; layer < 13; layer++) {
    const uint32_t at = room_r101_gate_seal_style(s, layer, 0);
    if (at) {
      *pc = at;
      return;
    }
  }
  if (room_script_sleep(s, 15, pc))
    return;
  if (u32(deposited) >= 3) {
    w32(flags, u32(flags) | 0x80000000u);
    const room_area_callback row = {3, 0x1410, 0};
    uint8_t cursor = 1;
    if (bind_room_area_callbacks(s, &row, 1, &cursor, pc))
      return;
  }
  (void)room_r100_end_live_soft(s, &end, pc);
  return;
 }
 *pc=(uint32_t)relative;
}
static gh_scene_status room_r701_init(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x701||s->module.init_offset!=0x1a0||
    !s->module.vector_constructors||!s->b.work||s->b.work->room!=0x701||!s->b.init||
    !s->b.assets||!s->b.assets->heap||!s->room_state.active||s->room_state.size<0x1628)return GH_SCENE_ARGUMENT;
 *pc=0;if(!s->r701_work.pointer&&gh_heap_allocate(s->b.assets->heap,1,16,&s->r701_work)){*pc=0x30ee08;return GH_SCENE_CALLEE;}
 const uint32_t flags=u32(s->room_state.active+4);
 if(!s->r701_stage){w32(room_r701_free(s,3),0);s->r701_stage=1;}
 if(s->r701_stage==1){
  gh_om_object *door=NULL;if(room_r206_find(s,"om5a",0x35a,&door,pc))return GH_SCENE_CALLEE;
  if(door&&(gh_om35a_set_mode_001ada88((gh_om35a_state*)door->initialization,1)||
     ((flags&0x08000000u)&&gh_om35a_set_fix((gh_om35a_state*)door->initialization,1)))){*pc=0x1ada88;return GH_SCENE_CALLEE;}
  s->r701_stage=2;
 }
 if(s->r701_stage==2){if(room_r701_drop(s,1,pc)||room_r701_drop(s,6,pc))return GH_SCENE_CALLEE;s->r701_stage=3;}
 if(s->r701_stage==3){
  gh_at_native_unit area;float position[4]={0,0,0,1};gh_game_title_player *actor=NULL;
  if(gh_scene_at_find_id_002c3118(&s->scene_at,1,&area)||
     (area.bytes&&gh_scene_at_center_002c0e78(area,position))||gh_enemy_manager_get_00290868(s->b.init,0,&actor)||
     (actor&&gh_enemy2a2_set_escape_position_00289038(actor,position))){*pc=0x289038;return GH_SCENE_CALLEE;}
  s->r701_stage=4;
 }
 if(s->r701_stage==4){
  const room_area_callback rows[]={{2,0xc30,0},{3,0xe28,0}};if(!s->r701_cursor)s->r701_cursor=1;
  if(bind_room_area_callbacks(s,rows,2,&s->r701_cursor,pc))return GH_SCENE_CALLEE;
  s->r701_stage=5;s->r701_cursor=0;
 }
 if(s->r701_stage==5){
  for(unsigned i=0;i<3;i++)if(flags&(0x10000000u<<i)){
   if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,10+i,0,pc))return GH_SCENE_CALLEE;
   const uint32_t at=room_r101_gate_seal_style(s,10+i,0);if(at){*pc=at;return GH_SCENE_CALLEE;}
  }
  if(flags&0x80000000u){
   if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,13,0,pc))return GH_SCENE_CALLEE;
   const room_area_callback row={3,0x1410,0};uint8_t cursor=1;
   if(bind_room_area_callbacks(s,&row,1,&cursor,pc))return GH_SCENE_CALLEE;
  }
  s->r701_stage=6;
 }
 if(s->r701_stage==6){
  const uint32_t mask=u32(room_r701_free(s,1));
  if(u32(room_r701_free(s,0)))while(s->r701_cursor<13){const uint8_t stamp=(uint8_t)(10+s->r701_cursor);
   if(mask&(0x80000000u>>stamp))if(room_script_spawn_stamp(s,stamp,pc)||gh_enemy_ems_start_stamp_action_00295ce8(s->enemies,s->b.init,stamp,pc))return GH_SCENE_CALLEE;
   ++s->r701_cursor;
  }
  s->r701_stage=7;
 }
 if(s->r701_stage==7){static const char*names[]={"_p00","_p01","_p02","_p03"};
  for(unsigned i=0;i<4;i++){uint8_t *mesh=NULL;if(room_scroll_by_name(s,names[i],&mesh,pc))return GH_SCENE_CALLEE;if(mesh)w32(mesh+0x250,u32(mesh+0x250)|2u);}
  s->r701_stage=8;
 }
 if(s->r701_stage==8){if(room_schedule_minus_one(s,room_r701_waves,pc))return GH_SCENE_CALLEE;s->r701_stage=9;}
 if(s->r701_stage==9){if(room_schedule_minus_one(s,room_r701_gate_watch,pc))return GH_SCENE_CALLEE;s->r701_stage=10;}
 if(s->r701_stage==10)s->r701_stage=11;
 return GH_SCENE_OK;
}
static gh_scene_status room_r701_move(void *context,uint32_t *pc)
{
 const gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x701||s->module.move_offset!=0x538||
    !s->b.work||s->b.work->room!=0x701||!s->r701_work.pointer||s->r701_stage!=11)return GH_SCENE_ARGUMENT;
 *pc=0;return GH_SCENE_OK; /* Original JR RA/NOP. */
}
gh_scene_at_status gh_game_services_r701_area_dispatch(void *context,uint32_t entry,
 gh_at_native_unit area,uint8_t trigger,int *original_return,uint32_t *pc)
{
 gh_game_services *s=context;if(!s||!pc||!original_return)return GH_AT_ARGUMENT;*pc=0x2c2138;
 if(!s->b.work||s->b.work->room!=0x701||!s->r701_work.pointer||s->r701_stage!=11||entry!=0x2c2138||
    !area.bytes||area.size!=0x9c||area.bytes[0x35]!=2||area.bytes[0x37]||!(area.bytes[0x34]&1u)||
    u32(area.bytes+0x40)||area.bytes[0x44]!=0xff)return GH_AT_UNSUPPORTED;
 const unsigned id=area.bytes[0x36];const uint32_t relative=u32(area.bytes+0x3c);
 if(!((id==2&&relative==0xc30)||(id==3&&(relative==0xe28||relative==0x1410))))return GH_AT_UNSUPPORTED;
 if((id==2&&(area.bytes[0x3b]!=1||!(trigger&1)))||(id==3&&(area.bytes[0x3b]!=8||trigger!=8)))return GH_AT_UNSUPPORTED;
 if(relative==0x1410&&!(u32(s->room_state.active+4)&0x80000000u))return GH_AT_UNSUPPORTED;
 gh_at_native_unit canonical;if(gh_scene_at_find_id_002c3118(&s->scene_at,id,&canonical)||canonical.bytes!=area.bytes||canonical.handle!=area.handle)return GH_AT_UNSUPPORTED;
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};int32_t slot;
 if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r701_area_task,s,(int32_t)relative,&slot,pc))return GH_AT_UNSUPPORTED;
 if(slot>=0)w32(scene.bytes+0x58+(size_t)slot*8,trigger);*original_return=1;*pc=0;return GH_AT_OK;
}
/* AT3's original trigger8 is a button offer, even though its authored
 * type is2. Do not invoke its task automatically on entering the area. */
static int room_r701_button_unit(gh_game_services *s,const void *identity,gh_at_native_unit *unit)
{
 if(!s||!s->b.work||s->b.work->room!=0x701||s->r701_stage!=11||!s->r701_work.pointer||
    gh_scene_at_find_id_002c3118(&s->scene_at,3,unit))return 1;
 const uint8_t *p=unit->bytes;const uint32_t relative=p?u32(p+0x3c):0;
 return !p||p!=identity||unit->size!=0x9c||p[0x35]!=2||p[0x36]!=3||p[0x37]||
    !(p[0x34]&1u)||p[0x3b]!=8||u32(p+0x40)||p[0x44]!=0xff||
    relative!=((u32(s->room_state.active+4)&0x80000000u)?0x1410u:0xe28u);
}
gh_scene_at_status gh_game_services_r701_action_offer(void *context,
 const gh_scene_at_task_request *request,uint32_t *pc)
{
 gh_game_services *s=context;if(!s||!request||!pc)return GH_AT_ARGUMENT;*pc=0x1f7858;gh_at_native_unit unit;
 if(request->entry_address!=0x2c2138||request->argument_mode!=2||request->raw_argument||
    room_r701_button_unit(s,request->unit.bytes,&unit)||request->unit.size!=unit.size||request->unit.handle!=unit.handle||
    request->group!=unit.bytes[0x39]||request->mode!=unit.bytes[0x3a])return GH_AT_UNSUPPORTED;
 const gh_action_set_request action={.priority=request->group,.life=request->mode,.callback_id=request->entry_address,.argument=unit.bytes,.kind=2};
 int emitted;unsigned index;if(gh_action_button_set_001f7858(&s->action_buttons,&action,&emitted,&index,pc))return GH_AT_UNSUPPORTED;
 return GH_AT_OK;
}
gh_action_step_status gh_game_services_r701_area_action(void *context,uint32_t entry,
 void *argument,uint32_t *pc)
{
 gh_game_services *s=context;if(!s||!pc)return GH_ACTION_STEP_ARGUMENT;*pc=entry;gh_at_native_unit unit;
 if(entry!=0x2c2138||room_r701_button_unit(s,argument,&unit))return GH_ACTION_STEP_UNSUPPORTED;
 if(gh_scenario_clear_pad_0031b410(s->b.work)){*pc=0x31b410;return GH_ACTION_STEP_CALLEE;}
 w32((uint8_t*)s->b.work+8,0);w32(unit.bytes+0x50,u32(unit.bytes+0x50)|0x02000000u);
 int returned=0;const gh_scene_at_status result=gh_game_services_r701_area_dispatch(s,entry,unit,8,&returned,pc);
 return result?GH_ACTION_STEP_CALLEE:GH_ACTION_STEP_OK;
}

static gh_scene_status room_r408_init(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x408||s->module.init_offset!=0x1a0||
    !s->b.work||s->b.work->room!=0x408||!s->b.init||!s->b.assets||!s->b.assets->heap||
    !s->room_state.active||s->room_state.size<8)return GH_SCENE_ARGUMENT;
 *pc=0;
 if(!s->r408_work.pointer){if(gh_heap_allocate(s->b.assets->heap,1,16,&s->r408_work)){
   *pc=0x30f550;return GH_SCENE_CALLEE;}s->r408_stage=1;}
 if(s->r408_stage==1){
  if(!(u32(s->room_state.active+4)&0x80000000u)&&room_schedule_minus_one(s,room_r408_event,pc))return GH_SCENE_CALLEE;
  s->r408_stage=2;
 }
 if(s->r408_stage==2){
  s->scenario_exit=(gh_scene_hook){GH_SCENE_HOOK_NATIVE,room_r408_exit,s};
  w32(s->scenario_scalar+0xec,0x218);w32(s->scenario_scalar+0xf0,0);s->r408_stage=3;
 }
 return GH_SCENE_OK;
}
static gh_scene_status room_r408_move(void *context,uint32_t *pc)
{
 const gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x408||s->module.move_offset!=0x210||
    s->r408_stage!=3||!s->r408_work.pointer||!s->b.work||s->b.work->room!=0x408)return GH_SCENE_ARGUMENT;
 *pc=0;return GH_SCENE_OK;
}
/* R409 REL01A0/0250/09A0: the two embedded cOmSub records retain
 * typed root owners. Original Move0250 really is JR RA/NOP; all gameplay
 * runs in the separately scheduled fence threads. No guest pointers. */
static int room_r409_scroll(gh_game_services *s,unsigned index,uint32_t *pc)
{
 uint8_t *bytes;const char *name=index?"zcage1":"zcage0";
 if(room_scroll_by_name(s,name,&bytes,pc))return 1;
 uint32_t handle=0;
 if(bytes){
  for(size_t n=0;n<s->meshes.count;n++){const gh_scene_mesh_object *mesh;
   if(gh_scene_meshes_object_at(&s->meshes,n,&mesh)){*pc=0x2c5420;return 1;}
   if(mesh->allocation.pointer==bytes){handle=mesh->handle;break;}
  }
  if(!handle){*pc=0x2c5420;return 1;}
 }
 w32((uint8_t *)s->r409_work.pointer+4*index,handle);return 0;
}
static int room_r409_stand(gh_game_services *s,unsigned index,gh_om_object **out,uint32_t *pc)
{
 if(room_r206_resolve(s,u32((uint8_t *)s->r409_work.pointer+8+4*index),0x425,out,pc))return 1;
 if(*out&&gh_ol25_registered_owner(&(*out)->initialization->model,NULL)!=*out){*pc=0x14fd98;return 1;}
 return 0;
}
static int room_r409_wait_area(gh_game_services *s,unsigned id,uint32_t *pc)
{
 for(;;){gh_at_native_unit area;
  if(gh_scene_at_find_id_002c3118(&s->scene_at,id,&area)||(area.bytes&&area.size<0x54)){*pc=0x2c2a98;return 1;}
  if(area.bytes&&(u32(area.bytes+0x50)&0x80000000u))return 0;
  if(room_script_sleep(s,1,pc))return 1;
 }
}
static void room_r409_close_fence(void *context,int32_t index)
{
 gh_game_services *s=context;uint32_t *pc=&s->r409_task_frontier;
 if(!s->b.work||s->b.work->room!=0x409||!s->r409_work.pointer||(unsigned)index>1){*pc=0x5a0;return;}
 void *found=NULL;const uint32_t handle=u32((uint8_t *)s->r409_work.pointer+4*(unsigned)index);
 if(!handle||gh_room_object_lookup(&s->pools,handle,GH_ROOM_OBJECT_SCROLL_MESH,&s->meshes,&found)||!found){*pc=0x2c5420;return;}
 uint32_t changed;
 if(gh_collision_scroll_set_enabled_001332d0(&s->scene_tables,&s->r100.collision,index?"cagew1b":"cagew0b",1,&changed)){*pc=0x1332d0;return;}
 /* REL06D0 next calls initMove3_y(-.02,-4,.2). Move1 is a different
  * original algorithm; stop here until this shared numeric mode is recovered. */
 *pc=0x6d0;
}
static void room_r409_fence0(void *context,int32_t argument)
{
 gh_game_services *s=context;uint32_t *pc=&s->r409_task_frontier;
 if(argument!=-1||!s->r409_work.pointer||!s->b.work||s->b.work->room!=0x409){*pc=0xcd8;return;}
 if(room_r409_wait_area(s,3,pc))return;
 w32(s->room_state.active+4,u32(s->room_state.active+4)|0x80000000u);s->r409_task_stage[0]=1;
 if(room_r206_schedule(s,room_r409_close_fence,0,pc)||room_script_sleep(s,40,pc)||
    room_wait_event_start_ok_002c3e88(s,pc))return;
 /* REL0DE4 starts the real A00/EMS0..3 combat sequence. */
 s->r409_task_stage[0]=2;if(!*pc)*pc=0xde4;
}
static void room_r409_fence1(void *context,int32_t argument)
{
 gh_game_services *s=context;uint32_t *pc=&s->r409_task_frontier;
 if(argument!=-1||!s->r409_work.pointer||!s->b.work||s->b.work->room!=0x409){*pc=0x1d60;return;}
 if(room_r409_wait_area(s,4,pc))return;
 w32(s->room_state.active+4,u32(s->room_state.active+4)|0x40000000u);s->r409_task_stage[1]=1;
 /* REL1E00 calls createBombWork2650 before scheduling closeFence(1). */
 if(!*pc)*pc=0x2650;
}
static void room_r409_checkpoint(void *context,int32_t argument)
{
 gh_game_services *s=context;uint32_t *pc=&s->r409_task_frontier;
 if(argument||!s->r409_work.pointer||!s->b.work||s->b.work->room!=0x409||
    !s->room_state.active||s->room_state.size<8||!s->b.stage){*pc=0x258;return;}
 w32(s->room_state.active+4,u32(s->room_state.active+4)|0x20000000u);
 const uint32_t position[]={0xc1126666u,0xc1880000u,0xc148cccdu},rotation[]={0,0xbfce147bu,0};
 if(room_checkpoint_pose(s,position,rotation,pc))return;
 (void)room_set_area_enabled(s,7,0,pc);
}
gh_scene_at_status gh_game_services_r409_area_dispatch(void *context,uint32_t entry,
 gh_at_native_unit area,uint8_t trigger,int *original_return,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!s->b.work||!original_return||!pc)return GH_AT_ARGUMENT;
 *pc=0x2c2138;
 if(s->b.work->room!=0x409||entry!=0x2c2138||s->r409_stage!=18||!s->r409_work.pointer||
    !area.bytes||area.size!=0x9c||area.bytes[0x35]!=2||area.bytes[0x36]!=7||area.bytes[0x37]||
    !(area.bytes[0x34]&1u)||trigger!=area.bytes[0x3b]||u32(area.bytes+0x3c)!=0x258||
    u32(area.bytes+0x40)||area.bytes[0x44]!=0xff)return GH_AT_UNSUPPORTED;
 gh_at_native_unit canonical;
 if(gh_scene_at_find_id_002c3118(&s->scene_at,7,&canonical)||canonical.handle!=area.handle||canonical.bytes!=area.bytes)return GH_AT_UNSUPPORTED;
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};int32_t slot;
 if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r409_checkpoint,s,0,&slot,pc))return GH_AT_UNSUPPORTED;
 if(slot>=0)w32(scene.bytes+0x58+(size_t)slot*8,trigger);
 *original_return=1;*pc=0;return GH_AT_OK;
}
static gh_scene_status room_r409_init_body(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x409||s->module.init_offset!=0x1a0||
    !s->b.work||s->b.work->room!=0x409||!s->b.init||!s->b.assets||!s->b.assets->heap||
    !s->room_state.active||s->room_state.size<8)return GH_SCENE_ARGUMENT;
 *pc=0;
 if(!s->r409_work.pointer){
  if(gh_heap_allocate(s->b.assets->heap,0x2f0,16,&s->r409_work)){*pc=0x30f550;return GH_SCENE_CALLEE;}
  memset(s->r409_work.pointer,0,0x2f0);s->r409_stage=1;
 }
 uint8_t *work=s->r409_work.pointer;
 while(s->r409_stage<=4){const unsigned n=s->r409_stage-1;
  if(n<2){if(room_r409_scroll(s,n,pc))return GH_SCENE_CALLEE;}
  else {gh_om_object *object=NULL;if(room_r206_find(s,n==2?"standst0":"standst1",0x425,&object,pc))return GH_SCENE_CALLEE;
   if(object&&gh_ol25_registered_owner(&object->initialization->model,NULL)!=object){*pc=0x14fd98;return GH_SCENE_UNSUPPORTED;}
   w32(work+4*n,object?object->handle:0);}
  ++s->r409_stage;
 }
 if(s->r409_stage==5&&(!u32(work)||!u32(work+4)||!u32(work+8)||!u32(work+12)))s->r409_stage=15;
 if(s->r409_stage==5){
  if(!(u32(s->room_state.active+4)&0x80000000u)&&room_schedule_minus_one(s,room_r409_fence0,pc))return GH_SCENE_CALLEE;
  s->r409_stage=6;
 }
 if(s->r409_stage==6){
  if(!(u32(s->room_state.active+4)&0x40000000u)&&room_schedule_minus_one(s,room_r409_fence1,pc))return GH_SCENE_CALLEE;
  s->r409_stage=7;
 }
 while(s->r409_stage>=7&&s->r409_stage<15){
  const unsigned n=(s->r409_stage-7)/4,phase=(s->r409_stage-7)%4;
  gh_om_object *object=NULL;if(room_r409_stand(s,n,&object,pc)||!object){if(!*pc)*pc=0x14fd98;return GH_SCENE_UNSUPPORTED;}
  uint8_t *sub=work+(n?0x190:0x30);gh_actor_motion_status status;
  if(phase==0){const float offset[]={0,5,0};status=gh_om_sub_init_position_001c6898(s->r409_stands+n,sub,GH_OM_SUB_BYTES,&object->initialization->model,-1,90,offset,.2f,.2f,pc);}
  else if(phase==1)status=gh_om_sub_vibration_001c7d50(sub,GH_OM_SUB_BYTES,8,8,2,0,2,pc);
  else if(phase==2)status=gh_om_sub_reverse_001c7ca0(sub,GH_OM_SUB_BYTES,1,s->r409_initial[n],pc);
  else status=gh_om_sub_apply_translation(s->r409_stands+n,s->r409_initial[n],0,1,pc);
  if(status)return status==GH_ACTOR_MOTION_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
  ++s->r409_stage;
 }
 while(s->r409_stage<17){uint32_t changed;
  if(gh_collision_scroll_set_enabled_001332d0(&s->scene_tables,&s->r100.collision,s->r409_stage==15?"cagew0b":"cagew1b",0,&changed)){*pc=0x1332d0;return GH_SCENE_CALLEE;}
  ++s->r409_stage;
 }
 if(s->r409_stage==17){
  if(!(u32(s->room_state.active+4)&0x20000000u)){const room_area_callback area={7,0x258,0};uint8_t cursor=1;
   gh_scene_status status=bind_room_area_callbacks(s,&area,1,&cursor,pc);if(status)return status;}
  s->r409_stage=18;
 }
 return GH_SCENE_OK;
}
static gh_scene_status room_r409_init(void *context,uint32_t *pc)
{
 fenv_t saved;if(fegetenv(&saved)||fesetround(FE_TONEAREST))return GH_SCENE_UNSUPPORTED;
 const gh_scene_status status=room_r409_init_body(context,pc);
 if(fesetenv(&saved))return GH_SCENE_UNSUPPORTED;return status;
}
static gh_scene_status room_r409_move(void *context,uint32_t *pc)
{
 const gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x409||s->module.move_offset!=0x250||
    !s->b.work||s->b.work->room!=0x409||s->r409_stage!=18||!s->r409_work.pointer)return GH_SCENE_ARGUMENT;
 *pc=0;return GH_SCENE_OK;
}
/* REL1768(fix=1). Unlike R302's mismatched OL40A, evdor0 really is35F. */
static int room_r404_event_door_fix(gh_game_services *s,int open,uint32_t *pc)
{
 gh_om_object *door;
 if(room_r206_find(s,"evdor0",0x35f,&door,pc))return 1;
 if(!door)return 0;
 uint8_t *p=door->view.bytes;
 if(door->view.size<0x77c||!door->view.alias_f0){*pc=open?0x1bdc48:0x1bdce8;return 1;}
 if(p[0x774]!=(unsigned)!open)return 0;
 float position[4],distance;memcpy(position,door->view.alias_f0,16);memcpy(&distance,p+0x770,4);
 if(!isfinite(position[1])||!isfinite(distance)){*pc=open?0x1bdc48:0x1bdce8;return 1;}
 volatile const float delta=(u32(p+0x778)==0)==!!open?distance:-distance;
 volatile const float y=position[1]+delta;position[1]=y;
 if(!isfinite(y)||room_r206_position(s,door,position,pc))return 1;
 p[0x774]=(uint8_t)open;w32(p+0x2f4,0);return 0;
}
static int room_r404_press(gh_game_services *s,unsigned index,gh_om_object **out,uint32_t *pc)
{
 *out=NULL;if(index>=5||!s->r404_work.pointer){*pc=0x898;return 1;}
 if(room_r206_resolve(s,u32((uint8_t *)s->r404_work.pointer+4+4*index),0x31f,out,pc))return 1;
 if(*out&&gh_om31f_registered_owner(&(*out)->initialization->model,NULL)!=*out){*pc=0x1959a8;return 1;}
 return 0;
}
/* Original1959A8 clears part1's transform suppression before149EB8, then
 * changes actual layer0 node visibility. No surrogate part or empty callback. */
static int room_r404_press_type(gh_om_object *o,unsigned type,uint32_t *pc)
{
 if(!o||!o->initialization||type>1||gh_om31f_registered_owner(&o->initialization->model,NULL)!=o){*pc=0x1959a8;return 1;}
 gh_actor_model *m=&o->initialization->model;const gh_actor_part *part=NULL;
 if(m->part_count>1&&gh_actor_model_part_at(m,1,&part)){*pc=0x14bfe0;return 1;}
 for(unsigned i=0;i<m->script.mesh_count;i++){const gh_actor_node_packets *node;
  if(gh_actor_model_packet_at(m,i,&node)){*pc=0x14b6f8;return 1;}}
 if(part){w32(part->bytes+0x154,u32(part->bytes+0x154)&~0x18u);
  if(gh_actor_model_update_hierarchy_00149eb8(m,GH_STATIC_BINARY32_REFERENCE)){
   *pc=m->frontier?m->frontier:0x149eb8;return 1;
  }
 }
 for(unsigned i=0;i<m->script.mesh_count;i++){const gh_actor_node_packets *node;
  if(gh_actor_model_packet_at(m,i,&node)){*pc=0x14b6f8;return 1;}
  if(!node->node[0x40c]&&gh_actor_model_node_mask_flags(m,i,0x380,~1u,type?1:0)){*pc=0x1b7280;return 1;}
 }
 w32(o->view.bytes+0x600,type);
 if(!type&&part)w32(part->bytes+0x154,u32(part->bytes+0x154)|0x18u);
 return 0;
}
static gh_scene_status room_r404_init_body(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x404||s->module.init_offset!=0x1a0||
    !s->b.work||s->b.work->room!=0x404||!s->b.assets||!s->b.assets->heap||
    !s->room_state.active||s->room_state.size<8)return GH_SCENE_ARGUMENT;
 *pc=0;
 if(!s->r404_work.pointer){if(gh_heap_allocate(s->b.assets->heap,0x18,16,&s->r404_work)){
   *pc=0x30f550;return GH_SCENE_CALLEE;}memset(s->r404_work.pointer,0,0x18);}
 const uint32_t flags=u32(s->room_state.active+4);
 if(!s->r404_init_stage){
  if(!(flags&0x80000000u)){const room_area_callback row={3,0xc88,0};uint8_t cursor=1;
   gh_scene_status e=bind_room_area_callbacks(s,&row,1,&cursor,pc);if(e)return e;}
  s->r404_initial_flags=flags;s->r404_init_stage=1;
 }
 if(s->r404_init_stage==1){if(room_r404_front_doors(s,(s->r404_initial_flags&0x80000000u)!=0,pc))return GH_SCENE_UNSUPPORTED;s->r404_init_stage=2;}
 if(s->r404_init_stage==2){w32(s->r404_work.pointer,0);s->r404_init_stage=3;}
 const int all=(flags&0x70000000u)==0x70000000u;
 static const uint32_t bits[]={0x40000000u,0x20000000u,0x10000000u};
 static const room_area_callback lamps[]={{5,0x11e0,0},{6,0x1358,0},{7,0x14d0,0}};
 static const char names[3][8]={"lamp0","lamp1","lamp2"};
 while(s->r404_init_stage<6){const unsigned i=s->r404_init_stage-3;
  if(!all){if(!(flags&bits[i])){uint8_t cursor=1;gh_scene_status e=bind_room_area_callbacks(s,lamps+i,1,&cursor,pc);if(e)return e;}
   if(room_r404_lamp(s,names[i],(flags&bits[i])!=0,pc))return GH_SCENE_CALLEE;}
  ++s->r404_init_stage;
 }
 if(s->r404_init_stage==6){if(room_r404_event_door_fix(s,all,pc))return GH_SCENE_UNSUPPORTED;
  if(all){gh_om_object *door;if(room_r206_find(s,"evdor0",0x35f,&door,pc))return GH_SCENE_CALLEE;
   if(door)w32(door->view.bytes+0x250,u32(door->view.bytes+0x250)|2u);}
  s->r404_init_stage=7;
 }
 if(s->r404_init_stage==7){if(!(flags&0x08000000u)){const room_area_callback row={4,0xaf8,0};uint8_t cursor=1;
   gh_scene_status e=bind_room_area_callbacks(s,&row,1,&cursor,pc);if(e)return e;}s->r404_init_stage=8;}
 while(s->r404_init_stage<13){const unsigned i=s->r404_init_stage-8;char name[8];snprintf(name,sizeof(name),"presm%u",i);
  gh_om_object *o;if(room_r206_find(s,name,0x31f,&o,pc))return GH_SCENE_CALLEE;
  if(o&&gh_om31f_registered_owner(&o->initialization->model,NULL)!=o){*pc=0x14fd98;return GH_SCENE_UNSUPPORTED;}
  w32((uint8_t *)s->r404_work.pointer+4+4*i,o?o->handle:0);++s->r404_init_stage;
 }
 while(s->r404_init_stage<18){const unsigned i=s->r404_init_stage-13;gh_om_object *o;
  if(room_r404_press(s,i,&o,pc))return GH_SCENE_UNSUPPORTED;
  if(o){if(i<2){if(!o->view.alias_f0){*pc=0x1b7e38;return GH_SCENE_UNSUPPORTED;}
    float position[4];memcpy(position,o->view.alias_f0,16);const uint32_t z=i?0xc13b3333u:0xbe99999au;memcpy(position+2,&z,4);
    if(room_r206_position(s,o,position,pc))return GH_SCENE_CALLEE;
    memcpy(o->view.bytes+0xb10,position,12);
   }
   if(room_r404_press_type(o,i<2?0:1,pc))return GH_SCENE_UNSUPPORTED;
   if(i<2){const uint32_t range[]={0x4134cccdu,0x420e999au,i?0xc13b3333u:0xc099999au,i?0xc0e66666u:0xbe99999au};memcpy(o->view.bytes+0xaf8,range,16);}
  }
  ++s->r404_init_stage;
 }
 while(s->r404_init_stage<23){const unsigned i=s->r404_init_stage-18;gh_om_object *o;
  if(room_r404_press(s,i,&o,pc))return GH_SCENE_UNSUPPORTED;
  if(o)w32(o->view.bytes+0x2f4,u32(o->view.bytes+0x600)==1?0x101:1);
  ++s->r404_init_stage;
 }
 return GH_SCENE_OK;
}
static gh_scene_status room_r404_init(void *context,uint32_t *pc)
{
 fenv_t env;if(fegetenv(&env)||fesetround(FE_TONEAREST)){if(pc)*pc=0x1a0;return GH_SCENE_CALLEE;}
 const gh_scene_status e=room_r404_init_body(context,pc);
 if(fesetenv(&env))return GH_SCENE_CALLEE;return e;
}
static gh_scene_status room_r404_move(void *context,uint32_t *pc)
{
 const gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x404||s->module.move_offset!=0xaf0||
    !s->r404_work.pointer||s->r404_init_stage!=23||!s->b.work||s->b.work->room!=0x404)return GH_SCENE_ARGUMENT;
 *pc=0;return GH_SCENE_OK;
}

/* R303's first task enters EV3A. On a restored entry the high bit
 * suppresses the event and REL0280 assigns the same drop immediately. */
static int room_r303_camera(gh_game_services *s,const char *name,uint32_t *pc)
{
 gh_room_camera_start camera={0};
 if(room_r100_set_camera(s,&camera,name,pc))return 1;
 for(;;){
  int ended=0;
  if(room_r100_camera_ended(s,&ended,pc))return 1;
  if(ended)return 0;
  if(room_script_sleep(s,1,pc))return 1;
 }
}

/* GetPos and GetRot fall back to the original global zero vector
 * when the wrapper's stamp no longer resolves. */
static int room_stamp_pose(gh_game_services *s,uint8_t stamp,float position[3],float *yaw,uint32_t *pc)
{
 gh_game_title_player *actor=NULL;
 if(gh_enemy_manager_get_00290868(s->b.init,stamp,&actor)){*pc=0x295978;return 1;}
 if(actor){
  if(!actor->view.alias_f0){*pc=0x295ab8;return 1;}
  memcpy(position,actor->view.alias_f0,12);
  if(yaw){
   if(!actor->view.bytes||actor->view.size<0x108){*pc=0x295af8;return 1;}
   memcpy(yaw,actor->view.bytes+0x104,4);
  }
 }else{
  if(!s->b.math_globals||!s->b.math_globals->loaded){*pc=0x295ab8;return 1;}
  memcpy(position,s->b.math_globals->zero_vector,12);
  if(yaw)*yaw=position[1];
 }
 return 0;
}

/* R603 REL1A0/278/280 and its real task pair628/288. */
static gh_object_step_status om_spawn_positioned_item_002923e8(gh_game_services*,gh_om_box_item_drop*,const float[4],uint16_t,int,uint32_t*);
static void room_r603_battle(void*context,int32_t arg)
{
 gh_game_services*s=context;uint32_t*pc=&s->r603_frontier;
 if(arg!=-1||s->module.room!=0x603||!s->r603_stage){*pc=0x288;return;}
 if(!s->r603_battle_phase){
  if(!(u32(s->room_state.active+4)&0x80000000u)){
   if(room_wait_event_start_ok_002c3e88(s,pc)||room_play_event_wait(s,0x6c,pc))return;
   w32(s->room_state.active+4,u32(s->room_state.active+4)|0x80000000u);
   s->r603_intro_pending=1;
  }if(s->r603_intro_pending){if(room_r100_checkpoint(s,pc))return;s->r603_intro_pending=0;}s->r603_battle_phase=1;
 }
 if(s->r603_battle_phase==1){
  while(s->r603_cursor<5){const uint8_t stamp=s->r603_cursor;
   if(!s->r603_start_done){if(gh_enemy_ems_start_stamp_action_00295ce8(s->enemies,s->b.init,stamp,pc))return;s->r603_start_done=1;}
   if(room_r606_drop(s,stamp,0x9c1,pc))return;s->r603_start_done=0;s->r603_cursor++;
  }s->r603_battle_phase=2;
 }
 if(s->r603_battle_phase==2){
  for(;;){for(unsigned i=0;i<5;i++)if(!(s->r603_seen&(1u<<i))){int dead;if(room_enemy_stamp_dead(s,(uint8_t)i,&dead,pc))return;if(dead){s->r603_seen|=(uint8_t)(1u<<i);s->r603_last=(uint8_t)i;}}
   if(s->r603_seen==31)break;if(room_script_sleep(s,1,pc))return;
  }s->r603_battle_phase=3;
 }
 if(s->r603_battle_phase==3){
  float pos[4]={0,0,0,1};if(room_stamp_pose(s,s->r603_last,pos,NULL,pc))return;
  const gh_object_step_status e=om_spawn_positioned_item_002923e8(s,&s->r603_item,pos,0x3d9,0,pc);
  if(e){if(!*pc)*pc=0x2923e8;return;}s->r603_battle_phase=4;
 }
 if(s->r603_battle_phase==4){float positions[5][3];for(unsigned i=0;i<5;i++)if(room_stamp_pose(s,(uint8_t)i,positions[i],NULL,pc))return;
  if(gh_scene_at_add_r603_messages_002c2f90(&s->scene_at,s->r603_work,positions,s->r603_messages)){*pc=s->scene_at.frontier?s->scene_at.frontier:0x2c2f90;return;}
  s->r603_work=(gh_r207_allocation){0};s->r603_battle_phase=5;
 }
 s->b.sound_control->bgm_state_13c=0;w32(s->room_state.active+4,u32(s->room_state.active+4)|0x40000000u);
}
static void room_r603_travel(void*context,int32_t arg)
{
 gh_game_services*s=context;uint32_t*pc=&s->r603_frontier;if(arg!=-1||!s->r603_stage){*pc=0x628;return;}
 for(;;){int hit=0;const uint8_t ids[]={0,2,3};for(unsigned i=0;i<3;i++){if(room_script_area_hit(s,ids[i],&hit,pc))return;if(hit)break;}if(hit)break;if(room_script_sleep(s,1,pc))return;}
 if(room_set_area_enabled(s,0,0,pc)||room_play_event_wait(s,0x6f,pc))return;
 gh_bundle room;gh_bundle_entry jmp;if(gh_game_room_pack_bundle(&s->room_pack,&room)||gh_bundle_find(&room,"JMP",0,&jmp)){*pc=0x31ccf0;return;}
 if(!s->b.begin_indexed_jump||s->b.begin_indexed_jump(s->b.event_room_context,&jmp,1,0,0,pc)){if(!*pc)*pc=0x2004c8;}
}
static void room_r603_gate(void*context,int32_t arg)
{
 gh_game_services*s=context;uint32_t*pc=&s->r603_frontier;if(arg!=0x4a0){*pc=0x4a0;return;}
 int32_t keys;memcpy(&keys,s->b.save.bytes+0x6c,4);
 if(keys<=0){*pc=0x4e0;return;} /* Original UpCut1000 precedes task exit. */
 if(room_r100_program_se(s,0x14,pc))return;
 *pc=0x52c; /* UpCut1001 precedes key--, area disable, OL26 open/wait. */
}
static int room_r603_gate_unit(gh_game_services*s,const void*identity,gh_at_native_unit*out)
{
 if(!s||!s->b.work||s->b.work->room!=0x603||s->r603_stage!=7)return 1;
 if(gh_scene_at_find_id_002c3118(&s->scene_at,1,out)||!out->bytes||out->bytes!=identity||out->size!=0x9c)return 1;
 const uint8_t*p=out->bytes;return !(p[0x34]&1)||p[0x35]||p[0x36]!=1||p[0x37]||p[0x39]!=4||p[0x3a]||p[0x3b]!=8||u32(p+0x3c)!=0x4a0||u32(p+0x40)||p[0x44]!=0xff;
}
gh_scene_at_status gh_game_services_r603_action_offer(void*context,const gh_scene_at_task_request*r,uint32_t*pc)
{
 gh_game_services*s=context;if(!s||!r||!pc)return GH_AT_ARGUMENT;*pc=0x1f7858;gh_at_native_unit u;
 if(r->entry_address!=0x2c2138||r->argument_mode!=2||r->raw_argument||room_r603_gate_unit(s,r->unit.bytes,&u)||u.handle!=r->unit.handle||u.size!=r->unit.size||r->group!=4||r->mode)return GH_AT_UNSUPPORTED;
 const gh_action_set_request q={.priority=4,.life=0,.callback_id=r->entry_address,.argument=u.bytes,.kind=2};int emitted;unsigned index;
 return gh_action_button_set_001f7858(&s->action_buttons,&q,&emitted,&index,pc)?GH_AT_UNSUPPORTED:GH_AT_OK;
}
gh_action_step_status gh_game_services_r603_area_action(void*context,uint32_t entry,void*argument,uint32_t*pc)
{
 gh_game_services*s=context;if(!s||!pc)return GH_ACTION_STEP_ARGUMENT;*pc=entry;gh_at_native_unit u;
 if(entry!=0x2c2138||room_r603_gate_unit(s,argument,&u))return GH_ACTION_STEP_UNSUPPORTED;
 if(gh_scenario_clear_pad_0031b410(s->b.work)){*pc=0x31b410;return GH_ACTION_STEP_CALLEE;}
 w32((uint8_t*)s->b.work+8,0);w32(u.bytes+0x50,u32(u.bytes+0x50)|0x02000000u);
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};int32_t slot;
 if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r603_gate,s,0x4a0,&slot,pc))return GH_ACTION_STEP_CALLEE;
 if(slot>=0)w32(scene.bytes+0x58+(size_t)slot*8,u.handle);*pc=0;return GH_ACTION_STEP_OK;
}
static gh_scene_status room_r603_exit(void*context,uint32_t*pc)
{const gh_game_services*s=context;if(!s||!pc||s->module.room!=0x603||s->module.end_offset!=0x280)return GH_SCENE_ARGUMENT;*pc=0;return GH_SCENE_OK;}
static gh_scene_status room_r603_init(void*context,uint32_t*pc)
{
 gh_game_services*s=context;if(!s||!pc||!s->b.work||s->b.work->room!=0x603||!s->module.bound||s->module.room!=0x603||s->module.init_offset!=0x1a0||!s->b.assets||!s->b.assets->heap||!s->b.init||!s->b.sound_control||!s->room_state.active||s->room_state.size<8)return GH_SCENE_ARGUMENT;
 *pc=0;if(!s->r603_stage){if(gh_heap_allocate(s->b.assets->heap,0x30c,16,&s->r603_work)){*pc=0x30f550;return GH_SCENE_CALLEE;}s->r603_stage=1;}
 if(s->r603_stage==1){s->b.sound_control->bgm_state_13c=1;s->r603_stage=2;}
 if(s->r603_stage==2){const gh_id_error e=gh_game_cockpit_load_middle_boss_0013f330(s->cockpit,s->b.id,s->b.assets->dvd,s->b.assets->heap);if(e){*pc=gh_game_cockpit_frontier(s->cockpit);if(!*pc)*pc=0x13f330;return GH_SCENE_CALLEE;}s->r603_stage=3;}
 if(s->r603_stage==3){const room_area_callback row={1,0x4a0,0};uint8_t cursor=1;gh_scene_status e=bind_room_area_callbacks(s,&row,1,&cursor,pc);if(e)return e;s->r603_stage=4;}
 if(s->r603_stage==4){if(room_schedule_minus_one(s,room_r603_travel,pc))return GH_SCENE_CALLEE;s->r603_stage=5;}
 if(s->r603_stage==5){if(room_schedule_minus_one(s,room_r603_battle,pc))return GH_SCENE_CALLEE;s->r603_stage=6;}
 if(s->r603_stage==6){gh_at_native_unit j;int changed;if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,1,&j)||gh_scene_at_set_enabled(&s->scene_at,j,0,&changed)){*pc=0x2c2ae0;return GH_SCENE_CALLEE;}
  s->scenario_exit=(gh_scene_hook){GH_SCENE_HOOK_NATIVE,room_r603_exit,s};w32(s->scenario_scalar+0xec,0x280);w32(s->scenario_scalar+0xf0,0);s->r603_stage=7;}
 return GH_SCENE_OK;
}
static gh_scene_status room_r603_move(void*context,uint32_t*pc)
{const gh_game_services*s=context;if(!s||!pc||!s->module.bound||s->module.room!=0x603||s->module.move_offset!=0x278||s->r603_stage!=7)return GH_SCENE_ARGUMENT;*pc=0;return GH_SCENE_OK;}

static int room_r303_pose(gh_game_services *s,float position[3],float *yaw,uint32_t *pc)
{return room_stamp_pose(s,0,position,yaw,pc);}

/* R803 REL518, R804 REL390 and R805 REL458 have the same clear tail.
 * addUnitData transfers the actual 9C allocation to the canonical AT list. */
static int room_script_boss_clear_tail(gh_game_services *s,uint32_t *pc)
{
 if(!gh_room_side_boss_message(s->b.work->room)||!s->side_boss_work.pointer){*pc=0x2c2f90;return 1;}
 float position[3];if(room_r303_pose(s,position,NULL,pc))return 1;
 if(gh_scene_at_add_boss_message_002c2f90(&s->scene_at,s->b.work->room,
    s->side_boss_work,position,&s->side_boss_message_area)){
  *pc=s->scene_at.frontier?s->scene_at.frontier:0x2c2f90;return 1;
 }
 s->side_boss_work=(gh_r207_allocation){0};
 if(room_script_sleep(s,30,pc))return 1;
 float alpha=1.0f;
 do{
  fenv_t saved;if(feholdexcept(&saved)){*pc=0x2db318;return 1;}
  if(fesetround(FE_TONEAREST)){(void)fesetenv(&saved);*pc=0x2db318;return 1;}
  volatile float next=alpha-0.02f;alpha=next;
  if(fesetenv(&saved)){*pc=0x2db318;return 1;}
  if(gh_r100_scroll_layer_alpha_002db318(&s->pools,&s->meshes,3,alpha,pc)||room_script_sleep(s,1,pc))return 1;
 }while(alpha>0.1f);
 if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,3,0,pc))return 1;
 gh_at_native_unit jump;int enabled;
 if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,1,&jump)||
    gh_scene_at_set_enabled(&s->scene_at,jump,1,&enabled)){*pc=0x2c2ae0;return 1;}
 return 0;
}
/* R803 REL2AC, R805 REL2F0. These spawns straddle different camera cues. */
static int room_boss_spawn_three(gh_game_services *s,uint32_t *pc)
{
 for(uint8_t stamp=0;stamp<3;stamp++){
  if(room_script_spawn_stamp(s,stamp,pc)||
     gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies,s->b.init,stamp,0,pc))return 1;
 }
 return 0;
}
static int room_boss_checkpoint(gh_game_services *s,unsigned room,uint32_t *pc)
{
 const unsigned count=room==0x804?1:3;
 for(uint8_t stamp=0;stamp<count;stamp++){
  if(room!=0x803||stamp){
   float pos[3];
   /* R803 344 and 3A0 both use stamp 1 and add half a unit to X. */
   if(room_stamp_pose(s,room==0x803?1:stamp,pos,NULL,pc))return 1;
   if(room==0x803){
    fenv_t saved;
    if(feholdexcept(&saved)){*pc=0x384;return 1;}
    if(fesetround(FE_TONEAREST)){(void)fesetenv(&saved);*pc=0x384;return 1;}
    volatile float x=pos[0]+0.5f;pos[0]=x;
    if(fesetenv(&saved)){*pc=0x384;return 1;}
   }
   if(gh_enemy_set_data_position_00295380(&s->room_state,stamp,pos)){*pc=0x295380;return 1;}
  }
  if(gh_enemy_set_data_appearance_00295458(&s->room_state,stamp,room==0x803&&!stamp)){*pc=0x295458;return 1;}
 }
 return room_r100_checkpoint(s,pc)!=0;
}
static int room_boss_load_hud(gh_game_services *s,uint32_t *pc)
{
 const gh_id_error hud=gh_game_cockpit_load_middle_boss_0013f330(s->cockpit,s->b.id,s->b.assets->dvd,s->b.assets->heap);
 if(hud){*pc=gh_game_cockpit_frontier(s->cockpit);if(!*pc)*pc=0x13f330;}
 return hud;
}
static int room_r803_redirect(gh_game_services *s,uint32_t *pc)
{
 uint8_t *flags=(uint8_t *)s->b.work+0x5ec;
 if(u32(flags)&0x80000000u)return 0;
 int dead;
 if(room_enemy_stamp_dead(s,1,&dead,pc)||(!dead&&room_enemy_stamp_dead(s,2,&dead,pc)))return 1;
 if(!dead)return 0;
 w32(flags,u32(flags)|0x80000000u);
 if(!s->title_player.view.alias_f0){*pc=0x295f80;return 1;}
 return gh_enemy_ems_set_stamp_goto_timed_00295f80(s->enemies,s->b.init,0,
  (const float*)s->title_player.view.alias_f0,3,0,0x497423fe,pc)!=0;
}
/* R605 REL268. The intro flag is written AFTER EV6B, not at request time. */
static int room_r605_lamp(gh_game_services *s,int visible,uint32_t *pc)
{
 uint8_t *bytes;if(room_scroll_by_name(s,"EV_lamp",&bytes,pc))return 1;
 if(!bytes)return 0;
 for(size_t i=0;i<s->meshes.constructed_count;i++){
  const gh_scene_mesh_object *o;if(gh_scene_meshes_object_at(&s->meshes,i,&o)){*pc=0x14b6f8;return 1;}
  if(o->allocation.pointer!=bytes)continue;
  if(gh_game_services_mask_actor_nodes(s,o->handle,~1u,0,pc))return 1;
  w32(bytes+0x250,visible?u32(bytes+0x250)&~2u:u32(bytes+0x250)|2u);return 0;
 }
 *pc=0x14b6f8;return 1;
}
static void room_r605_battle(void *context,int32_t argument)
{
 gh_game_services *s=context;uint32_t pc=0;
 if(argument!=-1||!s->side_boss_work.pointer){pc=0x268;goto stopped;}
 uint8_t *flags=s->room_state.active+4;
 if(!(u32(flags)&0x80000000u)){
  if(room_wait_event_start_interval(s,1,&pc)||room_play_event_wait(s,0x6b,&pc))goto stopped;
  w32(flags,u32(flags)|0x80000000u);
  if(room_r100_checkpoint(s,&pc))goto stopped;
 }
 if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,10,0,&pc)||room_r605_lamp(s,0,&pc)||
    room_r606_drop(s,0,0x3d2,&pc))goto stopped;
 for(;;){int dead;if(room_enemy_stamp_dead(s,0,&dead,&pc))goto stopped;if(dead==1)break;
  if(room_script_sleep(s,1,&pc))goto stopped;
 }
 s->b.sound_control->bgm_state_13c=0;
 if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,10,1,&pc)||room_r605_lamp(s,1,&pc))goto stopped;
 w32(flags,u32(flags)|0x40000000u);
 gh_at_native_unit jump;
 if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,1,&jump)||gh_scene_at_reset_unit_002c2808(&s->scene_at,jump)){
  pc=0x2c2808;goto stopped;
 }
 float position[3];if(room_r303_pose(s,position,NULL,&pc))goto stopped;
 if(gh_scene_at_add_boss_message_002c2f90(&s->scene_at,0x605,s->side_boss_work,position,&s->side_boss_message_area)){
  pc=s->scene_at.frontier?s->scene_at.frontier:0x2c2f90;goto stopped;
 }
 s->side_boss_work=(gh_r207_allocation){0};
 stopped:if(pc&&!s->side_boss_frontier)s->side_boss_frontier=pc;
}
static gh_scene_status room_r605_end(void *context,uint32_t *pc)
{
 const gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x605||s->module.end_offset!=0x260||
    !s->b.work||s->b.work->room!=0x605||s->side_boss_stage!=2)return GH_SCENE_ARGUMENT;
 *pc=0;return GH_SCENE_OK; /* Original REL260 JR RA / NOP. */
}
static gh_scene_status room_r605_init(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x605||s->module.init_offset!=0x1a0||
    !s->b.work||s->b.work->room!=0x605||!s->b.assets||!s->b.assets->heap||!s->b.init||
    !s->b.sound_control||!s->room_state.active||s->room_state.size<8)return GH_SCENE_ARGUMENT;
 *pc=0;
 if(!s->side_boss_work.pointer&&!s->side_boss_message_area.bytes&&
    gh_heap_allocate(s->b.assets->heap,0x9c,16,&s->side_boss_work)){
  *pc=0x30f550;return GH_SCENE_CALLEE;
 }
 if(!s->side_boss_stage){
  s->b.sound_control->bgm_state_13c=1;
  const gh_id_error hud=gh_game_cockpit_load_middle_boss_0013f330(s->cockpit,s->b.id,s->b.assets->dvd,s->b.assets->heap);
  if(hud){*pc=gh_game_cockpit_frontier(s->cockpit);if(!*pc)*pc=0x13f330;return hud==GH_ID_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;}
  s->side_boss_stage=1;
 }
 if(s->side_boss_stage==1){gh_at_native_unit jump;
  if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,1,&jump)||
     gh_scene_at_set_jump_info_002c2750(&s->scene_at,jump,0xff,0x540,0,0)){
   *pc=0x2c2750;return GH_SCENE_CALLEE;
  }
  if(room_schedule_minus_one(s,room_r605_battle,pc))return GH_SCENE_CALLEE;
  s->scenario_exit=(gh_scene_hook){GH_SCENE_HOOK_NATIVE,room_r605_end,s};
  w32(s->scenario_scalar+0xec,0x260);w32(s->scenario_scalar+0xf0,0);s->side_boss_stage=2;
 }
 return GH_SCENE_OK;
}
static gh_scene_status room_r605_move(void *context,uint32_t *pc)
{
 const gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x605||s->module.move_offset!=0x258||
    !s->b.work||s->b.work->room!=0x605||s->side_boss_stage!=2||
    (!s->side_boss_work.pointer&&!s->side_boss_message_area.bytes))return GH_SCENE_ARGUMENT;
 *pc=0;return GH_SCENE_OK;
}

static void room_side_boss_battle(void *context,int32_t arg)
{
 gh_game_services *s=context;uint32_t pc=0;
 const unsigned room=s->module.room;
 if(arg!=-1||!s->side_boss_work.pointer){pc=room==0x803?0x200:0x210;goto stopped;}
 s->b.sound_control->bgm_state_13c=1;
 uint8_t *flags=s->room_state.active+4;
 if(!(u32(flags)&0x40000000u)){
  w32(flags,u32(flags)|0x40000000u);
  gh_soft_event_start start={0};gh_soft_event_end end={0};gh_room_camera_start camera={0};
  if(room_r100_start_soft(s,&start,0,&pc))goto stopped;
  if(room==0x803&&room_boss_spawn_three(s,&pc))goto stopped;
  if(room==0x804&&gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies,s->b.init,0,0,&pc))goto stopped;
  if(room_r100_program_se(s,0x3c,&pc)||room_r100_set_camera(s,&camera,"A00",&pc))goto stopped;
  if(room==0x805&&(room_script_sleep(s,60,&pc)||room_boss_spawn_three(s,&pc)))goto stopped;
  if(room_script_wait_camera(s,&pc)||room_r100_end_live_soft(s,&end,&pc)||
     room_boss_checkpoint(s,room,&pc))goto stopped;
 }
 for(uint8_t stamp=room==0x803?1:0;stamp<(room==0x804?1:3);stamp++){
  if(gh_enemy_ems_start_stamp_action_00295ce8(s->enemies,s->b.init,stamp,&pc)){
   if(!pc)pc=0x295ce8;
   goto stopped;
  }
 }
 w32(flags,u32(flags)|0x80000000u);
 gh_at_native_unit jump;int disabled;
 if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,1,&jump)||
    gh_scene_at_set_enabled(&s->scene_at,jump,0,&disabled)){pc=0x2c2ae0;goto stopped;}
 /* R803 loads the HUD only here, after locking the door. */
 if(room==0x803&&room_boss_load_hud(s,&pc))goto stopped;
 for(;;){
  if(room==0x803&&room_r803_redirect(s,&pc))goto stopped;
  uint32_t live;
  if(room_live_enemy_count(s,&live)){pc=room==0x803?0x658:room==0x805?0x590:0x4c0;goto stopped;}
  if(!live)break;
  if(room_script_sleep(s,1,&pc))goto stopped;
 }
 s->b.sound_control->bgm_state_13c=0;
 (void)room_script_boss_clear_tail(s,&pc);
 stopped:if(pc&&!s->side_boss_frontier)s->side_boss_frontier=pc;
}
static gh_scene_status room_side_boss_init(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||!gh_room_side_boss_message(s->module.room)||s->module.init_offset!=0x1a0||
    !s->b.work||s->b.work->room!=s->module.room||!s->b.assets||!s->b.assets->heap||!s->b.init||
    !s->b.sound_control||!s->room_state.active||s->room_state.size<8)return GH_SCENE_ARGUMENT;
 *pc=0;
 if(!s->side_boss_work.pointer&&!s->side_boss_message_area.bytes&&
    gh_heap_allocate(s->b.assets->heap,0x9c,16,&s->side_boss_work)){
  *pc=0x30f550;return GH_SCENE_CALLEE;
 }
 if(!s->side_boss_stage){
  if(s->module.room!=0x803){
   const int hud=room_boss_load_hud(s,pc);
   if(hud)return hud==GH_ID_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
  }
  s->side_boss_stage=1;
 }
 if(s->side_boss_stage==1){
  if(!(u32(s->room_state.active+4)&0x80000000u)&&room_schedule_minus_one(s,room_side_boss_battle,pc))return GH_SCENE_CALLEE;
  s->side_boss_stage=2;
 }
 return GH_SCENE_OK;
}
static gh_scene_status room_side_boss_move(void *context,uint32_t *pc)
{
 const gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||!gh_room_side_boss_message(s->module.room)||s->module.move_offset!=(s->module.room==0x803?0x1f8u:0x208u)||
    !s->b.work||s->b.work->room!=s->module.room||s->side_boss_stage!=2||
    (!s->side_boss_work.pointer&&!s->side_boss_message_area.bytes))return GH_SCENE_ARGUMENT;
 *pc=0;return GH_SCENE_OK;
}

static void room_r303_dance(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *pc=&s->r303_task_frontier;
 if(argument||(!s->r303_work.pointer&&!s->r303_message_area.bytes)||s->b.work->room!=0x303){*pc=0x4e8;return;}
 if(u32(s->room_state.active+4)&0x40000000u)return;
 gh_game_title_player *boss=NULL;
 if(gh_enemy_manager_get_00290868(s->b.init,0,&boss)){*pc=0x290868;return;}
 /* REL54C retains the first GetEm result across sleeps. 275650 reads
  * only bit 25 at +16D4. Revalidate that borrow before every read. */
 while(boss){
  gh_game_title_player *current=NULL;
  if(gh_enemy_manager_get_00290868(s->b.init,0,&current)||current!=boss||
     !boss->view.bytes||boss->view.size<0x16d8){*pc=0x275650;return;}
  if(u32(boss->view.bytes+0x16d4)&0x02000000u)break;
  if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK)return;
 }
 gh_soft_event_start start={0};float before[3],old_yaw;
 if(room_r100_start_soft(s,&start,0,pc)||
    gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies,s->b.init,0,0,pc)||
    room_r303_pose(s,before,&old_yaw,pc))return;
 const uint32_t bits[]={0x42a6cccd,0x40400000,0xc24acccd,0x3eb2b8c2};
 float point[4];memcpy(point,bits,sizeof(point));
 gh_enemy_stamp_pose pose={0},restore={0};
 if(gh_enemy_ems_set_stamp_pose_00295a08(s->enemies,s->b.init,&pose,0,point,point[3],pc)||
    room_r303_camera(s,"A00",pc))return;
 gh_enemy_ems_set_call set={0};gh_game_title_player *partner=NULL;
 if(gh_enemy_ems_set_002952d0(s->enemies,&set,1,&partner,pc)||
    gh_enemy_ems_start_stamp_action_00295ce8(s->enemies,s->b.init,1,pc)||
    room_r303_camera(s,"A01",pc)||
    gh_enemy_ems_set_stamp_pose_00295a08(s->enemies,s->b.init,&restore,0,before,old_yaw,pc))return;
 gh_soft_event_end end={0};if(room_r100_end_live_soft(s,&end,pc))return;
 uint8_t *flags=s->room_state.active+4;
 w32(flags,u32(flags)|0x40000000u);
}

static void room_r303_intro(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *pc=&s->r303_task_frontier;
 if(argument||!s->r303_work.pointer||s->b.work->room!=0x303){*pc=0x388;return;}
 uint8_t *flags=s->room_state.active+4;
 const int fresh=!(u32(flags)&0x80000000u);
 if(fresh){
  if(room_wait_event_start_interval(s,3,pc))return;
  w32(flags,u32(flags)|0x80000000u);
  if(room_play_event_wait(s,0x3a,pc))return;
 }
 gh_game_title_player *enemy=NULL;
 if(gh_enemy_manager_get_00290868(s->b.init,0,&enemy)){*pc=0x295e38;return;}
 if(enemy){
  if(!enemy->view.bytes||enemy->view.size<0x564){*pc=0x295e38;return;}
  w32(enemy->view.bytes+0x560,0x3d9);
 }
 if(room_stage2_schedule(s,room_r303_dance,pc))return;
 if(fresh){
  const uint32_t position[]={0x42b2999a,0x40400000,0xc2166666},rotation[]={0,0xc03cc65a,0};
  (void)room_checkpoint_pose(s,position,rotation,pc);
 }
}

static void room_r303_watch(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *pc=&s->r303_task_frontier;
 if(argument||!s->r303_work.pointer||s->b.work->room!=0x303){*pc=0x6d0;return;}
 for(;;){
  gh_game_title_player *boss=NULL;
  int dead=1;
  if(gh_enemy_manager_get_00290868(s->b.init,0,&boss)){*pc=0x295978;return;}
  if(boss&&gh_r100_enemy_dead_0028fb38(&s->room_state,boss,&dead)){*pc=0x28fb38;return;}
  if(dead==1)break;
  if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK)return;
 }
 if(room_script_sleep(s,30,pc))return;
 s->b.sound_control->bgm_state_13c=0;
 float position[3];
 if(room_r303_pose(s,position,NULL,pc))return;
 if(gh_scene_at_add_r303_message_002c2f90(&s->scene_at,s->r303_work,position,&s->r303_message_area)){
  *pc=s->scene_at.frontier?s->scene_at.frontier:0x2c2f90;return;
 }
 s->r303_work=(gh_r207_allocation){0};
}

static gh_scene_status room_r303_init(void *context,uint32_t *pc)
{
 gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x303||s->module.init_offset!=0x1a0||
    !s->b.work||s->b.work->room!=0x303||!s->b.sound_control||!s->b.init||
    !s->room_state.active||s->room_state.size<8)return GH_SCENE_ARGUMENT;
 *pc=0;
 if(!s->r303_work.pointer&&gh_heap_allocate(s->b.assets->heap,0x9c,16,&s->r303_work)!=GH_MEM_OK){
  *pc=0x30f550;return GH_SCENE_CALLEE;
 }
 if(!s->r303_init_stage){
  gh_at_native_unit jump;int enabled=0;
  if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,1,&jump)||!jump.bytes||
     gh_scene_at_set_enabled(&s->scene_at,jump,1,&enabled)||!enabled){
   *pc=0x2c2ae0;return GH_SCENE_CALLEE;
  }
  if(gh_scene_at_set_jump_info_002c2750(&s->scene_at,jump,0xff,0x2a8,0,0)){
   *pc=0x2c2750;return GH_SCENE_CALLEE;
  }
  s->r303_init_stage=1;
 }
 if(s->r303_init_stage==1){
  const gh_id_error hud=gh_game_cockpit_load_middle_boss_0013f330(
    s->cockpit,s->b.id,s->b.assets->dvd,s->b.assets->heap);
  if(hud){
   *pc=gh_game_cockpit_frontier(s->cockpit);
   if(!*pc)*pc=0x13f330;
   return hud==GH_ID_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
  }
  s->b.sound_control->bgm_state_13c=1;
  s->r303_init_stage=2;
 }
 if(s->r303_init_stage==2){
  if(room_stage2_schedule(s,room_r303_intro,pc))return GH_SCENE_CALLEE;
  s->r303_init_stage=3;
 }
 if(s->r303_init_stage==3){
  if(room_stage2_schedule(s,room_r303_watch,pc))return GH_SCENE_CALLEE;
  s->r303_init_stage=4;
 }
 return GH_SCENE_OK;
}

static gh_scene_status room_r303_move(void *context,uint32_t *pc)
{
 const gh_game_services *s=context;
 if(!s||!pc||!s->module.bound||s->module.room!=0x303||s->module.move_offset!=0x278||
    s->r303_init_stage!=4||s->b.work->room!=0x303)return GH_SCENE_ARGUMENT;
 *pc=0;return GH_SCENE_OK; /* REL0278 JR RA */
}

static void room_r203_exit_00000420(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *pc=&s->r203_task_frontier;
 if(argument||s->b.work->room!=0x203||!s->r203_work.pointer){*pc=0x420;return;}
 if(room_wait_event_start_ok_002c3e88(s,pc))return;
 uint8_t *flags=s->room_state.active+4;
 if(!(u32(flags)&0x40000000u)&&room_play_event_wait(s,0x2b,pc))return;
 s->b.sound_control->bgm_state_13c=0;
 w32(flags,u32(flags)|0x40000000u);
 if(room_r203_layers(s,1,pc))return;
 (void)room_r203_jump(s,1,pc);
}

static void room_r203_watch_00000510(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *pc=&s->r203_task_frontier;
 if(argument||s->b.work->room!=0x203||!s->r203_work.pointer){*pc=0x510;return;}
 uint8_t *started=s->room_state.active+0x1610;
 if(u32(started))return;
 w32(started,1);
 if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK){*pc=0x2d5aa0;return;}
 /* REL0584..05B4 assigns drops to stamps 0, 1, 2. Only stamp 2
  * controls the exit. A previously unlinked stamp is already dead. */
 for(uint8_t i=0;i<3;++i){
  gh_game_title_player *actor=NULL;
  if(gh_enemy_manager_get_00290868(s->b.init,i,&actor)){*pc=0x295978;return;}
  if(actor){
   if(!actor->view.bytes||actor->view.size<0x564){*pc=0x295978;return;}
   w32(actor->view.bytes+0x560,0x3c4u-i);
  }
 }
 for(;;){
  gh_game_title_player *boss=NULL;
  int dead=1;
  if(gh_enemy_manager_get_00290868(s->b.init,2,&boss)){*pc=0x295978;return;}
  if(boss&&gh_r100_enemy_dead_0028fb38(&s->room_state,boss,&dead)){*pc=0x28fb38;return;}
  if(dead==1)break;
  if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK){*pc=0x2d5aa0;return;}
 }
 if(gh_task_threads_sleep(s->scenario_threads,30)!=GH_THREAD_OK){*pc=0x2d5aa0;return;}
 (void)room_stage2_schedule(s,room_r203_exit_00000420,pc);
}

static void room_r203_intro_00000288(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *pc=&s->r203_task_frontier;
 if(argument||s->b.work->room!=0x203||!s->r203_work.pointer){*pc=0x288;return;}
 uint8_t *flags=s->room_state.active+4;
 if(!(u32(flags)&0x80000000u)){
  if(room_wait_event_start_ok_002c3e88(s,pc))return;
  w32(flags,u32(flags)|0x80000000u);
  if(room_play_event_wait(s,0x2a,pc))return;
  static const uint32_t xyz[]={0xbf83d70a,0x3ca3d70a,0x40b6b852};
  static const uint32_t rot[]={0,0xc0400000,0};
  if(room_r100_successor_player(s,xyz,rot,pc))return;
  if(room_r100_checkpoint(s,pc)){if(!*pc)*pc=0x2c05b0;return;}
 }
 (void)room_stage2_schedule(s,room_r203_watch_00000510,pc);
}

static gh_scene_status room_r203_init(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!frontier||!s->module.bound||s->module.room!=0x203||s->b.work->room!=0x203||
    s->module.init_offset!=0x1a8||!s->b.sound_control||!s->b.init||
    !s->room_state.active||s->room_state.size<0x1614)return GH_SCENE_ARGUMENT;
 *frontier=0;
 if(!s->r203_work.pointer&&gh_heap_allocate(s->b.assets->heap,16,16,&s->r203_work)!=GH_MEM_OK){
  *frontier=0x30f550;return GH_SCENE_CALLEE;
 }
 if(!s->r203_init_stage){
  const gh_id_error hud=gh_game_cockpit_load_middle_boss_0013f330(
    s->cockpit,s->b.id,s->b.assets->dvd,s->b.assets->heap);
  if(hud){
   *frontier=gh_game_cockpit_frontier(s->cockpit);
   if(!*frontier)*frontier=0x13f330;
   return hud==GH_ID_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
  }
  s->r203_init_stage=1;
 }
 if(s->r203_init_stage==1){
  if(room_r203_jump(s,0,frontier)||room_r203_layers(s,0,frontier))return GH_SCENE_CALLEE;
  s->b.sound_control->bgm_state_13c=1;
  s->r203_init_stage=2;
 }
 if(s->r203_init_stage==2){
  if(room_stage2_schedule(s,room_r203_intro_00000288,frontier))return GH_SCENE_CALLEE;
  uint8_t *wind=s->r203_work.pointer;
  w32(wind,0x3f800000u);
  w32(wind+4,0);
  s->r203_init_stage=3;
 }
 return GH_SCENE_OK;
}

static gh_scene_status room_r203_move(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!frontier||!s->module.bound||s->module.room!=0x203||s->module.move_offset!=0x268||
    !s->r203_work.pointer||s->r203_init_stage!=3||s->b.work->room!=0x203)return GH_SCENE_ARGUMENT;
 gh_r003_status status=gh_r203_move_flag_wind_00000620(s->b.work,s->r203_work.pointer,
   &s->om_factory,&s->b.init->random,room_r100_om_view,s,frontier);
 if(status&&!*frontier)*frontier=0x620;
 return !status?GH_SCENE_OK:status==GH_R003_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
}

static gh_door_status room_release_enemies_002908c0(gh_game_services *s,int r200_release_all,
 uint32_t *frontier)
{
 gh_game_init_state *manager=s->b.init;
 while(manager->enemy_top){
  unsigned slot=0;
  while(slot<64&&manager->enemy_top!=manager->enemies+slot*20)++slot;
  if(slot==64||!manager->enemy_actors[slot]){
   *frontier=0x2908c0;
   return GH_DOOR_UNSUPPORTED;
  }
  uint32_t handle;
  if(gh_enemy_ems_handle_for_actor(s->enemies,manager->enemy_actors[slot],&handle)||!handle){
   *frontier=0x290770;
   return GH_DOOR_UNSUPPORTED;
  }
  int removed;
  s->enemy_removal.r200_release_all=r200_release_all;
  if(gh_enemy_ems_remove_00290770(s->enemies,&s->enemy_removal,handle,s->b.voices,&removed,frontier))
   return GH_DOOR_UNSUPPORTED;
  if(!removed){*frontier=0x290770;return GH_DOOR_UNSUPPORTED;}
  s->enemy_removal=(gh_enemy_manager_remove){0};
 }
 const gh_room_vector *objects;
 if(gh_room_registry_view(&s->pools,0x754c58,&objects)){
  *frontier=0x2908c0;
  return GH_DOOR_UNSUPPORTED;
 }
 for(uint32_t i=0;i<objects->count;++i){
  const uint32_t handle=u32((const uint8_t *)objects->allocation.pointer+4*i);
  gh_r100_om_view actor;
  if(room_r100_om_view(s,handle,&actor,frontier)||actor.size<0x300)
   return GH_DOOR_UNSUPPORTED;
  const unsigned kind=actor.bytes[0x2fe]|(unsigned)actor.bytes[0x2ff]<<8;
  if(kind==0x364&&gh_om_retire_mark_00312708(&s->om_factory,handle,s->b.voices,frontier))
   return GH_DOOR_UNSUPPORTED;
 }
 return GH_DOOR_OK;
}

static int room_r200_spawn_catapult(gh_game_services *s,uint32_t *frontier)
{
 gh_om_object *catapult=NULL;
 if(gh_om_factory_create_0030fa98(&s->om_factory,&s->r200_catapult,0x3bd,0xffff,&catapult)||
    (catapult&&gh_om_factory_initialize_runtime_3bd(&s->om_factory,catapult))){
  *frontier=s->om_factory.frontier?s->om_factory.frontier:0x3165b0;
  return 1;
 }
 uint8_t *row=s->r200_work.pointer;
 /* REL1660 builds the relay row at +1A00. REL1100 copies its scalar fields. */
 w32(row,catapult?catapult->handle:0);
 w32(row+4,10);
 w32(row+8,1);
 w32(row+12,3);
 if(catapult){
  const uint32_t position[]={0x40966666,0xc174cccd,0x42dacccd};
  memcpy(catapult->view.alias_f0,position,sizeof(position));
  memset(catapult->view.bytes+0x100,0,12);
 }
 return 0;
}

static void room_r200_catapult_00001020(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *frontier=&s->r200_task_frontier;
 if(argument||!s->title_player.ready){*frontier=0x1020;return;}
 if(room_wait_event_start_ok_002c3e88(s,frontier))return;
 gh_soft_event_start start={0};
 if(room_r100_start_soft(s,&start,0,frontier)){
  if(!*frontier)*frontier=0x2c39b0;
  return;
 }
 if(room_r200_spawn_catapult(s,frontier))return;
 gh_room_camera_start camera={0};
 if(room_r100_set_camera(s,&camera,"A00",frontier))return;
 if(room_r100_program_se(s,0x32,frontier))return;

 static const uint8_t stamps[]={0xc,0xd};
 for(size_t i=0;i<sizeof(stamps);++i)
  if(gh_enemy_ems_set_stamp_alpha_00296230(s->enemies,s->b.init,stamps[i],0,frontier))return;
 for(size_t i=0;i<sizeof(stamps);++i)
  if(gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies,s->b.init,stamps[i],0,frontier))return;
 for(size_t i=0;i<sizeof(stamps);++i)
  if(gh_enemy_ems_start_stamp_action_00295ce8(s->enemies,s->b.init,stamps[i],frontier))return;
 for(;;){
  int ended;
  if(room_r100_camera_ended(s,&ended,frontier))return;
  if(ended)break;
  if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK){
   *frontier=0x2d5aa0;
   return;
  }
 }
 for(size_t i=0;i<sizeof(stamps);++i)
  if(gh_enemy_ems_set_stamp_alpha_00296230(s->enemies,s->b.init,stamps[i],1,frontier))return;
 gh_soft_event_end end={0};
 if(room_r100_end_live_soft(s,&end,frontier))return;
 w32(s->room_state.active+4,u32(s->room_state.active+4)|0x08000000u);
}

static void room_r200_entry_00000510(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *frontier=&s->r200_task_frontier;
 if(argument!=0||s->b.work->room!=0x200){*frontier=0x510;return;}
 if(room_r100_checkpoint(s,frontier)){if(!*frontier)*frontier=0x2c05b0;return;}
 w32((uint8_t *)s->r200_work.pointer+0x20,0);
 if(room_release_enemies_002908c0(s,0,frontier))return;
 static const uint8_t stamps[]={0,1,2,4,0xb,6,7,8,9,0xc,0xd};
 for(size_t i=0;i<sizeof(stamps)/sizeof(stamps[0]);++i){
  gh_enemy_ems_set_call call={0};
  gh_game_title_player *actor=NULL;
  if(gh_enemy_ems_set_002952d0(s->enemies,&call,stamps[i],&actor,frontier)){
   if(!*frontier)*frontier=0x2952d0;
   return;
  }
 }
 if(!s->room_state.active||s->room_state.size<8){*frontier=0x688;return;}
 const uint32_t room_flags=u32(s->room_state.active+4);
 static const uint8_t ids[]={0,2,1,3,6,7,8};
 for(size_t i=0;i<sizeof(ids)/sizeof(ids[0]);++i){
  const uint8_t id=ids[i];
  if(id==6&&!(room_flags&0x10000000u))continue;
  const int enabled=id==1||id==3;
  gh_at_native_unit unit;
  int applied;
  if(gh_scene_at_find_id_002c3118(&s->scene_at,id,&unit)||
     gh_scene_at_set_enabled(&s->scene_at,unit,enabled,&applied)){
   *frontier=enabled?0x2c28f8:0x2c29a0;
   return;
  }
 }
 uint8_t *system_flags=(uint8_t *)s->b.work+0x5ec;
 w32(system_flags,(u32(system_flags)&~0x10000000u)|0x48000000u);


 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
 int32_t slot;
 if(room_flags&0x08000000u){
  if(room_r200_spawn_catapult(s,frontier))return;
 }else if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,
     room_r200_catapult_00001020,s,0,&slot,frontier)){
  if(!*frontier)*frontier=0x2c3890;
  return;
 }
 if(!(room_flags&0x04000000u)){
  gh_at_native_unit jump;
  if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,3,&jump)||
     gh_scene_at_set_jump_info_002c2750(&s->scene_at,jump,0xff,stage2_gates[0].callback,0,0)){
   *frontier=0x2c2750;
   return;
  }
 }
 /* REL1578 selects the first bank because the work sentinel was cleared above. */
 static const uint16_t rewards[][2]={{0,0x3d9},{0xb,0x3d9},{0xc,0xa2e}};
 for(size_t i=0;i<sizeof(rewards)/sizeof(rewards[0]);++i){
  gh_game_title_player *actor;
  if(gh_enemy_manager_get_00290868(s->b.init,rewards[i][0],&actor)){
   *frontier=0x295e38;
   return;
  }
  if(actor)w32(actor->view.bytes+0x560,rewards[i][1]);
 }
}


static int room_set_area_enabled(gh_game_services *s,uint8_t id,int enabled,
 uint32_t *frontier)
{
 gh_at_native_unit unit;
 int applied;
 if(!gh_scene_at_find_id_002c3118(&s->scene_at,id,&unit)&&unit.bytes&&
    !gh_scene_at_set_enabled(&s->scene_at,unit,enabled,&applied)&&applied)return 0;
 *frontier=enabled?0x2c28f8:0x2c29a0;
 return 1;
}

static int room_r200_set_intermediate_stamps(gh_game_services *s,const uint8_t *stamps,
 size_t count,uint32_t *frontier)
{
 for(size_t i=0;i<count;++i){
  gh_enemy_ems_set_call call={0};
  gh_game_title_player *actor=NULL;
  if(gh_enemy_ems_set_002952d0(s->enemies,&call,stamps[i],&actor,frontier)){
   if(!*frontier)*frontier=0x2952d0;
   return 1;
  }
 }
 return 0;
}

static int room_r200_spawn_intermediate_catapult(gh_game_services *s,uint32_t *frontier)
{
 gh_om_object *catapult=NULL;
 if(gh_om_factory_create_0030fa98(&s->om_factory,&s->r200_intermediate_catapult,0x3bd,0xffff,&catapult)||
    (catapult&&gh_om_factory_initialize_runtime_3bd(&s->om_factory,catapult))){
  *frontier=s->om_factory.frontier?s->om_factory.frontier:0x3165b0;
  return 1;
 }
 if(catapult){
  /* REL 16D4–1710 initializes the second original catapult descriptor. */
  const uint32_t position[]={0xc0800000,0xc1580000,0x41b66666};
  memcpy(catapult->view.alias_f0,position,sizeof(position));
  memset(catapult->view.bytes+0x100,0,12);
 }
 uint8_t *row=(uint8_t *)s->r200_work.pointer+0x10;
 w32(row,catapult?catapult->handle:0);
 w32(row+8,2);
 w32(row+12,4);
 w32(row+4,10);
 return 0;
}

static void room_r200_intermediate_00000830(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *frontier=&s->r200_task_frontier;
 if(argument||s->b.work->room!=0x200||!s->r200_work.pointer||
    !s->room_state.active||s->room_state.size<8){*frontier=0x830;return;}
 if(room_r100_checkpoint(s,frontier)){if(!*frontier)*frontier=0x2c05b0;return;}
 gh_at_native_unit area;
 float escape[3];
 if(gh_scene_at_find_id_002c3118(&s->scene_at,0xb,&area)||!area.bytes||
    gh_scene_at_center_002c0e78(area,escape)){*frontier=0x2c0e78;return;}
 w32((uint8_t *)s->r200_work.pointer+0x20,1);
 if(room_release_enemies_002908c0(s,1,frontier))return;
 static const uint8_t stamps[]={0xe,0xf,0x10,0x11,0x12,0x13,0x19,0x1a};
 if(room_r200_set_intermediate_stamps(s,stamps,sizeof(stamps),frontier))return;
 for(uint8_t stamp=0x19;stamp<=0x1a;++stamp){
  gh_game_title_player *actor;
  if(gh_enemy_manager_get_00290868(s->b.init,stamp,&actor)){*frontier=0x290868;return;}
  if(actor&&gh_enemy2a2_set_escape_position_00289038(actor,escape)){*frontier=0x289038;return;}
 }
 gh_game_title_player *actor;
 int dead;
 if(gh_enemy_manager_get_00290868(s->b.init,0x11,&actor)){*frontier=0x290868;return;}
 if(gh_r100_enemy_dead_0028fb38(&s->room_state,actor,&dead)){*frontier=0x28fb38;return;}
 if(room_set_area_enabled(s,8,!dead,frontier))return;
 static const uint8_t next_stamps[]={0x14,0x15,0x16};
 const uint32_t room_flags=u32(s->room_state.active+4);
 const int at07_open=(room_flags&0x20000000u)==0;
 if(room_r200_set_intermediate_stamps(s,next_stamps,at07_open?1:sizeof(next_stamps),frontier)||
    room_set_area_enabled(s,7,at07_open,frontier))return;
 static const uint8_t disable_ids[]={1,3,4,6};
 for(size_t i=0;i<sizeof(disable_ids);++i)
  if(room_set_area_enabled(s,disable_ids[i],0,frontier))return;

 uint8_t *system_flags=(uint8_t *)s->b.work+0x5ec;
 w32(system_flags,(u32(system_flags)|0x10000000u)&~0x08000000u);
 if(room_r200_spawn_intermediate_catapult(s,frontier))return;
 w32(system_flags,u32(system_flags)|0x20000000u);

 gh_at_native_unit jump;
 int applied;
 if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,1,&jump)||!jump.bytes||
    gh_scene_at_set_enabled(&s->scene_at,jump,0,&applied)||!applied){*frontier=0x2c29f8;return;}
 if(!(room_flags&0x02000000u)&&
    (gh_scene_at_get_jump_002c2ae0(&s->scene_at,2,&jump)||!jump.bytes||
     gh_scene_at_set_jump_info_002c2750(&s->scene_at,jump,0xff,stage2_gates[1].callback,0,0))){
  *frontier=0x2c2750;
  return;
 }
 /* REL 1578 selects the intermediate reward table after the work phase changes. */
 static const uint8_t reward_stamps[]={0x10,0x11,0x15};
 const size_t reward_count=at07_open?2:sizeof(reward_stamps);
 for(size_t i=0;i<reward_count;++i){
  if(gh_enemy_manager_get_00290868(s->b.init,reward_stamps[i],&actor)){*frontier=0x295e38;return;}
  if(actor)w32(actor->view.bytes+0x560,0x3d9);
 }
 *frontier=0;
}

/* REL 0CF8 checks the cEmWrap stamps on each original sleep boundary. */
static int room_r200_start_stamp(gh_game_services *s,uint8_t stamp,int if_inactive)
{
 gh_game_title_player *actor;
 if(gh_enemy_manager_get_00290868(s->b.init,stamp,&actor)){
  s->r200_task_frontier=0x295978;
  return 1;
 }
 if(!actor)return 0;
 if(actor->view.original_vtable214!=0x4479c8||actor->view.size<0x16d4){
  s->r200_task_frontier=0x295ce8;
  return 1;
 }
 if(!if_inactive||!(u32(actor->view.bytes+0x16d0)&2u))
  gh_enemy_start_action_00272570(actor->view.bytes);
 return 0;
}

static int room_r200_dead_pair(gh_game_services *s,uint8_t first,int *count)
{
 *count=0;
 const unsigned contestants=(u32(s->room_state.active+4)&0x40000000u)?3u:2u;
 for(unsigned index=0;index<contestants;++index){
  const uint8_t stamp=(uint8_t)(index==2&&first==6?5:first+index);
  gh_game_title_player *actor;
  if(gh_enemy_manager_get_00290868(s->b.init,stamp,&actor)){
   s->r200_task_frontier=0x295978;
   return 1;
  }
  int dead=1;
  if(actor&&gh_r100_enemy_dead_0028fb38(&s->room_state,actor,&dead)){
   s->r200_task_frontier=0x28fb38;
   return 1;
  }
  *count+=dead!=0;
 }
 return 0;
}

static int room_r200_sleep(gh_game_services *s,uint16_t frames)
{
 if(gh_task_threads_sleep(s->scenario_threads,frames)==GH_THREAD_OK)return 0;
 s->r200_task_frontier=0x2d5aa0;
 return 1;
}

static void room_r200_at06_wave_00000cf8(void *context,int32_t argument)
{
 gh_game_services *s=context;
 if(argument||!s->room_state.active||s->room_state.size<8){
  s->r200_task_frontier=0xcf8;
  return;
 }
 for(uint8_t stamp=5;stamp<=7;++stamp)
  if(room_r200_start_stamp(s,stamp,0))return;
 if(room_r200_sleep(s,5))return;
 for(int dead=0;dead<2;){
  if(room_r200_sleep(s,1)||room_r200_dead_pair(s,6,&dead))return;
 }
 for(uint8_t stamp=8;stamp<=10;++stamp)
  if(room_r200_start_stamp(s,stamp,1))return;
 if(room_r200_sleep(s,5))return;
 for(int dead=0;dead<2;){
  if(room_r200_sleep(s,1)||room_r200_dead_pair(s,8,&dead))return;
 }
 if(room_r200_sleep(s,1))return;
 (void)room_r200_start_stamp(s,11,1);
}

static void room_r200_at06_00000c90(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *frontier=&s->r200_task_frontier;
 if(argument||!s->room_state.active||s->room_state.size<8){*frontier=0xc90;return;}
 w32(s->room_state.active+4,u32(s->room_state.active+4)|0x10000000u);
 gh_at_native_unit unit;
 int applied;
 if(gh_scene_at_find_id_002c3118(&s->scene_at,6,&unit)||
    gh_scene_at_set_enabled(&s->scene_at,unit,0,&applied)||!applied){
  *frontier=0x2c29a0;
  return;
 }
 gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
 int32_t slot;
 if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r200_at06_wave_00000cf8,s,0,&slot,frontier))
  if(!*frontier)*frontier=0x2c3890;
}

static gh_scene_at_status stage2_locked_gate(gh_game_services *s,const void *identity,
 gh_at_native_unit *unit,int32_t *index)
{
 if(!identity)return GH_AT_UNSUPPORTED;
 for(size_t i=0;i<sizeof(stage2_gates)/sizeof(stage2_gates[0]);++i){
  const stage2_gate *gate=&stage2_gates[i];
  if(gate->room!=s->b.work->room||gh_scene_at_get_jump_002c2ae0(&s->scene_at,gate->jump,unit)||unit->bytes!=identity)continue;
  const uint8_t *row=unit->bytes;
  if(unit->size!=0x9c||row[0x35]!=1||row[0x79]!=gate->jump||row[0x7a]||!(row[0x3b]&8)||
     u32(row+0x40)||row[0x44]!=0xff)return GH_AT_UNSUPPORTED;
  const uint32_t callback=u32(row+0x3c);
  if((gate->room==0x303||gate->room==0x304)&&(!(row[0x34]&1u)||row[0x39]!=4||row[0x3a]!=0x20||row[0x3b]!=8))return GH_AT_UNSUPPORTED;
  if(callback!=gate->callback&&!(gate->room==0x205&&callback==0x440&&
      s->room_state.active&&s->room_state.size>=8&&(u32(s->room_state.active+4)&gate->flag)))
   return GH_AT_UNSUPPORTED;
  if(index)*index=(int32_t)i;
  return GH_AT_OK;
 }
 return GH_AT_UNSUPPORTED;
}

/* R205 JMP1 remains a scenario action after payment. It plays EV1E,
 * reserves EV03 in R110, and only then hands off to R203. */
static void room_r205_exit_00000440(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *pc=&s->r205_task_frontier;
 if(argument||s->b.work->room!=0x205||!s->b.event_reserve||!s->b.begin_event_room_jump){
  *pc=0x440;return;
 }
 if(room_play_event_wait(s,0x1e,pc))return;
 gh_event_reserve_work reserve={.flags=0x13,.mode=3,.destination_room=0x203};
 const uint32_t pose[]={0x3d75c28f,0x3ca3d70a,0x41675c29,0x4047f1e6};
 memcpy(reserve.position,pose,12);memcpy(&reserve.yaw,pose+3,4);
 *s->b.event_reserve=reserve;
 const float zero[3]={0};
 if(room_event_begin_jump(s,0x110,zero,0,0,0,1,pc)){
  if(!*pc)*pc=0x2c4548;
  return;
 }
 *pc=0;
}

static void room_stage2_key_notice(void *context,int32_t index)
{
 gh_game_services *s=context;
 uint32_t *frontier=s->b.work->room==0x303?&s->r303_task_frontier:
  s->b.work->room==0x304?&s->r304_task_frontier:
  s->b.work->room==0x300?&s->r300_task_frontier:
  s->b.work->room==0x205?&s->r205_task_frontier:
  s->b.work->room==0x204?&s->r204_task_frontier:&s->r200_task_frontier;
 if((uint32_t)index>=sizeof(stage2_gates)/sizeof(stage2_gates[0])){*frontier=0x2c2138;return;}
 const stage2_gate *gate=&stage2_gates[index];
 if(s->b.work->room!=gate->room||!s->room_state.active||s->room_state.size<8){
  *frontier=gate->callback;return;
 }
 if(gate->room==0x204&&(u32(s->room_state.active+4)&gate->flag))return;
 uint8_t *keys=s->b.save.bytes+0x6c;
 if((int32_t)u32(keys)<gate->required){
  if(room_message_inline_002c41c8(s,gate->message,frontier))return;
  /* R304 REL17D0 explicitly ends the soft event again, then exits.
   * It must not fall through to the positive branch's key clear. */
  if(gate->room==0x304){gh_soft_event_end end={0};(void)room_r100_end_live_soft(s,&end,frontier);}
  return;
 }
 if(!s->room_state.active||s->room_state.size<(size_t)gate->deposit+4){
  *frontier=gate->save_call;
  return;
 }
 /* R300 REL0CE8 consumes the carried keys before SeCall and the
  * blocking message. REL0D48 resets the jump before setting the flag. */
 /* R303 REL300 and R304 REL17E8 also consume every key before 2:14. */
 const int consume_first=gate->room==0x300||gate->room==0x303||gate->room==0x304;
 if(consume_first)w32(keys,0);
 if(room_r100_program_se(s,0x14,frontier))return;
 if(room_message_inline_002c41c8(s,(uint16_t)(gate->message+1),frontier))return;

 gh_at_native_unit jump;
 if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,gate->jump,&jump)||
    stage2_locked_gate(s,jump.bytes,&jump,NULL)){
  *frontier=0x2c2ae0;
  return;
 }
 if(consume_first){
  if(gh_scene_at_reset_unit_002c2808(&s->scene_at,jump)){*frontier=0x2c2808;return;}
  if(gate->flag)w32(s->room_state.active+4,u32(s->room_state.active+4)|gate->flag);
  return;
 }
 /* 12C4/13FC record the balance after the blocking message.
  * R204 REL1878 clears the key count without a deposit. */
 if(gate->deposit){
  uint8_t *deposited=s->room_state.active+gate->deposit;
  w32(deposited,u32(deposited)+u32(keys));
 }
 w32(keys,0);
 uint8_t *flags=s->room_state.active+4;
 w32(flags,u32(flags)|gate->flag);
 if(gate->room==0x205){
  if(gh_scene_at_set_jump_info_002c2750(&s->scene_at,jump,0xff,0x440,0,0))*frontier=0x2c2750;
 }else if(gh_scene_at_reset_unit_002c2808(&s->scene_at,jump))*frontier=0x2c2808;
}

/* R305 area 1 uses the same button callback as the scripted gates,
 * but points to a regular SCA unit, not a JMP or a key balance. */
static gh_scene_at_status room_button_script_unit(gh_game_services *s,const void *identity,
 gh_at_native_unit *unit,int32_t *index)
{
 if(s->b.work->room!=0x305)return stage2_locked_gate(s,identity,unit,index);
 if(!s->r305_work.pointer||s->r305_init_stage!=30||!identity||
    gh_scene_at_find_id_002c3118(&s->scene_at,1,unit)||unit->bytes!=identity||unit->size!=0x9c)
  return GH_AT_UNSUPPORTED;
 const uint8_t *p=unit->bytes;
 if(!(p[0x34]&1)||p[0x35]!=2||p[0x36]!=1||p[0x37]||p[0x39]!=4||p[0x3a]!=14||
    p[0x3b]!=8||u32(p+0x3c)!=0x508||u32(p+0x40)||p[0x44]!=0xff)return GH_AT_UNSUPPORTED;
 if(index)*index=0;
 return GH_AT_OK;
}

gh_action_step_status gh_game_services_stage2_gate_action(void *context,uint32_t entry,
 void *argument,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!frontier)return GH_ACTION_STEP_ARGUMENT;
 *frontier=entry;
 gh_at_native_unit unit;
 int32_t index;
 if (s->b.work && s->b.work->room == 0x405 && entry == 0x2c2138) {
   if (gh_scene_at_get_jump_002c2ae0(&s->scene_at, 1, &unit) || unit.bytes != argument || !unit.bytes ||
       u32(unit.bytes + 0x3c) != 0x250)
     return GH_ACTION_STEP_UNSUPPORTED;
   if (gh_scenario_clear_pad_0031b410(s->b.work)) {
     *frontier = 0x31b410;
     return GH_ACTION_STEP_CALLEE;
   }
   w32((uint8_t *)s->b.work + 8, 0);
   w32(unit.bytes + 0x50, u32(unit.bytes + 0x50) | 0x02000000u);
   const gh_scene_scenario_view scene = {s->scenario_scalar, sizeof(s->scenario_scalar), &s->scenario};
   int32_t slot;
   if (gh_scenario_exec_002c3890(scene, s->scenario_threads, -1, room_r405_start_event4c, s, 0, &slot,
                                 frontier))
     return GH_ACTION_STEP_CALLEE;
   if (slot >= 0)
     w32(scene.bytes + 0x58 + (size_t)slot * 8, unit.handle);
   *frontier = 0;
   return GH_ACTION_STEP_OK;
 }
 if(entry!=0x2c2138||room_button_script_unit(s,argument,&unit,&index))
  return GH_ACTION_STEP_UNSUPPORTED;
 const int dogs=s->b.work->room==0x305;
 if(!dogs&&(!s->b.save.bytes||s->b.save.size<0x70)){
  *frontier=0x1faa00;return GH_ACTION_STEP_BOUNDS;
 }
 if(gh_scenario_clear_pad_0031b410(s->b.work)){
  *frontier=0x31b410;return GH_ACTION_STEP_CALLEE;
 }
 w32((uint8_t *)s->b.work+8,0);
 w32(unit.bytes+0x50,u32(unit.bytes+0x50)|0x02000000u);
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
 int32_t slot;
 const int r205_exit=s->b.work->room==0x205&&u32(unit.bytes+0x3c)==0x440;
 if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,
    dogs?room_r305_area:r205_exit?room_r205_exit_00000440:room_stage2_key_notice,s,r205_exit?0:index,&slot,frontier)){
  if(!*frontier)*frontier=0x2c38d8;
  return GH_ACTION_STEP_CALLEE;
 }
 if(slot>=0)w32(scene.bytes+0x58+(size_t)slot*8,unit.handle);
 *frontier=0;
 return GH_ACTION_STEP_OK;
}

gh_scene_at_status gh_game_services_stage2_action_offer(void *context,
 const gh_scene_at_task_request *request,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!request||!frontier)return GH_AT_ARGUMENT;
 *frontier=0x1f7858;
 if((s->b.work->room==0x303||gh_room_boss_message(s->b.work->room))&&request->entry_address==0x2c2330)
  return gh_game_services_r103_action_offer(s,request,frontier);
 if (s->b.work && s->b.work->room == 0x405 && request->entry_address == 0x2c2138) {
   gh_at_native_unit unit;
   if (request->argument_mode != 2 || request->raw_argument ||
       gh_scene_at_get_jump_002c2ae0(&s->scene_at, 1, &unit) || unit.bytes != request->unit.bytes ||
       unit.handle != request->unit.handle || unit.size != request->unit.size || !unit.bytes ||
       !(unit.bytes[0x34] & 1) || u32(unit.bytes + 0x3c) != 0x250 || request->group != unit.bytes[0x39] ||
       request->mode != unit.bytes[0x3a])
     return GH_AT_UNSUPPORTED;
   const gh_action_set_request action = {.priority = request->group,
                                         .life = request->mode,
                                         .callback_id = request->entry_address,
                                         .argument = unit.bytes,
                                         .kind = 2};
   int emitted;
   unsigned index;
   return gh_action_button_set_001f7858(&s->action_buttons, &action, &emitted, &index, frontier)
              ? GH_AT_UNSUPPORTED
              : GH_AT_OK;
 }
 const int opened=request->entry_address==0x2c2078;
 if((s->b.work->room!=0x200&&s->b.work->room!=0x204&&s->b.work->room!=0x300&&s->b.work->room!=0x303&&s->b.work->room!=0x304&&s->b.work->room!=0x305&&
     !(!opened&&s->b.work->room==0x205)&&!(opened&&(s->b.work->room==0x201||s->b.work->room==0x203||s->b.work->room==0x206||gh_room_exit_jump_index(s->b.work->room)>=0)))||
    request->argument_mode!=2||request->raw_argument||
    (!opened&&request->entry_address!=0x2c2138))return GH_AT_UNSUPPORTED;
 gh_at_native_unit unit;
 const gh_scene_at_status resolved=opened?room_action_jump_unit(s,request->unit.bytes,&unit,frontier):
     room_button_script_unit(s,request->unit.bytes,&unit,NULL);
 if(resolved||request->unit.bytes!=unit.bytes||
    request->unit.size!=unit.size||request->unit.handle!=unit.handle||
    request->group!=unit.bytes[0x39]||request->mode!=unit.bytes[0x3a])
  return GH_AT_UNSUPPORTED;
 const gh_action_set_request action={.priority=request->group,.life=request->mode,
    .callback_id=request->entry_address,.argument=unit.bytes,.kind=2};
 int emitted;
 unsigned index;
 if(gh_action_button_set_001f7858(&s->action_buttons,&action,&emitted,&index,frontier)){
  if(!*frontier)*frontier=0x1f7858;
  return GH_AT_UNSUPPORTED;
 }
 return GH_AT_OK;
}
gh_scene_at_status gh_game_services_r200_area_dispatch(void *context,uint32_t entry,
 gh_at_native_unit area,uint8_t trigger,int *original_return,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!original_return||!frontier)return GH_AT_ARGUMENT;
 *frontier=0x2c2138;
 if(s->b.work->room!=0x200||entry!=0x2c2138||!area.bytes||area.size!=0x9c||
    area.bytes[0x37]||u32(area.bytes+0x40)||area.bytes[0x44]!=0xff)
  return GH_AT_UNSUPPORTED;
 const uint8_t id=area.bytes[0x36];
 const uint32_t rel=u32(area.bytes+0x3c);
 if(id==1){
  if(area.bytes[0x35]!=3||area.bytes[0x3b]!=1||trigger!=0x11||rel!=0x830||
     !s->room_state.active||s->room_state.size<8||
     !(u32(s->room_state.active+4)&0x04000000u))return GH_AT_UNSUPPORTED;
 }else if(area.bytes[0x35]!=2||(id!=0&&id!=6)||rel!=(id==6?0xc90u:0x510u))
  return GH_AT_UNSUPPORTED;
 gh_at_native_unit canonical;
 if(gh_scene_at_find_id_002c3118(&s->scene_at,id,&canonical)||
    canonical.handle!=area.handle||canonical.bytes!=area.bytes)
  return GH_AT_UNSUPPORTED;
 *original_return=1;
 if(id==1||id==6){
  gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
  int32_t slot;
  if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,
      id==1?room_r200_intermediate_00000830:room_r200_at06_00000c90,s,0,&slot,frontier))
   return GH_AT_UNSUPPORTED;
  if(slot>=0)w32(scene.bytes+0x58+(size_t)slot*8,trigger);
  *frontier=0;
  return GH_AT_OK;
 }
 if(!s->r200_entry_started){
  gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
  int32_t slot;
  if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r200_entry_00000510,s,0,&slot,frontier))
   return GH_AT_UNSUPPORTED;
  if(slot>=0)w32(scene.bytes+0x58+(size_t)slot*8,trigger);
  s->r200_entry_started=1;
 }
 *frontier=0;
 return GH_AT_OK;
}

static void room_r201_intro_00001698(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *pc=&s->r201_task_frontier;
 if(argument||s->b.work->room!=0x201){*pc=0x1698;return;}
 if(room_wait_event_start_ok_002c3e88(s,pc))return;
 if(gh_task_threads_sleep(s->scenario_threads,60)!=GH_THREAD_OK){*pc=0x2d5aa0;return;}
 gh_soft_event_start start={0};
 gh_room_camera_start camera={0};
 if(room_r100_start_soft(s,&start,0,pc)||room_r100_set_camera(s,&camera,"A00",pc))return;
 for(uint8_t i=2;i<=3;i++)
  if(gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies,s->b.init,i,0,pc))return;
 if(room_r100_program_se(s,0x96,pc))return;
 for(;;){
  int ended=0;
  if(room_r100_camera_ended(s,&ended,pc))return;
  if(ended)break;
  if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK){*pc=0x2d5aa0;return;}
 }
 gh_soft_event_end end={0};
 if(room_r100_end_live_soft(s,&end,pc))return;
 w32(s->room_state.active+4,u32(s->room_state.active+4)|0x20000000u);
 /* REL17C4..18F8 supplies a distinct pose for the retry snapshot. */
 const uint32_t position[]={0x3e99999a,0x40228f5c,0x4328428f},rotation[]={0,0xc045b5fd,0};
 (void)room_checkpoint_pose(s,position,rotation,pc);
}

static void room_r201_pair_00000fd0(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *pc=&s->r201_task_frontier;
 if(argument||s->b.work->room!=0x201||!s->r201_work.pointer){*pc=0xfd0;return;}
 const uint32_t flags=u32(s->room_state.active+4);
 if(u32(s->r201_work.pointer)||(flags&0x80000000u))return;
 if(!(flags&0x20000000u)){
  int32_t slot;
  const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
  if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r201_intro_00001698,s,0,&slot,pc)){
   if(!*pc)*pc=0x2c3890;
   return;
  }
  if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK){*pc=0x2d5aa0;return;}
 }
 while(!u32(s->r201_work.pointer)){
  gh_game_title_player *survivor=NULL;
  unsigned dead=0;
  for(uint8_t i=2;i<=3;i++){
   gh_game_title_player *actor=NULL;
   int defeated=1;
   if(gh_enemy_manager_get_00290868(s->b.init,i,&actor)){*pc=0x295978;return;}
   if(actor&&gh_r100_enemy_dead_0028fb38(&s->room_state,actor,&defeated)){*pc=0x28fb38;return;}
   if(defeated)++dead;
   else survivor=actor;
  }
  if(dead==2){*pc=0x1134;return;}
  if(dead&&survivor){
   w32(survivor->view.bytes+0x560,0x3d9);
   uint8_t *flags5ec=(uint8_t *)s->b.work+0x5ec;
   w32(flags5ec,u32(flags5ec)|0x80000000u);
   return;
  }
  if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK){*pc=0x2d5aa0;return;}
 }
}

static void room_r201_entry_00000828(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *pc=&s->r201_task_frontier;
 uint8_t *work=s->r201_work.pointer;
 if(!work||s->b.work->room!=0x201||!s->room_state.active||s->room_state.size<8||
    (argument!=0&&argument!=1)){*pc=0x828;return;}
 static const unsigned fields[]={16,20,24,4,8,12};
 for(unsigned i=0;i<sizeof(fields)/sizeof(*fields);i++){
  const uint32_t handle=u32(work+fields[i]);
  if(!handle)continue;
  gh_title_player_view view={0};
  if(gh_om_factory_object_view(&s->om_factory,handle,&view)||!view.bytes||view.size<0x254){*pc=0x844;return;}
  w32(view.bytes+0x250,u32(view.bytes+0x250)|2u);
 }
 w32(work,0);
 if(room_release_enemies_002908c0(s,1,pc))return;
 for(uint8_t i=2;i<=3;i++){
  gh_enemy_ems_set_call set={0};
  gh_game_title_player *actor=NULL;
  if(gh_enemy_ems_set_002952d0(s->enemies,&set,i,&actor,pc)){if(!*pc)*pc=0x2952d0;return;}
 }
 for(uint8_t i=2;i<=3;i++)
  if(gh_enemy_ems_set_stamp_alpha_00296230(s->enemies,s->b.init,i,0,pc))return;
 static const uint8_t ids[]={0,2,1,3,5,6,10,7,11};
 for(unsigned i=0;i<sizeof(ids);i++)
  if(room_set_area_enabled(s,ids[i],ids[i]==1||ids[i]==3,pc))return;
 gh_at_native_unit jump;
 if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,3,&jump)){*pc=0x2c2ae0;return;}
 const int open=(u32(s->room_state.active+4)&0x80000000u)!=0;
 if(open?gh_scene_at_reset_unit_002c2808(&s->scene_at,jump):
    gh_scene_at_set_jump_info_002c2750(&s->scene_at,jump,0xff,0x2430,0,0)){
  *pc=open?0x2c2808:0x2c2750;return;
 }
 if(room_set_area_enabled(s,8,!open,pc))return;
 /* 2778 sees the phase zero stored at 08F4. */
 if(!argument&&room_r100_checkpoint(s,pc)){if(!*pc)*pc=0x2c05b0;return;}
 gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
 int32_t slot;
 if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r201_pair_00000fd0,s,0,&slot,pc))
  if(!*pc)*pc=0x2c3890;
}

gh_scene_at_status gh_game_services_r201_area_dispatch(void *context,uint32_t entry,
 gh_at_native_unit area,uint8_t trigger,int *original_return,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!original_return||!frontier)return GH_AT_ARGUMENT;
 *frontier=0x2c2138;
 if(s->b.work->room!=0x201||entry!=0x2c2138||!area.bytes||area.size!=0x9c||
    area.bytes[0x37]||area.bytes[0x44]!=0xff)return GH_AT_UNSUPPORTED;
 const uint8_t id=area.bytes[0x36];
 gh_at_native_unit canonical;
 if((id!=0&&id!=2)||u32(area.bytes+0x3c)!=0x828||u32(area.bytes+0x40)!=(unsigned)(id==2)||
    gh_scene_at_find_id_002c3118(&s->scene_at,id,&canonical)||
    canonical.handle!=area.handle||canonical.bytes!=area.bytes)return GH_AT_UNSUPPORTED;
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
 int32_t slot;
 if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r201_entry_00000828,s,id==2,&slot,frontier))
  return GH_AT_UNSUPPORTED;
 if(slot>=0)w32(scene.bytes+0x58+(size_t)slot*8,trigger);
 *original_return=1;*frontier=0;
 return GH_AT_OK;
}

static int room_r204_set_enemy(gh_game_services *s,uint8_t stamp)
{
 return room_script_spawn_stamp(s,stamp,&s->r204_task_frontier);
}

/* REL1178 publishes the high bit only after EV2C restores the room actors. */
static void room_r204_intro_00001178(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *pc=&s->r204_task_frontier;
 if(argument||s->b.work->room!=0x204||!s->b.fade||!s->b.display){*pc=0x1178;return;}
 if(room_wait_event_start_ok_002c3e88(s,pc))return;
 uint8_t *work=(uint8_t *)s->b.work;
 const gh_screen_fade_context fade={s->b.display->screen_width,
   s->b.display->gs_y_origin,u32(work+0x564),u32(work+0x5e0)};
 if(gh_screen_fade_start_00307208(s->b.fade,&fade,0,10,0,0,0,0)){*pc=0x307208;return;}
 if(room_play_event_wait(s,0x2c,pc)||room_r204_set_enemy(s,0xd))return;
 gh_r100_om_view object;
 if(gh_r100_find_om_0014fd98(&s->pools,room_r100_om_view,s,"dy_30",&object,pc))return;
 if(object.bytes){
  if(object.size<0x254){*pc=0x14fd98;return;}
  w32(object.bytes+0x250,u32(object.bytes+0x250)&~2u);
 }
 w32(work+0x5ec,u32(work+0x5ec)|0x80000000u);
}

static int room_r204_create_bombs(gh_game_services *s,uint32_t *pc)
{
 static const uint32_t position[]={0xc115eb85,0xc094cccd,0xc1eb0a3d};
 static const uint32_t rotation[]={0,0x40490fdb,0};
 for(unsigned i=0;i<2;i++){
  gh_om_object *bomb=NULL;
  if(gh_om_factory_create_0030fa98(&s->om_factory,&s->r204_bombs[i],0x3bb,0xffff,&bomb)||!bomb){
   *pc=s->om_factory.frontier?s->om_factory.frontier:0x30fa98;
   return 1;
  }
  w32((uint8_t *)s->r204_work.pointer+4+4*i,bomb->handle);
  if(gh_om_factory_initialize_runtime_3bb(&s->om_factory,bomb)){
   *pc=s->om_factory.frontier?s->om_factory.frontier:0x1b81a8;
   return 1;
  }
  /* VT428B58 +74 and +7C select the base SetPos / SetRot setters. */
  uint8_t *bytes=bomb->view.bytes;
  if(!bytes||bomb->view.size<0x5bc||!bomb->view.alias_f0){*pc=0x1b7e50;return 1;}
  memcpy(bytes+0x490,position,sizeof(position));
  memcpy(bomb->view.alias_f0,position,sizeof(position));
  if(i)memcpy(bytes+0x100,rotation,sizeof(rotation));
  w32(bytes+0x5b8,u32(bytes+0x5b8)|0x10u);
 }
 return 0;
}

static gh_om_frame_runtime room_om_runtime(gh_game_services *s);
static int room_r204_dead(gh_game_services *,uint8_t,int *);

/* 295F28 checks cEm00 before calling 26ECC0. 4479C8 identifies that
 * native class even when its EMS resource is shared by several aliases. */
static int room_r204_active(gh_game_services *s,uint8_t stamp,int *active)
{
 gh_game_title_player *actor=NULL;
 if(gh_enemy_manager_get_00290868(s->b.init,stamp,&actor)){
  s->r204_task_frontier=0x295978;return 1;
 }
 *active=0;
 if(!actor||actor->view.original_vtable214!=0x4479c8)return 0;
 if(!actor->view.bytes||actor->view.size<0x16d4){
  s->r204_task_frontier=0x26ecc0;return 1;
 }
 *active=(u32(actor->view.bytes+0x16d0)&2u)!=0;
 return 0;
}

/* REL09C8 has its own scheduler slot. Do not advance the second group
 * until the cutscene thread publishes Sys+5EC bit 31. */
static void room_r204_bombs_000009c8(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *pc=&s->r204_task_frontier;
 if(argument||s->b.work->room!=0x204||!s->r204_work.pointer||
    !s->room_state.active||s->room_state.size<0x1620||!s->b.sound_control){*pc=0x9c8;return;}
 gh_at_native_unit at;
 float center[3];
 if(gh_scene_at_find_id_002c3118(&s->scene_at,4,&at)||!at.bytes||
    gh_scene_at_center_002c0e78(at,center)){*pc=0x2c2a48;return;}
 uint8_t *flags=s->room_state.active+4;
 uint8_t *counter=s->room_state.active+0x161c;
 const uint8_t *system=(const uint8_t *)s->b.work+0x5ec;
 w32(flags,u32(flags)|0x80000000u);
 static const uint8_t first[]={0,3,4},second[]={5,6,7};
 unsigned phase=0,delay=0;
 int sent_one=0,sent_seven=0;
 while(!u32(s->r204_work.pointer)&&!(u32(system)&0x40000000u)){
  if(!phase){
   if(room_r204_create_bombs(s,pc))return;
   gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
   int32_t slot;
   if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r204_intro_00001178,s,0,&slot,pc)){
    if(!*pc)*pc=0x2c3890;
    return;
   }
   s->b.sound_control->bgm_state_13c=2;
   phase=1;
  }else if(phase==1&&(u32(system)&0x80000000u)){
   for(unsigned i=0;i<sizeof(first);i++){
    if(room_r204_set_enemy(s,first[i])||
       gh_enemy_ems_set_stamp_radar_type_00295ee0(s->enemies,s->b.init,first[i],4,pc))return;
    if(i==u32(counter)&&gh_enemy_ems_start_stamp_action_00295ce8(s->enemies,s->b.init,first[i],pc))return;
   }
   for(unsigned i=0;i<sizeof(second);i++)if(room_r204_set_enemy(s,second[i]))return;
   w32(counter,u32(counter)+1);
   /* SE can retain the issuing request until the next sound update. */
   s->r204_bomb_runtime=room_om_runtime(s);
   if(gh_om3bb_set_fire_001b8480(&s->r204_ignition,&s->om_factory,s->r204_bombs[0].object,
      &s->r204_bomb_runtime,pc)){
    if(!*pc)*pc=0x1b8480;
    return;
   }
   phase=2;delay=450;
  }else if(phase==2){
   const uint32_t i=u32(counter);
   if(i>=sizeof(first)){*pc=0xdb0;return;}
   if(delay)delay--;
   int active;
   if(room_r204_active(s,first[i],&active))return;
   if(active||!delay){
    if(!active&&gh_enemy_ems_start_stamp_action_00295ce8(s->enemies,s->b.init,first[i],pc))return;
    w32(counter,i+1);
    phase=3;
   }
  }else if(phase==3){
   for(unsigned i=0;i<2;i++){
    unsigned bomb;
    if(gh_om3bb_ck_bomb_001b8718(&s->om_factory,s->r204_bombs[i].object,&bomb)){
     *pc=0x1b8718;return;
    }
    if(bomb){*pc=0x1558;return;}
   }
   /* REL1A48 counts dead stamps in both lists and 1. REL19A8 counts
    * survivors of the first three only. No global enemy total is used. */
   static const uint8_t order[]={0,3,4,1,5,6,7};
   unsigned deaths=0,alive_first=0;
   for(unsigned i=0;i<sizeof(order);i++){
    int dead;
    if(room_r204_dead(s,order[i],&dead))return;
    deaths+=dead!=0;
    alive_first+=i<3&&!dead;
   }
   if(deaths==7){*pc=0x12d8;return;}
   const uint32_t i=u32(counter);
   if(i<sizeof(first)&&alive_first<2){
    w32(counter,i+1);
    if(gh_enemy_ems_start_stamp_action_00295ce8(s->enemies,s->b.init,first[i],pc))return;
   }
   if(deaths>=4&&!sent_one){
    int active;
    if(room_r204_active(s,1,&active))return;
    if(!active){
     float destination[3];
     if(!s->title_player.view.alias_f0){*pc=0x295f80;return;}
     memcpy(destination,s->title_player.view.alias_f0,sizeof(destination));
     if(gh_enemy_ems_set_stamp_goto_00295f80(s->enemies,s->b.init,1,destination,2,0,pc))return;
    }
    sent_one=1;
   }
   if(deaths>=6&&!sent_seven){
    int active;
    if(room_r204_active(s,7,&active))return;
    if(!active&&gh_enemy_ems_start_stamp_action_00295ce8(s->enemies,s->b.init,7,pc))return;
    sent_seven=1;
   }
  }
  if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK){*pc=0x2d5aa0;return;}
  if(*pc)return;
 }
 s->b.sound_control->bgm_state_13c=0;
 room_set_area_enabled(s,4,0,pc);
}

static int room_r204_hide(gh_r100_om_view object,uint32_t *frontier)
{
 if(!object.bytes)return 0;
 if(object.size<0x254){*frontier=0x14fd98;return 1;}
 w32(object.bytes+0x250,u32(object.bytes+0x250)|2u);
 return 0;
}

static int room_r204_boxes(gh_game_services *s,int second,uint32_t *frontier)
{
 /* REL1BD8 returns immediately. Both areas then visit box_15 ... box_28. */
 for(unsigned i=15;i<=28;++i){
  char name[]="box_00";
  name[4]=(char)('0'+i/10);
  name[5]=(char)('0'+i%10);
  gh_r100_om_view object;
  if(gh_r100_find_om_0014fd98(&s->pools,room_r100_om_view,s,name,&object,frontier))return 1;
  if(!object.bytes)continue;
  if(object.size<0x254){*frontier=0x14fd98;return 1;}
  uint8_t *flags=object.bytes+0x250;
  w32(flags,second?u32(flags)&~2u:u32(flags)|2u);
 }
 return gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,2,second,frontier)!=0;
}

static int room_r204_dead(gh_game_services *s,uint8_t stamp,int *dead)
{
 gh_game_title_player *actor;
 if(gh_enemy_manager_get_00290868(s->b.init,stamp,&actor)){
  s->r204_task_frontier=0x295978;return 1;
 }
 *dead=1;
 if(actor&&gh_r100_enemy_dead_0028fb38(&s->room_state,actor,dead)){
  s->r204_task_frontier=0x28fb38;return 1;
 }
 return 0;
}

static void room_r204_far_00000648(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *pc=&s->r204_task_frontier;
 if((argument!=0&&argument!=1)||s->b.work->room!=0x204||!s->r204_work.pointer||
    !s->room_state.active||s->room_state.size<8){*pc=0x648;return;}
 w32(s->r204_work.pointer,1);
 static const char *const names[]={"dy_30","poll_31"};
 for(unsigned i=0;i<2;i++){
  gh_r100_om_view object;
  if(gh_r100_find_om_0014fd98(&s->pools,room_r100_om_view,s,names[i],&object,pc)||
     room_r204_hide(object,pc))return;
 }
 if(room_release_enemies_002908c0(s,1,pc))return;
 static const uint8_t group[]={0x3f,10,11,12};
 for(unsigned i=0;i<sizeof(group);i++)if(room_r204_set_enemy(s,group[i]))return;
 if(u32(s->room_state.active+4)&0x20000000u){
  if(room_r204_set_enemy(s,8)||room_r204_set_enemy(s,9)||room_set_area_enabled(s,5,0,pc))return;
 }else{
  int dead;
  if(room_set_area_enabled(s,5,1,pc)||room_r204_dead(s,10,&dead))return;
  if(!dead&&(room_r204_dead(s,11,&dead)||(!dead&&room_set_area_enabled(s,5,1,pc))))return;
 }
 static const uint8_t disabled[]={4,2,3,15};
 for(unsigned i=0;i<sizeof(disabled);i++)if(room_set_area_enabled(s,disabled[i],0,pc))return;
 if(room_set_area_enabled(s,0,1,pc)||room_set_area_enabled(s,1,1,pc)||room_r204_boxes(s,1,pc))return;
 if(!argument&&room_r100_checkpoint(s,pc)){if(!*pc)*pc=0x2c05b0;return;}
 *pc=0;
}

/* REL1000 and 1B88 send the last actor only after both guards die. */
static void room_r204_reinforce_00001000(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *pc=&s->r204_task_frontier;
 if(argument||s->b.work->room!=0x204||!s->title_player.ready||
    !s->title_player.view.alias_f0){*pc=0x1000;return;}
 int last;
 if(room_r204_dead(s,12,&last)||last)return;
 float position[3];
 for(uint8_t stamp=10;stamp<=11;stamp++){
  memcpy(position,s->title_player.view.alias_f0,sizeof(position));
  if(gh_enemy_ems_set_stamp_goto_00295f80(s->enemies,s->b.init,stamp,position,2,0,pc))return;
 }
 if(room_set_area_enabled(s,5,0,pc))return;
 for(;;){
  int a,b;
  if(room_r204_dead(s,12,&last)||last||room_r204_dead(s,10,&a)||room_r204_dead(s,11,&b))return;
  if(a&&b)break;
  if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK){*pc=0x2d5aa0;return;}
  if(*pc)return;
 }
 memcpy(position,s->title_player.view.alias_f0,sizeof(position));
 if(gh_enemy_ems_set_stamp_goto_00295f80(s->enemies,s->b.init,12,position,2,0,pc)&&!*pc)*pc=0x295f80;
}

static void room_r204_entry_00000348(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *frontier=&s->r204_task_frontier;
 if((argument!=0&&argument!=1)||s->b.work->room!=0x204||!s->r204_work.pointer||
    !s->room_state.active||s->room_state.size<8){*frontier=0x348;return;}
 w32(s->r204_work.pointer,0);
 if(room_release_enemies_002908c0(s,1,frontier))return;
 if(room_r204_set_enemy(s,7))return;
 gh_r100_om_view object;
 if(gh_r100_find_om_0014fd98(&s->pools,room_r100_om_view,s,"dy_30",&object,frontier))return;
 const uint32_t flags=u32(s->room_state.active+4);
 const int first=!argument&&!(flags&0x80000000u);
 if(first){
  if(!s->b.fade||!s->b.display){*frontier=0x307208;return;}
  const uint8_t *work=(const uint8_t *)s->b.work;
  const gh_screen_fade_context fade={s->b.display->screen_width,
   s->b.display->gs_y_origin,u32(work+0x564),u32(work+0x5e0)};
  if(gh_screen_fade_start_00307208(s->b.fade,&fade,0,10,0,0,0xff000000u,0)){
   *frontier=0x307208;return;
  }
  gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
  int32_t slot;
  if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r204_bombs_000009c8,s,0,&slot,frontier)){
   if(!*frontier)*frontier=0x2c3890;
   return;
  }
 }
 if(room_r204_hide(object,frontier)||
    gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,1,first,frontier))return;
 if((flags&0x80000000u)&&room_set_area_enabled(s,4,0,frontier))return;
 static const uint8_t disable[]={5,0,1},enable[]={2,3,15};
 for(size_t i=0;i<sizeof(disable);++i)if(room_set_area_enabled(s,disable[i],0,frontier))return;
 for(size_t i=0;i<sizeof(enable);++i)if(room_set_area_enabled(s,enable[i],1,frontier))return;
 if(!(flags&0x40000000u)){
  gh_at_native_unit jump;
  if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,2,&jump)||!jump.bytes||
     gh_scene_at_set_jump_info_002c2750(&s->scene_at,jump,0xff,stage2_gates[2].callback,0,0)){
   *frontier=0x2c2750;return;
  }
 }
 if(room_r204_boxes(s,0,frontier))return;
 if(!argument&&room_r100_checkpoint(s,frontier)){if(!*frontier)*frontier=0x2c05b0;return;}
 *frontier=0;
}

gh_scene_at_status gh_game_services_r204_area_dispatch(void *context,uint32_t entry,
 gh_at_native_unit area,uint8_t trigger,int *original_return,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!original_return||!frontier)return GH_AT_ARGUMENT;
 *frontier=0x2c2138;
 if(s->b.work->room!=0x204||entry!=0x2c2138||!area.bytes||area.size!=0x9c||
    area.bytes[0x37]||area.bytes[0x44]!=0xff)return GH_AT_UNSUPPORTED;
 const uint8_t id=area.bytes[0x36];
 const int far=id==2||id==3||id==15;
 const uint32_t rel=id<=1?0x348u:far?0x648u:id==5?0x1000u:0;
 const uint32_t argument=id==1||id==3||id==15;
 gh_at_native_unit canonical;
 if(!rel||area.bytes[0x35]!=(id==3?0:2)||u32(area.bytes+0x3c)!=rel||u32(area.bytes+0x40)!=argument||
    gh_scene_at_find_id_002c3118(&s->scene_at,id,&canonical)||
    canonical.handle!=area.handle||canonical.bytes!=area.bytes)return GH_AT_UNSUPPORTED;
 gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
 int32_t slot;
 const gh_native_task_entry task=far?room_r204_far_00000648:
    id==5?room_r204_reinforce_00001000:room_r204_entry_00000348;
 if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,task,s,(int32_t)argument,&slot,frontier))
  return GH_AT_UNSUPPORTED;
 if(slot>=0)w32(scene.bytes+0x58+(size_t)slot*8,trigger);
 *original_return=1;
 *frontier=0;
 return GH_AT_OK;
}

static int room_r101_arena_jumps(gh_game_services *s,int enabled,uint32_t *frontier)
{
 for(unsigned index=2;index<=3;++index){
  gh_at_native_unit unit;
  int applied;
  if(gh_scene_at_get_jump_002c2ae0(&s->scene_at,index,&unit)){
   *frontier=0x2c2ae0;
   return 1;
  }
  if(gh_scene_at_set_enabled(&s->scene_at,unit,enabled,&applied)||!applied){
   *frontier=enabled?0x2c28f8:0x2c29a0;
   return 1;
  }
 }
 return 0;
}

static int room_r101_arena_wave(gh_game_services *s,const uint8_t *stamps,size_t count)
{
 uint32_t *frontier=&s->r101_task_frontier;
 for(size_t i=0;i<count;++i){
  gh_enemy_ems_set_call call={0};
  gh_game_title_player *actor;
  if(gh_enemy_ems_set_002952d0(s->enemies,&call,stamps[i],&actor,frontier)){
   if(!*frontier)*frontier=0x2952d0;
   return 1;
  }
  w32(s->r101_work.pointer,u32(s->r101_work.pointer)+1u);
 }
 for(size_t i=0;i<count;++i){
  if(gh_enemy_ems_start_stamp_action_00295ce8(s->enemies,s->b.init,stamps[i],frontier)){
   if(!*frontier)*frontier=0x295ce8;
   return 1;
  }
 }
 return 0;
}

static int room_r101_arena_wait_clear(gh_game_services *s)
{
 for(;;){
  uint32_t count;
  if(room_live_enemy_count(s,&count)){
   s->r101_task_frontier=0x1808;
   return 1;
  }
  if(!count)return 0;
  if(room_r101_gate_sleep(s,1))return 1;
 }
}

static int room_r101_arena_create_card(gh_game_services *s)
{
 gh_om_runtime_create create={0};
 gh_om_object *card=NULL;
 if(gh_om_factory_create_0030fa98(&s->om_factory,&create,0x3e3,0xffff,&card)){
  s->r101_task_frontier=s->om_factory.frontier?s->om_factory.frontier:0x30fa98;
  return 1;
 }
 if(!card)return 0;
 int initialized=0;
 if(gh_om_factory_initialize_runtime_item_001c0128(&s->om_factory,card,&initialized)||!initialized){
  s->r101_task_frontier=s->om_factory.frontier?s->om_factory.frontier:0x1c0128;
  return 1;
 }
 const uint32_t position[4]={0xc119999a,0,0xc2008f5c,0x3f800000};
 if(gh_om_r101_item_position_001c2630(card->initialization,(const uint8_t *)position)){
  s->r101_task_frontier=card->initialization->frontier?card->initialization->frontier:0x1c2630;
  return 1;
 }
 return 0;
}

static void room_r101_arena_00000d68(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t *frontier=&s->r101_task_frontier;
 if(argument||!s->r101_work.pointer){*frontier=0xd68;return;}
 if(room_r101_gate_sleep(s,1))return;
 uint8_t *flags=s->room_state.active+4;
 w32(flags,u32(flags)|0x20000000u);
 if(room_r101_arena_jumps(s,0,frontier))return;
 if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,4,1,frontier)){
  if(!*frontier)*frontier=0x2db2b0;
  return;
 }

 static const uint8_t first[]={0x16,0x20},first_high[]={0x17};
 static const uint8_t second[]={0x18},second_normal[]={0x27,0x28},second_high[]={0x19,0x21};
 static const uint8_t third[]={0x1a,0x1b,0x22,0x23},third_high[]={0x1c,0x1d,0x24,0x25};
 static const uint8_t fourth[]={0x1e,0x26},fourth_high[]={0x1f};
 static const struct {
  const uint8_t *base,*normal,*high;
  size_t base_count,normal_count,high_count;
 } waves[]={
  {first,NULL,first_high,sizeof(first),0,sizeof(first_high)},
  {second,second_normal,second_high,sizeof(second),sizeof(second_normal),sizeof(second_high)},
  {third,NULL,third_high,sizeof(third),0,sizeof(third_high)},
  {fourth,NULL,fourth_high,sizeof(fourth),0,sizeof(fourth_high)},
 };
 for(size_t i=0;i<sizeof(waves)/sizeof(waves[0]);++i){
  if(room_r101_arena_wave(s,waves[i].base,waves[i].base_count))return;
  unsigned level;
  if(gh_core_save_game_level_001fa010(s->b.save,s->b.boot_elf,s->b.boot_elf_bytes,&level)){
   *frontier=0x1fa010;
   return;
  }
  if(room_r101_arena_wave(s,level>4?waves[i].high:waves[i].normal,
     level>4?waves[i].high_count:waves[i].normal_count)||
     room_r101_arena_wait_clear(s)||room_r101_gate_sleep(s,60)||room_r101_arena_wait_clear(s))
   return;
 }
 if(room_r101_arena_create_card(s)||room_r101_gate_sleep(s,30)||room_r101_gate_fade_seal(s,4,0.02f))
  return;
 if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,4,0,frontier)){
  if(!*frontier)*frontier=0x2db2b0;
  return;
 }
 (void)room_r101_arena_jumps(s,1,frontier);
}

/* 294CA0 revisits the current non-dead, activated RoomSave rows and
 * reapplies saved vitality after their normal native creation. */
static gh_door_status room_r101_restore_ems_00294ca0(gh_game_services *s,uint32_t *frontier)
{
 const uint8_t *page=s->room_state.active;
 if(!page||s->room_state.size<12||page[8]>64||
    s->room_state.size<12+24u*page[8]){
  *frontier=0x294ca0;
  return GH_DOOR_UNSUPPORTED;
 }
 for(unsigned index=0;index<page[8];++index){
  const uint8_t *row=page+12+24u*index;
  if(row[0x14]==1||(u32(row+8)&0x80000000u))continue;
  gh_enemy_ems_set_call call={0};
  gh_game_title_player *actor=NULL;
  if(gh_enemy_ems_set_002952d0(s->enemies,&call,row[0x13],&actor,frontier)){
   if(!*frontier)*frontier=0x294ca0;
   return GH_DOOR_UNSUPPORTED;
  }
  if(actor){
   int16_t hp;
   memcpy(&hp,row+0x16,sizeof(hp));
   if(gh_enemy_apply_saved_vitality_00294f34(actor,hp)){
    *frontier=0x294f34;
    return GH_DOOR_UNSUPPORTED;
   }
  }
 }
 return GH_DOOR_OK;
}

#include "game_services_r101_layers.inc"

static gh_door_status room_r101_side_entry_00001490(gh_game_services *s,uint32_t argument,
 uint32_t *frontier)
{
 const int entering=argument==2;
 if(!entering&&argument!=3){*frontier=0x1490;return GH_DOOR_UNSUPPORTED;}
 if(s->r101_side_door_entry_stage==0){
  if(room_r100_program_se(s,3,frontier))return GH_DOOR_UNSUPPORTED;
  uint8_t *flags=s->room_state.active+4;
  w32(flags,entering?u32(flags)|0x40000000u:u32(flags)&~0x40000000u);
  s->r101_side_door_entry_stage=1;
 }
 if(!entering&&s->r101_side_door_entry_stage==1){
  const gh_door_status restored=room_r101_restore_ems_00294ca0(s,frontier);
  if(restored)return restored;
  static const uint8_t carriers[]={9,7};
  for(unsigned i=0;i<sizeof(carriers);++i){
   gh_game_title_player *actor=NULL;
   if(gh_enemy_manager_get_00290868(s->b.init,carriers[i],&actor)){
    *frontier=0x295e38;
    return GH_DOOR_UNSUPPORTED;
   }
   if(actor)w32(actor->view.bytes+0x560,0x3e3);
  }
  static const float escape[4]={-.53f,0,-49.22f,1};
  for(unsigned stamp=16;stamp<=17;++stamp){
   gh_game_title_player *actor=NULL;
   if(gh_enemy_manager_get_00290868(s->b.init,(uint8_t)stamp,&actor)||
      (actor&&gh_enemy2a2_set_escape_position_00289038(actor,escape))){
    *frontier=0x289038;
    return GH_DOOR_UNSUPPORTED;
   }
  }
  s->r101_side_door_entry_stage=2;
 }
 if(s->r101_side_door_entry_stage<3){
  if(room_r100_checkpoint(s,frontier))return GH_DOOR_UNSUPPORTED;
  s->r101_side_door_entry_stage=3;
 }
 const gh_door_status status=room_r101_layers_00001580(s,frontier);
 if(status)return status;
 w32(s->scenario_scalar+0xf4,0);
 s->r101_side_door_entry_stage=0;
 *frontier=0;
 return GH_DOOR_OK;
}

static gh_door_status room_same_door_pose(gh_game_services *s,const gh_game_door *door,
 uint32_t *frontier)
{
 gh_title_player_view *player=&s->title_player.view;
 if(!s->title_player.ready||!player->bytes||!player->alias_f0)return GH_DOOR_UNSUPPORTED;
 uint8_t *actor=player->bytes;
 if(s->same_room_door_pose_stage==0){
  const uint32_t angles[3]={0,door->yaw_bits,0};
  if(room_r100_successor_player(s,door->position_bits,angles,frontier))
   return GH_DOOR_UNSUPPORTED;
  memcpy(actor+0x30,door->position_bits,12);
  float translation[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};
  float rotation[16],matrix[16],euler[3];
  memcpy(translation+12,player->alias_f0,12);
  memcpy(euler,angles,sizeof(euler));
  if(gh_actor_matrix_rotation_00147728(euler,actor[0x140],rotation,GH_STATIC_BINARY32_REFERENCE,frontier)||
     gh_actor_matrix_product_00147548(translation,rotation,matrix,GH_STATIC_BINARY32_REFERENCE,frontier))
   return GH_DOOR_UNSUPPORTED;
  memcpy(actor+0x80,matrix,sizeof(matrix));
  s->same_room_door_pose_stage=1;
 }
 if(s->same_room_door_pose_stage==1){
  if(room_soft_end_clear(s,player,frontier))return GH_DOOR_UNSUPPORTED;
  uint8_t *work=(uint8_t *)s->b.work;
  w32(work+0x5d8,u32(work+0x5d8)&0xffdfffffu);
  s->same_room_door_pose_stage=2;
 }
 if(s->same_room_door_pose_stage==2){
  if(room_soft_end_camera_both(s,frontier))return GH_DOOR_UNSUPPORTED;
  s->same_room_door_pose_stage=3;
 }
 if(room_soft_end_camera_both(s,frontier))return GH_DOOR_UNSUPPORTED;
 s->scenario_scalar[0x111]=0;
 s->same_room_door_pose_stage=0;
 *frontier=0;
 return GH_DOOR_OK;
}

gh_door_status gh_game_services_same_room_door_step(gh_game_services *s,const gh_game_door *door,
 uint32_t address,uint32_t *frontier)
{
 if(!s||!door||!frontier)return GH_DOOR_ARGUMENT;
 *frontier=address;
 if(door!=&s->door||door->target_room!=-1)return GH_DOOR_UNSUPPORTED;
 const uint32_t entry=u32(s->scenario_scalar+0xf4);
 const uint32_t argument=u32(s->scenario_scalar+0xf8);
 if(s->b.work->room==0x101){
  if(entry!=0x1490||(argument!=2&&argument!=3)||door->point!=5-argument)
   return GH_DOOR_UNSUPPORTED;
  if(address==0x2c4de0)return room_r101_side_entry_00001490(s,argument,frontier);
 } else if (s->b.work->room == 0x501) {
   const uint8_t *control = s->r501_work.pointer;
   if (!control || s->r501_stage != 5 || u32(control + 0x340) != 2 || entry || door->point != 0xff ||
       door->kind || !door->force3a || door->flags != (control[0x399] ? 0 : 0x80000002u))
     return GH_DOOR_UNSUPPORTED;
   if (address == 0x2c4de0) {
     *frontier = 0;
     return GH_DOOR_OK;
   }
 } else if (s->b.work->room == 0x606) {
   gh_at_native_unit unit, checked;
   uint32_t pc;
   if (gh_scene_at_get_jump_002c2ae0(&s->scene_at, 4, &unit) || !unit.bytes ||
       room_action_jump_unit(s, unit.bytes, &checked, &pc) || door->kind || door->point != 5 ||
       door->flags != 2 || entry)
     return GH_DOOR_UNSUPPORTED;
   if (address == 0x2c4de0) {
     *frontier = 0;
     return GH_DOOR_OK;
   }
 } else if (s->b.work->room == 0x200 || s->b.work->room == 0x204) {
   gh_at_native_unit unit;
   uint32_t pc;
   const int point = s->b.work->room == 0x204 ? 3 : 1;
   if (room_action_jump_unit(s, NULL, &unit, &pc) || door->kind != 0 || door->point != point ||
       door->flags != 2 || entry)
     return GH_DOOR_UNSUPPORTED;
   if (address == 0x2c4de0) {
     *frontier = 0;
     return GH_DOOR_OK;
   }
 } else
   return GH_DOOR_UNSUPPORTED;
 if(address!=0x2c4440)return GH_DOOR_UNSUPPORTED;
 return room_same_door_pose(s,door,frontier);
}

static gh_r100_script_status room_r100_scripts_bind(gh_game_services*s){
 if(s->r100_scripts.bound)return GH_R100_SCRIPT_OK;
 gh_scene_scenario_view scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
 gh_r100_script_bindings b={.scenario=scenario,.threads=s->scenario_threads,.room=&s->room_state,
  .work=s->b.work,.disc=s->b.assets->dvd->disc,.init=s->b.init,.pools=&s->pools,
  .soft={.scenario=scenario,.work=s->b.work,.player_abort_00126770=room_soft_player_abort,.context=s},
  .play={.event=s->b.event,.config=s->b.event_config,.work=s->b.work,.player=&s->title_player.view,
   .fade=s->b.fade,.display=s->b.display,.elf=s->b.boot_elf,.elf_bytes=s->b.boot_elf_bytes},
  .register_other=room_r100_register_other,.object_view=room_r100_om_view,
  .get_enemy=room_r100_enemy,.set_escape=room_r100_enemy_escape,
  .collision=room_r100_collision,.door=room_r100_door,
  .end_soft_002c3c10=room_r100_end_soft,.checkpoint_002c05b0=room_r100_checkpoint,.context=s};
 return gh_r100_scripts_bind(&s->r100_scripts,&b);
}
static gh_r100_init_status room_r100_setup(void*p,uint32_t*frontier){
 gh_game_services*s=p;gh_r100_script_status e=room_r100_scripts_bind(s);
 if(!e)e=gh_r100_script_setup_00000bc0(&s->r100_scripts);
 if(frontier)*frontier=s->r100_scripts.frontier_relative?0:s->r100_scripts.frontier;
 /* A direct BC0 failure in another REL body is returned by its owning script;
  * the Init callback has only a main-ELF frontier output. */
 if(e&&s->r100_scripts.frontier_relative){s->r100.frontier=s->r100_scripts.frontier;s->r100.frontier_relative=1;}
 return !e?GH_R100_INIT_OK:e==GH_R100_SCRIPT_UNSUPPORTED?GH_R100_INIT_UNSUPPORTED:GH_R100_INIT_CALLEE;
}
static gh_r100_init_status room_r100_task_exec(void*p,uint32_t entry,int32_t argument,uint32_t*frontier){
 gh_game_services*s=p;if(frontier)*frontier=0;gh_r100_script_status e=GH_R100_SCRIPT_OK;
 uint32_t f=0;int32_t slot=-1;
 if(entry==0x2f30){
  if(!s->r100_roof.bound){gh_r100_roof_bindings b={.room_init=&s->r100,.room=&s->room_state,.pools=&s->pools,
    .actors=&s->scene_tables,.scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},
    .threads=s->scenario_threads,.object_view=room_r100_om_view,.context=s};e=gh_r100_roof_bind(&s->r100_roof,&b);}
  if(!e)e=gh_r100_roof_register_00002f30(&s->r100_roof,argument,&slot);f=s->r100_roof.frontier;
 }else if(entry==0x9b0){
  e=room_r100_scripts_bind(s);if(!e)e=gh_r100_scripts_register_000009b0(&s->r100_scripts,argument,&slot);
  if(!s->r100_scripts.frontier_relative)f=s->r100_scripts.frontier;
 }else if(entry==0x10f8){
  if(!s->r100_counter.bound){gh_r100_counter_bindings b={.room_init=&s->r100,.room=&s->room_state,.init=s->b.init,
    .scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},.threads=s->scenario_threads};
   e=gh_r100_counter_bind(&s->r100_counter,&b);}
  if(!e)e=gh_r100_counter_register_000010f8(&s->r100_counter,argument,&slot);
  if(!s->r100_counter.frontier_relative)f=s->r100_counter.frontier;
 }else if(gh_r100_live_entry(entry)){
  const gh_r100_live_bindings bindings={.scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},
   .threads=s->scenario_threads,.room_init=&s->r100,.room=&s->room_state,.at=&s->scene_at,
   .init=s->b.init,.work=s->b.work,.player=&s->title_player.view,
   .enemies=&s->enemies,.checkpoint=room_r100_checkpoint,.context=s,
   .math=s->b.math_globals,.elf=s->b.boot_elf,.elf_size=s->b.boot_elf_bytes,.scene_tables=&s->scene_tables,
   .start_soft_event=room_r100_start_soft,.set_room_camera=room_r100_set_camera,
   .program_se=room_r100_program_se,.pools=&s->pools,.object_view=room_r100_om_view,
   .camera_ended=room_r100_camera_ended,.end_soft_event=room_r100_end_live_soft,
   .battle_door=room_r100_door,.battle_collision=room_r100_collision,
   .battle_register=room_r100_register_other,.battle_player_pose=room_r100_successor_player};
  e=gh_r100_live_register(&s->r100_live,&bindings,entry,argument,&f);
 }else return GH_R100_INIT_UNSUPPORTED;
 if(e){if(frontier)*frontier=f;return e==GH_R100_SCRIPT_UNSUPPORTED?GH_R100_INIT_UNSUPPORTED:GH_R100_INIT_CALLEE;}
 return GH_R100_INIT_OK;
}
static gh_r100_init_status room_tutorial_init(void*p,uint32_t*frontier){
 gh_game_services*s=p;gh_tutorial_bindings b={.cockpit=s->cockpit,.dvd=s->b.assets->dvd,.room_heap=s->b.assets->heap,
  .id=s->b.id,.fonts=s->b.font,.packed=s->b.packed,.language=s->b.language,.work=s->b.work};
 gh_tutorial_status e=gh_cockpit_tutorial_room_init_00147028(&s->tutorial,&b);
 if(frontier)*frontier=s->tutorial.frontier;
 return !e?GH_R100_INIT_OK:GH_R100_INIT_CALLEE;
}
static gh_r100_init_status room_tutorial_load(void*p,uint16_t kind,int reference,uint32_t*frontier){
 gh_game_services*s=p;gh_object_view resource={0};
 gh_object_status e=gh_game_objects_load_wait_001fe8a0(&s->tutorial_load,s->objects,kind,&s->object_resources,reference,&resource,frontier);
 return !e?GH_R100_INIT_OK:e==GH_OBJECT_UNSUPPORTED?GH_R100_INIT_UNSUPPORTED:GH_R100_INIT_CALLEE;
}
static gh_r100_init_status room_tutorial_create_at(gh_game_services*s,unsigned index,
 uint16_t kind,uint16_t id,gh_r100_om_view*out,uint32_t*frontier){
 *out=(gh_r100_om_view){0};
 gh_scene_placement_status e=gh_om_factory_create_0030fa98(&s->om_factory,&s->tutorial_create[index],kind,id,&s->tutorial_objects[index]);
 if(frontier)*frontier=s->om_factory.frontier;
 if(e)return e==GH_PLACE_UNSUPPORTED?GH_R100_INIT_UNSUPPORTED:GH_R100_INIT_CALLEE;
 gh_om_object*o=s->tutorial_objects[index];if(o)*out=(gh_r100_om_view){o->view.bytes,o->view.size,o->view.bytes};
 return GH_R100_INIT_OK;
}
static gh_r100_init_status room_tutorial_create(void*p,uint16_t kind,uint16_t id,gh_r100_om_view*out,uint32_t*frontier){
 gh_game_services*s=p;
 if(s->r100_tail.stage<4||s->r100_tail.stage>=16||(s->r100_tail.stage-4)%3)return GH_R100_INIT_ARGUMENT;
 return room_tutorial_create_at(s,(s->r100_tail.stage-4)/3,kind,id,out,frontier);
}
static gh_om_object *room_tutorial_object(gh_game_services*s,const gh_r100_om_view*v){
 if(!v||!v->bytes||v->identity!=v->bytes)return NULL;
 for(unsigned i=0;i<4;i++){gh_om_object*o=s->tutorial_objects[i];if(o&&o->view.bytes==v->bytes&&o->view.size==v->size)return o;}
 return NULL;
}
static gh_r100_init_status room_tutorial_object_init(void*p,const gh_r100_om_view*v,uint32_t*frontier){
 gh_game_services*s=p;gh_om_object*o=room_tutorial_object(s,v);if(!o)return GH_R100_INIT_ARGUMENT;
 int original=0;gh_scene_placement_status e=gh_om_factory_initialize_runtime_3eb(&s->om_factory,o,&original);
 if(frontier)*frontier=s->om_factory.frontier;
 return !e?GH_R100_INIT_OK:e==GH_PLACE_UNSUPPORTED?GH_R100_INIT_UNSUPPORTED:GH_R100_INIT_CALLEE;
}
static gh_r100_init_status room_tutorial_position(void*p,const gh_r100_om_view*v,const float position[4],uint32_t*frontier){
 gh_game_services*s=p;gh_om_object*o=room_tutorial_object(s,v);if(!o)return GH_R100_INIT_ARGUMENT;
 gh_scene_placement_status e=gh_om3eb_set_position_001b7e50(o,position);if(e&&frontier)*frontier=0x1b7e50;
 return !e?GH_R100_INIT_OK:e==GH_PLACE_UNSUPPORTED?GH_R100_INIT_UNSUPPORTED:GH_R100_INIT_CALLEE;
}
/* R105 REL 03B8 issues one runtime tutorial with the original selector 4. */
static gh_scene_status room_r105_tutorial(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 gh_r100_om_view object;
 gh_r100_init_status status=room_tutorial_init(s,frontier);
 if(status)goto done;
 status=room_tutorial_load(s,0x3eb,1,frontier);
 if(status)goto done;
 status=room_tutorial_create_at(s,0,0x3eb,0xffff,&object,frontier);
 if(status||!object.bytes)goto done;
 status=room_tutorial_object_init(s,&object,frontier);
 if(status)goto done;
 static const uint32_t position_bits[4]={0xc1180000,0xbfa7ae15,0x426d6666,0x3f800000};
 float position[4];
 memcpy(position,position_bits,sizeof(position));
 status=room_tutorial_position(s,&object,position,frontier);
 if(!status)object.bytes[0x600]=4;
done:
 return !status?GH_SCENE_OK:status==GH_R100_INIT_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE;
}
static gh_scene_status room_r100_init(void*p,uint32_t*frontier){
 gh_game_services*s=p;
 gh_r100_init_bindings b={.work=s->b.work,.room_state=&s->room_state,.at=&s->scene_at,
  .pools=&s->pools,.meshes=&s->meshes,.default_heap=s->b.assets->heap,.actor_tables=&s->scene_tables,
  .object_view=room_r100_om_view,.task_exec=room_r100_task_exec,.context=s,.setup_00000bc0=room_r100_setup,
  .tail=&s->r100_tail,.tail_bindings=&s->r100_tail_bindings};
 s->r100_tail_bindings=(gh_r100_init_tail_bindings){.save=&s->b.save,.work=s->b.work,
  .tutorial_room_init_00147028=room_tutorial_init,.load_wait_001fe8a0=room_tutorial_load,
  .create_object_0030fa98=room_tutorial_create,.virtual_init44=room_tutorial_object_init,
  .virtual_set_position74=room_tutorial_position,.context=s};
 gh_r100_init_status e=gh_r100_initialize_00000208(&s->r100,&b);
 if(e&&s->r100_scripts.status!=GH_R100_SCRIPT_OK&&s->r100_scripts.frontier_relative){
  s->r100.frontier=s->r100_scripts.frontier;s->r100.frontier_relative=1;
 }
 if(frontier)*frontier=s->r100.frontier;
 s->frontier=s->r100.frontier;s->frontier_module_code=s->r100.frontier_relative?2:0;
 return e?(e==GH_R100_INIT_UNSUPPORTED?GH_SCENE_UNSUPPORTED:GH_SCENE_CALLEE):GH_SCENE_OK;
}
static int initialize_children(void*context,gh_stage_case1*stage){
 gh_game_services*s=context;gh_child_status e;(void)stage;
 if(!*s->b.children){e=gh_game_children_create(NULL,s->b.children);if(e){fail(s,GH_SERVICES_MEMORY,0x1612c8,e);return e;}s->owns_children=1;s->created_children=*s->b.children;}
 e=gh_game_children_initialize_0015fd98(*s->b.children);if(e)fail(s,GH_SERVICES_ASSET,0x15fd98,e);return e;
}
static int initialize_cockpit(void*context,gh_stage_case1*stage){
 gh_game_services*s=context;gh_id_error e;(void)stage;
 if(!s->cockpit){e=gh_game_cockpit_create(*s->b.runtime,s->b.id,&s->b.init->random,&s->cockpit);if(e){fail(s,GH_SERVICES_MEMORY,0x141678,e);return e;}}
 e=gh_game_cockpit_initialize_00140c88(s->cockpit,s->b.save);
 s->cockpit_pool_end=s->b.id->pool_used;s->cockpit_jobs_end=s->b.id->job_count;s->cockpit_snapshot=1;
 if(e)fail(s,e==GH_ID_UNSUPPORTED?GH_SERVICES_FRONTIER:(e==GH_ID_MEMORY?GH_SERVICES_MEMORY:GH_SERVICES_ASSET),gh_game_cockpit_frontier(s->cockpit)?gh_game_cockpit_frontier(s->cockpit):0x140c88,e);return e;
}
static int valid_bindings(const gh_game_services_bindings*b){
 return b&&b->assets&&b->loop&&b->init&&b->stage&&b->children&&b->save.bytes&&b->save.size>=GH_CORE_SAVE_BYTES&&
  b->rate&&b->work&&b->threads&&b->id&&b->id_global&&b->runtime&&b->font&&b->menu&&b->core_bin&&b->core_bin_size&&b->language&&
  b->assets->work==b->work&&b->loop->work==b->work&&b->assets->threads==b->threads&&b->loop->threads==b->threads&&b->assets->heap&&b->assets->dvd;
}
#ifdef GH_NATIVE_STARTUP_QA
void gh_game_services_qa_enable_r105_exit_fixture(gh_game_services *s)
{
 if(s)s->qa_r105_exit_fixture=1;
}

static void qa_west_uint(const char *field,int known,uint32_t value)
{
 fprintf(stderr,",\"%s\":",field);
 if(known)fprintf(stderr,"%u",value);
 else fputs("null",stderr);
}

void gh_game_services_qa_trace_door(gh_game_services *s,uint64_t tick)
{
 const char *enabled=getenv("GODHAND_TRACE_NATIVE_INPUT");
 if(!s||!enabled||strcmp(enabled,"1"))return;
 const uint8_t *w=(const uint8_t *)s->b.work;
 if(!(u32(w+0x5e4)&0x02000000u)&&!(u32(w+0x1a0)&1u))return;
 fprintf(stderr,"QA_DOOR_TICK {\"tick\":%llu,\"next_room\":%u}\n",
  (unsigned long long)tick,(unsigned)(w[0x5b4]|(unsigned)w[0x5b5]<<8));
 qa_door_event(s,"post_tick",0);
}

void gh_game_services_qa_trace_r100_west(gh_game_services *s,uint64_t tick)
{
 if(!s||s->b.work->room!=0x100||!s->room_state.active||
    s->room_state.size<0x1614||!s->r100.work.pointer)return;
 const gh_game_init_state *init=s->b.init;
 const gh_r100_live_task *battle=&s->r100_live.tasks[7];
 const uint32_t defeated=u32(s->room_state.active+0x1610);
 if(defeated==UINT32_MAX)return;
 const uint32_t flags=u32(s->room_state.active+4);
 const uint8_t *counter=s->r100.work.pointer;
 const unsigned known=s->r100.known_work_bytes;
 const int counter_known=(known&15u)==15u,flagged_known=(known&(1u<<5))!=0;
 const uint32_t counter_value=counter_known?u32(counter):0,flagged=flagged_known?counter[5]:0;
 /* Use the room task's linked-list and placement rules. WEST_AT2 also lists
  * actors outside the countable kind range. */
 uint32_t alive=0;
 int has614=0;
 const int alive_known=gh_r100_count_alive_00001028(init,&s->room_state,&alive,&has614)==GH_R100_SCRIPT_OK;
 uint64_t signature=((uint64_t)flags<<32)^defeated^counter_value^flagged;
 signature=signature*UINT64_C(1099511628211)^(known&0x2fu);
 signature=signature*UINT64_C(1099511628211)^(alive_known?alive:UINT32_MAX);
 signature=signature*UINT64_C(1099511628211)^battle->battle_stage;
 signature=signature*UINT64_C(1099511628211)^battle->battle_tail_stage;
 /* Observe the SAME mutable AKG triangles used by 1331B8, without calling
  * its mutator (missing names also return OK there). */
 unsigned h03_known=0,h03_matches=0,h03_triangles=0,h03_disabled=0;
 const gh_game_scene_tables *tables=&s->scene_tables;
 const gh_scene_table_view names=tables->actor_links[0].view;
 const gh_scene_table_view triangles=tables->actor_links[4].view;
 if(tables->actors_ready&&tables->akg.bytes&&tables->akg.size>=0x22&&names.bytes&&triangles.bytes){
  const unsigned count=(unsigned)tables->akg.bytes[0x20]|(unsigned)tables->akg.bytes[0x21]<<8;
  if(count<=names.size/20)for(unsigned i=0;i<count;++i){
   const uint8_t *name=names.bytes+(size_t)i*20;
   if(memcmp(name+12,"H03_gt",7))continue;
   ++h03_matches;
   const unsigned first=(unsigned)name[8]|(unsigned)name[9]<<8;
   const unsigned count_tri=(unsigned)name[10]|(unsigned)name[11]<<8;
   if((uint64_t)first+count_tri>triangles.size/20)continue;
   h03_known=1;h03_triangles=count_tri;h03_disabled=0;
   for(unsigned j=0;j<count_tri;++j)
    if(u32(triangles.bytes+((size_t)first+j)*20+16)&2u)++h03_disabled;
  }
 }
 if(h03_matches!=1)h03_known=0;
 signature=signature*UINT64_C(1099511628211)^h03_known^h03_triangles^h03_disabled;
 for(size_t i=0;i<s->om_factory.count;++i){
  const gh_om_object *object=s->om_factory.objects+i;
  const uint8_t *raw=object->view.bytes;
  if(!object->registered||!raw||object->view.size<0x648||
     (memcmp(raw+0x538,"gate00",7)&&memcmp(raw+0x538,"gate01",7)))continue;
  signature=signature*UINT64_C(1099511628211)^u32(raw+0x620)^u32(raw+0x2f4)^u32(raw+0x104);
  if(object->initialization){
   const gh_om_door_geometry *geometry=&object->initialization->geometry_state;
   signature=signature*UINT64_C(1099511628211)^geometry->complete^(geometry->box!=NULL);
  }
 }
 for(unsigned i=0;tick>=12640&&i<64;++i){
  const gh_game_title_player *actor=init->enemy_actors[i];
  if(init->enemies[i*20+16]!=1||!actor||!actor->view.bytes||actor->view.size<0x642)continue;
  const uint8_t *raw=actor->view.bytes;
  const uint16_t kind=(uint16_t)(raw[0x2fe]|(unsigned)raw[0x2ff]<<8);
  if(kind<0x200||kind>=0x300)continue;
  int dead=0;
  if(gh_r100_enemy_dead_0028fb38(&s->room_state,actor,&dead))continue;
  signature=signature*UINT64_C(1099511628211)^u32(raw+0x2f4);
  signature=signature*UINT64_C(1099511628211)^u32(raw+0x548)^(unsigned)dead;
 }
 if(s->qa_r100_west_observed&&tick==s->qa_r100_west_tick)return;
 /* The player can cross a stationary door without any change to this
  * signature. Keep just the first 256 post-ticks of the open passage,
  * then resume the usual sparse trace. Only a known closed gate rearms it. */
 const int open=h03_known&&h03_triangles&&h03_triangles==h03_disabled;
 if(h03_known&&h03_triangles&&!h03_disabled)s->qa_r100_west_open_tick=0;
 if(open&&!s->qa_r100_west_open_tick)s->qa_r100_west_open_tick=tick;
 const int crossing_window=open&&tick-s->qa_r100_west_open_tick<256;
 if(!crossing_window&&s->qa_r100_west_observed&&signature==s->qa_r100_west_signature&&
    tick-s->qa_r100_west_tick<32)return;
 s->qa_r100_west_observed=1;
 s->qa_r100_west_tick=tick;
 s->qa_r100_west_signature=signature;
 gh_at_native_unit at10={0};
 const int at10_status=gh_scene_at_find_id_002c3118(&s->scene_at,10,&at10);
 const int at10_known=!at10_status&&at10.bytes&&at10.size>=0x54;
 fprintf(stderr,"QA_R100_GATE {\"tick\":%llu,\"sample_phase\":\"post_tick\",\"defeated\":%u",
  (unsigned long long)tick,defeated);
 qa_west_uint("counter",counter_known,counter_value);
 qa_west_uint("flagged",flagged_known,flagged);
 qa_west_uint("alive",alive_known,alive);
 qa_west_uint("at10_flags",at10_known,at10_known?u32(at10.bytes+0x50):0);
 fprintf(stderr,",\"scenario\":%u,\"battle_stage\":%u,"
  "\"spawn_index\":%u,\"tail_stage\":%u,\"frontier\":%u,"
  "\"h03_collision\":{\"known\":%u,\"triangle_count\":%u,\"disabled_count\":%u},\"doors\":[",
  flags,battle->battle_stage,battle->battle_spawn_index,battle->battle_tail_stage,battle->frontier,
  h03_known,h03_triangles,h03_disabled);
 unsigned doors=0;
 for(size_t i=0;i<s->om_factory.count;++i){
  const gh_om_object *object=s->om_factory.objects+i;
  const uint8_t *raw=object->view.bytes;
  if(!object->registered||!raw||object->view.size<0x648)continue;
  if(memcmp(raw+0x538,"gate00",7)&&memcmp(raw+0x538,"gate01",7))continue;
  const gh_om_door_geometry *geometry=object->initialization?&object->initialization->geometry_state:NULL;
  const unsigned geometry_known=geometry&&geometry->object==object&&geometry->owner==&s->dynamic_objects;
  fprintf(stderr,"%s{\"name\":\"%.6s\",\"handle\":%u,\"state\":%u,\"flags5a0\":%u,\"flags5b8\":%u,"
   "\"flags620\":%u,\"yaw_bits\":%u,\"target_yaw_bits\":%u,\"geometry_known\":%u,"
   "\"geometry_complete\":%u,\"box_present\":%u}",
   doors++?",":"",(const char*)raw+0x538,object->handle,u32(raw+0x2f4),u32(raw+0x5a0),u32(raw+0x5b8),
   u32(raw+0x620),u32(raw+0x104),u32(raw+0x640),geometry_known,
   geometry?geometry->complete:0,geometry&&geometry->box?1u:0u);
 }
 fprintf(stderr,"]}\n");
 for(unsigned i=0;i<64;++i){
  const gh_game_title_player *actor=init->enemy_actors[i];
  if(init->enemies[i*20+16]!=1||!actor||!actor->view.bytes||actor->view.size<0x642)continue;
  const uint8_t *raw=actor->view.bytes;
  const uint16_t kind=(uint16_t)(raw[0x2fe]|(unsigned)raw[0x2ff]<<8);
  if(kind<0x200||kind>=0x300)continue;
  int dead=0;
  if(gh_r100_enemy_dead_0028fb38(&s->room_state,actor,&dead)||dead)continue;
  uint16_t hp,stamp;
  memcpy(&hp,raw+0x54a,sizeof(hp));
  memcpy(&stamp,raw+0x640,sizeof(stamp));
  float position[3]={0};
  if(actor->view.alias_f0)memcpy(position,actor->view.alias_f0,sizeof(position));
  fprintf(stderr,"QA_R100_WEST_AT2 {\"tick\":%llu,\"sample_phase\":\"post_tick\",\"slot\":%u,\"stamp\":%u,\"kind\":%u,"
   "\"hp\":%u,\"state\":%u,\"position\":[%.9g,%.9g,%.9g],\"flag614\":%u}\n",
   (unsigned long long)tick,i,stamp,kind,hp,u32(raw+0x2f4),
   (double)position[0],(double)position[1],(double)position[2],raw[0x614]);
 }
}
#endif

static gh_object_status event_effect_source_borrowed(void *context,const void *source,
 size_t bytes,int *borrowed)
{
 return gh_effect_create_source_has_live_refs(context,source,bytes,borrowed)?
     GH_OBJECT_UNSUPPORTED:GH_OBJECT_OK;
}

gh_game_services_status gh_game_services_create(const gh_game_services_bindings*b,gh_game_services**out){
 gh_game_services*s;gh_object_status oe;gh_camera_status ce;gh_thread_status te;gh_game_services_status result=GH_SERVICES_MEMORY;
 if(!out)return GH_SERVICES_ARGUMENT;*out=NULL;if(!valid_bindings(b))return GH_SERVICES_ARGUMENT;
 if(b->camera_envelope&&!b->camera_envelope->loaded)return GH_SERVICES_ARGUMENT;
 if(b->camera_envelope&&b->camera_envelope->player_model)return GH_SERVICES_BUSY;
 if(b->stage->global_slots.configured||b->stage->room_slots.configured||b->stage->skills.image)return GH_SERVICES_BUSY;
 s=calloc(1,sizeof(*s));if(!s)return GH_SERVICES_MEMORY;s->b=*b;
 s->model_effect=(gh_esp14_provider){
  .context=s,.initialize=initialize_model_effect,.move=move_model_effect,.trans=trans_model_effect,
  .destroy_hidden=destroy_model_effect,.collect_retired=collect_model_effects
 };
 if(b->camera_envelope)(void)gh_game_camera_envelope_bind_model(b->camera_envelope,&s->player_model);
 s->object_resources=(gh_object_resource_bindings){.dvd=b->assets->dvd,.heap=b->assets->heap,.threads=b->threads,
  .sound_check=b->enemy_banks?gh_enemy_se_object_sound_check:NULL,.sound_context=b->enemy_banks};
 s->old_context=b->stage->context;s->old_children=b->stage->init_children_15fd98;s->old_cockpit=b->stage->init_cockpit_140c88;
 oe=gh_game_objects_create(&b->stage->global_slots,0,&s->objects);if(oe)goto create_failure;
 oe=gh_game_objects_create(&b->stage->room_slots,1,&s->room_objects);if(oe)goto create_failure;
 gh_game_objects_bind_source_borrower(s->room_objects,event_effect_source_borrowed,&s->effects);
 if(b->stage->textures){
  oe=gh_game_objects_bind_texture_cache(s->objects,b->stage->textures);if(oe)goto create_failure;
  oe=gh_game_objects_bind_texture_cache(s->room_objects,b->stage->textures);if(oe)goto create_failure;
 }
 ce=gh_game_camera_construct_pl_00139bc8(&s->camera,&b->init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE);if(ce){result=GH_SERVICES_ASSET;goto create_failure;}
 if(gh_game_door_from_disc(&s->door,b->assets->dvd->disc)!=GH_DOOR_OK){result=GH_SERVICES_ASSET;goto create_failure;}
 s->scenario=(gh_task_manager){.records=s->scenario_records,.capacity=16,.count=16,.current_index=-1};
 for(unsigned i=0;i<16;i++)s->scenario_records[i].thread_id=-1;
 /* ActualELF5FEB00..114 isPT_LOADBSS;2C5338 storesVF0at0,constructs
  * manager1C..4Fandsetsderivedvptr4C. Do notduplicate its nativepointer
  * fields; bytes1C..4Farediagnostic/reserved, nativeScenarioisabove. */
 w32(s->scenario_scalar+12,0x3f800000);w32(s->scenario_scalar+0x4c,0x44d1a8);
 /* Lastpotentialfailingconstructor: newbackendinheritsRootcaller even when
  * thiscreateexecutesinsideMainfiber; noforcedforeignfiber tick. */
 te=gh_task_threads_create(&s->scenario,&s->scenario_threads);if(te){result=GH_SERVICES_THREAD;goto create_failure;}
 s->room_pack=(gh_room_pack){.dvd=b->assets->dvd,.heap=b->assets->heap,.threads=b->threads};
 s->module.input=(gh_room_pack){.dvd=b->assets->dvd,.heap=b->assets->heap,.threads=b->threads};
 /* Actual2B8AE0 is a scalar constructor; allocation occurs only at2B8B50. */
 (void)gh_collision_pairs_construct_002b8ae0(&s->collision_pairs,b->assets->heap);
 (void)gh_game_world_light_construct_002d6d80(&s->world_light);
 s->em_placements.stop_flag=b->em_set_first_byte;gh_om_scene_construct_002a7308(&s->om_placements);
 gh_game_camera_path_construct_00137a48(&s->acd);
 /* NoPFD path neverreads unprovenMain1A8; nativecompanionseed isexplicit0.
  * Actualcase3tail setscooldown15 beforeitsfirstsourceconsumer. */
 gh_game_scene_step_construct(&s->step,0,0);
 *out=s;return GH_SERVICES_OK;
create_failure:
 if(b->camera_envelope)(void)gh_game_camera_envelope_bind_model(b->camera_envelope,NULL);
 gh_game_objects_destroy(s->room_objects);gh_game_objects_destroy(s->objects);free(s);return result;
}
static gh_game_services_status stage_reentry_ready(gh_game_services *s){
 if(!s->cockpit||!*s->b.runtime||
    s->b.stage->assets!=s->b.assets||*s->b.id_global!=s->b.id||
    s->b.stage->textures!=s->stage_texture_owner||*s->b.children!=s->stage_children_owner||!(s->b.work->flags&0x2000u)||
    s->b.assets->core.pointer!=s->stage_core_source||s->b.assets->core_size!=s->stage_core_bytes||
    s->b.language->bytes!=s->stage_language_source||s->b.language->size!=s->stage_language_bytes||
    (s->owns_children&&*s->b.children!=s->created_children)||
    (s->owns_textures&&s->b.stage->textures!=s->created_textures))return fail(s,GH_SERVICES_BUSY,0x2a5bb8,0);
 size_t core_allocation=0;
 if(gh_heap_allocation_bytes(s->b.assets->heap,s->b.assets->core,&core_allocation)||core_allocation<s->stage_core_bytes)
  return fail(s,GH_SERVICES_BUSY,0x150c10,GH_MEM_OWNER);
 if(s->title||s->module.bound||s->module.input.allocation.pointer||s->enemies||s->pools.initialized||
    s->room_pack.loaded||s->room_pack.allocation.pointer||s->room_pack.job||
    s->scenario_exit.kind!=GH_SCENE_HOOK_ABSENT||s->scenario_callback104.kind!=GH_SCENE_HOOK_ABSENT)
  return fail(s,GH_SERVICES_BUSY,0x2a94f0,0);
 for(unsigned i=0;i<16;i++)if(s->scenario_records[i].running)return fail(s,GH_SERVICES_BUSY,0x2d59f0,0);
 if(s->title_player.ready||s->player_model.ready||s->work5f8)return fail(s,GH_SERVICES_BUSY,0x30f8b0,0);
 for(size_t i=0;i<s->pools.object_slots;i++)if(s->pools.objects[i].object)return fail(s,GH_SERVICES_BUSY,0x30f8b0,0);
 for(unsigned i=0;i<4;i++)if(s->pools.vectors[i].allocation.pointer)return fail(s,GH_SERVICES_BUSY,0x2a94f0,0);
 for(unsigned i=0;i<3;i++)if(s->pools.arenas[i].allocation.pointer)return fail(s,GH_SERVICES_BUSY,0x2a94f0,0);
 for(unsigned i=0;i<2;i++)if(s->pools.blocks[i].allocation.pointer)return fail(s,GH_SERVICES_BUSY,0x2a94f0,0);
 const gh_camera_envelope *camera=s->b.camera_envelope;
 if(camera&&(!camera->loaded||(camera->player_model&&camera->player_model!=&s->player_model)))
  return fail(s,GH_SERVICES_BUSY,0x13a7d8,0);
 gh_id_error error=gh_game_cockpit_stage_reset_ready(s->cockpit,*s->b.runtime,s->b.id);
 if(error)return fail(s,GH_SERVICES_BUSY,0x2acc70,error);
 return GH_SERVICES_OK;
}
gh_game_services_status gh_game_services_prepare_main_reentry(gh_game_services *s){
 if(!s||s->b.loop->game_state[0]!=0)return GH_SERVICES_ARGUMENT;
 if(!s->stage_completed&&!s->stage_reentry_armed)return fail(s,GH_SERVICES_BUSY,0x2a5bb8,0);
 gh_game_services_status status=stage_reentry_ready(s);if(status)return status;
 if(s->stage_reentry_armed)return GH_SERVICES_OK;
 /* At warm Main re-entry the previous effect owner has already released
  * its actor trails. The next 305A68 needs a fresh owner. Never discard a
  * live provider or an event registration as part of that hand-off. */
 if(s->effects.native_shutdown){
  if(s->effects.native||s->effects.event_registered_41c)
   return fail(s,GH_SERVICES_BUSY,0x305a68,0);
  s->effects=(gh_game_effects){0};
 }
 /* The envelope persists across Main. Reconnect the same model slot
  * dropped by bulk retirement, without reloading the camera presets. */
 if(s->b.camera_envelope&&gh_game_camera_envelope_bind_model(s->b.camera_envelope,&s->player_model))
  return fail(s,GH_SERVICES_BUSY,0x13a7d8,0);
 s->stage_attempted=0;s->stage_completed=0;s->stage_reentry_armed=1;s->soft_reset_owners_stage=0;
 s->frontier=0;s->detail=0;s->status=GH_SERVICES_OK;return GH_SERVICES_OK;
}
static int retire_stage_ids(void *context,gh_stage_case1 *stage){
 gh_game_services *s=context;(void)stage;
 gh_id_error error=gh_game_cockpit_prepare_stage_reset(s->cockpit,*s->b.runtime,s->b.id);
 if(error){fail(s,GH_SERVICES_BUSY,0x2acc70,error);return error;}
 s->cockpit_pool_end=s->cockpit_jobs_end=0;s->cockpit_snapshot=0;++s->ui_resource_epoch;
 return 0;
}
gh_game_services_status gh_game_services_state1(gh_game_services*s){
 gh_stage_status e;gh_id_error ie;gh_stage_case1*stage;
 if(!s||s->b.loop->game_state[0]!=1||!*s->b.runtime)return GH_SERVICES_ARGUMENT;
 if(s->stage_attempted)return fail(s,GH_SERVICES_BUSY,0x2a5bb8,0);
 /* A realMC/otherIDowner mustreleaseitsruns first. Never resetthecanonical
  * manager beneath livehostobjects or silently destroytheiridentity. */
 if(s->stage_reentry_armed){
  gh_game_services_status ready=stage_reentry_ready(s);if(ready)return ready;
 }else{
  if(s->b.id->job_count||s->b.id->pool_used)return fail(s,GH_SERVICES_BUSY,0x2acc70,GH_ID_BUSY);
  ie=gh_id_runtime_set_path_policy(*s->b.runtime,GH_ID_PATH_REFERENCE_NEAREST);if(ie)return fail(s,GH_SERVICES_BUSY,0x2acc70,ie);
 }
 s->stage_attempted=1;s->frontier=0;s->detail=0;stage=s->b.stage;
 if(!stage->textures){e=gh_stage_textures_create(&stage->textures);if(e)return fail(s,GH_SERVICES_MEMORY,0x1508f8,e);s->owns_textures=1;s->created_textures=stage->textures;}
 {const gh_object_status global_cache=gh_game_objects_bind_texture_cache(s->objects,stage->textures);
  const gh_object_status room_cache=gh_game_objects_bind_texture_cache(s->room_objects,stage->textures);
  if(global_cache||room_cache)return fail(s,GH_SERVICES_BUSY,0x151398,global_cache?global_cache:room_cache);}
 stage->assets=s->b.assets;stage->core_bin=s->b.core_bin;stage->core_bin_bytes=s->b.core_bin_size;stage->language=s->b.language;
 stage->font=s->b.font;stage->menu=s->b.menu;stage->id=s->b.id;stage->id_global=s->b.id_global;
 stage->game_state=&s->b.loop->game_state[0];stage->save=s->b.save;stage->room_heap=s->b.assets->heap;
 stage->context=s;stage->init_children_15fd98=initialize_children;stage->init_cockpit_140c88=initialize_cockpit;
 gh_stage_object_init saved_retirement=stage->retire_id_views;
 stage->retire_id_views=s->stage_reentry_armed?retire_stage_ids:NULL;
 e=gh_game_stage_002a5bb8(stage);stage->retire_id_views=saved_retirement;
 s->stage_reentry_armed=0;if(stage->skills.image)s->owns_skills=1;
 if(e){if(!s->frontier)fail(s,e==GH_STAGE_UNAVAILABLE||e==GH_STAGE_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET,stage->failed_entry,stage->detail);return s->status;}
 s->stage_completed=1;s->stage_core_source=s->b.assets->core.pointer;s->stage_core_bytes=s->b.assets->core_size;
 s->stage_language_source=s->b.language->bytes;s->stage_language_bytes=s->b.language->size;
 s->stage_texture_owner=stage->textures;s->stage_children_owner=*s->b.children;
 s->frontier=0;s->detail=0;s->status=GH_SERVICES_OK;return GH_SERVICES_OK;
}
gh_game_services_status gh_game_services_state2(gh_game_services*s){
 if(!s||s->b.loop->game_state[0]!=2)return GH_SERVICES_ARGUMENT;
 gh_init_status e=gh_game_prepare_002a5d40(&s->prepare,s->b.save,s->b.work->room,&s->b.loop->game_state[0]);
 if(e)return fail(s,GH_SERVICES_ASSET,0x2a5d40,e);
 gh_room_state_forget_page(&s->room_state);
 /* Native continuation cursor belongs to one original case3 invocation.
  * The canonical services/owners persist when state2 prepares another room. */
 s->case3_stage=0;s->case3_reloaded_player=0;s->frontier_module_code=0;
 s->frontier=0;s->detail=0;s->status=GH_SERVICES_OK;return GH_SERVICES_OK;
}
static gh_game_services_status restore_room_item(gh_game_services *s,const gh_saved_item_spawn *pending,
                                                 uint32_t *frontier)
{
 const uint16_t room=pending->stage,kind=pending->kind;
 *frontier=0x30fa98;
 if(!gh_om_placed_currency_value(room,kind)&&!gh_om_runtime_pickup_supported(room,kind)&&
    !gh_om_item_factory_class(kind))
  return GH_SERVICES_FRONTIER;
 gh_game_services_status bound=bind_scene_om_factory(s);
 if(bound){*frontier=s->frontier;return bound;}
 gh_om_object *item=NULL;
 gh_scene_placement_status status=gh_om_factory_create_0030fa98(&s->om_factory,
     &s->saved_item_create,kind,UINT16_MAX,&item);
 if(status){
  if(s->om_factory.frontier)*frontier=s->om_factory.frontier;
  return status==GH_PLACE_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET;
 }
 if(!item)return GH_SERVICES_OK;

 /* The registered cOmItem's Init44 has zero this adjustment. Install the saved
  * serial first so ordinary initialization can see the existing record. */
 gh_title_player_view *view=&item->view;
 *frontier=0x1c0128;
 if(!view->bytes||view->size<0x690||view->alias_f0!=view->bytes+0xb0||
    view->original_vtable214!=0x429b88||u32(view->bytes+0x214)!=0x429b88||
    view->original_kind4ac!=0x4298b0||item->runtime_kind!=kind)
  return GH_SERVICES_FRONTIER;
 if(!s->saved_item_serial_written){
  memcpy(view->bytes+0x662,&pending->serial,sizeof(pending->serial));
  s->saved_item_serial_written=1;
 }
 int original_return=0;
 status=gh_om_factory_initialize_runtime_item_001c0128(&s->om_factory,item,&original_return);
 if(status){
  if(s->om_factory.frontier)*frontier=s->om_factory.frontier;
  return status==GH_PLACE_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET;
 }
 /* 1FB330 writes the existing position alias directly. The placement setter
  * has additional save-table and model side effects. */
 uint32_t xyz[3],yaw;
 if(gh_saved_item_decode_pose(pending,xyz,&yaw)!=GH_SPAWN_OK)return GH_SERVICES_ASSET;
 w32(view->bytes+0x560,pending->extra);
 memcpy(view->alias_f0,xyz,sizeof(xyz));
 w32(view->bytes+0x104,yaw);
 view->bytes[0x676]=pending->flags;
 return GH_SERVICES_OK;
}

static gh_game_services_status restore_room_items(gh_game_services *s)
{
 for(;;){
  gh_saved_item_spawn row;
  uint32_t frontier=0;
  const gh_saved_item_spawn_status scan=gh_core_save_next_room_item(
      s->b.save,(uint16_t)s->b.work->room,s->saved_item_slot,&row);
  if(scan==GH_SPAWN_OK)return GH_SERVICES_OK;
  if(scan!=GH_SPAWN_FOUND)return fail(s,GH_SERVICES_ASSET,0x1fb330,scan);
  /* A partially constructed object's registry belongs to this exact slot. */
  if(s->saved_item_create.bound&&s->saved_item_slot!=row.index)
   return fail(s,GH_SERVICES_BUSY,0x1fb330,0);
  s->saved_item_slot=row.index;
  const gh_game_services_status result=restore_room_item(s,&row,&frontier);
  if(result){
#ifdef GH_NATIVE_STARTUP_QA
    fprintf(stderr,"QA_SAVED_ITEM_SPAWN_STOP {\"pc\":\"%08X\",\"room\":%u,\"index\":%u,\"kind\":%u,"
            "\"flags\":%u,\"serial\":%u,\"extra\":%u,\"yaw\":%d,\"position_tenths\":[%d,%d,%d]}\n",
            (unsigned)frontier,(unsigned)row.stage,(unsigned)row.index,(unsigned)row.kind,
            (unsigned)row.flags,(unsigned)row.serial,(unsigned)row.extra,
            (int)row.yaw_two_degrees,(int)row.position_tenths[0],
            (int)row.position_tenths[1],(int)row.position_tenths[2]);
#endif
   return fail(s,result,frontier,row.index);
  }
  s->saved_item_slot=row.index+1;
  s->saved_item_create=(gh_om_runtime_create){0};
  s->saved_item_serial_written=0;
 }
}

#ifdef GH_NATIVE_STARTUP_QA
/* Take one read-only census per completed room placement pass. A runtime
 * item restored from CoreSave and an OMS item can share the same class. */
static void qa_trace_room_items(const gh_game_services *s)
{
 enum { first_item = 0x3c0, past_item = 0x400 };
 struct { unsigned placed, runtime, saved; } counts[past_item - first_item] = {0};
 const uint16_t room = (uint16_t)s->b.work->room;
 if (room < 0x100) return;

 for (size_t i = 0; i < s->om_factory.count; i++) {
  const gh_om_object *obj = &s->om_factory.objects[i];
  const uint32_t kind = obj->runtime_created ? obj->runtime_kind : obj->source.type;
  if (!obj->registered || kind < first_item || kind >= past_item) continue;
  if (obj->runtime_created) counts[kind - first_item].runtime++;
  else counts[kind - first_item].placed++;
 }
 unsigned slot = 0;
 gh_saved_item_spawn item;
 gh_saved_item_spawn_status scan;
 while ((scan = gh_core_save_next_room_item(s->b.save, room, slot, &item)) == GH_SPAWN_FOUND) {
  if (item.kind >= first_item && item.kind < past_item) counts[item.kind - first_item].saved++;
  slot = item.index + 1;
 }

 fprintf(stderr, "QA_ROOM_ITEMS {\"room\":%u,\"scan_complete\":%s,\"by_kind\":[",
         (unsigned)room, scan == GH_SPAWN_OK ? "true" : "false");
 const char *separator = "";
 for (unsigned k = 0; k < past_item - first_item; k++) {
  if (!counts[k].placed && !counts[k].runtime && !counts[k].saved) continue;
  fprintf(stderr, "%s[%u,%u,%u,%u]", separator, first_item + k, counts[k].placed,
          counts[k].runtime, counts[k].saved);
  separator = ",";
 }
 fputs("]}\n", stderr);
}
#endif

gh_game_services_status gh_game_services_state3(gh_game_services*s){
 gh_boot_work*work;uint8_t*raw;uint32_t flags,frontier;gh_room_status re;gh_camera_status ce;
 if(!s||s->b.loop->game_state[0]!=3)return GH_SERVICES_ARGUMENT;
 work=s->b.work;raw=(uint8_t*)work;s->frontier=0;s->detail=0;
 if(!s->case3_stage){
 memset(raw+0x5d8,0,8);memset(raw+0x5e0,0,4);memset(raw+0x5ec,0,8);
 if((u32(raw+0x594)&0x800)&&(work->flags&0x200)){
  size_t bytes;const uint8_t*p=gh_game_cockpit_fields(s->cockpit,&bytes);if(!p||bytes<0x460)return fail(s,GH_SERVICES_ASSET,0x2a5ec0,GH_ID_BOUNDS);
  /* Boundedscalarbyteview only; no offsets into nativeIDBase/entry structs. */
  uint8_t*mutable_fields=(uint8_t*)(void*)p;mutable_fields[0x45e]=1;mutable_fields[0x45f]=0x31;
 }
 if(!(work->flags&0x4000000))s->main_word4=0;
 if(work->room!=0x20&&!(work->flags&0x80)){
  while(!(work->flags&0x400))if(gh_task_threads_sleep(s->b.threads,1)!=GH_THREAD_OK)return fail(s,GH_SERVICES_THREAD,0x2d5aa0,0);
  gh_object_status oe=gh_game_objects_register_startup(s->objects,s->b.assets);if(oe)return fail(s,GH_SERVICES_ASSET,0x1fece0,oe);
 }
 if(!(work->flags&0x10)){if(!s->b.start_loading_menu)return fail(s,GH_SERVICES_FRONTIER,0x2b65b0,0);
  uint32_t f=0;gh_game_services_status loading=s->b.start_loading_menu(s->b.loading_context,&f);
  if(loading)return fail(s,loading,f?f:0x2b65b0,0);}
 flags=work->flags;
 if(!s->case3_reloaded_player&&
    (s->b.save.bytes[0xae]!=s->b.save.bytes[0xaf]||(u32(raw+0x588)&0x800000)||(flags&0x40))){
  const uint8_t costume=gh_core_save_costume(s->b.save);
  gh_game_assets *assets=s->b.assets;
  gh_game_status loaded=gh_game_assets_reload_player_0030d8e0(assets,costume);
  if(loaded)return fail(s,loaded==GH_GAME_THREAD?GH_SERVICES_THREAD:GH_SERVICES_ASSET,
    assets->failed_entry?assets->failed_entry:0x30d8e0,loaded);
  /* 001FC100 records the selected costume only after both reads. */
  s->b.save.bytes[0xae]=s->b.save.bytes[0xaf]=costume;
  s->case3_reloaded_player=1;
 }
 w32(raw+0x5f8,0);w32(raw+0x5f4,0);
 /*2D9BC8 is actualjrra;nop. No emptyreplacementcallback. */
 re=gh_scenario_reset_002c32f0(&s->prepare,work,&s->scenario,s->scenario_threads,&s->room_state,&frontier);
 if(re)return fail(s,re==GH_ROOM_UNSUPPORTED?GH_SERVICES_FRONTIER:(re==GH_ROOM_THREAD?GH_SERVICES_THREAD:GH_SERVICES_ASSET),frontier?frontier:0x2c32f0,re);
 ce=gh_game_camera_reset_00138210(&s->camera,s->b.init->active_camera);if(ce)return fail(s,ce==GH_CAMERA_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET,s->camera.failed_entry?s->camera.failed_entry:0x138210,ce);
 if(!s->b.sound_control)return fail(s,GH_SERVICES_FRONTIER,0x2ca8c8,0);
 gh_voice_status ve=gh_sound_control_prepare_scene_002ca8c8(s->b.sound_control);if(ve)return fail(s,GH_SERVICES_ASSET,0x2ca8c8,ve);
 /*2BF150->2BF170, same canonicalauxbytes originallyinitializedincase1. */
 static const unsigned aux_offsets[]={0,1,2,3,4,5,6,7,9,10,12,13};
 for(unsigned i=0;i<sizeof(aux_offsets)/sizeof(*aux_offsets);i++)s->b.stage->aux_state[aux_offsets[i]]=0;
 if(!s->b.movie_pool)return fail(s,GH_SERVICES_FRONTIER,0x2b4e48,0);
 int idle=0;do{
  gh_movie_status me=gh_movie_pool_is_idle_002b4e48(s->b.movie_pool,work,&idle);
  if(me){gh_movie_pool_view view;gh_movie_pool_inspect(s->b.movie_pool,&view);return fail(s,me==GH_MOVIE_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET,view.frontier?view.frontier:0x2b4e48,me);}
  if(!idle&&gh_task_threads_sleep(s->b.threads,1)!=GH_THREAD_OK)return fail(s,GH_SERVICES_THREAD,0x2d5aa0,0);
 }while(!idle);
 /* Actual2FAA20 and3003F0 onlyclearthesecontiguousCPUbuffers/tables.
  * Theyarenotdecoded/executedasGScommandsoraninstructionruntime. */
 memset(s->scene_buffer_a,0,sizeof(s->scene_buffer_a));memset(s->scene_buffer_b,0,sizeof(s->scene_buffer_b));
 for(unsigned i=0;i<32;i++){s->main_records[i].kind=0xffff;s->main_records[i].handle=-1;s->main_records[i].field=0;} /*2A6C78*/
 gh_game_services_status lifetime=finalize_room_lifetime(s,0);if(lifetime)return lifetime;
 gh_room_pack_status pe=gh_game_room_pack_load_0031cc48(&s->room_pack,(uint16_t)work->room);
 if(pe)return fail(s,GH_SERVICES_ASSET,s->room_pack.failed_entry?s->room_pack.failed_entry:0x31cc48,s->room_pack.detail);
 gh_bundle bundle;gh_bundle_error be=gh_game_room_pack_bundle(&s->room_pack,&bundle);if(be)return fail(s,GH_SERVICES_ASSET,0x31ccf0,be);
 gh_room_pool_status rp=gh_game_room_pools_initialize_002a5d80(&s->pools,&bundle,s->b.assets->heap);
 if(rp)return fail(s,GH_SERVICES_ASSET,s->pools.failed_entry?s->pools.failed_entry:0x2a5d80,rp);
 ++s->observation_room_epoch;
 s->case3_stage=1;
 }
 /* Cursor survives a returned frontier. Earlier file waits and destructive
  * resets must never be replayed when a missing later callee is connected. */
 if(s->case3_stage==1){
  if(s->room_state.record&&s->room_state.record->flags==1){
   gh_room_module_status me=gh_room_module_load_002be708(&s->module,(uint16_t)work->room);
   if(me)return fail(s,me==GH_ROOM_MODULE_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET,s->module.frontier?s->module.frontier:0x2be708,me);
   if(work->room==0x300)
    s->module.hook4=(gh_scene_hook){.kind=GH_SCENE_HOOK_NATIVE,.call=room_r300_preinit,.context=s};
   if(work->room==0x503||work->room==0x801)
    s->module.hook4=(gh_scene_hook){.kind=GH_SCENE_HOOK_NATIVE,.call=room_transfer_preinit,.context=s};
   if(work->room==0x104||work->room==0x202||work->room==0x400)
    s->module.hook4=(gh_scene_hook){.kind=GH_SCENE_HOOK_NATIVE,.call=room_boss_preinit,.context=s};
   if(work->room==0x100){s->module.hook4=(gh_scene_hook){.kind=GH_SCENE_HOOK_NATIVE,.call=room_r100_preinit,.context=s};
    s->module.hook12=(gh_scene_hook){.kind=GH_SCENE_HOOK_NATIVE,.call=room_r100_move,.context=s};}
  }
  s->case3_stage=2;
 }
 if(s->case3_stage==2){
  if(!s->b.em_set_first_byte)return fail(s,GH_SERVICES_FRONTIER,0x2c33d8,0);
  gh_scene_scenario_view sv={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
  gh_scene_hook hook=s->module.bound?s->module.hook4:(gh_scene_hook){.kind=GH_SCENE_HOOK_ABSENT};
  gh_scene_status se=gh_scene_before_objects_002c33d8(sv,work,s->b.em_set_first_byte,hook,&frontier);
  if(se)return fail(s,GH_SERVICES_FRONTIER,frontier?frontier:0x2c33d8,se);
  s->case3_stage=3;
 }
 if(s->case3_stage==3){
  gh_sound_scene_status se;gh_bundle bundle;
  if(!s->b.audio_registry||!s->b.sound_scene)return fail(s,GH_SERVICES_FRONTIER,0x2cabe8,0);
  if(!s->b.sound_scene->startup_bound||s->b.sound_scene->control!=s->b.sound_control||s->b.sound_scene->registry!=s->b.audio_registry)return fail(s,GH_SERVICES_ASSET,0x2cabe8,GH_SOUND_SCENE_ARGUMENT);
  if(gh_game_room_pack_bundle(&s->room_pack,&bundle))return fail(s,GH_SERVICES_ASSET,0x31ccf0,0);
  s->sound_load_started=1;se=gh_sound_scene_initialize_002cabe8(s->b.sound_scene,&bundle,work,s->b.assets->dvd,s->b.assets->heap,s->b.threads);
  if(se)return fail(s,se==GH_SOUND_SCENE_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET,s->b.sound_scene->frontier?s->b.sound_scene->frontier:0x2cabe8,se);
  s->case3_stage=4;
 }
 if(s->case3_stage==4){
  gh_collision_status pe=gh_collision_pairs_initialize_002b8b50(&s->collision_pairs);
  if(pe)return fail(s,GH_SERVICES_ASSET,0x2b8b50,pe);s->case3_stage=5;
 }
 if(s->case3_stage==5){
  gh_bundle bundle;if(gh_game_room_pack_bundle(&s->room_pack,&bundle))return fail(s,GH_SERVICES_ASSET,0x31ccf0,0);
  gh_effect_status ee=gh_game_effects_initialize_00305a68(&s->effects,s->scene_buffer_a,sizeof(s->scene_buffer_a),s->scene_buffer_b,sizeof(s->scene_buffer_b),s->b.assets->core.pointer,s->b.assets->core_size,&bundle);
  if(ee)return fail(s,ee==GH_EFFECT_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET,s->effects.frontier?s->effects.frontier:0x305a68,ee);
  s->case3_stage=6;
 }
 if(s->case3_stage==6){
  gh_bundle bundle;if(gh_game_room_pack_bundle(&s->room_pack,&bundle))return fail(s,GH_SERVICES_ASSET,0x31ccf0,0);
  gh_filter_status fe=gh_scene_filters_initialize_002993a0(&s->filters,&bundle);
  if(fe)return fail(s,fe==GH_FILTER_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET,s->filters.frontier?s->filters.frontier:0x2993a0,fe);
  s->case3_stage=7;
 }
 if(s->case3_stage==7){
  gh_bundle bundle;if(gh_game_room_pack_bundle(&s->room_pack,&bundle))return fail(s,GH_SERVICES_ASSET,0x31ccf0,0);
  gh_light_status le=gh_game_world_light_initialize_with_heap_002d6f40(&s->world_light,&bundle,s->b.assets->heap);
  if(le)return fail(s,le==GH_LIGHT_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET,s->world_light.frontier?s->world_light.frontier:0x2d6f40,le);s->case3_stage=8;
 }
 if(s->case3_stage==8){gh_game_model_packets_reset_001509a0(&s->model_packets);s->case3_stage=9;}
 if(s->case3_stage==9){
  gh_id_error ie=gh_game_cockpit_room_reset_00140de0(s->cockpit,s->b.save,work,s->b.init->heat);
  if(ie)return fail(s,ie==GH_ID_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET,gh_game_cockpit_frontier(s->cockpit)?gh_game_cockpit_frontier(s->cockpit):0x140de0,ie);s->case3_stage=10;
 }
 if(s->case3_stage==10){gh_init_status ie=gh_game_object_pool_reset_001fdea8(s->b.init);if(ie)return fail(s,GH_SERVICES_ASSET,0x1fdf88,ie);s->case3_stage=11;}
 if(s->case3_stage==11){
  if(!gh_collision_solid_units_empty(&s->collision_solids))return fail(s,GH_SERVICES_FRONTIER,0x1347e8,0);
  gh_game_collision_solids_reset_00134690(&s->collision_solids);s->case3_stage=12;
 }
 if(s->case3_stage>=12&&s->case3_stage<=15){
  gh_bundle bundle;if(gh_game_room_pack_bundle(&s->room_pack,&bundle))return fail(s,GH_SERVICES_ASSET,0x31ccf0,0);gh_scene_table_status te;
  if(s->case3_stage==12){te=gh_scene_environment_002a71b0(&s->scene_tables,work,&bundle);if(te)return fail(s,te==GH_TABLE_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET,s->scene_tables.frontier,te);s->case3_stage=13;}
  if(s->case3_stage==13){
   /* The previous room retired its mesh companion. The original factory
    * serial is still the same global byte for every new room. */
   s->meshes.factory_serial=s->b.factory_serial;
   if(s->b.stage->textures&&s->b.boot_elf&&s->b.boot_elf_bytes){gh_scene_mesh_construction_bindings mb={s->b.stage->textures,&s->world_light,s->b.boot_elf,s->b.boot_elf_bytes};
    gh_scene_mesh_status bound=gh_scene_meshes_bind_construction(&s->meshes,&mb);if(bound)return fail(s,GH_SERVICES_ASSET,0x31d1b0,bound);}
   gh_scene_mesh_status me=gh_scene_meshes_construct_0031d1b0(&s->meshes,&s->scene_tables,work,&bundle,&s->pools,s->b.assets->heap);
   if(me)return fail(s,me==GH_MESH_UNSUPPORTED?GH_SERVICES_FRONTIER:me==GH_MESH_MEMORY?GH_SERVICES_MEMORY:GH_SERVICES_ASSET,s->meshes.frontier?s->meshes.frontier:0x31d1b0,me);s->case3_stage=14;}
  if(s->case3_stage==14){te=gh_scene_actors_0012e670(&s->scene_tables,&bundle);if(te)return fail(s,te==GH_TABLE_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET,s->scene_tables.frontier,te);s->case3_stage=15;}
  if(s->case3_stage==15){te=gh_scene_actor_scroll_links_native_00307a60(&s->scene_tables,&s->pools,&s->meshes);if(te)return fail(s,te==GH_TABLE_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET,s->scene_tables.frontier,te);s->case3_stage=16;}
 }
 if(s->case3_stage==16){
  if(work->room==0x20){
   const gh_title_memory_profile memory={GH_TITLE_MEMORY_ZERO_REFERENCE,NULL,0}; /*explicitRootapprovedhostinitial-memoryadaptation*/
   gh_title_player_status pe=gh_game_title_player_create_reference_0031c4e0(&s->title_player,s->b.assets->heap,work,&memory);
   if(pe)return fail(s,pe==GH_PLAYER_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET,s->title_player.frontier?s->title_player.frontier:0x31c4e0,pe);
  }else{
   while(!(work->flags&0x10000))if(gh_task_threads_sleep(s->b.threads,1)!=GH_THREAD_OK)return fail(s,GH_SERVICES_THREAD,0x2d5aa0,0);
   if(s->title_player.allocation.pointer&&s->title_player.allocation_domain==GH_PLAYER_ALLOCATION_DEFAULT_HEAP){
    if(u32(raw+0x5f4))return fail(s,GH_SERVICES_BUSY,0x31c4e0,0);
    /* Main3 already overwrote the old R020 global with NULL. Explicit native
     * unreachable-owner cleanup, not a recovered original player destructor. */
    gh_title_player_status pe=gh_game_title_player_release(&s->title_player);if(pe)return fail(s,GH_SERVICES_ASSET,0x31c4e0,pe);
   }
   gh_player_factory_bindings pb={&s->title_player,&s->pools,s->objects,s->room_objects,work,s->b.assets->dvd->disc,s->b.save,s->b.factory_serial};int original_nonnull=0;
   gh_title_player_status pe=gh_game_player_factory_create_0030fa98(&s->player_factory,&pb,&original_nonnull);
   if(pe)return fail(s,pe==GH_PLAYER_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET,s->player_factory.frontier?s->player_factory.frontier:0x30fa98,pe);
   if(!original_nonnull)return fail(s,GH_SERVICES_FRONTIER,0x31c4e0,0);
    /* Actual107E40 constructor explicitly writes6A8=NULL. Retain that typed
     * slot provenance; future weapon writers must update the same companion. */
    if(!s->player_weapon.known)s->player_weapon=(gh_event_weapon_slot){.known=1,.current=NULL};
   /* Canonical typed Work.player is the SAME factory wrapper, never a
    * truncated guest pointer. Publication does not complete virtualInit44. */
   gh_player_init_bindings ib={.factory=&s->player_factory,.work=work,.current_player=&s->title_player,
    .model_initialize_00149738=player_model_initialize,.model_context=s};
   gh_player_init_status ie=gh_game_player_initialize_00107f58(&s->player_init,&ib);
   if(ie==GH_PLAYER_INIT_UNSUPPORTED&&s->player_init.frontier==0x30fa98&&s->player_init.stage==4&&s->player_init.model_call_complete){
    gh_player_init_tail_bindings tb={.prefix=&s->player_init,.parent_model=&s->player_model,.child=&s->player_child,
     .attachment=&s->player_attachment,.solids=&s->collision_solids,.default_heap=s->b.assets->heap,.save=s->b.save,.resources=s->object_resources,
     .initialize_child=player_child_initialize,.child_context=s,.init=s->b.init,.pairs=&s->collision_pairs,
     .math_globals=s->b.math_globals,.shape_policy=GH_STATIC_BINARY32_REFERENCE,.node_names=s->b.player_node_names,
     .initialize_motion=player_motion_initialize,.advance_motion=player_motion_advance,
     .solve_motion=player_motion_solve,.motion_context=s,.rate=s->b.rate,
     .restore_paper=restore_player_paper,.paper_context=s};
    ie=gh_game_player_initialize_tail_00107f58(&s->player_tail,&tb);
    if(ie)return fail(s,ie==GH_PLAYER_INIT_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET,s->player_tail.frontier?s->player_tail.frontier:0x107f58,ie);
   }
   if(ie)return fail(s,ie==GH_PLAYER_INIT_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET,s->player_init.frontier?s->player_init.frontier:0x107f58,ie);
   gh_player_spawn_bindings sb={.player=&s->title_player,.model=&s->player_model,.actors=&s->scene_tables,
    .work=work,.init=s->b.init,.camera=&s->camera,.follow=s->b.camera_follow,
    .elf=s->b.boot_elf,.elf_bytes=s->b.boot_elf_bytes};
   gh_player_spawn_status se=gh_game_player_spawn_0031c5c0(&s->player_spawn,&sb);
   if(se)return fail(s,se==GH_PLAYER_SPAWN_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET,
    s->player_spawn.frontier?s->player_spawn.frontier:0x31c5c0,se);
  }s->case3_stage=17;
 }
 gh_bundle room;if(gh_game_room_pack_bundle(&s->room_pack,&room))return fail(s,GH_SERVICES_ASSET,0x31ccf0,0);
 if(s->case3_stage==17){
  work->flags598&=~0x40u;w32(raw+0x5e4,u32(raw+0x5e4)&~0x8000u);
  gh_checkpoint_bindings cb={work,s->b.save,&s->prepare,s->b.init,&s->title_player.view,s->b.stage->work_area,sizeof(s->b.stage->work_area)};
  gh_checkpoint_status cp=gh_game_checkpoint_002bf8f8(&s->checkpoint,&cb);
  if(cp!=GH_CHECKPOINT_OK&&cp!=GH_CHECKPOINT_SKIPPED)return fail(s,cp==GH_CHECKPOINT_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET,s->checkpoint.frontier?s->checkpoint.frontier:0x2bf8f8,cp);s->case3_stage=18;
 }
 if(s->case3_stage==18){
  raw[0x5d4]=20;raw[0x5d5]=0; /*actualSH, preserve5D6/7*/
  const uint8_t*core=s->b.assets->core.pointer;size_t size=s->b.assets->core_size;
  if(!core||size<20)return fail(s,GH_SERVICES_ASSET,0x150c10,GH_STAGE_BOUNDS);uint32_t count=u32(core),off=u32(core+16);size_t end=size;
  if(count<4||count>(size-4)/4||off<4+(size_t)count*4||off>=size)return fail(s,GH_SERVICES_ASSET,0x150c10,GH_STAGE_BOUNDS);
  for(unsigned i=1;i<=count;i++){uint32_t next=u32(core+i*4);if(next>off&&next<end)end=next;}
  gh_stage_status ts=gh_stage_texture_load(s->b.stage->textures,core+off,end-off,&s->room_texture_channel);
  if(ts)return fail(s,ts==GH_STAGE_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET,0x150c10,ts);s->room_texture_ready=1;s->case3_stage=19;
 }
 if(s->case3_stage==19){gh_child_status ce0=gh_game_children_room_reset_0015fee0(*s->b.children);if(ce0)return fail(s,GH_SERVICES_ASSET,0x15fee0,ce0);s->case3_stage=20;}
 /*299860 isactualjrra/nop, notanemptyrendererreplacement. */
 if(s->case3_stage==20){gh_scene_ui_status ue=gh_scene_font_bind_002a4c38(s->b.font,&room,work->language);if(ue)return fail(s,ue==GH_SCENE_UI_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET,0x2a4c38,ue);s->case3_stage=21;}
 if(s->case3_stage==21){gh_scene_ui_status ue=gh_scene_message_initialize_002aea18(&s->scene_ui,s->b.menu,&room,work->language);if(ue)return fail(s,GH_SERVICES_ASSET,s->scene_ui.frontier?s->scene_ui.frontier:0x2aea18,ue);s->case3_stage=22;}
 if(s->case3_stage==22){gh_scene_at_status ae=gh_scene_at_initialize_units_002c0f90(&s->scene_at,&room,s->b.assets->heap,(uint16_t)work->room,1);if(ae)return fail(s,ae==GH_AT_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET,s->scene_at.frontier?s->scene_at.frontier:0x2c0f90,ae);s->case3_stage=23;}
 if(s->case3_stage==23){gh_game_action_buttons_reset_001f72c0(&s->action_buttons);s->case3_stage=24;}
 if(s->case3_stage==24){gh_door_status de=gh_game_door_reset_001ffe08(&s->door);if(de)return fail(s,GH_SERVICES_ASSET,0x1ffe08,de);s->case3_stage=25;}
 if(s->case3_stage==25){if(work->room!=0x20){gh_init_status ie=gh_game_enemy_reset_00290230(s->b.init);if(ie)return fail(s,GH_SERVICES_ASSET,0x290230,ie);}s->case3_stage=26;}
 if(s->case3_stage==26){
  gh_game_services_status restored=restore_room_items(s);
  if(restored)return restored;
  s->case3_stage=27;
 }
 if(s->case3_stage==27){
  if(!(u32(raw+0x590)&0x10000000)){
   /* R500 appearance 9 creates its 3B1 child during SetAll, before
    * placed objects use the same factory in the next setup stage. */
   if(work->room==0x500||work->room==0x605){
    gh_game_services_status bind=bind_scene_om_factory(s);
    if(bind)return bind;
   }
   gh_scene_placement_status pe=gh_em_scene_room_init_00294b38(&s->em_placements,work,s->scenario_scalar[0x14]);if(pe)return fail(s,GH_SERVICES_ASSET,s->em_placements.frontier?s->em_placements.frontier:0x294b38,pe);
   if((u32(s->b.save.bytes+0x14)&0x4000000)&&((uint16_t)work->room==0x4e||(uint16_t)work->room==0x4f))return fail(s,GH_SERVICES_FRONTIER,0x294c68,GH_PLACE_UNSUPPORTED);
   gh_bundle_entry ems={0};gh_bundle_error be=gh_bundle_find(&room,"EMS",0,&ems);if(be&&be!=GH_BUNDLE_NOT_FOUND)return fail(s,GH_SERVICES_ASSET,0x31ccf0,be);int result;
    pe=gh_em_scene_bind_native_00294c68(&s->em_placements,&s->room_state,&ems,work,s->scenario_scalar[0x14],GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&result);
    if(pe==GH_PLACE_UNSUPPORTED&&s->em_placements.frontier==0x294ca0){
     int detail;gh_game_services_status status=gh_game_services_enemy_set_all_00294ca0(s,&frontier,&detail);
     if(status)return fail(s,status,frontier,detail);
     pe=GH_PLACE_OK;
    }
    if(pe)return fail(s,pe==GH_PLACE_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET,s->em_placements.frontier?s->em_placements.frontier:0x294c68,pe);
  }s->case3_stage=28;
 }
 if(s->case3_stage==28){
  if(!(u32(raw+0x590)&0x8000000)){
   gh_bundle_entry oms={0};gh_bundle_error be=gh_bundle_find(&room,"OMS",0,&oms);if(be&&be!=GH_BUNDLE_NOT_FOUND)return fail(s,GH_SERVICES_ASSET,0x31ccf0,be);
   int result;gh_scene_placement_status pe=GH_PLACE_OK;
   if(!s->om_placements.native_bound)pe=gh_om_scene_bind_001c3cb8(&s->om_placements,&oms,&result);
   if(pe==GH_PLACE_UNSUPPORTED||s->om_placements.native_bound){
    gh_game_services_status bind=bind_scene_om_factory(s);
    if(bind)return bind;
    pe=gh_om_scene_bind_native_with_collision_001c3cb8(&s->om_placements,&oms,&s->om_factory,
       &s->scene_tables,&s->r100.collision,&result);
   }
   if(pe)return fail(s,pe==GH_PLACE_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET,s->om_placements.frontier?s->om_placements.frontier:0x1c3cb8,pe);
  }
#ifdef GH_NATIVE_STARTUP_QA
  qa_trace_room_items(s);
#endif
  s->case3_stage=29;
 }
 if(s->case3_stage==29){gh_bundle_entry acd={0};gh_bundle_error be=gh_bundle_find(&room,"ACD",0,&acd);if(be&&be!=GH_BUNDLE_NOT_FOUND)return fail(s,GH_SERVICES_ASSET,0x31ccf0,be);int result;gh_scene_placement_status pe=gh_acd_scene_bind_00137ae8(&s->acd,&acd,&result);if(pe)return fail(s,pe==GH_PLACE_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET,s->acd.frontier?s->acd.frontier:0x137ae8,pe);s->case3_stage=30;}
 if(s->case3_stage==30){
  if(!s->module.bound)return fail(s,GH_SERVICES_FRONTIER,0x2c3440,GH_SCENE_UNSUPPORTED);
  gh_scene_room_hook init,move;
  switch(work->room){
   case 0x20:init=room_init_native;move=room_move_native;break;
   case 0x21:init=room_results_init;move=room_results_move;break;
   case 0x22:init=room_all_clear_init;move=room_all_clear_move;break;
   case 0x23:init=room_staff_init;move=room_staff_move;break;
   case 0x100:init=room_r100_init;move=room_r100_move;break;
   case 2:case 4:case 8:case 0x110:init=room_reserved_event_init;move=room_reserved_move;break;
   case 3:init=room_reserved_event_init;move=room_r003_move;break;
   case 0x105:init=room_r105_init;move=room_r105_move;break;
   case 0x101:init=room_r101_init;move=room_r101_move;break;
   case 0x102:init=room_r102_init;move=room_r102_move;break;
   case 0x103:init=room_r103_init;move=room_r103_move;break;
   case 0x104:init=room_r104_init;move=room_r104_move;break;
   case 0x200:init=room_r200_init;move=room_r200_move;break;
   case 0x201:init=room_r201_init;move=room_r201_move;break;
   case 0x202:init=room_r202_init;move=room_r202_move;break;
   case 0x302:init=room_r302_init;move=room_r302_move;break;
   case 0x401:case 0x403:case 0x406:case 0x407:init=room_factory_encounter_init;move=room_factory_encounter_move;break;
   case 0x402:init=room_r402_init;move=room_r402_move;break;
   case 0x405:init=room_r405_init;move=room_r405_move;break;
   case 0x701:init=room_r701_init;move=room_r701_move;break;
   case 0x408:init=room_r408_init;move=room_r408_move;break;
   case 0x409:init=room_r409_init;move=room_r409_move;break;
   case 0x500:init=room_r500_init;move=room_r500_move;break;
   case 0x507:init=room_r507_init;move=room_r507_move;break;
   case 0x605:init=room_r605_init;move=room_r605_move;break;
   case 0x803:case 0x804:case 0x805:init=room_side_boss_init;move=room_side_boss_move;break;
   case 0x800:init=room_r800_init;move=room_side_encounter_move;break;
   case 0x802:init=room_r802_init;move=room_side_encounter_move;break;
   case 0x608:init=room_r608_init;move=room_r608_move;break;
   case 0x601:init=room_r601_init;move=room_r601_move;break;
   case 0x603:init=room_r603_init;move=room_r603_move;break;
   case 0x604:init=room_r604_init;move=room_r604_move;break;
   case 0x607:init=room_r607_init;move=room_r607_move;break;
   case 0x606:init=room_r606_init;move=room_r606_move;break;
   case 0x600:init=room_r600_init;move=room_r600_move;break;
   case 0x801:case 0x806:init=room_final_arena_init;move=room_side_encounter_move;break;
   case 0x700:init=room_r700_init;move=room_r700_move;break;
   case 0x702:init=room_r702_init;move=room_r702_move;break;
   case 0x703:case 0x704:init=room_stage7_arena_init;move=room_side_encounter_move;break;
   case 0x504:case 0x509:case 0x602:init=room_side_encounter_init;move=room_side_encounter_move;break;
   case 0x503:init=room_r503_init;move=room_r503_move;break;
   case 0x501:init=room_r501_init;move=room_r501_move;break;
   case 0x505:init=room_r505_init;move=room_r505_move;break;
   case 0x506:init=room_r506_init;move=room_r506_move;break;
   case 0x508:init=room_r508_init;move=room_r508_move;break;
   case 0x400:init=room_r400_init;move=room_r400_move;break;
   case 0x404:init=room_r404_init;move=room_r404_move;break;
   case 0x303:init=room_r303_init;move=room_r303_move;break;
   case 0x203:init=room_r203_init;move=room_r203_move;break;
   case 0x204:init=room_r204_init;move=room_r204_move;break;
   case 0x205:init=room_r205_init;move=room_r205_move;break;
   case 0x206:init=room_r206_init;move=room_r206_move;break;
   case 0x305:init=room_r305_init;move=room_r305_move;break;
   case 0x300:init=room_r300_init;move=room_r300_move;break;
   case 0x304:init=room_r304_init;move=room_r304_move;break;
   default:return fail(s,GH_SERVICES_FRONTIER,0x2c3440,GH_SCENE_UNSUPPORTED);
  }
  s->module.hook8=(gh_scene_hook){GH_SCENE_HOOK_NATIVE,init,s};
  s->module.hook12=(gh_scene_hook){GH_SCENE_HOOK_NATIVE,move,s};
  s->scenario_exit=(gh_scene_hook){.kind=GH_SCENE_HOOK_ABSENT};s->scenario_callback104=(gh_scene_hook){.kind=GH_SCENE_HOOK_ABSENT};
  gh_scene_scenario_view sv={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};gh_scene_status se=gh_scene_initialize_room_002c3440(sv,work,s->module.hook8,&frontier);
  if(se)return fail(s,se==GH_SCENE_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET,frontier?frontier:0x2c3440,se);s->case3_stage=31;
 }
 if(s->case3_stage==31){
  gh_scene_nearcheck_reset_0031be78(&s->step.nearcheck);
  if(!(work->flags598&0x80000)){gh_bundle_entry pfd={0};gh_bundle_error be=gh_bundle_find(&room,"PFD",0,&pfd);if(be&&be!=GH_BUNDLE_NOT_FOUND)return fail(s,GH_SERVICES_ASSET,0x31ccf0,be);gh_scene_step_status se=gh_scene_nearcheck_bind_0031c1d0(&s->step.nearcheck,pfd.bytes?&pfd:NULL);if(se)return fail(s,se==GH_SCENE_STEP_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET,0x31c1d0,se);}s->case3_stage=32;
 }
 if(s->case3_stage==32){*s->b.rate=.5f;raw[0x569]=2;s->b.loop->game_state[0]=4;
  if(!(work->flags&0x110))gh_scene_system_menu_enable_002b65f0(&s->system_menu_enabled);work->flags&=~0x110u;s->case3_stage=33;
 }
 if(s->case3_stage==33){
  /* Static light records can select now. Any real player attachment still
   * requires the actual initialized model-parts owner, never invented parts0. */
  const void *parts[255];gh_light_player_parts player={0};
  if(s->player_model.parts_ready){
   for(unsigned i=0;i<s->player_model.part_count;i++)parts[i]=s->player_model.parts[i].bytes;
   player=(gh_light_player_parts){.owner=s->title_player.view.bytes,.parts=parts,.count=s->player_model.part_count};
  }
  gh_light_status le=gh_game_world_light_select_002d8408(&s->world_light,0,player.owner?&player:NULL);if(le)return fail(s,le==GH_LIGHT_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET,s->world_light.frontier?s->world_light.frontier:0x2d8408,le);s->case3_stage=34;
 }
 if(s->case3_stage==34){if(!s->b.bgm_requests)return fail(s,GH_SERVICES_FRONTIER,0x2d0850,0);gh_bgm_status be=GH_BGM_OK;
  if(s->b.event_reserve)be=gh_bgm_requests_bind_event_reserve(s->b.bgm_requests,s->b.event_reserve);
  if(!be)be=gh_bgm_requests_scene_begin_with_room_002d0850(s->b.bgm_requests,work,*s->b.children,s->b.init,&s->room_state);if(be)return fail(s,be==GH_BGM_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET,gh_bgm_requests_frontier(s->b.bgm_requests),be);s->case3_stage=35;}
 if(s->case3_stage==35){gh_game_scene_step_case3_cooldown(&s->step);
  if(work->room!=0x20){
   /* Actual2DB6B0 only loads747A94 (Work5F4), whose native publication is
    * SAMEfactory player. Original2A65D0 then writes float30 at player54C. */
   const gh_title_player_view *player=NULL;
   if(gh_game_player_factory_scalar_view(&s->player_factory,s->player_factory.handle,&player)||
      player!=&s->title_player.view||player->size<0x550)return fail(s,GH_SERVICES_FRONTIER,0x2db6b0,0);
   w32(player->bytes+0x54c,0x41f00000);
  }
  if((u32(raw+0x594)&0x800)&&(work->flags&0x200)){size_t n;uint8_t*p=(uint8_t*)(void*)gh_game_cockpit_fields(s->cockpit,&n);if(n<0x460)return fail(s,GH_SERVICES_ASSET,0x2a65ec,0);p[0x45e]=p[0x45f]=255;}
  work->flags&=0xfafffdbd;w32(raw+0x5e0,u32(raw+0x5e0)&0xfdffffff);work->flags59c&=0xff7fffff;s->case3_stage=36;
 }
 s->frontier=0;s->detail=0;s->status=GH_SERVICES_OK;return GH_SERVICES_OK;
}
void gh_game_services_inspect(const gh_game_services*s,gh_game_services_snapshot*out){
 if(!out)return;memset(out,0,sizeof(*out));if(!s)return;
 out->frontier=s->frontier;out->detail=s->detail;out->state=s->b.loop->game_state[0];out->cockpit_ready=gh_game_cockpit_ready(s->cockpit);
 out->id_entries=s->b.id->pool_used;out->id_runs=s->b.id->job_count;out->room_loaded=s->room_pack.loaded;out->room_pools_ready=s->pools.initialized;
 out->frontier_is_r020=s->frontier_module_code==1;
 for(unsigned i=0;i<16;i++)out->scenario_active+=s->scenario_records[i].running!=0;
}
uint32_t gh_game_services_frontier(const gh_game_services*s){return s?s->frontier:0;}
int gh_game_services_detail(const gh_game_services*s){return s?s->detail:0;}
const char *gh_game_services_frontier_module(const gh_game_services*s)
{
 if(!s)return NULL;
 switch(s->frontier_module_code){
 case 50:return "r701.rel";
 case 1:return s->module.room==0x22?"r022.rel":s->b.work&&s->b.work->room==0x21?"r021.rel":"r020.rel";
 case 2:return "r100.rel";
 case 3:return "r003.rel";
 case 4:return "r105.rel";
 case 5:return "r101.rel";
 case 6:return s->module.room==4?"r004.rel":s->module.room==8?"r008.rel":"r002.rel";
 case 7:return "r102.rel";
 case 8:return "r103.rel";
 case 9:return "r104.rel";
 case 10:return "r200.rel";
 case 11:return "r204.rel";
 case 12:return "r201.rel";
 case 13:return "r205.rel";
 case 14:return "r110.rel";
 case 15:return "r202.rel";
 case 16:return "r203.rel";
 case 24:return "r302.rel";
 case 25:return "r404.rel";
 case 26:return "r400.rel";
 case 27:return "r402.rel";
 case 28:return "r408.rel";
 case 29:return "r401.rel";
 case 30:return "r403.rel";
 case 31:return "r406.rel";
 case 32:return "r407.rel";
 case 34:return "r409.rel";
 case 33:return "r405.rel";
 case 35:return "r500.rel";
 case 36:return "r508.rel";
 case 38:return "r506.rel";
 case 39:return "r509.rel";
 case 40:return "r504.rel";
 case 66:return "r501.rel";
 case 65:return "r505.rel";
 case 41:return "r503.rel";
 case 60:return "r608.rel";
 case 62:return "r601.rel";
 case 61:return "r603.rel";
 case 64:return "r604.rel";
 case 57:return "r607.rel";
 case 55:return "r606.rel";
 case 53:return "r600.rel";
 case 43:return "r602.rel";
 case 44:return "r703.rel";
 case 45:return "r704.rel";
 case 46:return "r806.rel";
 case 47:return "r801.rel";
 case 49:return "r702.rel";
 case 52:return "r802.rel";
 case 54:return "r800.rel";
 case 56:return "r804.rel";
 case 63:return "r605.rel";
 case 58:return "r803.rel";
 case 59:return "r805.rel";
 case 51:return "r700.rel";
 case 37:return "r507.rel";
 case 23:return "r303.rel";
 case 17:return "r206.rel";
 case 20:return "r305.rel";
 case 18:return "r300.rel";
 case 19:return "r304.rel";
 default:return NULL;
 }
}
gh_game_services_status gh_game_services_destroy(gh_game_services*s){
 if(!s)return GH_SERVICES_ARGUMENT;
 {uint32_t pc=0;gh_actor_motion_status cancelled=gh_enemy_ems_cancel_d140_native(s->enemies,&pc);
  if(cancelled)return fail(s,GH_SERVICES_BUSY,pc?pc:0x20d140,cancelled);}
 if(release_r101_room_init(s))return s->status;
 if((s->owns_children&&*s->b.children!=s->created_children)||(s->owns_textures&&s->b.stage->textures!=s->created_textures))return fail(s,GH_SERVICES_BUSY,0x2a5bb8,0);
 if(s->results_idd.pointer||s->results_pair_bound){
  uint32_t pc=0;
  if(room_results_release(s,&pc))return fail(s,GH_SERVICES_BUSY,pc?pc:0x318,0);
 }
 if(s->title){
  gh_r020_title_view v;if(gh_r020_title_inspect(s->title,&v))return fail(s,GH_SERVICES_ASSET,0x248,GH_R020_ARGUMENT);
  uint32_t extra=v.id_base->owns_run?v.id_base->entry_count:0,jobs=v.id_base->owns_run?1:0;
  if(s->b.id->pool_used!=s->cockpit_pool_end+extra||s->b.id->job_count!=s->cockpit_jobs_end+jobs)return fail(s,GH_SERVICES_BUSY,0x2aa078,GH_ID_BUSY);
  if(s->b.title_callbacks.begin_frame){uint32_t f=0;gh_r020_status ce=s->b.title_callbacks.begin_frame(s->b.title_callbacks.context,v.id_base,&f);if(ce)return fail(s,GH_SERVICES_ASSET,f?f:0x2aac28,ce);}
  gh_r020_status te=gh_r020_title_destroy(s->title);if(te)return fail(s,GH_SERVICES_BUSY,0x248,te);s->title=NULL;
 }
 /* Native Scenario entries borrow room/model state; cancel before freeing it. */
 if(s->scenario_threads){for(unsigned i=0;i<16;i++){gh_thread_status e=gh_task_threads_cancel(s->scenario_threads,(int32_t)i);if(e)return fail(s,GH_SERVICES_THREAD,0x2d59f0,e);}
  gh_thread_status e=gh_task_threads_destroy(s->scenario_threads);if(e)return fail(s,GH_SERVICES_THREAD,0x2d56a8,e);s->scenario_threads=NULL;}
 /* The R501 cannon ID is allocated before the middle-boss HUD. During
  * interrupted startup, pop the newer HUD runs first. Normal room exit
  * already detaches the HUD during 141628. */
 if (s->r501_cannon_base.owns_run && s->cockpit) {
   gh_id_error boss = gh_game_cockpit_abort_middle_boss(s->cockpit);
   if (boss)
     return fail(s, GH_SERVICES_BUSY, gh_game_cockpit_frontier(s->cockpit), boss);
 }
 if(release_r103_room_init(s)||release_r104_room_init(s)||release_stage2_room_init(s))return s->status;
 if(s->r003.work.pointer){
  gh_r003_status status=gh_r003_event_release(&s->r003);
  if(status)return fail(s,GH_SERVICES_BUSY,0x2a94f0,status);
 }
 if(s->r105.work.pointer){
  const gh_scene_status status=gh_r105_room_release(&s->r105);
  if(status)return fail(s,GH_SERVICES_BUSY,0x2a94f0,status);
 }
 {gh_tutorial_status e=gh_cockpit_tutorial_release(&s->tutorial);if(e)return fail(s,GH_SERVICES_ASSET,s->tutorial.frontier?s->tutorial.frontier:0x147188,e);}
 if(s->cockpit){
  const gh_id_error ticket=gh_game_cockpit_abort_ticket(s->cockpit);
  if(ticket)return fail(s,GH_SERVICES_BUSY,gh_game_cockpit_frontier(s->cockpit),ticket);
  gh_id_error boss=gh_game_cockpit_abort_middle_boss(s->cockpit);
  if(!boss)boss=gh_game_cockpit_abort_boss(s->cockpit);
  if(boss)return fail(s,GH_SERVICES_BUSY,gh_game_cockpit_frontier(s->cockpit),boss);
 }
 if(s->cockpit_snapshot&&(s->b.id->pool_used!=s->cockpit_pool_end||s->b.id->job_count!=s->cockpit_jobs_end))return fail(s,GH_SERVICES_BUSY,0x2aa078,GH_ID_BUSY);
 /* Native shutdown owns this unfinished construction prefix; this is not the
  * original scene-exit destructor for initialized world actors. */
 gh_scene_nearcheck_release(&s->step.nearcheck);
  /* Native destruction detaches effect companions before borrowed actors and
   * models. It neither acknowledges original Kill nor clears live masks. */
  {gh_voice_status e=gh_actor_attached_sound_abort(&s->player_sound);if(e)return fail(s,GH_SERVICES_ASSET,s->player_sound.frontier?s->player_sound.frontier:0x2cba48,e);}
  {gh_voice_status e=gh_actor_attached_sound_abort(&s->enemy_sound);if(e)return fail(s,GH_SERVICES_ASSET,s->enemy_sound.frontier?s->enemy_sound.frontier:0x2cba48,e);}
  {gh_voice_status e=gh_actor_attached_sound_abort(&s->om_sound);if(e)return fail(s,GH_SERVICES_ASSET,s->om_sound.frontier?s->om_sound.frontier:0x2cba48,e);}
  if(cancel_item_benefits(s))return s->status;
  if(s->player_prop.give_created){
   uint32_t f=0;
   if(gh_hitarea_shapes_abort_object(&s->player_prop.give,&f)||
      gh_hitarea_object_release_empty_001fe278(&s->player_prop.give,&f))
    return fail(s,GH_SERVICES_ASSET,f?f:0x1fe278,0);
   s->player_prop.give_created=0;
  }
  {gh_effect_status e=gh_effect_create_begin_native_shutdown(&s->effects);
   if(e)return fail(s,GH_SERVICES_ASSET,0x306528,e);}
  for(size_t i=0;i<s->esp14_limit;i++){
   gh_services_esp14_slot *slot=s->esp14_slots[i];
   if(!slot)continue;
   gh_effect_status status=shutdown_model_effect(s,slot);
   if(status)return fail(s,GH_SERVICES_ASSET,0x2f27e8,status);
   free(slot);
   s->esp14_slots[i]=NULL;
  }
  s->esp14_limit=0;
  while(s->esp14_retired){
   gh_services_esp14_slot *slot=s->esp14_retired;
   gh_effect_status status=shutdown_model_effect(s,slot);
   if(status)return fail(s,GH_SERVICES_ASSET,0x2b8908,status);
   s->esp14_retired=slot->retired_next;
   free(slot);
  }
  {uint32_t f=0;gh_game_services_status e=gh_game_services_collect_deferred_enemies(s,&f);
   if(e)return fail(s,e,f,0);
   if(s->deferred_enemies)return fail(s,GH_SERVICES_FRONTIER,0x305778,0);}
  if(s->enemies){
   const gh_room_vector *registered=NULL;
   if(gh_room_registry_view(&s->pools,0x754c30,&registered))return fail(s,GH_SERVICES_ASSET,0x30f16c,0);
   for(uint32_t i=0;i<registered->count;i++){
    uint32_t handle=u32((const uint8_t*)registered->allocation.pointer+(size_t)i*4);
    gh_enemy_ems_live actor;
    gh_scene_placement_status lookup=gh_enemy_ems_live_at(s->enemies,handle,&actor);
    if(lookup)return fail(s,enemy_place_error(lookup),0x30f16c,lookup);
    if(actor.actor)gh_scene_dynamic_forget_sphere_actor(&s->dynamic_objects,&actor.actor->view);
   }
   gh_game_devil_camera_detach(&s->devil_camera,s->b.init);
   uint32_t f=0;gh_actor_motion_status e=gh_enemy_ems_release_native(&s->enemies,&f);
   if(e)return fail(s,GH_SERVICES_ASSET,f?f:0x290770,e);
  }
  free(s->enemy_renders);s->enemy_renders=NULL;s->devil_render=(gh_actor_render_call){0};
  if(gh_r100_init_release(&s->r100))return fail(s,GH_SERVICES_ASSET,0x208,0);
 if(gh_scene_at_units_release(&s->scene_at))return fail(s,GH_SERVICES_ASSET,0x2c1270,0);
 gh_scene_dynamic_cancel_update(&s->dynamic_objects);
 gh_scene_dynamic_forget_sphere_actor(&s->dynamic_objects,&s->title_player.view);
 gh_scene_dynamic_forget_sphere_actor(&s->dynamic_objects,&s->player_child.object.view);
 free(s->om_renders);s->om_renders=NULL;s->om_renders_capacity=0;
 s->player_render=(gh_actor_render_call){0};s->child_render=(gh_actor_render_call){0};
 free(s->om_frames);s->om_frames=NULL;s->om_frames_capacity=0;
 if(gh_om_factory_release(&s->om_factory))return fail(s,GH_SERVICES_ASSET,0x30f8b0,0);
 if(s->r102.work.pointer){
  const gh_scene_status status=gh_r102_room_release_prefix(&s->r102);
  if(status)return fail(s,GH_SERVICES_BUSY,0x2a94f0,status);
 }
 {uint32_t f=0;gh_solid_unit_status se=gh_collision_solid_units_shutdown(&s->collision_solids,&f);if(se)return fail(s,GH_SERVICES_ASSET,f?f:0x1347e8,se);}
 if(gh_scene_dynamic_release(&s->dynamic_objects))return fail(s,GH_SERVICES_ASSET,0x12ecf0,0);
 {uint32_t f=0;gh_hitarea_status he=gh_hitarea_shapes_abort(s->b.init,&f);
  if(he)return fail(s,GH_SERVICES_ASSET,f?f:0x1fd580,he);
  gh_init_status ie=gh_game_object_pool_release_001fdfa8(s->b.init,&f);
  if(ie)return fail(s,GH_SERVICES_ASSET,f?f:0x1fdfa8,ie);}
 gh_game_player_child_attachment_clear(&s->player_attachment);
 s->work5f8=NULL;
 if(gh_game_player_child_release_prefix(&s->player_child))return fail(s,GH_SERVICES_ASSET,0x100378,0);
 if(s->b.camera_envelope)(void)gh_game_camera_envelope_bind_model(s->b.camera_envelope,NULL);
 if(gh_actor_model_release(&s->player_model))return fail(s,GH_SERVICES_ASSET,0x149738,0);
 if(gh_game_player_factory_release_prefix(&s->player_factory))return fail(s,GH_SERVICES_ASSET,0x30f8b0,0);
 gh_scene_actor_scroll_links_release(&s->scene_tables);
 gh_scene_ray_triangle_state_release(&s->scene_tables);
 if(s->meshes.descriptors||s->meshes.first.allocation.pointer){gh_scene_mesh_status me=gh_scene_meshes_release_prefix(&s->meshes);
  if(me)return fail(s,GH_SERVICES_BUSY,0x30f8b0,me);}
 if(gh_game_title_player_release(&s->title_player))return fail(s,GH_SERVICES_ASSET,0x31c4e0,0);
 if(gh_game_world_light_release_presets(&s->world_light))return fail(s,GH_SERVICES_ASSET,0x2d73e0,0);
 if(gh_collision_pairs_release(&s->collision_pairs))return fail(s,GH_SERVICES_ASSET,0x2b8b50,0);
 if(s->sound_load_started){
  if(s->b.sound_scene->job&&gh_dvd_check(s->b.assets->dvd,s->b.sound_scene->job))gh_dvd_cancel(s->b.assets->dvd,s->b.sound_scene->job);
  if(gh_sound_scene_release_loading(s->b.sound_scene,s->b.assets->dvd,s->b.assets->heap))return fail(s,GH_SERVICES_ASSET,0x2cabe8,0);
  /* Endborrowedroomviews beforetheirpackallocation isfreed. Rootglobal
   * ratios/controller/registry remainalive; ready isonlyhostmetadata. */
  s->b.sound_scene->seh=(gh_bundle_entry){0};s->b.sound_scene->bmh=(gh_bundle_entry){0};s->b.sound_scene->ts=(gh_bundle_entry){0};s->b.sound_scene->ready=0;s->sound_load_started=0;
 }
 if(s->module.input.job&&gh_dvd_check(s->b.assets->dvd,s->module.input.job))gh_dvd_cancel(s->b.assets->dvd,s->module.input.job);
 if(gh_room_module_release(&s->module))return fail(s,GH_SERVICES_ASSET,0x2be708,0);
 if(s->pools.heap){gh_room_pool_status e=gh_game_room_pools_release(&s->pools);if(e)return fail(s,GH_SERVICES_FRONTIER,s->pools.failed_entry,e);}
 if(s->room_pack.job&&gh_dvd_check(s->room_pack.dvd,s->room_pack.job))gh_dvd_cancel(s->room_pack.dvd,s->room_pack.job);
 if(gh_game_room_pack_release(&s->room_pack)!=GH_PACK_OK)return fail(s,GH_SERVICES_ASSET,0x31cc48,0);
 if(s->owns_skills){gh_stage_skills_clear(&s->b.stage->skills);s->owns_skills=0;}
 if(s->cockpit){gh_id_error e=gh_game_cockpit_destroy(s->cockpit);s->cockpit=NULL;s->cockpit_snapshot=0;if(e)return fail(s,GH_SERVICES_BUSY,0x2aa078,e);}
 if(s->owns_children&&*s->b.children){gh_game_children_destroy(*s->b.children);*s->b.children=NULL;s->owns_children=0;}
 /* Owned source managers revoke their decoded identities before the cache. */
 if(s->b.stage->context==s){s->b.stage->context=s->old_context;s->b.stage->init_children_15fd98=s->old_children;s->b.stage->init_cockpit_140c88=s->old_cockpit;}
 gh_game_objects_destroy(s->room_objects);gh_game_objects_destroy(s->objects);
 if(s->owns_textures){gh_stage_textures_destroy(s->b.stage->textures);s->b.stage->textures=NULL;s->owns_textures=0;}
 free(s);return GH_SERVICES_OK;
}

gh_game_event_status gh_game_services_bind_event_actor_roster(gh_game_services *s,
    gh_event_actor_roster *roster, gh_event_actor_factory *rows, size_t capacity)
{
    if (!s || !roster || (s->event_actor_roster && s->event_actor_roster != roster)) return GH_EVENT_ARGUMENT;
    if (s->event_actor_roster == roster && roster->rows)
        return roster->rows == rows && roster->capacity == capacity ? GH_EVENT_OK : GH_EVENT_ARGUMENT;
    const gh_event_actor_factory_bindings bindings = {
        .pools = &s->pools,
        .global_objects = s->objects,
        .room_objects = s->room_objects,
        .work = s->b.work,
        .factory_serial = s->b.factory_serial,
        .resources = s->object_resources,
        .packet_heap = s->b.assets->heap,
        .fog_rgb = s->world_light.scalar + 4
    };
    gh_game_event_status status = gh_event_actor_roster_bind(roster, &bindings, rows, capacity);
    if (!status) {
        s->event_actor_roster = roster;
        memset(s->event_actor_move, 0, sizeof(s->event_actor_move));
        memset(s->event_actor_render, 0, sizeof(s->event_actor_render));
        memset(s->event_accessory_cloth, 0, sizeof(s->event_accessory_cloth));
        memset(s->event_accessory_render, 0, sizeof(s->event_accessory_render));
    }
    return status;
}

gh_game_event_status gh_game_services_bind_event_actor_extra(gh_game_services *s,
    gh_event_actor_extra *extra, const gh_event_actor_create *creation)
{
    if (!s || !extra || !creation || !s->event_actor_roster || !s->event_actor_roster->rows ||
        (s->event_actor_extra && s->event_actor_extra != extra)) return GH_EVENT_ARGUMENT;
    if (s->event_actor_extra == extra && extra->bound)
        return extra->bindings.creation == creation ? GH_EVENT_OK : GH_EVENT_ARGUMENT;
    const gh_event_actor_extra_bindings bindings = {
        .factory = s->event_actor_roster->rows,
        .player = &s->title_player.view,
        .child = s->work5f8,
        .attachment = &s->player_attachment,
        .weapon_slot = &s->player_weapon,
        .save = s->b.save,
        .roster = s->event_actor_roster,
        .creation = creation,
        .math = s->b.math_globals,
        .boot_elf = s->b.boot_elf,
        .boot_elf_size = s->b.boot_elf_bytes
    };
    gh_game_event_status status = gh_event_actor_extra_bind(extra, &bindings);
    if (!status) s->event_actor_extra = extra;
    return status;
}

static gh_event_actor_factory *event_actor_for_handle(gh_game_services *s, uint32_t handle)
{
    if (!handle || !s->event_actor_roster) return NULL;
    gh_event_actor_roster *roster = s->event_actor_roster;
    for (size_t i = 0; i < roster->capacity; ++i)
        if (roster->rows[i].handle == handle) return &roster->rows[i];
    if (s->event_actor_extra) {
        gh_event_actor_extra *extra = s->event_actor_extra;
        if (extra->olivia_accessory.handle == handle) return &extra->olivia_accessory;
        for (size_t i = 0; i < sizeof(extra->ev04_accessory) / sizeof(*extra->ev04_accessory); ++i)
            if (extra->ev04_accessory[i].handle == handle) return &extra->ev04_accessory[i];
    }
    return NULL;
}

gh_game_services_status gh_game_services_actor_view(gh_game_services*s,uint32_t handle,gh_title_player_view*out){
 if(!s||!out)return GH_SERVICES_ARGUMENT;
 gh_services_esp14_slot *effect_actor=model_effect_actor(s,handle);
 if(effect_actor){*out=effect_actor->instance.child.object.view;return GH_SERVICES_OK;}
 gh_event_actor_factory*event_actor=event_actor_for_handle(s,handle);
 if(event_actor)return gh_event_actor_factory_view(event_actor,handle,out)==GH_EVENT_OK?GH_SERVICES_OK:GH_SERVICES_ASSET;
 gh_enemy_ems_live enemy;
 gh_scene_placement_status ee=gh_enemy_ems_live_at(s->enemies,handle,&enemy);
 if(ee)return enemy_place_error(ee);
 if(enemy.actor){*out=enemy.actor->view;return GH_SERVICES_OK;}
 const gh_title_player_view *player=NULL;
 if(gh_game_player_factory_scalar_view(&s->player_factory,handle,&player)==GH_PLAYER_OK){*out=*player;return GH_SERVICES_OK;}
 if(s->player_child.handle==handle&&s->player_child.complete){void*registered=NULL;
  if(gh_room_object_lookup(&s->pools,handle,GH_ROOM_OBJECT_PLAYER_CHILD,&s->player_child.object,&registered)||registered!=&s->player_child.object)return GH_SERVICES_ASSET;
  *out=s->player_child.object.view;return GH_SERVICES_OK;}
 void*scroll=NULL;if(!gh_room_object_lookup(&s->pools,handle,GH_ROOM_OBJECT_SCROLL_MESH,&s->meshes,&scroll)){
  for(size_t i=0;i<s->meshes.count;i++){const gh_scene_mesh_object*o;
   if(!gh_scene_meshes_object_at(&s->meshes,i,&o)&&o==scroll){
    if(!o->constructor_complete||!o->allocation.pointer||o->handle!=handle||o->local_matrix_offset>0x350||o->rotation_matrix_offset>0x350)return GH_SERVICES_ASSET;
    uint8_t*p=o->allocation.pointer;*out=(gh_title_player_view){.bytes=p,.size=0x360,.alias_d0=p+o->local_matrix_offset,.alias_f0=p+o->rotation_matrix_offset};return GH_SERVICES_OK;
   }
  }return GH_SERVICES_ASSET;
 }
 gh_scene_placement_status e=gh_om_factory_object_view(&s->om_factory,handle,out);
 return !e?GH_SERVICES_OK:e==GH_PLACE_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET;
}
gh_game_services_status gh_game_services_mask_actor_nodes(gh_game_services*s,uint32_t handle,uint32_t and_mask,uint32_t or_mask,uint32_t*f){
 if(f)*f=0;if(!s||!f)return GH_SERVICES_ARGUMENT;
 void*scroll=NULL;if(!gh_room_object_lookup(&s->pools,handle,GH_ROOM_OBJECT_SCROLL_MESH,&s->meshes,&scroll)){
  for(size_t i=0;i<s->meshes.count;i++){const gh_scene_mesh_object*o;
   if(!gh_scene_meshes_object_at(&s->meshes,i,&o)&&o==scroll){
    if(!o->constructor_complete||!o->node){*f=0x14b6f8;return GH_SERVICES_ASSET;}
    uint8_t*p=(uint8_t*)o->node+0x380;w32(p,(u32(p)&and_mask)|or_mask);return GH_SERVICES_OK;
   }
  }*f=0x14b6f8;return GH_SERVICES_ASSET;
 }
 gh_actor_model*m=NULL;const gh_title_player_view*player=NULL;
 gh_services_esp14_slot *effect_actor=model_effect_actor(s,handle);
 gh_event_actor_factory*event_actor=event_actor_for_handle(s,handle);
 gh_enemy_ems_live enemy;
 gh_scene_placement_status ee=gh_enemy_ems_live_at(s->enemies,handle,&enemy);
 if(ee){*f=0x14b6f8;return enemy_place_error(ee);}
 if(enemy.actor)m=enemy.model;
 else if(effect_actor)m=&effect_actor->instance.child.model;
 else if(!gh_game_player_factory_scalar_view(&s->player_factory,handle,&player))m=&s->player_model;
 else if(handle==s->player_child.handle&&s->player_child.complete){gh_title_player_view v;gh_game_services_status e=gh_game_services_actor_view(s,handle,&v);if(e){*f=0x14b6f8;return e;}m=&s->player_child.model;}
 else if(event_actor){gh_title_player_view v;gh_game_services_status e=gh_game_services_actor_view(s,handle,&v);if(e){*f=0x14b6f8;return e;}m=&event_actor->model;}
 else if(gh_om_factory_model_at(&s->om_factory,handle,&m)){*f=0x14b6f8;return GH_SERVICES_FRONTIER;}
 if(!m||!m->ready||m->native_identity!=m||!m->root.bytes||m->root.size<0x2b2){*f=0x14b6f8;return GH_SERVICES_ASSET;}
 if(m->script.mesh_count>255||m->root.bytes[0x2b1]!=m->script.mesh_count){*f=0x14b6f8;return GH_SERVICES_FRONTIER;}
 unsigned count=(unsigned)m->script.mesh_count;
 for(unsigned i=0;i<count;i++){const uint8_t*node;size_t mesh;if(gh_actor_model_node_at(m,i,&node,&mesh)){*f=0x14b6f8;return GH_SERVICES_ASSET;}}
 for(unsigned i=0;i<count;i++)if(gh_actor_model_node_mask_flags(m,i,0x380,and_mask,or_mask)){*f=0x14b6f8;return GH_SERVICES_ASSET;}
 return GH_SERVICES_OK;
}
static gh_object_step_status om_canopy_actor(void *context,uint32_t handle,
 gh_title_player_view *actor,uint32_t *frontier)
{
 gh_game_services_status status=gh_game_services_actor_view(context,handle,actor);
 if(status&&frontier)*frontier=0x1a8bc0;
 return status?GH_OBJSTEP_CALLEE:GH_OBJSTEP_OK;
}
static gh_player_target_status player_target_view(void*p,uint32_t handle,gh_title_player_view*v,uint32_t*f){
 gh_game_services*s=p;gh_game_services_status e=gh_game_services_actor_view(s,handle,v);if(e&&f)*f=0x30f16c;
 return !e?GH_PLAYER_TARGET_OK:e==GH_SERVICES_FRONTIER?GH_PLAYER_TARGET_UNSUPPORTED:GH_PLAYER_TARGET_CALLEE;
}
static gh_player_target_status player_enemy_joint(void *context,const gh_title_player_view *target,
 unsigned index,float out[3])
{
 gh_game_services *s=context;gh_game_title_player *actor=NULL;gh_enemy_ems_live live={0};
 uint32_t handle=0;
 /* 275AC0 requests EM65's registered native part 2.  Keep the
  * established EM64/EM6A joint paths and their indices independent. */
 if (s && s->b.work && s->b.work->room == 0x704) {
   if (!s->enemies || !s->b.init || !out || !target || !target->bytes || target->size < 0x186c ||
       index != 2 || target->bytes[0x1651] || u32(target->bytes + 0x564) != 0x265 ||
       gh_enemy_manager_get_00290868(s->b.init, 0, &actor) || !actor ||
       actor->view.bytes != target->bytes || actor->view.alias_f0 != target->alias_f0 ||
       gh_enemy_ems_handle_for_actor(s->enemies, actor, &handle) || !handle ||
       gh_enemy_ems_live_at(s->enemies, handle, &live) || live.actor != actor ||
       !gh_enemy_r704_model(live.model) || live.model->root.bytes != target->bytes ||
       live.model->part_count != target->bytes[0x2b4])
     return GH_PLAYER_TARGET_UNSUPPORTED;
   const gh_actor_part *part = NULL;
   if (gh_actor_model_part_at(live.model, index, &part) || !part || !part->alias_f0)
     return GH_PLAYER_TARGET_UNSUPPORTED;
   memcpy(out, part->alias_f0, 3 * sizeof(float));
   return GH_PLAYER_TARGET_OK;
 }
 if(!s||!s->b.work||(s->b.work->room!=0x602&&s->b.work->room!=0x801)||!s->enemies||!out||!target||!target->bytes||
    target->size<0x186c||target->bytes[0x1651]||
    u32(target->bytes+0x564)!=(s->b.work->room==0x801?0x26au:0x264u)||
    gh_enemy_manager_get_00290868(s->b.init,0,&actor)||!actor||
    actor->view.bytes!=target->bytes||actor->view.alias_f0!=target->alias_f0||
    gh_enemy_ems_handle_for_actor(s->enemies,actor,&handle)||!handle||
    gh_enemy_ems_live_at(s->enemies,handle,&live)||live.actor!=actor||!live.model||
    live.model->root.bytes!=target->bytes||!gh_enemy_entry_model_has_registered_resource(live.model)||
    live.model->part_count!=target->bytes[0x2b4])return GH_PLAYER_TARGET_UNSUPPORTED;
 const gh_actor_part *part=NULL;
 if(gh_actor_model_part_at(live.model,index,&part)||!part||!part->alias_f0)
  return GH_PLAYER_TARGET_UNSUPPORTED;
 if(s->b.work->room==0x801){
  if((index!=16&&index!=9&&index!=14)||!part->bytes)return GH_PLAYER_TARGET_UNSUPPORTED;
  const float local[3]={0,index==16?.2f:.1f,0};
  float matrix[16],world[4];
  memcpy(matrix,part->bytes+0x80,sizeof(matrix));
  if(gh_scene_at_apply_world_001508d8(matrix,local,world))return GH_PLAYER_TARGET_NUMERIC;
  memcpy(out,world,3*sizeof(float));return GH_PLAYER_TARGET_OK;
 }
 if(index!=4&&index!=37)return GH_PLAYER_TARGET_UNSUPPORTED;
 memcpy(out,part->alias_f0,3*sizeof(float));return GH_PLAYER_TARGET_OK;
}
gh_player_target_bindings gh_game_services_scene_targets(gh_game_services *s){
 if(!s)return (gh_player_target_bindings){0};
 return (gh_player_target_bindings){.pools=&s->pools,.actors=&s->scene_tables,.player=&s->title_player.view,
  .resolve=player_target_view,.context=s,.enemy_joint=player_enemy_joint,.elf=s->b.boot_elf,.elf_bytes=s->b.boot_elf_bytes,
  .init=s->b.init,.actions=&s->action_buttons};
}
static gh_player_frame_status player_square_hit_area(void *context,const gh_title_player_view *player,
 gh_hitarea_object give[5],uint32_t *frontier)
{
 gh_game_services *s=context;
 if(player!=&s->title_player.view||give!=s->player_tail.give_objects)return GH_PLAYER_FRAME_ARGUMENT;
 gh_hitarea_status status=gh_player_attack_hitarea_0010a438(player,give,frontier);
 return !status?GH_PLAYER_FRAME_OK:status==GH_HITAREA_UNSUPPORTED?
        GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE;
}
static gh_player_frame_status player_square_camera_exit(void *context,
 const gh_player_frame_bindings *b,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(b->player!=&s->title_player||b->init!=s->b.init)return GH_PLAYER_FRAME_ARGUMENT;
 gh_game_event_status status;
 if(!s->player_square_camera_pose_done){
  status=room_soft_end_camera_pose(s,frontier);
  if(status)return status==GH_EVENT_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE;
  s->player_square_camera_pose_done=1;
 }
 status=room_soft_end_camera_switch(s,frontier);
 if(status)return status==GH_EVENT_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE;
 s->player_square_camera_pose_done=0;
 return GH_PLAYER_FRAME_OK;
}
static gh_player_frame_status player_square_attack(void *context,
 const gh_player_frame_bindings *b,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!b||!frontier||b!=&s->player_frame.b||b->player!=&s->title_player||
    b->model!=&s->player_model||b->idle_input_bindings!=&s->player_idle_bindings)
  return GH_PLAYER_FRAME_ARGUMENT;
 *frontier=0;
 if(!s->player_square.bindings){
  const gh_player_target_bindings *targets=&s->player_idle_bindings.targets;
  const uint32_t handle=u32(b->player->view.bytes+0x640);
  gh_player_target target={.handle=handle};
  if(handle){
   gh_player_target_status status=player_target_view(s,handle,&target.view,frontier);
   if(status)return status==GH_PLAYER_TARGET_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE;
  }
  s->player_square_target=target;
  s->player_square_bindings=(gh_player_square_frame_bindings){.frame=b,.target_bindings=targets,
   .target_640=&s->player_square_target,.action_buttons=&s->action_buttons,
   .hit_area_0010a438=player_square_hit_area,
   .camera_exit_00124f60=player_square_camera_exit,.context=s};
 }
 gh_player_frame_status status=gh_game_player_square_frame_0010d3a8(&s->player_square,&s->player_square_bindings);
 *frontier=s->player_square.frontier;
 if(!status){
  status=gh_player_square_frame_reset(&s->player_square);
  s->player_square_target=(gh_player_target){0};
 }
 return status;
}
/* Shared 12651C tail for the wheel entries that end the voice. */
static gh_scene_step_status roulette_end_sound(void *context,uint8_t *p,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s->b.sound_control){*frontier=0x2cbba0;return GH_SCENE_STEP_UNSUPPORTED;}
 const uint32_t voice=u32(p+0x161c);
 if(voice){
  const gh_player_abort_status status=stop_player_abort_voice(s,voice,frontier);
  if(status)return status==GH_PLAYER_ABORT_UNSUPPORTED?GH_SCENE_STEP_UNSUPPORTED:GH_SCENE_STEP_CALLEE;
 }
 memset(p+0x161c,0,4);
 s->b.sound_control->flags_b0&=~0x400000u;
 s->b.sound_control->flags_ac&=~0x400000u;
 *frontier=0;
 return GH_SCENE_STEP_OK;
}
gh_scene_step_status gh_game_services_roulette_command_00125f38(gh_game_services *s,
 unsigned command,uint32_t *frontier)
{
 if(!s||!frontier)return GH_SCENE_STEP_ARGUMENT;
 *frontier=0x125f38;
 gh_title_player_view *player=&s->title_player.view;
 if(!s->b.work||!gh_scene_roulette_choice(s->b.work->room,command))return GH_SCENE_STEP_UNSUPPORTED;
 if(gh_roulette_r103_target_choice(command)){
  if(!player->bytes||player->size<0x644)return GH_SCENE_STEP_UNSUPPORTED;
  const uint32_t handle=u32(player->bytes+0x640);gh_enemy_ems_live live={0};
  if(handle&&gh_enemy_ems_live_at(s->enemies,handle,&live))return GH_SCENE_STEP_UNSUPPORTED;
  return gh_roulette_r103_target_command(command,roulette_end_sound,s,&live,s->b.work,s->b.init,handle,player,
   &s->player_target_644,s->b.boot_elf,s->b.boot_elf_bytes,frontier);
 }
 uint8_t *p=player->bytes;
 /* 126250 and 1262C8 do not check distance or rotate a target. */
 if((s->b.work->room!=0x100&&s->b.work->room!=0x103&&s->b.work->room!=0x104&&s->b.work->room!=0x200)||
    !p||player->size<0x1660||
    p[0x2f4]||p[0x2f5]!=0x2b||p[0x2f6]!=1||p[0x2f7]||!s->b.sound_control)
  return GH_SCENE_STEP_UNSUPPORTED;
 if(u32(p+0x698)||u32(p+0x6a0)){
  *frontier=u32(p+0x698)?0x12ac28:0x12b928;
  return GH_SCENE_STEP_UNSUPPORTED;
 }
 const gh_scene_step_status ended=roulette_end_sound(s,p,frontier);
 if(ended)return ended;
 p[0x2f4]=0;p[0x2f5]=command==11?0x29:0x23;p[0x2f6]=0;p[0x2f7]=0;
 memset(p+0x165c,0,4);
 const uint32_t cooldown=0x41f00000u;
 memcpy(p+0x54c,&cooldown,4);
 if(u32(p+0x640))p[0x648]=0x5a;
 *frontier=0;
 return GH_SCENE_STEP_OK;
}

/* Original placed-item callback 2DB978 enters the ordinary 1C24E8 pickup state. */
gh_action_step_status gh_game_services_r101_placed_item_action(gh_game_services *s,
 void *argument,uint32_t *frontier)
{
 if(!s||!argument||!frontier||!s->b.init||!s->b.work||s->b.work->room!=0x101)
  return GH_ACTION_STEP_ARGUMENT;
 *frontier=0;
 const uint8_t *player=s->title_player.view.bytes;
 if(!player)return GH_ACTION_STEP_ARGUMENT;
 if((int16_t)(uint16_t)u32(player+0x54a)<=0||(u32(player+0x15f4)&0x400000u)||
    (int32_t)u32(s->b.init->enemies+0x514)>0)return GH_ACTION_STEP_OK;
 for(size_t i=0;i<s->om_factory.count;++i){
  gh_om_object *item=s->om_factory.objects+i;
  if(item!=argument)continue;
  const unsigned ready_stage=item->runtime_created?4u:7u;
  if(item->stage!=ready_stage||!gh_om_currency_item(item,s->b.work->room)||
     !item->registered||u32(item->view.bytes+0x214)!=0x429b88)return GH_ACTION_STEP_OK;
  const uint8_t *actor=item->view.bytes;
  if((int32_t)u32(actor+0x250)<0||actor[0x2f4]||actor[0x2f5]||actor[0x2f6]!=3)
   return GH_ACTION_STEP_OK;
  gh_om_init_state *init=item->initialization;
  if(gh_om_r101_item_collect_001c24e8(init)){
   *frontier=init->frontier?init->frontier:0x1c24e8;
   return GH_ACTION_STEP_CALLEE;
  }
  return GH_ACTION_STEP_OK;
 }
 return GH_ACTION_STEP_OK;
}

gh_action_step_status gh_game_services_player_grenade_action_002dba88(
 gh_game_services *s,void *argument,uint32_t *frontier)
{
 if(!s||argument||!frontier||!s->b.init||!s->b.work||s->b.work->room!=0x101||
    !s->title_player.view.bytes||s->title_player.view.size<0x15f8)
  return GH_ACTION_STEP_ARGUMENT;
 *frontier=0;
 uint8_t *p=s->title_player.view.bytes;
 if((int16_t)(uint16_t)u32(p+0x54a)>0&&!(u32(p+0x15f4)&0x400000u)&&
    (int32_t)u32(s->b.init->enemies+0x514)<1&&!s->b.init->enemies[0x53c]){
  p[0x2f4]=0;
  p[0x2f5]=0x12;
  p[0x2f6]=p[0x2f7]=0;
 }
 return GH_ACTION_STEP_OK;
}

static gh_action_step_status player_prompt_action(gh_game_services *s,
 uint32_t entry,void *argument,uint32_t *frontier)
{
 if(!s||argument||!frontier)return GH_ACTION_STEP_ARGUMENT;
 *frontier=0;
 if(!s->player_prompt_pending){
  int exit_camera;
  if(gh_game_player_prompt_begin(&s->title_player.view,s->b.init,entry,&exit_camera))
   return GH_ACTION_STEP_ARGUMENT;
  if(!exit_camera)return GH_ACTION_STEP_OK;
  s->player_prompt_pending=entry;
 }else if(s->player_prompt_pending!=entry)return GH_ACTION_STEP_ARGUMENT;
 const gh_player_frame_status status=player_square_camera_exit(s,&s->player_idle_bindings.frame,frontier);
 if(status){
  if(!*frontier)*frontier=0x124f60;
  return status==GH_PLAYER_FRAME_UNSUPPORTED?GH_ACTION_STEP_UNSUPPORTED:GH_ACTION_STEP_CALLEE;
 }
 s->player_prompt_pending=0;
 return GH_ACTION_STEP_OK;
}

gh_action_step_status gh_game_services_player_interact_action_002dc1d0(
 gh_game_services *s,void *argument,uint32_t *frontier)
{
 return player_prompt_action(s,0x2dc1d0,argument,frontier);
}

gh_action_step_status gh_game_services_player_raised_pickup_action_002dc078(gh_game_services *s,
                                                                            void *argument,
                                                                            uint32_t *frontier)
{
  return player_prompt_action(s, 0x2dc078, argument, frontier);
}

gh_action_step_status gh_game_services_player_pickup_action_002dbe08(
 gh_game_services *s,void *argument,uint32_t *frontier)
{
 return player_prompt_action(s,0x2dbe08,argument,frontier);
}

static gh_player_frame_status player_damage_positioned_effect(void *context,const uint32_t position[3],uint32_t *frontier)
{
 gh_game_services *s=context;
 gh_effect_create_call *call=&s->player_effect_create;
 gh_effect_status status;
 if(!call->active||call->complete){
  status=gh_effect_create_player_impact_begin_00306838(call,position);
  if(status)return GH_PLAYER_FRAME_ARGUMENT;
 }else if(call->request.bank||call->request.index!=3||!call->configuration_positioned||
    memcmp(call->configuration_positioned_position,position,12))return GH_PLAYER_FRAME_BUSY;
 const gh_effect_create_bindings bindings={.storage=player_effect_storage(s),.work=s->b.work,
    .random=&s->b.init->random,.atan_coeff=s->b.camera_envelope?s->b.camera_envelope->atan_coeff:NULL};
 status=gh_game_effect_create_00306528(call,&bindings);
 *frontier=call->frontier;
 if(status)return status==GH_EFFECT_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE;
 return call->complete?GH_PLAYER_FRAME_OK:GH_PLAYER_FRAME_ARGUMENT;
}

static gh_player_frame_status player_death_bgm(void *context,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s->b.bgm_requests)return GH_PLAYER_FRAME_UNSUPPORTED;
 const gh_bgm_status status=gh_bgm_requests_death_fade_002ca718(s->b.bgm_requests);
 if(status)*frontier=gh_bgm_requests_frontier(s->b.bgm_requests);
 return status==GH_BGM_OK?GH_PLAYER_FRAME_OK:status==GH_BGM_UNSUPPORTED?
   GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE;
}

static gh_player_frame_status player_grab_camera(void *context,const gh_actor_model *model,
    uint32_t *frontier)
{
 gh_game_services*s=context;
 if(model!=&s->player_model)return GH_PLAYER_FRAME_ARGUMENT;
 const gh_camera_status status=gh_game_devil_camera_bind_00138e38(&s->devil_camera,s->b.init,model,frontier);
 return status==GH_CAMERA_OK?GH_PLAYER_FRAME_OK:status==GH_CAMERA_UNSUPPORTED?
   GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE;
}

/* 224F08 passes the live R203 leader as the lender of PL00+694. */
static int r203_charge_grab(const gh_game_services *s,const gh_enemy_actor *enemy)
{
 if(s->b.work->room!=0x203||!enemy||!enemy->entry.published||enemy->entry.b.init!=s->b.init||
    enemy->entry.b.work!=s->b.work||!enemy->entry.handle||!s->enemies||
    !(gh_actor_motion_r203_em0b_owner(&enemy->motion.motion.b)||
       gh_actor_motion_r203_em08_owner(&enemy->motion.motion.b)))return 0;
 const uint8_t*p=enemy->entry.object.view.bytes;
 gh_enemy_ems_live live={0};
 return enemy->motion.motion.b.model==&enemy->entry.initialize.model.model&&
    p&&u32(p+0x2f4)==0x61b00u&&(u32(p+0x3ac)&1)&&
    !gh_enemy_ems_live_at(s->enemies,enemy->entry.handle,&live)&&
    live.enemy202==enemy&&live.actor==&enemy->entry.object&&!live.devil&&
    live.model==enemy->motion.motion.b.model&&live.model->root.bytes==p;
}

/* Original 129718's paired attacks share the same cleanup and borrow. */
/* 235AFC keeps the EM79 lender for the native PL00 response.
 * 20CC enters 54. 20F0 and 210C enter 56 via 235040. */
static int r804_grab_lender(const gh_game_services *s, const gh_enemy_actor *enemy, unsigned argument)
{
  if (!enemy || (argument != 12 && argument != 14) || enemy->entry.b.work != s->b.work ||
      enemy->entry.b.init != s->b.init || !enemy->entry.published)
    return 0;
  const gh_actor_motion *m = &enemy->motion.motion;
  if (!gh_r804_entry_binding(&m->b) || m->b.model != &enemy->entry.initialize.model.model ||
      !gh_actor_motion_matches_enemy_call(&enemy->entry, m, 0, 1, 0) || m->flags || m->blend_frames != 10)
    return 0;
  const uint8_t *p = enemy->entry.object.view.bytes, *r = m->b.resource;
  const int alt = argument == 14;
  if (u32(p + 0x2f4) != (alt ? 0x5600u : 0x5400u) || u32(p + 0x5f8) != (unsigned)alt)
    return 0;
  static const unsigned rows[] = {0x20cc, 0x20f0, 0x210c};
  for (unsigned i = alt ? 1 : 0; i < (alt ? 3u : 1u); i++) {
    const unsigned row = rows[i];
    if (m->motion.offset == u32(r + row) &&
        (m->sequence_offset == u32(r + row + 4) || m->sequence_offset == u32(r + row + 8)))
      return 1;
  }
  return 0;
}
/*41CE10[17] ->129800 writes PL00 class1/16. The two actual R702
 * original225/TXE24D owners share235B88's far59 capture. */
static int r702_far_grab_lender(const gh_game_services *s, const gh_enemy_actor *enemy, unsigned argument)
{
  if (argument != 17 || !enemy || enemy->entry.b.work != s->b.work || enemy->entry.b.init != s->b.init ||
      !enemy->entry.published || !enemy->entry.handle)
    return 0;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = enemy->entry.object.view.bytes;
  gh_enemy_ems_live live = {0};
  return gh_stage7_em25_paired_binding(&m->b) && m->b.model == &enemy->entry.initialize.model.model &&
         u32(p + 0x2f4) == 0x5900 && !enemy->timers.held && !enemy->timers.loose &&
         !enemy->timers.room_weapon_handle && !enemy->timers.room_weapon_stage &&
         gh_actor_motion_matches_enemy_call(&enemy->entry, m, 0, 1, 0) && m->blend_frames == 10 &&
         m->motion.offset == u32(m->b.resource + 0x1494) &&
         (m->sequence_offset == u32(m->b.resource + 0x1498) ||
          m->sequence_offset == u32(m->b.resource + 0x149c)) &&
         (u32(p + 0x3ac) & 1u) && !gh_enemy_ems_live_at(s->enemies, enemy->entry.handle, &live) &&
         live.enemy202 == enemy && live.model == m->b.model && live.actor == &enemy->entry.object;
}
#include "game_services_r701_em26_grab.inc"
static gh_actor_motion_status player_grab_00129718(void *context,const gh_enemy_actor *enemy,unsigned argument,uint32_t *frontier)
{
 gh_game_services*s=context;
 uint8_t*p=s->title_player.view.bytes;
 const int em27=original_em27_grab_attacker(s,enemy);
 const int balcony=enemy&&enemy->entry.b.init==s->b.init&&enemy->entry.b.work==s->b.work&&
     gh_enemy_entry_model_is_r103_balcony(&enemy->entry.initialize.model.model);
 const int em27_escape=argument==0x1d&&(em27||balcony)&&(s->b.work->room==0x101||
     (enemy->entry.handle==s->player_grab_attacker&&enemy->entry.b.work==s->b.work&&
      (balcony||gh_enemy_entry_model_is_r105_em27(&enemy->entry.initialize.model.model))));
 const int r102_em00=r102_em00_grab_attacker(s,enemy);
 const int east_em00=r102_east_grab_attacker(s,enemy);
 const int west_em00=r102_area11_short_grab_attacker(s,enemy);
 const int canonical_short=enemy&&registered_short_grab_owner(s,enemy)&&
     gh_enemy_ems_default_short_grab_model(s->enemies,&enemy->entry.object.view)==&enemy->entry.initialize.model.model;
 const uint8_t *short_actor=canonical_short?enemy->entry.object.view.bytes:NULL;
 const int owned_escape=argument==0x1d&&canonical_short&&s->player_grab_attacker==enemy->entry.handle&&
     u32(short_actor+0x2f4)==0x01001d01u&&(int16_t)(u32(short_actor+0x568)&0xffffu)<1&&
     (u32(short_actor+0x3ac)&0x10u);
 const int owned_short =
     argument == 2 && registered_short_grab_owner(s, enemy) &&
     u32(enemy->entry.object.view.bytes + 0x2f4) == 0x4d00 &&
     ((s->b.work->room != 0x402 && s->b.work->room != 0x701 && s->b.work->room != 0x802) ||
      (gh_actor_motion_matches_enemy_call(&enemy->entry, &enemy->motion.motion, 0, 1, 0) &&
       enemy->motion.motion.blend_frames == 10 && !enemy->motion.motion.flags &&
       enemy->motion.motion.motion.offset == u32(enemy->entry.resource.bytes + 0x50c) &&
       (enemy->motion.motion.sequence_offset == u32(enemy->entry.resource.bytes + 0x510) ||
        enemy->motion.motion.sequence_offset == u32(enemy->entry.resource.bytes + 0x514))));
 const int west_stamp31=r100_west_em00_grab_attacker(s,enemy);
#ifdef GH_NATIVE_STARTUP_QA
 qa_r100_normal_grab_owner(s,enemy,argument,
     argument==3?registered_default_long_grab_attacker(s,enemy):west_stamp31);
#endif
 if(argument==0x1d&&enemy&&enemy->entry.request.object_kind==0x202&&
    enemy->entry.request.dependency_kind==0x200&&enemy->entry.object.view.bytes&&
    enemy->entry.object.view.size>=0x568&&u32(enemy->entry.object.view.bytes+0x564)==0x200&&
    (enemy->entry.handle||enemy->entry.initialize.model.model.enemy_entry)&&
    !canonical_short&&!r102_em00&&!east_em00&&!west_em00&&!west_stamp31){
  *frontier=0x129718;return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 const int arena=r103_grab_attacker(s,enemy,0x200);
 const int arena_em03=r103_grab_attacker(s,enemy,0x203);
 const int boss_em14=r103_grab_attacker(s,enemy,0x214);
 const int boss_em15=r103_grab_attacker(s,enemy,0x215);
 const int canonical_long=registered_default_long_grab_attacker(s,enemy);
 const int long_grab=canonical_long||
     r102_area11_grab_attacker(s,enemy)||r101_side_long_grab_attacker(s,enemy);
 if(argument==3&&enemy&&(enemy->entry.request.dependency_kind==0x202||
    (enemy->entry.request.object_kind==0x202&&enemy->entry.request.dependency_kind==0x203))&&
    (enemy->entry.handle||enemy->entry.initialize.model.model.enemy_entry)&&!canonical_long){
  *frontier=0x129718;return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 /*439FE0[24F/20C-202]->23593C: argument0 uses PL00 class1/08.
  *The caught actor retains the originalC5C C1 until4C initialization. */
 const int em4f_grab = argument == 0 && enemy && enemy->entry.b.work == s->b.work &&
                       enemy->entry.b.init == s->b.init && enemy->stage == 13 && enemy->entry.published &&
                       (gh_r805_em4f_attack_binding(&enemy->motion.motion.b) ||
                        gh_r702_md2_binding(&enemy->motion.motion.b)) &&
                       u32(enemy->entry.object.view.bytes + 0x2f4) == 0x4c00u &&
                       gh_actor_motion_matches_enemy_call(&enemy->entry, &enemy->motion.motion, 0, 1, 0) &&
                       enemy->motion.motion.blend_frames == 10 &&
                       enemy->motion.motion.motion.offset == u32(enemy->entry.resource.bytes + 0xc5c) &&
                       (enemy->motion.motion.sequence_offset == u32(enemy->entry.resource.bytes + 0xc60) ||
                        enemy->motion.motion.sequence_offset == u32(enemy->entry.resource.bytes + 0xc64));
 const int em0a_grab = em4f_grab || r102_gate_em0a_grab_attacker(s, enemy) ||
                       r103_grab_attacker(s, enemy, 0x20a) ||
                       (argument == 0 && enemy && enemy->entry.b.work == s->b.work &&
                        gh_enemy_entry_model_is_md2_grab_lender(&enemy->entry.initialize.model.model) &&
                        u32(enemy->entry.object.view.bytes + 0x2f4) == 0x4c00);
 const int em42_grab = argument == 20 && enemy && enemy->entry.b.work == s->b.work &&
                       s->b.work->room == 0x607 && enemy->entry.request.object_kind == 0x242 &&
                       gh_enemy_stage6_is_cem00_entry(&enemy->entry.request, s->b.work->room) &&
                       gh_enemy_entry_model_has_registered_resource(&enemy->entry.initialize.model.model) &&
                       enemy->entry.object.view.bytes && enemy->entry.object.view.size >= 0x1944 &&
                       u32(enemy->entry.object.view.bytes + 0x2f4) == 0x5b00 &&
                       (u32(enemy->entry.object.view.bytes + 0x564) == 0x242 ||
                        u32(enemy->entry.object.view.bytes + 0x564) == 0x243) &&
                       enemy->entry.resource.file_extent_known &&
                       enemy->entry.resource.file_extent >= 0x36d0 &&
                       gh_actor_motion_matches_enemy_call(&enemy->entry, &enemy->motion.motion, 0, 1, 0) &&
                       enemy->motion.motion.blend_frames == 10 &&
                       enemy->motion.motion.motion.offset == u32(enemy->entry.resource.bytes + 0x36c4) &&
                       (enemy->motion.motion.sequence_offset == u32(enemy->entry.resource.bytes + 0x36c8) ||
                        enemy->motion.motion.sequence_offset == u32(enemy->entry.resource.bytes + 0x36cc));
 const int em56_grab =
     argument == 19 && enemy && enemy->entry.b.work == s->b.work && enemy->entry.b.init == s->b.init &&
     enemy->entry.published && gh_r406_ranged_binding(&enemy->motion.motion.b) &&
     enemy->entry.object.view.bytes &&
     (u32(enemy->entry.object.view.bytes + 0x2f4) & 0xffffffu) == 0x5a00u &&
     enemy->motion.motion.complete && enemy->motion.motion.sequence_valid &&
     enemy->entry.resource.file_extent >= 0x2be4 &&
     enemy->motion.motion.motion.offset == u32(enemy->entry.resource.bytes + 0x2bd8) &&
     (enemy->motion.motion.sequence_offset == u32(enemy->entry.resource.bytes + 0x2bdc) ||
      enemy->motion.motion.sequence_offset == u32(enemy->entry.resource.bytes + 0x2be0)) &&
     enemy->entry.object.view.bytes[0x2f7] <= 1;
 const int em25_far=r702_far_grab_lender(s,enemy,argument);
 const int em26_grab=r701_em26_pair_catch(s,enemy,argument);
 const int em79_grab=r804_grab_lender(s,enemy,argument);
 const int shield=argument==15&&gh_r203_shield_catch(enemy)&&
     enemy->entry.b.init==s->b.init&&enemy->entry.b.work==s->b.work;
 const int charge=argument==10&&r203_charge_grab(s,enemy);
 const int r202=enemy&&enemy->entry.b.work==s->b.work&&gh_actor_motion_r202_paired_lender(&enemy->entry.initialize.model.model)&&gh_actor_motion_bound_r202_grab(&enemy->motion.motion);
 const int r104=enemy&&gh_enemy203_is_r104_entry(&enemy->entry.request,s->b.work->room);
 if(!p||s->title_player.view.size<0x1660||
    (s->b.work->room!=0x100&&!em27&&!r102_em00&&!east_em00&&!west_em00&&!owned_short&&!owned_escape&&!long_grab&&!arena&&!arena_em03&&
     !em0a_grab&&!boss_em14&&!boss_em15&&!r104&&!r202&&!em42_grab&&!em56_grab&&!em79_grab&&!em25_far&&!charge&&!shield&&!em26_grab)||
    !enemy||enemy->entry.b.init!=s->b.init||!enemy->entry.published||
    (s->b.work->room==0x100&&enemy->entry.request.entry_number==31&&!west_stamp31)){
  *frontier=0x129718;
  return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 const uint8_t*attacker=enemy->entry.object.view.bytes;
 if(!attacker||enemy->entry.object.view.size<0x642||attacker[0x641]){
  *frontier=0x129718;
  return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 unsigned selector;
 const uint32_t dependency=u32(attacker+0x564);
 if(argument==0&&(dependency==0x20a||em4f_grab)&&enemy->entry.object.view.size>0x1650&&
    (em0a_grab||(!attacker[0x640]&&attacker[0x1650]==3))&&
    !attacker[0x2f4]&&attacker[0x2f5]==0x4c)selector=8;
 /* 41CE10[15] ->1297E8 writes PL00 class1/14, then uses the same
  *126770 abort/cooldown/manager minimum and native attacker handle. */
 else if(shield)selector=0x14;
 /*Original41CE10[4] is129788: class1/0C, not the EM0A9 receiver. */
 else if(em26_grab)selector=0xc;
 /* 41CE10[12,14] ->1297C4,1297DC. */
 else if(em79_grab)selector=argument==14?0x13:0x11;
 else if(em25_far)selector=0x16;
 /*41CE10[19] ->129818: PL00 state01/18;235938 copies variant. */
 else if(em56_grab)selector=0x18;
 /* 41CE10[20] ->129824 writes state01/19. */
 else if(em42_grab)selector=0x19;
 /* 41CE10[10] -> 12983C, PL00 state 01/1B. */
 else if(charge)selector=0x1b;
 /* EM03's original 235968 passes argument 1 and selects player state 01/09. */
 else if(argument==1&&((r104&&dependency==0x250)||(r202&&dependency==0x251))&&!attacker[0x2f4]&&attacker[0x2f5]==0x4c&&
         !attacker[0x2f6]&&!attacker[0x2f7])selector=9;
 else if(argument==7&&boss_em15&&!attacker[0x2f4]&&attacker[0x2f5]==0x52&&
         !attacker[0x2f6]&&!attacker[0x2f7])selector=0xf;
 else if(argument==2&&(owned_short||(dependency==0x200&&attacker[0x640]==20)||r102_em00||em27||arena||
         (west_stamp31&&u32(attacker+0x2f4)==0x4d00)||
         ((east_em00||west_em00)&&!attacker[0x2f4]))&&attacker[0x2f5]==0x4d)selector=0xa;
 else if(argument==3&&((dependency==0x203&&attacker[0x640]==19)||
         ((long_grab||arena_em03||r100_wave_em02_grab_attacker(s,enemy))&&!attacker[0x2f4])||
         (boss_em14&&!attacker[0x2f4]&&!attacker[0x2f6]&&!attacker[0x2f7]))&&
         attacker[0x2f5]==0x4e)selector=0xb;
 else if(argument==0x1d&&
         (owned_escape||(!canonical_short&&((dependency==0x200&&(arena||attacker[0x640]==20||
           (west_stamp31&&u32(attacker+0x2f4)==0x01001d01u&&
            (int16_t)(u32(attacker+0x568)&0xffffu)<1&&(u32(attacker+0x3ac)&0x10u))||
           ((r102_em00||east_em00||west_em00)&&attacker[0x2f7]==1)))||
          (em27_escape&&attacker[0x2f7]==1))))&&
         attacker[0x2f4]==1&&attacker[0x2f5]==0x1d&&
         ((p[0x2f4]==1&&p[0x2f5]==0xa)||
          (s->soft_player_abort.active&&p[0x2f4]==0&&p[0x2f5]==0x39)))selector=0x39;
 else{
  *frontier=0x129718;
  return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 if(em27&&s->b.voices){
  const gh_voice_status voice=gh_se_voice_bind_external_adx(s->b.voices,s->b.assets->dvd->disc,
      s->b.sound_control,s->b.boot_elf,s->b.boot_elf_bytes);
  if(voice){
   *frontier=gh_se_voice_frontier(s->b.voices);
   if(!*frontier)*frontier=0x2ca34c;
   return voice==GH_VOICE_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE;
  }
 }
 if((owned_escape||em27_escape)&&selector==0x39&&!gh_enemy_ems_begin_em27_escape(s->enemies,enemy->entry.handle,
      &enemy->entry.object.view,&s->title_player.view)){
  *frontier=0x129718;
  return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 p[0x2f4]=argument==0x1d?0:1;p[0x2f5]=(uint8_t)selector;p[0x2f6]=p[0x2f7]=0;
 gh_soft_event_status status=room_soft_player_abort(s,frontier);
 if(status)return status==GH_SOFT_EVENT_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE;
 const uint32_t cooldown=0x40a00000;
 memcpy(p+0x54c,&cooldown,4);
 /* 126770 already cleared +1620, so the second SeStop sees handle zero. */
 uint8_t*manager=s->b.init->enemies;
 manager[0x53c]=2;
 const int32_t minimum=2;
 int32_t count;
 memcpy(&count,manager+0x514,4);
 if(count<minimum)memcpy(manager+0x514,&minimum,4);
 s->player_grab_attacker=enemy->entry.handle;
 s->player_grab_escape_stamp=selector==0x39?attacker[0x640]:0xff;
 return GH_ACTOR_MOTION_OK;
}

static gh_player_frame_status devil_player_abort_00126770(void *context,gh_game_title_player *player,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(player!=&s->title_player)return GH_PLAYER_FRAME_ARGUMENT;
 const gh_soft_event_status status=room_soft_player_abort(s,frontier);
 return !status?GH_PLAYER_FRAME_OK:status==GH_SOFT_EVENT_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE;
}

static gh_player_frame_status devil_player_stop_002cbba0(void *context,uint32_t handle,uint32_t *frontier)
{
 if(!handle){*frontier=0;return GH_PLAYER_FRAME_OK;}
 const gh_player_abort_status status=stop_player_abort_voice(context,handle,frontier);
 return !status?GH_PLAYER_FRAME_OK:status==GH_PLAYER_ABORT_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE;
}

static gh_actor_motion_status west_devil_player_grab_00129718(void *context,const gh_enemy_entry *entry,
 unsigned argument,uint32_t *frontier)
{
 gh_game_services *s=context;gh_enemy_ems_live live={0};
 if(!s||!entry||!frontier)return GH_ACTOR_MOTION_ARGUMENT;
 *frontier=0x129718;
 if(argument!=5||!gh_enemy_entry_devil_hold_source(entry)||entry->b.work!=s->b.work||entry->b.init!=s->b.init||
    !entry->published||!entry->handle||gh_enemy_ems_live_at(s->enemies,entry->handle,&live)||
    !live.devil||live.physical_row!=64||live.enemy202||live.devil_entry!=entry||
    live.actor!=&entry->object||live.init!=s->b.init||!live.model||
    live.model->root.bytes!=entry->object.view.bytes)
  return GH_ACTOR_MOTION_UNSUPPORTED;
 const gh_player_devil_grab_bindings b={.player=&s->title_player,.init=s->b.init,.work=s->b.work,
  .enemies=s->enemies,.attacker=entry,.abort_00126770=devil_player_abort_00126770,
  .se_stop_002cbba0=devil_player_stop_002cbba0,.context=s};
 const gh_player_frame_status status=gh_game_player_devil_grab_00129718(&s->devil_player_grab,&b,argument,frontier);
 if(status)return status==GH_PLAYER_FRAME_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE;
 if(s->devil_player_grab.stage!=6||s->devil_player_grab.attacker_handle!=entry->handle)
  return GH_ACTOR_MOTION_UNSUPPORTED;
 s->player_grab_attacker=s->devil_player_grab.attacker_handle;
 s->player_grab_escape_stamp=0xff;
 return GH_ACTOR_MOTION_OK;
}

static gh_player_frame_status player_damage_abort(void *context,const gh_player_frame_bindings *bindings,
    uint32_t *frontier)
{
 gh_game_services *s=context;
 if(bindings->player!=&s->title_player)return GH_PLAYER_FRAME_ARGUMENT;
 gh_soft_event_status status=room_soft_player_abort(s,frontier);
 return !status?GH_PLAYER_FRAME_OK:status==GH_SOFT_EVENT_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE;
}

static gh_player_frame_status player_roulette_projectile_0012bc00(void *context,
 const gh_title_player_view *player,uint32_t *frontier)
{
 gh_game_services *s=context;
 *frontier=0x12bc00;
 if(player!=&s->title_player.view||!player->bytes)return GH_PLAYER_FRAME_ARGUMENT;
 unsigned rank;
 if(gh_core_save_game_level_001fa010(s->b.save,s->b.boot_elf,s->b.boot_elf_bytes,&rank)){
  *frontier=0x1fa010;
  return GH_PLAYER_FRAME_UNSUPPORTED;
 }
 float matrix[16],origin[4],yaw,sine,cosine;
 const float local[3]={0,1.3f,0};
 memcpy(matrix,player->bytes+0x80,sizeof matrix);
 memcpy(&yaw,player->bytes+0x104,4);
 if(gh_scene_at_apply_world_001508d8(matrix,local,origin)){
  *frontier=0x30a2b0;
  return GH_PLAYER_FRAME_UNSUPPORTED;
 }
 if(gh_sdk_rotation_sincos_reference_0030a5d0(yaw,&sine,&cosine,
      GH_STATIC_BINARY32_REFERENCE,frontier))return GH_PLAYER_FRAME_UNSUPPORTED;
 const float velocity[3]={sine*1.5f,0,cosine*1.5f};
 gh_om_runtime_create *create=&s->roulette_projectile_create;
 gh_om_object *object=NULL;
 gh_scene_placement_status status=gh_om_factory_create_0030fa98(&s->om_factory,create,0x3be,0xffff,&object);
 if(!status&&object)status=gh_om_factory_initialize_runtime_3be(&s->om_factory,object);
 if(status){
  *frontier=s->om_factory.frontier?s->om_factory.frontier:0x30fa98;
  return GH_PLAYER_FRAME_UNSUPPORTED;
 }
 if(object){
  gh_om3be_state *state=(gh_om3be_state *)object->initialization;
  status=gh_om3be_launch_roulette_001bb548(state,player,origin,velocity,rank);
  if(status){
   *frontier=state->common.frontier?state->common.frontier:0x1bb548;
   return GH_PLAYER_FRAME_UNSUPPORTED;
  }
 }
 memset(create,0,sizeof(*create));
 *frontier=0;
 return GH_PLAYER_FRAME_OK;
}

static gh_player_frame_status player_roulette_time_scale(void *context,uint32_t factor,uint32_t *frontier)
{
 gh_game_services *s=context;
 *frontier=0x292f38;
 gh_effects_frame_globals *globals=s->b.effects_globals;
 gh_sound_control *sound=s->b.sound_control;
 if(!globals||!s->b.init||!sound||!sound->initialized)return GH_PLAYER_FRAME_ARGUMENT;
 if(factor!=0x3cf5c28fu&&factor!=0x3dcccccdu)return GH_PLAYER_FRAME_UNSUPPORTED;
 if(gh_effects_frame_set_speed_00292f38(globals,s->b.init,
     &globals->canonical_ratio_754c48,factor))
  return GH_PLAYER_FRAME_UNSUPPORTED;
 if(factor==0x3cf5c28fu){
  sound->flags_b0|=0x400000u;
  sound->flags_ac|=0x400000u;
 }
 *frontier=0;
 return GH_PLAYER_FRAME_OK;
}

static const gh_title_player_view *player_roulette_target_owner(void *context,uint32_t handle)
{
 gh_game_services *s=context;
 gh_enemy_ems_live live;
 const unsigned room=s->b.work->room;
 if((room!=0x100&&room!=0x103&&room!=0x104&&room!=0x200)||gh_enemy_ems_live_at(s->enemies,handle,&live)||
    !live.actor)return NULL;
 if(room==0x103)return gh_roulette_r103_owner(&live,s->b.work,s->b.init,handle);
 if(room==0x100)return live.model&&(live.enemy202||live.devil)?&live.actor->view:NULL;
 if(!live.enemy202)return NULL;
 const gh_enemy_request *request=&live.enemy202->entry.request;
 if(room==0x104&&!gh_enemy203_is_r104_entry(request,room))return NULL;
 if(room==0x200&&!gh_enemy201_is_r200_entry(request,room))return NULL;
 return &live.actor->view;
}

static gh_player_frame_status player_frame_effect_create(void*p,const gh_player_frame_effect_request*r,uint32_t*f){
 gh_game_services*s=p;if(!r||!r->actor||!f)return GH_PLAYER_FRAME_ARGUMENT;*f=0;
 const gh_actor_model *model=&s->player_model;
 if(r->actor->bytes!=s->title_player.view.bytes){
  const gh_player_tail_target_slot *slot=&s->player_target_644;
  gh_enemy_ems_live live;
  const uint8_t *player=s->title_player.view.bytes;
  const int room_target=(s->b.work->room==0x100||s->b.work->room==0x103||s->b.work->room==0x104||s->b.work->room==0x200)&&
      player_roulette_target_owner(s,slot->expected_guest_token)==r->actor;
  if(!room_target||player[0x2f4]||player[0x2f5]!=0x2b||
     slot->view!=r->actor||!slot->expected_guest_token||r->parameter_bits||r->kind!=0x61||
     r->mode!=6||r->selector!=-1||r->sequence_scale||
     gh_enemy_ems_live_at(s->enemies,slot->expected_guest_token,&live)||
     !live.actor||!live.model||live.model->root.bytes!=r->actor->bytes){
   *f=0x306528;return GH_PLAYER_FRAME_UNSUPPORTED;
  }
  model=live.model;
 }
 /*11FFE0's actual virtual part4 position is a detached CORE58:10.
  * Resolve the native part; never encode a host pointer in argument3. */
 if (r->argument3 == 4 && r->actor == &s->title_player.view && r->parameter_bits == 0x58 &&
     r->kind == 0x10 && r->mode == UINT32_MAX && r->selector == -1 && !r->sequence_scale &&
     r->actor->bytes[0x2f4] == 1 && r->actor->bytes[0x2f5] == 0x18 && r->actor->bytes[0x2f6] == 1) {
   gh_enemy_ems_live source = {0};
   if (!s->player_grab_attacker || gh_enemy_ems_live_at(s->enemies, s->player_grab_attacker, &source) ||
       !source.enemy202 || source.enemy202->entry.b.init != s->b.init ||
       source.enemy202->entry.b.work != s->b.work ||
       !gh_r406_ranged_binding(&source.enemy202->motion.motion.b) ||
       !(u32(source.actor->view.bytes + 0x3ac) & 3u)) {
     *f = 0x306838;
     return GH_PLAYER_FRAME_UNSUPPORTED;
   }
   const gh_actor_part *part = NULL;
   if (gh_actor_model_part_at(model, 4, &part) || !part || !part->alias_f0) {
     *f = 0x306838;
     return GH_PLAYER_FRAME_UNSUPPORTED;
   }
   uint32_t position[3];
   memcpy(position, part->alias_f0, 12);
   gh_effect_create_call *c = &s->player_effect_create;
   gh_effect_status status;
   if (!c->active || c->complete) {
     status = gh_effect_create_enemy_impact_begin_00306838(c, position);
     if (status) {
       *f = 0x306838;
       return GH_PLAYER_FRAME_ARGUMENT;
     }
   } else if (c->request.bank != 0x58 || c->request.index != 0x10 || !c->configuration_positioned ||
              memcmp(c->configuration_positioned_position, position, 12)) {
     *f = 0x306838;
     return GH_PLAYER_FRAME_BUSY;
   }
   const gh_effect_create_bindings binding = {
       .storage = player_effect_storage(s),
       .work = s->b.work,
       .random = &s->b.init->random,
       .atan_coeff = s->b.camera_envelope ? s->b.camera_envelope->atan_coeff : NULL};
   status = gh_game_effect_create_00306528(c, &binding);
   *f = c->frontier;
   if (status)
     return status == GH_EFFECT_UNSUPPORTED ? GH_PLAYER_FRAME_UNSUPPORTED : GH_PLAYER_FRAME_CALLEE;
   return c->complete ? GH_PLAYER_FRAME_OK : GH_PLAYER_FRAME_ARGUMENT;
 }
 /*12044C: three original jitter draws were retained in the active
  *player frame before this detached CORE0:40 particle allocation. */
 if (r->argument3 == 0x40 && r->actor == &s->title_player.view && !r->parameter_bits && r->kind == 0x40 &&
     r->mode == UINT32_MAX && r->selector == -1 && !r->sequence_scale && s->player_frame.bound &&
     s->player_frame.state_entry == 0x11fd10 && r->actor->bytes[0x2f4] == 1 &&
     r->actor->bytes[0x2f5] == 0x18 && r->actor->bytes[0x2f6] == 3 && (u32(r->actor->bytes + 0x3ac) & 3u)) {
   gh_enemy_ems_live source = {0};
   if (!s->player_grab_attacker || gh_enemy_ems_live_at(s->enemies, s->player_grab_attacker, &source) ||
       !source.enemy202 || source.enemy202->entry.b.init != s->b.init ||
       source.enemy202->entry.b.work != s->b.work ||
       !gh_r406_ranged_binding(&source.enemy202->motion.motion.b)) {
     *f = 0x306838;
     return GH_PLAYER_FRAME_UNSUPPORTED;
   }
   const uint32_t *position = s->player_frame.damage_position;
   gh_effect_create_call *c = &s->player_effect_create;
   gh_effect_status status;
   if (!c->active || c->complete) {
     status = gh_effect_create_enemy_boosted_impact_begin_00306838(c, position);
     if (status) {
       *f = 0x306838;
       return GH_PLAYER_FRAME_ARGUMENT;
     }
   } else if (c->request.bank || c->request.index != 0x40 || !c->configuration_positioned ||
              memcmp(c->configuration_positioned_position, position, 12)) {
     *f = 0x306838;
     return GH_PLAYER_FRAME_BUSY;
   }
   const gh_effect_create_bindings binding = {
       .storage = player_effect_storage(s),
       .work = s->b.work,
       .random = &s->b.init->random,
       .atan_coeff = s->b.camera_envelope ? s->b.camera_envelope->atan_coeff : NULL};
   status = gh_game_effect_create_00306528(c, &binding);
   *f = c->frontier;
   if (status)
     return status == GH_EFFECT_UNSUPPORTED ? GH_PLAYER_FRAME_UNSUPPORTED : GH_PLAYER_FRAME_CALLEE;
   return c->complete ? GH_PLAYER_FRAME_OK : GH_PLAYER_FRAME_ARGUMENT;
 }
 if(r->argument3){*f=0x306528;return GH_PLAYER_FRAME_UNSUPPORTED;}
 int32_t mode;memcpy(&mode,&r->mode,4);
 gh_effect_create_request request={.bank=r->parameter_bits,.index=(uint32_t)r->kind,.actor=r->actor,.mode=mode,.selector=r->selector};
 gh_effect_create_call*c=&s->player_effect_create;gh_effect_status e;
 const int devil_hold=r->actor==&s->title_player.view&&
   !request.bank&&request.index==0x38&&!request.mode&&request.selector==-1&&
   u32(r->actor->bytes+0x2f4)==0x00010d01u;
 const int radial=r->actor==&s->title_player.view&&!request.bank&&request.index==0x24&&!request.mode;
 const int shield_hold=!request.bank&&request.index==0x45&&!request.mode&&r->actor==&s->title_player.view&&gh_r203_shield_hold_bound(model->motion_owner);
 const int r203_hold=request.bank==0x63&&request.index==0x3c&&request.mode==-1&&r->actor==&s->title_player.view&&gh_actor_motion_bound_r203_hold(model->motion_owner);
 const int r202_hold=request.bank==0xa8&&request.index==0x19&&request.mode==-1&&
    r->actor==&s->title_player.view&&gh_actor_motion_bound_r202_pair(model->motion_owner);
 const int paired_hold = ((!request.bank&&(request.index==0x59||request.index==0x5a))||
    (request.bank==0xd0&&(request.index==0x46||request.index==6||request.index==0x78||request.index==0x79))||
    (request.bank==0x72&&request.index==1)) && !request.mode &&
                       r->actor == &s->title_player.view;
 if (!c->active || c->complete) {
   e = paired_hold ? gh_effect_create_paired_hold_0014fb48(c, &request, r->sequence_scale, model)
       : r202_hold   ? gh_effect_create_r202_hold_0014fb48(c, &request, r->sequence_scale, model)
       : r203_hold   ? gh_effect_create_r203_hold_0014fb48(c, &request, r->sequence_scale, model)
       : shield_hold ? gh_effect_create_r203_shield_0014fb48(c, &request, r->sequence_scale, model)
       : r->sequence_scale
           ? ((devil_hold || radial)
                  ? gh_effect_create_actor_sequence_in_room_0014fb48(c, &request, r->sequence_scale,
                                                                     s->b.work)
                  : gh_effect_create_actor_sequence_0014fb48(c, &request, r->sequence_scale))
           : gh_effect_create_begin(c, &request);
   if (e) {
     *f = 0x306528;
     return e == GH_EFFECT_UNSUPPORTED ? GH_PLAYER_FRAME_UNSUPPORTED : GH_PLAYER_FRAME_ARGUMENT;
   }
 } else if (c->request.bank != request.bank || c->request.index != request.index ||
            c->request.actor != request.actor || c->request.mode != request.mode ||
            c->request.selector != request.selector || c->configuration_nested_scale != r->sequence_scale)
   return GH_PLAYER_FRAME_BUSY;
 gh_effect_create_bindings b={.storage=player_effect_storage(s),.work=s->b.work,
   .random=&s->b.init->random,.model=model};
 e=gh_game_effect_create_00306528(c,&b);*f=c->frontier;
 if(e)return e==GH_EFFECT_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE;
 /* The original caller ignores the bool, including genuine pool-full return0. */
 return c->complete?GH_PLAYER_FRAME_OK:GH_PLAYER_FRAME_ARGUMENT;
}
static gh_player_door_status player_door_publish(void*p,const gh_player_door_action*r,uint32_t*f){
 gh_game_services*s=p;if(!r||!f||!r->player||r->player->bytes!=s->title_player.view.bytes)return GH_PLAYER_DOOR_ARGUMENT;
 if(r->argument){*f=0x1f7858;return GH_PLAYER_DOOR_UNSUPPORTED;}
 gh_action_set_request request={.priority=r->priority,.life=r->life,.unknown20=r->unknown20,.callback_id=r->callback_entry,.argument=NULL,.kind=r->kind};
 int emitted;unsigned index;gh_action_set_status e=gh_action_button_set_001f7858(&s->action_buttons,&request,&emitted,&index,f);
 /* Original voidSet genuinely does nothing when all8 entries are occupied. */
 return !e?GH_PLAYER_DOOR_OK:e==GH_ACTION_SET_UNSUPPORTED?GH_PLAYER_DOOR_UNSUPPORTED:GH_PLAYER_DOOR_CALLEE;
}
static gh_player_frame_status player_frame_door_probe(void*p,const gh_title_player_view*v,uint32_t*f){
 gh_game_services*s=p;if(!v||!f||v->bytes!=s->title_player.view.bytes||v->size!=s->title_player.view.size)return GH_PLAYER_FRAME_ARGUMENT;
 if(!s->player_door.active||s->player_door.complete){
  if(gh_game_room_pack_bundle(&s->room_pack,&s->player_door_room)){*f=0x31ccf0;return GH_PLAYER_FRAME_CALLEE;}
  s->player_door_bindings=(gh_player_door_bindings){.player=&s->title_player.view,.current_player=&s->title_player.view,.init=s->b.init,
   .scene_at=&s->scene_at,.room=&s->player_door_room,.work=s->b.work,.actors=&s->scene_tables,.numeric_policy=GH_CAMERA_NATIVE_BINARY32_REFERENCE,
   .publish=player_door_publish,.context=s};
  if(gh_player_door_probe_begin(&s->player_door)){*f=0x2dc920;return GH_PLAYER_FRAME_ARGUMENT;}
 }
 gh_player_door_status e=gh_player_door_probe_002dc920_002dcad8(&s->player_door,&s->player_door_bindings);*f=s->player_door.frontier;
 if(e)return e==GH_PLAYER_DOOR_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:e==GH_PLAYER_DOOR_NUMERIC?GH_PLAYER_FRAME_NUMERIC:GH_PLAYER_FRAME_CALLEE;
 return s->player_door.complete?GH_PLAYER_FRAME_OK:GH_PLAYER_FRAME_ARGUMENT;
}
typedef struct {
 gh_game_services *services;
 const gh_game_actor_render_provider *provider;
 gh_shadow_call *call;
} gh_services_event_move_shadow;

static gh_game_event_status event_move_shadow(void *context,gh_event_actor_factory *actor,uint32_t *frontier){
 gh_services_event_move_shadow *move=context;
 gh_game_services *s=move->services;
 const gh_game_actor_render_provider *provider=move->provider;
 gh_shadow_bindings b={.model=&actor->model,.shadow=&actor->shadow,.work=s->b.work,
  .camera=provider->camera?provider->camera:&s->camera,.world_light=&s->world_light,.actors=&s->scene_tables,
  .up_owner=s->b.camera_follow,.pivot_owner=s->b.player_shared_vector,.templates=provider->shadow_templates,
  .emit=provider->shadow_emit,.emit_context=provider->shadow_context,.policy=GH_STATIC_BINARY32_REFERENCE};
 gh_actor_model_status status=gh_actor_shadow_draw_0014efa8(move->call,&b,frontier);
 if(status&&!*frontier)*frontier=0x14efa8;
 return !status?GH_EVENT_OK:status==GH_ACTOR_MODEL_UNSUPPORTED?GH_EVENT_UNSUPPORTED:GH_EVENT_CALLEE;
}

static gh_game_event_status event_move_tail(void *context,gh_event_actor_factory *actor,
 uint32_t entry,uint32_t *frontier){
 gh_game_services *s=context;
 *frontier=entry;
 if(entry==0x2df860){
  size_t index=actor->actor_index;
  if(index>=sizeof(s->event_actor_move)/sizeof(*s->event_actor_move))return GH_EVENT_ARGUMENT;
  gh_cloth_step_bindings bindings={.templates=s->b.cloth_templates,.globals=s->b.cloth_globals,
   .random=&s->b.init->random,.actors=&s->scene_tables,
   .matrix_policy=GH_STATIC_BINARY32_REFERENCE,.random_policy=GH_FRAME_CHOP_REFERENCE};
  return gh_game_event_pendulum_002df860(&s->event_actor_move[index].pendulum,actor,
   s->event_actor_extra,&bindings,s->b.player_shared_vector,frontier);
 }
 if(entry!=0x2b6a40&&entry!=0x2b79e0)return GH_EVENT_UNSUPPORTED;
 if(!s->event_actor_extra||!s->event_actor_extra->bindings.creation)return GH_EVENT_ARGUMENT;
 gh_event_components *components=s->event_actor_extra->bindings.creation->bindings.components;
 if(entry==0x2b79e0)return gh_event_actor_ring_002b79e0(actor,components,frontier);
 return gh_event_actor_bust_002b6a40(actor,components,frontier);
}

static gh_object_step_status om_break_effect(void *context,const gh_actor_model *model,
 const uint32_t position[3],uint32_t yaw_bits,uint32_t *frontier) {
 gh_game_services *s=context;
 gh_effect_create_call *call=&s->om_break_effect;
 *frontier=0x306528;
 if(!s->b.camera_envelope)return GH_OBJSTEP_UNSUPPORTED;
 if(!call->active||call->complete) {
  uint16_t kind;
  const gh_om_object *registered_item=NULL;
  const gh_om_object *placed_item=gh_om_registered_model_owner(model,NULL);
  memcpy(&kind,model->root.bytes+0x2fe,sizeof(kind));
  gh_effect_status opened;
  if(s->b.work->room&&s->b.work->room==gh_om_door_break_room(&model->root)){
   const gh_effect_create_request door={.bank=0,.index=0x1a,.actor=&model->root,.mode=-1,.selector=-1};
   opened=gh_effect_create_begin(call,&door);
  }else if(kind==0x3bd&&s->b.work->room==0x200&&model->root.original_vtable214==0x428c20){
   if(model->root.bytes[0x2f5]==2)
    opened=gh_effect_create_catapult_impact_00306838(call,position);
   else{
    const gh_effect_create_request catapult={.bank=0,.index=0x13,
        .actor=&model->root,.mode=0,.selector=-1};
    opened=gh_effect_create_begin(call,&catapult);
   }
  }else if(gh_om_is_grave_fragment(kind)){
   if(gh_om_fragment_break_factory(model)!=&s->om_factory){*frontier=0x306838;return GH_OBJSTEP_UNSUPPORTED;}
   opened=gh_effect_create_om_grave_break_begin(call,model,position);
  }else if(gh_om_is_core7_fragment(kind)){
   /* VT+B0 uses the registered prop's +5EC positional CORE effect. */
   if(gh_om_fragment_break_factory(model)!=&s->om_factory||u32(model->root.bytes+0x5ec)!=7){
    *frontier=0x306838;return GH_OBJSTEP_UNSUPPORTED;
   }
   opened=gh_effect_create_om30a_break_begin_0018c580(call,position);
  }else if(kind==0x30a||kind==0x304||kind==0x33f||
      (kind==0x325&&gh_om325_break_factory(model)==&s->om_factory)||
      (kind==0x309&&gh_om309_break_factory(model)==&s->om_factory))opened=gh_effect_create_om30a_break_begin_0018c580(call,position);
  else if((placed_item&&model->work==s->b.work&&
      gh_om_placed_item_class(placed_item,s->b.work->room))||
      kind==0x363||(placed_item&&model->work==s->b.work&&gh_om_placed_ground_sparkle(model,position,yaw_bits))||(s->b.work->room==0x101&&kind==0x3c3)||
      ((gh_om_roulette_orbs(kind)||kind==0x3c1||kind==0x3c2||kind==0x3c3)&&gh_om_runtime_pickup_supported(s->b.work->room,kind)&&
       gh_om_factory_runtime_item_owner(&s->om_factory,&model->root,kind,&registered_item)&&
       &registered_item->initialization->model==model)||kind==0x3c4||kind==0x3c8||kind==0x3d0||kind==0x3d1||kind==0x3d2||kind==0x3df||
      (kind==0x3d8&&gh_om_runtime_pickup_supported(s->b.work->room,kind))||(kind>=0x3d3&&kind<=0x3d7))
   opened=gh_effect_create_om_sparkle_begin_00306838(call,position);
  else if(kind==0x305)opened=gh_effect_create_om305_break_begin_001c2ce0(call,position);
  else if(kind==0x346&&s->b.work->room==0x100&&model->root.original_vtable214==0x426e78&&
          model->root.size>=0xda0){
   if(u32(model->root.bytes+0x5b0)&2u)
    opened=gh_effect_create_om307_break_begin_00306838(call,u32(model->root.bytes+0x5ec));
   else opened=gh_effect_create_om346_break_begin_00306838(call,position);
  }
  else if(((kind==0x30b||kind==0x30c)&&gh_om_r101_cylinder_break_factory(model,NULL)==&s->om_factory)||
          (kind==0x301&&gh_om301_r702_break_factory(model)==&s->om_factory))
   opened=gh_effect_create_r101_cylinder_break(call,model,position);
  else if((kind==0x332&&s->b.work->room==0x104)&&
          model->root.original_vtable214==0x425c78)
   opened=gh_effect_create_om331_break_begin_0019ca58(call,position);
  else if(s->b.work->room==0x100&&gh_om_plank_identity(kind,model->root.original_vtable214,model->root.size)&&
          u32(model->root.bytes+0x214)==model->root.original_vtable214&&
          u32(model->root.bytes+0x2f4)==2&&u32(model->root.bytes+0x5f0)==1)
   opened=gh_effect_create_om307_break_begin_00306838(call,u32(model->root.bytes+0x5ec));
  else if(kind==0x307&&s->b.work->room==0x100&&model->root.original_vtable214==0x423608&&
          model->root.size>=0xce0&&u32(model->root.bytes+0x5f0)==1)
   opened=gh_effect_create_om307_break_begin_00306838(call,u32(model->root.bytes+0x5ec));
  else if(kind==0x3be&&model->root.original_vtable214==0x4290c8&&
          model->root.size==0x630&&u32(model->root.bytes+0x610)==3)
   opened=gh_effect_create_devil_projectile_impact_00306838(call,position);
  else if(kind==0x3be&&model->root.original_vtable214==0x4290c8&&(s->b.work->room==0x104||gh_om3be_r202_em50_registered_owner(model,NULL))&&
          model->root.size==0x630&&!u32(model->root.bytes+0x610))
   opened=gh_effect_create_em03_projectile_impact_00306838(call,position);
  else opened=gh_effect_create_om324_break_begin_001bfd28(call,position,yaw_bits);
  if(opened)
   return GH_OBJSTEP_CALLEE;
  s->om_break_effect_owner=model;
 } else if(s->om_break_effect_owner!=model) return GH_OBJSTEP_ARGUMENT;
 const gh_effect_create_bindings bindings={.storage=player_effect_storage(s),
  .work=s->b.work,.random=&s->b.init->random,.atan_coeff=s->b.camera_envelope->atan_coeff,.model=model};
 gh_effect_status status=gh_game_effect_create_00306528(call,&bindings);
 if(call->frontier)*frontier=call->frontier;
 if(status)return status==GH_EFFECT_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE;
 if(!call->complete)return GH_OBJSTEP_CALLEE;
 s->om_break_effect_owner=NULL;
 *frontier=0;
 return GH_OBJSTEP_OK;
}

/* Same native effect factory for explicit registered-object SetEffect calls.
 * OM caller proves live factory model and retains the call across retries. */
/* The285C58 coroutine owns this positioned impact until creation returns.
 * Resolve the real heavy EMS entry; no ambient/ordinary effect admission. */
static int heavy_hit_effect_request(const gh_game_services *s, const gh_actor_model *m,
                                    const gh_effect_create_call *c)
{
  if (!s || !m || !c || !m->enemy_entry || !gh_enemy_entry_model_is_registered_heavy(m) ||
      !c->configuration_positioned || c->request.actor || c->request.bank != 0x58 ||
      c->request.index != 0x10 || c->request.mode != -1 || c->request.selector != -1 ||
      c->configuration_positioned_yaw)
    return 0;
  gh_enemy_ems_live live = {0};
  return !gh_enemy_ems_live_at(s->enemies, m->enemy_entry->handle, &live) && live.enemy2a2 &&
         live.other_move && live.model == m && m == &live.enemy2a2->prefix.model.model &&
         live.other_move->stage == GH_OTHER_HIT_EFFECT && c == &live.other_move->landing_effect;
}

static gh_object_step_status om_create_effect(void *context,gh_effect_create_call *call,
 const gh_actor_model *model,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!call||!model||!frontier||!s->b.camera_envelope||model->work!=s->b.work||
    !model->parts_ready||((!call->request.actor||call->request.actor->bytes!=model->root.bytes)&&
      !(call->configuration_positioned&&!call->request.actor&&!call->request.bank&&call->request.index==0x36&&
        call->request.mode==-1&&call->request.selector==-1&&!call->configuration_positioned_yaw&&
        gh_om3be_em0b_registered_owner(model,NULL))&&
      !gh_om3be_r801_hit_effect_request(model,call)&&
      !(call->configuration_positioned&&!call->request.actor&&!call->request.bank&&call->request.index==0xcb&&
        call->request.mode==-1&&call->request.selector==-1&&!call->configuration_positioned_yaw&&
        (gh_om410_r801_break_factory(model)==&s->om_factory ||
         gh_om42e_r703_break_factory(model)==&s->om_factory))&&
      !gh_om_r202_dagger_impact_request(model,call)&&!heavy_hit_effect_request(s,model,call)))
  return GH_OBJSTEP_ARGUMENT;
 const gh_effect_create_bindings bindings={.storage=player_effect_storage(s),.work=s->b.work,
     .random=&s->b.init->random,.model=model,.atan_coeff=s->b.camera_envelope->atan_coeff};
 const gh_effect_status status=gh_game_effect_create_00306528(call,&bindings);
 *frontier=call->frontier;
 if(status)return status==GH_EFFECT_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE;
 return call->complete?GH_OBJSTEP_OK:GH_OBJSTEP_CALLEE;
}

static gh_object_step_status om364_fuse_effect(void *context,gh_om364_state *state,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!state||!state->common.object||!s->b.camera_envelope)return GH_OBJSTEP_ARGUMENT;
 gh_effect_create_call *call=&state->effect;
 if(!call->active){
  const gh_effect_create_request request={.bank=0x58,.index=5,
      .actor=&state->common.object->view,.mode=7,.selector=-1};
  if(gh_effect_create_begin(call,&request))return GH_OBJSTEP_ARGUMENT;
 }
 const gh_effect_create_bindings bindings={.storage=player_effect_storage(s),.work=s->b.work,
     .random=&s->b.init->random,.model=&state->common.model,
     .atan_coeff=s->b.camera_envelope->atan_coeff};
 const gh_effect_status status=gh_game_effect_create_00306528(call,&bindings);
 *frontier=call->frontier;
 if(status)return status==GH_EFFECT_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE;
 return call->complete?GH_OBJSTEP_OK:GH_OBJSTEP_CALLEE;
}

static gh_object_step_status om364_blast_effect(void *context,gh_om364_state *state,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!state||!state->common.object||!s->b.camera_envelope||
    !state->common.object->view.alias_f0)return GH_OBJSTEP_ARGUMENT;
 gh_effect_create_call *call=&state->blast;
 if(!call->active){
  uint32_t position[3];
  memcpy(position,state->common.object->view.alias_f0,sizeof(position));
  if(gh_effect_create_om364_blast_begin_00306838(call,position))return GH_OBJSTEP_ARGUMENT;
 }
 const gh_effect_create_bindings bindings={.storage=player_effect_storage(s),.work=s->b.work,
     .random=&s->b.init->random,.model=&state->common.model,
     .atan_coeff=s->b.camera_envelope->atan_coeff};
 const gh_effect_status status=gh_game_effect_create_00306528(call,&bindings);
 *frontier=call->frontier;
 if(status)return status==GH_EFFECT_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE;
 return call->complete?GH_OBJSTEP_OK:GH_OBJSTEP_CALLEE;
}

static gh_object_step_status om364_stop_voice(void *context,uint32_t handle,uint32_t *frontier)
{
 gh_game_services *s=context;
 const gh_voice_status status=gh_se_voice_stop_actor_002cbba0(s->b.voices,handle);
 *frontier=status?0x2cbba0:0;
 return status?GH_OBJSTEP_CALLEE:GH_OBJSTEP_OK;
}

static gh_object_step_status om_origin_sound(void *context,int16_t bank,int16_t program,uint32_t *frontier)
{
 if(bank!=2){*frontier=0x2cb8a0;return GH_OBJSTEP_UNSUPPORTED;}
 gh_game_services*s=context;
 if(s&&s->b.work&&s->b.work->room==0x206&&(program==0x91||program==0x92)){
  const gh_actor_model*model=gh_om35e_origin_source(&s->om_factory,program);gh_sound_scene*scene=s->b.sound_scene;
  if(!model||!s->b.voices||!scene||scene->registry!=s->b.audio_registry||scene->control!=s->b.sound_control||
     !gh_audio_token_complete(scene->registry,scene->bank2)){*frontier=0x2cb8a0;return GH_OBJSTEP_UNSUPPORTED;}
  gh_voice_status e=gh_se_voice_bind_origin_seh(s->b.voices,scene->seh.bytes,scene->seh.size);uint32_t handle=0;
  if(!e)e=gh_se_voice_request_om35e_origin(s->b.voices,model,program,&handle);
  *frontier=e?gh_se_voice_frontier(s->b.voices):0;
  return !e?GH_OBJSTEP_OK:e==GH_VOICE_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE;
 }
 const gh_r100_script_status e=room_r100_program_se(context,program,frontier);
 return e==GH_R100_SCRIPT_OK?GH_OBJSTEP_OK:e==GH_R100_SCRIPT_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE;
}

static gh_actor_motion_status om_break_sound(void *context,const gh_motion_sound_request *request,
 uint32_t *handle,uint32_t *frontier) {
 gh_game_services *s=context;
 if(actor_sound_prepare(s,&s->om_sound,frontier))return GH_ACTOR_MOTION_CALLEE;
 if(!s->om_sound.bound){*frontier=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;}
 return gh_actor_attached_sound_motion(&s->om_sound,request,handle,frontier);
}

static gh_object_step_status om_stop_sound(void *context,uint32_t handle,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s->b.voices){*frontier=0x2cbba0;return GH_OBJSTEP_UNSUPPORTED;}
 const gh_voice_status status=gh_se_voice_stop_actor_002cbba0(s->b.voices,handle);
 *frontier=status?gh_se_voice_frontier(s->b.voices):0;
 return status?GH_OBJSTEP_CALLEE:GH_OBJSTEP_OK;
}

static gh_object_step_status om_catapult_impact_sound(void *context,const gh_title_player_view *actor,
 int16_t bank,int16_t program,uint32_t *frontier)
{
 gh_game_services *s=context;
 *frontier=0x2cb968;
 if(!s->b.voices||!s->b.sound_scene||s->b.work->room!=0x200||!actor||!actor->alias_f0||
    actor->size!=0x640||actor->original_vtable214!=0x428c20)
  return GH_OBJSTEP_UNSUPPORTED;
 float position[4]={0,0,0,1};
 memcpy(position,actor->alias_f0,12);
 const gh_se_attached_environment *environment=&s->b.sound_scene->ts_environment;
 uint32_t handle;
 const gh_voice_status status=gh_se_voice_request_r200_impact_002cb968(s->b.voices,
      bank,program,position,environment,&handle);
 if(status){
  *frontier=gh_se_voice_frontier(s->b.voices);
  return status==GH_VOICE_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE;
 }
 *frontier=0;
 return GH_OBJSTEP_OK;
}

static gh_object_step_status om_break_collision(void *context,uint64_t key,uint32_t *frontier) {
 gh_game_services *s=context;
 uint32_t changed;
 gh_scene_table_status status=gh_collision_scroll_set_key_enabled_001331b8(
     &s->scene_tables,&s->r100.collision,key,0,&changed);
 *frontier=status?0x1331b8:0;
 return status?GH_OBJSTEP_CALLEE:GH_OBJSTEP_OK;
}

/* 31BD88 clears each original 16-byte row's active byte. */
void gh_game_services_clear_player_vibration_0031bd88(gh_game_services *services)
{
 if(!services)return;
 for(unsigned row=0;row<32;row++)services->player_damage_vibration[row][0]=0;
}

#ifdef GH_NATIVE_STARTUP_QA
/* These are committed ownership changes. A failed retry must not publish
 * another pickup, release or return to normal OM dispatch. */
static void qa_player_prop(const gh_game_services *s,const char *event)
{
 const gh_om_object *o=s->player_prop.object;
 const uint8_t *p=o->view.bytes;
 fprintf(stderr,"QA_PLAYER_PROP {\"event\":\"%s\",\"tick\":%u,\"room\":%u,"
  "\"handle\":%u,\"kind\":%u,\"state\":%u,\"give\":%u,\"flags\":%u}\n",
  event,u32((const uint8_t*)s->b.work+0x210),s->b.work->room,s->player_prop.handle,
  (unsigned)o->source.type,u32(p+0x2f4),(unsigned)s->player_prop.give_created,u32(p+0x5b0));
}
#else
#define qa_player_prop(s,event) ((void)0)
#endif

/* 1C8AB0 owns its Give sphere and the unique Work5F4-held object borrow. */
static gh_player_frame_status player_interact_prop_001c8ab0(void *context,uint32_t handle,
 const gh_title_player_view *view,const gh_player_frame_bindings *b,size_t motion_row,
 size_t sequence_row,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!frontier)return GH_PLAYER_FRAME_ARGUMENT;
 *frontier=0x1c8ab0;
 if(!gh_om_carry_move_entry(view)||
    !b->work||b->work!=s->b.work||b->player!=&s->title_player||
    b->init!=s->b.init||!b->resource||b->resource_bytes<sequence_row+4||
    b->resource_bytes<motion_row+4)
  return GH_PLAYER_FRAME_UNSUPPORTED;
 if(!handle){
  int carry=motion_row==0x36c&&sequence_row==0x388;
  for(unsigned i=0;i<GH_CARRY_COUNT;i++)
   if(motion_row==gh_player_carry_rows[i].object_motion&&
      sequence_row==gh_player_carry_rows[i].object_sequence)carry=1;
  const int throwing=motion_row==0x37c&&sequence_row==0x398;
  if(s->player_prop.stage!=7||!s->player_prop.object||view!=&s->player_prop.object->view||
     (!carry&&!throwing)||s->player_prop.move_stage)
   return GH_PLAYER_FRAME_ARGUMENT;
  gh_actor_motion *motion=&s->player_prop.motion;
  gh_actor_motion_call *call=&s->player_prop.idle_motion;
  gh_actor_motion_status status=GH_ACTOR_MOTION_OK;
  if(!call->active||call->complete)
   status=gh_actor_motion_call_open_parameters_002a8578(call,motion,&motion->b,
      u32(b->resource+motion_row),u32(b->resource+sequence_row),0,carry?10:3,0,0);
  if(!status)status=gh_actor_motion_call_step_002a8578(call);
  if(status){*frontier=call->frontier?call->frontier:0x2a8578;
   return status==GH_ACTOR_MOTION_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE;}
  *frontier=0;
  return GH_PLAYER_FRAME_OK;
 }
 void *registered=NULL;
 if(gh_room_object_lookup(&s->pools,handle,GH_ROOM_OBJECT_OM,&s->om_factory,&registered))
  return GH_PLAYER_FRAME_ARGUMENT;
 gh_om_object *object=registered;
 gh_actor_model *model=NULL;
 if(!object||object->source.type!=(u32(view->bytes+0x2fc)>>16)||object->view.bytes!=view->bytes||
    object->view.original_vtable214!=view->original_vtable214||
    gh_om_factory_model_at(&s->om_factory,handle,&model)||!object->initialization)
  return GH_PLAYER_FRAME_ARGUMENT;
 if(s->player_prop.stage>0&&(s->player_prop.object!=object||s->player_prop.handle!=handle))
  return GH_PLAYER_FRAME_BUSY;
 gh_om_init_state *owner=object->initialization;
 uint8_t *p=object->view.bytes;
 const gh_actor_part *part;
 if(!owner->bindings||!owner->bindings->shapes||
    gh_actor_model_part_at(model,0,&part)||!part->alias_d0||u32(p+0x600)||u32(p+0x644))
  return GH_PLAYER_FRAME_UNSUPPORTED;
 const uint64_t collision_key=(uint64_t)u32(p+0x544)<<32|u32(p+0x540);
 if(!s->player_prop.stage){
  if(!(u32(p+0x5b0)&8u)||owner->hitarea_created==0)return GH_PLAYER_FRAME_UNSUPPORTED;
  s->player_prop.object=object;s->player_prop.model=model;s->player_prop.handle=handle;
  w32(p+0x5b0,(u32(p+0x5b0)&~8u)|4u);
  s->player_prop.stage=1;
 }
 if(s->player_prop.stage==1){
  if(gh_hitarea_object_set_active_001fd668(&owner->hitarea,0,frontier))return GH_PLAYER_FRAME_CALLEE;
  s->player_prop.stage=2;
 }
 if(s->player_prop.stage==2){
  if(om_break_collision(s,collision_key,frontier))return GH_PLAYER_FRAME_CALLEE;
  w32(p+0x5b8,u32(p+0x5b8)&~0x40u);memset(p+0x2f4,0,4);
  s->player_prop.stage=3;
 }
 if(s->player_prop.stage==3){
  if(om_break_collision(s,collision_key,frontier))return GH_PLAYER_FRAME_CALLEE;
  int original;
  if(gh_hitarea_object_create_001fe0e8(s->b.init,&object->view,0,&s->player_prop.give,
      &original,frontier))return GH_PLAYER_FRAME_CALLEE;
  if(!original){*frontier=0x1fe0e8;return GH_PLAYER_FRAME_UNSUPPORTED;}
  s->player_prop.give_created=1;s->player_prop.stage=4;
 }
 if(s->player_prop.stage==4){
  const uint32_t zero[3]={0};
  if(gh_hitarea_add_sphere_001fdaf0(&s->player_prop.give,owner->bindings->shapes,
      part->bytes+0x80,zero,0x3f000000,&s->player_prop.shape_index,frontier))
   return GH_PLAYER_FRAME_CALLEE;
  if(s->player_prop.shape_index<0){*frontier=0x1fdaf0;return GH_PLAYER_FRAME_UNSUPPORTED;}
  s->player_prop.stage=5;
 }
 if(s->player_prop.stage==5){
  if(gh_hitarea_object_set_active_001fd668(&s->player_prop.give,0,frontier))return GH_PLAYER_FRAME_CALLEE;
  memset(p+0x2f4,0,4);memcpy(p+0x630,part->alias_d0,12);p[0x640]=0;w32(p+0x624,0);
  s->player_prop.stage=6;
 }
 if(s->player_prop.stage==6){
  if(actor_sound_prepare(s,&s->om_sound,frontier))return GH_PLAYER_FRAME_CALLEE;
  const gh_actor_motion_bindings motion={.model=model,.work=b->work,
   .resource=b->resource,.resource_bytes=b->resource_bytes,.ik_globals=b->ik_globals,
   .save=b->save,.save_binding_known=1,.sound=s->om_sound.bound?gh_actor_attached_sound_motion:NULL,
   .sound_context=&s->om_sound,.sequence_random=s->b.frame_random};
  const gh_actor_motion_status status=gh_actor_motion_begin_parameters_002a8578(
     &s->player_prop.motion,&motion,u32(b->resource+motion_row),u32(b->resource+sequence_row),0,0,0);
  if(status){*frontier=s->player_prop.motion.frontier?s->player_prop.motion.frontier:0x2a8578;
   return status==GH_ACTOR_MOTION_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE;}
  s->player_prop.stage=7;
  qa_player_prop(s,"pickup");
 }
 *frontier=0;
 return GH_PLAYER_FRAME_OK;
}

static float prop_number(const void *p)
{
 float value;
 memcpy(&value,p,sizeof value);
 return value;
}

static float prop_product(float a,float b)
{
 volatile float value=a*b;
 return value;
}

static float prop_sum(float a,float b)
{
 volatile float value=a+b;
 return value;
}

static gh_player_frame_status player_drop_prop_0012b928(void *context,
 const gh_player_frame_bindings *b,uint32_t *frontier)
{
 gh_game_services *s=context;
 *frontier=0x12b928;
 void *registered=NULL;
 if(!s||b->player!=&s->title_player||b->init!=s->b.init||b->work!=s->b.work||
    s->player_prop.stage!=7||!s->player_prop.object||s->player_prop.move_stage||
    !s->player_prop.give_created||b->aux_6a0!=&s->player_prop.object->view||
    gh_room_object_lookup(&s->pools,s->player_prop.handle,GH_ROOM_OBJECT_OM,&s->om_factory,&registered)||
    registered!=s->player_prop.object)return GH_PLAYER_FRAME_ARGUMENT;
 const gh_actor_part *part=NULL;
 gh_actor_model *model=NULL;
 if(gh_om_factory_model_at(&s->om_factory,s->player_prop.handle,&model)||model!=s->player_prop.model||
    (b->aux_6a0->bytes[0x2b4]&&gh_actor_model_part_at(model,0,&part)))
  return GH_PLAYER_FRAME_UNSUPPORTED;
 if(gh_om_carry_drop_0012b928(b->aux_6a0,&b->player->view,part))
  return GH_PLAYER_FRAME_UNSUPPORTED;
 s->player_prop.stage=9;
 qa_player_prop(s,"drop");
 s->player_idle_bindings.frame.aux_6a0=NULL;
 *frontier=0;
 return GH_PLAYER_FRAME_OK;
}

static gh_player_frame_status player_throw_prop_0012b618(void *context,
 const gh_player_frame_bindings *b,uint32_t target_handle,uint32_t *frontier)
{
 gh_game_services *s=context;
 *frontier=0x12b618;
 if(!s||b->player!=&s->title_player||b->init!=s->b.init||
    s->player_prop.stage!=7||!s->player_prop.object||s->player_prop.move_stage||
    b->aux_6a0!=&s->player_prop.object->view||!b->player->view.alias_f0||
    !b->aux_6a0->alias_f0||b->aux_6a0->size<0x648)
  return GH_PLAYER_FRAME_ARGUMENT;
 uint8_t *p=b->aux_6a0->bytes;
 if(u32(p+0x644))return GH_PLAYER_FRAME_UNSUPPORTED;
 const gh_actor_part *part=NULL;
 if(p[0x2b4]&&(gh_actor_model_part_at(s->player_prop.model,0,&part)||!part->alias_d0)){
  *frontier=0x1c8be0;
  return GH_PLAYER_FRAME_UNSUPPORTED;
 }
 float origin[3],velocity[3];
 memcpy(origin,b->player->view.alias_f0,sizeof origin);
 origin[1]=prop_sum(origin[1],1.6f);
 if(target_handle){
  gh_player_target target={.handle=target_handle};
  const gh_player_target_bindings targets=gh_game_services_scene_targets(s);
  if(targets.resolve(targets.context,target_handle,&target.view,frontier))
   return GH_PLAYER_FRAME_UNSUPPORTED;
  const unsigned kind=target.view.bytes[0x2fe]|(unsigned)target.view.bytes[0x2ff]<<8;
  float destination[3],height=1;
  if(kind>=0x200&&kind<0x300&&target.view.bytes[0x2b4]){
   gh_enemy_ems_live live;
   const gh_actor_part *anchor;
   if(gh_enemy_ems_live_at(s->enemies,target_handle,&live)||!live.actor||
      live.actor->view.bytes!=target.view.bytes||!live.model||
      gh_actor_model_part_at(live.model,0,&anchor)||!anchor->alias_f0)
    return GH_PLAYER_FRAME_UNSUPPORTED;
   memcpy(destination,anchor->alias_f0,sizeof destination);
   height=.5f;
  }else{
   if(gh_player_throw_target_position(&targets,&target,destination,frontier))
    return GH_PLAYER_FRAME_UNSUPPORTED;
   if(kind>=0x200&&kind<0x300)height=1.6f;
  }
  destination[1]=prop_sum(destination[1],height);
  for(unsigned i=0;i<3;i++)velocity[i]=prop_sum(destination[i],-origin[i]);
  const float length=sqrtf(prop_sum(prop_sum(prop_product(velocity[0],velocity[0]),
   prop_product(velocity[1],velocity[1])),prop_product(velocity[2],velocity[2])));
  if(!isfinite(length))return GH_PLAYER_FRAME_NUMERIC;
  volatile float reciprocal=length>0?1/length:0;
  for(unsigned i=0;i<3;i++)velocity[i]=prop_product(prop_product(velocity[i],reciprocal),.7f);
 }else{
  const uint8_t *matrix=b->player->view.bytes+0x80;
  for(unsigned i=0;i<3;i++)
   velocity[i]=prop_sum(prop_product(prop_number(matrix+16+i*4),.01f),
                        prop_product(prop_number(matrix+32+i*4),.7f));
 }
 for(unsigned i=0;i<3;i++)
  if(!isfinite(origin[i])||!isfinite(velocity[i]))return GH_PLAYER_FRAME_NUMERIC;
 float roll=0;
 if(part){
  uint32_t random;
  if(gh_game_mt_next_0030f348(&s->b.init->random,&random)){
   *frontier=0x31d020;
   return GH_PLAYER_FRAME_UNSUPPORTED;
  }
  uint32_t jitter=gh_frame_jitter_bits_0031d020_word(random);
  roll=prop_sum(prop_product(prop_number(&jitter),.5235988f),.5235988f);
 }
 /* 1C8BE0 changes the box's original Move PMF, then 12B618 publishes its
  * launch position and releases Gene's typed +6A0 borrow. */
 w32(p+0x2f4,0x00000100);
 memcpy(p+0x610,velocity,sizeof velocity);
 if(part){
  memcpy(part->alias_d0,p+0x630,12);
  w32(part->bytes+0x100,0);
  w32(part->bytes+0x104,0);
  memcpy(part->bytes+0x108,&roll,4);
  p[0x640]=0;
 }
 memcpy(b->aux_6a0->alias_f0,origin,sizeof origin);
 memcpy(p+0x490,origin,sizeof origin);
 s->player_prop.stage=8;
 qa_player_prop(s,"throw");
 s->player_idle_bindings.frame.aux_6a0=NULL;
 *frontier=0;
 return GH_PLAYER_FRAME_OK;
}

/* 1C8DD8 removes the thrown object's Give before virtual +A4, then
 * 18BFA0/18CDA8 hand the object back to its regular break dispatch. */
static gh_game_services_status player_prop_break_001c8dd8(gh_game_services *s,
 const gh_title_player_view *view,uint32_t *frontier)
{
 uint8_t *p=view->bytes;
 if(s->player_prop.give_created){
  int released;
  if(gh_hitarea_object_clear_shapes_001fd580(&s->player_prop.give,&released,frontier)||
     !released||gh_hitarea_object_release_empty_001fe278(&s->player_prop.give,frontier))
   return GH_SERVICES_ASSET;
  s->player_prop.give_created=0;
  w32(p+0x600,0);w32(p+0x604,UINT32_MAX);
 }
 if(p[0x640]){
  if(!(u32(p+0x250)&0x80000000u)){
   gh_effect_status status=detach_model_effect_sound(s,s->player_prop.model,frontier);
   if(status)return status==GH_EFFECT_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET;
   w32(p+0x250,u32(p+0x250)|0x80000002u);
  }
 }else if(!(u32(p+0x5b0)&2u)){
  for(unsigned i=0;i<3;i++){
   const float delta=prop_sum(prop_number(view->alias_f0+i*4),-prop_number(p+0x490+i*4));
   memcpy(p+0x5c0+i*4,&delta,4);
  }
  w32(p+0x2f4,2);
  w32(p+0x5b0,(u32(p+0x5b0)&~4u)|1u);
 }
 *frontier=0;
 return GH_SERVICES_OK;
}

static gh_game_services_status player_prop_flight_body(gh_game_services *s,
 const gh_title_player_view *view,uint32_t *frontier)
{
 const int dropped=s->player_prop.stage==9;
 *frontier=dropped?0x1c86e8:0x1c8288;
 if(!s->player_prop.object||view->bytes!=s->player_prop.object->view.bytes||
    !view->alias_f0||view->size<0x648||!s->title_player.view.bytes)
  return GH_SERVICES_ASSET;
 uint8_t *p=view->bytes,*give=s->player_prop.give.bytes;
 if(s->player_prop.move_stage<2&&
    (p[0x2f4]||p[0x2f5]!=(dropped?2:1)||p[0x2f6]>1||!s->player_prop.give_created||!give))
  return GH_SERVICES_FRONTIER;
 if(s->player_prop.move_stage==6){*frontier=0x306838;return GH_SERVICES_FRONTIER;}
 const float rate=prop_product(prop_number(s->b.init->enemies+0x548),
                            prop_number((const uint8_t*)s->b.work+0x574));
 if(!isfinite(rate)||rate<0)return GH_SERVICES_ASSET;
 const gh_actor_part *part=NULL;
 if(p[0x2b4]&&gh_actor_model_part_at(s->player_prop.model,0,&part))return GH_SERVICES_ASSET;

 if(!s->player_prop.move_stage){
  float v[3], position[3];
  memcpy(v,p+0x610,sizeof v);
  memcpy(position,view->alias_f0,sizeof position);
  for(unsigned i=0;i<3;i++)if(!isfinite(v[i])||!isfinite(position[i]))return GH_SERVICES_ASSET;
  memcpy(s->player_prop.flight_previous,position,sizeof position);
  /* 1C7E30 resets Give before dispatching this movement. */
  memset(give+0x46,0,2);w32(give+0x4c,0);
  if(gh_hitarea_object_set_active_001fd668(&s->player_prop.give,0,frontier))return GH_SERVICES_ASSET;
  uint32_t pc;
  if(!p[0x2f6]){
   float pitch,yaw;
   const float horizontal=sqrtf(prop_sum(prop_product(v[0],v[0]),prop_product(v[2],v[2])));
   if(gh_game_angle_001f8180(v[1],horizontal,&pitch,GH_CAMERA_NATIVE_BINARY32_REFERENCE,&pc)||
      gh_game_angle_001f8180(v[0],v[2],&yaw,GH_CAMERA_NATIVE_BINARY32_REFERENCE,&pc)){
    *frontier=pc?pc:0x1f8180;return GH_SERVICES_ASSET;
   }
   pitch=-pitch;
   memcpy(p+0x100,&pitch,4);memcpy(p+0x104,&yaw,4);w32(p+0x108,0);
   w32(p+0x620,0x42b40000);
   if(!dropped)w32(p+0x628,0x41200000);
   p[0x2f6]=1;
  }
  if(part){
   const float angle=prop_sum(prop_number(part->bytes+0x100),prop_product(rate,.87266463f));
   memcpy(part->bytes+0x100,&angle,4);
  }
  for(unsigned i=0;i<3;i++)position[i]=prop_sum(position[i],prop_product(v[i],rate));
  memcpy(view->alias_f0,position,sizeof position);
  float gravity_delay=prop_number(p+0x628);
  if(!dropped&&gravity_delay>0){
   gravity_delay=prop_sum(gravity_delay,-rate);
   memcpy(p+0x628,&gravity_delay,4);
  }else{
   const float vertical=prop_sum(v[1],-prop_product(rate,.013f));
   memcpy(p+0x614,&vertical,4);
  }
  s->player_prop.move_stage=1;
 }
 if(s->player_prop.move_stage==1){
  uint32_t pc=0;
  gh_scene_ray_request ray={.mask=7,.flags=0x534,.segmented=1};
  float impact[4]={0,0,0,1};
  memcpy(ray.from,s->player_prop.flight_previous,12);ray.from[3]=1;
  memcpy(ray.to,view->alias_f0,12);ray.to[3]=1;
  ray.hit_position=impact;
  int hit;
  if(gh_scene_ray_query_00131e10(&s->scene_tables,&ray,&hit,&pc)){
   *frontier=pc?pc:0x131e10;return GH_SERVICES_FRONTIER;
  }
  if(dropped&&hit){
   impact[1]=prop_sum(impact[1],.3f);
   memcpy(view->alias_f0,impact,12);
   s->player_prop.move_stage=7;
  }else if(dropped){
   const float life=prop_sum(prop_number(p+0x620),-rate);
   memcpy(p+0x620,&life,4);
   s->player_prop.move_stage=life<=0?5:2;
  }else if(hit){
   float v[3];
   memcpy(v,p+0x610,sizeof v);
   const float length=sqrtf(prop_sum(prop_sum(prop_product(v[0],v[0]),
    prop_product(v[1],v[1])),prop_product(v[2],v[2])));
   if(!isfinite(length))return GH_SERVICES_ASSET;
   volatile float scale=length>0?1/length:0;
   for(unsigned i=0;i<3;i++)impact[i]=prop_sum(impact[i],prop_product(prop_product(-v[i],scale),.3f));
   memcpy(view->alias_f0,impact,12);
   s->player_prop.move_stage=7;
  }else{
   const gh_title_player_view *touched_actor=NULL;
   if(gh_hitarea_object_last_hit_actor(&s->player_prop.give,&touched_actor))
    return GH_SERVICES_ASSET;
   const float power=prop_product(prop_number(s->title_player.view.bytes+0x600),30);
   if(!isfinite(power)||power<-2147483648.0f||power>=2147483648.0f)return GH_SERVICES_ASSET;
   if(gh_hitarea_object_set_node_scalar_001fd7b0(&s->player_prop.give,
      (int16_t)s->player_prop.shape_index,0x3f800000,frontier)||
      gh_hitarea_object_set_active_001fd668(&s->player_prop.give,1,frontier))return GH_SERVICES_ASSET;
   give[0x46]=0x36;give[0x47]=0;
   w32(give+0x4c,(uint32_t)(int32_t)power);
   w32(give+0x40,UINT32_MAX);memset(give+0x44,0,2);
   memcpy(give+0x10,p+0x610,12);
   float life=prop_number(p+0x620);
   if(touched_actor&&life>2)life=2;
   life=prop_sum(life,-rate);
   memcpy(p+0x620,&life,4);
   s->player_prop.move_stage=life<=0?5:2;
  }
 }
 if(s->player_prop.move_stage==5||s->player_prop.move_stage==7){
  const int wall=s->player_prop.move_stage==7;
  const gh_game_services_status status=player_prop_break_001c8dd8(s,view,frontier);
  if(status)return status;
  /* 1C8288 still calls 1C8E50 after lifetime expiry. The wall-hit branch
   * calls 1C8DD8 and returns to the shared 1C7E30 model tail directly. */
  qa_player_prop(s,wall?"impact":"expired");
  s->player_prop.move_stage=wall?3:2;
 }
 if(s->player_prop.move_stage==2){
  if(!p[0x640]){
   uint32_t pc=0;
   gh_scene_ray_report report={0};
   float point[4]={0,0,0,1};
   gh_scene_ray_request ray={.mask=7,.flags=0,.segmented=1,
    .hit_position=point,.report_limit=1,.native_reports=&report};
   memcpy(ray.from,p+0x490,12);ray.from[3]=1;
   memcpy(ray.to,view->alias_f0,12);ray.to[3]=1;
   int hit;
   if(gh_scene_ray_query_00131e10(&s->scene_tables,&ray,&hit,&pc)){
    *frontier=pc?pc:0x131e10;return GH_SERVICES_FRONTIER;
   }
   if(hit){
    if(!report.attributes||report.attribute_bytes<8)return GH_SERVICES_ASSET;
    if(u32(report.attributes+4)&0x400){
     s->player_prop.move_stage=6;
     *frontier=0x306838;
     return GH_SERVICES_FRONTIER;
    }
   }
  }
  s->player_prop.move_stage=3;
 }
 if(gh_actor_model_update_hierarchy_00149eb8(s->player_prop.model,GH_STATIC_BINARY32_REFERENCE)){
  *frontier=s->player_prop.model->frontier;return GH_SERVICES_ASSET;
 }
 memcpy(p+0x490,view->alias_f0,12);memcpy(p+0x5d0,p+0x100,12);
 if(!s->player_prop.give_created)memset(&s->player_prop,0,sizeof(s->player_prop));
 else s->player_prop.move_stage=0;
 s->update_diagnostic.om_updates_completed++;
 *frontier=0;
 return GH_SERVICES_OK;
}

static gh_object_step_status om_spawn_positioned_item_002923e8(gh_game_services *s,gh_om_box_item_drop *drop,
 const float source_position[4],uint16_t kind,int reset_pity,uint32_t *frontier)
{
 *frontier=0;
 if(drop->stage==4){*frontier=0x31d000;return GH_OBJSTEP_UNSUPPORTED;}
 if(drop->stage==6){
  return drop->create.complete&&drop->create.factory==&s->om_factory&&drop->create.kind==kind
      ?GH_OBJSTEP_OK:GH_OBJSTEP_ARGUMENT;
 }
 gh_om_object *item=drop->create.object;
 if(!drop->stage){
  const gh_scene_placement_status status=gh_om_factory_create_0030fa98(
      &s->om_factory,&drop->create,kind,0xffff,&item);
  if(status){
   *frontier=s->om_factory.frontier?s->om_factory.frontier:0x30fa98;
   return status==GH_PLACE_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE;
  }
  if(reset_pity)memset(s->b.init->enemies+0x534,0,4);
  if(drop->selected_kind&&!drop->configured)w32(s->b.init->enemies+0x5a8,kind);
  if(!item){
   /* 29299C returns NULL after 2929A0 stored the last lottery item.
    * There is no object to initialize, position, sound or retire. */
   if(drop->selected_kind==kind&&!drop->configured){drop->stage=6;return GH_OBJSTEP_OK;}
   if(drop->configured){*frontier=0x292650;return GH_OBJSTEP_UNSUPPORTED;}
   drop->stage=4;*frontier=0x31d000;return GH_OBJSTEP_UNSUPPORTED;
  }
  drop->stage=1;
 }
 if(drop->stage==1){
  int initialized=0;
  const gh_scene_placement_status status=gh_om_factory_initialize_runtime_item_001c0128(
      &s->om_factory,item,&initialized);
  if(status||!initialized){
   *frontier=s->om_factory.frontier?s->om_factory.frontier:0x1c0128;
   return status&&status!=GH_PLACE_UNSUPPORTED?GH_OBJSTEP_CALLEE:GH_OBJSTEP_UNSUPPORTED;
  }
  drop->stage=2;
 }
 gh_om_init_state *init=item->initialization;
 if(drop->stage==2){
  const gh_title_player_view *player=&s->title_player.view;
  if(!player->bytes||player->size<0x10c){*frontier=0x2db6b0;return GH_OBJSTEP_UNSUPPORTED;}
  float position[4];
  memcpy(position,source_position,sizeof(position));
  fenv_t environment;
  if(fegetenv(&environment)||fesetround(FE_TOWARDZERO)){
   *frontier=0x2929cc;return GH_OBJSTEP_CALLEE;
  }
  position[1]=prop_sum(position[1],.5f);
  if(fesetenv(&environment)){*frontier=0x2929cc;return GH_OBJSTEP_CALLEE;}
  if(gh_om_r101_item_position_001c2630(init,(const uint8_t *)position)){
   *frontier=init->frontier?init->frontier:0x1c2630;return GH_OBJSTEP_UNSUPPORTED;
  }
  memcpy(item->view.bytes+0x100,player->bytes+0x100,12);
  drop->stage=3;
 }
 if(drop->stage==3){
  if(gh_actor_model_update_hierarchy_00149eb8(&init->model,GH_STATIC_BINARY32_REFERENCE)){
   *frontier=init->model.frontier?init->model.frontier:0x149eb8;return GH_OBJSTEP_UNSUPPORTED;
  }
  drop->sound=(gh_motion_sound_request){.model=&init->model,.actor=&item->view,.bank=0,.program=0xfa};
  drop->stage=5;
 }
 if(drop->stage==5){
  uint32_t handle=0;
  gh_actor_motion_status status=om_break_sound(s,&drop->sound,&handle,frontier);
  if(status)return status==GH_ACTOR_MOTION_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE;
  drop->stage=6;
 }
 return GH_OBJSTEP_OK;
}

static gh_object_step_status om_spawn_dropped_item_002923e8(gh_game_services*s,gh_om_box_item_drop*drop,
 const gh_title_player_view*source,uint16_t kind,int reset_pity,uint32_t*pc)
{if(!source||!source->alias_f0)return GH_OBJSTEP_ARGUMENT;return om_spawn_positioned_item_002923e8(s,drop,(const float*)source->alias_f0,kind,reset_pity,pc);}

/* 28645C uses the explicit 03C8 class from cEmA2's original Init draw.
 * 1C2280 then attaches it to the live owner, followed by the placement mark. */
/* 2923E8 and 290770 still have a published model. The mode 3 callbacks
 * below run after unpublication and must accept the same rooms. */
static int registered_devil_retirement_room(uint16_t room)
{
 return room==0x102||room==0x105;
}

static gh_actor_motion_status west_devil_drop_item_002923e8(void *context,gh_om_box_item_drop *drop,
 const gh_title_player_view *source,uint16_t kind,uint32_t *frontier)
{
 gh_game_services *s=context;
 const uint8_t *p=source?source->bytes:NULL;
 if(!s||!drop||!frontier||!p||!source->alias_f0||source->size<0x642||
    source->original_vtable214!=0x4479c8||!s->b.work||
    (s->b.work->room!=0x100&&!registered_devil_retirement_room(s->b.work->room))||
    (registered_devil_retirement_room(s->b.work->room)&&
     (!gh_enemy_ems_transform_take_model(s->enemies,source)||
      u32(p+0x2f4)!=0x30202||u32(p+0x560)!=kind||source->size<0x16d8||
      (u32(p+0x16d4)&0x101002u)!=0x100002u))||
    (u32(p+0x2fc)>>16)!=0x220||u32(p+0x564)!=0x220||(u32(p+0x640)&0xffffu)!=0xff||
    p[0x2f4]!=2||p[0x2f5]!=2||(u32(p+0x548)>>16)||kind!=0x3d8){
  if(frontier)*frontier=0x2923e8;
  return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 const gh_object_step_status status=om_spawn_dropped_item_002923e8(s,drop,source,kind,1,frontier);
 return !status?GH_ACTOR_MOTION_OK:status==GH_OBJSTEP_UNSUPPORTED?
    GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE;
}

static gh_actor_motion_status heavy_offer_item_0028645c(void *context,gh_om_box_item_drop *drop,
 const gh_actor_model *owner,uint32_t handle,uint32_t *frontier)
{
 gh_game_services *s=context;
 const gh_title_player_view *actor=&owner->root;
 const gh_room_state *room=&s->room_state;
 const uint8_t *p=actor->bytes;
 const unsigned stamp=p&&actor->size>=0x644?u32(p+0x640)&0xffffu:0xffffu;
 const int opening=s->b.work->room==0x100&&stamp==6;
 const int street=s->b.work->room==0x101&&owner->work==s->b.work&&
    gh_enemy_entry_r101_offer_owner(owner,handle)&&u32(p+0x2f4)==0x90000&&
    (u32(p+0x3ac)&1u)&&!u32(p+0x15c4);
 const int later = owner->work == s->b.work && gh_enemy_entry_later_offer_owner(owner, handle);
 const uint16_t chosen = later ? (uint16_t)u32(p + 0x560) : 0x3c8;
 if ((!opening && !street && !later) || !actor->alias_f0 || !handle ||
     actor->original_vtable214 != 0x448ca0 || u32(p + 0x560) != chosen || !room->active ||
     room->size < 12u || 12u + 24u * room->active[8] > room->size) {
   *frontier = 0x2923e8;
   return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 const gh_object_step_status status=om_spawn_dropped_item_002923e8(s,drop,actor,chosen,0,frontier);
 gh_om_object *item=drop->create.object;
 if(status&&(drop->stage!=4||item))
  return status==GH_OBJSTEP_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE;
 if(item){
  gh_om_init_state *init=item->initialization;
  uint8_t *data=item->view.bytes;
  w32(data+0x630,handle);w32(data+0x634,10);
  memset(data+0x640,0,12);memset(data+0x650,0,12);
  data[0x2f6]=2;
  init->item_attachment_owner=owner;
  if(gh_om_r101_item_follow_001c2378(init)||
     gh_actor_model_update_hierarchy_00149eb8(&init->model,GH_STATIC_BINARY32_REFERENCE)){
   *frontier=init->frontier?init->frontier:0x149eb8;return GH_ACTOR_MOTION_UNSUPPORTED;
  }
 }
 for(unsigned row=0;row<room->active[8];++row){
  uint8_t *placement=room->active+12u+24u*row;
  if(placement[0x13]==stamp){placement[0x14]=1;break;}
 }
 *frontier=0;
 return GH_ACTOR_MOTION_OK;
}

static int registered_prop_drop_owner(const gh_game_services *s,const gh_om_box_item_drop *drop,
 const gh_title_player_view *source,int cylinder)
{
 if(!s->om_frames)return 0;
 for(size_t i=0;i<s->om_frames_capacity;++i){
  const gh_om_frame_state *frame=s->om_frames+i;
  if(&frame->box_item_drop!=drop)continue;
  const gh_om_object *object=frame->object;
  /* A lottery cylinder must retain its registered source and the
   * completed 292650 selection through every pending create. */
  if((cylinder&&drop->selected_kind)||
     (s->b.work->room==0x702&&object&&object->source.type==0x301)||s->b.work->room==0x103||
     ((s->b.work->room==0x101||s->b.work->room==0x105)&&object&&object->source.type==0x30a))
   return frame->factory==&s->om_factory&&frame->special_phase==7&&
      (frame->box_lottery_phase==2||((s->b.work->room==0x105||
        (s->b.work->room==0x702&&object&&object->source.type==0x301))&&
        !drop->selected_kind&&!frame->box_lottery_phase))&&
      object&&source==&object->view&&gh_om_box_lottery_owner(frame);
  return (!drop->selected_kind||(!cylinder&&frame->box_lottery_phase==2))&&
      frame->factory==&s->om_factory&&frame->special_phase==7&&object&&
      source==&object->view&&object->initialization&&
      (cylinder?gh_om_r101_cylinder_break_factory(&object->initialization->model,NULL):
       gh_om309_break_factory(&object->initialization->model))==&s->om_factory;
 }
 return 0;
}

static int registered_om410_configured_drop(const gh_game_services*s,const gh_om_box_item_drop*d,const gh_title_player_view*source)
{
 if(!s->om_frames||s->b.work->room!=0x801)return 0;
 for(size_t i=0;i<s->om_frames_capacity;i++){
  const gh_om_frame_state*frame=s->om_frames+i;
  if(&frame->box_item_drop==d)return frame->factory==&s->om_factory&&gh_om410_r801_configured_drop_owner(frame,d,source);
 }
 return 0;
}
static gh_object_step_status om_box_drop_item_002923e8(void *context,gh_om_box_item_drop *drop,
 const gh_title_player_view *source,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!drop||!source||!source->alias_f0||!s->b.work||!s->b.init||!frontier)
  return GH_OBJSTEP_ARGUMENT;
 const unsigned room=s->b.work->room;
 const int box=source->original_vtable214==0x4238d8&&(room==0x100||room==0x101||room==0x103||
     (room==0x105&&registered_prop_drop_owner(s,drop,source,0)));
 const int arena_fixture=source->original_vtable214==0x4267f8&&room==0x103;
 const int west_prop=room==0x102&&
     (source->original_vtable214==0x425c78||source->original_vtable214==0x4237e8);
 const uint16_t source_kind=source->bytes&&source->size>=0x300?(uint16_t)(u32(source->bytes+0x2fc)>>16):0;
 const int gong=source->original_vtable214==0x425c78&&
     (room==0x104&&source_kind==0x332);
 const int cylinder=room==0x101&&(source_kind==0x30b||source_kind==0x30c)&&
     registered_prop_drop_owner(s,drop,source,1);
 /* MIT 18B778 -> 1B7908 -> 1B7BB8 uses the same parameter-zero drop.
  * Authenticate the live factory/model and its pending call, as for cylinders. */
 const int registered309=source_kind==0x309&&source->original_vtable214==0x4237e8&&
     registered_prop_drop_owner(s,drop,source,0);
 const int barrel301=room==0x702&&source_kind==0x301&&source->original_vtable214==0x423078&&
     registered_prop_drop_owner(s,drop,source,0);
 const int configured410=registered_om410_configured_drop(s,drop,source);
 if(!box&&!arena_fixture&&!west_prop&&!gong&&!cylinder&&!registered309&&!barrel301&&!configured410)return GH_OBJSTEP_ARGUMENT;
 const uint16_t kind=drop->selected_kind?drop->selected_kind:0x3d6;
 if(drop->selected_kind&&!configured410&&!gong&&!(box&&room==0x100)&&!registered309&&!cylinder&&!barrel301&&
    !((box||arena_fixture)&&registered_prop_drop_owner(s,drop,source,0)))return GH_OBJSTEP_ARGUMENT;
 return om_spawn_dropped_item_002923e8(s,drop,source,kind,!drop->selected_kind,frontier);
}

static int r100_west_death_item_enemy(const gh_game_services *s,const gh_enemy_actor *enemy,
 uint16_t kind)
{
 if(s->b.work->room!=0x100||!enemy)return 0;
 const gh_title_player_view *view=&enemy->entry.object.view;
 const uint8_t *p=view->bytes;
 if(!p||view->size<0x16c8||view->original_vtable214!=0x4479c8)return 0;
 const uint32_t dependency=u32(p+0x564),home=u32(p+0x16c4);
 const unsigned stamp=u32(p+0x640)&0xffffu,appearance=p[0x1650];
 if(!appearance&&((stamp==19&&dependency==0x203)||(stamp==20&&dependency==0x200)))
  return kind==0x3e0||kind==0x3e1||kind==0x3c4;
 if(kind!=0x3c4)return 0;
 if(appearance==2&&home==6)
  return (stamp==3&&dependency==0x200)||(stamp==4&&dependency==0x202)||(stamp==5&&dependency==0x203);
 if(appearance)return 0;
 return (stamp==29&&dependency==0x202)||(stamp==30&&dependency==0x203)||
    (stamp==31&&dependency==0x200)||(stamp==32&&dependency==0x202);
}

/* The death routine has already selected the item. Resolve its own
 * pending create through the live EMS row, including on initializer retries.
 * A negative result is a refused declared native domain, never a legacy fallback. */
static int registered_item_death_drop(const gh_game_services *s,const gh_enemy_actor *enemy,
 const gh_om_box_item_drop *drop,uint16_t kind)
{
 if(!enemy)return 0;
 const gh_enemy_entry *entry=&enemy->entry;
 const int selected_default=drop->selected_kind&&
    gh_enemy_entry_model_is_default_counter(&entry->initialize.model.model);
 if(entry->b.work!=s->b.work||entry->b.init!=s->b.init||entry->b.pools!=&s->pools||
    (s->om_factory.bound&&s->om_factory.bindings.pools!=entry->b.pools)||
    !entry->object.view.bytes)return selected_default?-1:0;
 gh_enemy_ems_live live={0};
 const gh_scene_placement_status lookup=gh_enemy_ems_live_at(s->enemies,entry->handle,&live);
 const int declared=selected_default||(!lookup&&live.move202&&live.move202->death_drop_registered);
 if(lookup||live.enemy202!=enemy||
    live.actor!=&entry->object||!live.move202||live.move202->enemy!=enemy||
    &live.move202->death_drop!=drop||live.move202->death_item!=kind||
    !gh_enemy_entry_model_is_registered(live.model))return declared?-1:0;
 if((s->b.work->room==0x600&&entry->request.object_kind==0x20d&&
     gh_enemy_stage6_is_cem00_entry(&entry->request,0x600))||
    (s->b.work->room==0x702&&entry->request.object_kind==0x21e)||
    (s->b.work->room==0x701&&entry->request.object_kind==0x21d))
  return gh_enemy_r702_take19_selected_drop(live.move202,enemy,kind)?1:-1;
 /* 2925EC..292610 chooses currency independently of room/dependency.
  * Only this exact live death cursor may extend the native item domain. */
 if((kind==0x3d2&&s->b.work->room==0x605)||
    (kind==0x3c2&&s->b.work->room==0x203)||
    (kind==0x3c4&&(live.move202->death_fade_phase==7||s->b.work->room==0x203))||
    (kind==0x3c3&&!live.move202->death_drop_registered&&
     (s->b.work->room==0x102||s->b.work->room==0x105||s->b.work->room==0x203||s->b.work->room==0x802||s->b.work->room==0x803||
      gh_enemy_entry_model_is_r103_balcony(live.model))))
  return gh_enemy202_move_has_selected_currency_drop(live.move202,enemy,kind)?1:-1;
 /* The suspended move owns this exact selected item and its pending
  * factory call; the OM factory authenticates the requested resource. */
 if(declared)return drop->selected_kind&&drop->selected_kind==kind&&
    (gh_enemy_entry_model_is_default_counter(live.model)||
     gh_enemy202_move_has_selected_fallback_drop(live.move202,enemy,kind))&&
    gh_enemy_entry_model_has_registered_resource(live.model)?1:-1;
 const unsigned dependency=entry->request.dependency_kind;
 const int arena_orb=kind==0x3e0&&gh_enemy204_is_r103_entry(&entry->request,s->b.work->room);
 if(!arena_orb){
 if(s->b.work->room!=0x102||(kind!=0x3c4&&kind!=0x3c1)||entry->request.object_kind!=0x202)return 0;
 const int registered17=dependency==0x202&&entry->request.entry_number==0x17&&
    !entry->request.appearance&&!entry->request.flags&&!entry->request.dependency_flags&&
    entry->object.view.size>=0x17b8&&u32(entry->object.view.bytes+0x16c4)==2;
 if(kind==0x3c1&&!registered17)return 0;
 if(dependency!=0x200&&!registered17&&!(dependency==0x203&&entry->request.entry_number==8&&
    !entry->request.appearance&&!entry->request.flags&&!entry->request.dependency_flags))return 0;
 }
 return u32(live.model->root.bytes+0x564)==dependency;
}

static gh_actor_motion_status enemy_drop_item_002923e8(void *context,gh_om_box_item_drop *drop,
 const gh_enemy_actor *enemy,uint16_t kind,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!drop||!s->b.work||!s->b.init||!frontier)return GH_ACTOR_MOTION_ARGUMENT;
 const int registered=registered_item_death_drop(s,enemy,drop,kind);
 if(registered<0){*frontier=0x30fa98;return GH_ACTOR_MOTION_UNSUPPORTED;}
 /* A runtime drop can be the first OM in a room with no placed objects.
  * Validate the live EMS owner against the scene before binding its factory. */
 if (registered && !s->om_factory.bound && bind_scene_om_factory(s)) {
   *frontier = s->frontier;
   return GH_ACTOR_MOTION_CALLEE;
 }
 const int arena=enemy&&(r103_grab_attacker(s,enemy,0x200)||r103_grab_attacker(s,enemy,0x203)||
     r103_grab_attacker(s,enemy,0x20a));
 const int east=(kind==0x3c4||kind==0x3df)&&r102_east_grab_attacker(s,enemy);
 const int boss_drop=(kind==0x3d1&&r103_grab_attacker(s,enemy,0x214))||
     (kind==0x3d7&&r103_grab_attacker(s,enemy,0x215));
 const uint8_t *actor=enemy?enemy->entry.object.view.bytes:NULL;
 const int key_card=kind==0x3e3&&s->b.work->room==0x101&&actor&&enemy->entry.object.view.size>=0x1651&&
     ((actor[0x640]==9&&actor[0x641]==0&&u32(actor+0x564)==0x227&&actor[0x1650]==4)||
      (actor[0x640]==7&&actor[0x641]==0&&u32(actor+0x564)==0x20a&&actor[0x1650]==1));
 /* R200 REL1578 gives original OM03D9 to these two live EMS placements. */
 const int road_key=kind==0x3d9&&actor&&enemy->entry.object.view.size>=0x1651&&
     gh_enemy201_is_r200_entry(&enemy->entry.request,s->b.work->room)&&
     (enemy->entry.request.entry_number==0||enemy->entry.request.entry_number==11)&&!actor[0x1650];
 const int key_drop=key_card||road_key||(registered && kind==0x3e3 && s->b.work->room==0x701);
 const int side_currency=kind==0x3c4&&s->b.work->room==0x101&&actor&&enemy->entry.object.view.size>=0x1651&&
     actor[0x1650]==6&&actor[0x641]==0&&
     ((actor[0x640]==0x16&&u32(actor+0x564)==0x200)||
      (actor[0x640]==0x20&&u32(actor+0x564)==0x203));
 const int wave4_loot=(kind==0x3c1||kind==0x3c3||kind==0x3df)&&s->b.work->room==0x101&&actor&&
     enemy->entry.object.view.size>=0x1651&&actor[0x1650]==6&&(u32(actor+0x2fc)>>16)==0x202&&
     u32(actor+0x564)==0x227&&((u32(actor+0x640)&0xffffu)==30||(u32(actor+0x640)&0xffffu)==38);
 if(!boss_drop&&!key_drop&&!east&&!side_currency&&!wave4_loot&&
    !registered&&!r100_west_death_item_enemy(s,enemy,kind)&&
    !((kind==0x3c4&&(arena||r102_em00_grab_attacker(s,enemy)))||
      (kind==0x3d0&&arena)||((kind==0x3c1||kind==0x3c8)&&r103_grab_attacker(s,enemy,0x20a)))){
  *frontier=0x30fa98;return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 const gh_title_player_view *source=&enemy->entry.object.view;
 if(!source->alias_f0||source->bytes[0x2f4]!=2||source->bytes[0x2f5]!=2){
  *frontier=0x2929a8;return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 const gh_object_step_status status=om_spawn_dropped_item_002923e8(s,drop,source,kind,!drop->selected_kind&&!boss_drop&&!key_drop&&!wave4_loot&&
     !(registered&&(kind==0x3c2||kind==0x3c3||(kind==0x3c4&&s->b.work->room==0x203))),frontier);
 return !status?GH_ACTOR_MOTION_OK:status==GH_OBJSTEP_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE;
}

static gh_object_step_status om_attack_boost_0012c708(gh_game_services *s,gh_om_item_pickup *pickup,
 const gh_title_player_view *item,uint32_t *frontier)
{
 const gh_title_player_view *player=&s->title_player.view;
 if(!player->bytes||player->size<0x15f8||!s->player_model.ready)return GH_OBJSTEP_ARGUMENT;
 if(!pickup->stage){
  w32(player->bytes+0x5fc,600);
  pickup->stage=1;
 }
 if(pickup->stage==1){
  const gh_player_frame_effect_request effect={.actor=player,.kind=0x4e,.mode=5,.selector=-1};
  const gh_player_frame_status status=player_frame_effect_create(s,&effect,frontier);
  if(status)return status==GH_PLAYER_FRAME_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE;
  const int devil=(u32(player->bytes+0x15f4)&0x1000u)!=0;
  pickup->sound=(gh_motion_sound_request){.model=&s->player_model,.actor=player,
      .bank=devil?2:0,.program=devil?200:0xdf};
  pickup->stage=2;
 }
 if(pickup->stage==2){
  uint32_t handle;
  const gh_actor_motion_status status=om_break_sound(s,&pickup->sound,&handle,frontier);
  if(status)return status==GH_ACTOR_MOTION_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE;
  const gh_r100_om_view item_identity={.bytes=item->bytes,.size=item->size,.identity=item};
  gh_actor_model *model=room_r102_om_model(s,&item_identity);
  if(!model)return GH_OBJSTEP_ARGUMENT;
  pickup->sound=(gh_motion_sound_request){.model=model,.actor=item,.bank=0,.program=0xfc};
  pickup->stage=3;
 }
 if(pickup->stage==3){
  uint32_t handle;
  const gh_actor_motion_status status=om_break_sound(s,&pickup->sound,&handle,frontier);
  if(status)return status==GH_ACTOR_MOTION_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE;
  w32((uint8_t *)s->b.work+0x610,0x3df);
  pickup->stage=4;
 }
 return GH_OBJSTEP_OK;
}

static gh_object_step_status om_item_award_001c2408(void *context,gh_om_item_pickup *pickup,
 const gh_title_player_view *item,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!pickup||!item||!item->bytes||item->size<0x690||!frontier||
    !s->b.work||!s->om_factory.bindings.initializer||item->original_vtable214!=0x429b88)
  return GH_OBJSTEP_ARGUMENT;
 const int16_t room=s->b.work->room;
 const uint32_t kind=u32(item->bytes+0x2fc)>>16;
 if(kind==0x3e2||gh_om_roulette_orbs(kind)){
  gh_om_item_heat_benefit *call=&pickup->heat_benefit;
  const gh_om_item_heat_benefit_bindings b={.factory=&s->om_factory,.init=s->b.init,.work=s->b.work,
      .save=s->om_factory.bindings.initializer->save,.player=&s->title_player,.player_model=&s->player_model};
  gh_object_step_status status=gh_om_item_registered_benefit_001c0678(call,&b,item,frontier);
  if(call->bound)pickup->stage=1;
  if(status==GH_OBJSTEP_UNSUPPORTED&&*frontier==0x2cba48&&call->stage==3&&!call->cancelled&&
     (!call->sound_source||!call->sound_source->bound)){
   if(actor_sound_prepare(s,&s->om_sound,frontier))return GH_OBJSTEP_CALLEE;
   call->sound_source=&s->om_sound;
   status=gh_om_item_registered_benefit_001c0678(call,&b,item,frontier);
  }
  if(!status){w32((uint8_t *)s->b.work+0x610,kind);pickup->stage=2;}
  return status;
 }
 const gh_om_health_pickup *heal=gh_om_item_health_001c0678(&s->om_factory,item,(uint16_t)kind);
 /* The arena 30A drop also uses the live D8 item. 429AC0 selects
  * 1C1610, which awards 2000 and chooses CORE DC or transformed 2:C8. */
 if(kind==0x3c2||kind==0x3d6||kind==0x3d7||(kind==0x3d8&&room==0x103)||
    ((kind==0x3c3||kind==0x3c4||kind==0x3d8)&&room==0x105)){
  const gh_om_object *owner=NULL;
  if(!gh_om_factory_runtime_item_owner(&s->om_factory,item,kind,&owner))return GH_OBJSTEP_ARGUMENT;
  if(kind==0x3c2&&(!gh_om_runtime_pickup_supported(room,kind)||
     u32(item->bytes+0x2f4)!=0x40000u||item->bytes[0x660]!=1))return GH_OBJSTEP_ARGUMENT;
 }
 /* 429AC0[3D7-3BC] ->1C15CC. The registered D7 drop awards 1000
  * and issues CORE DE or the transformed player's 2:C8. */
 const int d7_currency=kind==0x3d7;
 /*429AC0[3D2-3BC]->1C1478 awards3000, CORE DC/devil2:C8. */
 const int boss_currency = kind == 0x3d2 && room == 0x605;
 if (boss_currency) {
   const gh_om_object *owner = NULL;
   if (!gh_om_factory_runtime_item_owner(&s->om_factory, item, kind, &owner))
     return GH_OBJSTEP_ARGUMENT;
 }
 const int devil_currency=kind==0x3d8&&gh_om_runtime_pickup_supported(room,kind);
 const int key_card=(room==0x101||room==0x701)&&kind==0x3e3;
 const int road_key=room==0x200&&kind==0x3d9;
 const int placed_currency=(int)gh_om_placed_currency_value(room,kind);
 /* 429AC0 selects 1C1794 (500) or 1C17D8 (200) before 1C2408. */
 const int large_currency=kind==0x3c3&&gh_om_runtime_pickup_supported(room,kind);
 /* 429AD8 ->1C1750: 1000, CORE DC or transformed2:C8. */
 const int thousand_currency=kind==0x3c2&&gh_om_runtime_pickup_supported(room,kind);
 if(kind==0x3df&&gh_om_runtime_pickup_supported(room,kind))return om_attack_boost_0012c708(s,pickup,item,frontier);
 if (!(kind == 0x3d6 || (kind == 0x3c4 && gh_om_runtime_pickup_supported(room, kind)) || boss_currency ||
       heal || d7_currency || key_card || road_key || placed_currency || large_currency ||
       thousand_currency || devil_currency))
   return GH_OBJSTEP_ARGUMENT;
 *frontier=0;
 const gh_title_player_view *player=&s->title_player.view;
 uint8_t *work=(uint8_t *)s->b.work;
 const gh_om_initializer_bindings *initializer=s->om_factory.bindings.initializer;
 uint8_t *save=initializer->save.bytes;
 if(!player->bytes||player->size<0x15f8||!s->player_model.ready||
    !save||initializer->save.size<GH_CORE_SAVE_BYTES){
  *frontier=0x1c2408;return GH_OBJSTEP_UNSUPPORTED;
 }
 if(!pickup->stage){
  const uint32_t hp_pair=u32(player->bytes+0x548);
  const uint16_t maximum=(uint16_t)hp_pair, hp=(uint16_t)(hp_pair>>16);
  if(key_card||road_key){
   /* OM03D9 calls 1FAA18, using the key count at +6C. */
   const size_t offset=road_key?0x6c:0x68;
   int32_t count;
   memcpy(&count,save+offset,sizeof(count));
   count=count>=8?9:count<-1?0:count+1;
   memcpy(save+offset,&count,sizeof(count));
  }else if(!heal||hp==maximum){
    const int payout = heal                                 ? heal->gold
                       : boss_currency                      ? 3000
                       : devil_currency                     ? 2000
                       : (d7_currency || thousand_currency) ? 1000
                       : large_currency                     ? 500
                       : placed_currency                    ? placed_currency
                                                            : 200;
    const uint32_t before = u32(save + 0x20);
    const gh_object_step_status status =
        gh_om_item_gold_001c2408(initializer->save, s->b.work, (uint32_t)payout);
    if (status) {
      *frontier = 0x1fa750;
      return status;
    }
#ifdef GH_NATIVE_STARTUP_QA
   fprintf(stderr,"QA_ITEM_CREDIT {\"tick\":%u,\"room\":%u,\"kind\":%u,\"price\":%d,"
      "\"before\":%u,\"after\":%u}\n",u32(work+0x210),room,(unsigned)kind,payout,before,u32(save+0x20));
#else
   (void)before;
#endif
  }
  /* 1C0E50 replenishes current HP and clears stagger. */
  if(heal){
   /* 1C0678 truncates the selected fraction before adding it. */
   const volatile float partial=(float)maximum*heal->fraction;
   const unsigned healed=(unsigned)hp+(unsigned)partial;
   const uint16_t health=(uint16_t)(healed>maximum?maximum:healed);
   memcpy(player->bytes+0x54a,&health,2);
   w32(player->bytes+0x5f4,0);
#ifdef GH_NATIVE_STARTUP_QA
   fprintf(stderr,"QA_ITEM_RECOVERY {\"tick\":%u,\"room\":%u,\"kind\":%u,\"before\":%u,"
     "\"after\":%u,\"maximum\":%u}\n",u32(work+0x210),room,(unsigned)kind,(unsigned)hp,
     (unsigned)health,(unsigned)maximum);
#endif
  }
  /* Original 13E2F8 returns without drawing. The live HUD consumes +24/+28. */
  const int devil=(u32(player->bytes+0x15f4)&0x1000u)!=0;
  const int16_t program=heal?heal->program:(boss_currency||placed_currency||devil_currency||thousand_currency)?0xdc:(d7_currency||large_currency)?0xde:
      (key_card||road_key)?0xd3:0xd4;
  pickup->sound=(gh_motion_sound_request){.model=&s->player_model,.actor=player,
      .bank=devil?2:0,.program=devil?200:program};
  pickup->stage=1;
 }
 if(pickup->stage==1){
  uint32_t voice=0;
  gh_actor_motion_status status=om_break_sound(s,&pickup->sound,&voice,frontier);
  if(status)return status==GH_ACTOR_MOTION_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE;
  memcpy(work+0x610,&kind,4);
#ifdef GH_NATIVE_STARTUP_QA
  fprintf(stderr,"QA_ITEM_AWARD {\"tick\":%u,\"room\":%u,\"kind\":%u,\"money\":%u,"
     "\"bank\":%d,\"program\":%d}\n",u32(work+0x210),room,(unsigned)kind,u32(save+0x20),
     (int)pickup->sound.bank,(int)pickup->sound.program);
#endif
  pickup->stage=2;
 }
 return GH_OBJSTEP_OK;
}

static gh_game_services_status player_prop_flight_001c8288(gh_game_services *s,
 const gh_title_player_view *view,uint32_t *frontier)
{
 fenv_t environment;
 *frontier=0x1c8288;
 if(feholdexcept(&environment))return GH_SERVICES_ASSET;
 if(fesetround(FE_TONEAREST)){
  (void)fesetenv(&environment);
  return GH_SERVICES_ASSET;
 }
 const gh_game_services_status status=player_prop_flight_body(s,view,frontier);
 if(fesetenv(&environment))return GH_SERVICES_ASSET;
 return status;
}

static gh_game_services_status player_prop_move_001c8020(gh_game_services *s,uint32_t handle,
 uint32_t entry,const gh_title_player_view *view,uint32_t *frontier)
{
 *frontier=0x1c8020;
 if(!entry||entry!=gh_om_carry_move_entry(view)||handle!=s->player_prop.handle||!s->player_prop.object||
    s->player_prop.stage!=7||view->bytes!=s->player_prop.object->view.bytes)
  return GH_SERVICES_FRONTIER;
 uint8_t *p=view->bytes;
 const uint8_t *player=s->title_player.view.bytes;
 if((u32((const uint8_t *)s->b.work+0x5d8)&0x20000000u)||(u32(p+0x250)&0x80000000u)){
  *frontier=0;return GH_SERVICES_OK;
 }
 if(p[0x2f4]||p[0x2f5]){*frontier=0x1c7f80;return GH_SERVICES_FRONTIER;}
 const gh_actor_part *part;
 if(!player||!s->title_player.view.alias_f0||!view->alias_f0||
    gh_actor_model_part_at(s->player_prop.model,0,&part)||!part->alias_d0)
  return GH_SERVICES_ASSET;
 if(!s->player_prop.move_stage){
  w32(p+0x5b4,0);
  memset(s->player_prop.give.bytes+0x46,0,2);w32(s->player_prop.give.bytes+0x4c,0);
  if(gh_hitarea_object_set_active_001fd668(&s->player_prop.give,0,frontier))return GH_SERVICES_ASSET;
  memcpy(view->alias_f0,s->title_player.view.alias_f0,12);memcpy(p+0x100,player+0x100,12);
  w32(p+0x5a8,u32(player+0x5a8));w32(p+0x444,u32(player+0x5a8)^((p[0x434]&4u)?0x80000000u:0));
  s->player_prop.move_stage=1;
 }
 if(s->player_prop.move_stage==1){
  int ended;
  const gh_actor_motion_status status=gh_actor_motion_step_00157c18(&s->player_prop.motion,
     *s->b.rate,GH_STATIC_BINARY32_REFERENCE,&ended,frontier);
  if(status)return status==GH_ACTOR_MOTION_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET;
  s->player_prop.move_stage=2;
 }
 if(s->player_prop.move_stage==2){
  float fraction;
  memcpy(&fraction,p+0x624,4);
  if(!isfinite(fraction)||fraction<0||fraction>1)return GH_SERVICES_ASSET;
  const float factors[3]={-.1f,.1f,.2f}; /* 3BDE70, 74, 78 */
  for(unsigned i=0;i<3;i++){
   float value;memcpy(&value,part->alias_d0+i*4,4);
   const volatile float delta=factors[i]*fraction;
   value+=delta;memcpy(part->alias_d0+i*4,&value,4);
  }
  const volatile float increase=fraction+.05f;
  fraction=increase>1?1:increase;memcpy(p+0x624,&fraction,4);
  s->player_prop.move_stage=3;
 }
 if(gh_actor_model_update_hierarchy_00149eb8(s->player_prop.model,GH_STATIC_BINARY32_REFERENCE)){
  *frontier=s->player_prop.model->frontier;return GH_SERVICES_ASSET;
 }
 memcpy(p+0x490,view->alias_f0,12);memcpy(p+0x5d0,p+0x100,12);
 s->player_prop.move_stage=0;s->update_diagnostic.om_updates_completed++;
 *frontier=0;
 return GH_SERVICES_OK;
}

static gh_object_step_status om_remove_sound(void *context,gh_actor_model *model,uint32_t *frontier) {
 gh_effect_status status=detach_model_effect_sound(context,model,frontier);
 return status?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_OK;
}

static gh_actor_motion_status release_stamp19_enemy(void *context,const gh_enemy_actor *enemy,uint32_t *frontier)
{
 gh_game_services *s=context;
 uint32_t handle=0;
 if(!enemy||!frontier||gh_enemy_ems_handle_for_actor(s->enemies,&enemy->entry.object,&handle)||!handle){
  if(frontier)*frontier=0x290770;
  return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 int removed=0;
 gh_actor_motion_status status=gh_enemy_ems_remove_00290770(s->enemies,&s->enemy_removal,
  handle,s->b.voices,&removed,frontier);
 if(!status)s->enemy_removal=(gh_enemy_manager_remove){0};
 return status;
}

static gh_actor_motion_status heavy_release_00290770(void *context,uint32_t handle,uint32_t *frontier)
{
 gh_game_services *s=context;
 int removed=0;
 gh_actor_motion_status status=gh_enemy_ems_remove_00290770(s->enemies,&s->enemy_removal,
    handle,s->b.voices,&removed,frontier);
 if(!status)s->enemy_removal=(gh_enemy_manager_remove){0};
 return status;
}

static gh_actor_motion_status west_devil_release_00290770(void *context,const gh_enemy_entry *entry,
 uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!entry||!frontier||!entry->handle||!s->b.work||entry->b.work!=s->b.work||
    (s->b.work->room!=0x100&&(!registered_devil_retirement_room(s->b.work->room)||
     gh_enemy_ems_transform_take_model(s->enemies,&entry->object.view)!=&entry->initialize.model.model))||
    entry->request.object_kind!=0x220||entry->request.dependency_kind!=0x220)
  return GH_ACTOR_MOTION_ARGUMENT;
 int removed=0;
 const gh_actor_motion_status status=gh_enemy_ems_remove_00290770(s->enemies,&s->enemy_removal,
    entry->handle,s->b.voices,&removed,frontier);
 if(!status)s->enemy_removal=(gh_enemy_manager_remove){0};
 return status;
}

gh_game_fixed_camera *gh_game_services_active_fixed_camera(gh_game_services *s)
{return s&&s->b.init&&s->b.init->active_camera==&s->fixed_camera.identity?&s->fixed_camera:NULL;}
gh_game_devil_camera *gh_game_services_active_devil_camera(gh_game_services *s)
{
 return s&&s->b.init->active_camera==&s->devil_camera.identity?&s->devil_camera:NULL;
}

static gh_game_pl_camera *enemy_scene_camera(gh_game_services *s)
{
 gh_game_fixed_camera *fixed=gh_game_services_active_fixed_camera(s);if(fixed)return &fixed->camera;
 gh_game_motion_camera *motion=s->b.motion_camera;
 if(motion&&s->b.init->active_camera==&motion->identity)return &motion->camera;
 gh_game_devil_camera *devil=gh_game_services_active_devil_camera(s);
 return devil?&devil->camera:&s->camera;
}

static gh_actor_motion_status r105_scenery_sound(void *context,const gh_motion_sound_request *request,
 uint32_t *handle,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(actor_sound_prepare(s,&s->enemy_sound,frontier))return GH_ACTOR_MOTION_CALLEE;
 if(!s->enemy_sound.bound){*frontier=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;}
 return gh_actor_attached_sound_motion(&s->enemy_sound,request,handle,frontier);
}

static void r105_scenery_task_0028e858(void *context,int32_t argument)
{
 gh_game_services *s=context;
 uint32_t pc=0;
 gh_enemy_ems_live live;
 s->r105_scenery_task_status=GH_SCENE_STEP_CALLEE;
 s->r105_scenery_task_frontier=0x28e858;
 if(argument||gh_enemy_ems_live_at(s->enemies,s->r105_scenery_handle,&live)||
    !live.actor||live.actor!=s->r105_scenery_action.actor||!live.model)return;
 uint8_t *actor=live.actor->view.bytes;
 /* The original +64 method for this concrete class is 2A9350(0). */
 w32(actor+0x250,u32(actor+0x250)&~0x8000u);
 w32(actor+0x5a0,u32(actor+0x5a0)&~8u);
 gh_game_event_status player=room_soft_end_player(s,&s->title_player.view,&pc);
 if(player){
  s->r105_scenery_task_frontier=pc?pc:0x12c7d0;
  if(player==GH_EVENT_UNSUPPORTED)s->r105_scenery_task_status=GH_SCENE_STEP_UNSUPPORTED;
  return;
 }
 s->r105_scenery_task_sound=(gh_motion_sound_request){.model=live.model,.actor=&live.actor->view,.bank=1,.program=0};
 uint32_t voice;
 gh_actor_motion_status sound=r105_scenery_sound(s,&s->r105_scenery_task_sound,&voice,&pc);
 if(sound){
  s->r105_scenery_task_frontier=pc?pc:0x2cba48;
  if(sound==GH_ACTOR_MOTION_UNSUPPORTED)s->r105_scenery_task_status=GH_SCENE_STEP_UNSUPPORTED;
  return;
 }
 /* 2C40C8(3004,NULL,0,0,1) selects the synchronous, text-only path. */
 const gh_scene_scenario_view scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
 scenario.bytes[0xd8]=0x04;
 scenario.bytes[0xd9]=0x30;
 w32(scenario.bytes+0xdc,0);
 scenario.bytes[0xe4]=0;
 scenario.bytes[0xe5]=0;
 gh_scene_ui_status message=gh_scenario_message_open_002c42e0(scenario,&s->scene_ui,s->b.work,0x3004,&pc);
 if(message){
  s->r105_scenery_task_frontier=pc?pc:0x2c42e0;
  if(message==GH_SCENE_UI_UNSUPPORTED)s->r105_scenery_task_status=GH_SCENE_STEP_UNSUPPORTED;
  return;
 }
 gh_soft_event_start nested={0};
 const gh_soft_event_bindings soft={.scenario=scenario,.work=s->b.work,
    .player_abort_00126770=room_soft_player_abort,.context=s};
 if(gh_scenario_start_soft_event_002c39b0(&nested,&soft,2)){
  s->r105_scenery_task_frontier=nested.frontier?nested.frontier:0x2c39b0;
  return;
 }
 int active;
 for(;;){
  message=gh_scenario_message_active_002c4350(scenario,&s->scene_ui,&active,&pc);
  if(message){s->r105_scenery_task_frontier=pc?pc:0x2c4350;return;}
  if(!active)break;
  s->r105_scenery_task_status=GH_SCENE_STEP_OK;
  if(gh_task_threads_sleep(s->scenario_threads,1)){
   s->r105_scenery_task_frontier=0x2d5aa0;
   s->r105_scenery_task_status=GH_SCENE_STEP_CALLEE;
   return;
  }
  s->r105_scenery_task_status=GH_SCENE_STEP_CALLEE;
 }
 message=gh_scenario_message_close_002c4390(scenario,&s->scene_ui,&pc);
 if(message){s->r105_scenery_task_frontier=pc?pc:0x2c4390;return;}
 gh_soft_event_end end_nested={0};
 gh_r100_script_status end=room_r100_end_live_soft(s,&end_nested,&pc);
 if(end){
  s->r105_scenery_task_frontier=pc?pc:0x2c3c10;
  if(end==GH_R100_SCRIPT_UNSUPPORTED)s->r105_scenery_task_status=GH_SCENE_STEP_UNSUPPORTED;
  return;
 }
 if(voice){
  int accepted;
  if(gh_se_voice_request_stop_00375050(s->b.voices,voice,15,&accepted)){
   s->r105_scenery_task_frontier=0x375050;
   return;
  }
 }
 /* The subsequent +BEC load is a different menu owner field. */
 s->r105_scenery_task_frontier=0x28e914;
 s->r105_scenery_task_status=GH_SCENE_STEP_UNSUPPORTED;
}

gh_scene_at_status gh_game_services_r105_jump_offer(void *context,
 const gh_scene_at_task_request *request,uint32_t *frontier)
{
 gh_game_services *s=context;
 return s?gh_r105_jump_offer_001f7858(&s->r105,request,frontier):GH_AT_ARGUMENT;
}

gh_action_step_status gh_game_services_r105_scenery_action(void *context,uint32_t entry,
 void *argument,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!s||!frontier)return GH_ACTION_STEP_ARGUMENT;
 *frontier=entry;
 if(!s->b.work||s->b.work->room!=0x105)return GH_ACTION_STEP_UNSUPPORTED;
 /* 2DC108 queues a null argument. 2DC1D0 resolves the live player
  * again, whereas the two scenery callbacks carry actual objects. */
 if(entry==0x2dbe08)return gh_game_services_player_pickup_action_002dbe08(s,argument,frontier);
 if(entry==0x2dc078)return gh_game_services_player_raised_pickup_action_002dc078(s,argument,frontier);
 if(entry==0x2dc1d0)return gh_game_services_player_interact_action_002dc1d0(s,argument,frontier);
 if(!argument)return GH_ACTION_STEP_UNSUPPORTED;
 if(entry==0x2c2138)return gh_r105_jump_action_002c2138(&s->r105,argument,frontier);
 if(entry!=0x28e7c8)return GH_ACTION_STEP_UNSUPPORTED;
 uint32_t handle;
 gh_enemy_ems_live live;
 if(gh_enemy_ems_handle_for_actor(s->enemies,argument,&handle)||!handle||
    gh_enemy_ems_live_at(s->enemies,handle,&live)||live.actor!=argument||
    live.physical_row!=8||live.actor->view.original_vtable214!=0x44a528)
  return GH_ACTION_STEP_ARGUMENT;
 if(s->r105_scenery_handle&&s->r105_scenery_handle!=handle)return GH_ACTION_STEP_ARGUMENT;
 s->r105_scenery_handle=handle;
 const gh_soft_event_bindings bindings={
  .scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},.work=s->b.work,
  .player_abort_00126770=room_soft_player_abort,.context=s};
 gh_soft_event_status status=gh_enemy2ad_action_0028e7c8(&s->r105_scenery_action,live.actor,
  &bindings,s->scenario_threads,r105_scenery_task_0028e858,s,frontier);
 return !status?GH_ACTION_STEP_OK:status==GH_SOFT_EVENT_UNSUPPORTED?GH_ACTION_STEP_UNSUPPORTED:GH_ACTION_STEP_CALLEE;
}

static gh_actor_motion_status spawn_stamp8_devil(void *context,const gh_enemy_actor *parent,
 const gh_enemy_request *request,uint32_t *frontier)
{
 gh_game_services *s=context;
 const gh_effect_create_bindings effects={.storage=player_effect_storage(s),
     .work=s->b.work,.random=&s->b.init->random,
     .atan_coeff=s->b.camera_envelope?s->b.camera_envelope->atan_coeff:NULL};
 return gh_enemy_ems_spawn_devil_002905d0(s->enemies,parent,request,&effects,
     s->enemy_sound.bound?gh_actor_attached_sound_motion:NULL,
     s->enemy_sound.bound?&s->enemy_sound:NULL,frontier);
}

static gh_object_step_status om34f_soft_event(void *context,gh_om_object *o,int begin,gh_game_pl_camera **camera,uint32_t *pc)
{
 gh_game_services *s=context;const gh_om_factory *factory=NULL;
 if(!s||!o||!o->initialization||!pc||!camera||gh_om34f_registered_owner(&o->initialization->model,&factory)!=o||factory!=&s->om_factory)return GH_OBJSTEP_ARGUMENT;
 if(s->lever_event_handle&&s->lever_event_handle!=o->handle){*pc=0x2c39b0;return GH_OBJSTEP_UNSUPPORTED;}
 if(begin){
  if(!s->lever_event_handle){s->lever_event_handle=o->handle;s->lever_soft_start=(gh_soft_event_start){0};s->lever_soft_end=(gh_soft_event_end){0};s->lever_event_stage=0;}
  if(!s->lever_event_stage){if(room_r100_start_soft(s,&s->lever_soft_start,0,pc))return GH_OBJSTEP_UNSUPPORTED;
   uint8_t *work=(uint8_t*)s->b.work;w32(work+0x5d8,u32(work+0x5d8)|0x10000u);s->lever_event_stage=1;}
  if(s->lever_event_stage==1){const float local[3]={1,1,4};float matrix[16],eye[4],target[3];
   memcpy(matrix,o->view.bytes+0x80,64);memcpy(target,o->view.bytes+0xb0,12);
   if(gh_scene_at_apply_world_001508d8(matrix,local,eye)){*pc=0x30a2b0;return GH_OBJSTEP_UNSUPPORTED;}
   if(gh_game_camera_bind_fixed_00138eb8(&s->fixed_camera,s->b.init,eye,target,pc))return GH_OBJSTEP_UNSUPPORTED;s->lever_event_stage=2;}
  if(s->lever_event_stage!=2){*pc=0x1a4bd0;return GH_OBJSTEP_ARGUMENT;}
 }else{
  if(!s->lever_event_handle||s->lever_event_stage<2){*pc=0x1a4cf8;return GH_OBJSTEP_ARGUMENT;}
  if(s->lever_event_stage==2){if(gh_game_camera_restore_00138d40(s->b.init)){*pc=0x138d40;return GH_OBJSTEP_UNSUPPORTED;}s->lever_event_stage=3;}
  if(room_r100_end_live_soft(s,&s->lever_soft_end,pc))return GH_OBJSTEP_UNSUPPORTED;
  uint8_t *work=(uint8_t*)s->b.work;w32(work+0x5d8,u32(work+0x5d8)&~0x10000u);s->lever_event_handle=0;s->lever_event_stage=0;
 }
 *camera=enemy_scene_camera(s);*pc=0;return GH_OBJSTEP_OK;
}
gh_action_step_status gh_game_services_r804_prompt(void *context, void *argument, uint32_t *pc)
{
  gh_game_services *s = context;
  if (!s || !argument || !pc)
    return GH_ACTION_STEP_ARGUMENT;
  *pc = 0x2376c0;
  gh_enemy_ems_live live = {0};
  if (!s->b.work || s->b.work->room != 0x804 || !s->player_grab_attacker ||
      gh_enemy_ems_live_at(s->enemies, s->player_grab_attacker, &live) || !live.enemy202 ||
      live.actor != &live.enemy202->entry.object ||
      live.model != &live.enemy202->entry.initialize.model.model || live.actor->view.bytes != argument ||
      live.enemy202->entry.b.init != s->b.init ||
      !gh_enemy_r804_hold56_prompt_002376c0(live.model, argument))
    return GH_ACTION_STEP_UNSUPPORTED;
  *pc = 0;
  return GH_ACTION_STEP_OK;
}
gh_action_step_status gh_game_services_om34f_action(void *context,uint32_t entry,void *argument,uint32_t *pc)
{
 gh_game_services *s=context;if(!s||!pc||!argument)return GH_ACTION_STEP_ARGUMENT;*pc=entry;
 if(entry!=0x1a4b90&&entry!=0x1a4bb0)return GH_ACTION_STEP_UNSUPPORTED;
 size_t index;for(index=0;index<s->om_factory.count;index++)if(argument==s->om_factory.objects+index)break;
 if(index==s->om_factory.count||index>=s->om_frames_capacity||!s->om_frames)return GH_ACTION_STEP_UNSUPPORTED;
 gh_om_frame_state *frame=s->om_frames+index;gh_om_object *o=s->om_factory.objects+index;void *live=NULL;
 if(gh_room_object_lookup(&s->pools,o->handle,GH_ROOM_OBJECT_OM,&s->om_factory,&live)||live!=o||frame->object!=o||frame->handle!=o->handle||!frame->complete)return GH_ACTION_STEP_UNSUPPORTED;
 const gh_object_step_status status=gh_om34f_button_action_001a4b90(frame,entry,pc);
 return !status?GH_ACTION_STEP_OK:status==GH_OBJSTEP_UNSUPPORTED?GH_ACTION_STEP_UNSUPPORTED:GH_ACTION_STEP_CALLEE;
}
/* Share the real effect, SE and collision callbacks between cOm Move and
 * the room scenario's direct calls to the same objects. */
static gh_om_frame_runtime room_om_runtime(gh_game_services *s)
{
 return (gh_om_frame_runtime){.init=s->b.init,.canonical_rate=s->b.rate,
   .solids=&s->collision_solids,.context=s,.break_effect=om_break_effect,.create_effect=om_create_effect,
   .break_sound=om_break_sound,.origin_sound=om_origin_sound,.break_collision=om_break_collision,.remove_sound=om_remove_sound,.stop_sound=om_stop_sound,.catapult_impact_sound=om_catapult_impact_sound,.ik_globals=s->b.motion_ik_globals,.release_effect=om_motion_effect,
  .throw_fuse_effect=om364_fuse_effect,.throw_blast_effect=om364_blast_effect,.stop_throw_voice=om364_stop_voice,.lever_event=om34f_soft_event,
   .fragment_atan_coeff=s->b.camera_envelope?s->b.camera_envelope->atan_coeff:NULL,
   .action_buttons=&s->action_buttons,.resolve_actor=om_canopy_actor,.scene_tables=&s->scene_tables,
   .drop_item=om_box_drop_item_002923e8,.award_item=om_item_award_001c2408,
   .mount_release=room_mount_release_001a7f58};
}

gh_game_services_status gh_game_services_move_actor_with_render(gh_game_services*s,uint32_t handle,
 uint32_t entry,int16_t delta,const gh_title_player_view*v,const gh_boot_work*work,
 const gh_game_actor_render_provider*provider,uint32_t*f){
 if(f)*f=0;if(!s||!v||!f||work!=s->b.work)return GH_SERVICES_ARGUMENT;
 s->update_diagnostic.last_move_handle=handle;s->update_diagnostic.last_move_entry=entry;
 gh_services_esp14_slot *effect_actor=model_effect_actor(s,handle);
 if(effect_actor){
  gh_esp14_model *child=&effect_actor->instance.child;
  if(entry!=0x2b8850||delta||v->bytes!=child->object.view.bytes||v->size!=child->object.view.size){
   *f=entry;return GH_SERVICES_FRONTIER;
  }
  gh_effect_status status=gh_esp14_model_move_002b8850(child,work,GH_STATIC_BINARY32_REFERENCE,f);
  return !status?GH_SERVICES_OK:status==GH_EFFECT_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET;
 }
 gh_event_actor_factory *event_actor=event_actor_for_handle(s,handle);
 if(event_actor){
  gh_title_player_view registered;
  if(delta){*f=entry;return GH_SERVICES_FRONTIER;}
  if(gh_event_actor_factory_view(event_actor,handle,&registered)||v->bytes!=registered.bytes||
     v->size!=registered.size||v->alias_f0!=registered.alias_f0){*f=entry;return GH_SERVICES_ASSET;}
  if(entry==0x27a320||entry==0x27ae10){
   gh_event_actor_extra *extra=s->event_actor_extra;
   *f=entry;
   if(!extra)return GH_SERVICES_ASSET;
   const unsigned accessory=entry==0x27ae10?1:event_actor==&extra->ev04_accessory[2]?2:0;
   if(event_actor!=&extra->ev04_accessory[accessory])return GH_SERVICES_ASSET;
   gh_cloth_step_bindings cloth={.templates=s->b.cloth_templates,.globals=s->b.cloth_globals,
    .random=&s->b.init->random,.actors=&s->scene_tables,
    .matrix_policy=GH_STATIC_BINARY32_REFERENCE,.random_policy=GH_FRAME_CHOP_REFERENCE};
   gh_event_pendulum_call *call=&s->event_accessory_cloth[accessory];
   gh_game_event_status status=gh_game_event_accessory_move_0027a320(call,event_actor,
    &extra->ev04_accessory_springs[accessory],work,&cloth,s->b.player_shared_vector,f);
   if(!status)memset(call,0,sizeof(*call));
   return !status?GH_SERVICES_OK:status==GH_EVENT_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET;
  }
  if(entry!=0x2b6930){*f=entry;return GH_SERVICES_FRONTIER;}
  const size_t capacity=sizeof(s->event_actor_move)/sizeof(*s->event_actor_move);
  const int accessory=s->event_actor_extra&&event_actor==&s->event_actor_extra->olivia_accessory;
  const size_t index=accessory?capacity-1:event_actor->actor_index;
  if(!accessory&&index>=capacity-1){*f=entry;return GH_SERVICES_ASSET;}
  gh_services_event_move_shadow shadow={s,provider,&s->event_actor_move[index].shadow};
  gh_game_event_status status=gh_game_event_simple_move_with_tails_002b6930(&s->event_actor_move[index].move,
    event_actor,s->b.player_shared_vector,provider?event_move_shadow:NULL,&shadow,event_move_tail,s,f);
  if(!status){
   memset(&s->event_actor_move[index].shadow,0,sizeof(s->event_actor_move[index].shadow));
   memset(&s->event_actor_move[index].pendulum,0,sizeof(s->event_actor_move[index].pendulum));
  }
  return !status?GH_SERVICES_OK:status==GH_EVENT_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET;
 }
 gh_enemy_ems_live enemy;
 gh_scene_placement_status ee=gh_enemy_ems_live_at(s->enemies,handle,&enemy);
 if(ee){*f=entry;return enemy_place_error(ee);}
 if(enemy.actor){
  if(v->bytes!=enemy.actor->view.bytes||v->size!=enemy.actor->view.size||v->alias_f0!=enemy.actor->view.alias_f0){
   *f=entry;return GH_SERVICES_ASSET;
  }
  if(delta){*f=entry;return GH_SERVICES_FRONTIER;}
  if(enemy.devil){
   if(entry!=0x208be0){*f=entry;return GH_SERVICES_FRONTIER;}
   if(s->scene_at.ready){
    gh_bundle room;
    if(gh_game_room_pack_bundle(&s->room_pack,&room)){*f=0x31ccf0;return GH_SERVICES_ASSET;}
    gh_actor_motion_status bound=gh_enemy_ems_devil_bind_scene_jump(s->enemies,handle,&s->scene_at,&room);
    if(bound){*f=0x2c2b58;return bound==GH_ACTOR_MOTION_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET;}
   }
   /* A completed129718 cursor belongs to the preceding successful grab.
    * Reset only on the next original4B opening, never on a paused arg5. */
   if(s->devil_player_grab.stage==6&&v->bytes[0x2f4]==0&&v->bytes[0x2f5]==0x4b&&
      !v->bytes[0x2f6]&&!v->bytes[0x2f7])s->devil_player_grab=(gh_player_devil_grab_call){0};
   s->enemy_opacity=(gh_object_opacity_environment){s->b.init,enemy_scene_camera(s),&s->title_player.view,1};
   gh_actor_motion_status status=gh_enemy_ems_devil_step_00208be0(s->enemies,handle,&s->devil_camera,
       s->b.camera_follow,&s->enemy_opacity,&s->step.nearcheck,
       &(gh_effect_create_bindings){.storage=player_effect_storage(s),.work=work,
           .random=&s->b.init->random,.model=enemy.model,.atan_coeff=s->b.camera_envelope?s->b.camera_envelope->atan_coeff:NULL},
       &s->title_player.view,s->b.boot_elf,s->b.boot_elf_bytes,f);
   return !status?GH_SERVICES_OK:status==GH_ACTOR_MOTION_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET;
  }
  if ((entry == 0x278390 || entry == 0x277568) && enemy.enemy3031) {
    if (actor_sound_prepare(s, &s->enemy_sound, f))
      return GH_SERVICES_ASSET;
   const gh_player_target_bindings targets=gh_game_services_scene_targets(s);
   const gh_actor_motion_status status=gh_enemy_ems_move_3031(s->enemies,handle,&s->title_player.view,
       s->b.frame_random,&targets,s->enemy_sound.bound?gh_actor_attached_sound_motion:NULL,
                               s->enemy_sound.bound ? &s->enemy_sound : NULL, f);
    return !status                                 ? GH_SERVICES_OK
           : status == GH_ACTOR_MOTION_UNSUPPORTED ? GH_SERVICES_FRONTIER
                                                   : GH_SERVICES_ASSET;
  }
  if(entry==0x28e420){
   const gh_object_opacity_environment opacity={s->b.init,enemy_scene_camera(s),&s->title_player.view,1};
   const gh_actor_motion_status status=gh_enemy_ems_move_2ad_0028e420(s->enemies,handle,
       &opacity,s->b.boot_elf,s->b.boot_elf_bytes,s->b.voices,r105_scenery_sound,s,f);
   return !status?GH_SERVICES_OK:status==GH_ACTOR_MOTION_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET;
  }
  if(enemy.other_move){
   gh_enemy_other_move *move=enemy.other_move;
   if(move->original_returned)*move=(gh_enemy_other_move){0};
   gh_actor_motion_status status;
   if(entry==0x2856c0&&enemy.enemy2a2){
    if(actor_sound_prepare(s,&s->enemy_sound,f))return GH_SERVICES_ASSET;
    s->enemy_opacity=(gh_object_opacity_environment){s->b.init,enemy_scene_camera(s),&s->title_player.view,1};
    if(!s->player_idle_bindings.targets.resolve)s->player_idle_bindings.targets=gh_game_services_scene_targets(s);
    status=gh_enemy_other_move_bind_targets(move,&s->player_idle_bindings.targets);
    if(!status)status=gh_enemy_other_move_bind_2a2_services(move,&s->enemy_opacity,enemy_motion_effect,s,
       s->enemy_sound.bound?gh_actor_attached_sound_motion:NULL,s->enemy_sound.bound?&s->enemy_sound:NULL);
    if(!status)status=gh_enemy_other_move_bind_2a2_offer(move,heavy_offer_item_0028645c,&s->om_factory,handle);
    if(!status)status=gh_enemy_other_move_bind_navigation(move,&s->step.nearcheck);
    if(!status)status=gh_enemy_other_move_bind_death(move,&s->room_state,s->b.save,heavy_release_00290770,s);
    if(!status){move->create_effect=om_create_effect;move->create_effect_context=s;}
    if(!status)status=gh_enemy2a2_move_002856c0(move,enemy.enemy2a2,&s->title_player.view);
#ifdef GH_NATIVE_STARTUP_QA
    if(work->room==0x100&&enemy.actor->view.size>=0x642&&
       !enemy.actor->view.bytes[0x54a]&&!enemy.actor->view.bytes[0x54b]&&
       enemy.actor->view.bytes[0x2f4]==2){
     const uint8_t *raw=enemy.actor->view.bytes;
     int room_dead=-1;
     (void)gh_r100_enemy_dead_0028fb38(&s->room_state,enemy.actor,&room_dead);
     uint16_t kills=0,total=0;
     if(s->b.save.bytes&&s->b.save.size>=GH_CORE_SAVE_BYTES){
      memcpy(&kills,s->b.save.bytes+0x96,2);memcpy(&total,s->b.save.bytes+0xbb6,2);
     }
     fprintf(stderr,"QA_R100_HEAVY_DEATH {\"work_clock\":%u,\"handle\":%u,\"stamp\":%u,"
       "\"hp\":0,\"state\":%u,\"alpha_bits\":%u,\"room_dead\":%d,\"npc_kills\":%u,"
       "\"total_npc_kills\":%u,\"manager_published\":%u,\"status\":%u,\"frontier\":%u,\"returned\":%u}\n",
       u32((const uint8_t *)work+0x210),handle,(unsigned)(raw[0x640]|(unsigned)raw[0x641]<<8),
       u32(raw+0x2f4),u32(raw+0x24c),room_dead,kills,total,
       enemy.model->enemy_entry?(unsigned)enemy.model->enemy_entry->published:0,
       (unsigned)status,move->frontier,move->original_returned);
    }
#endif
   }else if(entry==0x1c9860&&enemy.weapon){
     /*3BDE94 ->1CF140 runs on the frame after the original fade reaches0. */
     if (gh_r804_broken362_model(enemy.model) && u32(enemy.actor->view.bytes + 0x2f4) == 1) {
       if (u32(enemy.actor->view.bytes + 0x250) & 0x80000000u)
         return GH_SERVICES_OK;
       enemy.actor->view.bytes[0x531] = 0xff;
       status = gh_enemy_ems_mark_loose_weapon_00312708(s->enemies, handle, s->b.voices, f);
       return !status                                 ? GH_SERVICES_OK
              : status == GH_ACTOR_MOTION_UNSUPPORTED ? GH_SERVICES_FRONTIER
                                                      : GH_SERVICES_ASSET;
     }
    if(!enemy.weapon->parent&&!enemy.weapon->parent_model){
     const gh_om_frame_runtime ground={.init=s->b.init,.scene_tables=&s->scene_tables,.context=s,
         .break_effect=om_break_effect,.create_effect=om_create_effect,.break_sound=om_break_sound,
         .release_effect=om_motion_effect};
     status=gh_enemy363_ground_move_001c9860(move,enemy.weapon,&ground);
    }else{
     gh_held_weapon_effect_context effects={s,&enemy.actor->view};
     move->create_effect=om_create_effect;move->create_effect_context=s;
     status=gh_enemy363_move_001c9860(move,enemy.weapon,held_weapon_motion_effect,&effects);
    }
   }else{*f=entry;return GH_SERVICES_FRONTIER;}
   if(status||!move->original_returned){
    *f=move->frontier?move->frontier:entry;
    return status==GH_ACTOR_MOTION_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET;
   }
   return GH_SERVICES_OK;
  }
  if(entry!=0x208be0||!enemy.move202||!enemy.enemy202){*f=entry;return GH_SERVICES_FRONTIER;}
  if(enemy.enemy202->d140_cancelled){*f=0x20d140;return GH_SERVICES_FRONTIER;}
  gh_enemy202_move *move=enemy.move202;
  if(move->original_returned)*move=(gh_enemy202_move){0};
  if(actor_sound_prepare(s,&s->enemy_sound,f))return GH_SERVICES_ASSET;
  const gh_title_player_view *enemy_view=&enemy.enemy202->entry.object.view;
  if (s->enemy_sound.bound && gh_enemy_r704_model(enemy.model)) {
    const gh_voice_status status = gh_se_voice_bind_external_adx(
        s->b.voices, s->b.assets->dvd->disc, s->b.sound_control, s->b.boot_elf, s->b.boot_elf_bytes);
    if (status) {
      *f = gh_se_voice_frontier(s->b.voices);
      if (!*f)
        *f = 0x2ca34c;
      return status == GH_VOICE_UNSUPPORTED ? GH_SERVICES_FRONTIER : GH_SERVICES_ASSET;
    }
  }
  if(s->enemy_sound.bound&&s->b.work->room==0x100&&enemy_view->size>=0x642&&
     enemy_view->bytes[0x2f4]==1&&enemy_view->bytes[0x2f5]==0x1d&&
     u32(enemy_view->bytes+0x564)==0x200&&(u32(enemy_view->bytes+0x640)&0xffffu)==20){
   gh_voice_status voice=gh_se_voice_bind_external_adx(s->b.voices,s->b.assets->dvd->disc,
       s->b.sound_control,s->b.boot_elf,s->b.boot_elf_bytes);
   if(voice){
    *f=gh_se_voice_frontier(s->b.voices);
    if(!*f)*f=0x2ca34c;
    return voice==GH_VOICE_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET;
   }
  }
  if(s->enemy_sound.bound){
   enemy.enemy202->motion.motion.b.sound=gh_actor_attached_sound_motion;
   enemy.enemy202->motion.motion.b.sound_context=&s->enemy_sound;
  }
  s->enemy_opacity=(gh_object_opacity_environment){s->b.init,enemy_scene_camera(s),&s->title_player.view,1};
  move->projectile_factory=&s->om_factory;
  move->r704_split_camera=gh_enemy_r704_model(enemy.model)?&s->devil_camera:NULL;
  move->r704_split_follow=gh_enemy_r704_model(enemy.model)?s->b.camera_follow:NULL;
  move->enemies=s->enemies;
  move->death_item_spawn=enemy_drop_item_002923e8;
  move->death_item_context=s;
  gh_actor_motion_status e=gh_enemy202_move_bind_navigation(move,&s->step.nearcheck);
  /* 271410 already selected and allocated the spring profile at Entry. */
  if(!e&&enemy.enemy202->tail.springs_ready){
   const gh_cloth_step_bindings cloth={.templates=s->b.cloth_templates,.globals=s->b.cloth_globals,
    .random=&s->b.init->random,.actors=&s->scene_tables,.matrix_policy=GH_STATIC_BINARY32_REFERENCE,
    .random_policy=GH_FRAME_CHOP_REFERENCE};
   e=gh_enemy204_move_bind_springs(move,&cloth,s->b.player_shared_vector);
  }
  const gh_player_target_bindings targets=gh_game_services_scene_targets(s);
  if(!e)e=gh_enemy202_move_bind_targets(move,&targets);
  /* PL00 construction publishes +698 NULL; positive writers require a typed owner. */
  if(!e&&!move->stage&&s->title_player.view.size>=0x69c&&!u32(s->title_player.view.bytes+0x698))
   e=gh_enemy202_move_bind_player_aux_698(move,NULL);
  if(!e)e=gh_enemy202_move_bind_opacity(move,&s->enemy_opacity);
  if(!e)e=gh_enemy202_move_bind_near_sound(move,enemy_ema2_near_sound,s);
  if(!e)e=gh_enemy202_move_bind_room_state(move,&s->room_state);
  /* 274150 and the periodic 24BDA0 query both use the active scene.
   * Bind its units and JMP table together, including late boss rooms. */
  if(!e&&s->scene_at.ready){
   gh_bundle room;
   if(gh_game_room_pack_bundle(&s->room_pack,&room)){*f=0x31ccf0;return GH_SERVICES_ASSET;}
   e=gh_enemy202_move_bind_scene_jump(move,&s->scene_at,&room);
  }
  if(!e){if(move->stage&&move->grab_frame_random!=s->b.frame_random)e=GH_ACTOR_MOTION_ARGUMENT;else move->grab_frame_random=s->b.frame_random;}
  if(!e)e=gh_enemy202_move_bind_player_grab(move,player_grab_00129718,s,&s->action_buttons);
  if(!e)e=gh_enemy202_move_bind_death_release(move,release_stamp19_enemy,s);
  if(!e)e=gh_enemy202_move_bind_devil_spawn(move,spawn_stamp8_devil,s);
  if(!e&&s->b.camera_envelope){
   const gh_effect_create_bindings impact={.storage=player_effect_storage(s),
    .work=s->b.work,.random=&s->b.init->random,.atan_coeff=s->b.camera_envelope->atan_coeff};
   e=gh_enemy202_move_bind_impact(move,&impact);
  }
  if(!e)e=gh_enemy202_move_00208be0(move,enemy.enemy202,&s->title_player.view,s->b.boot_elf,s->b.boot_elf_bytes);
  if(e){*f=move->frontier?move->frontier:entry;return e==GH_ACTOR_MOTION_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET;}
  return move->original_returned?GH_SERVICES_OK:GH_SERVICES_ASSET;
 }
  if(handle==s->player_child.handle&&s->player_child.complete&&v->bytes==s->player_child.object.view.bytes&&v->size==s->player_child.object.view.size){
   if(entry!=0x100530||delta){*f=entry;return GH_SERVICES_FRONTIER;}
   if(s->child_update.original.original_returned)s->child_update=(gh_child_wind_update){0};
   gh_child_move_bindings child={.cloth={.springs=&s->child_tail.springs,.attachment=&s->player_attachment,
     .templates=s->b.cloth_templates,.globals=s->b.cloth_globals,.random=&s->b.init->random,.actors=&s->scene_tables,
     .matrix_policy=GH_STATIC_BINARY32_REFERENCE,.random_policy=GH_FRAME_CHOP_REFERENCE},.work=s->b.work,.work5f4=&s->title_player.view};
   gh_title_player_status e=gh_game_player_child_update_wind_00100530(&s->child_update,&child,s->b.player_shared_vector);*f=s->child_update.original.frontier;
   if(e)return e==GH_PLAYER_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET;
   if(s->child_update.original.original_returned){s->update_diagnostic.child_updates_completed++;return GH_SERVICES_OK;}return GH_SERVICES_ASSET;
  }
 /* Resolve the existing factory registry; metadata below is a continuation
  * per canonical object, not a second object/model or list. */
 void*om_object=NULL;
 if(!gh_room_object_lookup(&s->pools,handle,GH_ROOM_OBJECT_OM,&s->om_factory,&om_object)){
  size_t index;for(index=0;index<s->om_factory.count;index++)if(om_object==s->om_factory.objects+index)break;
  if(index>=s->om_factory.count||index>=s->om_factory.capacity){*f=entry;return GH_SERVICES_ASSET;}
  if(!s->om_frames){s->om_frames=calloc(s->om_factory.capacity,sizeof(*s->om_frames));if(!s->om_frames){*f=entry;return GH_SERVICES_MEMORY;}s->om_frames_capacity=s->om_factory.capacity;}
  if(s->om_frames_capacity!=s->om_factory.capacity){*f=entry;return GH_SERVICES_BUSY;}
  if(s->player_prop.handle==handle){
   if(s->player_prop.stage==8||s->player_prop.stage==9){
    if(!entry||entry!=gh_om_carry_move_entry(v)||delta){*f=entry;return GH_SERVICES_FRONTIER;}
    return player_prop_flight_001c8288(s,v,f);
   }
   return delta?GH_SERVICES_FRONTIER:player_prop_move_001c8020(s,handle,entry,v,f);
  }
  gh_om_frame_state*state=s->om_frames+index;
  gh_object_opacity_environment environment={s->b.init,enemy_scene_camera(s),&s->title_player.view,1};
  gh_object_step_status environment_status=gh_om_frame_bind_environment(state,&environment);
  if(environment_status){*f=state->frontier?state->frontier:entry;return GH_SERVICES_ASSET;}
  gh_om_frame_runtime runtime=room_om_runtime(s);
  gh_object_step_status runtime_status=gh_om_frame_bind_runtime(state,&runtime);
  if(runtime_status){*f=state->frontier?state->frontier:entry;return GH_SERVICES_ASSET;}
  if(state->complete){gh_object_step_status e=gh_om_frame_next_call(state);if(e){*f=state->frontier?state->frontier:entry;return GH_SERVICES_ASSET;}}
  gh_object_move_request q={.handle=handle,.original_entry=entry,.this_delta=delta,.actor=*v};
  gh_object_step_status e=gh_om_frame_move(state,&s->om_factory,&q,work,GH_STATIC_BINARY32_REFERENCE,f);
#ifdef GH_NATIVE_STARTUP_QA
  if(e&&state->object&&v->bytes&&v->size>=0x2f8){
   const gh_om_object *obj=state->object;
   /* CreateObj has no OMS source. Keep both origins and the live actor
    * visible when an award fails before the callee sets a frontier. */
   const unsigned kind=obj->runtime_created?obj->runtime_kind:obj->source.type;
   fprintf(stderr,"QA_OM_MOVE_STOP {\"tick\":%u,\"room\":%u,\"handle\":%u,\"kind\":%u,"
      "\"entry\":\"%08X\",\"pc\":\"%08X\",\"state\":%u,\"phase\":%u,\"special_phase\":%u,\"status\":%d,"
      "\"runtime\":%u,\"placement_kind\":%u,\"actor_kind\":%u,\"item_kind\":%u,"
      "\"resource_kind\":%u,\"registered\":%u,\"pickup_stage\":%u,\"benefit_stage\":%u,"
      "\"item634\":%u,\"item660\":%u,\"actor_size\":%zu}\n",
      u32((const uint8_t *)work+0x210),work->room,handle,kind,
      entry,*f,u32(v->bytes+0x2f4),state->phase,state->special_phase,e,
      obj->runtime_created,obj->source.type,v->size>=0x300?u32(v->bytes+0x2fc)>>16:0u,
      obj->item_kind,obj->resource.kind,obj->registered,state->pickup.stage,state->pickup.heat_benefit.stage,
      v->size>=0x638?u32(v->bytes+0x634):0u,v->size>0x660?v->bytes[0x660]:0u,v->size);
  }
#endif
  if(e)return e==GH_OBJSTEP_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET;
  if(!state->complete){*f=state->frontier?state->frontier:entry;return GH_SERVICES_ASSET;}s->update_diagnostic.om_updates_completed++;return GH_SERVICES_OK;
 }
 const gh_title_player_view*canonical=NULL;
 if(gh_game_player_factory_scalar_view(&s->player_factory,handle,&canonical)||canonical->bytes!=v->bytes||canonical->size!=v->size){*f=entry;return GH_SERVICES_FRONTIER;}
 if(entry!=0x108ab0||delta){*f=entry;return GH_SERVICES_FRONTIER;}
 if(!s->player_tail.complete||!s->player_model.ready){*f=0x107f58;return GH_SERVICES_FRONTIER;}
 s->player_frame_effects=player_effect_storage(s);
 /* Original107F58 stage12 published target644=NULL; retain one current slot.
  * Later unimplemented writers are detected by the expected-token check. */
 if(!s->player_target_644.known)s->player_target_644=(gh_player_tail_target_slot){.known=1};
 const gh_title_player_view *grab_attacker=NULL;
 uint8_t grab_attacker_retired=0;
 int balcony_grab=0;
 gh_object_view grab_resource={0};
 if(s->player_frame.bound){
  grab_attacker=s->player_frame.b.grab_attacker;
  grab_attacker_retired=s->player_frame.b.grab_attacker_retired;
  grab_resource=s->player_frame.b.grab_resource;
 } else if (s->player_grab_attacker &&
            ((v->bytes[0x2f4] == 1 &&
              (v->bytes[0x2f5] == 8 || v->bytes[0x2f5] == 9 || v->bytes[0x2f5] == 0xa ||
               v->bytes[0x2f5] == 0xb ||
               (v->bytes[0x2f5] == 0xc && s->b.work->room == 0x701) ||
               ((v->bytes[0x2f5] == 0x13 || v->bytes[0x2f5] == 0x11) && s->b.work->room == 0x804) ||
               v->bytes[0x2f5] == 0xd || v->bytes[0x2f5] == 0xf || v->bytes[0x2f5] == 0x14 ||
               (v->bytes[0x2f5] == 0x16 && s->b.work->room == 0x702) ||
               v->bytes[0x2f5] == 0x1b || v->bytes[0x2f5] == 0x18 || v->bytes[0x2f5] == 0x19)) ||
             (v->bytes[0x2f4] == 0 && v->bytes[0x2f5] == 0x39))) {
   gh_enemy_ems_live grab = {0};
   const gh_scene_placement_status lookup =
       gh_enemy_ems_live_at(s->enemies, s->player_grab_attacker, &grab);
   if (!lookup && grab.enemy202) {
     grab_attacker = &grab.enemy202->entry.object.view;
     /*129788 wrote class1/0C and the canonical EMS handle. Resolve it
      *before paired_grab's certificate and handle publication; the general
      *class1 allowlist previously omitted0C entirely. */
     if (v->bytes[0x2f4] == 1 && v->bytes[0x2f5] == 0xc && !r701_em26_player_pair(s, grab_attacker)) {
       *f = 0x11c988;
       return GH_SERVICES_FRONTIER;
     }
     grab_resource = grab.enemy202->entry.resource;
     /* The exchanged EM04 keeps PL00+694 for its 520/538 borrow, too. */
     balcony_grab = ((v->bytes[0x2f4] == 1 && v->bytes[0x2f5] == 0xa) ||
                     (!v->bytes[0x2f4] && v->bytes[0x2f5] == 0x39)) &&
                    gh_enemy_entry_model_is_r103_balcony(grab.model);
   } else if (!lookup && v->bytes[0x2f4] == 1 && v->bytes[0x2f5] == 0xd && grab.devil &&
              grab.physical_row == 64 && grab.devil_entry && grab.actor == &grab.devil_entry->object &&
              grab.devil_entry->published && grab.devil_entry->b.init == s->b.init &&
              grab.devil_entry->b.work == s->b.work && grab.model &&
              grab.model->root.bytes == grab.actor->view.bytes &&
              gh_enemy_entry_devil_hold_source(grab.devil_entry)) {
     grab_attacker = &grab.devil_entry->object.view;
     grab_resource = grab.devil_entry->resource;
   } else {
     const gh_room_state *room = &s->room_state;
     const unsigned stamp = s->player_grab_escape_stamp;
     const int room_id = s->b.work->room;
     const uint8_t *retired_row = NULL;
     /* The canonical arg1D callback publishes this typed stamp before unlink.
    * Phase1 keeps the player's own bound motion; never recreate a dead actor. */
     const int west_counter_borrow =
         room_id == 0x100 && stamp == 31 && s->player_motion.bound && s->player_motion.complete &&
         s->player_motion.b.model == &s->player_model && s->player_motion.b.work == s->b.work &&
         s->player_motion.b.resource && s->player_motion.b.resource_bytes >= 0x540;
     const int authored =
         (room_id == 0x100 && stamp == 20) || west_counter_borrow ||
         (room_id == 0x102 && (stamp == 11 || stamp == 3 || stamp == 7)) ||
         (room_id == 0x103 && (stamp == 2 || stamp == 3)) ||
         gh_enemy_ems_retired_em27_escape(s->enemies, s->player_grab_attacker, &s->title_player.view);
     if (!lookup && !grab.actor && authored && v->bytes[0x2f4] == 0 && v->bytes[0x2f5] == 0x39 &&
         v->bytes[0x2f6] == 1 && room->record && room->record->room == room_id && room->active &&
         room->size >= 12 && room->active[8] <= 64 && 12 + (size_t)room->active[8] * 24 <= room->size) {
       for (unsigned i = 0; i < room->active[8]; ++i) {
         const uint8_t *row = room->active + 12 + i * 24;
         if (row[0x13] != stamp)
           continue;
         retired_row = row;
         grab_attacker_retired =
             (row[0x14] == 1 && (!west_counter_borrow || (!row[0x10] && !row[0x11] && row[0x12] == 2)));
         break;
       }
     }
#ifdef GH_NATIVE_STARTUP_QA
   if(room_id==0x100&&stamp==31&&
      (!grab_attacker_retired||!s->player_frame.b.grab_attacker_retired))
    fprintf(stderr,"QA_R100_RETIRED_ESCAPE {\"work_clock\":%u,\"handle\":%u,\"stamp\":%u,"
      "\"state\":%u,\"lookup\":%d,\"live_actor\":%u,\"live_enemy\":%u,"
      "\"retired_row\":%u,\"row_retired\":%u,\"row_appearance\":%u,\"row_dependency\":%u,"
      "\"row_kind\":%u,\"motion_bound\":%u,\"motion_complete\":%u,\"motion_owner\":%u,"
      "\"motion_resource_bytes\":%zu,\"sequence_offset\":%zu,\"accepted\":%u}\n",
      u32((const uint8_t *)s->b.work+0x210),s->player_grab_attacker,stamp,u32(v->bytes+0x2f4),
      lookup,grab.actor!=NULL,grab.enemy202!=NULL,retired_row!=NULL,retired_row?retired_row[0x14]:0,
      retired_row?retired_row[0x10]:0,retired_row?retired_row[0x11]:0,retired_row?retired_row[0x12]:0,
      s->player_motion.bound,s->player_motion.complete,s->player_motion.b.model==&s->player_model,
      s->player_motion.b.resource_bytes,s->player_motion.sequence_offset,grab_attacker_retired);
#else
   (void)retired_row;
#endif
   if(!grab_attacker_retired){
    *f=v->bytes[0x2f5]==0x39?0x117600:v->bytes[0x2f5]==8?0x11baf8:
       v->bytes[0x2f5]==0xa?0x11c348:v->bytes[0x2f5]==0xb?0x11c608:0x11d4b0;
    return GH_SERVICES_FRONTIER;
   }
  }
 }
 /* 129718 captured the same live lender as original PL00+694. Carry its
  * canonical handle to 11C608 wherever that registered resource is used;
  * the original paired callback has no room predicate. Retain a suspended
  * frame's identity rather than resolving a later callback's handle. */
 const int registered_long=grab_attacker&&!grab_attacker_retired&&
    gh_enemy_ems_default_long_grab_model(s->enemies,grab_attacker)!=NULL;
 /* PL00+694 is also the lender during the short-grab escape. Keep
  * its generation-bearing handle through 117600, just as 129718 did
  * at capture. 117600 checks the live actor and the borrowed bundle. */
 /* Once 56E reaches zero, 117760 skips the attacker read. Keep the
  * original handle for the stored 538 borrow even after the attacker's
  * own motion changes. 117600 still checks PL00 and the resource. */
 const int registered_escape=!v->bytes[0x2f4]&&v->bytes[0x2f5]==0x39&&
    ((grab_attacker&&!grab_attacker_retired&&
      gh_enemy_ems_default_short_grab_model(s->enemies,grab_attacker)!=NULL)||
     gh_enemy_ems_em27_escape_motion(s->enemies,s->player_grab_attacker,&s->title_player.view,NULL)!=0);
 /* The paired receiver checks the live EMS actor, handle, MD2 and
  * resource before borrowing C80. Preserve the captured handle here. */
 gh_enemy_ems_live r702_pair_live = {0};
 const int r702_far_pair = grab_attacker && !grab_attacker_retired &&
                           (s->b.work->room == 0x702 || s->b.work->room == 0x701) && v->bytes[0x2f4] == 1 &&
                           v->bytes[0x2f5] == 0x16 && s->player_grab_attacker &&
                           !gh_enemy_ems_live_at(s->enemies, s->player_grab_attacker, &r702_pair_live) &&
                           r702_pair_live.enemy202 &&
                           r702_pair_live.model == &r702_pair_live.enemy202->entry.initialize.model.model &&
                           &r702_pair_live.enemy202->entry.object.view == grab_attacker &&
                           gh_stage7_em25_paired_binding(&r702_pair_live.enemy202->motion.motion.b);
 /* Preserve the generation-bearing lender handle for the same original
  * shield pair in R803. The player dispatcher validates the borrowed
  *1558 resource again through r203_shield_lender. */
 gh_enemy_ems_live r803_shield_live = {0};
 const int r803_shield_pair =
     grab_attacker && !grab_attacker_retired && s->b.work->room == 0x803 && v->bytes[0x2f4] == 1 &&
     v->bytes[0x2f5] == 0x14 && s->player_grab_attacker &&
     !gh_enemy_ems_live_at(s->enemies, s->player_grab_attacker, &r803_shield_live) &&
     r803_shield_live.enemy202 && r803_shield_live.actor == &r803_shield_live.enemy202->entry.object &&
     &r803_shield_live.actor->view == grab_attacker &&
     r803_shield_live.enemy202->entry.handle == s->player_grab_attacker &&
     r803_shield_live.enemy202->entry.b.init == s->b.init &&
     r803_shield_live.enemy202->entry.b.work == s->b.work &&
     gh_r203_shield_hold_owner(r803_shield_live.enemy202);
 const int paired_grab=grab_attacker&&!grab_attacker_retired&&
    v->bytes[0x2f4]==1&&(r803_shield_pair||(v->bytes[0x2f5]==0xc&&r701_em26_player_pair(s,grab_attacker))||
      r702_far_pair||v->bytes[0x2f5]==8||
      ((v->bytes[0x2f5]==0x13||v->bytes[0x2f5]==0x11)&&s->b.work->room==0x804&&grab_attacker->size>=0x186c&&
       u32(grab_attacker->bytes+0x564)==0x279u)||
      (v->bytes[0x2f5]==0x19&&s->b.work->room==0x607&&grab_attacker->size>=0x1944&&
       (u32(grab_attacker->bytes+0x564)==0x242u||u32(grab_attacker->bytes+0x564)==0x243u))||
      (v->bytes[0x2f5]==0x18&&(s->b.work->room==0x406||s->b.work->room==0x806)&&
       grab_attacker->size>=0x56c&&u32(grab_attacker->bytes+0x564)==0x256u)||
      (v->bytes[0x2f5]==9&&s->b.work->room==0x202)||(s->b.work->room==0x203&&(v->bytes[0x2f5]==0x1b||v->bytes[0x2f5]==0x14)));
 const int exchanged_escape=s->b.work->room==0x105&&s->player_grab_escape_stamp==2&&
    !v->bytes[0x2f4]&&v->bytes[0x2f5]==0x39;
 const uint32_t grab_handle=s->player_frame.bound?s->player_frame.b.grab_attacker_handle:
    ((s->b.work->room==0x101||registered_long||registered_escape||paired_grab||exchanged_escape||balcony_grab)&&(grab_attacker||grab_attacker_retired))?s->player_grab_attacker:0;
 gh_player_frame_bindings b={.player=&s->title_player,.work=s->b.work,.init=s->b.init,.camera=s->player_frame.bound?s->player_frame.b.camera:enemy_scene_camera(s),.save=s->b.save,
  .grab_attacker=grab_attacker,.grab_attacker_retired=grab_attacker_retired,
  .grab_attacker_handle=grab_handle,
  .grab_resource=grab_resource,.grab_camera=player_grab_camera,.opacity_camera=&s->camera,.scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},.effects=&s->player_frame_effects,
  .current_player=&s->title_player.view,.elf=s->b.boot_elf,.elf_bytes=s->b.boot_elf_bytes,.numeric_policy=GH_CAMERA_NATIVE_BINARY32_REFERENCE,
  .scene_at=&s->scene_at,.take_object=&s->player_tail.take_object,.give_objects=s->player_tail.give_objects,.solids=&s->collision_solids,
  .collision_pairs=&s->collision_pairs,.enemies=s->enemies,
  .take_binding_known=1,.give_binding_known=1,.give_present_mask=31,
  .model=&s->player_model,.resource=s->player_factory.resource.bytes,.resource_bytes=s->player_factory.file_bytes,.rate=s->b.rate,
  .initialize_motion=player_motion_initialize,.advance_motion=player_frame_motion_advance,.motion_context=s,
  /* Original107E40 explicitly wrote698/6A0=NULL; no later recovered writer
     has published either. The frame also rejects any changed raw token. */
   .auxiliary_bindings_known=1,.effect_create=player_frame_effect_create,.effect_context=s,
   .roulette_target_owner=player_roulette_target_owner,
   .roulette_time_scale=player_roulette_time_scale,.roulette_stop_sound=player_roulette_stop_sound,.roulette_projectile=player_roulette_projectile_0012bc00,
   .aux_6a0=s->player_frame.bound?s->player_frame.b.aux_6a0:
       s->player_prop.stage==7?&s->player_prop.object->view:NULL,
   .interact_prop=player_interact_prop_001c8ab0,
   .throw_prop=player_throw_prop_0012b618,.drop_prop=player_drop_prop_0012b928,
   .idle_input=&s->player_idle_input,.idle_input_bindings=&s->player_idle_bindings,.node_cache=&s->player_tail.node_cache,
   .door_probe=player_frame_door_probe,.door_context=s,.actors=&s->scene_tables,
   .ground_globals=s->b.player_ground_globals,.ik_globals=s->b.motion_ik_globals,.atan_coeff=s->b.camera_envelope?s->b.camera_envelope->atan_coeff:NULL,
   .opacity_globals=s->b.player_opacity_globals,
   .aux_68c=s->player_tail.active_child&&s->player_tail.child_original_return?&s->player_child.object.view:NULL,.auxiliary_68c_binding_known=1,
   .target_644=&s->player_target_644,.cockpit_flags_1ca0=gh_game_cockpit_auxiliary_flags_1ca0(s->cockpit),
   .square_attack=player_square_attack,.square_context=s,
   .damage_sound=s->player_sound.bound?gh_actor_attached_sound_motion:NULL,.damage_sound_context=&s->player_sound,
   .damage_effect=player_damage_positioned_effect,.damage_abort=player_damage_abort,
   .damage_camera_exit=player_square_camera_exit,.death_fade=player_death_bgm,.damage_context=s,.damage_vibration_rows=s->player_damage_vibration,
   .paper_release=gh_om376_paper_room_supported(s->b.work->room)?release_player_paper:NULL,.paper_context=s};
 if(!s->player_frame.bound)s->player_idle_bindings=(gh_player_idle_input_bindings){.frame=b,
  .targets=gh_game_services_scene_targets(s),.action_buttons=&s->action_buttons};
 gh_player_frame_status e=gh_game_player_frame_00108ab0(&s->player_frame,&b);*f=s->player_frame.frontier;
 if(!e&&(v->bytes[0x2f4]||v->bytes[0x2f5]!=0x39))
  gh_enemy_ems_end_em27_escape(s->enemies,&s->title_player.view);
 if(!e&&s->player_frame.stage==31&&!s->player_frame.bound)s->update_diagnostic.player_updates_completed++;
 return !e?GH_SERVICES_OK:e==GH_PLAYER_FRAME_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET;
}
gh_game_services_status gh_game_services_move_actor(gh_game_services*s,uint32_t handle,uint32_t entry,
 int16_t delta,const gh_title_player_view*v,const gh_boot_work*work,uint32_t*f){
 return gh_game_services_move_actor_with_render(s,handle,entry,delta,v,work,NULL,f);
}

static gh_actor_model_status render_other(void*context,const gh_actor_trans_request*r,uint32_t*f){
 gh_game_services*s=context;if(!s||!r||!f)return GH_ACTOR_MODEL_ARGUMENT;*f=0;
 if(r->entry==0x14d828){
  gh_actor_light_bindings b={.pivot_owner=s->b.player_shared_vector,.camera=r->camera};
  return gh_actor_model_light_0014d828(r->model,&s->world_light,&b,GH_STATIC_BINARY32_REFERENCE,f);
 }
 if(r->entry!=0x31a600){*f=r->entry;return GH_ACTOR_MODEL_UNSUPPORTED;}
 unsigned packets=UINT32_MAX;gh_actor_model_status e=gh_actor_auxiliary_0014a3e8(r->model,r->parity,&packets,f);
 if(e)return e;if(packets){*f=0x31a600;return GH_ACTOR_MODEL_UNSUPPORTED;}return GH_ACTOR_MODEL_OK;
}
/* Developer frontier diagnostics. Copy bits from the canonical model while
 * alive; do not retain a second model/actor owner or change original state. */
static void trace_render_frontier(const char *model_kind,const gh_object_trans_request*q,const gh_actor_model*m,const gh_actor_render_call*c,uint32_t frontier){
 const uint8_t*n=NULL;size_t mesh=0;uint32_t root_flags[2]={0},node_flags=0,node_tail=0,rt[4]={0},nt[4]={0};
 if(m->root.size>=0x258)memcpy(root_flags,m->root.bytes+0x250,8);
 if(m->root.size>=0x250)memcpy(rt,m->root.bytes+0x240,16);
 unsigned kind=m->root.size>=0x300?(u32(m->root.bytes+0x2fc)>>16):0;
 int known=gh_actor_model_node_at(m,(unsigned)c->draw.node_index,&n,&mesh)==GH_ACTOR_MODEL_OK;
 if(known){memcpy(&node_flags,n+0x380,4);memcpy(&node_tail,n+0x410,4);memcpy(nt,n+0x3a0,16);}
 fprintf(stderr,"GH_ACTOR_FRONTIER {\"model_kind\":\"%s\",\"actor_kind\":\"%04X\",\"part_count\":%u,\"node_count\":%llu,\"handle\":%u,\"entry\":\"%08X\",\"frontier\":\"%08X\",\"trans_phase\":%u,\"draw_phase\":%u,\"node_index\":%llu,\"node_known\":%d,\"mesh_index\":%llu,\"root250\":\"%08X\",\"root254\":\"%08X\",\"node380\":\"%08X\",\"node410\":\"%08X\",\"root_tint_bits\":[\"%08X\",\"%08X\",\"%08X\",\"%08X\"],\"node_tint_bits\":[\"%08X\",\"%08X\",\"%08X\",\"%08X\"]}\n",
 model_kind,kind,(unsigned)m->part_count,(unsigned long long)m->script.mesh_count,q->handle,q->original_entry,frontier,c->trans.phase,c->draw.phase,(unsigned long long)c->draw.node_index,known,(unsigned long long)mesh,root_flags[0],root_flags[1],node_flags,node_tail,rt[0],rt[1],rt[2],rt[3],nt[0],nt[1],nt[2],nt[3]);
}
static gh_game_services_status destroy_om(gh_game_services *s,
 const gh_object_trans_request *request,uint32_t *frontier)
{
 void *registered=NULL;
 if(gh_room_object_lookup(&s->pools,request->handle,GH_ROOM_OBJECT_OM,&s->om_factory,&registered)){
  *frontier=request->original_entry;return GH_SERVICES_ASSET;
 }
 size_t index=0;
 while(index<s->om_factory.count&&registered!=s->om_factory.objects+index)++index;
 if(index>=s->om_factory.count||index>=s->om_factory.capacity){*frontier=request->original_entry;return GH_SERVICES_ASSET;}
 gh_om_object *object=registered;
 if(object->view.bytes!=request->actor.bytes){
  *frontier=request->original_entry;return GH_SERVICES_ASSET;
 }
 /* The authored 382 objects in R101 and R105 share the 42AA98
  * destructor. The detached owner and stage are checked again below. */
 const int placed_382=(s->b.work->room==0x101||s->b.work->room==0x105)&&
     !object->runtime_created&&object->source.type==0x382;
 if(request->original_entry==0x1c91b0&&!placed_382&&(!object->runtime_created||
    (object->runtime_kind!=0x376&&object->runtime_kind!=0x363&&
     !(object->runtime_kind==0x365&&s->b.work->room==0x202&&object->initialization&&
       gh_om_r202_dagger_owner(&object->initialization->model,NULL)==object)&&
     !(object->runtime_kind==0x3b1&&s->b.work->room==0x500)))){
  *frontier=request->original_entry;return GH_SERVICES_FRONTIER;
 }
 if(!s->om_retirement.stage){
  int borrowed;
  if(gh_effect_create_actor_has_live_refs(&s->effects,&object->view,&borrowed)||borrowed){
#ifdef GH_NATIVE_STARTUP_QA
   if(s->b.work->room==0x100){
    const gh_title_player_view *v=&object->view;
    uint16_t owner570=0xffff;
    if(v->size>=0x572)memcpy(&owner570,v->bytes+0x570,2);
    fprintf(stderr,"QA_R100_OM_RETIRE {\"where\":\"destroy_om_borrowed\",\"tick\":%u,\"handle\":%u,\"kind\":%u,\"runtime_created\":%u,\"runtime_kind\":%u,\"source_type\":%u,\"factory_stage\":%u,\"move\":%u,\"destroy_entry\":%u,\"view214\":%u,\"original_vtable\":%u,\"flags250\":%u,\"state\":%u,\"owner570\":%u}\n",
     u32((const uint8_t *)s->b.work+0x210),request->handle,u32(v->bytes+0x2fc)>>16,
     object->runtime_created,object->runtime_kind,object->source.type,object->stage,
     s->om_frames&&index<s->om_frames_capacity?s->om_frames[index].entry:0,
     request->original_entry,u32(v->bytes+0x214),v->original_vtable214,
     u32(v->bytes+0x250),u32(v->bytes+0x2f4),owner570);
    gh_effect_create_trace_actor_refs_qa(&s->effects,v,"destroy_om_borrowed",request->handle);
   }
#endif
   *frontier=0x305b90;return GH_SERVICES_FRONTIER;
  }
 }
 s->om_retire_sound=(gh_object_sound_binding){s->b.sound_control,s->b.voices};
 const gh_om300_retire_bindings bindings={.factory=&s->om_factory,.tables=&s->scene_tables,
  .scroll=&s->r100.collision,.solids=&s->collision_solids,
  .release_sound_slot=gh_sound_object_slot_release_002cb340,.sound_context=&s->om_retire_sound,
  .effects=player_effect_storage(s)};
 gh_room_pool_status status=gh_om_destroy_detached_mode3(&s->om_retirement,
  &bindings,request->handle,&request->actor,request->original_entry);
 if(status){
  *frontier=s->om_retirement.frontier?s->om_retirement.frontier:request->original_entry;
  return status==GH_POOL_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET;
 }
 if(s->om_frames&&index<s->om_frames_capacity){
  gh_om_item_heat_benefit *benefit=&s->om_frames[index].pickup.heat_benefit;
  if(benefit->bound&&!benefit->complete&&gh_om_item_heat_benefit_abort(benefit,frontier))
   return GH_SERVICES_ASSET;
 }
 if(s->om_frames&&index<s->om_frames_capacity)s->om_frames[index]=(gh_om_frame_state){0};
 if(s->om_renders&&index<s->om_renders_capacity)s->om_renders[index]=(gh_actor_render_call){0};
 s->om_retirement=(gh_om300_full_retirement){0};
 return GH_SERVICES_OK;
}

static int enemy_destroy_descriptor(const gh_object_trans_request *q)
{
 return q->kind==GH_OBJECT_TRANS_DESTROY&&q->argument==3&&!q->this_delta&&
  ((q->original_entry==0x202058&&q->original_vtable==0x4479c8)||
   (q->original_entry==0x284a90&&q->original_vtable==0x448ca0)||
   (q->original_entry==0x28e068&&q->original_vtable==0x44a528)||
   (q->original_entry==0x2772f8&&q->original_vtable==0x447ba0)||
   (q->original_entry==0x2780c0&&q->original_vtable==0x447d48));
}
static int registered_machine_destroy_descriptor(const gh_game_services *s,const gh_object_trans_request *q)
{
 if(q->original_entry==0x1b1b78&&q->original_vtable==0x4283d8){
  void*registered=NULL;gh_actor_model*model=NULL;
  if(gh_room_object_lookup(&s->pools,q->handle,GH_ROOM_OBJECT_OM,&s->om_factory,&registered))return 0;
  const gh_om_object*o=registered;
  /* The original destructor rewrites214 on a suspended prefix. Keep this
   * descriptor tied to its canonical captured model, not the changing VT. */
  return o&&o->registered&&o->runtime_created&&o->runtime_kind==0x371&&o->runtime_resource_id==0xffff&&!o->source.bytes&&o->stage==4&&o->initialization&&o->initialization->stage==5&&o->view.bytes==q->actor.bytes&&o->view.size==q->actor.size&&o->view.size==0x610&&o->view.original_vtable214==q->original_vtable&&o->resource.kind==0x371&&o->initialization->bindings==s->om_factory.bindings.initializer&&o->initialization->model.root.original_vtable214==0x4283d8&&!gh_om_factory_model_at(&s->om_factory,q->handle,&model)&&model==&o->initialization->model;
 }
 if(s->b.work->room!=0x201)return 0;
 const int parent=q->original_entry==0x1adbc0&&q->original_vtable==0x427f48;
 if(!parent&&(q->original_entry!=0x1a9938||q->original_vtable!=0x427cf0))return 0;
 void *registered=NULL;
 if(gh_room_object_lookup(&s->pools,q->handle,GH_ROOM_OBJECT_OM,&s->om_factory,&registered))return 0;
 gh_om_object *o=registered;
 if(!o||!o->initialization||o->view.bytes!=q->actor.bytes||o->view.size!=q->actor.size||
    o->view.original_vtable214!=q->original_vtable)return 0;
 const gh_om_factory *factory=NULL;
 const gh_om_object *owner=parent?gh_om35c_registered_owner(&o->initialization->model,&factory):
    gh_om359_registered_owner(&o->initialization->model,&factory);
 return owner==o&&factory==&s->om_factory;
}
static int registered_weapon_destroy_descriptor(const gh_game_services *s,const gh_object_trans_request *q)
{
 return q->kind==GH_OBJECT_TRANS_DESTROY&&q->argument==3&&!q->this_delta&&
    q->original_entry==0x1c91b0&&q->original_vtable==0x42aa98&&
    gh_enemy_ems_registered_weapon_view(s->enemies,q->handle,&q->actor);
}

static gh_actor_motion_status retiring_enemy_effect(void *context,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *frontier)
{
 gh_game_services *s=context;
 if(!actor||!actor->bytes||actor->bytes!=s->retiring_enemy_actor)return GH_ACTOR_MOTION_ARGUMENT;
 return release_actor_motion_effect(s,actor,kind,mode,frontier);
}
static gh_game_services_status enemy_retire_status(gh_actor_motion_status status,uint32_t pc,uint32_t *frontier)
{
 if(!status)return GH_SERVICES_OK;
 if(!*frontier)*frontier=pc;
 return status==GH_ACTOR_MOTION_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET;
}
#include "game_services_deferred.inc"

static gh_game_services_status destroy_ems_enemy(gh_game_services *s,const gh_object_trans_request *q,
 uint32_t *frontier)
{
 gh_services_deferred_enemy *pending=deferred_enemy_at(s,q->handle);
 if(pending&&pending->token.stage>=2){
  if(pending->actor!=q->actor.bytes||q->original_entry!=0x28e068||q->original_vtable!=0x44a528)
   return GH_SERVICES_ARGUMENT;
  return GH_SERVICES_OK;
 }
 gh_enemy_ems_live live;
 if(gh_enemy_ems_live_at(s->enemies,q->handle,&live)||!live.actor||live.held_weapon||
    live.actor->view.bytes!=q->actor.bytes||live.actor->view.size!=q->actor.size||
    (q->original_entry==0x28e068&&(!live.enemy2ad||live.actor->view.original_vtable214!=0x44a528))){
  *frontier=q->original_entry;
  return GH_SERVICES_FRONTIER;
 }
 if(live.enemy2ad){
  gh_actor_motion_status status=defer_enemy_backing(s,q->handle,&live.actor->view,0,frontier);
  return enemy_retire_status(status,q->original_entry,frontier);
 }
 const uint8_t *raw=live.actor->view.bytes;
 /* 290770 has already removed the FF actor from the manager. live_at
  * verifies its marked room-pool binding until mode 3 releases it. Do
  * not request a published attack model during destruction. */
 const gh_enemy_entry *retired=live.devil_entry;
 const int registered_retired=registered_devil_retirement_room(s->b.work->room)&&
     retired&&!retired->published&&
     retired->b.work==s->b.work&&retired->handle==q->handle&&retired->transform_owner&&
     retired->request.entry_number==0xff&&retired->request.object_kind==0x220&&
     retired->request.dependency_kind==0x220&&live.actor->view.size>=0x16d8&&
     (u32(raw+0x250)&0x80000000u)&&u32(raw+0x2f4)==0x40202&&!(u32(raw+0x548)>>16)&&
     (u32(raw+0x16d4)&0x101002u)==0x100002u;
 /* The side-door event also removes the living transformed child.
  * Its placement was captured by 2956F0 before the manager unlink. */
 const int street=retired&&retired->b.work==s->b.work&&retired->handle==q->handle&&
     gh_enemy_entry_r101_devil_matches(retired,raw)&&gh_enemy_entry_model_has_marked_resource(live.model)&&
     (int16_t)(u32(raw+0x548)>>16)>0;
 const int devil=live.devil&&live.physical_row==64&&
     live.actor->view.size>=0x642&&live.actor->view.original_vtable214==0x4479c8&&
     (u32(raw+0x2fc)>>16)==0x220&&(u32(raw+0x640)&0xffffu)==0xff&&
     (street||((s->b.work->room==0x100||registered_retired)&&u32(raw+0x564)==0x220));
 if((live.devil&&!devil)||(!live.devil&&live.physical_row>=64)){
  *frontier=q->original_entry;return GH_SERVICES_FRONTIER;
 }
 if(s->retiring_enemy_actor&&(s->retiring_enemy_actor!=q->actor.bytes||
    s->retiring_enemy_row!=live.physical_row||s->retiring_enemy_devil!=(unsigned)devil))return GH_SERVICES_ARGUMENT;
 s->retiring_enemy_actor=q->actor.bytes;
 s->retiring_enemy_row=live.physical_row;s->retiring_enemy_devil=(uint8_t)devil;
 s->enemy_retire_sound=(gh_object_sound_binding){s->b.sound_control,s->b.voices};
 const gh_enemy_retire_bindings b={.effects=&s->effects,.dynamic=&s->dynamic_objects,
  .release_effect=retiring_enemy_effect,.effect_context=s,.voices=s->b.voices,
  .release_sound_slot=gh_sound_object_slot_release_002cb340,.sound_context=&s->enemy_retire_sound};
 gh_actor_motion_status status=gh_enemy_ems_destroy_detached_mode3(s->enemies,&s->enemy_retirement,
  q->handle,&q->actor,&b,frontier);
 return enemy_retire_status(status,q->original_entry,frontier);
}
static gh_game_services_status destroy_ems_weapon(gh_game_services *s,const gh_object_trans_request *q,
 uint32_t *frontier)
{
 gh_enemy_ems_live live;
 if(gh_enemy_ems_live_at(s->enemies,q->handle,&live)||!live.actor||!live.held_weapon||
    live.physical_row>=64||live.actor->view.bytes!=q->actor.bytes){
  *frontier=q->original_entry;
  return GH_SERVICES_FRONTIER;
 }
 if(s->retiring_enemy_actor&&s->retiring_enemy_actor!=q->actor.bytes)return GH_SERVICES_ARGUMENT;
 s->retiring_enemy_actor=q->actor.bytes;
 s->retiring_enemy_row=live.physical_row;s->retiring_enemy_devil=0;
 s->enemy_retire_sound=(gh_object_sound_binding){s->b.sound_control,s->b.voices};
 const gh_enemy_retire_bindings b={.effects=&s->effects,.dynamic=&s->dynamic_objects,
  .release_effect=retiring_enemy_effect,.effect_context=s,
  .release_sound_slot=gh_sound_object_slot_release_002cb340,.sound_context=&s->enemy_retire_sound};
 gh_actor_motion_status status=gh_enemy_ems_destroy_detached_weapon_001c91b0(
  s->enemies,&s->enemy_retirement,q->handle,&b,frontier);
 return enemy_retire_status(status,q->original_entry,frontier);
}

gh_game_services_status gh_game_services_trans_erase(gh_game_services *s,const gh_object_trans_request *q,
 const void *owner,int *handled,uint32_t *frontier)
{
 if(!s||!q||!handled||!frontier)return GH_SERVICES_ARGUMENT;
 *handled=0;*frontier=0;
 gh_services_deferred_enemy *deferred=deferred_enemy_at(s,q->handle);
 if(deferred&&q->kind==GH_OBJECT_TRANS_DESTROY&&q->argument==3&&!q->this_delta&&
    q->original_entry==0x28e068&&q->original_vtable==0x44a528){
  if(deferred->token.stage<2||deferred->actor!=q->actor.bytes||deferred->registry_owner!=owner)
   return GH_SERVICES_ARGUMENT;
  deferred->acknowledged=1;*handled=1;return GH_SERVICES_OK;
 }
 if(q->kind==GH_OBJECT_TRANS_DESTROY&&q->argument==3&&!q->this_delta&&
    q->original_entry==0x1c91b0&&q->original_vtable==0x42aa98&&s->enemy_retirement.stage==7&&
    s->enemy_retirement.handle==q->handle&&s->retiring_enemy_actor==q->actor.bytes){
  if(s->retiring_enemy_row>=64)return GH_SERVICES_ARGUMENT;
  if(s->enemy_renders)s->enemy_renders[2*s->retiring_enemy_row+1]=(gh_actor_render_call){0};
  s->enemy_retirement=(gh_enemy_full_retirement){0};
  s->retiring_enemy_actor=NULL;
  *handled=1;
  return GH_SERVICES_OK;
 }
 if(!enemy_destroy_descriptor(q))return GH_SERVICES_OK;
 /* destroy_ems_enemy authenticated the room and child before the model
  * was freed. Finish that same handle, actor and physical slot. */
 if(s->enemy_retirement.handle!=q->handle||s->retiring_enemy_actor!=q->actor.bytes||
    (s->retiring_enemy_devil?s->retiring_enemy_row!=64:s->retiring_enemy_row>=64))
  return GH_SERVICES_ARGUMENT;
 gh_actor_motion_status status=gh_enemy_ems_finish_detached_mode3(s->enemies,&s->enemy_retirement,
  q->handle,owner,frontier);
 if(status)return enemy_retire_status(status,0x30f7d0,frontier);
 if(s->retiring_enemy_devil)s->devil_render=(gh_actor_render_call){0};
 else if(s->enemy_renders)s->enemy_renders[2*s->retiring_enemy_row]=(gh_actor_render_call){0};
 s->enemy_retirement=(gh_enemy_full_retirement){0};
 s->retiring_enemy_actor=NULL;s->retiring_enemy_devil=0;
 *handled=1;
 return GH_SERVICES_OK;
}
static gh_actor_motion_status scene_retiring_enemy_effect(void *context,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *frontier)
{
 gh_game_services *s=context;
 gh_enemy_ems_live live;
 if(!actor||gh_enemy_ems_live_at(s->enemies,s->scene_death.retiring_handle,&live)||
    !live.actor||live.actor->view.bytes!=actor->bytes)return GH_ACTOR_MOTION_ARGUMENT;
 return release_actor_motion_effect(s,actor,kind,mode,frontier);
}

/* State5 has stopped ESPs via 305B90 and no longer runs the regular
 * 2FB0E8 traversal. Apply its existing pause-to-hidden destructor to the
 * still registered typed source before destroying the borrowing model. */
static gh_effect_status finish_paused_scene_model_effect(gh_game_services *s,
    gh_esp14_instance *instance,uint32_t *frontier)
{
 *frontier=0x2f27e8;
 const unsigned index=instance->slot;
 if(index>=1024)return GH_EFFECT_ARGUMENT;
 const gh_effect_release_bindings storage=player_effect_storage(s);
 if(!storage.esp||storage.esp_bytes<0x100180)return GH_EFFECT_ARGUMENT;
 gh_effect_esp_view view;
 if(gh_effect_create_esp_at(&s->effects,index,&view)||view.serial!=instance->serial||
    !view.initialized||(view.type!=4&&view.type!=0x14)||view.parent_emitter!=-1)
  return GH_EFFECT_UNSUPPORTED;
 const unsigned offset=(index>>5)*4;
 const uint32_t mask=UINT32_C(0x80000000)>>(index&31);
 uint8_t *active=storage.esp+0x100000+offset;
 uint8_t *paused=storage.esp+0x100080+offset;
 uint8_t *hidden=storage.esp+0x100100+offset;
 if(!(u32(active)&mask)||!((u32(paused)|u32(hidden))&mask))return GH_EFFECT_UNSUPPORTED;
 w32(hidden,u32(hidden)|mask);
 const gh_effect_status status=destroy_model_effect(s,&view,index,frontier);
 if(status)return status;
 w32(active,u32(active)&~mask);
 return GH_EFFECT_OK;
}

/* ESP14 requests the kind500 model's deletion before State5 visits its
 * original 44B840 mode3 destructor. Keep the actor lifetime distinct from
 * the source particle and reuse the typed 2B8908 bound resource checks. */
static gh_room_pool_status retire_scene_effect_model(void *context,uint32_t handle,int closing,
 int *handled,int *retired,uint32_t *frontier)
{
 gh_game_services *s=context;
 *handled=*retired=0;
 *frontier=0;
 const gh_boot_work *work=s->b.work;
 const uint8_t *raw=(const uint8_t *)work;
 /* R702 can still have a live model particle when the A01 exit starts.
  * Resolve the original 500 registration, including detached ESP slots. */
 if(work->room!=0x702&&(work->room!=0x104||raw[0x5b4]!=0x21||raw[0x5b5]))return GH_POOL_OK;
 gh_services_esp14_slot *slot=model_effect_actor(s,handle);
 if(!slot)return GH_POOL_OK;
 *handled=1;
 gh_esp14_instance *instance=&slot->instance;
 gh_esp14_model *child=&instance->child;
 uint8_t *actor=child->object.view.bytes;
 if(!actor||child->object.view.size<0x300||child->object.view.original_vtable214!=0x44b840){
  *frontier=0x312708;
  return GH_POOL_UNSUPPORTED;
 }
 if(!instance->esp_destroyed&&finish_paused_scene_model_effect(s,instance,frontier))
  return GH_POOL_UNSUPPORTED;
 if(!instance->child_delete_requested){
  *frontier=0x2f27e8;
  return GH_POOL_UNSUPPORTED;
 }
 uint32_t flags=u32(actor+0x250);
 if((flags&0x80000002u)!=0x80000002u||
    (closing&&(flags&0xe0000000u)!=0xe0000000u)){
  *frontier=0x312708;
  return GH_POOL_UNSUPPORTED;
 }
 if(!(flags&0x20000000u)){
  flags|=(flags&0x40000000u)?0x20000000u:0x40000000u;
  w32(actor+0x250,flags);
  return GH_POOL_OK;
 }
 gh_effect_status effect=gh_esp14_child_destroy_002b8908(instance,s->room_objects,s->objects,frontier);
 if(effect)return GH_POOL_UNSUPPORTED;
 if(gh_room_object_unregister(&s->pools,handle,child)){
  *frontier=0x30fa08;
  return GH_POOL_UNSUPPORTED;
 }
 if(collect_model_effects(s,frontier))return GH_POOL_UNSUPPORTED;
 *retired=1;
 return GH_POOL_OK;
}

static gh_game_services_status retire_scene_objects(gh_game_services *s,int closing,
 uint32_t *frontier,uint32_t *blocked_handle)
{
 if(!s||!frontier)return GH_SERVICES_ARGUMENT;
 *frontier=0;
 if(blocked_handle)*blocked_handle=0;
 const gh_room_vector *primary;
 if(gh_room_registry_view(&s->pools,0x754c30,&primary))return GH_SERVICES_ARGUMENT;
 if(primary->count){
  if(!s->scene_death.bound){
   s->om_retire_sound=(gh_object_sound_binding){s->b.sound_control,s->b.voices};
   s->enemy_retire_sound=(gh_object_sound_binding){s->b.sound_control,s->b.voices};
   s->scene_death_bindings=(gh_room_death_bindings){
    .scroll_meshes=&s->meshes,
    .player={&s->player_factory,&s->player_model,&s->collision_solids,
     &s->player_attachment,&s->object_resources},
    .child=&s->player_child,.child_tail=&s->child_tail,
    .door={.factory=&s->om_factory,.tables=&s->scene_tables,.scroll=&s->r100.collision,
     .solids=&s->collision_solids,.release_sound_slot=gh_sound_object_slot_release_002cb340,
     .sound_context=&s->om_retire_sound,.effects=player_effect_storage(s)},
    .hitarea=s->b.init,.pairs=&s->collision_pairs,.dynamic=&s->dynamic_objects,
    .effects=&s->effects,.voices=s->b.voices,.enemies=s->enemies,
    .retire_effect_model=retire_scene_effect_model,.effect_context=s,
    .defer_2ad=scene_defer_enemy_backing,.deferred_context=s,
    .enemy={.effects=&s->effects,.dynamic=&s->dynamic_objects,
     .release_effect=scene_retiring_enemy_effect,.effect_context=s,
     .release_sound_slot=gh_sound_object_slot_release_002cb340,
     .sound_context=&s->enemy_retire_sound,
     .voices=s->b.voices}};
  }
  gh_room_pool_status status=closing?gh_room_death_release_owners(&s->scene_death,&s->scene_death_bindings):
   gh_room_death_dispatch_0030f8b0(&s->scene_death,&s->scene_death_bindings);
  if(status){
   *frontier=s->scene_death.frontier?s->scene_death.frontier:0x30f8b0;
   if(blocked_handle)*blocked_handle=s->scene_death.blocked_handle;
   return status==GH_POOL_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET;
  }
 }
 if(primary->count)return GH_SERVICES_OK;
 gh_game_services_status collected=gh_game_services_collect_deferred_enemies(s,frontier);
 if(collected)return collected;
 if(s->deferred_enemies){
  if(!closing)return GH_SERVICES_OK; /* physical owner is still live */
  *frontier=0x305778;return GH_SERVICES_FRONTIER;
 }

 /* Native descriptor arrays are no longer borrowed once the last original
  * actor has retired. The original State5 phase5 still owns pool teardown. */
 if(s->meshes.descriptors||s->meshes.first.allocation.pointer){
  if(gh_scene_meshes_release_prefix(&s->meshes)){
   *frontier=0x30f8b0;
   return GH_SERVICES_ASSET;
  }
 }
 if(s->enemies){
  if(s->b.init->enemy_top){*frontier=0x290770;return GH_SERVICES_FRONTIER;}
  gh_game_devil_camera_detach(&s->devil_camera,s->b.init);
  gh_actor_motion_status status=gh_enemy_ems_release_native(&s->enemies,frontier);
  if(status)return enemy_retire_status(status,0x290770,frontier);
 }
 free(s->enemy_renders);
 s->enemy_renders=NULL;
 s->devil_render=(gh_actor_render_call){0};
 s->scene_death=(gh_room_death_dispatch){0};
 s->scene_death_bindings=(gh_room_death_bindings){0};
 return GH_SERVICES_OK;
}

/* 30B470 discards vector/arena storage without actor virtual destructors.
 * Native pointers need an explicit bulk-reset disposal boundary first.
 * This is neither State5 retirement nor a request to make live actors dead. */
gh_game_services_status gh_game_services_soft_reset_owners_0030f5f0(gh_game_services *s,uint32_t *frontier)
{
 if(!s||!frontier||!s->b.work||!s->b.init)return GH_SERVICES_ARGUMENT;
 *frontier=0;
 if(!(u32((const uint8_t*)s->b.work+0x584)&0x8000u))return GH_SERVICES_ARGUMENT;
 if(s->soft_reset_owners_stage==5)return GH_SERVICES_OK;
 if(!s->pools.initialized){
  if(s->title_player.allocation_domain==GH_PLAYER_ALLOCATION_ROOM_ARENA||s->player_factory.handle||s->player_child.handle){*frontier=0x30f8b0;return GH_SERVICES_FRONTIER;}
  return GH_SERVICES_OK;
 }
 if(!s->soft_reset_owners_stage){
  /* Authenticate the complete supported graph before dropping any borrow.
   * New actor families must supply their own native bulk-reset disposal. */
  if(s->b.init->enemy_top||s->deferred_enemies||s->om_factory.count||s->om_factory.runtime_pending||s->om_factory.placement_pending){*frontier=0x30f8b0;return GH_SERVICES_FRONTIER;}
  if(s->b.camera_envelope&&s->b.camera_envelope->player_model&&
     s->b.camera_envelope->player_model!=&s->player_model){*frontier=0x13a7d8;return GH_SERVICES_FRONTIER;}
  if((s->child_tail.complete||s->work5f8)&&
     (!s->child_tail.complete||s->child_tail.child!=&s->player_child||
      s->child_tail.work5f8!=&s->work5f8||s->work5f8!=&s->player_child)){
   *frontier=0x100420;return GH_SERVICES_FRONTIER;
  }
  if(s->esp14_retired){*frontier=0x2b8908;return GH_SERVICES_FRONTIER;}
  for(size_t i=0;i<s->esp14_limit;i++)if(s->esp14_slots[i]){*frontier=0x2f27e8;return GH_SERVICES_FRONTIER;}
  for(size_t i=0;i<s->pools.object_slots;i++){
   const gh_room_object_binding *b=s->pools.objects+i;if(!b->object)continue;
   if(b->kind==GH_ROOM_OBJECT_PLAYER){
    const gh_title_player_view *view=NULL;const gh_game_player_factory *f=&s->player_factory;
    gh_game_objects *objects=f->resource_from_room?f->b.room_objects:f->b.global_objects;
    if(b->object!=&s->title_player||b->owner!=&s->title_player||b->handle!=f->handle||
       gh_game_player_factory_scalar_view(&s->player_factory,b->handle,&view)||view!=&s->title_player.view||
       s->title_player.allocation_domain!=GH_PLAYER_ALLOCATION_ROOM_ARENA||
       gh_game_objects_validate_source(objects,&f->resource.source,f->resource.bytes,f->file_bytes)){
     *frontier=0x30f8b0;return GH_SERVICES_FRONTIER;
    }
   }else if(b->kind==GH_ROOM_OBJECT_PLAYER_CHILD){
    const gh_game_player_child *c=&s->player_child;gh_game_objects *objects=c->resource_from_room?c->b.room_objects:c->b.global_objects;
    if(b->object!=&c->object||b->owner!=&c->object||b->handle!=c->handle||!c->complete||
       c->b.pools!=&s->pools||c->object.allocation_domain!=GH_PLAYER_ALLOCATION_ROOM_ARENA||
       gh_game_objects_validate_source(objects,&c->resource.source,c->resource.bytes,c->file_bytes)){
     *frontier=0x100378;return GH_SERVICES_FRONTIER;
    }
   }else if(b->kind==GH_ROOM_OBJECT_SCROLL_MESH){
    const gh_scene_mesh_object *mesh=NULL;gh_title_player_view view;
    if(b->owner!=&s->meshes||gh_scene_meshes_registered_root(&s->meshes,b->handle,&mesh,&view)||mesh!=b->object){*frontier=0x31a018;return GH_SERVICES_FRONTIER;}
   }else{*frontier=0x312708;return GH_SERVICES_FRONTIER;}
  }
  s->soft_reset_owners_stage=1;
 }
 if(s->soft_reset_owners_stage==1){
  gh_actor_attached_sound *sounds[]={&s->player_sound,&s->enemy_sound,&s->om_sound};
  for(unsigned i=0;i<3;i++)if(gh_actor_attached_sound_abort(sounds[i])){*frontier=sounds[i]->frontier?sounds[i]->frontier:0x2cba48;return GH_SERVICES_FRONTIER;}
  if(gh_effect_create_begin_native_shutdown(&s->effects)){*frontier=0x306528;return GH_SERVICES_FRONTIER;}
  s->soft_reset_owners_stage=2;
 }
 if(s->soft_reset_owners_stage==2){
  uint32_t pc=0;
  if(gh_collision_solid_units_shutdown(&s->collision_solids,&pc)){*frontier=pc?pc:0x1347e8;return GH_SERVICES_FRONTIER;}
  if(gh_hitarea_shapes_abort(s->b.init,&pc)){*frontier=pc?pc:0x1fd580;return GH_SERVICES_FRONTIER;}
  gh_scene_dynamic_cancel_update(&s->dynamic_objects);
  gh_scene_dynamic_forget_sphere_actor(&s->dynamic_objects,&s->title_player.view);
  gh_scene_dynamic_forget_sphere_actor(&s->dynamic_objects,&s->player_child.object.view);
  if(gh_scene_dynamic_release(&s->dynamic_objects)){*frontier=0x12ecf0;return GH_SERVICES_FRONTIER;}
  s->soft_reset_owners_stage=3;
 }
 if(s->soft_reset_owners_stage==3){
  gh_game_player_child_attachment_clear(&s->player_attachment);
  if(s->player_attachment.attached){*frontier=0x100870;return GH_SERVICES_FRONTIER;}
  if(s->player_child.handle||s->player_child.object.ready||s->player_child.stage){
   if(gh_game_player_child_release_prefix(&s->player_child)){*frontier=0x100378;return GH_SERVICES_FRONTIER;}
  }
  /* As on normal PL01 retirement, the publication and its completed
   * initializer belong to this child, even when the next address matches. */
  s->work5f8=NULL;s->child_tail=(gh_player_child_tail){0};
  if(s->b.camera_envelope&&gh_game_camera_envelope_bind_model(s->b.camera_envelope,NULL)){*frontier=0x137688;return GH_SERVICES_FRONTIER;}
  if(gh_actor_model_release(&s->player_model)){*frontier=0x149738;return GH_SERVICES_FRONTIER;}
  if(gh_game_player_factory_release_prefix(&s->player_factory)){*frontier=0x30f8b0;return GH_SERVICES_FRONTIER;}
  memset(&s->player_prop,0,sizeof(s->player_prop));
  s->soft_reset_owners_stage=4;
 }
 if(s->soft_reset_owners_stage==4){
  gh_scene_actor_scroll_links_release(&s->scene_tables);gh_scene_ray_triangle_state_release(&s->scene_tables);
  if(gh_scene_meshes_release_prefix(&s->meshes)){*frontier=0x31a018;return GH_SERVICES_FRONTIER;}
  if(s->enemies){uint32_t pc=0;if(gh_enemy_ems_release_native(&s->enemies,&pc)){*frontier=pc?pc:0x290770;return GH_SERVICES_FRONTIER;}}
  free(s->enemy_renders);s->enemy_renders=NULL;s->devil_render=(gh_actor_render_call){0};
  if(gh_om_factory_release(&s->om_factory)){*frontier=0x30f8b0;return GH_SERVICES_FRONTIER;}
  free(s->om_renders);s->om_renders=NULL;s->om_renders_capacity=0;
  free(s->om_frames);s->om_frames=NULL;s->om_frames_capacity=0;
  s->player_render=(gh_actor_render_call){0};s->child_render=(gh_actor_render_call){0};
  s->scene_death=(gh_room_death_dispatch){0};s->scene_death_bindings=(gh_room_death_bindings){0};
  s->soft_reset_owners_stage=5;
 }
 for(size_t i=0;i<s->pools.object_slots;i++)if(s->pools.objects[i].object){*frontier=0x30f8b0;return GH_SERVICES_FRONTIER;}
 return GH_SERVICES_OK;
}

gh_game_services_status gh_game_services_scene_retire_objects_0030f8b0(gh_game_services *s,
 uint32_t *frontier,uint32_t *blocked_handle)
{
 return retire_scene_objects(s,0,frontier,blocked_handle);
}

gh_game_services_status gh_game_services_scene_release_owners(gh_game_services *s,
 uint32_t *frontier,uint32_t *blocked_handle)
{
 return retire_scene_objects(s,1,frontier,blocked_handle);
}

gh_game_services_status gh_game_services_release_enemies_002908c0(gh_game_services *s,uint32_t *frontier)
{
 if(!s||!frontier)return GH_SERVICES_ARGUMENT;
 *frontier=0;
 gh_game_init_state *manager=s->b.init;
 while(manager->enemy_top){
  unsigned slot=0;
  while(slot<64&&manager->enemy_top!=manager->enemies+20*slot)++slot;
  uint32_t handle=0;
  if(slot==64||!manager->enemy_actors[slot]||
     gh_enemy_ems_handle_for_actor(s->enemies,manager->enemy_actors[slot],&handle)||!handle){
   *frontier=0x290770;
   return GH_SERVICES_FRONTIER;
  }
  int removed=0;
  /* The map save after JMP2 takes the same 2908C0 path as REL0830.
   * Save all live EMS rows before unlinking, including the second group. */
  s->enemy_removal.r200_release_all=gh_enemy_room_releases_placements(s->b.work->room);
  gh_actor_motion_status status=gh_enemy_ems_remove_00290770(s->enemies,&s->enemy_removal,
   handle,s->b.voices,&removed,frontier);
  if(status)return enemy_retire_status(status,0x290770,frontier);
  if(!removed){*frontier=0x290770;return GH_SERVICES_FRONTIER;}
  s->enemy_removal=(gh_enemy_manager_remove){0};
 }
 /* 2908C0 ends the current placement pass. 2972B0 calls the original
  *294CA0 again after event cleanup: reload surviving saved rows and retain
  *the ordinary dead/deferred filters, rather than reuse a completed cursor. */
 if(s->em_resources.stage==9)s->em_resources=(gh_em_resource_prefix){0};
 return GH_SERVICES_OK;
}

gh_game_services_status gh_game_services_trans_actor(gh_game_services*s,const gh_object_trans_request*q,
 const gh_boot_work*work,const gh_game_actor_render_provider*provider,uint32_t*f){
 if(f)*f=0;if(!s||!q||!provider||!f||work!=s->b.work)return GH_SERVICES_ARGUMENT;
 if(registered_weapon_destroy_descriptor(s,q))return destroy_ems_weapon(s,q,f);
 if(q->kind==GH_OBJECT_TRANS_DESTROY&&q->argument==3&&!q->this_delta&&
    (registered_machine_destroy_descriptor(s,q)||
     gh_om_r501_runtime_destroy_descriptor(&s->om_factory,q->handle,&q->actor,q->original_entry,q->original_vtable)||
     (gh_om_fragment_destroy_descriptor(&s->om_factory,q->handle,&q->actor,q->original_entry,q->original_vtable))||
     (q->original_entry==0x1867c0&&q->original_vtable==0x422f90)||
     (q->original_entry==0x1c00c8&&q->original_vtable==0x429b88)||
     (q->original_entry==0x187d10&&q->original_vtable==0x423338)||
     (q->original_entry==0x188af0&&q->original_vtable==0x423400)||
     (q->original_entry==0x189008&&q->original_vtable==0x423608)||
     (q->original_entry==0x18c120&&q->original_vtable==0x4238d8)||
     (q->original_entry==0x191dc0&&q->original_vtable==0x424128)||
     (q->original_entry==0x19c3a8&&q->original_vtable==0x425b90&&s->b.work->room==0x101)||
     (q->original_entry==0x19d3c8&&q->original_vtable==0x425d48&&s->b.work->room==0x102)||
     (q->original_entry==0x198ce0&&q->original_vtable==0x425000)||
     (q->original_entry==0x18b318&&q->original_vtable==0x4237e8)||
     (q->original_entry==0x19c610&&q->original_vtable==0x425c78)||
     (q->original_entry==0x1a8730&&q->original_vtable==0x427880)||
     (q->original_entry==0x199df8&&q->original_vtable==0x4251c0)||
     (q->original_entry==0x19f130&&q->original_vtable==0x4267f8)||
     (q->original_entry==0x1a0df0&&q->original_vtable==0x426e78)||
     (q->original_entry==0x1c91b0&&q->original_vtable==0x42aa98)||
     (s->b.work->room==0x200&&q->original_entry==0x1b87f0&&q->original_vtable==0x428c20)||
    (s->b.work->room==0x101&&q->original_entry==0x1b0d30&&q->original_vtable==0x4282f0)||
     (q->original_entry==0x1b9030&&q->original_vtable==0x4290c8)))
  return destroy_om(s,q,f);
 if(enemy_destroy_descriptor(q))return destroy_ems_enemy(s,q,f);
 gh_services_esp14_slot *effect_actor=model_effect_actor(s,q->handle);
 if(q->kind==GH_OBJECT_TRANS_DESTROY&&q->original_entry==0x2b8908&&
    q->argument==3&&!q->this_delta&&effect_actor){
  gh_esp14_instance *instance=&effect_actor->instance;
  if(q->actor.bytes!=instance->child.object.view.bytes){*f=0x2b8908;return GH_SERVICES_ASSET;}
  gh_effect_status status=gh_esp14_child_destroy_002b8908(instance,s->room_objects,s->objects,f);
  return !status?GH_SERVICES_OK:status==GH_EFFECT_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET;
 }
 if(q->kind!=GH_OBJECT_TRANS_NORMAL||q->original_entry!=0x14a3e8||q->this_delta){*f=q->original_entry;return GH_SERVICES_FRONTIER;}
 gh_actor_model*model=NULL;const gh_player_shadow*shadow=NULL;gh_actor_render_call*call=NULL;
 const gh_title_player_view*player=NULL;
 gh_event_actor_factory *event_actor=event_actor_for_handle(s,q->handle);
 gh_enemy_ems_live enemy;
 gh_scene_placement_status ee=gh_enemy_ems_live_at(s->enemies,q->handle,&enemy);
 if(ee){*f=0x14a3e8;return enemy_place_error(ee);}
 if(enemy.actor){
  if(!enemy.devil&&!s->enemy_renders){
   s->enemy_renders=calloc(128,sizeof(*s->enemy_renders));
   if(!s->enemy_renders){*f=0x14a3e8;return GH_SERVICES_MEMORY;}
  }
  model=enemy.model;shadow=enemy.shadow;
  call=enemy.devil?&s->devil_render:&s->enemy_renders[2*enemy.physical_row+enemy.held_weapon];
 }else if(effect_actor){
  model=&effect_actor->instance.child.model;call=&effect_actor->render;
 }else if(!gh_game_player_factory_scalar_view(&s->player_factory,q->handle,&player)){
  if(!s->player_tail.complete||s->player_model.root.bytes!=player->bytes){*f=0x14a3e8;return GH_SERVICES_FRONTIER;}
  model=&s->player_model;shadow=&s->player_tail.shadow;call=&s->player_render;
 }else if(q->handle==s->player_child.handle&&s->player_child.complete){
  void*registered=NULL;if(gh_room_object_lookup(&s->pools,q->handle,GH_ROOM_OBJECT_PLAYER_CHILD,&s->player_child.object,&registered)||registered!=&s->player_child.object){*f=0x14a3e8;return GH_SERVICES_ASSET;}
  model=&s->player_child.model;call=&s->child_render;
 }else if(event_actor){
  gh_title_player_view registered;
  if(gh_event_actor_factory_view(event_actor,q->handle,&registered)){*f=0x14a3e8;return GH_SERVICES_ASSET;}
  const size_t capacity=sizeof(s->event_actor_render)/sizeof(*s->event_actor_render);
  int accessory=s->event_actor_extra&&event_actor==&s->event_actor_extra->olivia_accessory;
  if(!accessory&&event_actor->actor_index>=capacity-1){*f=0x14a3e8;return GH_SERVICES_ASSET;}
  size_t index=accessory?capacity-1:event_actor->actor_index;
  model=&event_actor->model;
  shadow=event_actor->shadow.initialized?&event_actor->shadow:NULL;
  call=&s->event_actor_render[index];
  if(s->event_actor_extra){
   for(size_t i=0;i<sizeof(s->event_accessory_render)/sizeof(*s->event_accessory_render);++i)
    if(event_actor==&s->event_actor_extra->ev04_accessory[i])call=&s->event_accessory_render[i];
  }
 }else{
  void*registered=NULL;if(gh_room_object_lookup(&s->pools,q->handle,GH_ROOM_OBJECT_OM,&s->om_factory,&registered)){*f=q->original_entry;return GH_SERVICES_FRONTIER;}
  size_t index;for(index=0;index<s->om_factory.count;index++)if(registered==s->om_factory.objects+index)break;
  if(index>=s->om_factory.count||index>=s->om_factory.capacity){*f=0x14a3e8;return GH_SERVICES_ASSET;}
  const gh_om_object *object=s->om_factory.objects+index;
  if(gh_om_pending_mount(object,work)){
   if(!object->registered||object->handle!=q->handle||object->view.bytes!=q->actor.bytes||
      object->view.alias_f0!=q->actor.alias_f0||object->view.size!=q->actor.size||
      object->view.original_vtable214!=q->original_vtable){*f=0x14a3e8;return GH_SERVICES_ASSET;}
   const gh_actor_trans_bindings root={.work=work,.camera=provider->camera?provider->camera:&s->camera,
      .depth_shift=provider->depth_shift,.elf=s->b.boot_elf,.elf_bytes=s->b.boot_elf_bytes,
      .numeric_policy=GH_STATIC_BINARY32_REFERENCE};
   if(gh_actor_trans_empty_root_0014a3e8(&object->view,&root,f)){
    if(!*f)*f=0x14a3e8;
    return GH_SERVICES_FRONTIER;
   }
   return GH_SERVICES_OK;
  }
  if(gh_om_factory_model_at(&s->om_factory,q->handle,&model)){*f=0x14a3e8;return GH_SERVICES_FRONTIER;}
  if(!s->om_renders){s->om_renders=calloc(s->om_factory.capacity,sizeof(*s->om_renders));if(!s->om_renders){*f=0x14a3e8;return GH_SERVICES_MEMORY;}s->om_renders_capacity=s->om_factory.capacity;}
  if(s->om_renders_capacity!=s->om_factory.capacity){*f=0x14a3e8;return GH_SERVICES_BUSY;}call=s->om_renders+index;
 }
 if(!model||!model->ready||model->native_identity!=model||model->root.bytes!=q->actor.bytes||model->root.size!=q->actor.size||model->root.alias_f0!=q->actor.alias_f0){*f=0x14a3e8;return GH_SERVICES_ASSET;}
 /* These factory paths execute the recovered1495A0 base
  * constructor. Its four NULL auxiliary refs are explicit provenance, not
  * a generic inference from removed guest-pointer words. */
 gh_actor_model_status auxiliary=gh_actor_model_aux_bind_constructor_empty_001495a0(model);
 if(auxiliary){*f=0x31a600;return auxiliary==GH_ACTOR_MODEL_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET;}
 if(call->trans.complete&&gh_actor_render_next_call(call)){*f=0x14a3e8;return GH_SERVICES_BUSY;}
 gh_actor_render_bindings b={.work=work,.camera=provider->camera?provider->camera:&s->camera,.light=&s->world_light,.depth_shift=provider->depth_shift,
  .elf=s->b.boot_elf,.elf_bytes=s->b.boot_elf_bytes,.shadow=shadow,.actors=&s->scene_tables,
  .up_owner=s->b.camera_follow,.pivot_owner=s->b.player_shared_vector,.templates=provider->shadow_templates,
  .textures=s->b.stage->textures,.emit_shadow=provider->shadow_emit,.emit_context=provider->shadow_context,.policy=GH_STATIC_BINARY32_REFERENCE,
  .actor_emit=provider->actor_emit,.actor_emit_context=provider->actor_context,
  .other_callee=render_other,.other_context=s,.light_globals=s->b.actor_light_globals,
  .marker_player=enemy.marker_id?&s->title_player.view:NULL,
  .marker_save=enemy.marker_id?s->b.save:(gh_core_save_view){0},
  .marker_cockpit=enemy.marker_id?s->cockpit:NULL,.marker_id=enemy.marker_id,
  .marker_random=enemy.marker_id?&s->b.init->random:NULL,
  .marker_runtime=enemy.marker_id?*s->b.runtime:NULL,
  .marker_manager=enemy.marker_id?s->b.id:NULL,
  .marker_emit=enemy.marker_id?provider->marker_emit:NULL,
  .marker_context=enemy.marker_id?provider->marker_context:NULL};
 gh_actor_model_status e=gh_actor_render_0014a3e8(call,model,&b,f);
 if(e){
  const char *kind=enemy.actor?(enemy.held_weapon?"enemy_weapon":"enemy"):
   effect_actor?"effect":event_actor?"event_actor":model==&s->player_model?"player":
   model==&s->player_child.model?"child":"room_object";
  trace_render_frontier(kind,q,model,call,*f);
  return e==GH_ACTOR_MODEL_UNSUPPORTED?GH_SERVICES_FRONTIER:GH_SERVICES_ASSET;
 }
 if(!call->trans.complete){*f=0x14a3e8;return GH_SERVICES_ASSET;}return GH_SERVICES_OK;
}

gh_action_step_status gh_game_services_r100_tutorial_action(gh_game_services *s,void *argument,
 uint32_t *frontier)
{
 if(!frontier)return GH_ACTION_STEP_ARGUMENT;
 *frontier=0x1bf7d8;
 if(!s||!argument||s->b.work->room!=0x100)return GH_ACTION_STEP_ARGUMENT;
 for(unsigned i=0;i<4;i++){
  gh_om_object *object=s->tutorial_objects[i];
  if(!object||object!=argument)continue;
  void *registered=NULL;
  if(!object->registered||!object->runtime_created||object->runtime_kind!=0x3eb||
     gh_room_object_lookup(&s->pools,object->handle,GH_ROOM_OBJECT_OM,&s->om_factory,&registered)||
     registered!=object)return GH_ACTION_STEP_ARGUMENT;
  const gh_scene_scenario_view scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
  return gh_cockpit_tutorial_action_001bf7d8(&s->tutorial_action,scenario,s->scenario_threads,s->b.work,
    s->cockpit,&object->view,frontier);
 }
 return GH_ACTION_STEP_ARGUMENT;
}

gh_scene_step_status gh_game_services_task_status(gh_game_services*s,uint32_t*frontier){
 if(!s||!frontier)return GH_SCENE_STEP_ARGUMENT;*frontier=0;
 if(s->r102.task_frontier){
  *frontier=s->r102.task_frontier;s->frontier=*frontier;
  s->frontier_module_code=*frontier<0x100000?7:0;
  return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r104_task_frontier){
  *frontier=s->r104_task_frontier;s->frontier=*frontier;
  s->frontier_module_code=*frontier<0x100000?9:0;
  return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r103_task_frontier){
  *frontier=s->r103_task_frontier;s->frontier=*frontier;
  s->frontier_module_code=*frontier<0x100000?8:0;
  return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r101_task_frontier){
  *frontier=s->r101_task_frontier;s->frontier=*frontier;s->frontier_module_code=*frontier<0x100000?5:0;
  return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r200_task_frontier){
  *frontier=s->r200_task_frontier;s->frontier=*frontier;
  s->frontier_module_code=*frontier<0x100000?10:0;
  return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r507_frontier){
  *frontier=s->r507_frontier;s->frontier=*frontier;
  s->frontier_module_code=*frontier<0x100000?37:0;
  return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r701_frontier){
  *frontier=s->r701_frontier;s->frontier=*frontier;s->frontier_module_code=*frontier<0x100000?50:0;
  return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r700_frontier){
  *frontier=s->r700_frontier;s->frontier=*frontier;
  s->frontier_module_code=*frontier<0x100000?51:0;return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->side_boss_frontier){
  *frontier=s->side_boss_frontier;s->frontier=*frontier;
  s->frontier_module_code=*frontier>=0x100000?0:s->module.room==0x605?63:s->module.room==0x803?58:s->module.room==0x805?59:56;return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->side_encounter_frontier){
  *frontier=s->side_encounter_frontier;s->frontier=*frontier;
  s->frontier_module_code=*frontier<0x100000?(s->module.room==0x509?39:
   s->module.room==0x602?43:s->module.room==0x703?44:s->module.room==0x704?45:s->module.room==0x806?46:s->module.room==0x801?47:s->module.room==0x23?48:s->module.room==0x702?49:s->module.room==0x802?52:s->module.room==0x800?54:40):0;
  return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r608_frontier){
  *frontier=s->r608_frontier;s->frontier=*frontier;s->frontier_module_code=*frontier<0x100000?60:0;return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r601_frontier){
  *frontier=s->r601_frontier;s->frontier=*frontier;s->frontier_module_code=*frontier<0x100000?62:0;return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r603_frontier){*frontier=s->r603_frontier;s->frontier=*frontier;s->frontier_module_code=*frontier<0x100000?61:0;return GH_SCENE_STEP_UNSUPPORTED;}
 if(s->r604_frontier){
  *frontier=s->r604_frontier;s->frontier=*frontier;s->frontier_module_code=*frontier<0x100000?64:0;return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r606_frontier){
  *frontier=s->r606_frontier;s->frontier=*frontier;s->frontier_module_code=*frontier<0x100000?55:0;return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r600_frontier){
  *frontier=s->r600_frontier;s->frontier=*frontier;s->frontier_module_code=*frontier<0x100000?53:0;return GH_SCENE_STEP_UNSUPPORTED;
 }
 if (s->r501_frontier) {
   *frontier = s->r501_frontier;
   s->frontier = *frontier;
   s->frontier_module_code = *frontier < 0x100000 ? 66 : 0;
   return GH_SCENE_STEP_UNSUPPORTED;
 }
 if (s->r505_frontier) {
   *frontier = s->r505_frontier;
   s->frontier = *frontier;
   s->frontier_module_code = *frontier < 0x100000 ? 65 : 0;
   return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r503_frontier){
  *frontier=s->r503_frontier;s->frontier=*frontier;
  s->frontier_module_code=*frontier<0x100000?41:0;
  return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r506_frontier){
  *frontier=s->r506_frontier;s->frontier=*frontier;
  s->frontier_module_code=*frontier<0x100000?38:0;
  return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r508_frontier){
  *frontier=s->r508_frontier;s->frontier=*frontier;
  s->frontier_module_code=*frontier<0x100000?36:0;
  return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r500_frontier){
  *frontier=s->r500_frontier;s->frontier=*frontier;
  s->frontier_module_code=*frontier<0x100000?35:0;
  return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r405_frontier){
  *frontier=s->r405_frontier;s->frontier=*frontier;
  s->frontier_module_code=*frontier<0x100000?33:0;
  return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->factory_encounter_frontier){
  *frontier=s->factory_encounter_frontier;s->frontier=*frontier;
  s->frontier_module_code=*frontier<0x100000?(s->b.work->room==0x401?29:s->b.work->room==0x406?31:s->b.work->room==0x407?32:30):0;
  return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r409_task_frontier){
  *frontier=s->r409_task_frontier;s->frontier=*frontier;
  s->frontier_module_code=*frontier<0x100000?34:0;return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r408_task_frontier){
  *frontier=s->r408_task_frontier;s->frontier=*frontier;
  s->frontier_module_code=*frontier<0x100000?28:0;
  return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r402_task_frontier){
  *frontier=s->r402_task_frontier;s->frontier=*frontier;
  s->frontier_module_code=*frontier<0x100000?27:0;
  return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r400_task_frontier){
  *frontier=s->r400_task_frontier;s->frontier=*frontier;
  s->frontier_module_code=*frontier<0x100000?26:0;
  return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r302_task_frontier){
  *frontier=s->r302_task_frontier;s->frontier=*frontier;
  s->frontier_module_code=*frontier<0x100000?24:0;
  return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r303_task_frontier){
  *frontier=s->r303_task_frontier;s->frontier=*frontier;
  s->frontier_module_code=*frontier<0x100000?23:0;
  return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r203_task_frontier){
  *frontier=s->r203_task_frontier;s->frontier=*frontier;
  s->frontier_module_code=*frontier<0x100000?16:0;
  return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r202_task_frontier){
  *frontier=s->r202_task_frontier;s->frontier=*frontier;
  s->frontier_module_code=*frontier<0x100000?15:0;
  return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r201_task_frontier){
  *frontier=s->r201_task_frontier;s->frontier=*frontier;
  s->frontier_module_code=*frontier<0x100000?12:0;
  return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r300_task_frontier){
  *frontier=s->r300_task_frontier;s->frontier=*frontier;
  s->frontier_module_code=*frontier<0x100000?18:0;
  return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r304_task_frontier){
  *frontier=s->r304_task_frontier;s->frontier=*frontier;
  s->frontier_module_code=*frontier<0x100000?19:0;
  return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r206_task_frontier){
  *frontier=s->r206_task_frontier;s->frontier=*frontier;
  s->frontier_module_code=*frontier<0x100000?17:0;
  return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r305_task_frontier){
  *frontier=s->r305_task_frontier;s->frontier=*frontier;
  s->frontier_module_code=*frontier<0x100000?20:0;return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r205_task_frontier){
  *frontier=s->r205_task_frontier;s->frontier=*frontier;
  s->frontier_module_code=*frontier<0x100000?13:0;
  return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r204_task_frontier){
  *frontier=s->r204_task_frontier;s->frontier=*frontier;
  s->frontier_module_code=*frontier<0x100000?11:0;
  return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(s->r105_scenery_task_status){
  *frontier=s->r105_scenery_task_frontier;s->frontier=*frontier;s->frontier_module_code=0;
  return s->r105_scenery_task_status;
 }
 if(s->tutorial_action.status!=GH_ACTION_STEP_OK){
  *frontier=s->tutorial_action.frontier;s->frontier=*frontier;s->frontier_module_code=0;
  return s->tutorial_action.status==GH_ACTION_STEP_UNSUPPORTED?GH_SCENE_STEP_UNSUPPORTED:GH_SCENE_STEP_CALLEE;
 }
 if(s->r003.initialized&&s->r003.status!=GH_R003_OK){
  const int r002=gh_r002_interlude_room(s->b.work->room),r110=s->b.work->room==0x110;
  *frontier=s->r003.frontier?s->r003.frontier:(r002||r110)?0x210:0x248;
  s->frontier=*frontier;
  s->frontier_module_code=s->r003.frontier?0:r110?14:r002?6:3;
  return s->r003.status==GH_R003_UNSUPPORTED?GH_SCENE_STEP_UNSUPPORTED:GH_SCENE_STEP_CALLEE;
 }
 if(s->r100_roof.registered&&s->r100_roof.status!=GH_R100_SCRIPT_OK){
  *frontier=s->r100_roof.frontier?s->r100_roof.frontier:0x2c5168;s->frontier=*frontier;s->frontier_module_code=0;
  return s->r100_roof.status==GH_R100_SCRIPT_UNSUPPORTED?GH_SCENE_STEP_UNSUPPORTED:GH_SCENE_STEP_CALLEE;
 }
 if(s->r100_scripts.registered&&s->r100_scripts.status!=GH_R100_SCRIPT_OK){
#ifdef GH_NATIVE_STARTUP_QA
  fprintf(stderr,"QA_R100_SCRIPT_STOP {\"tick\":%u,\"entry\":%u,\"stage\":%u,\"setup_stage\":%u,\"soft_stage\":%u,\"status\":%u,\"frontier\":%u}\n",
   u32((const uint8_t*)s->b.work+0x210),0x9b0u,s->r100_scripts.stage,s->r100_scripts.setup_stage,
   s->r100_scripts.soft_start.stage,(unsigned)s->r100_scripts.status,s->r100_scripts.frontier);
#endif
  *frontier=s->r100_scripts.frontier?s->r100_scripts.frontier:0x2c5168;s->frontier=*frontier;
  s->frontier_module_code=s->r100_scripts.frontier_relative?2:0;
  return s->r100_scripts.status==GH_R100_SCRIPT_UNSUPPORTED?GH_SCENE_STEP_UNSUPPORTED:GH_SCENE_STEP_CALLEE;
 }
 if(s->r100_counter.registered&&s->r100_counter.status!=GH_R100_SCRIPT_OK){
  *frontier=s->r100_counter.frontier?s->r100_counter.frontier:0x2c5168;s->frontier=*frontier;
  s->frontier_module_code=s->r100_counter.frontier_relative?2:0;
  return s->r100_counter.status==GH_R100_SCRIPT_UNSUPPORTED?GH_SCENE_STEP_UNSUPPORTED:GH_SCENE_STEP_CALLEE;
 }
 for(unsigned i=0;i<sizeof(s->r100_live.tasks)/sizeof(s->r100_live.tasks[0]);i++){
  const gh_r100_live_task *task=&s->r100_live.tasks[i];
  if(!task->registered||task->status==GH_R100_SCRIPT_OK)continue;
#ifdef GH_NATIVE_STARTUP_QA
  fprintf(stderr,"QA_R100_LIVE_TASK_STOP {\"tick\":%u,\"entry\":%u,\"slot\":%d,\"entered\":%u,\"finished\":%u,\"soft_stage\":%u,\"status\":%u,\"frontier\":%u,\"relative\":%u}\n",
   u32((const uint8_t*)s->b.work+0x210),task->entry,task->slot,task->entered,task->finished,
   task->soft_start.stage,(unsigned)task->status,task->frontier,task->frontier_relative);
#endif
  *frontier=task->frontier?task->frontier:task->entry;s->frontier=*frontier;
  s->frontier_module_code=task->frontier_relative?2:0;
  return task->status==GH_R100_SCRIPT_UNSUPPORTED?GH_SCENE_STEP_UNSUPPORTED:GH_SCENE_STEP_CALLEE;
 }
 return GH_SCENE_STEP_OK;
}
gh_game_event_status gh_game_services_event_return_0031c7e0(gh_game_services *s,
 const gh_game_event *event,uint32_t *frontier){
 if(!frontier)return GH_EVENT_ARGUMENT;
 *frontier=0x31c7e0;
 if(!s||!event||!s->title_player.ready)return GH_EVENT_ARGUMENT;
 gh_title_player_view *player=&s->title_player.view;
 if(!player->bytes||player->size<0x690||!player->alias_f0||
    player->original_vtable214!=0x41d220||u32(player->bytes+0x214)!=0x41d220||
    player->bytes[0x2fe]!=0||player->bytes[0x2ff]!=1)return GH_EVENT_UNSUPPORTED;
 const uint32_t euler[3]={0,event->fields.angle_bits,0};
 uint32_t pose_frontier;
 if(room_r100_successor_player(s,event->fields.position_bits,euler,&pose_frontier))
  return GH_EVENT_UNSUPPORTED;
 memcpy(player->bytes+0x30,event->fields.position_bits,12);
 *frontier=0;
 return GH_EVENT_OK;
}

gh_game_event_status gh_game_services_event_player_clear(gh_game_services*s,const gh_event_clear_bindings*b,uint32_t*frontier){
 if(frontier)*frontier=0;
 if(!s||!b||!frontier||!b->player_abort||b->player_abort->player!=&s->title_player||b->event!=s->b.event)return GH_EVENT_ARGUMENT;
 if(actor_sound_prepare(s,&s->player_sound,frontier))return GH_EVENT_CALLEE;
 gh_game_event_status e=GH_EVENT_OK;
 if(!s->event_player_reset.active||s->event_player_reset.complete){
  s->event_player_abort=*b->player_abort;s->event_player_prefix=*b;
  s->event_player_prefix.player_abort=&s->event_player_abort;s->event_player_prefix.player_clear_0012c418=NULL;
  /* 12C418 may restore the ordinary camera before 126770 when the
   * authored event starts during Roulette. Both callers use 124F60(0,0). */
  if(!s->event_player_prefix.camera_reset_0013b9b8_then_00138d40){
   s->event_player_prefix.camera_reset_0013b9b8_then_00138d40=room_soft_end_camera_both;
   s->event_player_prefix.context=s;
  }
  gh_event_player_reset_bindings bindings={.prefix=&s->event_player_prefix,.motion=&s->player_motion,
   .motion_bindings={.model=&s->player_model,.resource=s->player_factory.resource.bytes,
    .resource_bytes=s->player_factory.file_bytes,.work=s->b.work,.effect=player_motion_effect,.context=s,.ik_globals=s->b.motion_ik_globals,
    .save=s->b.save,.save_binding_known=1,.sound=s->player_sound.bound?gh_actor_attached_sound_motion:NULL,.sound_context=s->player_sound.bound?&s->player_sound:NULL},
   .solve={.model=&s->player_model,.work=s->b.work,.actors=&s->scene_tables,.ik_globals=s->b.motion_ik_globals,
    .atan_coeff=s->b.camera_envelope?s->b.camera_envelope->atan_coeff:NULL},
   .init=s->b.init,.canonical_rate=s->b.rate,.weapon_slot=&s->player_weapon,.policy=GH_STATIC_BINARY32_REFERENCE};
  e=gh_event_player_reset_open(&s->event_player_reset,&bindings);
 }
 if(!e)e=gh_event_player_reset_step_0012c418(&s->event_player_reset);
 *frontier=s->event_player_reset.frontier;return e;
}
gh_game_services_status gh_game_services_update_diagnostic(const gh_game_services*s,gh_game_update_diagnostic*out){
 if(!s||!out)return GH_SERVICES_ARGUMENT;*out=s->update_diagnostic;
 out->player_stage=s->player_frame.stage;out->player_frontier=s->player_frame.frontier;
 out->player_frontier_line=out->player_frontier?s->player_frame.frontier_line:0;
 out->player_handle=s->player_factory.complete?s->player_factory.handle:0;
 out->player_state_entry=s->player_frame.state_entry;
 out->child_stage=s->child_update.original.stage;out->child_frontier=s->child_update.original.frontier;
 out->child_forces_complete=s->child_update.original.forces.complete;out->child_angles_complete=s->child_update.original.angles.complete;
 out->child_distances_complete=s->child_update.original.distances.complete;out->child_finish_complete=s->child_update.original.finish.complete;
 if(s->effects.ready){
  for(unsigned i=0;i<1024;i++){uint32_t bits;memcpy(&bits,s->scene_buffer_a+0x100000+(i>>5)*4,4);if(bits&(UINT32_C(0x80000000)>>(i&31)))out->esp_active++;}
  for(unsigned i=0;i<256;i++){uint32_t bits;memcpy(&bits,s->scene_buffer_b+0x26000+(i>>5)*4,4);if(!(bits&(UINT32_C(0x80000000)>>(i&31))))continue;out->emitter_active++;
   if(out->emitter_samples<4){unsigned j=out->emitter_samples++;const uint8_t*p=s->scene_buffer_b+(size_t)i*0x260;out->emitter_slots[j]=i;
    out->emitter_banks[j]=(uint32_t)p[0x18c]|(uint32_t)p[0x18d]<<8;out->emitter_kinds[j]=(uint32_t)p[0x18e]|(uint32_t)p[0x18f]<<8;memcpy(out->emitter_flags+j,p+0x118,4);
    gh_effect_emitter_view view={0};if(!gh_effect_create_emitter_at(&s->effects,i,&view)&&view.initialized&&view.record.bytes&&view.record.size>0x128){out->emitter_known[j]=1;out->emitter_types[j]=view.record.bytes[0x128];}
   }
  }
 }return GH_SERVICES_OK;
}
#include "game_services_observation.inc"

/* SceneExit has stopped the scenario and detached the cockpit before
 * 2AD108 discards non-system entries. Retire the cannon's native views
 * here, keeping the actual IDD alive until the room releases its bank. */
gh_id_error gh_game_services_compact_room_ids(gh_game_services *s, gh_id_runtime *runtime)
{
  if (!s || !runtime)
    return GH_ID_ARGUMENT;
  gh_id_base *base = &s->r501_cannon_base;
  if (base->entries || base->owns_run) {
    if (!s->b.runtime || *s->b.runtime != runtime || !s->b.work || s->b.work->room != 0x501 || !s->b.id ||
        !s->r501_cannon_pair_bound || base->resource_number != 0x18 || base->id)
      return GH_ID_FORMAT;
    const gh_id_pair *bound = &s->b.id->pair[0x18], *owner = &s->r501_cannon_pair;
    if (!bound->bound || bound->data.bytes != owner->data.bytes || bound->data.size != owner->data.size ||
        bound->texture_data.bytes != owner->texture_data.bytes ||
        bound->texture_data.size != owner->texture_data.size)
      return GH_ID_FORMAT;
    gh_id_error err = gh_id_base_detach_for_compaction(runtime, base);
    if (err)
      return err;
    memset(s->r501_cannon.aim, 0, sizeof(s->r501_cannon.aim));
    memset(s->r501_cannon.hud, 0, sizeof(s->r501_cannon.hud));
    s->r501_cannon.base0 = NULL;
  }
  int ignored = 0;
  return gh_id_pool_compact_002ad108(runtime, &ignored);
}
gh_game_services_status gh_game_services_get_scene_view(gh_game_services*s,gh_game_services_scene_view*out){
 if(!s||!out)return GH_SERVICES_ARGUMENT;
 *out=(gh_game_services_scene_view){.root=&s->b,.prepare=&s->prepare,.scenario=&s->scenario,
  .scenario_threads=s->scenario_threads,.scenario_bytes=s->scenario_scalar,.scenario_bytes_size=sizeof(s->scenario_scalar),.room_state=&s->room_state,.room_pack=&s->room_pack,.pools=&s->pools,
  .pl_camera=&s->camera,.cockpit=s->cockpit,.objects=s->objects,.room_objects=s->room_objects,
  .module=&s->module,.sound_scene=s->b.sound_scene,.collision_pairs=&s->collision_pairs,
  .effects=&s->effects,.filters=&s->filters,.model_effect=&s->model_effect,
  .world_light=&s->world_light,.model_packets=&s->model_packets,
  .work5f8=&s->work5f8,.event_weapon=room_event_weapon_slot(s),.player_model=&s->player_model,
  .collision_solids=&s->collision_solids,.scene_tables=&s->scene_tables,.title_player=&s->title_player,
  .checkpoint=&s->checkpoint,.scene_ui=&s->scene_ui,.scene_at=&s->scene_at,.action_buttons=&s->action_buttons,
  .em_placements=&s->em_placements,.om_placements=&s->om_placements,.acd=&s->acd,.step=&s->step,.event=s->b.event,.display=s->b.display,.title=s->title,
  .scenario_exit=&s->scenario_exit,.scenario_callback104=&s->scenario_callback104,.door=&s->door,.door_wait=&s->door.wait,.system_menu_enabled=&s->system_menu_enabled,
  .meshes=&s->meshes,
  .room_texture_channel=s->room_texture_channel,.room_texture_ready=s->room_texture_ready,
  .main_word4=&s->main_word4,.main_records=s->main_records,.main_record_count=32,
  .scene_buffer_a=s->scene_buffer_a,.scene_buffer_b=s->scene_buffer_b,
  .scene_buffer_a_size=sizeof(s->scene_buffer_a),.scene_buffer_b_size=sizeof(s->scene_buffer_b)};
 return GH_SERVICES_OK;
}
gh_game_services_status gh_game_services_begin_next_room(gh_game_services*s){
 if(!s||(s->b.loop->game_state[0]!=2&&s->b.loop->game_state[0]!=3))return GH_SERVICES_ARGUMENT;
 s->case3_stage=0;s->case3_reloaded_player=0;s->frontier_module_code=0;s->frontier=0;s->detail=0;s->status=GH_SERVICES_OK;return GH_SERVICES_OK;
}
uint64_t gh_game_services_ui_resource_epoch(const gh_game_services*s){return s?s->ui_resource_epoch:0;}

gh_game_services_status gh_game_services_r101_work_owner(const gh_game_services *s,gh_r207_allocation *out)
{if(!s||!out)return GH_SERVICES_ARGUMENT;*out=s->r101_work;return GH_SERVICES_OK;}

gh_game_services_status gh_game_services_tutorial_owner(const gh_game_services *s,gh_r207_allocation *out,size_t *bytes)
{
 if(!s||!out||!bytes||!s->b.assets||!s->b.assets->heap)return GH_SERVICES_ARGUMENT;
 if(s->tutorial.resource.pointer&&(s->tutorial.b.cockpit!=s->cockpit||s->tutorial.b.id!=s->b.id||
    s->tutorial.b.dvd!=s->b.assets->dvd))return GH_SERVICES_ARGUMENT;
 return gh_cockpit_tutorial_heap_owner(&s->tutorial,s->b.assets->heap,out,bytes)?GH_SERVICES_ASSET:GH_SERVICES_OK;
}

gh_game_services_status gh_game_services_default_room_work_owners(const gh_game_services *s,gh_r207_allocation out[GH_DEFAULT_ROOM_WORK_COUNT])
{
 if(!s||!out||!s->b.assets||!s->b.assets->heap)return GH_SERVICES_ARGUMENT;
 memset(out,0,sizeof(*out)*GH_DEFAULT_ROOM_WORK_COUNT);
 const gh_r207_allocation owners[GH_DEFAULT_ROOM_WORK_COUNT]={s->r100.work,s->r101_work,s->r103_work,s->r104_work,s->r200_work};
 if((s->r100.work.pointer&&s->r100.heap!=s->b.assets->heap)||
    !gh_default_room_work_valid(s->b.assets->heap,owners))return GH_SERVICES_ASSET;
 memcpy(out,owners,sizeof(owners));return GH_SERVICES_OK;
}

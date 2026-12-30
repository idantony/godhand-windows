#ifndef GH_GAME_SERVICES_H
#define GH_GAME_SERVICES_H
#include "default_room_work_owners.h"
#include "native_enemy_observation.h"
#include "../core/game_scene_at_step.h"
#include "../core/game_start.h"
#include "../core/game_init.h"
#include "../core/game_stage.h"
#include "../core/game_children.h"
#include "../core/game_scene_meshes.h"
#include "../core/id_base.h"
#include "../core/sound_control.h"
#include "../core/game_movie_pool.h"
#include "../core/movie_task.h"
#include "../core/game_scene_aux.h"
#include "../core/game_prepare.h"
#include "../core/game_room_state.h"
#include "../core/game_room_pack.h"
#include "../core/game_room_pools.h"
#include "../core/game_camera.h"
#include "../core/game_motion_camera.h"
#include "../core/game_cockpit.h"
#include "../core/game_objects.h"
#include "../core/screen_fade.h"
#include "../core/game_room_module.h"
#include "../core/sound_scene.h"
#include "../core/game_collision_pairs.h"
#include "../core/game_effects.h"
#include "../core/game_effect_create.h"
#include "../core/game_scene_filters.h"
#include "../core/bgm_requests.h"
#include "../core/game_world_light.h"
#include "../core/game_actor_light_globals.h"
#include "../core/game_model_packets.h"
#include "../core/game_collision_solids.h"
#include "../core/game_scene_tables.h"
#include "../core/game_title_player.h"
#include "../core/game_checkpoint.h"
#include "../core/game_scene_ui.h"
#include "../core/game_scene_at.h"
#include "../core/game_action_buttons.h"
#include "../core/game_scene_spawns.h"
#include "../core/game_scene_placements.h"
#include "../core/game_scene_finish.h"
#include "../core/game_scene_step.h"
#include "../core/game_event.h"
#include "../core/display_state.h"
#include "../core/game_camera_step.h"
#include "../core/game_door.h"
#include "../rooms/r020_title.h"
#include "../core/game_camera_follow.h"
#include "../core/game_camera_envelope.h"
#include "../core/game_player_child_tail.h"
#include "../core/game_math_globals.h"
#include "../core/game_player_ground_pose.h"
#include "../core/game_player_opacity.h"
#include "../core/game_om_door_geometry.h"
#include "../core/game_player_node_cache.h"
#include "../core/game_actor_motion_ik.h"
#include "../core/game_event_environment.h"
#include "../core/packed_message.h"
#include "../core/game_event_clear.h"
#include "../core/game_event_actor_extra.h"
#include "../core/game_cloth_runtime.h"
#include "../core/game_actor_render.h"
#include "../core/game_object_step.h"
#include "../core/frame_state.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct gh_game_services gh_game_services;
/* Original 306528 NULL actor/config and literal -1 mode/selector.
 * Retain call on error and repeated completion; zero it only for a new invocation. */
gh_effect_status gh_game_services_set_effect_00306528(gh_game_services *, gh_effect_create_call *,
                                                      uint32_t bank, uint32_t index, uint32_t *frontier);
typedef enum {GH_SERVICES_OK,GH_SERVICES_ARGUMENT,GH_SERVICES_MEMORY,
 GH_SERVICES_BUSY,GH_SERVICES_THREAD,GH_SERVICES_ASSET,GH_SERVICES_FRONTIER} gh_game_services_status;
typedef struct {
 gh_game_assets *assets;gh_game_loop *loop;gh_game_init_state *init;
 gh_stage_case1 *stage;gh_game_children **children;
 gh_core_save_view save;float *rate;gh_boot_work *work;gh_task_threads *threads;
 gh_id_state *id,**id_global;gh_id_runtime **runtime;
 gh_font_state *font;gh_menu_state *menu;
 const void *core_bin;size_t core_bin_size;const gh_bundle *language;
 struct gh_effects_frame_globals *effects_globals;
 gh_sound_control *sound_control;gh_movie_pool *movie_pool; /*borrowRootuniqueowners*/
 gh_screen_fade *fade; /*actual747470, borrowedRootONEowner*/
 gh_audio_registry *audio_registry; /*sameactualstartup/voiceowner*/
 uint8_t *em_set_first_byte; /*canonical00586AB0fieldonly;notwholeEmconstructor*/
 gh_bgm_requests *bgm_requests; /*RootONEoriginal16requestpool,borrowed*/
 gh_sound_scene *sound_scene; /*RootONEearlycSndextraowner,borrowed*/
 gh_game_event *event; /*RootONE586AF0fromactualmappedbootELF*/
 gh_display_state *display; /*RootONEcanonicaldisplay/font/projectionglobals*/
 uint16_t *screen_state_5cae40;
 gh_r020_move_callbacks title_callbacks; /*borrowRootfrontend/providercontext*/
 const gh_r020_reference_profile *title_reference_profile; /*borrowuntilactualR020Initcopiesit*/
 uint8_t *factory_serial; /*ONEpersistent3C3D18byte, importedfromactualELF*/
 const void *boot_elf;size_t boot_elf_bytes; /*borrowactualimmutableimageforconstructorconstants*/
 gh_game_services_status (*start_loading_menu)(void *,uint32_t *frontier);
 void *loading_context;
 gh_camera_follow *camera_follow; /*RootONEcontinuation; bind onlyatactual139DB8*/
 gh_camera_envelope *camera_envelope; /*RootONE3BD540; borrow SAMEplayer modelparts*/
 gh_player_shared_vector *player_shared_vector; /*RootONE mutable3BD880 across rooms*/
 gh_game_math_globals *math_globals; /*RootONE actual3079C8 globals*/
 gh_om_door_shared *door_shared; /*RootONE mutable429290 six attributes*/
 gh_player_node_names *player_node_names;
 gh_motion_ik_globals *motion_ik_globals; /*RootONE mutable math vectors*/
 gh_game_event_config *event_config; /*same Root586B30, not a room copy*/
 gh_packed_message_state *packed; /*same Root packed/font state*/
 struct gh_enemy_se_banks *enemy_banks; /*same Root sound-control bank owner*/
 gh_cloth_templates *cloth_templates;gh_cloth_runtime_globals *cloth_globals; /*Rootpersistent ctor owners*/
 gh_player_ground_globals *player_ground_globals; /*RootONE original.data3BD470*/
 gh_player_opacity_globals *player_opacity_globals;gh_se_voice_engine *voices; /*borrow RootONE owners*/
 const gh_actor_light_globals *actor_light_globals; /*RootONE3BD870/890, no permodel reset*/
 gh_frame_random *frame_random; /*same auxiliary 747B10 owner as the frame driver*/
 gh_game_motion_camera *motion_camera; /*RootONE CamManager+530, shared by EVT and room scripts*/
 gh_game_object_step *object_step; /* Borrow original scrArray+10 owner. */
 gh_event_reserve_work *event_reserve; /* Original Event+38 record, held across room loads. */
 gh_door_status (*begin_event_room_jump)(void *,uint16_t,const float[3],float,
    uint8_t,uint32_t,uint8_t,uint32_t *);
 void *event_room_context;
 gh_door_status (*begin_indexed_jump)(void *,const gh_bundle_entry *,uint8_t,uint8_t,uint32_t,uint32_t *);
 gh_game_scene_aux *save_cursor;
 gh_movie_platform room_movie; /* Scenario tasks sleep on their own thread pool. */
 int (*r007_background)(void *,const gh_id_base *,const gh_bundle_entry *,uint32_t *);
 void *r007_background_context;
} gh_game_services_bindings;
typedef struct {
 uint32_t frontier;int detail;uint8_t state;unsigned scenario_active;
 uint32_t id_entries,id_runs;int cockpit_ready,room_loaded,room_pools_ready;
 int frontier_is_r020;
} gh_game_services_snapshot;
typedef struct {uint32_t kind;int32_t handle;uint32_t field;} gh_game_main_record;
/* Borrowed canonicalowners for the next originalcase3 callee slice. No caller
 * maydestroy/replace these owners or retain them beyondservices lifetime.
 * RoomPack/Pools readiness remains explicit; exposing a view is not readiness. */
typedef struct {
 const gh_game_services_bindings *root;
 gh_game_prepare *prepare;gh_task_manager *scenario;gh_task_threads *scenario_threads;
 uint8_t *scenario_bytes;size_t scenario_bytes_size; /*nativepointerfieldsusetypedviews*/
 gh_room_state *room_state;gh_room_pack *room_pack;gh_room_pools *pools;
 gh_game_pl_camera *pl_camera;gh_game_cockpit *cockpit;
 gh_game_objects *objects,*room_objects;
 gh_room_module *module;gh_sound_scene *sound_scene;gh_collision_pairs *collision_pairs;
 gh_game_effects *effects;gh_scene_filters *filters;
 const struct gh_esp14_provider *model_effect;
 gh_game_world_light *world_light;gh_game_model_packets *model_packets;
 gh_game_player_child **work5f8; /*canonical typed child publication*/
 const gh_event_weapon_slot *event_weapon; /*canonical player+6A8 provenance*/
 gh_game_collision_solids *collision_solids;gh_game_scene_tables *scene_tables;
 gh_game_title_player *title_player; /*canonicaltypedWork.playerObj*/
 const gh_actor_model *player_model;
 gh_game_checkpoint *checkpoint;gh_game_scene_ui *scene_ui;
 gh_scene_at_manager *scene_at;gh_game_action_buttons *action_buttons;
 gh_em_scene_placements *em_placements;gh_om_scene_placements *om_placements;gh_acd_scene_binding *acd;
 gh_game_scene_step *step;gh_game_event *event;gh_display_state *display;gh_r020_title *title;
 gh_scene_hook *scenario_exit,*scenario_callback104;
 gh_game_door *door;uint16_t *door_wait;uint8_t *system_menu_enabled;
 gh_scene_meshes *meshes;
 uint32_t room_texture_channel;int room_texture_ready;
 uint32_t *main_word4;gh_game_main_record *main_records;size_t main_record_count;
 uint8_t *scene_buffer_a,*scene_buffer_b;size_t scene_buffer_a_size,scene_buffer_b_size;
} gh_game_services_scene_view;
gh_game_devil_camera *gh_game_services_active_devil_camera(gh_game_services *);
gh_game_fixed_camera *gh_game_services_active_fixed_camera(gh_game_services *);
gh_action_step_status gh_game_services_r804_prompt(void *,void *,uint32_t *);
gh_action_step_status gh_game_services_om34f_action(void *,uint32_t,void *,uint32_t *);
gh_game_services_status gh_game_services_get_scene_view(gh_game_services *,gh_game_services_scene_view *);
gh_id_error gh_game_services_compact_room_ids(gh_game_services *s,gh_id_runtime *runtime);
/* Bind the Event controller's factory roster to the live room and resolver. */
gh_game_event_status gh_game_services_bind_event_actor_roster(gh_game_services *,
 gh_event_actor_roster *,gh_event_actor_factory *rows,size_t capacity);
gh_game_event_status gh_game_services_bind_event_actor_extra(gh_game_services *,
 gh_event_actor_extra *,const gh_event_actor_create *);
/* Read-only native execution diagnostics; counters are not game state. */
typedef struct {uint64_t player_updates_completed,child_updates_completed,om_updates_completed;
 uint32_t last_move_handle,last_move_entry,player_stage,player_frontier,child_stage,child_frontier;
 uint32_t player_handle,player_state_entry,player_frontier_line;
 uint32_t child_forces_complete,child_angles_complete,child_distances_complete,child_finish_complete;
 uint32_t emitter_active,esp_active,emitter_samples;
 uint32_t emitter_slots[4],emitter_banks[4],emitter_kinds[4],emitter_flags[4],emitter_known[4],emitter_types[4];
} gh_game_update_diagnostic;
gh_game_services_status gh_game_services_update_diagnostic(const gh_game_services *,gh_game_update_diagnostic *);

/* Resolve actual canonical actor identity before caller-specific ID filtering. */
gh_game_services_status gh_game_services_actor_view(gh_game_services *,uint32_t handle,gh_title_player_view *);
/* Original visibility bit writes on every node of the SAME registered model,
 * including a static scroll object's one canonical node. */
gh_game_services_status gh_game_services_mask_actor_nodes(gh_game_services *,uint32_t handle,
 uint32_t and_mask,uint32_t or_mask,uint32_t *frontier);
/* Dispatches a verified original Move descriptor on the SAME canonical actor.
 * Unknown methods/this-adjustments retain their exact original entry frontier. */
/* The caller owns the original Event/room condition and task. Re-entry
 * resumes the same RoomSave-backed resource and native actor construction. */
gh_game_services_status gh_game_services_enemy_set_all_00294ca0(gh_game_services *,uint32_t *,int *);
gh_game_services_status gh_game_services_move_actor(gh_game_services *,uint32_t handle,uint32_t original_entry,
 int16_t this_delta,const gh_title_player_view *,const gh_boot_work *,uint32_t *frontier);
typedef struct {const uint8_t *depth_shift;const gh_shadow_templates *shadow_templates;
 gh_shadow_emit shadow_emit;void *shadow_context;
 gh_actor_draw_emit actor_emit;void *actor_context;const gh_game_pl_camera *camera;
 gh_effect_trans_emit marker_emit;void *marker_context;} gh_game_actor_render_provider;
/* Move may produce an original shadow packet on Root's current OT. */
gh_game_services_status gh_game_services_move_actor_with_render(gh_game_services *,uint32_t handle,
 uint32_t original_entry,int16_t this_delta,const gh_title_player_view *,const gh_boot_work *,
 const gh_game_actor_render_provider *,uint32_t *frontier);
/* Actual nonstatic Trans descriptor on the SAME registered model. Draw
 * continuations live with that model; unsupported alternate/destructor bodies
 * retain their exact original entry. The provider borrows Root's one OT. */
gh_game_services_status gh_game_services_trans_erase(gh_game_services *,
    const gh_object_trans_request *,const void *owner,int *handled,uint32_t *);
/* Host-pointer disposal before original soft-reset whole vector/arena drop.
 * Active scalar state is not rewritten as death or normal room retirement. */
gh_game_services_status gh_game_services_soft_reset_owners_0030f5f0(gh_game_services *,uint32_t *frontier);
gh_game_services_status gh_game_services_scene_retire_objects_0030f8b0(gh_game_services *,uint32_t *frontier,uint32_t *blocked_handle);
/* Call after genuine Effects progress; borrowed backing remains pending.
 * Errors retain every owner/token and physical-tail cursor for retry. */
gh_game_services_status gh_game_services_collect_deferred_enemies(gh_game_services *,uint32_t *frontier);
gh_game_services_status gh_game_services_scene_release_owners(gh_game_services *,uint32_t *frontier,uint32_t *blocked_handle);
/* Owner-scoped phases of30ECF8(1), not a whole-host heap reset. Caller passes
 * each original arena separately, after its original actor/module teardown.
 * 754200 is skipped in warm mode. 754220 retires room-pack borrowers; empty
 * 754240/754C10/754C20 backing is released by the existing arena service.
 * 754210 (default/shared IO) and754230 (module/UI/MC) also have Root owners:
 * return their exact30ECF8 call sites until those providers are implemented.
 * No allocation in assets/common bundles or the shared host heap is erased. */
gh_game_services_status gh_game_services_arena_phase_0030ecf8(gh_game_services *,
 int init,uint32_t original_arena,uint32_t *frontier);
gh_game_services_status gh_game_services_release_enemies_002908c0(gh_game_services *,uint32_t *);
gh_game_services_status gh_game_services_event_mark_364(gh_game_services *,uint32_t,const gh_title_player_view *,uint32_t *);
gh_game_services_status gh_game_services_trans_actor(gh_game_services *,const gh_object_trans_request *,
 const gh_boot_work *,const gh_game_actor_render_provider *,uint32_t *frontier);
/* Borrow the same player and object resolver used by ordinary target selection. */
gh_player_target_bindings gh_game_services_scene_targets(gh_game_services *);
gh_scene_at_status gh_game_services_r105_jump_offer(void *,
 const gh_scene_at_task_request *,uint32_t *frontier);
gh_scene_step_status gh_game_services_roulette_command_00125f38(gh_game_services *,unsigned,uint32_t *);
gh_action_step_status gh_game_services_r101_placed_item_action(gh_game_services *,void *,uint32_t *);
gh_action_step_status gh_game_services_r700_casket_action(gh_game_services *,void *,uint32_t *);
gh_action_step_status gh_game_services_player_grenade_action_002dba88(gh_game_services *,void *,uint32_t *);
gh_action_step_status gh_game_services_player_pickup_action_002dbe08(gh_game_services *,void *,uint32_t *);
gh_action_step_status gh_game_services_player_raised_pickup_action_002dc078(gh_game_services *,void *,uint32_t *);
gh_action_step_status gh_game_services_enemy_prompt(gh_game_services *,uint32_t,void *,uint32_t *);
gh_action_step_status gh_game_services_player_interact_action_002dc1d0(gh_game_services *,void *,uint32_t *);
gh_action_step_status gh_game_services_r105_scenery_action(void *,uint32_t,void *,uint32_t *);
gh_action_step_status gh_game_services_r000_dograce_action(void *,uint32_t,void *,uint32_t *);
gh_action_step_status gh_game_services_stage2_gate_action(void *,uint32_t,void *,uint32_t *);
/* Stage 4 generated jumps and the R500 SCA exit. The host, callback and ownership
 * check must agree on which exit belongs to each loaded module. */
/* These RELs share the exact post-boss message area and action producer. */
static inline int gh_room_side_boss_message(unsigned room)
{return room==0x803||room==0x804||room==0x805;}
/* Same canonical message producer, with original R605 message1001. */
static inline int gh_room_boss_message(unsigned room)
{return room==0x605||gh_room_side_boss_message(room);}
static inline int gh_room_exit_jump_index(unsigned room)
{
 switch(room){
 case 0x505:return 1; /* SCA2, authored electric chamber exit. */
 case 0x508:return 1; /* SCA0 and the ship task both use JMP1 to R501. */
 case 0x605:return 1;
 case 0x803:case 0x804:case 0x805:return 1;
 case 0x802:return 0;
 case 0x608:return 1; /* Original generated JMP1 ->R603. */
 case 0x601:return 1; /* Original generated JMP1 ->R605. */
 case 0x607:return 1; /* Original generated JMP1 ->R608. */
 case 0x604:return 1; /* Original generated JMP1 ->R602. */
 case 0x606:return 1; /* Generated JMP1 ->R607; authored JMP4 is the key gate. */
 case 0x600:return 0; /* R600 SCA9/JMP0 ->R606 after its original task reset. */
 case 0x400:case 0x500:case 0x503:case 0x507:return 0;
 case 0x402:case 0x403:case 0x406:case 0x407:case 0x408:case 0x409:case 0x506:case 0x509:return 1;
 case 0x404:return 5;
 case 0x405:return 1; /* SCA0 uses its event on the first exit. */
 default:return -1;
 }
}
gh_scene_at_status gh_game_services_stage2_action_offer(void *,const gh_scene_at_task_request *,uint32_t *);
gh_scene_at_status gh_game_services_r200_area_dispatch(void *,uint32_t,gh_at_native_unit,uint8_t,int *,uint32_t *);
/* R206 original SCA callbacks 1600/1638/1678, module code17. */
gh_scene_at_status gh_game_services_r206_area_dispatch(void *,uint32_t,gh_at_native_unit,uint8_t,int *,uint32_t *);
gh_scene_at_status gh_game_services_r701_area_dispatch(void *,uint32_t,gh_at_native_unit,uint8_t,int *,uint32_t *);
gh_scene_at_status gh_game_services_r701_action_offer(void *,const gh_scene_at_task_request *,uint32_t *);
gh_action_step_status gh_game_services_r701_area_action(void *,uint32_t,void *,uint32_t *);
gh_scene_at_status gh_game_services_r409_area_dispatch(void *,uint32_t,gh_at_native_unit,uint8_t,int *,uint32_t *);
gh_scene_at_status gh_game_services_r600_action_offer(void *,const gh_scene_at_task_request *,uint32_t *);
gh_action_step_status gh_game_services_r600_area_action(void *,uint32_t,void *,uint32_t *);
gh_scene_at_status gh_game_services_r608_area_dispatch(void *,uint32_t,gh_at_native_unit,uint8_t,int *,uint32_t *);
gh_scene_at_status gh_game_services_r607_action_offer(void *,const gh_scene_at_task_request *,uint32_t *);
gh_action_step_status gh_game_services_r607_area_action(void *,uint32_t,void *,uint32_t *);
gh_scene_at_status gh_game_services_r606_area_dispatch(void *,uint32_t,gh_at_native_unit,uint8_t,int *,uint32_t *);
gh_scene_at_status gh_game_services_r606_action_offer(void *,const gh_scene_at_task_request *,uint32_t *);
gh_action_step_status gh_game_services_r606_area_action(void *,uint32_t,void *,uint32_t *);
gh_scene_at_status gh_game_services_r603_action_offer(void *,const gh_scene_at_task_request *,uint32_t *);
gh_action_step_status gh_game_services_r603_area_action(void *,uint32_t,void *,uint32_t *);
gh_scene_at_status gh_game_services_r702_action_offer(void *,const gh_scene_at_task_request *,uint32_t *);
gh_action_step_status gh_game_services_r702_area_action(void *,uint32_t,void *,uint32_t *);
gh_scene_at_status gh_game_services_r802_area_dispatch(void *,uint32_t,gh_at_native_unit,uint8_t,int *,uint32_t *);
gh_scene_at_status gh_game_services_r605_action_offer(void *,const gh_scene_at_task_request *,uint32_t *);
gh_action_step_status gh_game_services_r605_gate_action(void *,uint32_t,void *,uint32_t *);
gh_scene_at_status gh_game_services_r800_action_offer(void *,const gh_scene_at_task_request *,uint32_t *);
gh_action_step_status gh_game_services_r800_gondola_action(void *,uint32_t,void *,uint32_t *);
gh_scene_at_status gh_game_services_r700_area_dispatch(void *,uint32_t,gh_at_native_unit,uint8_t,int *,uint32_t *);
gh_scene_at_status gh_game_services_r700_action_offer(void *,const gh_scene_at_task_request *,uint32_t *);
gh_action_step_status gh_game_services_r700_area_action(void *,uint32_t,void *,uint32_t *);
gh_scene_at_status gh_game_services_r201_area_dispatch(void *,uint32_t,gh_at_native_unit,uint8_t,int *,uint32_t *);
gh_scene_at_status gh_game_services_r205_area_dispatch(void *,uint32_t,gh_at_native_unit,uint8_t,int *,uint32_t *);
gh_scene_at_status gh_game_services_r204_area_dispatch(void *,uint32_t,gh_at_native_unit,uint8_t,int *,uint32_t *);
gh_scene_at_status gh_game_services_r101_area_dispatch(void *,uint32_t,gh_at_native_unit,uint8_t,int *,uint32_t *);
gh_scene_at_status gh_game_services_r101_action_offer(void *,const gh_scene_at_task_request *,uint32_t *);
gh_action_step_status gh_game_services_r101_gate_action(gh_game_services *,void *,uint32_t *);
/* Native R102 AT actions: ticket script 2C2138 and default JMP1/JMP2 doors. */
gh_scene_at_status gh_game_services_r102_action_offer(void *,const gh_scene_at_task_request *,uint32_t *);
gh_action_step_status gh_game_services_r102_ticket_action(void *,uint32_t,void *,uint32_t *);
gh_door_status gh_game_services_same_room_door_step(gh_game_services *,const gh_game_door *,uint32_t,uint32_t *);
gh_action_step_status gh_game_services_room_jump_action(gh_game_services *,const gh_game_door_bindings *,
 void *,uint32_t *);
/* R103's post-battle messages and JMP1 action offer. */
gh_scene_at_status gh_game_services_r103_action_offer(void *,const gh_scene_at_task_request *,uint32_t *);
gh_action_step_status gh_game_services_r103_message_action(void *,void *,uint32_t *);
/* Inspect native script errors immediately after a real Scenario visit. */
gh_action_step_status gh_game_services_r100_tutorial_action(gh_game_services *,void *,
    uint32_t *frontier);
gh_scene_step_status gh_game_services_task_status(gh_game_services *,uint32_t *frontier);
/* Actual12C418 on SAME player/model/motion, with one invocation cursor. */
gh_game_event_status gh_game_services_event_return_0031c7e0(gh_game_services *,
 const gh_game_event *, uint32_t *frontier);
gh_game_event_status gh_game_services_event_r700_visibility(gh_game_services *s,int hidden,uint32_t *pc);
gh_game_event_status gh_game_services_event_player_clear(gh_game_services *,const gh_event_clear_bindings *,uint32_t *frontier);
/* Native continuation/cache metadata only, after original state5 chooses the
 * next Main2/3 visit. Actual room allocations expire later at2A6210. */
gh_game_services_status gh_game_services_begin_next_room(gh_game_services *);
uint64_t gh_game_services_ui_resource_epoch(const gh_game_services *);
/* Borrow every existing canonical rootobject. Runtime/children use root-owned
 * pointer slots, never duplicate rootidentity. New owners and16taskScenario
 * storage are private. CancreatefromexecutingMain task on nativebackend.
 * Explicit pathREFERENCE_NEAREST and cameraBINARY32_REFERENCE numericprofile. */
gh_game_services_status gh_game_services_create(const gh_game_services_bindings *,gh_game_services **);
#ifdef GH_NATIVE_STARTUP_QA
/* Read-only identity; zero means no currently authenticated R102 owner. */
uint64_t gh_game_services_qa_r102_room_epoch(const gh_game_services *);
void gh_game_services_qa_enable_r105_exit_fixture(gh_game_services *);
void gh_game_services_qa_trace_door(gh_game_services *,uint64_t tick);
void gh_game_services_qa_trace_r100_west(gh_game_services *,uint64_t tick);
#endif
void gh_game_services_clear_player_vibration_0031bd88(gh_game_services *);
/* Explicit new Main lifetime, after old room/module/Scenario release and
 * before state0 advances to1. Arms a fresh stage attempt only when its entire
 * retained ID group belongs to the canonical Cockpit. Does not run stage1,
 * reset ID/font/textures, advance RNG or change the loop state. */
gh_game_services_status gh_game_services_prepare_main_reentry(gh_game_services *);
gh_game_services_status gh_game_services_state1(gh_game_services *);
gh_game_services_status gh_game_services_state2(gh_game_services *);
gh_game_services_status gh_game_services_state3(gh_game_services *);
void gh_game_services_inspect(const gh_game_services *,gh_game_services_snapshot *);
/* Owner-thread caller; does not retain actor pointers or mutate game state. */
gh_game_services_status gh_game_services_observe_enemies(gh_game_services *,
 gh_native_enemy_observer,void *,uint64_t *room_epoch,size_t *count);
#ifdef GH_NATIVE_STARTUP_QA
gh_game_services_status gh_game_services_observe_resources(gh_game_services *,gh_native_resource_observation *);
gh_game_services_status gh_game_services_observe_enemy_context(gh_game_services *,
 gh_native_enemy_context_observer,void *,uint64_t *);
#endif
uint32_t gh_game_services_frontier(const gh_game_services *);
int gh_game_services_detail(const gh_game_services *);
/* NULL leavesexistingmainELF/driver resolver incharge; r020.rel explicitly
 * identifiesREL-relativeWait/Title/Jump entries, never guessesfromlowaddress. */
const char *gh_game_services_frontier_module(const gh_game_services *);
/* Caller firstcancels/finishes Main usingthese bindings. Later externalIDruns
 * mustbereleasedbeforeCockpit; errorsretainownerforretry. DestroysScenario
 * beforeRootbackend, views beforeassets. Doesnotown/rootruntime,assets,save,
 * borrowedstage or preexistingchildren/textures. Freesowneronlyonsuccess. */
gh_game_services_status gh_game_services_destroy(gh_game_services *);
/* Read-only canonical R101 room work, allocated by REL100 through
 * MemDefalutHeapPtr (754220 after30ECF8). No arena release/mutation. */
/* Original147028 passes754220 explicitly. Proves the native allocation live
 * and its published tutorial image spans before reporting that owner. */
gh_game_services_status gh_game_services_tutorial_owner(const gh_game_services *,gh_r207_allocation *,size_t *);
/* Fixed typed owner slots: R100/R101/R103/R104/R200 use default754220.
 * Empty slots stay zero; validates independent live allocations and sizes. */
gh_game_services_status gh_game_services_default_room_work_owners(const gh_game_services *,gh_r207_allocation out[GH_DEFAULT_ROOM_WORK_COUNT]);
gh_game_services_status gh_game_services_r101_work_owner(const gh_game_services *,gh_r207_allocation *);
gh_action_step_status gh_game_services_r001_table_action(gh_game_services *,uint32_t,void *,uint32_t *);
gh_action_step_status gh_game_services_r005_slot_action(gh_game_services *,uint32_t,void *,uint32_t *);
gh_scene_status gh_game_services_slot2_offer(gh_game_services *,void *,uint32_t *);
#ifdef __cplusplus
}
#endif
#endif

#ifndef GH_R100_LIVE_TASKS_H
#define GH_R100_LIVE_TASKS_H
#include "r100_counter_task.h"
#include "../core/game_effect_create.h"
#include "../core/scene_at_units.h"
#include "../core/game_enemy_ems.h"
#include "../core/game_math_globals.h"
#include "../core/game_scene_tables.h"
#include "../core/game_motion_camera.h"
#include "../core/game_scenario_end_soft_event.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
    gh_scene_scenario_view scenario;
    gh_task_threads *threads;
    gh_r100_init *room_init;
    gh_room_state *room;
    gh_scene_at_manager *at;
    gh_game_init_state *init;
    gh_boot_work *work;
    const gh_title_player_view *player;
    gh_enemy_ems **enemies;
    gh_r100_script_leaf checkpoint;
    void *context;
    const gh_game_math_globals *math;
    const void *elf;
    size_t elf_size;
    gh_game_scene_tables *scene_tables;
    gh_r100_script_status (*start_soft_event)(void *,gh_soft_event_start *,unsigned,uint32_t *);
    gh_r100_script_status (*set_room_camera)(void *,gh_room_camera_start *,const char *,uint32_t *);
    gh_r100_script_status (*program_se)(void *,int16_t,uint32_t *);
    const gh_room_pools *pools;
    gh_r100_om_scalar_view object_view;
    gh_r100_script_status (*camera_ended)(void *,int *,uint32_t *);
    gh_r100_script_status (*end_soft_event)(void *,gh_soft_event_end *,uint32_t *);
    gh_r100_script_door battle_door;
    gh_r100_collision_enable battle_collision;
    gh_r100_script_register_other battle_register;
    gh_r100_script_status (*battle_player_pose)(void *,const uint32_t[3],const uint32_t[3],uint32_t *);
    /* Original NULL actor/config, mode=-1, selector=-1 SetEffect.
     * The caller owns this cursor until completion; clear it for a new call. */
    gh_r100_script_status (*set_effect)(void *, gh_effect_create_call *, uint32_t bank, uint32_t index,
                                        uint32_t *);
    gh_r100_script_status (*start_break)(void *, const gh_r100_om_view *, uint32_t *);
} gh_r100_live_bindings;
struct gh_r100_live_tasks;
typedef struct {
    gh_r100_live_bindings b;
    uint32_t entry,frontier;
    int32_t slot;
    gh_r100_script_status status;
    uint8_t registered,entered,finished,frontier_relative,at3_stage;
    gh_enemy_ems_set_call set_enemy;
    gh_soft_event_start soft_start;
    gh_room_camera_start camera_start;
    gh_enemy_stamp_pose at1_pose;
    gh_soft_event_end soft_end;
    uint8_t devil_event_stage,battle_stage,battle_spawn_index,post_devil_stage;
    gh_r100_om_view roofs[2];
    gh_effect_create_call roof_effect;
    struct gh_r100_live_tasks *owner;
    gh_r100_om_view battle_gate;
    uint8_t battle_tail_stage;
    float battle_destination[3];
    uint8_t successor_stage,successor_already_active,successor_short_path,successor_tail_stage;
    uint8_t west_pair_stage;
    float west_pair_destination[3];
    uint8_t pursuit_stage;
    float pursuit_destination[3];
} gh_r100_live_task;
typedef struct gh_r100_live_tasks {gh_r100_live_task tasks[10];} gh_r100_live_tasks;
/* Original BC0 registrations. The supported wait paths run real scenario
 * fibers and native gates. The first unrecovered positive branch is explicit. */
int gh_r100_live_entry(uint32_t entry);
/* Original EmWrap GetPos resolves the current stamp owner, using the shared
 * initialized 747B00 vector when the manager has no matching actor. */
gh_r100_script_status gh_r100_enemy_position_00295ab8(const gh_game_init_state *,
    uint8_t stamp,const gh_game_math_globals *,float out[4],uint32_t *frontier);
/* Continuation after all eight original REL1BD0 SetEm calls. */
gh_r100_script_status gh_r100_battle_tail_00001e80(gh_r100_live_task *);
gh_r100_script_status gh_r100_live_register(gh_r100_live_tasks *,const gh_r100_live_bindings *,
    uint32_t entry,int32_t request,uint32_t *frontier);
#ifdef __cplusplus
}
#endif
#endif

#ifndef GH_GAME_OM300_RETIRE_H
#define GH_GAME_OM300_RETIRE_H
#include "game_om_initialize.h"
#include "game_collision_scroll.h"
#include "se_voice.h"
#include "game_actor_model_nodes.h"
#include "game_effect_release.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
 gh_om_factory *factory;
 gh_game_scene_tables *tables;
 gh_collision_scroll_mutation *scroll;
 gh_game_collision_solids *solids;
 gh_object_slot_release release_sound_slot;
 void *sound_context;
 gh_effect_release_bindings effects;
} gh_om300_retire_bindings;
typedef struct {
 gh_om300_retire_bindings bindings;
 gh_om_object *object;
 uint32_t handle,frontier,hitarea_cursor;
 uint8_t stage,weapon_effect_released;
} gh_om300_retirement;

gh_room_pool_status gh_om300_mark_00312708(gh_om_factory *,uint32_t handle,
 gh_se_voice_engine *,uint32_t *frontier);
/* Original mode3 destructor prefix for the first R100 door class. Completes
 * owned HitArea, dynamic box, named AKG, solid and resource operations.
 * Leaves 1496C0, physical allocation and registry retirement to the caller. */
gh_room_pool_status gh_om300_retire_prefix_001867c0(gh_om300_retirement *,
 const gh_om300_retire_bindings *,uint32_t handle);

typedef struct {
 gh_om300_retirement prefix;
 gh_actor_model_retirement model;
 gh_om_factory *factory;
 gh_om_object *object;
 uint32_t handle,frontier;
 uint8_t stage;
} gh_om300_full_retirement;
/* Original 30F8B0 mode3: erase secondary first, run virtual destructor,
 * then erase primary. Prior effect/script borrowers must be quiescent. */
gh_room_pool_status gh_om300_retire_0030f8b0(gh_om300_full_retirement *,
 const gh_om300_retire_bindings *,uint32_t handle);
/* Verified shared R100 OM class dispatch. The class-specific prefixes retain
 * their original differences before calling the common OM/base destructor. */
/* Release the native cross-model part borrow during ordered State5 teardown. */
gh_room_pool_status gh_om_retire_player_paper_borrow(gh_om_factory *,gh_actor_model *,uint32_t *);
uint32_t gh_om_retire_entry(uint32_t kind);
/* Registry-backed admission for the implemented placed fragment destructors. */
int gh_om_fragment_destroy_descriptor(gh_om_factory *,uint32_t,const gh_title_player_view *,uint32_t entry,uint32_t vtable);
/* Registry/resource-backed original R501 runtime OM3B2 and common OM427. */
int gh_om_r501_runtime_destroy_descriptor(gh_om_factory *,uint32_t,const gh_title_player_view *,uint32_t,uint32_t);
gh_room_pool_status gh_om_retire_mark_00312708(gh_om_factory *,uint32_t,gh_se_voice_engine *,uint32_t *);
/* Ordinary 30F650 removes 754C58 before dispatching the verified mode 3
 * destructor. The Trans owner compacts the primary registry after return. */
gh_room_pool_status gh_om_destroy_detached_mode3(gh_om300_full_retirement *,
 const gh_om300_retire_bindings *,uint32_t handle,const gh_title_player_view *,
 uint32_t original_entry);
gh_room_pool_status gh_om_retire_0030f8b0(gh_om300_full_retirement *,const gh_om300_retire_bindings *,uint32_t);
#ifdef __cplusplus
}
#endif
#endif

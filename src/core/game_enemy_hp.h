#ifndef GH_GAME_ENEMY_HP_H
#define GH_GAME_ENEMY_HP_H
#include "game_enemy_entry_tail.h"
#include "game_scene_placements.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
 gh_enemy_entry_tail *tail;
 uint32_t stage,frontier,hp;
 uint8_t equipped_count;
 /* Completed 220 HP owns its child/source identity, independently of the
  * preceding constructor's live parent alias. No resource is acquired here. */
 const gh_enemy_entry *transform_entry;
 const uint8_t *transform_resource;
 size_t transform_resource_bytes;
 gh_object_source_witness transform_source;
} gh_enemy_hp;
/* Typed registered entry HP segment, stopping before original2036B0.
 * Exact integer branches; easyMUL/CVT requires explicit
 * PCSX2 defaultChopZero reference, not verifiedPS2hardware semantics. */
gh_actor_model_status gh_enemy_hp_initialize_00202b88(gh_enemy_hp *,gh_enemy_entry_tail *,gh_em_numeric_policy);
#ifdef __cplusplus
}
#endif
#endif

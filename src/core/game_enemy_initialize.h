#ifndef GH_GAME_ENEMY_INITIALIZE_H
#define GH_GAME_ENEMY_INITIALIZE_H
#include "game_enemy_model.h"
#include "game_enemy_factory.h"
#include "game_effects.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Semantic actual2022D0 request fields. Unread gueststack holes omitted. */
typedef struct {uint32_t object_kind,position_xyz[3],yaw_bits,flags,dependency_kind,dependency_flags;uint8_t appearance,entry_number;} gh_enemy_request;

/* Compare the caller's semantic fields, including the exact coordinate
 * bits. Neither C padding nor unread guest stack slots identify a retry. */
static inline int gh_enemy_request_equal(const gh_enemy_request *a, const gh_enemy_request *b)
{
  return a->object_kind == b->object_kind && a->entry_number == b->entry_number &&
         a->dependency_kind == b->dependency_kind && a->dependency_flags == b->dependency_flags &&
         a->appearance == b->appearance && a->flags == b->flags && a->yaw_bits == b->yaw_bits &&
         a->position_xyz[0] == b->position_xyz[0] && a->position_xyz[1] == b->position_xyz[1] &&
         a->position_xyz[2] == b->position_xyz[2];
}

typedef struct {
 gh_enemy_model model;const gh_title_player_view *root;gh_enemy_request request;uint32_t stage,frontier;
 gh_game_effects *effects;gh_effect_view effect_bank,second_effect_bank;
 /* Original virtual-entry a2, retained without truncating a native pointer. */
 const gh_title_player_view *entry_parent;
} gh_enemy_initialize;
gh_actor_model_status gh_enemy202_initialize_prefix_002022d0(gh_enemy_initialize *,const gh_title_player_view *,
 const gh_enemy_request *,const gh_object_view *,gh_boot_work *,gh_core_save_view,const uint8_t *scenario14,
 const uint8_t *borrowed586aa4,gh_room_pools *,gh_heap *,const void *fog,gh_static_transform_policy);
gh_actor_model_status gh_enemy202_initialize_abort_prefix(gh_enemy_initialize *);
gh_actor_model_status gh_enemy204_release_effect_bank_00305778(gh_enemy_initialize *);
#ifdef __cplusplus
}
#endif
#endif

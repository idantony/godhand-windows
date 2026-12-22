#ifndef GH_GAME_ENEMY_EM1F_CLONE_H
#define GH_GAME_ENEMY_EM1F_CLONE_H
#include "game_enemy_initialize.h"
#include "game_actor_motion.h"
struct gh_enemy_ems;
struct gh_enemy_actor;
struct gh_enemy_entry;
/* Addresses are opaque until the registry handle and resource generation
 * resolve. Guest628 stores a handle, never a truncated host pointer. */
typedef struct {
  const gh_room_pools *pools;
  const struct gh_enemy_entry *entry;
  const gh_game_title_player *object;
  const gh_title_player_view *view;
  const gh_game_init_state *init;
  const gh_boot_work *work;
  gh_object_source_witness source;
  uint32_t handle;
} gh_enemy_em1f_parent;
typedef struct gh_enemy_em1f_clone_call {
  const void *identity;
  struct gh_enemy_ems *owner;
  const uint8_t *page;
  gh_enemy_em1f_parent parent;
  gh_enemy_request request;
  uint32_t child_handle;
  uint8_t stage, row, index;
} gh_enemy_em1f_clone_call;
#ifdef __cplusplus
extern "C" {
#endif
int gh_enemy_entry_is_em1f_primary(const struct gh_enemy_entry *);
const gh_title_player_view *gh_enemy_em1f_clone_parent(const struct gh_enemy_entry *);
int gh_enemy_entry_model_is_em1f_clone(const gh_actor_model *);
int gh_enemy_entry_is_em1f_combatant(const struct gh_enemy_entry *);
/* One zero cursor per original260890. OK/NULL preserves the original
 * manager-full/factory-null return. A completed cursor never respawns. */
gh_actor_motion_status gh_enemy_ems_spawn_em1f_clone_00260890(struct gh_enemy_ems *,
                                                              gh_enemy_em1f_clone_call *,
                                                              const struct gh_enemy_actor *, unsigned index,
                                                              gh_game_title_player **original,
                                                              uint32_t *frontier);
#ifdef __cplusplus
}
#endif
#endif

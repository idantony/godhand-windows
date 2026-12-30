#ifndef GH_GAME_ENEMY_MANAGER_H
#define GH_GAME_ENEMY_MANAGER_H
#include "game_init.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Samecanonical64 slots; native sidecars replace only guest list pointers.
 * This is EntryEm's registration prefix BEFORE virtual9C(2022D0). */
gh_init_status gh_enemy_manager_find_free_00290958(const gh_game_init_state *,int *slot);
gh_init_status gh_enemy_manager_insert_00290048(gh_game_init_state *,unsigned slot,void *actor,int32_t kind,uint32_t *frontier);
/* 290250's live-list rate writes and the following 291D48 actor-kind scan.
 * Preflight the native list before writing actor +5A8/+444. */
gh_init_status gh_enemy_manager_step_rates_00290250(gh_game_init_state *,float world_rate,
 int *has_special_music_actor);
/* Original live-list emNo query; null actor entries are skipped, HP is not read.
 * Errors preserve count. Dependency is actor +564, not slot manager-kind. */
gh_init_status gh_enemy_manager_count_dependency_002919c0(const gh_game_init_state *,uint32_t dep,uint32_t *count);
/* Original292F50: manager548 * globalcanonicalrate, no state/RNG change. */
gh_init_status gh_enemy_manager_speed_rate_00292f50(const gh_game_init_state *,const gh_boot_work *,float *);
/* 294998 consumes one nonzero wait, including high-bit byte values. */
int gh_enemy_manager_consume_wait_00294998(gh_game_init_state *);
/* 25FE8C..25FEB0, queried by the caller before spending a wait. */
int gh_enemy_transform_wait_blocks(const gh_game_init_state *, uint32_t flags16d4, uint32_t flags1644);
/* 25FE30 eligibility consumes the manager wait before querying the live list.
 * On failure both wait and output are preserved for a retry. */
gh_init_status gh_enemy_manager_can_transform_0025fe30(gh_game_init_state *, unsigned rank, uint32_t dep,
                                                       uint32_t flags16d0, uint32_t flags16d4,
                                                       uint32_t flags1644, int forced, int *eligible);
uint32_t gh_enemy_transform_kind_00260054(uint16_t room, unsigned rank, uint32_t draw);
#ifdef __cplusplus
}
#endif
#endif

#ifndef GH_GAME_ENEMY_TIMERS_H
#define GH_GAME_ENEMY_TIMERS_H
#include "game_enemy_node_cache.h"
#include "game_enemy_weapon.h"
#include "game_om_factory.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct gh_enemy_held_weapon gh_enemy_held_weapon;
typedef struct {gh_enemy_node_cache *nodes;uint32_t stage,cursor,frontier,pending_word,words[3],timer_bits[3];uint8_t pending;gh_enemy_held_weapon *held;
 gh_om_factory *room_weapon_factory;uint32_t room_weapon_handle;uint8_t room_weapon_stage,room_weapon_drop_stage;
 gh_enemy_entry *room_weapon_drop_enemy;gh_game_scene_tables *room_weapon_drop_actors;
 uint32_t room_weapon_drop_xyz[3];
 /* An EMS factory remains live in the room after 26B228 clears +6EC. */
 gh_enemy_held_weapon *loose;} gh_enemy_timers;
/* Actual30F518/31D000 shiftsMTword>>1 BEFORE signedCVT then*2^-31.
 * Timer expression is three orderedMUL5/MUL30/ADD150 referenceoperations. */
gh_actor_motion_status gh_enemy_mt_timer_reference(uint32_t mt_word,gh_em_numeric_policy,uint32_t *unit_bits,uint32_t *timer_bits);
/* 2A2 initialization: actual 31D000 draw, ordered MUL90/ADD90. */
gh_actor_motion_status gh_enemy2a2_mt_timer_reference(uint32_t mt_word,
 gh_em_numeric_policy,uint32_t *timer_bits);
/* Weaponless202/20A prefix205AE4 through3 realcanonicalMTtimer draws;
 * unported itemflag paths stay26AA30. Numericretry keepsalreadydrawnword. */
gh_actor_motion_status gh_enemy_timers_initialize_00205ae4(gh_enemy_timers *,gh_enemy_node_cache *,gh_em_numeric_policy);
gh_actor_motion_status gh_enemy_timers_with_weapon_00205ae4(gh_enemy_timers *,
    gh_enemy_node_cache *, gh_em_numeric_policy, gh_game_scene_tables *, gh_collision_scroll_mutation *,
    const gh_hitarea_shape_bindings *);
/*234C48 dynamic362: same factory, Init and26AB20 chain. */
gh_actor_motion_status gh_enemy_timers_r804_362_0026aa30(gh_enemy_timers *,gh_enemy_entry *,
 gh_game_scene_tables *,gh_collision_scroll_mutation *,const gh_hitarea_shape_bindings *);
/* Typed original enemy +6EC. A partial factory never appears as an attached weapon. */
const gh_enemy_weapon_init *gh_enemy_timers_held_weapon(const gh_enemy_timers *);
gh_enemy_weapon_init *gh_enemy_timers_held_weapon_runtime(gh_enemy_timers *);
gh_enemy_weapon_init *gh_enemy_timers_loose_weapon_runtime(const gh_enemy_timers *);
/* Original objects remain individually registered after repeated detach.
 * Native chains retain allocations; lookup/transfer always uses the real handle. */
gh_enemy_weapon_init *gh_enemy_timers_loose_weapon_runtime_at(const gh_enemy_timers *, uint32_t);
int gh_enemy_timers_loose_chain_is_registered(const gh_enemy_timers *);
gh_enemy_weapon_init *gh_enemy_timers_held_weapon_runtime_at(const gh_enemy_timers *, uint32_t);
gh_actor_motion_status gh_enemy_timers_transfer_loose_factory(gh_enemy_timers *, gh_enemy_timers *,
                                                              uint32_t);
gh_actor_motion_status gh_enemy_timers_queue_held_retirement(gh_enemy_timers *, gh_enemy_timers *,
                                                             uint32_t);
gh_actor_motion_status gh_enemy_timers_finish_weapon_retirement(gh_enemy_timers *, gh_enemy_weapon_init *);
gh_actor_motion_status gh_enemy_timers_drop_equipped_0026b1e8(gh_enemy_timers *,
    gh_enemy_entry *,gh_game_scene_tables *,uint32_t *frontier);
/* Pick up the existing EMS allocation, including after its first owner retires. */
gh_actor_motion_status gh_enemy_timers_pickup_loose361(gh_enemy_timers *,gh_enemy_entry *,
 gh_enemy_timers *source,uint32_t handle,gh_game_scene_tables *,gh_collision_scroll_mutation *);
/* A ground pickup borrows the existing registered OM for original +6EC. */
const gh_om_object *gh_enemy_timers_room_weapon(const gh_enemy_timers *);
unsigned gh_enemy_timers_weapon_kind(const gh_enemy_timers *);
gh_actor_motion_status gh_enemy_timers_pickup_room_weapon_0026ab20(gh_enemy_timers *,
    gh_enemy_entry *,gh_om_factory *,uint32_t handle,gh_game_scene_tables *,
    gh_collision_scroll_mutation *);
/* Original26B1E8->1CF4A8; caller owns the conditional MT draw. Retried ray
 * and hierarchy use the same captured attachment/coordinates, without draws. */
gh_actor_motion_status gh_enemy_timers_drop_room_weapon_0026b1e8(gh_enemy_timers *,
    gh_enemy_entry *,gh_game_scene_tables *,gh_collision_scroll_mutation *,uint32_t *frontier);

gh_actor_motion_status gh_enemy_timers_release_room_weapon(gh_enemy_timers *);
/* Drop only a previously transferred and fully retired weapon companion. */
gh_actor_motion_status gh_enemy_timers_finish_held_retirement(gh_enemy_timers *);
gh_actor_motion_status gh_enemy_timers_break_r804_362_001d0818(gh_enemy_timers *,gh_enemy_entry *,
 gh_motion_sound_consumer,void *,uint32_t *);
gh_actor_motion_status gh_enemy_timers_release_native(gh_enemy_timers *);
#ifdef __cplusplus
}
#endif
#endif

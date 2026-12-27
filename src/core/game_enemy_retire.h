#ifndef GH_GAME_ENEMY_RETIRE_H
#define GH_GAME_ENEMY_RETIRE_H
#include "game_enemy_ems.h"
#include "se_voice.h"
#include "game_actor_motion_call.h"
#include "game_actor_model_nodes.h"
#include "game_scene_dynamic.h"
#include "game_effects.h"
#ifdef __cplusplus
extern "C" {
#endif

/* The map-save loop and the room-closing pass must agree on which
 * rooms can release the complete placement list. 312708 still checks
 * each actor, its exact placement and the registered model separately. */
static inline int gh_enemy_room_releases_placements(unsigned room)
{
    switch (room) {
    case 0x000: /* Casino: each EMA5 still requires its own registered certificate. */
    case 0x001: /* Table floor, including the registered EM18 guards. */
    case 0x200: case 0x201: case 0x203: case 0x204: case 0x205: case 0x206:
    case 0x300: case 0x301: case 0x304:
    case 0x400: case 0x402: case 0x404: case 0x405: case 0x408: case 0x500:
    case 0x501: case 0x503: case 0x507: case 0x508:
    case 0x600: case 0x601:
    case 0x407: case 0x506: case 0x603: case 0x605: case 0x803:
    case 0x802: case 0x805:
    case 0x700: case 0x701: case 0x702: case 0x703: case 0x704:
    case 0x604: case 0x606: case 0x607:
        return 1;
    default:
        return 0;
    }
}

/* A dropped EMS object has no parent left to issue 312708 on its behalf. */
gh_actor_motion_status gh_enemy_ems_mark_loose_weapon_00312708(gh_enemy_ems *,
    uint32_t handle,gh_se_voice_engine *,uint32_t *frontier);

/* Move an original marked +6EC weapon to its same EMS row's retirement owner. */
gh_actor_motion_status gh_enemy_ems_mark_held_weapon_00312708(gh_enemy_ems *,
    uint32_t enemy_handle,gh_se_voice_engine *,uint32_t *frontier);

typedef struct {
    const gh_enemy_ems *owner;
    gh_se_voice_engine *voices;
    uint32_t handle;
    uint8_t stage, hitarea_cursor;
    uint8_t r200_release_all;
} gh_enemy_death_mark;

/* Original 284AC4. The carrier and its runtime item must still own one another. */
gh_actor_motion_status gh_enemy_detach_offer_001c2370(const gh_actor_model *,uint32_t *frontier);

/* Original first 312708 call for canonical R100 kind 0202 or 02A2.
 * Retains the cursor on strict attachment/resource boundaries. */
gh_actor_motion_status gh_enemy_death_mark_00312708(gh_enemy_death_mark *,
    gh_enemy_ems *,uint32_t handle,gh_se_voice_engine *,uint32_t *frontier);
typedef struct {
    gh_actor_motion_call motion;
    gh_enemy_death_mark virtual_mark;
    const gh_enemy_ems *owner;
    gh_motion_effect_consumer effect;
    void *effect_context;
    uint32_t handle, entry;
    unsigned hitarea_cursor;
    uint8_t stage;
} gh_enemy_destructor;
/* Original 202058 / 284A90 mode3 through 28EB88, stopping at resource
 * manager selection 1FE9B8. Registry/lifetime retirement remains with caller. */
gh_actor_motion_status gh_enemy_destroy_prefix_mode3(gh_enemy_destructor *,gh_enemy_ems *,
    uint32_t handle,gh_motion_effect_consumer,void *effect_context,gh_se_voice_engine *,uint32_t *frontier);
typedef struct {
    gh_enemy_death_mark mark;
    const gh_enemy_ems *owner;
    uint32_t handle;
    uint8_t stage, original_return;
    uint8_t r200_release_all; /* 2908C0 retires both opening and intermediate groups. */
} gh_enemy_manager_remove;
/* Original storeVital, ReleaseObj mark and manager-slot unlink. */
gh_actor_motion_status gh_enemy_ems_remove_00290770(gh_enemy_ems *,gh_enemy_manager_remove *,
    uint32_t handle,gh_se_voice_engine *,int *original_return,uint32_t *frontier);
typedef struct {
    gh_game_effects *effects;
    gh_scene_dynamic_owner *dynamic;
    gh_motion_effect_consumer release_effect;
    void *effect_context;
    gh_object_slot_release release_sound_slot;
    void *sound_context;
    gh_se_voice_engine *voices;
} gh_enemy_retire_bindings;
typedef struct {
    gh_enemy_destructor destructor;
    gh_actor_model_retirement model;
    gh_enemy_retire_bindings bindings;
    const gh_enemy_ems *owner;
    uint32_t handle;
    uint8_t stage;
} gh_enemy_full_retirement;
/* The weapon stays in the original primary list after its parent mark. */
gh_actor_motion_status gh_enemy_ems_retire_weapon_0030f8b0(gh_enemy_ems *,
    gh_enemy_full_retirement *,uint32_t handle,const gh_enemy_retire_bindings *,uint32_t *frontier);
/* Trans has detached the secondary vector for original weapon destructor mode3. */
gh_actor_motion_status gh_enemy_ems_destroy_detached_weapon_001c91b0(gh_enemy_ems *,
    gh_enemy_full_retirement *,uint32_t handle,const gh_enemy_retire_bindings *,uint32_t *frontier);
/* Standalone mode3 registry owner after 290770 and original flag aging.
 * Owns both vector compactions. A Trans callback with a detached secondary
 * vector must use a distinct caller adapter. */
gh_actor_motion_status gh_enemy_ems_retire_0030f8b0(gh_enemy_ems *,gh_enemy_full_retirement *,
    uint32_t handle,const gh_enemy_retire_bindings *,uint32_t *frontier);
/* Ordinary Trans already removed the secondary entry. Finish removes the
 * primary registration before freeing its borrowed EMS owner. */
gh_actor_motion_status gh_enemy_ems_destroy_detached_mode3(gh_enemy_ems *,
    gh_enemy_full_retirement *,uint32_t,const gh_title_player_view *,
    const gh_enemy_retire_bindings *,uint32_t *);
gh_actor_motion_status gh_enemy_ems_finish_detached_mode3(gh_enemy_ems *,
    gh_enemy_full_retirement *,uint32_t,const void *registry_owner,uint32_t *);
/* Native-only ownership handoff, not an original destructor success.
 * Call after logical manager removal. The service runs the existing mode3
 * prefix, then may detach a registered owned2AD wrapper while Effects still
 * borrow its SAME actor/view/model/source. Zero-init one stable call per owner.
 * Bindings, Effects, heaps and room owners must outlive deferred collection. */
typedef struct {
    gh_enemy_full_retirement retirement;
    const void *identity;
    const gh_enemy_ems *owner;
    uint64_t serial;
    uint32_t handle;
    uint8_t stage; /* 1 original prefix, 2 detached backing, 3 collected */
} gh_enemy_deferred_2ad;
typedef struct {
    const gh_title_player_view *actor;
    const gh_actor_model *model;
    gh_object_view source;
    uint64_t serial;
    uint32_t handle;
} gh_enemy_retained_backing;
gh_actor_motion_status gh_enemy_ems_defer_2ad_mode3(gh_enemy_ems *,gh_enemy_deferred_2ad *,
    uint32_t handle,const gh_title_player_view *detached_secondary,
    const gh_enemy_retire_bindings *,uint32_t *frontier);
/* Query is a retained-lifetime witness, never an active-registry lookup.
 * It is borrowed until next collect, not a new strong lease. BUSY means a
 * physical tail has begun and suspended; no new consumer may borrow it. */
gh_actor_motion_status gh_enemy_ems_deferred_2ad_view(const gh_enemy_ems *,
    const gh_enemy_deferred_2ad *,gh_enemy_retained_backing *);
/* Borrowed yields OK/collected0 without original-call acknowledgement.
 * Only no-FX-borrow permits the existing physical resource/model/actor tail.
 * Errors preserve the same cursor; completed collect is idempotent. */
gh_actor_motion_status gh_enemy_ems_collect_deferred_2ad(gh_enemy_ems *,
    gh_enemy_deferred_2ad *,int *collected,uint32_t *frontier);

#ifdef __cplusplus
}
#endif
#endif

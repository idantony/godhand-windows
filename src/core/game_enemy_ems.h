#ifndef GH_GAME_ENEMY_EMS_H
#define GH_GAME_ENEMY_EMS_H
#include "game_camera_follow.h"
#include "game_enemy_actor.h"
#include "game_enemy_move.h"
#include "game_enemy_other_move.h"
#include "game_enemy_2a2_final.h"
#include "game_enemy_resources.h"
#include "game_enemy_request.h"
#include "game_effect_create.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct gh_enemy_ems gh_enemy_ems;
struct gh_enemy2ad_init_tail;
struct gh_enemy3031;

typedef struct {
    gh_enemy_actor_bindings actor;
    const gh_enemy2a2_node_names *names_2a2;
    gh_effect_create_bindings effects_2ad;
    gh_game_action_buttons *action_buttons;
    gh_om_factory *projectile_factory;
    gh_enemy_devil_item_drop devil_item_spawn;
    void *devil_item_context;
    gh_enemy_devil_release devil_release;
    void *devil_release_context;
    gh_enemy_devil_player_grab devil_player_grab;
    void *devil_grab_context;
} gh_enemy_ems_bindings;

/* The prefix already owns the stop gate, DVD/SE preload, and spawn cursor.
 * Keep these bindings, the prefix and the RoomSave owner alive until release.
 * Run only on the original owning task. */
gh_scene_placement_status gh_enemy_ems_spawn_00294ca0(gh_enemy_ems **,
    gh_em_resource_prefix *, const gh_room_state *, const gh_enemy_ems_bindings *,
    uint32_t *frontier, int *detail);
/* Bind the original four deferred R501 rows after294B60 rewrite, without
 * reinterpreting the previous completed16-row traversal cursor. */
gh_scene_placement_status gh_enemy_ems_bind_r501_rewrite_native(gh_enemy_ems **, gh_em_resource_prefix *,
                                                                const gh_room_state *,
                                                                const gh_enemy_ems_bindings *, uint32_t *);
typedef struct {
    const gh_enemy_ems *owner;
    const uint8_t *page;
    gh_enemy_request request;
    uint8_t stage,index,stamp;
} gh_enemy_ems_set_call;
/* Original 2952D0 dynamic spawn through the same canonical EMS owner.
 * One zero-initialized cursor per invocation, retained across suspension. */
gh_scene_placement_status gh_enemy_ems_set_002952d0(gh_enemy_ems *,gh_enemy_ems_set_call *,
    uint8_t stamp,gh_game_title_player **original,uint32_t *frontier);
/* R607 REL4A0's actual stampFF EntryEm. The cursor owns a free native
 * canonical actor slot beyond saved rows; it never edits the RoomSave page. */
gh_scene_placement_status gh_enemy_ems_r607_inline_002905d0(gh_enemy_ems *, gh_enemy_ems_set_call *,
                                                            const gh_enemy_request *,
                                                            gh_game_title_player **, uint32_t *);
/* Original virtual272570 then26E988 mode2, raw range497423FE. */
gh_actor_motion_status gh_enemy_ems_r607_inline_goto(const gh_enemy_ems *, uint32_t,
                                                     const float destination[3], uint32_t *);
/* Resolve a completed actor only while the same canonical registry still owns it. */
gh_game_title_player *gh_enemy_ems_lookup(const gh_enemy_ems *, uint32_t handle);
/* Reverse lookup of a canonical entered enemy. A missing actor yields zero. */
gh_scene_placement_status gh_enemy_ems_handle_for_actor(const gh_enemy_ems *,
    const gh_game_title_player *,uint32_t *handle);
typedef struct {
    gh_game_title_player *actor;
    gh_actor_model *model;
    const gh_player_shadow *shadow;
    gh_enemy_actor *enemy202;
    gh_enemy202_move *move202;
    unsigned physical_row;
    uint8_t held_weapon,devil;
    gh_enemy2a2_virtual_init *enemy2a2;
    struct gh_enemy3031 *enemy3031;
    gh_enemy_weapon_init *weapon;
    gh_enemy_other_move *other_move;
    gh_id_base **marker_id;
    struct gh_enemy2ad_init_tail *enemy2ad;
    gh_actor_motion *devil_motion;
    gh_enemy_entry *devil_entry; /* Same canonical owner; never an enemy202 cast. */
    gh_enemy_hitareas *devil_hitareas;
    gh_enemy_solids *devil_solids;
    gh_game_init_state *init;
    gh_game_collision_solids *solids;
} gh_enemy_ems_live;
/* First-authentication lookup for a published ledger Take source. No view/container cast. */
const gh_actor_model *gh_enemy_ems_r200_take_model(const gh_enemy_ems *,const gh_title_player_view *);
/* Same native EMS/model/resource ownership for recovered cEm00 factories. */
const gh_actor_model *gh_enemy_ems_cem00_take_model(const gh_enemy_ems *,const gh_title_player_view *);
/* Same published typed EMS lifetime contract, independent of mutable AI rows. */
const gh_actor_model *gh_enemy_ems_unarmed_take_model(const gh_enemy_ems *,const gh_title_player_view *);
/* Default EM02 deflection retains a typed 26AB20 attachment. */
const gh_actor_model *gh_enemy_ems_equipped_deflect_model(const gh_enemy_ems *,const gh_title_player_view *);
/* Original native256 2BB0 zero-power Give49 ledger source. */
const gh_actor_model *gh_enemy_ems_r806_deflect_model(const gh_enemy_ems *,const gh_title_player_view *);
/* 23D860 own MD0 or MD1 motion on the entered R103 deflect source. */
const gh_actor_model *gh_enemy_ems_r103_default_deflect_model(const gh_enemy_ems *,const gh_title_player_view *);
/* Active 221DD0/221E10 source with its registered equipment or exchanged room object. */
int gh_enemy_ems_take_uses_blade(const gh_enemy_ems *,const gh_title_player_view *,const gh_boot_work *);
/* 21FD50 or 233738. Require the sender's live registered hand and issued Give. */
const gh_actor_model *gh_enemy_armed_give_model(const gh_enemy_actor *,unsigned kind,unsigned cue);
const gh_actor_model *gh_enemy_ems_weapon_take_model(const gh_enemy_ems *,const gh_title_player_view *,unsigned kind,unsigned cue);
const gh_actor_model *gh_enemy_ems_armed_combo_take_model(const gh_enemy_ems *,const gh_title_player_view *,unsigned kind,unsigned cue);
/* Published EM20 source in the extra EMS entry, including after parent retirement. */
const gh_actor_model *gh_enemy_ems_transform_take_model(const gh_enemy_ems *,const gh_title_player_view *);
/* Canonical own-resource MD0 short-grab capability, independent of AI/home. */
const gh_actor_model *gh_enemy_ems_default_short_grab_model(const gh_enemy_ems *,const gh_title_player_view *);
/* Original type3 paired rows808..814, acquired EM03/MD1 or EM02/MD4. */
const gh_actor_model *gh_enemy_ems_default_long_grab_model(const gh_enemy_ems *,const gh_title_player_view *);
const gh_actor_model *gh_enemy_ems_unarmed_em00_take_model(const gh_enemy_ems *,const gh_title_player_view *);
/* 11C348 and 23A300 share the live 520/524 lender. The later escape
 * still needs the stricter counter and retirement proof. */
const gh_actor_model *gh_enemy_ems_short_grab_lender(const gh_enemy_ems *, const gh_title_player_view *);
/* R103's entered EM00 rows, authenticated through the same canonical factory. */
const gh_actor_model *gh_enemy_ems_r103_em00_take_model(const gh_enemy_ems *,const gh_title_player_view *);
/* R103 EM04's entered MD2 rows share the EM0A wide kick and charge Give. */
const gh_actor_model *gh_enemy_ems_r103_em0a_take_model(const gh_enemy_ems *,const gh_title_player_view *);
/* Borrow registered runtime storage; use one Move cursor per physical row. */
gh_scene_placement_status gh_enemy_ems_live_at(gh_enemy_ems *,uint32_t handle,gh_enemy_ems_live *);
gh_actor_motion_status gh_enemy_ems_pickup_0026ab20(gh_enemy_ems *owner,gh_enemy_actor *actor,uint32_t handle);
/* Registered 284A28/448CA0 class with its original own EMA3 resource binding.
 * This remains valid after manager unlink until the native destructor frees it. */
/* Published cEm00 from the current RoomSave page. Independent of AI state. */
int gh_enemy_ems_registered_placement(gh_enemy_ems *,uint32_t handle);
int gh_enemy_ems_ema3_retirement_owner(gh_enemy_ems *,uint32_t handle);
int gh_enemy_ems_ema7_retirement_owner(gh_enemy_ems *,uint32_t handle);
int gh_enemy_ems_ema4_retirement_owner(gh_enemy_ems *,uint32_t handle);
int gh_enemy_ems_ema8_retirement_owner(gh_enemy_ems *,uint32_t handle);
/* Registry-first identity check for the existing typed weapon destructor lane. */
int gh_enemy_ems_registered_weapon_view(gh_enemy_ems *,uint32_t,const gh_title_player_view *);
/* A room-owner witness minted only from the actual registered EM27 grab source.
 * It survives that same actor's completed native retirement, never its reuse. */
int gh_enemy_ems_begin_em27_escape(gh_enemy_ems *,uint32_t,
 const gh_title_player_view *attacker,const gh_title_player_view *player);
/* Match the still-live exchanged actor and the resource captured by 129718. */
int gh_enemy_ems_r105_escape(gh_enemy_ems *,uint32_t,const gh_title_player_view *player,
 const gh_title_player_view *attacker,const gh_object_view *resource);
int gh_enemy_ems_retired_em27_escape(const gh_enemy_ems *,uint32_t,
 const gh_title_player_view *player);
/* Phase1 can outlive original290770 unlink while its same native allocation
 * and captured authored resource generation remain available. No publication
 * or resource reference is changed by this read-only check. */
/* Phase-one timer-zero clip provenance; independent of later actor retirement.
 * 1 valid, 0 no matching invocation, -1 matching invocation with invalid source. */
int gh_enemy_ems_em27_escape_motion(const gh_enemy_ems *,uint32_t,
    const gh_title_player_view *,const gh_object_view **);
int gh_enemy_ems_unlinked_em27_escape(const gh_enemy_ems *,uint32_t,
 const gh_title_player_view *player,const gh_title_player_view *attacker,
 const gh_object_view *resource);
void gh_enemy_ems_end_em27_escape(gh_enemy_ems *,const gh_title_player_view *player);

gh_actor_motion_status gh_enemy_ems_move_3031(gh_enemy_ems *,uint32_t,const gh_title_player_view *,
 gh_frame_random *,const gh_player_target_bindings *,gh_motion_sound_consumer,void *,uint32_t *);
gh_actor_motion_status gh_enemy_ems_move_2ad_0028e420(gh_enemy_ems *,uint32_t,
    const gh_object_opacity_environment *,const void *,size_t,const gh_se_voice_engine *,
    gh_motion_sound_consumer,void *,uint32_t *);
gh_actor_motion_status gh_enemy_ems_2ad_dtor_motion_0028e068(gh_enemy_ems *,uint32_t,uint32_t *);
gh_actor_motion_status gh_enemy_ems_2ad_dtor_bank_00305778(gh_enemy_ems *,uint32_t,uint32_t *);
/* R100 forced 0220 entry from stamp8's 25FE30. Stable pending owner
 * survives a suspended virtual Init and becomes visible after return1. */
gh_actor_motion_status gh_enemy_ems_spawn_devil_002905d0(gh_enemy_ems *,
    const gh_enemy_actor *,const gh_enemy_request *,const gh_effect_create_bindings *,
    gh_motion_sound_consumer,void *,uint32_t *);
/* Selector4 inside 208BE0. The camera owner borrows the live canonical model. */
gh_actor_motion_status gh_enemy_ems_devil_move_00212c08(gh_enemy_ems *,uint32_t,
    gh_game_devil_camera *,gh_camera_follow *,uint32_t *);
/* Bind the live Devil's existing shared Move after its normal completed-frame
 * reset. Same AT/room owner as ordinary enemy frames; no gameplay operation. */
gh_actor_motion_status gh_enemy_ems_devil_bind_scene_jump(gh_enemy_ems *,uint32_t,
    gh_scene_at_manager *,const gh_bundle *);

gh_actor_motion_status gh_enemy_ems_devil_step_00208be0(gh_enemy_ems *,uint32_t,
    gh_game_devil_camera *,gh_camera_follow *,gh_object_opacity_environment *,
    const gh_scene_nearcheck *,const gh_effect_create_bindings *,const gh_title_player_view *,const void *,size_t,uint32_t *);
gh_actor_motion_status gh_enemy_ems_abort_devil_native(gh_enemy_ems *,uint32_t *);
/* Same live +6EC relation, discoverable by either original registry handle. */
const gh_enemy_weapon_init *gh_enemy_ems_held_weapon(const gh_enemy_ems *,
    uint32_t enemy_handle, uint32_t weapon_handle);
/* Original GetEm traverses the canonical manager list and reads the actor
 * entry stamp. FF is always null. SetEscPos is the separate 2A2 XYZ writer. */
gh_actor_motion_status gh_enemy_manager_get_00290868(const gh_game_init_state *,
    uint8_t entry_number, gh_game_title_player **);
/* Original289028, after cEmWrap296180 confirms cEma2. */
gh_actor_motion_status gh_enemy2a2_start_escape_00289028(gh_game_title_player *);
/* Native cEma2::gotoSwitch: XYZ at15A0, then15B0 bit80. */
gh_actor_motion_status gh_enemy2a2_goto_switch_00289480(gh_game_title_player *,const float position[3]);

gh_actor_motion_status gh_enemy2a2_set_escape_position_00289038(gh_game_title_player *,
    const float position[4]);
/* cEmWrap::setSuspend resolves the stamp through the canonical EnemyM. */
/* Original direct cEm00 VT+64. Resolve by actor identity because
 * transformation actors can carry the original 0xFF placement stamp. */
gh_actor_motion_status gh_enemy_ems_set_actor_suspend_00275308(const gh_enemy_ems *,
    const gh_game_init_state *,const gh_game_title_player *,int suspend,uint32_t *);
gh_actor_motion_status gh_enemy_ems_set_stamp_suspend_00295bc0(const gh_enemy_ems *,
    const gh_game_init_state *,uint8_t stamp,int suspend,uint32_t *frontier);
gh_actor_motion_status gh_enemy_ems_set_stamp_lock_off_00295c10(const gh_game_init_state *,
    uint8_t stamp,int enabled,uint32_t *frontier);
/* Original cEmWrap295EE0 rechecks the stamp, then stores signed byte531. */
gh_actor_motion_status gh_enemy_ems_set_stamp_radar_type_00295ee0(const gh_enemy_ems *,
    const gh_game_init_state *,uint8_t stamp,int8_t type,uint32_t *frontier);

gh_actor_motion_status gh_enemy_ems_set_stamp_alpha_00296230(const gh_enemy_ems *,
    const gh_game_init_state *,uint8_t stamp,int enabled,uint32_t *frontier);
/* One cEmWrap SetPos on a registered weaponless EM02. The wrapper applies
 * the original position, current pose solve, Euler and final hierarchy. */
typedef struct {
    const gh_game_title_player *actor;
    float position[3],yaw;
    gh_motion_solve solve;
    gh_actor_finish_model_call finish;
    uint8_t stage;
} gh_enemy_stamp_pose;
gh_actor_motion_status gh_enemy_ems_set_stamp_pose_00295a08(const gh_enemy_ems *,
    const gh_game_init_state *,gh_enemy_stamp_pose *,uint8_t stamp,const float position[3],
    float yaw,uint32_t *frontier);
/* Position-only cEm00 virtual call used for a mounted actor. */
gh_actor_motion_status gh_enemy_ems_set_position_00276228(gh_enemy_ems *,
    uint32_t handle,const float position[3],uint32_t *frontier);
/* Original Goto wrapper for the mode0/mode2 deferred and mode9 immediate R100 calls. */
gh_actor_motion_status gh_enemy_ems_set_stamp_goto_00295f80(const gh_enemy_ems *,
    const gh_game_init_state *,uint8_t stamp,const float destination[3],uint32_t mode,int immediate,uint32_t *frontier);
/* Original non-mode15 26E988 route fields, with the authored timer bits and
 * immediate-state argument. Returning here does not execute the Move FSM. */
gh_actor_motion_status gh_enemy_ems_set_stamp_goto_timed_00295f80(const gh_enemy_ems *,
    const gh_game_init_state *,uint8_t stamp,const float destination[3],uint32_t mode,
    int immediate,uint32_t timer_bits,uint32_t *frontier);
gh_actor_motion_status gh_enemy_ems_check_stamp_goto_00296018(const gh_game_init_state *,
    uint8_t stamp,int *finished);
/* R100 AT2's original unsuspend, StartAction, mode0 Goto and SetKeepPos. */
gh_actor_motion_status gh_enemy_ems_start_goto_at2(const gh_enemy_ems *,
    const gh_game_init_state *,uint8_t stamp,const float destination[3],uint32_t *frontier);
/* R100 AT3's original cEmWrap calls, on the same registered live actor. */
gh_actor_motion_status gh_enemy_ems_start_goto_at3(const gh_enemy_ems *,uint8_t stamp,
    const float destination[3],uint32_t *frontier);
/* REL1FC4..203C original unsuspend, StartAction and deferred mode0 Goto. */
gh_actor_motion_status gh_enemy_ems_start_goto_battle(const gh_enemy_ems *,
    const gh_game_init_state *,uint8_t stamp,const float destination[3],uint32_t *frontier);
/* Original cEmWrap::SetKeepLength -> cEm00+16C8, on the registered stamp. */
gh_actor_motion_status gh_enemy_ems_set_stamp_keep_length_002960d0(const gh_enemy_ems *,
    const gh_game_init_state *,uint8_t stamp,float length,uint32_t *frontier);
gh_actor_motion_status gh_enemy_ems_set_stamp_keep_00296070(const gh_enemy_ems *,
    const gh_game_init_state *,uint8_t stamp,const float destination[3],uint32_t *frontier);
gh_actor_motion_status gh_enemy_ems_start_stamp_action_00295ce8(const gh_enemy_ems *,
    const gh_game_init_state *,uint8_t stamp,uint32_t *frontier);
gh_actor_motion_status gh_enemy_ems_start_goto_successor(const gh_enemy_ems *,
    uint8_t stamp,const float destination[3],uint32_t *frontier);
/* Original soft-event suspend/resume through the canonical enemy manager list. */
gh_actor_motion_status gh_enemy_ems_set_suspend_002948e8(const gh_enemy_ems *,
    const gh_game_init_state *, int suspend, uint32_t *frontier);
gh_actor_motion_status gh_enemy_ems_unsuspend_002948e8(const gh_enemy_ems *,
    const gh_game_init_state *, uint32_t *frontier);
/* Native cancellation after task shutdown, before manager/pools/shape cleanup.
 * This does not execute the original gameplay escape or destructor. */
int gh_enemy_ems_ema5_retirement_owner(gh_enemy_ems *,uint32_t handle);
gh_actor_motion_status gh_enemy_ems_release_native(gh_enemy_ems **, uint32_t *frontier);
/* Native shutdown: retire retained C stacks before shared sound/resource abort.
 * Includes unpublished construction owners; no original EMS state changes. */
gh_actor_motion_status gh_enemy_ems_cancel_d140_native(gh_enemy_ems *,uint32_t *frontier);
#ifdef __cplusplus
}
#endif
#endif

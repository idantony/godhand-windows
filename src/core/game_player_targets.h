#ifndef GH_GAME_PLAYER_TARGETS_H
#define GH_GAME_PLAYER_TARGETS_H
#include "game_room_pools.h"
#include "game_ray_query.h"
#include "game_title_player.h"
#include "game_init.h"
#include "game_action_buttons.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef enum {GH_PLAYER_TARGET_OK,GH_PLAYER_TARGET_ARGUMENT,GH_PLAYER_TARGET_NUMERIC,GH_PLAYER_TARGET_UNSUPPORTED,GH_PLAYER_TARGET_CALLEE} gh_player_target_status;
typedef gh_player_target_status (*gh_player_target_resolve)(void *,uint32_t handle,gh_title_player_view *,uint32_t *frontier);
typedef struct {gh_room_pools *pools;gh_game_scene_tables *actors;const gh_title_player_view *player;
 gh_player_target_resolve resolve;void *context;const void *elf;size_t elf_bytes;
 const gh_game_init_state *init; gh_game_action_buttons *actions;
 /* Return a live part origin for dependency-specific virtual 275978. */
 gh_player_target_status (*enemy_joint)(void *,const gh_title_player_view *,unsigned,float [3]);
} gh_player_target_bindings;
typedef struct {uint32_t handle;gh_title_player_view view;} gh_player_target;
gh_player_target_status gh_player_roulette_obstructed_00125b84(
 const gh_player_target_bindings *,const gh_player_target *,int *blocked,uint32_t *frontier);
/* Same754C58 registry, source flags/ID filters BEFORE class-specific fields.
 * Pure target selection; no pickup, prompt, animation or gameplay success. */
gh_player_target_status gh_player_pickup_target_0012a610(const gh_player_target_bindings *,gh_player_target *,uint32_t *frontier);
gh_player_target_status gh_player_interact_target_0012b328(const gh_player_target_bindings *,gh_player_target *,uint32_t *frontier);
gh_player_target_status gh_player_small_object_gate_00129cc8(const gh_player_target_bindings *,uint32_t *frontier);
/* Original2DDAB0 insertion-order ground-weapon query from the caller point.
 * Shared by CEM and the independent230 class; no actor-wrapper reads. */
gh_player_target_status gh_ground_weapon_from_002ddab0(const gh_player_target_bindings *,
                                                       const float origin[3], float max_range_sq,
                                                       int pickup, gh_player_target *, float target[3],
                                                       uint32_t *);
/* Original2DA038 uses SDK3A1648 atan polynomial (ELF45EA08 tables), NOT
 *1F8180's VU approximation or hostlibc atan. Finite native nearest reference. */
gh_player_target_status gh_player_target_angle_002da038(const void *elf,size_t,const float from[3],const float to[3],float heading,float limit,float *out,uint32_t *frontier);
/* 2DA2D0 uses a strict arc and the original negative-X bearing at coincident XZ. */
gh_player_target_status gh_player_target_inside_arc_002da2d0(const void *elf,size_t,const float from[3],
 const float to[3],float heading,float limit,int *inside,uint32_t *frontier);
/* 291010 mode0, options0, exclude=NULL. Uses the canonical enemy list,
 * then the same room object registry, with original segmented visibility. */
gh_player_target_status gh_player_enemy_target_00291010(const gh_player_target_bindings *,
 const gh_game_init_state *,float range,float cone,gh_player_target *,uint32_t *frontier);
/* Mode0/options0 from the original enemy caller's point and yaw. */
gh_player_target_status gh_enemy_target_from_00291010(const gh_player_target_bindings *,
 const gh_game_init_state *,const float origin[3],float yaw,float range,float cone,
 const gh_title_player_view *exclude,gh_player_target *,uint32_t *);
/* Original cEma2 mode4/options0. Enemy X<=0 arm is exact; a
 * qualified object keeps its distinct2915DC continuation frontier. */
gh_player_target_status gh_enemy_switch_target_00291010(const gh_player_target_bindings *,
                                                        const gh_game_init_state *, const float origin[3],
                                                        float yaw, float range, float cone,
                                                        gh_player_target *, uint32_t *);
/* Original241480: mode2/options0, independent of PL00 throw's options1. */
gh_player_target_status gh_enemy_entry_target_00291010(const gh_player_target_bindings *,
 const gh_game_init_state *,const float origin[3],float yaw,float range,float cone,
 const gh_title_player_view *exclude,gh_player_target *,uint32_t *);
/* The enemy item selector calls mode1 with yaw0, a 25-unit radius and a full cone. */
gh_player_target_status gh_death_drop_target_00291010(const gh_player_target_bindings *,
 const gh_game_init_state *,const float origin[3],gh_player_target *,uint32_t *frontier);
/* Same mode0 with the original excluded actor, borrowed by follow camera. */
gh_player_target_status gh_player_enemy_target_excluding_00291010(const gh_player_target_bindings *,
 const gh_game_init_state *,float range,float cone,const gh_title_player_view *exclude,
 gh_player_target *,uint32_t *frontier);
/* Original ordinary 124540 mode0: retain/clear current640, then ordered probes. */
gh_player_target_status gh_player_attack_target_00124540(const gh_player_target_bindings *,
 const gh_game_init_state *,gh_player_target *,uint32_t *frontier);
/* Original 124540 argument5 uses three enemy-only lateral focus probes. */
gh_player_target_status gh_player_throw_target_position(const gh_player_target_bindings *,
 const gh_player_target *,float position[3],uint32_t *);
gh_player_target_status gh_player_throw_target_00124540(const gh_player_target_bindings *,
 const gh_game_init_state *,gh_player_target *,uint32_t *);
/* Original 124540 argument3 selects live targets for Roulette. */
gh_player_target_status gh_player_roulette_target_00124540(const gh_player_target_bindings *,
 const gh_game_init_state *,gh_player_target *,uint32_t *frontier);
gh_player_target_status gh_player_dodge_target_00124540(const gh_player_target_bindings *,
 const gh_game_init_state *,gh_player_target *,uint32_t *frontier);
/* Player Move calls with flag zero: validate the current owner without distance or angle checks. */
gh_player_target_status gh_player_check_attack_target_00124c30(const gh_player_target_bindings *,
 const gh_game_init_state *,uint32_t *frontier);
/* The common cEm target position virtual, including its canonical scratch write. */
gh_player_target_status gh_enemy_target_position_bound(const gh_player_target_bindings *,
 const gh_title_player_view *,float [3]);
int gh_enemy_target_is_3031(const gh_title_player_view *);
gh_player_target_status gh_enemy_target_position_00275978(const gh_title_player_view *,float out[3]);
int gh_player_target_object_eligible_001b79e0(const gh_title_player_view *);
#ifdef __cplusplus
}
#endif
#endif

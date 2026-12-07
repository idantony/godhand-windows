#ifndef GH_NATIVE_ENEMY_OBSERVATION_H
#define GH_NATIVE_ENEMY_OBSERVATION_H
#include <stdint.h>
/* Read-only samples. An HP change does not establish its attacker or cause.
 * Identity is (process, room_epoch, handle), never stamp or physical slot. */
typedef struct {
 uint64_t room_epoch;
 uint32_t handle,kind,dependency,position_bits[3],yaw_bits,actor_flags,cooldown_bits;
 uint16_t stamp,hp;
 uint8_t state[3];
} gh_native_enemy_observation;
typedef void (*gh_native_enemy_observer)(void *,const gh_native_enemy_observation *);
#ifdef GH_NATIVE_STARTUP_QA
/* Once-per-tick scalar snapshot; raw float words are never evaluated. */
typedef struct {
 uint8_t known,player_known,heat_mode;
 uint32_t heat_bits[3],heat_level,money,ledger_count,last_award_kind;
 uint32_t player_event4f0,player_flags15f4;
} gh_native_resource_observation;
/* Separate bounded QA record; the stable NATIVE_ENEMY_STATE schema is unchanged. */
typedef struct {
 uint64_t room_epoch,resource_size,resource_extent;
 uint32_t handle,actor_known,typed,md_occurrence,request_flags,request_dependency;
 uint32_t home16c4,drop560,behavior16d0,status16d4;
 uint32_t timer173c,timer1740,timer17cc,raw1644;
 uint16_t manager53e,seq3ac;
 uint8_t appearance,request_appearance,extent_known,selectors[11];
} gh_native_enemy_context;
typedef void (*gh_native_enemy_context_observer)(void *,const gh_native_enemy_context *);
#endif
#endif

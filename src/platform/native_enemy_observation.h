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
#endif

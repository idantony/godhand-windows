#ifndef GH_GAME_ACTOR_MOTION_R301_CANNON_ATTACK_H
#define GH_GAME_ACTOR_MOTION_R301_CANNON_ATTACK_H
#include "game_actor_motion_r301_cannon_wait.h"
#include "game_enemy_actor.h"
#include "registered_em27_room363.h"
/* The actual EM70 occurrence3 retains original202+DF1 ->runtime229.
 *437150[229-202] selects21B4DC, the same four parity/range leaves. */
/* Original EMS8's flag10 means a real OM368, not an empty hand.
 *This pure borrowed equipment proof is also usable by movement consumers. */
static inline int gh_r301_cannon_armed_resource(const gh_actor_motion_bindings *b)
{
  if (!gh_r301_cannon_wait_resource(b) || b->model->enemy_entry->request.entry_number != 8)
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const gh_enemy_actor *a = gh_enemy_actor_from_entry(e);
  if (!a)
    return 0;
  const gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon(&a->timers);
  gh_object_view resource;
  const uint8_t *p = b->model->root.bytes;
  return !a->timers.loose && !a->timers.room_weapon_factory && !a->timers.room_weapon_stage &&
         !a->timers.room_weapon_handle && !a->timers.room_weapon_drop_stage &&
         !gh_r202_entry_word(p + 0x6ec) && !gh_r202_entry_word(p + 0x6f0) &&
         !gh_r202_entry_word(p + 0x708) && gh_enemy_entry_model_requests_weapon(b->model, 0x368) &&
         gh_registered_equipment_owner(e, held, 0x368) &&
         gh_registered_equipment_resource(held->weapon, &resource);
}
static inline int gh_r301_cannon_attack_resource(const gh_actor_motion_bindings *b)
{
  if (gh_r301_cannon_armed_resource(b))
    return 1;
  if (!gh_r301_cannon_wait_resource(b) || b->model->enemy_entry->request.entry_number != 9)
    return 0;
  const gh_enemy_actor *a = gh_enemy_actor_from_entry(b->model->enemy_entry);
  if (!a)
    return 0;
  const gh_enemy_timers *t = &a->timers;
  const uint8_t *p = b->model->root.bytes;
  return !t->held && !gh_enemy_timers_weapon_kind(t) && !t->loose && !t->room_weapon_factory &&
         !t->room_weapon_stage && !t->room_weapon_handle && !t->room_weapon_drop_stage &&
         !gh_r202_entry_word(p + 0x6ec) && !gh_r202_entry_word(p + 0x6f0) && !gh_r202_entry_word(p + 0x708);
}
#endif

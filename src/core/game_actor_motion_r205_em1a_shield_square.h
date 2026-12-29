#ifndef GH_GAME_ACTOR_MOTION_R205_EM1A_SHIELD_SQUARE_H
#define GH_GAME_ACTOR_MOTION_R205_EM1A_SHIELD_SQUARE_H
#include "game_actor_motion_r205_em1a.h"
#include "game_enemy_actor.h"
#include "registered_em27_room363.h"
/* Exact authored item8 slots: a real independently attached left366,
 * not a guest right-hand pointer or an unarmed room/stamp alias. */
static inline __attribute__((unused)) int
gh_r205_em1a_shield_square_resource(const gh_actor_motion_bindings *b)
{
  if (!gh_r205_em1a_resource(b))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const unsigned stamp = e->request.entry_number;
  const gh_enemy_actor *a = gh_enemy_actor_from_entry(e);
  if (!a)
    return 0;
  const gh_enemy_weapon_init *h = gh_enemy_timers_held_weapon(&a->timers);
  gh_object_view resource;
  const uint8_t *p = b->model->root.bytes;
  return (stamp == 2 || stamp == 3) && !e->request.appearance && e->request.flags == 8 && a->stage == 13 &&
         b->model->motion_owner == &a->motion.motion && !a->timers.loose && !a->timers.room_weapon_handle &&
         !a->timers.room_weapon_factory && !a->timers.room_weapon_stage &&
         !a->timers.room_weapon_drop_stage && gh_enemy_entry_model_requests_weapon(b->model, 0x366) &&
         gh_registered_equipment_owner(e, h, 0x366) &&
         gh_registered_equipment_resource(h->weapon, &resource) &&
         h->model.external_parent_index == (p[0x17c3] ? 10u : 16u);
}
int gh_enemy_r205_em1a_shield_death_sound_request(const gh_actor_model *, const gh_motion_sound_request *);
#endif

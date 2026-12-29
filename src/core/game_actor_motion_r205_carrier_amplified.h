#ifndef GH_GAME_ACTOR_MOTION_R205_CARRIER_AMPLIFIED_H
#define GH_GAME_ACTOR_MOTION_R205_CARRIER_AMPLIFIED_H
#include "game_actor_motion_r205_carrier_combat_sample.h"
/* The lethal branch calls 26B1E8 before binding its death motion.
 * The same registered EM70 owns the paid hit across that transfer. */
static inline int gh_r301_guard_death_resource(const gh_actor_motion_bindings *b)
{
  if (!gh_r301_cannon_wait_resource(b) || b->model->enemy_entry->request.entry_number != 8)
    return 0;
  const gh_enemy_actor *a = gh_enemy_actor_from_entry(b->model->enemy_entry);
  if (!a)
    return 0;
  if (a->timers.held)
    return gh_r301_cannon_armed_resource(b);
  return !a->timers.room_weapon_handle && gh_enemy_timers_loose_chain_is_registered(&a->timers);
}
static inline int gh_r205_carrier_amplified_receipt(const gh_actor_motion_bindings *b)
{
  if (!gh_r205_carrier_resource(b)&&!gh_r301_guard_death_resource(b))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const gh_enemy_actor *a = gh_enemy_actor_from_entry(e);
  if (!a)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const gh_title_player_view *from = a->r200_square.source;
  const gh_object_source_witness *r = &a->r200_square.resource, *now = &e->resource.source;
  unsigned before = gh_r202_entry_word(p + 0x17ac), after = gh_r202_entry_word(p + 0x548) >> 16;
  return a->r200_square.valid && a->r200_square.handle == e->handle && a->r200_square.paid == 6 &&
         a->r200_square.before == before && before && before < 0x8000u &&
         before <= (uint16_t)gh_r202_entry_word(p + 0x548) && a->r200_square.after == after &&
         after == (before > 6 ? before - 6 : 0) && gh_r202_entry_word(p + 0x17b4) == 6 && from &&
         from->bytes && from->bytes == a->r200_square.source_bytes && from->size >= 0x1684 &&
         from->original_vtable214 == 0x41d220 &&
         (uint16_t)gh_r202_entry_word(from->bytes + 0x2fe) == 0x100 && r->owner == now->owner &&
         r->owner_identity == now->owner_identity && r->kind == now->kind &&
         r->generation == now->generation;
}
#endif

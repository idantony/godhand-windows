#ifndef GH_GAME_ACTOR_MOTION_R205_CARRIER_SMALL_HURT_H
#define GH_GAME_ACTOR_MOTION_R205_CARRIER_SMALL_HURT_H
#include "game_actor_motion_r205_carriers.h"
#include "game_actor_motion_r205_carrier_amplified.h"
/* Original43DB40[228/229-200] ->24C574/24C600, one native pair draw. */
static inline int gh_r205_carrier_small_paid(const gh_actor_motion_bindings *b)
{
  if (!gh_r205_carrier_resource(b))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  const gh_enemy_actor *a = gh_enemy_actor_from_entry(e);
  if (!a)
    return 0;
  const unsigned hp = gh_r202_entry_word(p + 0x548) >> 16, saved = gh_r202_entry_word(p + 0x17ac);
  const unsigned paid = gh_r202_entry_word(p + 0x17b4);
  return hp && hp < 0x8000 && saved == hp + paid && saved < 0x8000 &&
         saved <= (uint16_t)gh_r202_entry_word(p + 0x548) &&
         (paid == 3 || (paid == 6 && gh_r205_carrier_amplified_receipt(b))) &&
         (gh_r202_entry_word(p + 0x2f4) & 65535u) == 1 && p[0x2f6] <= 3 && !p[0x2f7] && !p[0x17c3] &&
         !memcmp(p + 0x17b8, (const uint8_t[]){2, 2, 2, 1, 2, 2}, 6) && !a->timers.loose &&
         !a->timers.room_weapon_handle && !a->timers.room_weapon_factory && !a->timers.room_weapon_stage &&
         (e->request.entry_number ? !a->timers.held : gh_r205_carrier_368(b)) &&
         !gh_r202_entry_word(p + 0x6ec) && !gh_r202_entry_word(p + 0x6f0) && !gh_r202_entry_word(p + 0x708);
}
static inline int gh_r205_carrier_small_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                   size_t seq, uint32_t start, unsigned blend,
                                                   uint16_t flags)
{
  if (!gh_r205_carrier_small_paid(b) || start || blend != 2 || flags || b->model->root.bytes[0x2f6] > 1)
    return 0;
  const unsigned base = b->model->enemy_entry->request.entry_number ? 0x2d0u : 0x774u;
  return (mot == gh_r202_entry_word(b->resource + base) &&
          seq == gh_r202_entry_word(b->resource + base + 4)) ||
         (mot == gh_r202_entry_word(b->resource + base + 8) &&
          seq == gh_r202_entry_word(b->resource + base + 12));
}
static inline int gh_r205_carrier_small_bound(const gh_actor_motion *m)
{
  return m && m->bound && m->complete && m->sequence_valid && m->motion.bytes == m->b.resource &&
         m->motion.size == m->b.resource_bytes && m->motion.frames == 11 &&
         gh_r205_carrier_small_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                          m->blend_frames, m->flags) &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0);
}
#endif

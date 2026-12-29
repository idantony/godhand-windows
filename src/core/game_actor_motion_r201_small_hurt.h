#ifndef GH_GAME_ACTOR_MOTION_R201_SMALL_HURT_H
#define GH_GAME_ACTOR_MOTION_R201_SMALL_HURT_H
#include "game_actor_motion_r201_guard_attack.h"
static inline int gh_r201_small_hurt_resource(const gh_actor_motion_bindings *b)
{
  if (!gh_r201_wave456_resource(b))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  const gh_enemy_actor *a = gh_enemy_actor_from_entry(e);
  if (!a)
    return 0;
  const unsigned dep = gh_r202_entry_word(p + 0x564), power = gh_r202_entry_word(p + 0x17b4),
                 hp = gh_r202_entry_word(p + 0x548) >> 16;
  return (dep == 0x200 || dep == 0x202) && hp && hp < 0x8000 && (power == 3 || power == 4) &&
         gh_r202_entry_word(p + 0x17ac) == hp + power && gh_r202_entry_word(p + 0x17ac) < 0x8000 &&
         (gh_r202_entry_word(p + 0x2f4) & 65535u) == 1 && p[0x2f6] <= 3 && !p[0x2f7] && !p[0x17c3] &&
         p[0x17b9] == (dep == 0x200 ? 1 : 0) && p[0x17ba] == 1 && p[0x17bb] == 1 && p[0x17bc] == 1 &&
         p[0x17bd] == 1 && !a->timers.held && !a->timers.loose && !a->timers.room_weapon_handle &&
         !gh_r202_entry_word(p + 0x6ec) && !gh_r202_entry_word(p + 0x6f0) && !gh_r202_entry_word(p + 0x708);
}
static inline int gh_r201_small_hurt_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r201_small_hurt_resource(b) || start || blend != 2 || flags || b->model->root.bytes[0x2f6] > 1)
    return 0;
  const unsigned base = b->model->enemy_entry->request.dependency_kind == 0x200 ? 0x2d0u : 0x774u;
  return (mot == gh_r202_entry_word(b->resource + base) &&
          seq == gh_r202_entry_word(b->resource + base + 4)) ||
         (mot == gh_r202_entry_word(b->resource + base + 8) &&
          seq == gh_r202_entry_word(b->resource + base + 12));
}
static inline int gh_r201_small_hurt_bound(const gh_actor_motion *m)
{
  return m && m->bound && m->complete && m->sequence_valid && m->motion.bytes == m->b.resource &&
         m->motion.size == m->b.resource_bytes && m->motion.frames == 11 &&
         gh_r201_small_hurt_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                       m->blend_frames, m->flags) &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0);
}
#endif

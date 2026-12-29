#ifndef GH_GAME_ACTOR_MOTION_R205_CARRIER_ATTACK_H
#define GH_GAME_ACTOR_MOTION_R205_CARRIER_ATTACK_H
#include "game_enemy_recovery_rows.h"
#include "game_actor_motion_r205_carriers.h"
#include "game_actor_motion_call.h"
#include "game_actor_motion_r301_cannon_attack.h"
/* Original437150:228 default21A654,229 parity21B4DC. */
static inline int gh_r205_carrier_attack_resource(const gh_actor_motion_bindings *b)
{
  if(gh_r301_cannon_attack_resource(b))return 1;
  if (!gh_r205_carrier_resource(b))
    return 0;
  const gh_enemy_actor *a = gh_enemy_actor_from_entry(b->model->enemy_entry);
  if (!a)
    return 0;
  return b->model->enemy_entry->request.entry_number ? !a->timers.held : gh_r205_carrier_368(b);
}
static inline unsigned gh_r205_carrier_attack_pair(const gh_actor_motion_bindings *b, size_t mot,
                                                   size_t seq)
{
  if (!gh_r205_carrier_attack_resource(b))
    return 0;
  static const uint16_t md1[] = {0x730, 0x6f4, 0x69c, 0x6dc};
  const int one = gh_r301_cannon_attack_resource(b) || b->model->enemy_entry->request.entry_number == 0;
  if (!one)
    return gh_md0_attack_row(b->resource, b->resource_bytes, mot, seq, GH_MD0_MELEE);
  const uint16_t *rows = md1;
  const unsigned count = sizeof(md1) / sizeof(*md1);
  for (unsigned i = 0; i < count; i++) {
    const unsigned row = rows[i];
    if (mot != gh_r202_entry_word(b->resource + row))
      continue;
    if (seq == gh_r202_entry_word(b->resource + row + 4) ||
        ((row != 0x69c) && seq == gh_r202_entry_word(b->resource + row + 8)))
      return row;
  }
  return 0;
}
static inline int gh_r205_carrier_attack_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                    size_t seq, uint32_t start, unsigned blend,
                                                    uint16_t flags)
{
  if (!gh_r205_carrier_attack_resource(b) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return p[0x17c3] <= 1 && flags == 2u * p[0x17c3] && (gh_r202_entry_word(p + 0x2f4) & 0xffffu) == 0x1500 &&
         p[0x2f6] <= 1 && !p[0x2f7] && gh_r205_carrier_attack_pair(b, mot, seq);
}
/* Pure issued C1 for late samples: rank/AI state may already have changed. */
static inline unsigned gh_r205_carrier_attack_row(const gh_actor_motion *m)
{
  if (!m || !gh_r205_carrier_attack_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->motion.bytes != m->b.resource || m->motion.size != m->b.resource_bytes || m->start_frame_bits ||
      m->blend_frames != 10 || (m->flags & ~2u) ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const unsigned row = gh_r205_carrier_attack_pair(&m->b, m->motion.offset, m->sequence_offset);
  if (!row)
    return 0;
  return row;
}
#endif

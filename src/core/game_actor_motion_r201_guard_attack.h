#ifndef GH_GAME_ACTOR_MOTION_R201_GUARD_ATTACK_H
#define GH_GAME_ACTOR_MOTION_R201_GUARD_ATTACK_H
#include "game_actor_motion_r201_wave456.h"
#include "game_actor_motion_call.h"
/* REL0A88's EM08 guards retain their own MD1/MD0, although the AI
 * dispatch keys are202/200. Do not authorize the hidden MD4 operator. */
static inline int gh_r201_guard_attack_resource(const gh_actor_motion_bindings *b)
{
  if (!gh_r201_wave456_resource(b))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  return e->request.entry_number == 4 || e->request.entry_number == 5;
}
static inline unsigned gh_r201_guard_attack_pair(const gh_actor_motion_bindings *b, size_t mot, size_t seq)
{
  if (!gh_r201_guard_attack_resource(b))
    return 0;
  static const uint16_t md0[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac, 0x21c};
  static const uint16_t md1[] = {0x69c, 0x6a4, 0x6b0, 0x6dc, 0x6f4};
  const int one = b->model->enemy_entry->request.entry_number == 4;
  const uint16_t *rows = one ? md1 : md0;
  const unsigned count = one ? 5u : 7u;
  for (unsigned i = 0; i < count; i++) {
    const unsigned row = rows[i];
    if (mot != gh_r202_entry_word(b->resource + row))
      continue;
    if (seq == gh_r202_entry_word(b->resource + row + 4) ||
        ((!one || row == 0x6a4 || row == 0x6dc || row == 0x6f4) &&
         seq == gh_r202_entry_word(b->resource + row + 8)))
      return row;
  }
  return 0;
}
static inline int gh_r201_guard_attack_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                  uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r201_guard_attack_resource(b) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return p[0x17c3] <= 1 && flags == 2u * p[0x17c3] && (gh_r202_entry_word(p + 0x2f4) & 0xffffu) == 0x1500 &&
         p[0x2f6] <= 1 && !p[0x2f7] && gh_r201_guard_attack_pair(b, mot, seq);
}
/* Pure issued C1 for late samples: rank/AI state may already have changed. */
static inline unsigned gh_r201_guard_attack_row(const gh_actor_motion *m)
{
  if (!m || !gh_r201_guard_attack_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->motion.bytes != m->b.resource || m->motion.size != m->b.resource_bytes || m->start_frame_bits ||
      m->blend_frames != 10 || (m->flags & ~2u) ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const unsigned row = gh_r201_guard_attack_pair(&m->b, m->motion.offset, m->sequence_offset);
  if (!row)
    return 0;
  static const uint16_t rows[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac,
                                  0x21c, 0x69c, 0x6a4, 0x6b0, 0x6dc, 0x6f4};
  static const uint16_t frames[] = {31, 43, 45, 31, 34, 51, 70, 137, 64, 123, 81, 64};
  for (unsigned i = 0; i < 12; i++)
    if (row == rows[i])
      return m->motion.frames == frames[i] ? row : 0;
  return 0;
}
#endif

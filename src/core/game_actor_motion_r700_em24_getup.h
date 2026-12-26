#ifndef GH_GAME_ACTOR_MOTION_R700_EM24_GETUP_H
#define GH_GAME_ACTOR_MOTION_R700_EM24_GETUP_H
#include "game_actor_motion_r700_em0d_hurt.h"
#include "game_enemy_damage.h"
/* Either a paid Take19 or a registered OM364 launch may finish at 257948. */
static inline int gh_r700_em24_getup_paid(const gh_actor_motion_bindings *b)
{
  return gh_r700_em0d_hurt_paid(b) ||
         (gh_r700_em24_recovery_binding(b) && b->model->root.bytes[0x17c3] <= 1 &&
          (b->model->root.bytes[0x54a] || b->model->root.bytes[0x54b]) &&
          gh_enemy_r700_grenade_retained((const gh_enemy_actor *)(const void *)b->model->enemy_entry));
}
/*442430[224-202]->257C14: bit200 chooses1788, otherwise1790.
 *Both use the same own MD1, zero start, ten-frame blend and release1. */
static inline unsigned gh_r700_em24_getup_row(const gh_actor_motion *m)
{
  if (!m || !gh_r700_em24_recovery_binding(&m->b) || !gh_r700_em24_getup_paid(&m->b) || !m->bound ||
      !m->complete || !m->sequence_valid || m->b.model->motion_owner != m || m->start_frame_bits ||
      m->blend_frames != 10 || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, m->flags, 1, 0))
    return 0;
  const uint8_t *r = m->b.resource;
  for (unsigned row = 0x1788; row <= 0x1790; row += 8)
    if (m->motion.offset == gh_em0d_hurt_word(r + row) &&
        m->sequence_offset == gh_em0d_hurt_word(r + row + 4))
      return row;
  return 0;
}
static inline int gh_r700_em24_getup_parameters(const gh_actor_motion_bindings *b, size_t mo, size_t se,
                                                uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r700_em24_recovery_binding(b) || !gh_r700_em24_getup_paid(b) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes, *r = b->resource;
  if ((gh_em0d_hurt_word(p + 0x2f4) & 65535u) != 0xd01 || p[0x2f6] > 1 || p[0x2f7] ||
      flags != 2u * p[0x17c3])
    return 0;
  for (unsigned row = 0x1788; row <= 0x1790; row += 8)
    if (mo == gh_em0d_hurt_word(r + row) && se == gh_em0d_hurt_word(r + row + 4))
      return 1;
  return 0;
}
#endif

#ifndef GH_R703_SQUARE_DEATH_H
#define GH_R703_SQUARE_DEATH_H
#include "game_actor_motion_r703_recoil.h"
#include <math.h>
/* Ordinary Give07 is distinct from the existing Take19 recoil/death.
 * Its positive original debit survives replacement of3418 by1760/1768. */
static inline int gh_r703_square_death_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !gh_em1f_recoil_effect_resource(m) || b->work != m->work || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_handle || b->borrowed_resource_pools ||
      b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = m->root.bytes;
  const unsigned before = gh_em1f_recoil_word(p + 0x17ac);
  const unsigned state = p[0x2f4] | (unsigned)p[0x2f5] << 8;
  return !p[0x54a] && !p[0x54b] && !p[0x17c3] && !p[0x2f7] && (state == 2 || state == 0x202) && before &&
         before <= 3 && before <= (p[0x548] | (unsigned)p[0x549] << 8) &&
         gh_em1f_recoil_word(p + 0x17b4) == 3 && gh_em1f_recoil_word(p + 0x17a4) >= 3 &&
         gh_em1f_recoil_word(p + 0x17a8) >= 3 && !gh_em1f_recoil_word(p + 0x6ec) &&
         !gh_em1f_recoil_word(p + 0x6f0);
}
static inline int gh_r703_square_death_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                  uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r703_square_death_resource(b) || start || blend != 5 || flags)
    return 0;
  return (mot == gh_em1f_recoil_word(b->resource + 0x1760) &&
          seq == gh_em1f_recoil_word(b->resource + 0x1764)) ||
         (mot == gh_em1f_recoil_word(b->resource + 0x1768) &&
          seq == gh_em1f_recoil_word(b->resource + 0x176c));
}
static inline unsigned gh_r703_square_death_row(const gh_actor_motion *m)
{
  if (!m || !m->bound || !m->complete || !m->sequence_valid || !m->b.model ||
      m->b.model->motion_owner != m || m->motion.bytes != m->b.resource ||
      m->motion.size != m->b.resource_bytes ||
      !gh_r703_square_death_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                       m->blend_frames, m->flags))
    return 0;
  const unsigned row = m->motion.offset == gh_em1f_recoil_word(m->b.resource + 0x1760) ? 0x1760 : 0x1768;
  if (m->motion.frames != (row == 0x1760 ? 42u : 40u))
    return 0;
  if (gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0))
    return row;
  /*25F1F0 releases C1 before its original lottery/alpha/timer work. */
  const uint8_t *p = m->b.model->root.bytes;
  const float last = (float)(m->motion.frames - 1u);
  return !m->original_call.complete && p[0x2f5] == 2 && p[0x2f6] <= 6 && p[0x531] == 255 &&
                 (p[0x62c] & 4) && p[0x436] && !(m->motion.flags & 1u) &&
                 gh_em1f_recoil_word(p + 0x430) == gh_em1f_recoil_word((const uint8_t *)&last)
             ? row
             : 0;
}
#endif

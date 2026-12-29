#ifndef GH_R303_EM78_SQUARE_DEATH_H
#define GH_R303_EM78_SQUARE_DEATH_H
#include "game_actor_motion_r303_em78_attack.h"
#include "game_enemy_actor.h"
#include "game_actor_motion_standing_death.h"
/* 443AC0[278-205] is25E8D4. EM78 uses its own ACC/AD4,
 * not the similarly named MD2 from another enemy's DAT. */
static inline uint32_t gh_r303_death_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static inline unsigned gh_r303_death_half(const uint8_t *p)
{
  uint16_t v;
  memcpy(&v, p, 2);
  return v;
}
static inline int gh_r303_em78_square_death_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  if (!m || !gh_enemy_r303_em78_wait_model(m) || !m->enemy_entry || m->root.size < 0x1978)
    return 0;
  const gh_enemy_entry *e = m->enemy_entry;
  const uint8_t *p = m->root.bytes;
  if (b->work != e->b.work || b->resource != e->resource.bytes || b->resource_bytes != 2935232u ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const unsigned before = gh_r303_death_word(p + 0x17ac), power = gh_r303_death_word(p + 0x17b4);
  return !gh_r303_death_half(p + 0x54a) && before > 0 && before <= power &&
         before <= gh_r303_death_half(p + 0x548) && (power == 3 || power == 4 || power == 6) &&
         p[0x2f4] == 2 && (p[0x2f5] == 0 || p[0x2f5] == 2) && !p[0x2f7];
}
static inline const gh_standing_death_pair *
gh_r303_em78_square_death_pair(const gh_actor_motion_bindings *b)
{
  if (!gh_r303_em78_square_death_resource(b))
    return NULL;
  return &gh_death_acc;
}
static inline unsigned gh_r303_em78_square_death_row(const gh_actor_motion *m)
{
  return m ? gh_standing_death_row(&m->b, gh_r303_em78_square_death_pair(&m->b), m->motion.offset,
                                    m->sequence_offset, m) : 0;
}
static inline int gh_r303_em78_square_death_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                  uint32_t start, uint32_t blend, uint16_t flags)
{
  return gh_standing_death_parameters(b, gh_r303_em78_square_death_pair(b), mot, seq, start, blend, flags);
}
static inline int gh_r303_em78_square_death_bound(const gh_actor_motion *m)
{
  return m && gh_standing_death_bound(m, gh_r303_em78_square_death_pair(&m->b));
}
#endif

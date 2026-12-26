#ifndef GH_GAME_ACTOR_MOTION_R700_EM0D_HURT_H
#define GH_GAME_ACTOR_MOTION_R700_EM0D_HURT_H
#include "game_actor_motion_r700_em0d_resource.h"
#include <string.h>
static inline uint32_t gh_em0d_hurt_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static inline int gh_r700_em0d_hurt_paid(const gh_actor_motion_bindings *b)
{
  if (!gh_r700_em0d25_owner(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned hp = p[0x54a] | (unsigned)p[0x54b] << 8;
  const unsigned before = gh_em0d_hurt_word(p + 0x17ac), power = gh_em0d_hurt_word(p + 0x17b4);
  return hp && hp < 0x8000u && (power == 10 || power == 20) && before == hp + power &&
         before <= (unsigned)(p[0x548] | (unsigned)p[0x549] << 8) &&
         gh_em0d_hurt_word(p + 0x17a4) >= power && gh_em0d_hurt_word(p + 0x17a8) >= power &&
         p[0x17c3] <= 1 && !gh_em0d_hurt_word(p + 0x6e4) && !gh_em0d_hurt_word(p + 0x6e8) &&
         !gh_em0d_hurt_word(p + 0x6ec) && !gh_em0d_hurt_word(p + 0x6f0) && !gh_em0d_hurt_word(p + 0x708);
}
static inline unsigned gh_r700_em0d_hurt_row(const gh_actor_motion *m)
{
  if (!m || !gh_r700_em0d_hurt_paid(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->b.model->motion_owner != m || m->start_frame_bits || m->blend_frames != 2 ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0x42u, 1, 0))
    return 0;
  const uint8_t *r = m->b.resource, *p = m->b.model->root.bytes;
  const unsigned rows[] = {0x9d0, 0x9d8, 0x9f0};
  for (unsigned i = 0; i < 3; i++)
    if (m->motion.offset == gh_em0d_hurt_word(r + rows[i]) &&
        m->sequence_offset == gh_em0d_hurt_word(r + rows[i] + 4) &&
        m->flags == ((i == 2 ? 0x40u : 0u) | 2u * p[0x17c3]))
      return rows[i];
  return 0;
}
static inline int gh_r700_em0d_hurt_parameters(const gh_actor_motion_bindings *b, size_t mo, size_t se,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r700_em0d_hurt_paid(b) || start || blend != 2)
    return 0;
  const uint8_t *p = b->model->root.bytes, *r = b->resource;
  if ((gh_em0d_hurt_word(p + 0x2f4) & 65535u) != 0x101u || p[0x2f6] > 3 || p[0x2f7])
    return 0;
  const int rear = p[0x2f6] >= 2;
  if (flags != ((rear ? 0x40u : 0u) | 2u * p[0x17c3]))
    return 0;
  if (rear)
    return mo == gh_em0d_hurt_word(r + 0x9f0) && se == gh_em0d_hurt_word(r + 0x9f4);
  return (mo == gh_em0d_hurt_word(r + 0x9d0) && se == gh_em0d_hurt_word(r + 0x9d4)) ||
         (mo == gh_em0d_hurt_word(r + 0x9d8) && se == gh_em0d_hurt_word(r + 0x9dc));
}
int gh_enemy_r700_em0d_hurt_sound_request(const gh_actor_model *, const gh_motion_sound_request *);
#endif

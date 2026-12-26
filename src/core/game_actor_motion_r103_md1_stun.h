#ifndef GH_GAME_ACTOR_MOTION_R103_MD1_STUN_H
#define GH_GAME_ACTOR_MOTION_R103_MD1_STUN_H
#include "game_enemy_actor.h"
#include <string.h>
static inline uint32_t gh_r103_md1_stun_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static inline unsigned gh_r103_md1_stun_half(const uint8_t *p)
{
  return p[0] | (unsigned)p[1] << 8;
}
static inline int gh_r103_md1_stun_resource(const gh_actor_motion_bindings *b)
{
  if (!b || !b->model || !b->work || b->work->room != 0x103 || b->model->work != b->work ||
      !gh_actor_motion_registered_arena_deflect(b) ||
      !gh_enemy_entry_model_has_registered_resource(b->model) || !b->model->enemy_entry ||
      b->model->enemy_entry->initialize.model.occurrence != 1 || b->resource_bytes < 0x794 ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  return b->model == &e->initialize.model.model && b->model->root.bytes == e->object.view.bytes &&
         b->resource == e->resource.bytes && b->resource_bytes == e->resource.file_extent && p[0x17c3] <= 1;
}
static inline int gh_r103_md1_stun_paid(const gh_actor_motion_bindings *b)
{
  if (!gh_r103_md1_stun_resource(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned hp = gh_r103_md1_stun_half(p + 0x54a), power = gh_r103_md1_stun_word(p + 0x17b4);
  return hp && hp < 0x8000 && (power == 3 || power == 4 || power == 6) &&
         gh_r103_md1_stun_word(p + 0x17ac) == hp + power &&
         hp + power <= gh_r103_md1_stun_half(p + 0x548) && !gh_r103_md1_stun_word(p + 0x6ec) &&
         !gh_r103_md1_stun_word(p + 0x6f0);
}
/* dep203:2581FC->5F0/5F4;442860[1]->25887C->648/64C.
 * Both original calls retain276468 mirror, release1 and start0. */
static inline int gh_r103_md1_stun_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                              uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r103_md1_stun_paid(b) || start)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned phase = p[0x2f6];
  if (gh_r103_md1_stun_half(p + 0x2f4) != 0xf01 || p[0x2f7] || flags != 2u * p[0x17c3] ||
      !((!phase && blend == 3) || (phase == 8 && blend == 10)))
    return 0;
  const unsigned row = phase ? 0x648 : 0x5f0;
  return mot == gh_r103_md1_stun_word(b->resource + row) &&
         seq == gh_r103_md1_stun_word(b->resource + row + 4);
}
static inline unsigned gh_r103_md1_stun_row(const gh_actor_motion *m)
{
  if (!m || !gh_r103_md1_stun_paid(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->b.model->motion_owner != m || m->motion.bytes != m->b.resource ||
      m->motion.size != m->b.resource_bytes || m->start_frame_bits ||
      m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const unsigned rows[] = {0x5f0, 0x648};
  for (unsigned i = 0; i < 2; i++)
    if (m->blend_frames == (i ? 10u : 3u) && m->motion.frames == (i ? 111u : 86u) && m->motion.flags == 1 &&
        m->motion.offset == gh_r103_md1_stun_word(m->b.resource + rows[i]) &&
        m->sequence_offset == gh_r103_md1_stun_word(m->b.resource + rows[i] + 4))
      return rows[i];
  return 0;
}
#endif

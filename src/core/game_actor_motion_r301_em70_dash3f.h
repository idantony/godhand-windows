#ifndef GH_R301_EM70_DASH3F_H
#define GH_R301_EM70_DASH3F_H
#include "game_actor_motion_r603_attack.h"
static inline int gh_r301_em70_dash3f_resource(const gh_actor_motion_bindings *b)
{
  return b && b->work && b->work->room == 0x301 && gh_r603_attack_owner(b) &&
         b->model->enemy_entry->request.entry_number <= 4;
}
static inline unsigned gh_r301_em70_dash3f_row(const gh_actor_motion *m)
{
  if (!m || !gh_r301_em70_dash3f_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->b.model->motion_owner != m || m->motion.bytes != m->b.resource ||
      m->motion.size != m->b.resource_bytes || m->motion.frames != 39 ||
      m->motion.offset != gh_r607_light_word(m->b.resource + 0x215c) ||
      m->sequence_offset != gh_r607_light_word(m->b.resource + 0x2160) || m->start_frame_bits ||
      m->blend_frames != 3 || m->flags ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0))
    return 0;
  return 0x215c;
}
static inline int gh_r301_em70_dash3f_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                 uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r301_em70_dash3f_resource(b) || start || blend != 3 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return (gh_r607_light_word(p + 0x2f4) & 0xffffu) == 0x3f00u && p[0x2f6] <= 1 && !p[0x2f7] &&
         (gh_r607_light_word(p + 0x548) >> 16) > 0 && mot == gh_r607_light_word(b->resource + 0x215c) &&
         seq == gh_r607_light_word(b->resource + 0x2160);
}
/* 22BC14 carries variant 1 into 23B968. Each of the five
 * 23C0A0..23C164 branches reuses the MOT and selects the second SEQ. */
static inline unsigned gh_r301_em70_after_shot_row(const gh_actor_motion_bindings *b)
{
  if (!gh_r301_em70_dash3f_resource(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned dep = gh_r607_light_word(p + 0x564);
  static const unsigned rows[] = {0x2224, 0x2248, 0x2230, 0x2254, 0x223c};
  return dep >= 0x270 && dep <= 0x274 ? rows[dep - 0x270] : 0;
}
static inline int gh_r301_em70_after_shot_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                     size_t seq, uint32_t start, unsigned blend,
                                                     uint16_t flags)
{
  const unsigned row = gh_r301_em70_after_shot_row(b);
  if (!row || start || blend != 10 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return (gh_r607_light_word(p + 0x2f4) & 0xff00ffffu) == 0x01006b00u && p[0x2f6] <= 1 && !p[0x17c3] &&
         mot == gh_r607_light_word(b->resource + row) && seq == gh_r607_light_word(b->resource + row + 8);
}
#endif

#ifndef GH_GAME_ACTOR_MOTION_R506_GRAB_H
#define GH_GAME_ACTOR_MOTION_R506_GRAB_H
#include "game_actor_motion_r501_combat.h"
/* R506 EMS1 physicalEM13 / logical20E. Both original tables select
 *234EF0 C5C and23593C arg0, retaining this exact archive for C80/88/90. */
static inline int gh_r506_md2_grab_resource(const gh_actor_motion_bindings *b)
{
  if (!gh_r506_native_resource(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const gh_enemy_entry *e = b->model->enemy_entry;
  return e->request.entry_number == 1 && e->request.dependency_kind == 0x20e && !p[0x17c3] &&
         !gh_r701_word(p + 0x6e4) && !gh_r701_word(p + 0x6e8) && !gh_r701_word(p + 0x6ec) &&
         !gh_r701_word(p + 0x6f0);
}
static inline int gh_r506_md2_grab_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                              uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r506_md2_grab_resource(b) || start || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned state = gh_r701_word(p + 0x2f4) & 65535u, phase = p[0x2f6];
  if (p[0x2f7])
    return 0;
  if (state == 0x4b00 && phase <= 1 && blend == 10)
    return mot == gh_r701_word(b->resource + 0xc5c) &&
           (seq == gh_r701_word(b->resource + 0xc60) || seq == gh_r701_word(b->resource + 0xc64));
  if (state != 0x4c00 || phase > 5 || blend != (phase < 2 ? 0u : 3u))
    return 0;
  const unsigned row = 0xc68u + 8u * (phase / 2u);
  return mot == gh_r701_word(b->resource + row) && seq == gh_r701_word(b->resource + row + 4);
}
/*439DC0[213-202] ->234E24;43A024 ->2358D4 ->4E/arg3.*/
static inline int gh_r506_em13_grab_resource(const gh_actor_motion_bindings *b)
{
  if (!gh_r506_native_resource(b))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  return e->request.dependency_kind == 0x213 && e->request.entry_number >= 2 && !gh_r701_word(p + 0x6e4) &&
         !gh_r701_word(p + 0x6e8) && !gh_r701_word(p + 0x6ec) && !gh_r701_word(p + 0x6f0) && p[0x17c3] <= 1;
}
static inline int gh_r506_em13_grab_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  if(gh_r506_md2_grab_parameters(b,mot,seq,start,blend,flags))return 1;
  if (!gh_r506_em13_grab_resource(b) || start)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned state = gh_r701_word(p + 0x2f4) & 65535u;
  const unsigned phase = p[0x2f6];
  const uint8_t *r = b->resource;
  if (state == 0x4b00 && !p[0x2f7] && phase <= 1 && blend == 10 && flags == 2u * p[0x17c3])
    return mot == gh_r701_word(r + 0x7cc) &&
           (seq == gh_r701_word(r + 0x7d0) || seq == gh_r701_word(r + 0x7d4));
  if (state != 0x4e00 || p[0x2f7] || phase > 7 || flags || blend != (phase >= 4 ? 3u : 0u))
    return 0;
  const unsigned row = phase >= 4 ? 0x7e0 : phase >= 2 ? 0x7d8 : 0x7e8;
  return gh_r701_walk_pair(b, mot, seq, row) ||
         (phase >= 4 && phase < 6 && gh_r701_walk_pair(b, mot, seq, 0x7f0));
}
/*Completed7CC C1 survives SetState4E until2363E8 replaces it.*/
static inline int gh_r506_em13_grab_bound(const gh_actor_motion *m)
{
  if (!m || !gh_r506_em13_grab_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->b.model->motion_owner != m || m->motion.bytes != m->b.resource ||
      m->motion.size != m->b.resource_bytes || m->start_frame_bits || m->blend_frames != 10 ||
      m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  return m->motion.offset == gh_r701_word(m->b.resource + 0x7cc) &&
         (m->sequence_offset == gh_r701_word(m->b.resource + 0x7d0) ||
          m->sequence_offset == gh_r701_word(m->b.resource + 0x7d4));
}
#endif

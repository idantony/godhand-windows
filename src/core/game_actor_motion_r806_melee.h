#ifndef GH_GAME_ACTOR_MOTION_R806_MELEE_H
#define GH_GAME_ACTOR_MOTION_R806_MELEE_H
#include "game_actor_motion_r406_ranged.h"
#include "game_enemy_home_rows.h"
/* The six rows in 4374C0 supply both the attack and its interrupted motion. */
static const uint16_t gh_em56_melee_rows[]={0x2a8c,0x2a98,0x2aa4,0x2ab0,0x2abc,0x2ae4};
enum { GH_EM56_MELEE_COUNT=sizeof(gh_em56_melee_rows)/sizeof(*gh_em56_melee_rows) };
/* The EM56 leaves at 24C5A0 and 24DC70 share the front C1 call.
 * Keep the original row order. The weak hit uses unsigned remainder,
 * the heavy hit consumes the low two bits of the same single draw. */
static inline unsigned gh_em56_front_row(int heavy, uint32_t draw)
{
  static const uint16_t weak_rows[3] = {0x26d8, 0x29f0, 0x29e8};
  static const uint16_t heavy_rows[4] = {0x26e0, 0x26e8, 0x2bc8, 0x2bd0};
  return heavy ? heavy_rows[draw & 3u] : weak_rows[draw % 3u];
}

static inline int gh_em56_front_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                           uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!gh_r406_ranged_binding(b) || b->work->room != 0x806 || start || blend != 2 ||
      b->resource_bytes < 0x2bd8)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned state = gh_r406_word(p + 0x2f4), heavy = (state & 65535u) == 0x101u;
  if ((state & 0xfffeffffu) != (heavy ? 0x101u : 1u) || flags != 2u * p[0x17c3] ||
      (gh_r406_word(p + 0x17b4) != 3 && gh_r406_word(p + 0x17b4) != 4 &&
       !(heavy && (gh_r406_word(p + 0x17b4) == 10 || gh_r406_word(p + 0x17b4) == 6) &&
         gh_r406_word(p + 0x17ac) ==
             (unsigned)(p[0x54a] | (unsigned)p[0x54b] << 8) + gh_r406_word(p + 0x17b4) &&
         gh_r406_word(p + 0x17ac) <= (unsigned)(p[0x548] | (unsigned)p[0x549] << 8))))
    return 0;
  for (unsigned i = 0; i < (heavy ? 4u : 3u); i++) {
    const uint8_t *row = b->resource + gh_em56_front_row(heavy, i);
    if (mot == gh_r406_word(row) && seq == gh_r406_word(row + 4))
      return 1;
  }
  return 0;
}
/*43DD80[256-200] ->24D13C: the original weak rear2BEC.
 * Keep the actual debit separate from the mutable reaction phase. */
static inline int gh_em56_short_rear_pair(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                          uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r406_ranged_binding(b) || b->work->room != 0x806 || b->resource_bytes < 0x2bf4 || blend != 2 ||
      (start && start != 0x41200000u))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned hp = p[0x54a] | (unsigned)p[0x54b] << 8;
  const unsigned maximum = p[0x548] | (unsigned)p[0x549] << 8, power = gh_r406_word(p + 0x17b4);
  return hp && (power == 3 || power == 4) && gh_r406_word(p + 0x17ac) == hp + power &&
         hp + power <= maximum && p[0x17c3] <= 1 && flags == (0x40u | 2u * p[0x17c3]) &&
         mot == gh_r406_word(b->resource + 0x2bec) && seq == gh_r406_word(b->resource + 0x2bf0);
}
static inline int gh_em56_short_rear_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_em56_short_rear_pair(b, mot, seq, start, blend, flags))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return (gh_r406_word(p + 0x2f4) & 0xff00ffffu) == 1u && p[0x2f6] >= 2 && p[0x2f6] <= 3;
}
static inline int gh_em56_short_rear_call(const gh_actor_motion *m)
{
  return m && m->b.model && m->b.model->motion_owner == m && m->bound && m->complete && m->sequence_valid &&
         gh_em56_short_rear_pair(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                 m->blend_frames, m->flags) &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0x42, 1, m->start_frame_bits);
}
static inline int gh_r806_sidestep_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                              uint32_t start, uint32_t blend, uint16_t flags)
{
  /* Both registered EM56 placements use original2148A4's same pair. */
  if (!gh_r406_ranged_binding(b) || start || blend != 10 ||
      b->resource_bytes < 0x67c)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r406_word(p + 0x2f4) & 0xffffu) != 0x900 || p[0x2f6] > 1 || p[0x2f7] > 2 ||
      flags != 2u * p[0x17c3])
    return 0;
  for (unsigned side = 0; side < 2; side++) {
    if (p[0x2f7] != 2 && p[0x2f7] != side)
      continue;
    const uint8_t *row = b->resource + gh_enemy_sidestep_row(0x256, side ^ p[0x17c3], 0);
    if (mot == gh_r406_word(row) && seq == gh_r406_word(row + 4))
      return 1;
  }
  return 0;
}
static inline int gh_r806_melee_parameters(const gh_actor_motion_bindings*b,size_t mot,size_t seq,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(!gh_r406_ranged_binding(b)||start||blend!=10||b->resource_bytes<0x2af0)return 0;
 const uint8_t*p=b->model->root.bytes;
 if((gh_r406_word(p+0x2f4)&0xffffu)!=0x1500||p[0x2f6]>1||p[0x2f7]||flags!=2u*p[0x17c3])return 0;
 const unsigned delta=(gh_r406_word(p+0x16d4)&0x04000000u)?8:4;
 for(unsigned i=0;i<GH_EM56_MELEE_COUNT;i++)if(mot==gh_r406_word(b->resource+gh_em56_melee_rows[i])&&seq==gh_r406_word(b->resource+gh_em56_melee_rows[i]+delta))return 1;
 return 0;
}
/* Original2146C4 uses start0/blend5/current mirror and releases C1. */
static inline int gh_r806_turn_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                          uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!gh_r406_ranged_binding(b) || b->work->room != 0x806 || start || blend != 5 ||
      flags != 2u*b->model->root.bytes[0x17c3] ||
      b->resource_bytes < 0x25ac)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r406_word(p + 0x2f4) & 0xffffu) != 0x800 || p[0x2f6] > 1 || p[0x2f7] > 1 || p[0x17c3]>1)
    return 0;
  return (mot == gh_r406_word(b->resource + 0x259c) && seq == gh_r406_word(b->resource + 0x25a0)) ||
         (mot == gh_r406_word(b->resource + 0x25a4) && seq == gh_r406_word(b->resource + 0x25a8));
}
/* 254450's native256 entry uses variant1 and the default three rows.
 * 440700[256-20A] skips the speed multiplier; the three row tables
 * indexed by dep-205 select 2547B0/254D1C/254FEC, not A68/A70/A78. */
static inline int gh_em56_air_paid(const gh_actor_motion_bindings *b)
{
  if (!gh_r406_ranged_binding(b) || b->work->room != 0x806)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned hp = (unsigned)(gh_r406_word(p + 0x548) >> 16), maximum = gh_r406_word(p + 0x548) & 65535u,
                 before = gh_r406_word(p + 0x17ac), power = gh_r406_word(p + 0x17b4);
  return before && before <= maximum && (power == 3 || power == 6) &&
         hp == (before > power ? before - power : 0) && (gh_r406_word(p + 0x16d4) & 0x1000u) &&
         !gh_r406_word(p + 0x6f0) && !gh_r406_word(p + 0x700) && !gh_r406_word(p + 0x704);
}
static inline int gh_em56_air_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                         uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!gh_em56_air_paid(b) || start || blend != 3 || b->resource_bytes < 0x5d0)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r406_word(p + 0x2f4) & 65535u) != 0x801u || p[0x2f7] != 1 || p[0x2f6] > 5 ||
      flags != 2u * p[0x17c3])
    return 0;
  for (unsigned row = 0x5b8; row <= 0x5c8; row += 8)
    if (mot == gh_r406_word(b->resource + row) && seq == gh_r406_word(b->resource + row + 4))
      return 1;
  return 0;
}
/* 442430[256-202] ->257A2C: timer-positive passive get-up;
 * timer-zero rows issue2609A8(30,1B,37). Flip uses443170's618/620. */
static inline int gh_em56_recover_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                             uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!gh_em56_air_paid(b) || start || flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned mode = gh_r406_word(p + 0x2f4) & 65535u;
  if (p[0x2f6] > 1 || p[0x2f7] || !((mode == 0xd01u && blend == 10) || (mode == 0x1401u && blend == 3)))
    return 0;
  static const uint16_t rows[] = {0x360, 0x2b98, 0x2ba0, 0x262c, 0x618, 0x620};
  for (unsigned i = 0; i < 6; i++)
    if ((i < 4) == (mode == 0xd01u) && mot == gh_r406_word(b->resource + rows[i]) &&
        seq == gh_r406_word(b->resource + rows[i] + 4))
      return 1;
  return 0;
}
static inline unsigned gh_em56_recover_row(const gh_actor_motion *m)
{
  if (!m || !gh_em56_air_paid(&m->b) || !m->bound || !m->complete || !m->sequence_valid || m->step_stage ||
      m->sequence_stage || m->sequence_pending ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) ||
      m->flags != 2u * m->b.model->root.bytes[0x17c3])
    return 0;
  static const uint16_t rows[] = {0x360, 0x2b98, 0x2ba0, 0x262c, 0x618, 0x620};
  for (unsigned i = 0; i < 6; i++)
    if (m->blend_frames == (i < 4 ? 10u : 3u) &&
        m->motion.offset == gh_r406_word(m->b.resource + rows[i]) &&
        m->sequence_offset == gh_r406_word(m->b.resource + rows[i] + 4))
      return rows[i];
  return 0;
}
/* Original211F10/2131F0/213A50/213FE0/23D134 retain276468's
 * actual mirror in t0. Certify the selected directory pair as well as
 * start/blend/mirror; a nonzero flag alone never authorizes a call. */
static inline int gh_em56_walk_wait_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!gh_r406_ranged_binding(b) || b->work->room != 0x806 || start || blend != 10 ||
      flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned mode = gh_r406_word(p + 0x2f4) & 65535u;
  if (p[0x2f7] > (mode == 0x700 ? 1u : 0u) || p[0x2f6] > (mode ? 1u : 3u))
    return 0;
  unsigned rows[3] = {0}, count = 0;
  if (!mode) {
    rows[count++] = 0x25ac;
    rows[count++] = 0x25dc;
  } else if (mode == 0x500)
    rows[count++] = 0x25dc;
  else if (mode == 0x600)
    rows[count++] = gh_r406_word(p + 0x16d4) & 0x04000000u ? 0x25f4 : 0x25ec;
  else if (mode == 0x700)
    rows[count++] = 0x25e4;
  else if (mode == 0x6b00 || mode == 0x6c00) {
    rows[count++] = 0x2afc;
    rows[count++] = 0x2b04;
    if (mode == 0x6c00)
      rows[count++] = 0x2be4;
  }
  for (unsigned i = 0; i < count; i++)
    if (mot == gh_r406_word(b->resource + rows[i]) && seq == gh_r406_word(b->resource + rows[i] + 4))
      return 1;
  return 0;
}
#endif

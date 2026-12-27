#ifndef GH_GAME_ACTOR_MOTION_R804_ENTRY_H
#define GH_GAME_ACTOR_MOTION_R804_ENTRY_H
#include "game_actor_motion.h"
#include "game_enemy_entry.h"
#include "game_enemy_late_boss.h"
#include <string.h>
static inline uint32_t gh_r804_entry_word(const uint8_t *p)
{
  uint32_t n;
  memcpy(&n, p, 4);
  return n;
}
static inline int gh_r804_entry_binding(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work != e->b.work || b->work->room != 0x804 ||
      !gh_late_boss_placement(&e->request, 0x804) || e->request.object_kind != 0x279 ||
      m != &e->initialize.model.model || m->root.bytes != e->object.view.bytes || m->root.size < 0x186c ||
      e->initialize.model.occurrence || !gh_enemy_entry_model_has_registered_resource(m) ||
      b->resource != e->resource.bytes || !e->resource.file_extent_known ||
      b->resource_bytes != e->resource.file_extent || b->resource_bytes < 0x2150 ||
      b->resource_bytes > e->resource.size || b->borrowed_resource_owner || b->borrowed_resource_entry ||
      b->borrowed_resource_pools || b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = m->root.bytes;
  return gh_r804_entry_word(p + 0x214) == 0x4479c8 && (gh_r804_entry_word(p + 0x2fc) >> 16) == 0x279 &&
         gh_r804_entry_word(p + 0x564) == 0x279 && gh_r804_entry_word(p + 0x1648) == 0x279 &&
         gh_r804_entry_word(p + 0x1644) == e->request.flags && !gh_r804_entry_word(p + 0x164c) &&
         !p[0x640] && !p[0x641] && p[0x1650] == 32 && !p[0x1651];
}
/* 43A4A0[19,1A] selects the two PL00 clips in the R804 attacker's MD0. */
static inline unsigned gh_em79_hold_row(unsigned phase)
{
  return phase == 0 ? 0x2138 : phase == 2 ? 0x2140 : 0;
}
static inline unsigned gh_em79_hold17_row(unsigned phase)
{ return phase==0?0x20e0:phase==2?0x20e8:0; }
static inline int gh_em79_lender(const gh_enemy_entry *e, const gh_boot_work *work)
{
  if (!e || !work || e->b.work != work || !e->published || !e->handle)
    return 0;
  const gh_actor_model *model = &e->initialize.model.model;
  const gh_actor_motion *m = model->motion_owner;
  return m && m->b.model == model && model->enemy_entry == e && gh_r804_entry_binding(&m->b);
}
/* 21D75C selects two consecutive SEQ offsets. Only the short
 * close-range strike has them directly after the motion offset. */
static inline unsigned gh_em79_attack_seq(unsigned row)
{
  return row + (row == 0x2018 ? 4 : 8);
}
static inline int gh_em79_attack_pair(const gh_actor_motion_bindings *b, size_t motion, size_t candidate)
{
  static const uint16_t rows[] = {0x2018, 0xcc8, 0x908};
  for (size_t i = 0; i < 3; i++) {
    const unsigned row = rows[i], seq = gh_em79_attack_seq(row);
    if (motion == gh_r804_entry_word(b->resource + row) &&
        (candidate == gh_r804_entry_word(b->resource + seq) ||
         candidate == gh_r804_entry_word(b->resource + seq + 4)))
      return 1;
  }
  return 0;
}
/* 214298 uses independent MOT/SEQ pairs for the two signed turns. */
static inline int gh_r804_turn_pair(const gh_actor_motion_bindings *b, size_t mot, size_t seq)
{
  if (!gh_r804_entry_binding(b))
    return 0;
  const uint8_t *r = b->resource;
  return (mot == gh_r804_entry_word(r + 0x1fe4) && seq == gh_r804_entry_word(r + 0x1fe8)) ||
         (mot == gh_r804_entry_word(r + 0x1fec) && seq == gh_r804_entry_word(r + 0x1ff0));
}
/*221684: own2024, both heat SEQs, original221718 blend10/release1. */
static inline int gh_r804_combo16_pair(const gh_actor_motion *m)
{
  if (!m || !gh_r804_entry_binding(&m->b) || m->blend_frames != 10 ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const uint8_t *p = m->b.model->root.bytes, *r = m->b.resource;
  return p[0x17c3] <= 1 && m->flags == 2u * p[0x17c3] &&
         m->motion.offset == gh_r804_entry_word(r + 0x2024) &&
         (m->sequence_offset == gh_r804_entry_word(r + 0x2028) ||
          m->sequence_offset == gh_r804_entry_word(r + 0x202c));
}
/*234A6C/AB4: real2030/2034/2038, both heat SEQs and retained mirror. */
static inline int gh_r804_side4a_pair(const gh_actor_motion *m)
{
  if (!m || !gh_r804_entry_binding(&m->b) || m->blend_frames != 10 ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const uint8_t *p = m->b.model->root.bytes, *r = m->b.resource;
  return p[0x17c3] <= 1 && m->flags == 2u * p[0x17c3] &&
         m->motion.offset == gh_r804_entry_word(r + 0x2030) &&
         (m->sequence_offset == gh_r804_entry_word(r + 0x2034) ||
          m->sequence_offset == gh_r804_entry_word(r + 0x2038));
}
/* 247764..247794 supplies own2148/214C, start0/blend0/mirror2. */
static inline int gh_r804_entry_parameters(const gh_actor_motion_bindings *b, size_t motion, size_t seq,
                                           uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!gh_r804_entry_binding(b) || start || blend)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return (gh_r804_entry_word(p + 0x2f4) & 0xff00ffffu) == 0x9800u && p[0x2f6] <= 1 && p[0x17c3] <= 1 &&
         flags == 2u * p[0x17c3] && motion == gh_r804_entry_word(b->resource + 0x2148) &&
         seq == gh_r804_entry_word(b->resource + 0x214c);
}
static inline int gh_actor_motion_bound_r804_entry(const gh_actor_motion *m)
{
  if (!m || !gh_r804_entry_binding(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->b.model->motion_owner != m || m->motion.bytes != m->b.resource ||
      m->motion.size != m->b.resource_bytes ||
      !gh_r804_entry_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                m->blend_frames, m->flags))
    return 0;
  const gh_actor_motion_invocation *c = &m->original_call;
  return c->complete && c->release_previous && c->model == m->b.model && c->work == m->b.work &&
         c->resource == m->b.resource && c->resource_bytes == m->b.resource_bytes &&
         c->motion_offset == m->motion.offset && c->candidate_offset == m->sequence_offset &&
         !c->start_frame_bits && !c->blend_frames && c->flags == m->flags;
}
/* 22FEC0 uses two effect-bearing triples. The intervening 2048
 * pair has no effect records. Index zero means no authenticated row. */
static inline unsigned gh_r804_paired_fx(const gh_actor_motion *m, const uint8_t **record)
{
  if (!m || !gh_r804_entry_binding(&m->b) || m->blend_frames != 3 || !m->b.model->enemy_entry ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const uint8_t *p = m->b.model->root.bytes, *r = m->b.resource;
  if (gh_r804_entry_word(p + 0x2f4) != 0x11700u || p[0x17c3] > 1 || m->flags != 2u * p[0x17c3])
    return 0;
  const unsigned row = m->motion.offset == gh_r804_entry_word(r + 0x2054)   ? 0x2054
                       : m->motion.offset == gh_r804_entry_word(r + 0x203c) ? 0x203c
                                                                            : 0;
  const size_t off = m->sequence_offset, n = m->b.resource_bytes;
  if (!row || off > n || n - off < 32)
    return 0;
  unsigned id = row == 0x2054 ? 1 : 3;
  if (off == gh_r804_entry_word(r + row + 8))
    ++id;
  else if (off != gh_r804_entry_word(r + row + 4))
    return 0;
  const uint8_t *seq = r + off;
  const unsigned at = seq[20] + 256u * seq[21];
  if (memcmp(seq, "SEQ", 4) || seq[22] != 1 || seq[23] || seq[28] != 1 || at > n - off || n - off - at < 12)
    return 0;
  const uint8_t *v = seq + at;
  if (gh_r804_entry_word(v) || gh_r804_entry_word(v + 4) != 0xd0000000u ||
      gh_r804_entry_word(v + 8) != (0x7ff00u | id))
    return 0;
  if (record)
    *record = v;
  return id;
}
/* The only entry effect is D0:5 on the actor's frame zero. */
static inline const uint8_t *gh_r804_entry_fx_record(const gh_actor_motion *m)
{
  if (!gh_actor_motion_bound_r804_entry(m))
    return NULL;
  const size_t seq = m->sequence_offset, n = m->b.resource_bytes;
  if (seq > n || n - seq < 0x20)
    return NULL;
  const uint8_t *p = m->b.resource + seq;
  static const uint8_t expected[] = {0, 0, 0, 0, 0, 0, 0, 0xd0, 5, 0xff, 7, 0};
  const size_t at = p[0x14] + 256u * p[0x15];
  return !memcmp(p, "SEQ", 4) && p[0x1c] == 1 && p[0x16] == 1 && !p[0x17] && at <= n - seq &&
                 n - seq - at >= sizeof(expected) && !memcmp(p + at, expected, sizeof(expected))
             ? p + at
             : NULL;
}
#endif

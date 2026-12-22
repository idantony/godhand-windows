#ifndef GH_R802_TAKE19_H
#define GH_R802_TAKE19_H
#include "game_actor_motion_r702_native.h"
#include <math.h>
/* Original R802 first eight EMS: EM3A MD0 or MD1. TXE changes
 *242 to243 without changing MD1 or the authored242/1 request. */
static inline int gh_r802_take19_binding(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work->room != 0x802 || e->b.work != b->work || m->work != b->work ||
      m != &e->initialize.model.model || m->root.bytes != e->object.view.bytes || m->root.size < 0x1978 ||
      e->request.entry_number > 7 || e->request.appearance || e->resource.kind != 0x23a ||
      !gh_enemy_stage8_is_cem00_entry(&e->request, 0x802) ||
      !gh_enemy_entry_model_has_registered_resource(m) || !e->resource.file_extent_known ||
      e->resource.file_extent != 5620864u || e->resource.file_extent > e->resource.size ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *a = m->root.bytes;
  const unsigned dep = e->request.dependency_kind;
  const unsigned runtime = dep == 0x242 && e->request.dependency_flags ? 0x243 : dep;
  return (dep == 0x23a || dep == 0x242) && e->initialize.model.occurrence == (dep == 0x242 ? 1u : 0u) &&
         (gh_r702_word(a + 0x2fc) >> 16) == 0x23a && gh_r702_word(a + 0x564) == runtime &&
         gh_r702_word(a + 0x1644) == e->request.flags && gh_r702_word(a + 0x1648) == dep &&
         gh_r702_word(a + 0x164c) == e->request.dependency_flags && a[0x1650] == e->request.appearance &&
         a[0x1651] == e->request.entry_number && a[0x640] == e->request.entry_number && !a[0x641];
}
/* Authored idle and ordinary navigation C1 survives20CA90's0301 write.
 * Incoming state and exact row remain checked separately before debit. */
static inline int gh_r802_take19_pair(const gh_actor_motion *m, const uint8_t *incoming)
{
  if (!m || !gh_r802_take19_binding(&m->b) || m->start_frame_bits)
    return 0;
  const unsigned dep = gh_r702_word(m->b.model->root.bytes + 0x564);
  const unsigned idle = dep == 0x23a ? 0x98 : 0x35cc;
  const unsigned wait = dep == 0x23a ? 0xb0 : 0x35d4, walk = dep == 0x23a ? 0xc0 : 0x35e4;
  const unsigned state = incoming ? gh_r702_word(incoming + 0x2f4) & 65535u : 0;
  if (incoming && (incoming != m->b.model->root.bytes || incoming[0x2f6] > 3 ||
                   incoming[0x2f7] > (state == 0x900 ? 2u : state == 0x800 ? 1u : 0u)))
    return 0;
  /*211C08/2705D8 can publish home/approach/chase/turn/melee before
   * phase0 replaces the live idle/wait C1. The issued pair and sampled
   * SEQ remain the receiver; no new motion is fabricated for a selector. */
  if (incoming && !incoming[0x2f6] && m->blend_frames == 10 &&
      (((state==0x500||state==0x600||state==0x700||state==0x1500)&&!incoming[0x2f7]) ||
       (state==0x800&&incoming[0x2f7]<=1) || (state==0x900&&incoming[0x2f7]<=2)) && m->bound &&
      m->complete && m->sequence_valid && !m->step_stage && !m->sequence_stage && !m->sequence_pending &&
      m->motion.frames && isfinite(m->sequence_time) && m->sequence_time >= 0 &&
      m->sequence_time < m->motion.frames && !memcmp(incoming + 0x41c, &m->sequence_time, 4)) {
    const unsigned chase = dep == 0x23a ? 0xb8 : 0x35dc;
    if (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, idle) ||
        gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, wait) ||
        (state == 0x1500 && (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, chase) ||
                             gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, walk))))
      return 1;
  }
  /* MD0 original21A654 attack C1 remains bound across Take19;
   * use its exact normal/Heat pair after state replacement as well. */
  if (dep == 0x23a && m->blend_frames == 10 && (!incoming || state == 0x1500) &&
      (!incoming || incoming[0x2f6] <= 1)) {
    static const unsigned rows[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac};
    for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++) {
      const unsigned row = rows[i];
      if (m->motion.offset == gh_r702_word(m->b.resource + row) &&
          (m->sequence_offset == gh_r702_word(m->b.resource + row + 4) ||
           m->sequence_offset == gh_r702_word(m->b.resource + row + 8)))
        return 1;
    }
  }
  /* The real235670 grab C1 survives a Take debit before reaction setup.
  * A paired capture (+53C) belongs to the separate player path. */
  if (m->blend_frames == 10 && (!incoming || state == 0x4b00) && (!incoming || incoming[0x2f6] <= 1) &&
      !m->b.model->root.bytes[0x53c]) {
    const unsigned row = dep == 0x23a ? 0x50c : 0x36c4;
    if (m->motion.offset == gh_r702_word(m->b.resource + row) &&
        (m->sequence_offset == gh_r702_word(m->b.resource + row + 4) ||
         m->sequence_offset == gh_r702_word(m->b.resource + row + 8)))
      return 1;
  }
  if (m->blend_frames == 10 && (!incoming || state == 0x900)) {
    const unsigned row = dep == 0x23a ? 0xcc : 0x35ec;
    if (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, row) ||
        gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, row + 8))
      return 1;
  }
  /*2705D8 publishes idle before the next C1. Only a completed,
   * non-looping recovery's exact final sample may retain these rows. */
  const int recovery_tail = incoming && !gh_r702_word(incoming + 0x2f4) && m->bound && m->complete &&
                            m->sequence_valid && m->motion.frames && !(m->motion.flags & 1u) &&
                            incoming[0x436] && !m->step_stage && !m->sequence_stage &&
                            !m->sequence_pending && m->sequence_time >= (float)(m->motion.frames - 1) &&
                            m->sequence_time < m->motion.frames &&
                            gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0);
  if (m->blend_frames == 10 && (!incoming || state == 0x6b00 || state == 0x6c00 || recovery_tail)) {
    if (dep != 0x23a) {
      if (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x36b8))
        return 1;
    } else
      for (unsigned i = 0; i < 6; i++) {
        if (incoming && state == 0x6b00 && i == 4)
          continue;
        if (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x3c4 + 8 * i))
          return 1;
      }
  }
  if (m->blend_frames == 10 && (!incoming || state == 0x100 || !state) &&
      gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, idle))
    return 1;
  if ((!incoming || state == 0x100 || !state) && !m->blend_frames &&
      gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, idle))
    return 1;
  if ((!incoming || state == 0x100 || !state || state == 0x500) && m->blend_frames == 10 &&
      gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, wait))
    return 1;
  /* The original chooser can publish idle before the next C1 replaces
   * the registered walking C0. Take still consumes that same live pair. */
  return (!incoming || state == 0x600 || state == 0x1300 ||
          (!state && dep == 0x23a && incoming && gh_r702_word(incoming + 0x2f4) == 0 &&
           gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))) &&
         m->blend_frames == 10 && gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, walk);
}
static inline int gh_r802_body_recoil_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                 uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r802_take19_binding(b) || start || blend != 3)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned hp = (unsigned)p[0x54a] | (unsigned)p[0x54b] << 8;
  return gh_r702_word(p + 0x564) == 0x23a && (gh_r702_word(p + 0x2f4) & 65535u) == 0x1101 &&
         p[0x2f6] <= 1 && !p[0x2f7] && p[0x17c3] <= 1 && flags == 2u * p[0x17c3] && hp &&
         gh_r702_word(p + 0x17b4) == 10 && gh_r702_word(p + 0x17ac) == hp + 10u &&
         (gh_r702_pair(b, mot, seq, 0x5f8) || gh_r702_pair(b, mot, seq, 0x600));
}
#endif

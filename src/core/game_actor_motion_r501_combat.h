#ifndef GH_R501_NATIVE_COMBAT_H
#define GH_R501_NATIVE_COMBAT_H
#include "game_actor_motion_r701_walk.h"
#include <math.h>
/* One registered EMS[1] resource/call certificate across native selectors. */
/* R506's actual four EM13 EMS rows retain their own DAT/MD source;
 * runtime217/213 and20E select distinct original recoil/death tables. */
static inline int gh_r506_native_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work->room != 0x506 || m != &e->initialize.model.model || e->b.work != b->work ||
      m->work != b->work || m->native_identity != m || !m->ready || !m->parts_ready ||
      m->root.bytes != e->object.view.bytes || m->root.size < 0x1978 ||
      m->root.original_vtable214 != 0x4479c8 || e->request.object_kind != 0x213 ||
      e->request.entry_number > 3 || e->request.flags != 0x440a0000u || e->request.dependency_flags ||
      e->resource.kind != 0x213 || !e->resource.file_extent_known || e->resource.file_extent != 4078464u ||
      e->resource.file_extent > e->resource.size || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || !gh_enemy_entry_model_has_registered_resource(m) ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  static const uint16_t deps[] = {0x217, 0x20e, 0x213, 0x213};
  static const uint8_t apps[] = {0, 0, 31, 0};
  const unsigned stamp = e->request.entry_number, dep = deps[stamp];
  const uint8_t *p = m->root.bytes;
  unsigned occurrence = 0;
  return e->request.dependency_kind == dep && e->request.appearance == apps[stamp] &&
         !gh_enemy_model_occurrence_002ddea0(0x213, dep, &occurrence) &&
         e->initialize.model.occurrence == occurrence && gh_r701_word(p + 0x214) == 0x4479c8 &&
         (gh_r701_word(p + 0x2fc) >> 16) == 0x213 && gh_r701_word(p + 0x564) == dep &&
         (p[0x640] | (unsigned)p[0x641] << 8) == stamp && p[0x1650] == apps[stamp] && p[0x1651] == stamp &&
         gh_r701_word(p + 0x1648) == dep && !gh_r701_word(p + 0x164c) &&
         (gh_r701_word(p + 0x1644) == e->request.flags ||
          gh_r701_word(p + 0x1644) == (e->request.flags & 0xefff7fffu)) &&
         m->part_count == (dep == 0x20e   ? 32u
                           : dep == 0x213 ? 29u
                                          : 30u);
}
/* R506 Take runs before Move. SetState(0) retains the completed C1 until
 * the next idle invocation replaces it; that is a real phase0 receiver. */
static inline int gh_r506_combat_pair(const gh_actor_motion *m,const uint8_t *incoming)
{
  if (!m || !gh_r506_native_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->b.model->motion_owner != m || m->start_frame_bits ||
      m->flags != 2u * m->b.model->root.bytes[0x17c3] || m->b.model->root.bytes[0x17c3] > 1 ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) || m->step_stage ||
      m->sequence_stage || m->sequence_pending || !m->motion.frames || !isfinite(m->sequence_time) ||
      m->sequence_time < 0 || m->sequence_time > m->motion.frames ||
      (incoming && memcmp(incoming + 0x41c, &m->sequence_time, 4)))
    return 0;
  const uint8_t *r = m->b.resource;
  const unsigned dep = gh_r701_word(m->b.model->root.bytes + 0x564);
  const unsigned state = incoming ? (gh_r701_word(incoming + 0x2f4) & 65535u) : 0;
  const int md2 = dep == 0x20e;
  const int handoff = incoming && state == 0 && !incoming[0x2f6] && !incoming[0x2f7];
  const int idle_wait =
      incoming && state == 0 && (incoming[0x2f6] == 2 || incoming[0x2f6] == 3) && !incoming[0x2f7];
  /* 439DC0 maps both 213 and 217 to 234E24. During the grab the
   * receiver still owns the 7CC call, including its rank-five SEQ. */
  if ((dep == 0x213 || dep == 0x217) && m->blend_frames == 10 && m->motion.offset == gh_r701_word(r + 0x7cc) &&
      (m->sequence_offset == gh_r701_word(r + 0x7d0) || m->sequence_offset == gh_r701_word(r + 0x7d4)) &&
      (!incoming || handoff ||
       ((state == 0x4b00 || state == 0x4e00) && !incoming[0x2f7] && incoming[0x2f6] <= 1)))
    return 1;
  if (incoming && ((incoming[0x2f6] != 1 && !handoff && !idle_wait) ||
                   incoming[0x2f7] > ((state == 0x800 || state == 0x900) ? 1u : 0u) ||
                   (state != 0 && state != 0x500 && state != 0x600 && state != 0x700 && state != 0x800 &&
                    state != 0x900 && state != 0x1500 && state != 0x6b00 && state != 0x6c00)))
    return 0;
  /* Original214298 left/right turn rows are the blend5 navigation arm. */
  if (m->blend_frames == 5) {
    const unsigned base = md2 ? 0x85c : 0x67c;
    return (!incoming || state == 0x800 || handoff) &&
           (gh_r701_walk_pair(&m->b, m->motion.offset, m->sequence_offset, base) ||
            gh_r701_walk_pair(&m->b, m->motion.offset, m->sequence_offset, base + 8));
  }
  if (m->blend_frames != 10)
    return 0;
  if (idle_wait)
    return gh_r701_walk_pair(&m->b, m->motion.offset, m->sequence_offset,
                             (md2 ? 0x828u : 0x648u) + (incoming[0x2f6] == 3 ? 8u : 0u));
  /* All six own-DAT navigation pairs, including the completed forward
  *840 retained by211C08 phase0. MD0/MD1 use648..674; MD2 uses828..854. */
  if (!incoming || state == 0 || state == 0x500 || state == 0x600 || state == 0x700 || state == 0x900) {
    static const unsigned rows0[] = {0x648, 0x650, 0x658, 0x660, 0x66c, 0x674};
    static const unsigned rows2[] = {0x828, 0x830, 0x838, 0x840, 0x84c, 0x854};
    const unsigned *rows = md2 ? rows2 : rows0;
    for (unsigned i = 0; i < 6; i++)
      if (gh_r701_walk_pair(&m->b, m->motion.offset, m->sequence_offset, rows[i]))
        return 1;
  }
  const unsigned attacks0[] = {0x2fd4, 0x2fe0, 0x3000}, attacks1[] = {0x2f60};
  const unsigned *rows = md2 ? attacks0 : attacks1;
  if (!incoming || state == 0x1500 || handoff)
    for (unsigned i = 0; i < (md2 ? 3u : 1u); i++) {
      unsigned row = rows[i];
      if (m->motion.offset == gh_r701_word(r + row) && (m->sequence_offset == gh_r701_word(r + row + 4) ||
                                                        m->sequence_offset == gh_r701_word(r + row + 8)))
        return 1;
    }
  if (!incoming || state == 0x6b00 || state == 0x6c00 || handoff) {
    unsigned row = md2 ? 0x2fbc : 0x2fa4;
  return gh_r701_walk_pair(&m->b,m->motion.offset,m->sequence_offset,row)||
         gh_r701_walk_pair(&m->b,m->motion.offset,m->sequence_offset,row+8)||
         (md2&&gh_r701_walk_pair(&m->b,m->motion.offset,m->sequence_offset,row+16));
  }
  return 0;
}


static inline int gh_r501_combat_pair(const gh_actor_motion *m, const uint8_t *incoming)
{
  if(m&&gh_r506_native_resource(&m->b))return gh_r506_combat_pair(m,incoming);
  if (!m || !gh_r501_em17_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->start_frame_bits || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const unsigned dep = m->b.model->enemy_entry->request.dependency_kind;
  const unsigned state = incoming ? (gh_r701_word(incoming + 0x2f4) & 65535u) : 0;
  if (incoming && incoming[0x2f7] > 2)
    return 0;
  /* 211C08 publishes idle phase2 while retaining648; phase3 samples
  * the original650 turn C1. Neither transition replaces the receiver
  * resource or changes Take19's interval/armor/cooldown requirements. */
  if (incoming && incoming[0x2f6] > 1) {
    if (state || incoming[0x2f6] > 3 || m->blend_frames != 10 ||
        (dep != 0x202 && dep != 0x203 && dep != 0x216) ||
        !gh_r701_walk_pair(&m->b, m->motion.offset, m->sequence_offset,
                           incoming[0x2f6] == 2 ? 0x648 : 0x650))
      return 0;
  }
  if (incoming && state != 0 && state != 0x500 && state != 0x600 && state != 0x700 && state != 0x800 &&
      state != 0x900 && state != 0x1500 && state != 0x4b00 && state != 0x6b00 && state != 0x6c00)
    return 0;
  if (m->blend_frames == 5)
    return (!incoming || state == 0x800) &&
           (gh_r701_walk_pair(&m->b, m->motion.offset, m->sequence_offset, 0x67c) ||
            gh_r701_walk_pair(&m->b, m->motion.offset, m->sequence_offset, 0x684));
  if (m->blend_frames != 10)
    return 0;
  const uint8_t *r = m->b.resource;
  size_t mot = m->motion.offset, seq = m->sequence_offset;
  if (!incoming || state == 0x1500) {
    const unsigned attacks[] = {0x69c, 0x6a4, 0x6b0, 0x6dc, 0x6f4};
    if (dep == 0x217) {
      if (mot == gh_r701_word(r + 0x2f60) &&
          (seq == gh_r701_word(r + 0x2f64) || seq == gh_r701_word(r + 0x2f68)))
        return 1;
    } else
      for (unsigned i = 0; i < 5; i++)
        if (mot == gh_r701_word(r + attacks[i]) &&
            (seq == gh_r701_word(r + attacks[i] + 4) || seq == gh_r701_word(r + attacks[i] + 8)))
          return 1;
  }
  if ((!incoming || state == 0x4b00) && mot == gh_r701_word(r + 0x7cc) &&
      (seq == gh_r701_word(r + 0x7d0) || seq == gh_r701_word(r + 0x7d4)))
    return 1;
  if (!incoming || state == 0x6b00 || state == 0x6c00) {
    if (dep == 0x217) {
      if (gh_r701_walk_pair(&m->b, mot, seq, 0x2fa4) || gh_r701_walk_pair(&m->b, mot, seq, 0x2fac))
        return 1;
    } else
      for (unsigned i = 0; i < DEFAULT_6C_COUNT; i++)
        if (gh_r701_walk_pair(&m->b, mot, seq, default_6c_rows[i]))
          return 1;
  }
  const unsigned nav[] = {0x648, 0x650, 0x658, 0x660, 0x66c, 0x674};
  if (incoming && (state == 0x1500 || state == 0x4b00) && incoming[0x2f6])
    return 0;
  for (unsigned i = 0; i < 6; i++)
    if (gh_r701_walk_pair(&m->b, mot, seq, nav[i]))
      return 1;
  return 0;
}
static inline int gh_r501_square_result(const gh_actor_motion *m)
{
  if (!gh_r501_combat_pair(m, NULL)&&!gh_r600_square_call(m))
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  return gh_r701_word(p + 0x2f4) == 2 && !p[0x54a] && !p[0x54b] && gh_r701_word(p + 0x17ac) > 0 &&
         gh_r701_word(p + 0x17ac) <= gh_r701_word(p + 0x17b4) &&
         (gh_r701_word(p + 0x17b4) == 3 || gh_r701_word(p + 0x17b4) == 4) &&
         gh_r701_word(p + 0x17a4) >= gh_r701_word(p + 0x17b4) &&
         gh_r701_word(p + 0x17a8) >= gh_r701_word(p + 0x17b4) && gh_r701_word(p + 0x54c) == 0x40400000u;
}
#endif

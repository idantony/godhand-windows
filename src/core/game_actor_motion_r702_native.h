#ifndef GH_GAME_ACTOR_MOTION_R702_NATIVE_H
#define GH_GAME_ACTOR_MOTION_R702_NATIVE_H
#include "game_actor_motion.h"
#include "game_enemy_placement_flags.h"
#include "game_enemy_entry.h"
#include "game_enemy_row2.h"
#include "game_enemy_home_rows.h"
#include <string.h>
static inline uint32_t gh_r702_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
#include "game_actor_motion_r701_native.h"
static inline int gh_r701_take19_owner(const gh_actor_motion_bindings *b)
{
  if (!gh_r701_em1d_binding(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const gh_enemy_request *r = &b->model->enemy_entry->request;
  if ((r->dependency_kind == 0x224 && r->entry_number != 2) ||
      (r->dependency_kind == 0x225 && r->entry_number != 4 && r->entry_number != 5))
    return 0;
  return p[0x17c3] <= 1 && !gh_r702_word(p + 0x6e4) && !gh_r702_word(p + 0x6e8) &&
         !gh_r702_word(p + 0x6ec) && !gh_r702_word(p + 0x6f0) && !gh_r702_word(p + 0x708);
}

/* One original EMS/EM1E identity, independent of current action. */
static inline int gh_r702_native_binding(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work != e->b.work || m->work != b->work || b->work->room != 0x702 ||
      e->request.object_kind != 0x21e || !gh_enemy_stage7_is_cem00_entry(&e->request, 0x702) ||
      m != &e->initialize.model.model || m->root.bytes != e->object.view.bytes || m->root.size < 0x1978 ||
      !gh_enemy_entry_model_has_registered_resource(m) || !e->resource.file_extent_known ||
      e->resource.file_extent != 5711488u || e->resource.file_extent > e->resource.size ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = m->root.bytes;
  unsigned txe = 0;
  uint32_t runtime = e->request.dependency_kind;
  gh_enemy_texture_exchange_selection_002082c0(runtime, e->request.dependency_flags, &txe, &runtime);
  return (gh_r702_word(p + 0x2fc) >> 16) == 0x21e && gh_r702_word(p + 0x564) == runtime &&
         gh_r702_word(p + 0x1648) == e->request.dependency_kind &&
         gh_r702_word(p + 0x164c) == e->request.dependency_flags &&
         gh_enemy_placement_flags_match(e->request.flags, gh_r702_word(p + 0x1644)) &&
         p[0x640] == e->request.entry_number && !p[0x641] && p[0x1650] == e->request.appearance &&
         p[0x1651] == e->request.entry_number;
}
/* R700 EMS3..6 are physical EM76 with the original EM24 dependency.
 * 23BE80/23CCE0 select exactly 18DC or18E4 from one MT low bit. */
static inline int gh_r700_em24_recovery_resource(const gh_actor_motion_bindings *b,int retiring)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work != e->b.work || m->work != b->work || b->work->room != 0x700 ||
      e->request.object_kind != 0x276 || e->request.dependency_kind != 0x224 ||
      e->request.dependency_flags || e->request.entry_number < 3 || e->request.entry_number > 6 ||
      e->request.appearance || e->request.flags || !gh_enemy_stage7_is_cem00_entry(&e->request, 0x700) ||
      m != &e->initialize.model.model || m->root.bytes != e->object.view.bytes || m->root.size < 0x1978 ||
      m->part_count != 30 ||
      !(gh_enemy_entry_model_has_registered_resource(m)||(retiring&&gh_enemy_entry_model_has_marked_resource(m))) ||
      !e->resource.file_extent_known || e->resource.file_extent != 5777856u ||
      e->resource.file_extent > e->resource.size || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_pools || b->borrowed_resource_handle ||
      b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = m->root.bytes;
  return (gh_r702_word(p + 0x2fc) >> 16) == 0x276 && gh_r702_word(p + 0x564) == 0x224 &&
         !gh_r702_word(p + 0x1644) && gh_r702_word(p + 0x1648) == 0x224 && !gh_r702_word(p + 0x164c) &&
         p[0x640] == e->request.entry_number && !p[0x641] && !p[0x1650] &&
         p[0x1651] == e->request.entry_number && !gh_r702_word(p + 0x6e4) && !gh_r702_word(p + 0x6e8) &&
         !gh_r702_word(p + 0x6ec) && !gh_r702_word(p + 0x6f0) && !gh_r702_word(p + 0x708);
}
/* New calls require publication; captured effects may retain the same
 * marked registry/model/resource until30F8B0 actually quiesces them. */
static inline int gh_r700_em24_recovery_binding(const gh_actor_motion_bindings *b)
{
  return gh_r700_em24_recovery_resource(b, 0);
}
#include "game_actor_motion_r700_em0d_resource.h"
/* The original EM0D dispatch is shared by EM1E MD4 and EM76 MD1.
 * Retain each physical resource's independent registered owner. */
static inline int gh_r702_md2_binding(const gh_actor_motion_bindings *b)
{
  if (gh_r700_em0d25_owner(b)) {
    const uint8_t *p = b->model->root.bytes;
    return !gh_r702_word(p + 0x6e4) && !gh_r702_word(p + 0x6e8) && !gh_r702_word(p + 0x6ec) &&
           !gh_r702_word(p + 0x6f0) && !gh_r702_word(p + 0x708);
  }
  if (!gh_r702_native_binding(b))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  return e->request.dependency_kind == 0x20d && !e->request.dependency_flags &&
         e->request.entry_number == 2 && e->request.appearance == 24 && e->request.flags == 0x54000000u &&
         e->initialize.model.occurrence == 4 && b->model->part_count == 32 && !gh_r702_word(p + 0x6e4) &&
         !gh_r702_word(p + 0x6e8) && !gh_r702_word(p + 0x6ec) && !gh_r702_word(p + 0x6f0) &&
         !gh_r702_word(p + 0x708);
}
static inline int gh_r702_em24_binding(const gh_actor_motion_bindings *b)
{
  if (!gh_r702_native_binding(b))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  return e->request.dependency_kind == 0x224 && !e->request.dependency_flags &&
         (e->request.entry_number == 5 || e->request.entry_number == 8) && !e->request.appearance &&
         e->request.flags == 0x54000000u && e->initialize.model.occurrence == 3 &&
         b->model->part_count == 30 && !gh_r702_word(p + 0x6e4) && !gh_r702_word(p + 0x6e8) &&
         !gh_r702_word(p + 0x6ec) && !gh_r702_word(p + 0x6f0) && !gh_r702_word(p + 0x708);
}
/* Shared original EM24 short catch:439E48/43A068 ->236190.
 *R701 retains its own registered EM1D MD3 and generation throughout. */
static inline int gh_stage7_em24_short_binding(const gh_actor_motion_bindings *b)
{
  if (gh_r702_em24_binding(b) || gh_r700_em24_recovery_binding(b))
    return 1;
  if (!gh_r701_em1d_binding(b))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  return e->request.dependency_kind == 0x224 && gh_r701_word(p + 0x564) == 0x224 &&
         e->initialize.model.occurrence == 3 && !gh_r701_word(p + 0x6e4) && !gh_r701_word(p + 0x6e8) &&
         !gh_r701_word(p + 0x6ec) && !gh_r701_word(p + 0x6f0) && !gh_r701_word(p + 0x700) &&
         !gh_r701_word(p + 0x704) && !gh_r701_word(p + 0x708);
}
static inline int gh_r702_plain_binding(const gh_actor_motion_bindings *b)
{
  if (!gh_r702_native_binding(b))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  return e->request.dependency_kind == 0x201 && !(e->request.flags & 1u) &&
         e->initialize.model.occurrence == 2 && b->model->part_count == 30 && !gh_r702_word(p + 0x6e4) &&
         !gh_r702_word(p + 0x6e8) && !gh_r702_word(p + 0x6ec) && !gh_r702_word(p + 0x6f0) &&
         !gh_r702_word(p + 0x708);
}
static inline int gh_r702_armed_binding(const gh_actor_motion_bindings *b)
{
  if (!gh_r702_native_binding(b))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  return e->request.dependency_kind == 0x201 && e->request.dependency_flags == 1 &&
         e->request.entry_number == 3 && !e->request.appearance && e->request.flags == 0x54000001u &&
         e->initialize.model.occurrence == 2 && gh_r702_word(p + 0x564) == 0x228 &&
         b->model->part_count == 30 && gh_enemy_entry_model_requests_weapon(b->model, 0x361) &&
         !gh_r702_word(p + 0x6ec) && !gh_r702_word(p + 0x6f0);
}
static inline int gh_r702_pair(const gh_actor_motion_bindings *b, size_t motion, size_t sequence,
                               unsigned row)
{
  return motion == gh_r702_word(b->resource + row) && sequence == gh_r702_word(b->resource + row + 4);
}
/*235DB8 retains each exact own hold C1 across its phase publication.
 *The three issuing calls use start0, flags0, release1, blend0/3/3. */
static inline int gh_r702_md2_bound_hold(const gh_actor_motion *m, unsigned phase)
{
  if (!m || (phase != 1 && phase != 3 && phase != 5) || !gh_r702_md2_binding(&m->b) || !m->bound ||
      !m->complete || !m->sequence_valid || m->start_frame_bits || m->flags ||
      m->blend_frames != (phase == 1 ? 0u : 3u) || m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0))
    return 0;
  return gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xc68u + 4u * (phase - 1u));
}
static inline int gh_r702_native_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                            size_t sequence, uint32_t start, unsigned blend, uint16_t flags)
{
  if (gh_r700_em24_recovery_binding(b) && !start && blend == 10) {
    const uint8_t *p = b->model->root.bytes;
    const unsigned state = gh_r702_word(p + 0x2f4) & 65535u;
    if ((state == 0x6b00u || state == 0x6c00u) && p[0x2f6] <= 1 && !p[0x2f7] &&
        p[0x17c3]<=1 && flags==2u*p[0x17c3])
      return gh_r702_pair(b, motion, sequence, 0x18dc) || gh_r702_pair(b, motion, sequence, 0x18e4);
  }
  /*235E18/236014/23606C issue EM1E's own MD4 hold pairs. */
  if (gh_r702_md2_binding(b) && !start && !flags) {
    const uint8_t *p = b->model->root.bytes;
    const unsigned phase = p[0x2f6];
    if ((gh_r702_word(p + 0x2f4) & 65535u) == 0x4c00u && phase <= 5 && !p[0x2f7] && !p[0x17c3])
      return blend == (phase < 2 ? 0u : 3u) &&
             gh_r702_pair(b, motion, sequence, 0xc68u + 8u * (phase / 2u));
  }
  /*214EAC's228 branch: variant-one rear evade uses original
   * EC/F0, zero start, blend3 and40|mirror. Other starts stay denied. */
  if ((gh_r702_armed_binding(b)||gh_r702_plain_binding(b)) && blend == 3 &&
      b->model->root.bytes[0x17c3] <= 1 &&
      flags == (0x40u | 2u * b->model->root.bytes[0x17c3])) {
    const uint8_t *p = b->model->root.bytes;
    if ((gh_r702_word(p + 0x2f4) & 0xffffu) == 0xa00 && p[0x2f6] <= 1 &&
        (gh_r702_armed_binding(b)?p[0x2f7]==1:p[0x2f7]<=1) &&
        start==(p[0x2f7]?0u:0x40a00000u))
      return gh_r702_pair(b, motion, sequence, 0xec);
  }
  /*236208:518/51C, no blend/mirror/start, originalT1=0/release1. */
  if (gh_stage7_em24_short_binding(b) && !start && !blend && !flags) {
    const uint8_t *raw = b->model->root.bytes;
    if ((gh_r702_word(raw + 0x2f4) & 65535u) == 0x4d00 && raw[0x2f6] <= 1 && !raw[0x2f7])
      return gh_r702_pair(b, motion, sequence, 0x518);
  }
  /*215124: EM24's own15A4 C1. Variant0 seeks to4; variant1
   *starts at0. Both use blend3,40|mirror and original release1. */
  if (gh_r702_em24_binding(b) || gh_r700_em24_recovery_binding(b)) {
    const uint8_t *p = b->model->root.bytes;
    if ((gh_r702_word(p + 0x2f4) & 0xffffu) == 0xa00 && p[0x2f6] <= 1 && p[0x2f7] <= 1 && p[0x17c3] <= 1 &&
        blend == 3 && flags == (0x40u | 2u * p[0x17c3]) && start == (p[0x2f7] ? 0u : 0x40800000u))
      return gh_r702_pair(b, motion, sequence, 0x15a4);
  }
  if ((!gh_r702_native_binding(b) && !gh_r702_md2_binding(b)) || start)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned state = gh_r702_word(p + 0x2f4) & 0xffffu, phase = p[0x2f6], variant = p[0x2f7];
  /*2150A0 leaves duration zero, selects86C/870 and uses40|mirror. */
  if (gh_r702_md2_binding(b) && state == 0xa00 && phase <= 1 && variant <= 1 && blend == 3 &&
      p[0x17c3] <= 1 && flags == (0x40u | 2u * p[0x17c3]))
    return gh_r702_pair(b, motion, sequence, 0x86c);
  if(gh_r702_em24_binding(b)&&state==0x4d00&&phase<=1&&!variant&&!blend&&!flags)
    return gh_r702_pair(b,motion,sequence,0x518);
  /*2363E8 binds each even phase, retaining its C1 for the odd phase. */
  if (gh_r702_plain_binding(b) && state == 0x4e00 && phase <= 7 && !variant && !flags) {
    const unsigned row = phase < 2 ? 0x7e8 : phase < 4 ? 0x7d8 : 0x7e0;
    if (blend != (phase < 4 ? 0u : 3u))
      return 0;
    return gh_r702_pair(b, motion, sequence, row) ||
           ((phase == 4 || phase == 5) && gh_r702_pair(b, motion, sequence, 0x7f0));
  }
  if (p[0x17c3] > 1 || flags != 2u * p[0x17c3])
    return 0;
  /*232A3C/232A78 selects8F0/8F4 (rank5:8F8), with raw start0,
   * blend10 and the same mirror bit as the normal21CD78 caller. */
  if (gh_r702_md2_binding(b) && state == 0x4500 && phase <= 1 && !variant && blend == 10)
    return motion == gh_r702_word(b->resource + 0x8f0) &&
           (sequence == gh_r702_word(b->resource + 0x8f4) || sequence == gh_r702_word(b->resource + 0x8f8));
  if (gh_r702_md2_binding(b) && state == 0x1500 && phase <= 1 && !variant && blend == 10) {
    /*437150[20D-202] ==437150[20A-202] ==21CD78. EM1E has the same eight tracks. */
    static const unsigned rows[] = {0x93c, 0x8d8, 0x918, 0x8cc, 0x924, 0x930, 0x8f0, 0x8e4};
    for (unsigned i = 0; i < 8; i++)
      if (motion == gh_r702_word(b->resource + rows[i]) &&
          (sequence == gh_r702_word(b->resource + rows[i] + 4) ||
           sequence == gh_r702_word(b->resource + rows[i] + 8)))
        return 1;
  }
  if (gh_r702_md2_binding(b)) {
    /*43AC7C/43AF0C map20D to23BC30/23C9F8, the real MD2 tables. */
    if ((state == 0x6b00 || state == 0x6c00) && phase <= 1 && !variant && blend == 10 && p[0x17c3] <= 1 &&
        flags == 2u * p[0x17c3])
      for (unsigned row = 0xb84; row < (state == 0x6c00 ? 0xbb4u : 0xbccu); row += 8)
        if (gh_r702_pair(b, motion, sequence, row))
          return 1;
    if (state == 0 && !variant && phase <= 3 && blend == 10)
      return gh_r702_pair(b, motion, sequence, 0x828) || gh_r702_pair(b, motion, sequence, 0x830);
    if (phase <= 1) {
      if (state == 0x800 && variant <= 1 && blend == 5)
        return gh_r702_pair(b, motion, sequence, 0x85c) || gh_r702_pair(b, motion, sequence, 0x864);
      if (blend == 10) {
        if (state == 0x500 && !variant)
          return gh_r702_pair(b, motion, sequence, 0x830);
        if (state == 0x600 && !variant)
          return gh_r702_pair(b, motion, sequence, 0x840);
        if (state == 0x700 && variant <= 1)
          return gh_r702_pair(b, motion, sequence, 0x838);
        if (state == 0x900 && variant <= 2)
          return gh_r702_pair(b, motion, sequence, 0x84c) || gh_r702_pair(b, motion, sequence, 0x854);
      }
    }
  }
  if (gh_r702_em24_binding(b) && state == 0x4b00 && phase <= 1 && !variant && blend == 10)
    return motion == gh_r702_word(b->resource + 0x50c) &&
           (sequence == gh_r702_word(b->resource + 0x510) || sequence == gh_r702_word(b->resource + 0x514));
  if (gh_r702_em24_binding(b) && (state == 0x6b00 || state == 0x6c00) && phase <= 1 && !variant &&
      blend == 10)
    return gh_r702_pair(b, motion, sequence, 0x18dc) || gh_r702_pair(b, motion, sequence, 0x18e4);
  if (gh_r702_em24_binding(b) && state == 0x900 && phase <= 1 && variant <= 2 && blend == 10)
    return gh_r702_pair(b, motion, sequence, 0x1584) || gh_r702_pair(b, motion, sequence, 0x158c);
  if (gh_r702_em24_binding(b) && state == 0x1500 && phase <= 1 && variant <= 1 && blend == 10) {
    const unsigned rows[] = {0x1610, 0x18c4, 0x18d0};
    for (unsigned i = 0; i < 3; i++)
      if ((variant ? (i == 2) : (i < 2)) && motion == gh_r702_word(b->resource + rows[i]) &&
          (sequence == gh_r702_word(b->resource + rows[i] + 4) ||
           sequence == gh_r702_word(b->resource + rows[i] + 8)))
        return 1;
  }
  /*213198..213310 selects each dependency's own unarmed4352E0 row. */
  if (state == 0x500 && phase <= 1 && !variant && blend == 10 &&
      !(b->model->enemy_entry->request.flags & 1u) && !gh_r702_word(p + 0x6ec) && !gh_r702_word(p + 0x6f0))
    return gh_r702_pair(b, motion, sequence, gh_enemy_home_row(gh_r702_word(p + 0x564), 1, 0, 0));
  /*201 underflows21A628;4371E8 aliases228 to the same21A654 arm. */
  if (gh_r702_plain_binding(b) && state == 0x1500 && phase <= 1 && !variant && blend == 10) {
    const unsigned rows[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac, 0x21c, 0x22c, 0x1fc};
    for (unsigned i = 0; i < 9; i++)
      if (motion == gh_r702_word(b->resource + rows[i]) &&
          (sequence == gh_r702_word(b->resource + rows[i] + 4) ||
           sequence == gh_r702_word(b->resource + rows[i] + 8)))
        return 1;
  }
  /* 21FF40/221718: plain201 uses the native MD0 combo, release1. */
  if (gh_r702_plain_binding(b) && state == 0x1600 && phase <= 1 && !variant && blend == 10)
    return motion == gh_r702_word(b->resource + 0x138) &&
           (sequence == gh_r702_word(b->resource + 0x13c) || sequence == gh_r702_word(b->resource + 0x140));
  if (gh_r702_armed_binding(b)) {
    /*23D0F4: default draw precedes the real +6EC weapon override. */
    if((state==0x6b00||state==0x6c00)&&phase<=1&&!variant&&blend==10)
      return gh_r702_pair(b,motion,sequence,0x3e4);
    /*221E94 OM361 combo: phases2/3,4/5,6/7 retain5/2/2 blends. */
    if (state == 0x1600 && !variant) {
      if ((phase == 2 || phase == 3) && blend == 5)
        return motion == gh_r702_word(b->resource + 0x4c0) &&
               (sequence == gh_r702_word(b->resource + 0x4c4) ||
                sequence == gh_r702_word(b->resource + 0x4c8));
      if ((phase == 4 || phase == 5) && blend == 2)
        return gh_r702_pair(b, motion, sequence, 0x4cc);
      if ((phase == 6 || phase == 7) && blend == 2)
        return gh_r702_pair(b, motion, sequence, 0x4e0);
    }

    if (state == 0 && !variant && phase <= 3 && blend == 10)
      return gh_r702_pair(b, motion, sequence, 0x44c) || gh_r702_pair(b, motion, sequence, 0x454);
    if (phase > 1)
      return 0;
    if (state == 0x800 && variant <= 1 && blend == 5)
      return gh_r702_pair(b, motion, sequence, 0xdc) || gh_r702_pair(b, motion, sequence, 0xe4);
    if (blend != 10)
      return 0;
    if (state == 0x500 && !variant)
      return gh_r702_pair(b, motion, sequence, 0x454);
    if (state == 0x600 && !variant)
      return gh_r702_pair(b, motion, sequence, 0x4b8);
    if (state == 0x700 && variant <= 1)
      return gh_r702_pair(b, motion, sequence, 0x45c);
    if (state == 0x900 && variant <= 2)
      return gh_r702_pair(b, motion, sequence, 0x464) || gh_r702_pair(b, motion, sequence, 0x46c);
  }
  const unsigned dep = gh_r702_word(p + 0x564);
  if ((dep == 0x225 || dep == 0x24d) && state == 0x900 && phase <= 1 && variant <= 2 && blend == 10 &&
      !gh_r702_word(p + 0x6ec) && !gh_r702_word(p + 0x6f0)) {
    const unsigned mirror = p[0x17c3] != 0;
    return ((variant == 0 || variant == 2) &&
            gh_r702_pair(b, motion, sequence, gh_enemy_sidestep_row(dep, mirror, 0))) ||
           ((variant == 1 || variant == 2) &&
            gh_r702_pair(b, motion, sequence, gh_enemy_sidestep_row(dep, !mirror, 0)));
  }
  return 0;
}
#endif

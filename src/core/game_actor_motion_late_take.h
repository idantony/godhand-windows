#ifndef GH_GAME_ACTOR_MOTION_LATE_TAKE_H
#define GH_GAME_ACTOR_MOTION_LATE_TAKE_H
#include "game_enemy_late_boss.h"
#include "game_enemy_actor.h"
#include "game_actor_sequence.h"
#include "game_actor_motion_r806_melee.h"
#include "game_actor_motion_r806_combo16.h"
#include "game_actor_motion_r801_a29.h"
#include "game_actor_motion_r801_a45.h"
#include <math.h>
#include <string.h>
static inline uint32_t gh_late_take_word(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}
static inline uint16_t gh_late_take_half(const uint8_t*p){uint16_t n;memcpy(&n,p,2);return n;}
static inline const gh_late_boss*gh_late_take_profile(const gh_actor_model*m)
{
 if(!m||m->native_identity!=m||!m->enemy_entry||!m->work||!gh_enemy_entry_model_has_registered_resource(m))return NULL;
 const gh_enemy_entry*e=m->enemy_entry;const uint8_t*p=m->root.bytes;
 const gh_late_boss*b=gh_late_boss_placement(&e->request,m->work->room);
 const int em56=b&&b->kind==0x256&&b->dependency==0x256&&m->work->room==0x806;
 const int em6a=b&&b->kind==0x26a&&b->dependency==0x26a&&m->work->room==0x801;
 const int em76=b&&b->kind==0x276&&b->dependency==0x276&&m->work->room==0x700&&e->resource.file_extent==5777856;
 if(!b||(!em76&&!em6a&&!em56&&((b->kind!=0x260&&b->kind!=0x264)||(b->dependency!=0x260&&b->dependency!=0x250&&b->dependency!=0x264)))||
  m!=&e->initialize.model.model||m->root.bytes!=e->object.view.bytes||m->root.size<0x1944||
  e->initialize.model.occurrence!=(b->dependency==0x250)||m->work!=e->b.work||m->pools!=e->b.pools||
  gh_late_take_word(p+0x214)!=0x4479c8||e->object.view.original_vtable214!=0x4479c8||gh_late_take_half(p+0x2fe)!=b->kind||
  gh_late_take_word(p+0x564)!=b->dependency||gh_late_take_word(p+0x1644)!=b->flags||
  gh_late_take_word(p+0x1648)!=b->dependency||gh_late_take_word(p+0x164c)||
  gh_late_take_half(p+0x640)!=b->stamp||p[0x1650]!=b->appearance||p[0x1651]!=b->stamp||
  gh_late_take_word(p+0x118)!=b->scale||p[0x17c3]||memcmp(p+0x17b8,b->selectors,6)||
  gh_late_take_word(p+0x6ec)||gh_late_take_word(p+0x6f0))return NULL;
 return b;
}
/* One extracted original native276 call catalogue: motion/SEQ adjacency,
 * normal/heat alternatives and the actual blend/flags belong together.
 * Callers retain their typed owner, action and receipt requirements. */
static inline unsigned gh_r700_native_authored_call_row(const uint8_t *r, size_t bytes, size_t motion,
                                                        size_t sequence, unsigned blend, unsigned flags)
{
  if (!r || bytes < 0x2428)
    return 0;
  static const struct {
    uint16_t row;
    uint8_t blend, flags, delta;
  } calls[] = {{0x5f0, 3, 0, 1}, {0x2274, 0, 0, 1},    {0x2274, 10, 0, 1},   {0x227c, 10, 0, 1}, {0x2284, 10, 0, 1},
               {0x228c, 10, 0, 1},   {0x2294, 10, 0, 1},   {0x229c, 10, 0, 1}, {0x22a4, 5, 0, 1},
               {0x22ac, 5, 0, 1},    {0x22b4, 3, 0x40, 1}, {0x22bc, 10, 0, 3}, {0x22c8, 10, 0, 3},
               {0x22d4, 10, 0, 3},   {0x2310, 10, 0, 1},   {0x2318, 10, 0, 3}, {0x22ec, 10, 0, 3},
               {0x2304, 10, 0, 1}, {0x2324, 10, 0, 3},   {0x22ec, 3, 0, 3},    {0x2324, 3, 0, 3},  {0x2364, 2, 0, 1},
               {0x236c, 2, 0x40, 1}, {0x22e0, 3, 0, 3}, {0x22e0, 3, 2, 3}, {0x2330, 3, 0, 3},    {0x233c, 3, 0, 3},  {0x2348, 3, 0, 3},
               {0x2388, 0, 0, 1},    {0x23d8, 3, 0, 1},    {0x23e0, 0, 0, 1},  {0x23e8, 10, 0, 1},
               {0x2400, 10, 0, 3},   {0x2414, 10, 0, 3},   {0x240c, 0, 0, 1},  {0x2420, 0, 0, 1}};
  for (unsigned i = 0; i < sizeof(calls) / sizeof(*calls); i++) {
    if (motion != gh_late_take_word(r + calls[i].row) || blend != calls[i].blend || flags != calls[i].flags)
      continue;
    for (unsigned hot = 0; hot < 2; hot++)
      if ((calls[i].delta & (1u << hot)) && sequence == gh_late_take_word(r + calls[i].row + 4 + 4 * hot))
        return calls[i].row;
  }
  return 0;
}
/* The same original native276 C1 receipt serves movement handoff
 *and real Take. It describes the old issued call independently of a
 *newly published action, never synthesizes an idle pose or renews an epoch. */
static inline unsigned gh_r700_native_own_call_row(const gh_actor_motion *m)
{
  const gh_actor_model *model = m ? m->b.model : NULL;
  const gh_late_boss *profile = gh_late_take_profile(model);
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!profile || profile->dependency != 0x276 || !e || model->motion_owner != m ||
      m->b.work != model->work || m->b.resource != e->resource.bytes ||
      m->b.resource_bytes != e->resource.file_extent || m->b.borrowed_resource_owner ||
      m->b.borrowed_resource_entry || m->b.borrowed_resource_pools || m->b.borrowed_resource_handle ||
      m->b.borrowed_resource_snapshot_known || !m->bound || !m->complete || !m->sequence_valid ||
      m->start_frame_bits)
    return 0;
  const unsigned row = gh_r700_native_authored_call_row(e->resource.bytes,e->resource.file_extent,
      m->motion.offset,m->sequence_offset,m->blend_frames,m->flags);
  /* 2193B4 clears t1. 2A85B0 falls through to 2A84A8 and releases
   * the previous sequence, as in the pursuit call using the same pair. */
  if (!row || !gh_actor_motion_matches_enemy_call(e,m,m->flags,1,0))
    return 0;
  return row;
}
/* 20A4CC doubles the debit, not the attacker's Give packet.
 * Check the live mask once at lethal entry. The 2374 death sequence
 * replaces it, leaving only the actual debit for later Move tails. */
static inline unsigned gh_r700_native_square_base(unsigned power)
{
  return power == 3 || power == 6 ? 3u : power == 10 || power == 20 ? 10u : 0;
}

static inline int gh_r700_native_square_power(unsigned power, unsigned mask)
{
  const unsigned base = gh_r700_native_square_base(power);
  return base && power == base * (1u + !!(mask & 0x100u));
}

/* After24DA80 replaces C1, its zero-interval2364/236C pair still
 *owns the actual10/20-point Take19 debit, not a current SEQ100 bit. */
static inline int gh_r700_native19_paid(const uint8_t *p)
{
  const unsigned hp = gh_late_take_half(p + 0x54a), before = gh_late_take_word(p + 0x17ac);
  const unsigned power = gh_late_take_word(p + 0x17b4);
  return hp && hp < 0x8000u && (power == 10 || power == 20) && before == hp + power &&
         before <= gh_late_take_half(p + 0x548);
}
/* 442670[276-205] selects2581FC (5F0);442860[276-202]
 * selects2589DC (2274). These are the actually issued own MD0 calls. */
static inline unsigned gh_r700_native_stun_row(const gh_actor_motion *m)
{
  if (!m || !m->b.model || !gh_r700_native19_paid(m->b.model->root.bytes))
    return 0;
  const unsigned row = gh_r700_native_own_call_row(m);
  return row == 0x5f0 || (row == 0x2274 && m->blend_frames == 10) ? row : 0;
}
/* Both wait selectors use the EM60 23BFB0 quartet or the EM64
 * 23C018 fixed pair, or the EM6A landing and wait clips. Validate the live clip and sequence together. */
/* Original439DC0[276-202] ->2352A0. Both clips belong to EM76 MD0;
 * all resource/model/placement checks come from the genuine late-boss owner. */
static inline int gh_r700_native_grab_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                                 size_t sequence, uint32_t start, unsigned blend,
                                                 unsigned flags)
{
  const gh_late_boss *profile = b ? gh_late_take_profile(b->model) : NULL;
  if (profile && profile->dependency == 0x276 && b->resource && b->resource_bytes == 5777856 && !start &&
      gh_late_take_half(b->model->root.bytes + 0x2f4) == 0xf01) {
    const uint8_t *p = b->model->root.bytes;
    const unsigned row = p[0x2f6] == 8 ? 0x2274u : 0x5f0u;
    return (p[0x2f6] == 0 || p[0x2f6] == 8) && !p[0x2f7] && gh_r700_native19_paid(p) &&
           flags == 2u * p[0x17c3] && blend == (p[0x2f6] == 8 ? 10u : 3u) &&
           motion == gh_late_take_word(b->resource + row) &&
           sequence == gh_late_take_word(b->resource + row + 4);
  }
  if (profile && profile->dependency == 0x276 && b->resource && b->resource_bytes == 5777856 && !start &&
      blend == 2 && flags == 0x40) {
    const uint8_t *p = b->model->root.bytes;
    return (gh_late_take_word(p + 0x2f4) == 0x20101u || gh_late_take_word(p + 0x2f4) == 0x30101u) &&
           gh_r700_native19_paid(p) &&
           motion == gh_late_take_word(b->resource + 0x236c) &&
           sequence == gh_late_take_word(b->resource + 0x2370);
  }
  if (profile && profile->dependency == 0x276 && b->resource && b->resource_bytes == 5777856 && !start &&
      blend == 3 && gh_late_take_half(b->model->root.bytes + 0x2f4) == 0x3a00) {
    const uint8_t *a = b->model->root.bytes;
    return a[0x2f6] <= 1 && a[0x2f7] <= 1 && a[0x17c3] <= 1 && flags == 2u * a[0x17c3] &&
           gh_late_take_half(a + 0x54a) &&
           gh_r700_native_authored_call_row(b->resource, b->resource_bytes, motion, sequence, blend,
                                            flags) == 0x22e0;
  }
 if(!profile||profile->dependency!=0x276||start||(blend!=10&&blend!=0&&blend!=3&&blend!=5)||flags|| !b->resource ||
      b->resource_bytes != 5777856)
    return 0;
  const uint8_t *p = b->model->root.bytes, *r = b->resource;
 const unsigned state=gh_late_take_word(p+0x2f4)&0xffffu;
 if (state == 0x800 && p[0x2f6] <= 1 && p[0x2f7] <= 1 && blend == 5 && gh_late_take_half(p + 0x54a)) {
   const unsigned row=gh_r700_native_authored_call_row(r,b->resource_bytes,motion,sequence,blend,flags);
   return row==0x22a4||row==0x22ac;
 }
 /*214B74 uses the ordinary2294/229C pairs. Preserve the authored
  *direction (or the single optional variant2 draw) and complete C1 ABI. */
 if (state == 0x900 && p[0x2f6] <= 1 && p[0x2f7] <= 2 && blend == 10 && gh_late_take_half(p + 0x54a)) {
   const unsigned row =
       gh_r700_native_authored_call_row(r, b->resource_bytes, motion, sequence, blend, flags);
   return (row == 0x2294 || row == 0x229c) && (p[0x2f7] == 2 || row == 0x2294 + 8u * p[0x2f7]);
 }
 if (blend == 5)
   return 0;
 if (state == 0x1600 && p[0x2f6] <= 1 && !p[0x2f7] && blend == 10 && gh_late_take_half(p + 0x54a)) {
   const unsigned row =
       gh_r700_native_authored_call_row(r, b->resource_bytes, motion, sequence, blend, flags);
   return row == ((gh_late_take_word(p + 0x16d4) & 0x80u) ? 0x22ecu : 0x2304u);
 }
 if (state == 0x1700 && p[0x2f6] <= 1 && !p[0x2f7] && blend == 3 && gh_late_take_half(p + 0x54a)) {
   const unsigned row=gh_r700_native_authored_call_row(r,b->resource_bytes,motion,sequence,blend,flags);
   return row==0x22ec||row==0x2324;
 }
 if (blend == 3)
   return 0;
 if (state == 0x1500 && p[0x2f6] <= 1 && !p[0x2f7] && blend == 10 && gh_late_take_half(p + 0x54a)) {
   const unsigned row=gh_r700_native_authored_call_row(r,b->resource_bytes,motion,sequence,blend,flags);
   return row==0x22bc||row==0x22c8||row==0x22d4||row==0x2310||
          row==0x2318||row==0x22ec||row==0x2324;
 }
 if((state!=0x4b00&&state!=0x14b00&&state!=0x5300) || p[0x2f7] || p[0x17c3] ||
      !gh_late_take_half(p + 0x54a) || gh_late_take_word(p + 0x6ec) || gh_late_take_word(p + 0x6f0))
    return 0;
 if (!blend) {
   if (state != 0x5300)
     return 0;
   return (motion == gh_late_take_word(r + 0x240c) && sequence == gh_late_take_word(r + 0x2410)) ||
          (motion == gh_late_take_word(r + 0x2420) && sequence == gh_late_take_word(r + 0x2424));
 }
 for (unsigned row = 0x2400; row <= 0x2414; row += 0x14) {
   if (motion == gh_late_take_word(r + row) &&
       (sequence == gh_late_take_word(r + row + 4) || sequence == gh_late_take_word(r + row + 8)))
     return 1;
 }
 return 0;
}
static inline int gh_r700_hold53_lender(const gh_enemy_entry *e, const gh_boot_work *work)
{
  const gh_late_boss *p = e ? gh_late_take_profile(&e->initialize.model.model) : NULL;
  return p && p->dependency == 0x276 && e->b.work == work && work && work->room == 0x700 && e->published;
}
static inline unsigned gh_r700_player10_row(unsigned phase)
{
  return phase == 0 ? 0x2428 : phase == 2 ? 0x2430 : 0;
}
static inline int gh_r700_player10_parameters(const gh_actor_motion_bindings *b, size_t motion, size_t seq,
                                              uint32_t start, unsigned blend, unsigned flags)
{
  if (!b || !b->model || !b->model->root.bytes || b->model->root.size <= 0x2f7 ||
      !b->borrowed_resource_entry || !b->borrowed_resource_pools || !b->borrowed_resource_handle)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const gh_enemy_entry *e = b->borrowed_resource_entry;
  const unsigned row = gh_r700_player10_row(p[0x2f6]);
  void *registered = NULL;
  return row && p[0x2f4] == 1 && p[0x2f5] == 0x10 && !p[0x2f7] && gh_r700_hold53_lender(e, b->work) &&
         !gh_room_object_lookup(b->borrowed_resource_pools, b->borrowed_resource_handle,
                                GH_ROOM_OBJECT_ENEMY, e, &registered) &&
         registered == &e->object && e->handle == b->borrowed_resource_handle &&
         e->b.pools == b->borrowed_resource_pools &&
         b->borrowed_resource_owner == &e->initialize.model.model && b->resource == e->resource.bytes &&
         b->resource_bytes == e->resource.size && !start && !blend && !flags &&
         motion == gh_late_take_word(b->resource + row) && seq == gh_late_take_word(b->resource + row + 4);
}
static inline unsigned gh_late_wait_pair(const gh_actor_motion *m,unsigned dep)
{
 const uint8_t *r=m->b.resource;
 if(!r||(dep!=0x260&&dep!=0x264&&dep!=0x26a))return 0;
 const unsigned first=dep==0x26a?0x3d54:dep==0x264?0x33b8:0x31c4;
 const unsigned end=dep==0x26a?0x3d64:dep==0x264?0x33c0:0x31e4;
 if(m->b.resource_bytes<end)return 0;
 for(unsigned i=first;i<end;i+=8)
  if(m->motion.offset==gh_late_take_word(r+i)&&m->sequence_offset==gh_late_take_word(r+i+4))return i;
 return 0;
}
/* The unchanged own C1 remains the impact/death producer after Take writes0200. */
/* 26EE40 commits the attack or grab on the last idle update. Until
 * Move issues the new clip, a contact still belongs to the 25AC pair. */
/* Original2131C8/2137C4 own EM56's slow and near walk C1s.
 *The common Take verifier below still authenticates the complete released
 *invocation and exact SEQ sample, independently of the new AI selector. */
static inline unsigned gh_em56_square_walk_row(const gh_actor_motion *m)
{
  const gh_late_boss *b = m ? gh_late_take_profile(m->b.model) : NULL;
  if (!b || b->dependency != 0x256 || m->b.resource_bytes < 0x25fc)
    return 0;
  static const unsigned rows[] = {0x25ac, 0x25dc, 0x25e4, 0x25ec, 0x25f4};
  for (unsigned i = 0; i < sizeof(rows)/sizeof(rows[0]); i++)
    if (m->motion.offset == gh_late_take_word(m->b.resource + rows[i]) &&
        m->sequence_offset == gh_late_take_word(m->b.resource + rows[i] + 4))
      return rows[i];
  return 0;
}
static inline int gh_em56_square_state(uint32_t state, int melee_clip)
{
  if (melee_clip)
    return state == 0x11500u;
  return state == 0x10000u || state == 0x1500u || state == 0x1600u || state == 0x4b00u;
}
/* Original EM56 first-phase6B owns2AFC/2B00, not the phase2
 *25AC idle.4000/40 are authored intervals, not20A178 Take inhibition.
 *Keep the completed source C1 usable after the reaction changes state. */
static inline int gh_em56_first_wait_square_call(const gh_actor_motion *m)
{
  const gh_late_boss *b = m ? gh_late_take_profile(m->b.model) : NULL;
  if (!b || b->dependency != 0x256 || m->b.resource_bytes < 0x2b04 || !m->bound || !m->complete ||
      !m->sequence_valid || m->step_stage || m->sequence_stage || m->sequence_pending ||
      m->start_frame_bits || m->blend_frames != 10 || m->flags ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0))
    return 0;
  const uint8_t *p = m->b.model->root.bytes, *r = m->b.resource;
  /* Both 6B and 6C issue this pair. A completed reaction can leave
   * 08000000 set before the second form is activated. */
  if ((gh_late_take_word(p + 0x16d4) & ~0x08000000u) != 0x1000u ||
      m->motion.offset != gh_late_take_word(r + 0x2afc) ||
      m->sequence_offset != gh_late_take_word(r + 0x2b00) || !isfinite(m->sequence_time) ||
      m->sequence_time < 0 || m->sequence_time >= m->motion.frames || !isfinite(m->sequence_window) ||
      m->sequence_window < 0 ||
      gh_late_take_word(p + 0x41c) != gh_late_take_word((const uint8_t *)&m->sequence_time))
    return 0;
  const size_t n = m->b.resource_bytes, seq = m->sequence_offset;
  if (seq > n || n - seq < 32 || memcmp(r + seq, "SEQ\0", 4) || r[seq + 0x1c] != 1)
    return 0;
  const unsigned off = gh_late_take_half(r + seq + 0x10), count = gh_late_take_half(r + seq + 0x12);
  static const uint8_t intervals[16] = {0x11, 0, 0x12, 0, 1, 0, 0, 0, 0x1b, 0, 0x3e, 0, 0x40, 0x40, 0, 0};
  return count == 2 && off >= 32 && off <= n - seq && sizeof(intervals) <= n - seq - off &&
         !memcmp(r + seq + off, intervals, sizeof(intervals)) &&
         gh_actor_sequence_interval_mask(r + seq + off, count, m->sequence_time, m->sequence_window) ==
             gh_late_take_half(p + 0x3ac);
}
/* Original24AE50 phase2 binds either3D44 or3D4C before phase3.
 *20EF08 retains this own C1 on Take. The long row's sole authored
 *mask1(39..40) is not Give07 immunity: authenticate its exact sample. */
static inline int gh_em6a_a9_follow_square_call(const gh_actor_motion *m)
{
  const unsigned row = gh_r801_a29_row(m);
  if ((row != 0x3d44 && row != 0x3d4c) || m->step_stage || m->sequence_stage || m->sequence_pending ||
      !isfinite(m->sequence_time) || m->sequence_time < 0 || m->sequence_time >= m->motion.frames ||
      !isfinite(m->sequence_window) || m->sequence_window < 0)
    return 0;
  const size_t seq = m->sequence_offset, n = m->b.resource_bytes;
  const uint8_t *r = m->b.resource;
  if (seq > n || n - seq < 32 || memcmp(r + seq, "SEQ\0", 4) || r[seq + 0x1c] != 1)
    return 0;
  const unsigned off = gh_late_take_half(r + seq + 0x10), count = gh_late_take_half(r + seq + 0x12);
  if (off < 32 || off > n - seq || count > (n - seq - off) / 8 || count != (row == 0x3d44 ? 1u : 0u))
    return 0;
  static const uint8_t interval[8] = {39, 0, 40, 0, 1, 0, 0, 0};
  if (count && memcmp(r + seq + off, interval, sizeof(interval)))
    return 0;
  const unsigned mask =
      gh_actor_sequence_interval_mask(r + seq + off, count, m->sequence_time, m->sequence_window);
  return !(mask & ~1u) && mask == gh_late_take_half(m->b.model->root.bytes + 0x3ac);
}
/* Original 21FD50 issues three consecutive EM56 attack pairs. The
 * motion can survive the action change at 20BD6C. Check the same
 * issued pair and live interval both before and after the debit. */
static inline unsigned gh_em56_attack_take_row(const gh_actor_motion *m)
{
  const gh_late_boss *b = m ? gh_late_take_profile(m->b.model) : NULL;
  if (!b || b->dependency != 0x256 || !gh_r406_ranged_binding(&m->b) || m->b.resource_bytes < 0x2c6c ||
      m->step_stage || m->sequence_stage || m->sequence_pending ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0) ||
      !isfinite(m->sequence_time) || m->sequence_time < 0 || m->sequence_time >= m->motion.frames ||
      !isfinite(m->sequence_window) || m->sequence_window < 0)
    return 0;
  const uint8_t *p = m->b.model->root.bytes, *r = m->b.resource;
  if (gh_late_take_word(p + 0x41c) != gh_late_take_word((const uint8_t *)&m->sequence_time))
    return 0;
  const size_t seq = m->sequence_offset, n = m->b.resource_bytes;
  unsigned row = 0;
  if (m->blend_frames == 3)
    row = gh_r806_combo16_row(&m->b, m->motion.offset, seq);
  else if (m->blend_frames == 5 && m->motion.frames == 11) {
    /* Both signs of the short 214298 turn have empty interval lists. */
    for (unsigned a = 0x259c; a <= 0x25a4; a += 8)
      if (m->motion.offset == gh_late_take_word(r + a) && seq == gh_late_take_word(r + a + 4))
        row = a;
  } else if (m->blend_frames == 10) {
    if (m->motion.offset == gh_late_take_word(r + 0x2bd8) && seq == gh_late_take_word(r + 0x2bdc))
      row = 0x2bd8;
    /* 21EEEC selects the sequence column from the current form.
   * The attack remains interruptible before the form change. */
    const unsigned delta = (gh_late_take_word(p + 0x16d4) & 0x04000000u) ? 8 : 4;
    for (unsigned i = 0; i < GH_EM56_MELEE_COUNT; i++) {
      const unsigned a = gh_em56_melee_rows[i];
      if (m->motion.offset == gh_late_take_word(r + a) && seq == gh_late_take_word(r + a + delta))
        row = a;
    }
    for (unsigned i = 6; i <= 9; i++) {
      const unsigned a = (unsigned)gh_r406_ranged_row(i);
      if (a && m->motion.offset == gh_late_take_word(r + a) && seq == gh_late_take_word(r + a + 4))
        row = a;
    }
  }
  if (!row || seq > n || n - seq < 32 || memcmp(r + seq, "SEQ\0", 4) || r[seq + 0x1c] != 1)
    return 0;
  const unsigned off = gh_late_take_half(r + seq + 0x10), count = gh_late_take_half(r + seq + 0x12);
  if (off < 32 || off > n - seq || count > (n - seq - off) / 8)
    return 0;
  if (m->blend_frames == 5)
    return !count && !gh_late_take_half(p + 0x3ac) ? row : 0;
  if (!count)
    return 0;
  const unsigned mask =
      gh_actor_sequence_interval_mask(r + seq + off, count, m->sequence_time, m->sequence_window);
  const unsigned allowed = m->blend_frames == 3 ? 0xcd3u
                           : row == 0x2bd8      ? 0xc981u
                           : row >= 0x2a8c      ? 0xdd7u
                                                : 0x4011u;
  const unsigned stored = gh_late_take_half(p + 0x3ac);
  /* 20A340 removes only the critical bit while the prior cooldown is live. */
  return !(mask & ~allowed) && (mask == stored || ((mask & 0x100u) && gh_late_take_half(p + 0x17ca) &&
                                                   (mask & ~0x100u) == stored))
             ? row
             : 0;
}
static inline int gh_em56_attack_take_active(const gh_actor_motion *m)
{
  const unsigned row = gh_em56_attack_take_row(m);
  if (!row)
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  const unsigned state = gh_late_take_word(p + 0x2f4), status = gh_late_take_word(p + 0x16d4);
  if (!(status & 0x1000u))
    return 0;
  if (m->blend_frames == 5)
    return (status & 1u) && p[0x2f6] == 1 &&
           gh_r806_turn_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                   m->blend_frames, m->flags);
  /* 2705D8 can select idle before its next C1 is bound. The last
  * 4B sample still owns the published Take across this boundary. */
  if (row == 0x2bd8) {
    if (state == 0x14b00u)
      return !p[0x436];
    const float last = (float)(m->motion.frames - 1u);
    return !state && m->motion.frames == 32 && p[0x436] == 1 &&
           gh_late_take_word(p + 0x430) == gh_late_take_word((const uint8_t *)&last) &&
           m->sequence_time <= last && m->sequence_time > last - m->step_dt &&
           !gh_late_take_half(p + 0x3ac);
  }
  if (m->blend_frames == 10 && row >= 0x2a8c)
    return state == 0x11500u && gh_r806_melee_parameters(&m->b, m->motion.offset, m->sequence_offset,
                                                         m->start_frame_bits, m->blend_frames, m->flags);
  if (m->blend_frames == 10)
    return (state & 0xffffffu) == 0x12300u && row == gh_r406_ranged_row(state >> 24) &&
           (status & 0x400400u) == 0x400400u;
  if ((state & 0xff00ffffu) != 0x1600u)
    return 0;
  const unsigned phase = state >> 16;
  return (phase == 1 && row == 0x2c60) ||
         ((phase == 9 || phase == 10) && (row == 0x2a50 || row == 0x2b0c)) ||
         ((phase == 11 || phase == 12) && (row == 0x2a5c || row == 0x2b18)) ||
         (phase == 13 && (row == 0x2a8c || row == 0x2b34));
}
static inline int gh_em6a_a45_square_call(const gh_actor_motion *m)
{
  const unsigned row = gh_r801_a45_row(m);
  if (!row || m->step_stage || m->sequence_stage || m->sequence_pending || !isfinite(m->sequence_time) ||
      m->sequence_time < 0 || m->sequence_time >= m->motion.frames || !isfinite(m->sequence_window) ||
      m->sequence_window < 0)
    return 0;
  const uint8_t *r = m->b.resource;
  const size_t at = m->sequence_offset, n = m->b.resource_bytes;
  if (at > n || n - at < 32 || memcmp(r + at, "SEQ", 4) || r[at + 0x1c] != 1)
    return 0;
  const size_t off = gh_late_take_half(r + at + 0x10);
  const unsigned count = gh_late_take_half(r + at + 0x12);
  static const uint8_t literal[8] = {41, 0, 43, 0, 1, 0, 0, 0};
  if (count != (row == 0x3d70 ? 1u : 0u) || off < 32 || off > n - at || count > (n - at - off) / 8 ||
      (count && memcmp(r + at + off, literal, 8)))
    return 0;
  const unsigned mask =
      gh_actor_sequence_interval_mask(r + at + off, count, m->sequence_time, m->sequence_window);
  return !(mask & ~1u) && mask == gh_late_take_half(m->b.model->root.bytes + 0x3ac);
}
static inline int gh_late_square_call(const gh_actor_motion*m)
{
 if(!m)return 0;const gh_late_boss*b=gh_late_take_profile(m->b.model);if(!b)return 0;
 if(b->dependency==0x256&&(gh_em56_first_wait_square_call(m)||gh_em56_attack_take_row(m)))return 1;
 if(b->dependency==0x26a&&(gh_em6a_a9_follow_square_call(m)||gh_em6a_a45_square_call(m)))return 1;
 const uint8_t*p=m->b.model->root.bytes,*r=m->b.resource;const size_t n=m->b.resource_bytes;
 if (b->dependency == 0x276) {
   /* Preserve the original Take gates below. Only the own C1
    *certificate is shared with movement: native08/09/15/17 can be
    *hit without disguising the current clip as an idle predecessor. */
   const unsigned own_row = gh_r700_native_own_call_row(m);
   /* Original20A314 tests bit8 for Give2B and20A340 may clear bit100;
    * authored bit10 is not a Take inhibit. EM76 2400's 4B clip has
    * precisely bit10 at49..58. Keep both the actual row and live
    * interval receipt, rather than treating every nonzero mask as immunity. */
   /* Original20A178 does not inhibit Give19 for authored bits10/800.
    * The old C1 remains the source during entry, interrupted0101 and
    * retained-action26A338 handoff alike. Authenticate the entire own
    * call and exact live SEQ mask below, independently of mutable state.
    * The complete authored catalogue also carries1/100/1000. They
    * are not immunity bits:20A4CC/20A574 handles100, whereas1000
    * belongs to the grab window. Retain the exact sampled mask. */
   /* 2304 is the sole three-part fist sequence (right, left, both). */
   const unsigned allowed_mask = own_row==0x2304?0x1913u:0x1911u;
   if (!own_row || m->step_stage || m->sequence_stage || m->sequence_pending ||
       (gh_late_take_half(p + 0x3ac) & ~allowed_mask) || !isfinite(m->sequence_time) ||
       m->sequence_time < 0 || m->sequence_time >= m->motion.frames || !isfinite(m->sequence_window) ||
       m->sequence_window < 0)
     return 0;
   const size_t seq = m->sequence_offset;
   if (seq > n || n - seq < 32 || memcmp(r + seq, "SEQ\0", 4) || r[seq + 0x1c] != 1)
     return 0;
   const unsigned off = gh_late_take_half(r + seq + 0x10), count = gh_late_take_half(r + seq + 0x12);
   if (off < 32 || off > n - seq || count > (n - seq - off) / 8)
     return 0;
   const unsigned live_mask =
       gh_actor_sequence_interval_mask(r + seq + off, count, m->sequence_time, m->sequence_window);
   const unsigned stored_mask = gh_late_take_half(p + 0x3ac);
   /*20A340 may clear only100 while17CA is nonzero, before publishing
    *the new10-frame cooldown. The retained C1 still owns its original
    *interval bytes; never require the mutation to rewrite the SEQ. */
   return !(live_mask & ~allowed_mask) &&
          (live_mask == stored_mask ||
           (gh_late_take_half(p + 0x17ca) && (live_mask & 0x100u) && (live_mask & ~0x100u) == stored_mask));
 }

 unsigned row=b->dependency==0x26a?0x3d3c:b->dependency==0x256?0x25ac:b->dependency==0x250?0x1a48:b->dependency==0x264?0x326c:0x3048;
 const unsigned blend=b->dependency==0x250?0:10;
 unsigned sequence_delta=4;
 /* A hit can interrupt EM56 after 21EEEC has issued either sequence. */
 if(b->dependency==0x256&&n>=0x2af0){
  for(unsigned i=0;i<GH_EM56_MELEE_COUNT;i++)for(unsigned delta=4;delta<=8;delta+=4)
   if(m->motion.offset==gh_late_take_word(r+gh_em56_melee_rows[i])&&m->sequence_offset==gh_late_take_word(r+gh_em56_melee_rows[i]+delta)){
    row=gh_em56_melee_rows[i];sequence_delta=delta;
   }
 }
 const unsigned wait=gh_late_wait_pair(m,b->dependency);
 if(wait){row=wait;sequence_delta=4;}
 if(b->dependency==0x256){const unsigned walk=gh_em56_square_walk_row(m);if(walk){row=walk;sequence_delta=4;}}
 if(row+sequence_delta+4>n||m->blend_frames!=blend||!gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry,m,0,1,0)||
  m->motion.offset!=gh_late_take_word(r+row)||m->sequence_offset!=gh_late_take_word(r+row+sequence_delta)||
  m->step_stage||m->sequence_stage||m->sequence_pending||gh_late_take_half(p+0x3ac)||
  !isfinite(m->sequence_time)||m->sequence_time<0||m->sequence_time>=m->motion.frames||
  !isfinite(m->sequence_window)||m->sequence_window<0)return 0;
 const size_t seq=m->sequence_offset;if(seq>n||n-seq<32||memcmp(r+seq,"SEQ\0",4)||r[seq+0x1c]!=1)return 0;
 const unsigned off=gh_late_take_half(r+seq+0x10),count=gh_late_take_half(r+seq+0x12);
 return off>=32&&off<=n-seq&&count<=(n-seq-off)/8&&
  !gh_actor_sequence_interval_mask(r+seq+off,count,m->sequence_time,m->sequence_window);
}
/* Both 20A178 and its stun consumer authenticate the same unpaired
 * action. 20F2A8 retains the issued A9 as well as either waiting clip. */
static inline int gh_em6a_square_action(const gh_actor_motion *m, unsigned state)
{
    if(gh_late_wait_pair(m,0x26a))return state==0x16b00u||state==0x16c00u;
    if(state==0x3a900u&&gh_em6a_a9_follow_square_call(m))return 1;
    if(gh_em6a_a45_square_call(m))return state==0x1a400u||state==0x1a500u||state==0x2a500u||state==0x3a500u;
  return (state == 0x1a900u || state == 0x3a900u) && m->b.resource_bytes >= 0x3d44 &&
         m->motion.offset == gh_late_take_word(m->b.resource + 0x3d3c) &&
         m->sequence_offset == gh_late_take_word(m->b.resource + 0x3d40);
}
/* Give2A's paid2BD8 survives20C8D8/0101 or20BC2C/0301. */
/* Both the grab startup and the interruptible melee attack accept the
 * two identical Give2A packets. 20A578 does not double this kind. */
static inline int gh_em56_wake2a_clip(const gh_actor_motion *m)
{
  const unsigned row = gh_em56_attack_take_row(m);
  if (!row || (gh_late_take_half(m->b.model->root.bytes + 0x3ac) & 0x2cu))
    return 0;
  if (row == 0x2bd8)
    return 1;
  for (unsigned i = 0; i < GH_EM56_MELEE_COUNT; i++)
    if (gh_em56_melee_rows[i] == row)
      return 1;
  return 0;
}
static inline int gh_em56_wake2a_paid(const gh_actor_motion *m)
{
  if (!gh_em56_wake2a_clip(m))
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  const unsigned before = gh_late_take_word(p + 0x17ac), hp = gh_late_take_half(p + 0x54a);
  return before && before <= gh_late_take_half(p + 0x548) && gh_late_take_word(p + 0x17b4) == 10 &&
         hp == (before > 10 ? before - 10 : 0) && gh_late_take_word(p + 0x2f4) == (hp ? 0x101u : 0x301u);
}
static inline int gh_late_square_post(const gh_actor_motion*m)
{
 if(gh_em56_wake2a_paid(m))return 1;
 if(!gh_late_square_call(m))return 0;const uint8_t*p=m->b.model->root.bytes;
 const unsigned before=gh_late_take_word(p+0x17ac),hp=gh_late_take_half(p+0x54a);
 const unsigned power = gh_late_take_word(p + 0x17b4);
 if (gh_late_take_word(p + 0x564) == 0x276) {
   if (!before || before > gh_late_take_half(p + 0x548) ||
       !gh_r700_native_square_power(power, gh_late_take_half(p + 0x3ac)))
     return 0;
   const unsigned state = gh_late_take_word(p + 0x2f4);
   const unsigned debited = before > power ? before - power : 0;
   /* 20E314 preserves the action. Check the alternating 26A338 pitch
    * and debit together before accepting a retained attack as a hit. */
   if (hp && hp == debited && (gh_late_take_word(p + 0x16d0) & 0x800000u)) {
     const uint32_t angle = 0x3dfa35ddu | ((p[0x1700] & 1u) ? 0x80000000u : 0);
     return gh_late_take_word(p + 0x16fc) == angle;
   }
   if (hp == debited)
     return state == (hp ? ((power == 3 || power == 6) ? 1u : 0x101u) : 0x1901u);
   /* The original20CD00/20D398 evade refunds the saved HP before
   * selecting0A. Preserve its separate counter receipt in the queue. */
   return hp == before && state == 0xa00u && gh_late_take_word(p + 0x17c4) == UINT32_MAX &&
          !gh_late_take_half(p + 0x17c8);
 }
 if (gh_late_take_word(p + 0x564) == 0x256 && gh_late_take_word(p + 0x2f4) == 0x101u &&
     (gh_late_take_half(p + 0x3ac) & 0x12cu) == 0x100u && power == 6 && hp && before == hp + 6 &&
     before <= gh_late_take_half(p + 0x548) && gh_em56_attack_take_row(m) == 0x2bd8)
   return 1;
 /* 20B9F0 interrupts a raised melee clip with the airborne reaction.
  * A retained critical sample proves the doubled original Give07 debit. */
 if (gh_late_take_word(p + 0x564) == 0x256 && gh_late_take_word(p + 0x2f4) == 0x01000801u &&
     gh_late_take_half(p + 0x3ac) & 4u) {
   const unsigned row = gh_em56_attack_take_row(m);
   return before && before <= gh_late_take_half(p + 0x548) && m->blend_frames == 10 &&
          (row == 0x2a98 || row == 0x2ab0) &&
          power == ((gh_late_take_half(p + 0x3ac) & 0x100u) ? 6u : 3u) &&
          hp == (before > power ? before - power : 0);
 }
 if (gh_late_take_word(p + 0x564) == 0x256 && power == 3 && hp && before == hp + 3 &&
     before <= gh_late_take_half(p + 0x548) && (gh_late_take_word(p + 0x16d0) & 0x800000u) &&
     m->blend_frames == 10 && gh_em56_attack_take_active(m)) {
   const uint32_t angle = 0x3e860a92u | ((p[0x1700] & 1u) ? 0x80000000u : 0);
   return gh_late_take_word(p + 0x16fc) == angle;
 }
 /* EM6A's unpaired Give07 leaf20F244/20F2A8 returns with its own
  * C1 and action intact. The already validated immutable call,
  * exact paid3 debit and native profile remain mandatory; do not
  * manufacture the generic0001 reaction that this leaf never writes. */
 if (gh_late_take_word(p + 0x564) == 0x26a && before && before <= gh_late_take_half(p + 0x548) &&
     (power == 3 || power == 4 || power == 6) && hp == (before > power ? before - power : 0) &&
     !gh_late_take_word(p + 0x748)) {
   /* The retained native Take stores the real3/4/6-point packet.
    * Positive HP keeps its original C1; lethal20EF08 selects1A01. */
   const unsigned state = gh_late_take_word(p + 0x2f4);
   return hp ? gh_em6a_square_action(m,state) : state == 0x1a01u;
 }
 return before && before <= gh_late_take_half(p + 0x548) && power == 3 &&
        hp == (before > power ? before - power : 0) &&
        gh_late_take_word(p + 0x2f4) == (hp                                      ? 1u
                                         : gh_late_take_word(p + 0x564) == 0x26a ? 0x1a01u
                                                                                 : 2u);
}
#endif

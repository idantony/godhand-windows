#include "game_actor_motion_r702_native.h"
#include "game_actor_motion_r702_md0_transition.h"
#include "game_actor_motion_r702_em09.h"
#include "game_actor_motion_r702_em25.h"
#include "game_actor_motion_r805_attack.h"
/*234D30 keeps native MD2 C5C until player capture. The issued
 * call authenticates either normal or rank-five sequence candidate. */
static int r702_md2_take19_grab_pair(const gh_actor_motion *m)
{
  const uint8_t *p = m->b.model->root.bytes, *r = m->b.resource;
  return gh_r702_md2_binding(&m->b) && !p[0x53c] && m->blend_frames == 10 &&
         m->motion.offset == word(r + 0xc5c) &&
         (m->sequence_offset == word(r + 0xc60) || m->sequence_offset == word(r + 0xc64));
}
/*437150[20D-202] ->21CD78. The same eight real MD2 tracks are
 * admitted by native Move; preserve their issued rank1/rank5 C1 through
 * the actual Take debit. This excludes every MD0/armed owner, including#8. */
static int r702_md2_take19_melee_pair(const gh_actor_motion *m)
{
  if (!m || !gh_r702_md2_binding(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->start_frame_bits || m->blend_frames != 10 || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, m->flags, 1, 0))
    return 0;
  static const unsigned rows[] = {0x93c, 0x8d8, 0x918, 0x8cc, 0x924, 0x930, 0x8f0, 0x8e4};
  const uint8_t *r = m->b.resource;
  for (unsigned i = 0; i < sizeof rows / sizeof *rows; i++)
    if (m->motion.offset == word(r + rows[i]) &&
        (m->sequence_offset == word(r + rows[i] + 4) || m->sequence_offset == word(r + rows[i] + 8)))
      return 1;
  return 0;
}
/*43AC7C/43AF0C map20D to23BC30/23C9F8. The original MD2
 *6B selects nine rowsB84..BC4;6C selects sixB84..BAC. The issued
 *pair remains the receiver after Take changes the state to0301. */
static int r702_md2_take19_wait_pair(const gh_actor_motion *m, unsigned state)
{
  if (!gh_r702_md2_binding(&m->b) || m->blend_frames != 10 || (state != 0x6b00 && state != 0x6c00))
    return 0;
  const unsigned end = state == 0x6c00 ? 0xbb4u : 0xbccu;
  for (unsigned row = 0xb84; row < end; row += 8)
    if (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, row))
      return 1;
  return 0;
}
/* The unarmed201 placements retain their own rest, turn or6B/6C C1.
 * State eligibility is checked independently before the real Take debit. */
static int gh_r702_201_recovery_pair(const gh_actor_motion *m, unsigned state)
{
  if (m->blend_frames != 10 || (state != 0x6b00 && state != 0x6c00))
    return 0;
  /* The registered OM361 carrier uses fixed3E4 in both23B968 and23C620.
   * Plain6B's five-way table deliberately skips that armed-only row. */
  if (state == 0x6b00 && gh_r702_armed_binding(&m->b) &&
      gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x3e4))
    return 1;
  const unsigned count = state == 0x6b00 ? DEFAULT_6C_COUNT - 1 : DEFAULT_6C_COUNT;
  for (unsigned i = 0; i < count; ++i) {
    unsigned row = state == 0x6b00 ? default_6b_row(i) : default_6c_rows[i];
    if (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, row))
      return 1;
  }
  return 0;
}
/*2130C8/2147D0 retain real unarmed B8/CC/D4 C1s during Take19.
 * Post-debit checks use the issued pair without re-reading the new0301. */
/*211EF4/212528,2133A8,213A6C and21411C retain the real OM361
 * owner's44C/454/4B8/45C C1. Dependency228 selects these EM1E pairs;
 * neither the original201 EMS label nor a later selector replaces them. */
static int r702_armed_take19_navigation(const gh_actor_motion *m, const uint8_t *incoming)
{
  if (!m || !gh_r702_armed_binding(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->b.model->motion_owner != m || m->start_frame_bits || m->blend_frames != 10 ||
      m->b.model->root.bytes[0x17c3] > 1 || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  unsigned row = 0;
  static const uint16_t rows[] = {0x44c, 0x454, 0x4b8, 0x45c};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++)
    if (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, rows[i]))
      row = rows[i];
  if (!row)
    return 0;
  /* Post-debit0301 still owns the incoming call until its actual fall bind. */
  if (!incoming)
    return 1;
  if (incoming != m->b.model->root.bytes || !m->motion.frames || m->step_stage || m->sequence_stage ||
      m->sequence_pending || !isfinite(m->sequence_time) || m->sequence_time < 0 ||
      m->sequence_time >= m->motion.frames || !isfinite(m->sequence_window) || m->sequence_window < 0 ||
      memcmp(incoming + 0x41c, &m->sequence_time, 4))
    return 0;
  const unsigned state = half(incoming + 0x2f4), phase = incoming[0x2f6], variant = incoming[0x2f7];
  if (!state && !variant && phase <= 3)
    return row == ((phase == 1 || phase == 2) ? 0x44cu : 0x454u);
  if (phase == 1 && !variant &&
      ((state == 0x500 && row == 0x454) || (state == 0x600 && row == 0x4b8) ||
       (state == 0x700 && row == 0x45c)))
    return 1;
  /* Native decision publication precedes the next phase0 bind. The completed
  * sampled own C1 remains authoritative while that next selector is queued. */
  if (phase)
    return 0;
  if (state == 0x800 || state == 0x700)
    return variant <= 1;
  if (state == 0x900)
    return variant <= 2;
  return !variant && (state == 0 || state == 0x500 || state == 0x600 || state == 0x1500 || state == 0x4b00);
}

static int gh_r702_plain19_navigation(const gh_actor_motion *m, const uint8_t *incoming)
{
  if (!gh_r702_plain_binding(&m->b) || m->blend_frames != 10)
    return 0;
  const size_t mot = m->motion.offset, seq = m->sequence_offset;
  const unsigned state = incoming ? half(incoming + 0x2f4) : 0;
  if(incoming&&gh_r702_md0_queued_pair(m,incoming))return 1;
  if (incoming && incoming[0x2f6] != 1)
    return 0;
  if ((!incoming || (state == 0x700 && !incoming[0x2f7])) && gh_r702_pair(&m->b, mot, seq, 0xb8))
    return 1;
  return (!incoming || (state == 0x900 && incoming[0x2f7] <= 2)) &&
         (gh_r702_pair(&m->b, mot, seq, 0xcc) || gh_r702_pair(&m->b, mot, seq, 0xd4));
}
/*213710's forward C0 and234D30's7CC grab retain their own EM1E MD0
 *pairs when2097E0 receives real PL00 Take19. Check the incoming action
 *once; post-debit0301 must keep validating the same issued C1. */
static int gh_r702_plain19_forward_grab(const gh_actor_motion *m, const uint8_t *incoming)
{
  if (!gh_r702_plain_binding(&m->b) || m->blend_frames != 10)
    return 0;
  if (incoming && (incoming[0x2f6] != 1 || incoming[0x2f7]))
    return 0;
  const unsigned state = incoming ? half(incoming + 0x2f4) : 0;
  const uint8_t *r = m->b.resource;
  const unsigned row = (!incoming || state == 0x600) && m->motion.offset == word(r + 0xc0)     ? 0xc0u
                       : (!incoming || state == 0x4b00) && m->motion.offset == word(r + 0x7cc) ? 0x7ccu
                                                                                               : 0u;
  return row && (m->sequence_offset == word(r + row + 4) || m->sequence_offset == word(r + row + 8));
}
static int gh_r702_plain19_locomotion(const gh_actor_motion *m)
{
  if (!gh_r702_plain_binding(&m->b))
    return 0;
  if(gh_r702_plain19_navigation(m,NULL) || gh_r702_plain19_forward_grab(m,NULL))return 1;
  if (m->blend_frames == 5)
    return gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xdc) ||
           gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xe4);
  if (m->blend_frames != 10)
    return 0;
  if (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x98))
    return 1;
  if (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xb0))
    return 1;
  return gh_r702_201_recovery_pair(m, 0x6c00);
}
/* Both EM1E variants can receive Take19 at rest, while turning or during
 * a recovery. The later damage stages retain the old motion after the
 * source state changes, so check the state only on initial admission. */
static int gh_r702_em1e19_locomotion(const gh_actor_motion *m, const uint8_t *incoming)
{
  const int em24 = gh_r702_em24_binding(&m->b);
  if (!em24 && !gh_stage7_em25_paired_binding(&m->b))
    return 0;
  if(gh_r702_back_chase_pair(m,incoming))return 1;
  /* Original EM25 2131E8/213800 and 213EA8 retain their issued
   * home3C90, forward3CA0 and chase3C98 pairs through2705D8's idle
   * publication. The model/resource/SEQ receipt remains the same even
   * when the next AI state was cleared before2097E0 consumes Take19. */
  /* EM24 shares the same original home/forward/chase dispatch. Its own
   *1568/1578/1570 rows come from the dependency selectors below. */
  if (m->blend_frames == 10 && !m->step_stage && !m->sequence_stage && !m->sequence_pending &&
      isfinite(m->sequence_time) && m->sequence_time >= 0 && m->motion.frames &&
      m->sequence_time < m->motion.frames) {
    const unsigned dep = word(m->b.model->root.bytes + 0x564);
    const unsigned chase = (unsigned)gh_enemy_chase_motion_row_00213ea8(dep);
    const unsigned home = gh_enemy_home_row(dep, 1, 0, 0);
    /*211C08 phase3 owns the issued native idle-turn pair selected by
     *434E70. EM25/24 use their own3C90/1568, also used by home walk.
     *Authenticate this actual C1 independently of a0500 selector. */
    if (incoming && word(incoming + 0x2f4) == 0x00030000u && word(incoming + 0x16c4) != 8 &&
        !m->start_frame_bits && incoming[0x17c3] <= 1 && m->flags == 2u * incoming[0x17c3] &&
        gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) &&
        gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, home) &&
        !memcmp(incoming + 0x41c, &m->sequence_time, 4))
      return 1;
    const unsigned state = incoming ? half(incoming + 0x2f4) : 0;
    const int cleared = !incoming || (!word(incoming + 0x2f4) && word(incoming + 0x16c4) != 8);
    const int active = incoming && incoming[0x2f6] == 1 && !incoming[0x2f7];
    if ((!incoming || !memcmp(incoming + 0x41c, &m->sequence_time, 4)) &&
        (((cleared || (active && state == 0x500)) &&
          gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, home)) ||
         ((cleared || (active && state == 0x700)) &&
          gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, chase)) ||
         ((cleared || (active && state == 0x600)) &&
          gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, chase + 8))))
      return 1;
  }
  /*218C48 mode8 uses EM25's own3CA0 until native ground pickup.
   * Keep the issued pair through the Take debit; check action only on entry. */
  if (!em24 && m->blend_frames == 10 && gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x3ca0) &&
      (!incoming || (word(incoming + 0x16c4) == 8 && word(incoming + 0x2f4) == 0x11300u)))
    return 1;
  /*211C08 leaves phase2 after the facing test, before the next
   * turn C1 is issued. Take19 can interrupt the real retained1560
   * idle at that boundary. The registered receiver and original
   * interval/contact/power checks remain in gh_r702_hit19. */
  /* A queued 213710 approach can be interrupted before phase zero
   * replaces this same idle C1. Keep the active walk distinct. */
  if (incoming && !em24 && word(incoming + 0x2f4) == 0x00020000u &&
      m->blend_frames == 10 && gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x3c88))
    return 1;
  if (incoming && em24 &&
      /* 211C08 can also go straight to 0700 before rebinding 1560. */
      (word(incoming + 0x2f4) == 0x00020000u || word(incoming + 0x2f4) == 0x00000600u ||
       word(incoming + 0x2f4) == 0x00000700u) &&
      m->blend_frames == 10 && gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1560))
    return 1;
  /*211C08 publishes0800 before214298 installs the turn. Both EM24
   *and EM25 still own the exact sampled idle C1 at this boundary. */
  /*Queued home/approach/chase/melee also retain this same idle C1
   *before their first motion bind. Preserve the original variant domains. */
  if (incoming && !incoming[0x2f6] &&
      ((half(incoming + 0x2f4) == 0x800 && incoming[0x2f7] <= 1) ||
       (half(incoming + 0x2f4) == 0x900 && incoming[0x2f7] <= 2) ||
       ((half(incoming + 0x2f4) == 0x500 || half(incoming + 0x2f4) == 0x600 ||
         half(incoming + 0x2f4) == 0x700 || half(incoming + 0x2f4) == 0x1500) &&
        !incoming[0x2f7])) &&
      m->blend_frames == 10 && !m->step_stage && !m->sequence_stage && !m->sequence_pending &&
      m->motion.frames && isfinite(m->sequence_time) && m->sequence_time >= 0 &&
      m->sequence_time < m->motion.frames && !memcmp(incoming + 0x41c, &m->sequence_time, 4) &&
      gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, em24 ? 0x1560 : 0x3c88))
    return 1;
  /* Mode8 pickup218C48 clears state through2705D8 at its terminal
   * sample, before the next211C08 C1. Preserve that completed native pair
   * through2097E0's queued Take, just like the completed turn handoff. */
  if (incoming && !em24 && !word(incoming + 0x2f4) && word(incoming + 0x16c4) == 8 &&
      m->blend_frames == 10 && incoming[0x436] == 1 && !m->step_stage && !m->sequence_stage &&
      !m->sequence_pending && m->motion.frames && isfinite(m->sequence_time) &&
      m->sequence_time >= m->motion.frames - 1 &&
      gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x3ca0))
    return 1;
  /* 2147D0 also calls 262AA8 after root movement on a live sidestep.
   * A newly selected melee action has no C1 yet. The hit still belongs
   * to the last sampled 3CA8/3CB0, even before the first loop wraps. */
  if (incoming && !em24 && word(incoming + 0x2f4) == 0x1500u && gh_r702_em25_navigation_call(m) &&
      !m->start_frame_bits &&
      (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x3ca8) ||
       gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x3cb0)) &&
      (m->motion.flags & 1u) && m->motion.frames && m->sequence_time >= 0 &&
      m->sequence_time < m->motion.frames && !memcmp(incoming + 0x41c, &m->sequence_time, 4) &&
      !half(incoming + 0x3ac))
    return 1;
  /*2147D0/214D10 can publish the next selector after the real
   *1584/158C (EM25:3CA8/3CB0) loop wraps, before its next C1 bind.
   * A queued Take still samples that issued last interval. This covers
   * the actual0800 phase0 turn request, without admitting active turns. */
  if (incoming && !incoming[0x2f6] &&
      ((half(incoming + 0x2f4) == 0x800 && incoming[0x2f7] <= 1) ||
       ((!half(incoming + 0x2f4) || half(incoming + 0x2f4) == 0x500 || half(incoming + 0x2f4) == 0x600 ||
         half(incoming + 0x2f4) == 0x700 || half(incoming + 0x2f4) == 0x1500) &&
        !incoming[0x2f7])) &&
      m->blend_frames == 10 && (m->motion.flags & 1u) && m->motion.frames && incoming[0x436] &&
      !m->step_stage && !m->sequence_stage && !m->sequence_pending && isfinite(m->step_dt) &&
      m->step_dt > 0 && isfinite(m->sequence_time) && m->sequence_time <= (float)(m->motion.frames - 1) &&
      m->sequence_time > (float)(m->motion.frames - 1) - m->step_dt && number(incoming + 0x430) > 0 &&
      number(incoming + 0x430) <= m->step_dt && !memcmp(incoming + 0x41c, &m->sequence_time, 4) &&
      !half(incoming + 0x3ac) &&
      (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, em24 ? 0x1584 : 0x3ca8) ||
       gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, em24 ? 0x158c : 0x3cb0)))
    return 1;
  if (incoming && incoming[0x2f6] != 1)
    return 0;
  const unsigned state = incoming ? half(incoming + 0x2f4) : 0;
  const unsigned variant = incoming ? incoming[0x2f7] : 0;
  const unsigned row = em24 ? 0x1594 : 0x3cb8;
  if (m->blend_frames == 5)
    return (!incoming || (state == 0x800 && variant <= 1)) &&
           (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, row) ||
            gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, row + 8));
  if (m->blend_frames == 10 && (!incoming || (state == 0x900 && variant <= 2))) {
    const unsigned side = em24 ? 0x1584u : 0x3ca8u;
    if (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, side) ||
        gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, side + 8))
      return 1;
  }
  if (m->blend_frames != 10 || variant)
    return 0;
  if (!state && gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, em24 ? 0x1560 : 0x3c88))
    return 1;
  if (incoming && state != 0x6b00 && state != 0x6c00)
    return 0;
  const unsigned recovery = em24 ? 0x18dc : 0x13e8;
  return gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, recovery) ||
         gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, recovery + 8);
}
/*Stage7 EM1D uses one native Take19 debit/ledger for its authored MD0,
 *MD3 and MD4. The owner proof is independent of the post-debit0301 state;
 *incoming action eligibility is checked separately before the HP mutation. */
static int r701_em2a_punch_pair(const gh_actor_motion *m)
{
  return m->blend_frames == 10 && word(m->b.model->root.bytes + 0x564) == 0x22a &&
         gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x6f4);
}

/* EM2A can take the blow during the 4B approach. The debit changes
 * the state to 0301, but keeps this motion until reaction setup. */
static int r701_em2a_grab_pair(const gh_actor_motion *m)
{
  const uint8_t *p = m->b.model->root.bytes;
  return m->blend_frames == 10 && !p[0x53c] && word(p + 0x564) == 0x22a &&
         gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x7cc);
}

/* The R701 EM25 and its texture variant share the 2147D0 sidesteps.
 * A launched opponent can strike either side before recovery starts. */
static int r701_em25_sidestep(const gh_actor_motion *m)
{
  return m->blend_frames == 10 && (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x3ca8) ||
                                   gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x3cb0));
}
/* 21037C/210BEC publish EM1D's appearance1 wait C1. 20A178 has
 * no appearance immunity: the same MD1 selector also supplies its ordinary
 * home/walk/turn C1. Keep that issued invocation after the lethal HP debit;
 * only the incoming check below interprets the pre-hit action selector. */
static int r701_em2a_wait_navigation19(const gh_enemy_actor *enemy, const uint8_t *incoming)
{
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = e->object.view.bytes;
  /* EMS retains initial203/DF1; 2082C0 exchanges only runtime564 to22A.
   * Authenticate both identities rather than asking the EMS request for TXE. */
  if (e->request.dependency_kind != 0x203 || e->request.dependency_flags != 1 || word(p + 0x564) != 0x22a ||
      word(p + 0x1648) != 0x203 || word(p + 0x164c) != 1 || !gh_r701_take19_owner(&m->b) ||
      m->b.model != &e->initialize.model.model || m->b.model->motion_owner != m || m->start_frame_bits ||
      m->flags || !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0))
    return 0;
  unsigned row = 0;
  const unsigned rows[] = {0x3c4, 0x3fc, 0x404, 0x648, 0x650, 0x658, 0x660, 0x66c, 0x674, 0x67c, 0x684, 0x7b4};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(rows[0]); ++i) {
    unsigned blend = rows[i] == 0x3fc ? 0 : (rows[i] == 0x67c || rows[i] == 0x684) ? 5 : 10;
    if (m->blend_frames == blend && gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, rows[i])) {
      row = rows[i];
      break;
    }
  }
  if (!row)
    return 0;
  if (!incoming)
    return 1;
  if (incoming != p || m->step_stage || m->sequence_stage || m->sequence_pending || !m->motion.frames ||
      !(m->sequence_time >= 0 && m->sequence_time < m->motion.frames) ||
      memcmp(p + 0x41c, &m->sequence_time, sizeof(m->sequence_time)))
    return 0;
  const unsigned state = half(p + 0x2f4), phase = p[0x2f6], variant = p[0x2f7];
  if (state == 0x100)
    return p[0x1650] == 1 && variant == 2 &&
           (((phase == 1 || phase == 2) && row == 0x3fc) || (phase == 3 && row == 0x404));
  if (state == 0x300)
    return phase <= 3 && !variant && word(p + 0x16c4) == 6 &&
           (row == 0x648 || row == 0x650 || row == 0x404 || row == 0x7b4);
  if (!state)
    return !variant && phase <= 3 &&
           (row == 0x648 || row == 0x650 ||
            /* Original completed3C4 C1 remains bound when its handler has
       * already returned to idle, before the next navigation call. */
            (row == 0x3c4 && !phase && p[0x436] && !(m->motion.flags & 1u) &&
             number(p + 0x430) == (float)(m->motion.frames - 1) &&
             m->sequence_time == (float)(m->motion.frames - 1)));
  if (state == 0x500 || state == 0x600 || state == 0x700)
    return phase == 1 && !variant && row == (state == 0x500 ? 0x650u : state == 0x600 ? 0x660u : 0x658u);
  if (state == 0x800)
    return phase == 1 && variant <= 1 && row == (variant ? 0x684u : 0x67cu);
  if (state == 0x900)
    return phase == 1 && variant <= 2 && (row == 0x66c || row == 0x674);
  return 0;
}
static int gh_stage7_native19_receiver(const gh_enemy_actor *enemy)
{
  if (!enemy || enemy->stage != 13 || !enemy->entry.b.work || !enemy->entry.b.init)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = e->object.view.bytes;
  const int recovery = e->request.dependency_kind != 0x224;
  if (!gh_r701_take19_owner(&m->b) || m->b.model != &e->initialize.model.model ||
      m->b.model->motion_owner != m || p[0x622] || p[0x17c3] || p[0x17b8] < 1 || p[0x17b8] > 2 ||
      p[0x17bd] < 1 || p[0x17bd] > 2 || !owned_reaction_invocation(enemy) || m->start_frame_bits ||
      m->flags || word(p + 0x6e4) || word(p + 0x6e8) || word(p + 0x6ec) || word(p + 0x6f0) ||
      word(p + 0x700) || word(p + 0x704) || word(p + 0x708) || enemy->timers.held || enemy->timers.loose ||
      enemy->timers.room_weapon_handle || enemy->timers.room_weapon_factory ||
      enemy->timers.room_weapon_stage || enemy->timers.room_weapon_drop_stage)
    return 0;
  if (r701_em2a_wait_navigation19(enemy, NULL))
    return 1;
  /* 210FD8 leaves the EM25 wait pair bound until attack entry. */
  if (e->request.dependency_kind == 0x225)
    /*21BC74 publishes any of its four authored attack rows. Reuse the
     * issued EM25 invocation proof, including each high-heat candidate. */
    return r702_em25_far_grab_call(m) || gh_r702_em1e19_locomotion(m, NULL) || gh_r702_em25_pair(m) ||
           (m->blend_frames == 10 && (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x3d10) ||
                                      (m->motion.offset == word(e->resource.bytes + 0x3d10) &&
                                       m->sequence_offset == word(e->resource.bytes + 0x3d18)))) ||
           r701_em25_sidestep(m) ||
           (m->blend_frames == 10 && (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x3c88) ||
                                      gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x13e8) ||
                                      gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x13f0))) ||
           (m->blend_frames == 5 && gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x3cc0));
  if (recovery && (r701_em2a_punch_pair(m) || r701_em2a_grab_pair(m)))
    return 1;
  if (recovery)
    /*43AC50/43AEE0 share the original MD0/MD4 recovery selectors.
     *Checking all6C rows here retains the old C1 after the lethal debit;
     *the incoming6B branch below still excludes armed-only3E4. */
    return gh_r702_201_recovery_pair(m, 0x6c00);
  return (!m->blend_frames && gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1800)) ||
         (m->blend_frames == 10 && gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1808));
}
/* EM4F and both EM0C escorts retain their punch C1 through the HP debit.
 * Validate the interrupted action before 20CA90 replaces it with 0301. */
static int r805_pre_hit_motion(const gh_actor_motion *m, const uint8_t *incoming)
{
  if (!gh_r805_em4f_attack_binding(&m->b) || m->blend_frames != 10)
    return 0;
  /* Original EM4F C5C grab attempt is interruptible before the paired
   * player capture. Retain the issued C1 through the later Take receipt. */
  if (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xc5c) && !m->b.model->root.bytes[0x53c])
    return !incoming || word(incoming + 0x2f4) == 0x14b00u;
  if (gh_r805_em4f_attack_pair(m))
    return !incoming || word(incoming + 0x2f4) == 0x11500u;
  if (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1ec4))
    return !incoming || word(incoming + 0x2f4) == 0x10600u;
  for (unsigned side = 0; side < 2; ++side)
    if (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1ed0 + side * 8))
      return !incoming || word(incoming + 0x2f4) == (0x10900u | (side << 24));
  return 0;
}
static int r805_melee19_receiver(const gh_enemy_actor *enemy)
{
  if (!enemy || enemy->stage != 13 || !enemy->entry.b.init)
    return 0;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = enemy->entry.object.view.bytes;
  return m->b.model == &enemy->entry.initialize.model.model && m->b.model->motion_owner == m &&
         r805_pre_hit_motion(m, NULL) && owned_reaction_invocation(enemy) && !m->start_frame_bits &&
         !m->flags && !p[0x17c3] && !p[0x622] && p[0x17bd] >= 1 && p[0x17bd] <= 2 && !word(p + 0x6e4) &&
         !word(p + 0x6e8) && !word(p + 0x6ec) && !word(p + 0x6f0) && !word(p + 0x708) &&
         !enemy->timers.held && !enemy->timers.loose && !enemy->timers.room_weapon_handle &&
         !enemy->timers.room_weapon_factory && !enemy->timers.room_weapon_stage &&
         !enemy->timers.room_weapon_drop_stage;
}
/* Real R702 EM1E/MD2 receiver. Keep the typed OM361 attached through
 * the original HP debit; 24F638's 26B1E8 owns the later weapon drop. */
static int r803_em1c_melee19_receiver(const gh_enemy_actor *enemy)
{
  if (!enemy || enemy->stage != 13 || !enemy->entry.b.init)
    return 0;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = enemy->entry.object.view.bytes;
  return m->b.model == &enemy->entry.initialize.model.model && m->b.model->motion_owner == m &&
         /*+622 participates in the original damage/Heat calculation; it is
    *not an ownership or contact-rejection predicate in20A178. Preserve
    *its authored value for prospective_player_power/Take instead. */
         gh_r803_em1c_take19_pair(m, NULL) && owned_reaction_invocation(enemy) && p[0x17b8] == 2 &&
         p[0x17bd] == 2 && !word(p + 0x6e4) && !word(p + 0x6e8) && !word(p + 0x6ec) && !word(p + 0x6f0) &&
         !word(p + 0x700) && !word(p + 0x704) && !word(p + 0x708) && !enemy->timers.loose &&
         !enemy->timers.room_weapon_handle && !enemy->timers.room_weapon_factory &&
         !enemy->timers.room_weapon_stage && !enemy->timers.room_weapon_drop_stage &&
         gh_registered_equipment_owner(&enemy->entry, gh_enemy_timers_held_weapon(&enemy->timers), 0x366);
}
static int r803_em2c_melee19_receiver(const gh_enemy_actor *enemy)
{
  if(r803_em1c_melee19_receiver(enemy))return 1;
  if (!enemy || enemy->stage != 13 || !enemy->entry.b.init)
    return 0;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *a = enemy->entry.object.view.bytes;
  return m->b.model == &enemy->entry.initialize.model.model && m->b.model->motion_owner == m &&
         gh_r803_em2c_take19_pair(m, NULL) &&
         (m->blend_frames == 3 || owned_reaction_invocation(enemy) ||
          /* Original6B/6C mirrored chase C1 retains release_previous=0. */
          ((((half(a + 0x2f4) == 0x6b00 || half(a + 0x2f4) == 0x6c00) && a[0x2f6] == 1 && !a[0x2f7]) ||
            (word(a + 0x2f4) == 0x301u && !half(a + 0x54a) && enemy->late19.valid && enemy->late19.source &&
             enemy->late19.source_bytes == enemy->late19.source->bytes &&
             enemy->late19.before == word(a + 0x17ac) && enemy->late19.power == word(a + 0x17b4) &&
             enemy->late19.before > 0 && enemy->late19.before <= enemy->late19.power)) &&
           m->blend_frames == 10 && registered_reaction_call(&enemy->entry, m, 2u, 0) &&
           ((m->motion.offset == word(m->b.resource + 0x13e8) &&
             m->sequence_offset == word(m->b.resource + 0x13ec)) ||
            (m->motion.offset == word(m->b.resource + 0x13f0) &&
             m->sequence_offset == word(m->b.resource + 0x13f4))))) &&
         a[0x17c3] <= 1 && m->flags == 2u * a[0x17c3] && !a[0x622] && a[0x17b8] >= 1 && a[0x17b8] <= 2 &&
         a[0x17bd] >= 1 && a[0x17bd] <= 2 && !word(a + 0x6e4) && !word(a + 0x6e8) && !word(a + 0x6ec) &&
         !word(a + 0x6f0) && !word(a + 0x700) && !word(a + 0x704) && !word(a + 0x708) &&
         !enemy->timers.held && !enemy->timers.loose && !enemy->timers.room_weapon_handle &&
         !enemy->timers.room_weapon_factory && !enemy->timers.room_weapon_stage &&
         !enemy->timers.room_weapon_drop_stage;
}
static int r802_melee19_receiver(const gh_enemy_actor *enemy)
{
  if (!enemy || enemy->stage != 13 || !enemy->entry.b.init)
    return 0;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *a = enemy->entry.object.view.bytes;
  return m->b.model == &enemy->entry.initialize.model.model && m->b.model->motion_owner == m &&
         gh_r802_take19_pair(m, NULL) && owned_reaction_invocation(enemy) && !a[0x622] && a[0x17c3] <= 1 &&
         m->flags == 2u * a[0x17c3] && a[0x17b8] >= 1 && a[0x17b8] <= 2 && a[0x17bd] >= 1 &&
         a[0x17bd] <= 2 && !word(a + 0x6e4) && !word(a + 0x6e8) && !word(a + 0x6ec) && !word(a + 0x6f0) &&
         !word(a + 0x700) && !word(a + 0x704) && !word(a + 0x708) && !enemy->timers.held &&
         !enemy->timers.loose && !enemy->timers.room_weapon_handle && !enemy->timers.room_weapon_factory &&
         !enemy->timers.room_weapon_stage && !enemy->timers.room_weapon_drop_stage;
}
#include "game_actor_motion_r605_em11.h"
/* Same real Take19 packet and original default MD0 reaction for
 * R600 REL13C8's201. Retain its own attack/50C C1 after the debit. */
/* Original MD0 home98/B0, forwardC0, chaseB8, sidestepCC/D4,
 *turnDC/E4 and6B/6C retain the same registered EM0D/201 Take receiver.
 *Validate the incoming selector once; after debit retain its issued C1. */
static int r600_em01_take19_navigation(const gh_actor_motion *m, const uint8_t *incoming)
{
  if (!m || !gh_r600_reinforcement_binding(&m->b) || !gh_r600_md0_dependency(word(m->b.model->root.bytes + 0x564)) ||
      m->start_frame_bits || m->flags || !m->motion.frames || !isfinite(m->sequence_time) ||
      m->sequence_time < 0 || m->sequence_time >= m->motion.frames)
    return 0;
  const unsigned state = incoming ? half(incoming + 0x2f4) : 0;
  if (incoming && (incoming[0x2f6] > (state == 0 ? 3 : 1) || incoming[0x2f7] > 2))
    return 0;
  if (m->blend_frames == 5)
    return (!incoming || (state == 0x800 && incoming[0x2f7] <= 1)) &&
           (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xdc) ||
            gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xe4));
  if (m->blend_frames != 10)
    return 0;
  /* 211Fxx/212108: idle98 remains issued while phase2 requests the
   * turn; 262AA8 may publish0600 before its first C0 bind. Likewise
   *214274/2705D8 may restore idle before its next bind. Take19
   *still samples the registered prior C1, not an unissued destination. */
  if (incoming && !incoming[0x2f6] && !incoming[0x2f7] &&
      ((state == 0x600 && gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x98)) ||
       (!state && gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xb8))))
    return 1;
  if ((!incoming || ((state == 0 || state == 0x500 || state == 0x1500) && !incoming[0x2f7])) &&
      (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x98) ||
       gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xb0)))
    return 1;
  if ((!incoming || (state == 0x600 && !incoming[0x2f7])) &&
      gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xc0))
    return 1;
  if ((!incoming || (state == 0x700 && incoming[0x2f7] <= 1)) &&
      gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xb8))
    return 1;
  if ((!incoming || state == 0x900) && (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xcc) ||
                                        gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xd4)))
    return 1;
  return (!incoming || ((state == 0x6b00 || state == 0x6c00) && !incoming[0x2f7])) &&
         gh_r702_201_recovery_pair(m, incoming ? state : 0x6c00);
}
/* The MD4 navigation C1 remains owned after Take19 changes the
 *AI selector. Packet, sampled intervals and HP debit are checked separately. */
static int r600_md4_take19_navigation(const gh_actor_motion *m, const uint8_t *incoming)
{
  if (!m || !gh_r600_md4_take19(&m->b) || m->start_frame_bits || m->flags || !m->motion.frames ||
      !isfinite(m->sequence_time) || m->sequence_time < 0 || m->sequence_time >= m->motion.frames)
    return 0;
  const unsigned state = incoming ? half(incoming + 0x2f4) : 0;
  if (incoming && (incoming[0x2f6] > 1 || incoming[0x2f7] > 2))
    return 0;
  if (m->blend_frames == 5)
    return (!incoming || (state == 0x800 && incoming[0x2f7] <= 1)) &&
           (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x10cc) ||
            gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x10d4));
  if (m->blend_frames != 10)
    return 0;
  if ((!incoming || ((state == 0 || state == 0x500 || state == 0x1500) && !incoming[0x2f7])) &&
      (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x10a8) ||
       gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x10b0)))
    return 1;
  if ((!incoming || (state == 0x600 && !incoming[0x2f7])) &&
      gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x10c0))
    return 1;
  if ((!incoming || (state == 0x700 && incoming[0x2f7] <= 1)) &&
      gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x10b8))
    return 1;
  if ((!incoming || state == 0x900) && (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x10e4) ||
                                        gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x10ec)))
    return 1;
  return (!incoming || ((state == 0x6b00 || state == 0x6c00) && !incoming[0x2f7])) &&
         (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x13e8) ||
          gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x13f0));
}
/* Both original23FA88/23FD48 flights can receive the published player
 * Take19. Keep the exact real jump C1 across the later0301/0901 result. */
static int r600_jump_take19_receiver(const gh_enemy_actor *enemy)
{
  if (!enemy || enemy->stage != 13 || !enemy->entry.b.init)
    return 0;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = enemy->entry.object.view.bytes;
  if (!gh_r600_reinforcement_binding(&m->b) || !owned_reaction_invocation(enemy) || m->start_frame_bits ||
      m->flags || m->blend_frames != 3 || !m->bound || !m->complete || !m->sequence_valid ||
      !gh_actor_motion_matches_enemy_call(&enemy->entry, m, 2, 1, 0) || p[0x17b8] > 2 || p[0x17bd] < 1 ||
      p[0x17bd] > 2 || word(p + 0x6e4) || word(p + 0x6e8) || word(p + 0x6ec) || word(p + 0x6f0) ||
      word(p + 0x700) || word(p + 0x704) || word(p + 0x708) || enemy->timers.held || enemy->timers.loose ||
      enemy->timers.room_weapon_handle || enemy->timers.room_weapon_factory ||
      enemy->timers.room_weapon_stage || enemy->timers.room_weapon_drop_stage)
    return 0;
  const int md0 = gh_r600_md0_dependency(word(p + 0x564));
  if (md0 && (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xf4) ||
              gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xfc)))
    return 1;
  const unsigned base = md0 ? 0x104u : 0x110cu;
  return gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, base) ||
         gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, base + 8);
}
static int r600_md4_melee19_receiver(const gh_enemy_actor *enemy)
{
  if (!enemy || enemy->stage != 13 || !enemy->entry.b.init)
    return 0;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = enemy->entry.object.view.bytes;
  if (!gh_r600_md4_take19(&m->b) || !owned_reaction_invocation(enemy) || m->start_frame_bits ||
      m->flags != 2u * p[0x17c3] || p[0x17b8] > 2 || p[0x17bd] < 1 || p[0x17bd] > 2 ||
      word(p + 0x6e4) || word(p + 0x6e8) || word(p + 0x6ec) || word(p + 0x6f0) || word(p + 0x700) ||
      word(p + 0x704) || word(p + 0x708) || enemy->timers.held || enemy->timers.loose ||
      enemy->timers.room_weapon_handle || enemy->timers.room_weapon_factory ||
      enemy->timers.room_weapon_stage || enemy->timers.room_weapon_drop_stage)
    return 0;
  if (r600_md4_take19_navigation(m, NULL))
    return 1;
  if (m->blend_frames != 10)
    return 0;
  const unsigned rows[] = {0x1134, 0x114c, 0x1158, 0x1164};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(rows[0]); i++)
    if (m->motion.offset == word(m->b.resource + rows[i]) &&
        (m->sequence_offset == word(m->b.resource + rows[i] + 4) ||
         m->sequence_offset == word(m->b.resource + rows[i] + 8)))
      return 1;
  return 0;
}
static int r600_em01_melee19_receiver(const gh_enemy_actor *enemy)
{
  if (!enemy || enemy->stage != 13 || !enemy->entry.b.init)
    return 0;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = enemy->entry.object.view.bytes;
  if (!gh_r600_reinforcement_binding(&m->b) || !gh_r600_md0_dependency(word(p + 0x564)) ||
      !owned_reaction_invocation(enemy) || m->start_frame_bits || m->flags ||
      p[0x17b8] > 2 || p[0x17bd] < 1 || p[0x17bd] > 2 || word(p + 0x6e4) ||
      word(p + 0x6e8) || word(p + 0x6ec) || word(p + 0x6f0) || word(p + 0x700) || word(p + 0x704) ||
      word(p + 0x708) || enemy->timers.held || enemy->timers.loose || enemy->timers.room_weapon_handle ||
      enemy->timers.room_weapon_factory || enemy->timers.room_weapon_stage ||
      enemy->timers.room_weapon_drop_stage)
    return 0;
  if(r600_em01_take19_navigation(m,NULL))return 1;
  if(m->blend_frames!=10)return 0;
  const unsigned rows[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac, 0x21c, 0x22c, 0x1fc, 0x50c};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(rows[0]); i++)
    if (m->motion.offset == word(m->b.resource + rows[i]) &&
        (m->sequence_offset == word(m->b.resource + rows[i] + 4) ||
         m->sequence_offset == word(m->b.resource + rows[i] + 8)))
      return 1;
  return 0;
}
static int r605_em11_melee19_receiver(const gh_enemy_actor *enemy)
{
  if (!enemy || enemy->stage != 13 || !enemy->entry.b.init)
    return 0;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = enemy->entry.object.view.bytes;
  /*EM11's authored622 is1. Original28FCC4 uses it only under active
  *Heat:1.5 rather than2; ordinary Take19 retains its full base10/20.
  *The shared prospective/debit helpers already implement that rule;
  *do not reinterpret this resource flag as an unsupported armor value. */
  return (gh_r605_em11_attack_pair(m)||gh_r605_em11_wait_pair(m)||gh_r605_em11_grab_pair(m)) && owned_reaction_invocation(enemy) && p[0x622] == 1 &&
         p[0x17b8] >= 1 && p[0x17b8] <= 2 && p[0x17bd] >= 1 && p[0x17bd] <= 2 && !word(p + 0x6e4) &&
         !word(p + 0x6e8) && !word(p + 0x6ec) && !word(p + 0x6f0) && !word(p + 0x700) && !word(p + 0x704) &&
         !word(p + 0x708) && !enemy->timers.held && !enemy->timers.loose &&
         !enemy->timers.room_weapon_handle && !enemy->timers.room_weapon_factory &&
         !enemy->timers.room_weapon_stage && !enemy->timers.room_weapon_drop_stage;
}
#include "game_om382.h"
static int r501_four_native_receiver(const gh_enemy_actor *enemy)
{
  if (!enemy || enemy->stage != 13 || !enemy->entry.b.init)
    return 0;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = enemy->entry.object.view.bytes;
  const int held37a=word(p+0x708)&&gh_r506_native_resource(&m->b)&&
      word(p+0x564)==0x213&&gh_enemy_r506_37a_object(enemy);
  return gh_r501_combat_pair(m, NULL) && owned_reaction_invocation(enemy) && p[0x17b8] >= 1 &&
         p[0x17b8] <= 2 && p[0x17bd] >= 1 && p[0x17bd] <= 2 && !word(p + 0x6e4) && !word(p + 0x6e8) &&
         !word(p + 0x6ec) && !word(p + 0x6f0) && !word(p + 0x700) && !word(p + 0x704) && (!word(p + 0x708)||held37a) &&
         !enemy->timers.held && !enemy->timers.loose && !enemy->timers.room_weapon_handle &&
         !enemy->timers.room_weapon_factory && !enemy->timers.room_weapon_stage;
}
static int r501_four_square_take(const gh_enemy_actor *enemy, const gh_title_player_view *player)
{
  const int r600 = enemy && (r600_md4_melee19_receiver(enemy) || r600_em01_melee19_receiver(enemy)) &&
                   gh_r600_square_call(&enemy->motion.motion);
  if ((!r501_four_native_receiver(enemy) && !r600) || !player ||
      !registered_player_take(enemy, &enemy->hitareas.units[0], player, r600 ? 0x20d : gh_r506_native_resource(&enemy->motion.motion.b)?0x213:0x217))
    return 0;
  const uint8_t *p = enemy->entry.object.view.bytes, *body = enemy->hitareas.units[0].bytes;
  /* 3BC7D0: first Give07 is3; native aliases4/10 publish4 with CORE64.
  * Authenticate the real published player Take rather than forcing power3. */
  const unsigned power = word(body + 0x4c), skill = word(player->bytes + 0x5e8);
  return (r600||gh_r501_combat_pair(&enemy->motion.motion, p)) && word(body + 0x44) == 0x70064u &&
         (power == 3 || (power == 4 && (skill == 4 || skill == 10))) &&
         word(player->bytes + 0x2f4) == 0x10b00u && !(word(p + 0x16d0) & 0x846020u) &&
         !(word(p + 0x16d4) & 0x180040u) && isfinite(number(p + 0x1740)) && number(p + 0x1740) <= 0 &&
         isfinite(number(p + 0x1734)) && number(p + 0x1734) <= 0;
}
#include "game_actor_motion_r700_wave_take19.h"
/* 20A178 belongs to cEm00, not to a single navigation/attack family.
 * The original issued own C1 and registered MD2 owner are retained across
 * the debit, when the packed action has already become0301. */
static int r700_em26_melee19_receiver(const gh_enemy_actor *enemy)
{
  if (!enemy || enemy->stage != 13 || !enemy->entry.b.init)
    return 0;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = enemy->entry.object.view.bytes;
  return gh_r700_em26_take19_resource(&m->b) && m->b.model == &enemy->entry.initialize.model.model &&
         m->b.model->motion_owner == m &&
         (owned_reaction_invocation_flags(enemy,0x42u)||gh_r700_em0f_throw_issued_call(m)) &&
         !m->start_frame_bits && p[0x17c3] <= 1 && !word(p + 0x700) && !word(p + 0x704) &&
         !enemy->timers.held && !enemy->timers.loose && !enemy->timers.room_weapon_handle &&
         !enemy->timers.room_weapon_factory && !enemy->timers.room_weapon_stage &&
         !enemy->timers.room_weapon_drop_stage;
}
/* Original logical20D uses physicalEM76/MD1, not EM1E. Authenticate
 * that registered owner before selecting the shared cEm00 Take19 route;
 * navigation and attack families do not change the receiver's identity. */
static int r700_em0d_melee19_receiver(const gh_enemy_actor *enemy)
{
  if (!enemy || enemy->stage != 13 || !enemy->entry.b.init)
    return 0;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = enemy->entry.object.view.bytes;
  return ((gh_r700_em0d25_owner(&m->b) && gh_r702_md2_binding(&m->b)) ||
          gh_r700_em24_recovery_binding(&m->b)) &&
         m->b.model == &enemy->entry.initialize.model.model && m->b.model->motion_owner == m &&
         owned_reaction_invocation_flags(enemy, 0x42u) && !m->start_frame_bits && p[0x17c3] <= 1 &&
         !word(p + 0x700) && !word(p + 0x704) && !enemy->timers.held && !enemy->timers.loose &&
         !enemy->timers.room_weapon_handle && !enemy->timers.room_weapon_factory &&
         !enemy->timers.room_weapon_stage && !enemy->timers.room_weapon_drop_stage;
}
static int gh_r702_19_receiver(const gh_enemy_actor *enemy)
{
  if(r700_em0d_melee19_receiver(enemy))return 1;
  if(r700_em26_melee19_receiver(enemy))return 1;
  if(r600_jump_take19_receiver(enemy))return 1;
  if(r501_four_native_receiver(enemy))return 1;
  if (r600_md4_melee19_receiver(enemy)||r600_em01_melee19_receiver(enemy)||r605_em11_melee19_receiver(enemy)||r802_melee19_receiver(enemy))return 1;
  if (gh_stage7_native19_receiver(enemy) || r805_melee19_receiver(enemy) || r803_em2c_melee19_receiver(enemy))
    return 1;
  if (!enemy || enemy->stage != 13 || !enemy->entry.b.work || !enemy->entry.b.init)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_model *model = &e->initialize.model.model;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = e->object.view.bytes;
  /* The last original EMS is EM09, not EM1E. A02 keeps3418 at blend0. */
  if (gh_r702_em09_binding(&m->b)) {
    return p && e->object.view.size >= 0x1978 && m->b.model == model && model->motion_owner == m &&
           !p[0x622] && p[0x17b8] == 2 && p[0x17bd] >= 1 && p[0x17bd] <= 2 && !p[0x17c3] &&
           owned_reaction_invocation(enemy) && !m->start_frame_bits && !m->flags &&
           ((!m->blend_frames && gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x3418)) ||
            (m->blend_frames == 10 &&
             (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x3428) ||
              gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x34f4) ||
              gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x34fc)))) &&
           !word(p + 0x6e4) && !word(p + 0x6e8) && !word(p + 0x6ec) && !word(p + 0x6f0) &&
           !word(p + 0x700) && !word(p + 0x704) && !word(p + 0x708) && !enemy->timers.held &&
           !enemy->timers.loose && !enemy->timers.room_weapon_handle &&
           !enemy->timers.room_weapon_factory && !enemy->timers.room_weapon_stage &&
           !enemy->timers.room_weapon_drop_stage;
  }
  if (!p || e->object.view.size < 0x1978 || m->b.model != model || model->motion_owner != m ||
      !gh_r702_native_binding(&m->b) || p[0x622] ||
      p[0x17b8] !=
          ((gh_r702_em25_binding(&m->b) || (gh_r702_plain_binding(&m->b) && word(p + 0x564) == 0x201))
               ? 1u
               : 2u) ||
      p[0x17bd] < 1 || p[0x17bd] > 2 || p[0x17c3] > 1 ||
      (!owned_reaction_invocation(enemy) && !gh_r702_md0_evade_pair(m)) ||
      ((m->start_frame_bits || m->flags != 2u * p[0x17c3]) && !gh_r702_md0_evade_pair(m)) ||
      word(p + 0x6e4) || word(p + 0x6e8) || word(p + 0x6ec) || word(p + 0x6f0) || word(p + 0x700) ||
      word(p + 0x704) || word(p + 0x708) || enemy->timers.loose || enemy->timers.room_weapon_handle ||
      enemy->timers.room_weapon_factory || enemy->timers.room_weapon_stage ||
      enemy->timers.room_weapon_drop_stage)
    return 0;
  if (gh_r702_md2_binding(&m->b))
    return !enemy->timers.held &&
           (gh_r702_back_chase_pair(m,NULL) || r702_md2_take19_melee_pair(m) || r702_md2_take19_grab_pair(m) || r702_md2_take19_wait_pair(m,0x6b00) ||
            (m->blend_frames == 10 && (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x828) ||
                                       gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x830) ||
                                       gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x840) ||
                                       gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x84c) ||
                                       gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x854))));
  if(!enemy->timers.held && gh_r702_em1e19_locomotion(m,NULL))return 1;
  const uint8_t *r = e->resource.bytes;
  if (gh_r702_em24_binding(&m->b)) {
    if (enemy->timers.held || m->blend_frames != 10)
      return 0;
    /* The same recovery can still own the C1 after the Take changes state. */
    if (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x18dc) ||
        gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x18e4))
      return 1;
    /*234DF8: the registered EM24 grab retains its50C C1. */
    if (m->motion.offset == word(r + 0x50c) &&
        (m->sequence_offset == word(r + 0x510) || m->sequence_offset == word(r + 0x514)))
      return 1;
    static const unsigned rows[] = {0x1560, 0x1568, 0x1578, 0x1610, 0x18c4, 0x18d0};
    for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++)
      if (m->motion.offset == word(r + rows[i]) &&
          (m->sequence_offset == word(r + rows[i] + 4) ||
           (i >= 3 && m->sequence_offset == word(r + rows[i] + 8))))
        return 1;
    return 0;
  }
  if (gh_r702_em25_binding(&m->b))
    return !enemy->timers.held &&
           (gh_r702_em25_navigation_call(m) || gh_r702_em25_pair(m) ||
            /*23547C: EM25 far grab windup still owns1494/1498 or149C.
             * Only the pre-capture4B00 phase is accepted, never a borrowed player. */
            r702_em25_far_grab_call(m) ||
            (m->blend_frames == 5 &&
             ((m->motion.offset == word(r + 0x3cb8) && m->sequence_offset == word(r + 0x3cbc)) ||
              (m->motion.offset == word(r + 0x3cc0) && m->sequence_offset == word(r + 0x3cc4)))));
  if (gh_r702_armed_binding(&m->b)) {
    const gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon(&enemy->timers);
    gh_object_view weapon;
    if (p[0x17bd] != 2 || !enemy->timers.held || !gh_registered_equipment_owner(e, held, 0x361) ||
        !gh_registered_equipment_resource(held->weapon, &weapon))
      return 0;
    if(r702_armed_take19_navigation(m,NULL))return 1;
    if(r702_armed_turn_before_sweep_pair(m))return 1;
    if(gh_r702_201_recovery_pair(m,0x6c00))return 1;
    /*2338DC/233A80: original OM361 sweep474/4A4 uses blend3,
     *start0 andT1=0/release1. Keep the held-owner/resource checks above;
     *the issued C1 remains authoritative after Take19 changes the state. */
    if (m->blend_frames == 3 && gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) &&
        (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x474) ||
         gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x4a4)))
      return 1;
    /*2147D0: keep the genuine OM361 owner and its side-step pair. */
    if (m->blend_frames == 10 &&
        ((m->motion.offset == word(r + 0x464) && m->sequence_offset == word(r + 0x468)) ||
         (m->motion.offset == word(r + 0x46c) && m->sequence_offset == word(r + 0x470))))
      return 1;
    return (m->blend_frames == 5 && m->motion.offset == word(r + 0x4c0) &&
            (m->sequence_offset == word(r + 0x4c4) || m->sequence_offset == word(r + 0x4c8))) ||
           (m->blend_frames == 2 &&
            ((m->motion.offset == word(r + 0x4cc) && m->sequence_offset == word(r + 0x4d0)) ||
             (m->motion.offset == word(r + 0x4e0) && m->sequence_offset == word(r + 0x4e4))));
  }
  if (!gh_r702_plain_binding(&m->b) || enemy->timers.held)
    return 0;
  if(gh_r702_md0_evade_pair(m))return 1;
  if(gh_r702_plain19_locomotion(m))return 1;
  if(m->blend_frames!=10)return 0;
  static const unsigned rows[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac, 0x21c, 0x22c, 0x1fc};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++)
    if (m->motion.offset == word(r + rows[i]) &&
        (m->sequence_offset == word(r + rows[i] + 4) || m->sequence_offset == word(r + rows[i] + 8)))
      return 1;
  return 0;
}
/* R803's exchanged MD2 shares the queued navigation handoff, but
 * keeps its EM44 occurrence/mirror and10A8/10B0 native receipt. */
static int r803_em2c_queued_idle19(const gh_enemy_actor *enemy)
{
  if (!enemy)
    return 0;
  const gh_actor_motion *m = &enemy->motion.motion;
  if (!gh_r803_em2c_take19_binding(&m->b) || m->b.model != &enemy->entry.initialize.model.model ||
      !m->bound || !m->complete || !m->sequence_valid || m->start_frame_bits || m->blend_frames != 10 ||
      !owned_reaction_invocation(enemy))
    return 0;
  const uint8_t *p = enemy->entry.object.view.bytes;
  const unsigned state = half(p + 0x2f4);
  if (p[0x17c3] != 1 || m->flags != 2 || p[0x2f6] ||
      !(((state == 0x500 || state == 0x600 || state == 0x700 || state == 0x1500) && !p[0x2f7]) ||
        (state == 0x800 && p[0x2f7] <= 1) || (state == 0x900 && p[0x2f7] <= 2)) ||
      m->step_stage || m->sequence_stage || m->sequence_pending || !m->motion.frames ||
      !isfinite(m->sequence_time) || m->sequence_time < 0 || m->sequence_time >= m->motion.frames ||
      memcmp(p + 0x41c, &m->sequence_time, 4))
    return 0;
  return gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x10a8) ||
         gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x10b0);
}
static int gh_r702_19_incoming(const gh_enemy_actor *enemy)
{
  if(r700_em0d_melee19_receiver(enemy))return 1;
  if(r700_em26_melee19_receiver(enemy))return 1;
  if (r600_jump_take19_receiver(enemy)) {
    const gh_actor_motion *m = &enemy->motion.motion;
    return gh_r600_jump75_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                     m->blend_frames, m->flags);
  }
  if(r501_four_native_receiver(enemy))return gh_r501_combat_pair(&enemy->motion.motion,enemy->entry.object.view.bytes);
  if (r600_md4_melee19_receiver(enemy)) {
    const gh_actor_motion *m = &enemy->motion.motion;
    const uint8_t *p = enemy->entry.object.view.bytes;
    return r600_md4_take19_navigation(m, p) || word(p + 0x2f4) == 0x11500u;
  }
  if (r600_em01_melee19_receiver(enemy)) {
    const uint8_t *a = enemy->entry.object.view.bytes;
    return r600_em01_take19_navigation(&enemy->motion.motion,a)||word(a + 0x2f4) == 0x11500u ||
           (word(a + 0x2f4) == 0x14b00u && !a[0x53c] &&
            gh_r702_pair(&enemy->motion.motion.b, enemy->motion.motion.motion.offset,
                         enemy->motion.motion.sequence_offset, 0x50c));
  }
  if (r605_em11_melee19_receiver(enemy)) {
    const uint8_t *a = enemy->entry.object.view.bytes;
    return (word(a+0x2f4)==0x14b00u&&!a[0x53c]&&gh_r605_em11_grab_pair(&enemy->motion.motion)) ||
           word(a + 0x2f4) == 0x11500u || ((word(a + 0x2f4) == 0x16b00u || word(a + 0x2f4) == 0x16c00u) &&
                                           gh_r605_em11_wait_pair(&enemy->motion.motion));
  }
  if(r802_melee19_receiver(enemy))return gh_r802_take19_pair(&enemy->motion.motion,enemy->entry.object.view.bytes);
  if(r803_em1c_melee19_receiver(enemy))
    return gh_r803_em1c_take19_pair(&enemy->motion.motion,enemy->entry.object.view.bytes);
  if (r803_em2c_melee19_receiver(enemy))
    return r803_em2c_queued_idle19(enemy)||
           gh_r803_em2c_take19_pair(&enemy->motion.motion,enemy->entry.object.view.bytes);
  if (!gh_r702_19_receiver(enemy))
    return 0;
  const uint8_t *p = enemy->entry.object.view.bytes, *r = enemy->entry.resource.bytes;
  const gh_actor_motion *m = &enemy->motion.motion;
  /* A finished 6B/6C returns to idle before the queued hit is consumed.
   * Unlike an attack, these recovery sequences can have no intervals. */
  if (!word(p + 0x2f4) &&
      ((gh_r702_plain_binding(&m->b) && gh_r702_201_recovery_pair(m, 0x6c00)) ||
       (gh_r702_em24_binding(&m->b) &&
        (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x18dc) ||
         gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x18e4)))) &&
      p[0x436] == 1 && !half(p + 0x3ac) && m->motion.frames && !(m->motion.flags & 1u) &&
      number(p + 0x430) == (float)(m->motion.frames - 1) && !m->step_stage && !m->sequence_stage &&
      !m->sequence_pending && isfinite(m->sequence_time) && m->sequence_time >= 0 &&
      m->sequence_time <= number(p + 0x430) && !memcmp(p + 0x41c, &m->sequence_time, 4))
    return 1;
  if(word(p+0x2f4)==0x01014b00u&&r702_em25_far_grab_call(m))return 1;
  if (r805_melee19_receiver(enemy))
    return r805_pre_hit_motion(m, p);
  if (gh_stage7_native19_receiver(enemy)) {
    if (r701_em2a_wait_navigation19(enemy, p))
      return 1;
    if (enemy->entry.request.dependency_kind == 0x225) {
      unsigned prior = word(p + 0x2f4);
      if (half(p + 0x2f4) == 0x900 && p[0x2f6] == 1 && p[0x2f7] <= 1)
        return r701_em25_sidestep(m);
      if (prior == 0x16b00u)
        return gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x13e8) ||
               gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x13f0);
      if (prior == 0x10800u)
        return gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x3cc0);
      /*214298 ->2705D8 can restore idle before the next C1. Ordinary
       *20A394 Take19 then still sees the completed registered3CC0 turn.
       *Do not accept an unfinished turn merely because its state was cleared. */
      if (!prior && m->blend_frames == 5 && p[0x436] == 1 && !m->step_stage && !m->sequence_stage &&
          !m->sequence_pending && m->motion.frames && m->sequence_time >= m->motion.frames - 1 &&
          gh_actor_motion_matches_enemy_call(&enemy->entry, m, 0, 1, 0) &&
          gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x3cc0))
        return 1;
      if(prior==0x11500u&&gh_r702_em25_pair(m))return 1;
      /* The same registered EM25 owner also retains its native idle,
       * turn and recovery pairs. Do not shadow their shared incoming proof
       * merely because this owner reached the stage7 dispatch first. */
      return (prior == 0x1500 && gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x3c88)) ||
             gh_r702_em1e19_locomotion(m, p);
    }
    if (word(p + 0x2f4) == 0x11500 && r701_em2a_punch_pair(m))
      return 1;
    if (word(p + 0x2f4) == 0x14b00 && r701_em2a_grab_pair(m))
      return 1;
    if (enemy->entry.request.dependency_kind != 0x224)
      return p[0x2f6] == 1 && !p[0x2f7] && gh_r702_201_recovery_pair(m, half(p + 0x2f4));
    return half(p + 0x2f4) == 0x100 && p[0x2f7] == 1 &&
           ((p[0x2f6] == 1 && !m->blend_frames) || (p[0x2f6] == 3 && m->blend_frames == 10));
  }
  if (gh_r702_em09_binding(&m->b)) {
    if (!m->blend_frames)
      return word(p + 0x2f4) == 0x10100u;
    if (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x3428))
      return word(p + 0x2f4) == 0x10700u;
    return word(p + 0x2f4) == 0x16b00u || word(p + 0x2f4) == 0x16c00u;
  }
  /*21CD78's phase-one attack remains interruptible before the actual
   * Take changes1500 into0301. A completed2705D8 publication may clear
   * the selector while its same non-looping terminal C1 is still bound. */
  if (r702_md2_take19_melee_pair(m)) {
    if (word(p + 0x2f4) == 0x11500u)
      return 1;
    if (!word(p + 0x2f4) && p[0x436] && (half(p + 0x3ac) & 0x10u) && m->motion.frames &&
        !(m->motion.flags & 1u) && !m->step_stage && !m->sequence_stage && !m->sequence_pending &&
        number(p + 0x430) == (float)(m->motion.frames - 1))
      return 1;
  }
  /* The same issued MD2 chase C1 is valid in either translation direction. */
  if (gh_r702_back_chase_pair(m, p))
    return 1;
  /*214D10's original262AA8 may publish the reverse44 selector while
   *the same live sidestep84C/854 still owns its next Take. The44 handler
   *has not installed its own8FC clip yet; retain both real side variants. */
  if (gh_r702_md2_binding(&m->b) && word(p + 0x2f4) == 0x4400u && m->blend_frames == 10 &&
      (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x84c) ||
       gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x854)) &&
      !m->step_stage && !m->sequence_stage && !m->sequence_pending && m->motion.frames &&
      isfinite(m->sequence_time) && m->sequence_time >= 0 && m->sequence_time < m->motion.frames &&
      !memcmp(p + 0x41c, &m->sequence_time, 4))
    return 1;
  /*214D10 can publish idle at the exact original84C/854 wrap before
   *the pending registered Take is consumed. Preserve the completed sample. */
  if (gh_r702_md2_binding(&m->b) && !word(p + 0x2f4) && m->blend_frames == 10 &&
      (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x84c) ||
       gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x854)) &&
      (m->motion.flags & 1u) && m->motion.frames && p[0x436] && !m->step_stage && !m->sequence_stage &&
      !m->sequence_pending && m->sequence_time <= (float)(m->motion.frames - 1) &&
      m->sequence_time > (float)(m->motion.frames - 1) - m->step_dt && number(p + 0x430) > 0 &&
      number(p + 0x430) <= m->step_dt && !memcmp(p + 0x41c, &m->sequence_time, 4) && !half(p + 0x3ac))
    return 1;
  /*211C08 phase3 samples the native MD2 turn830. Once its yaw
   * reaches the original cap, phase resets to0 before828 is rebound.
   * A queued Take still belongs to that actually issued830, not828. */
  /* 2130C8 also issues this pair for MD2 approach phase one. The
   * registered resource, mirror and sampled SEQ persist through Take. */
  if (gh_r702_md2_binding(&m->b) &&
      ((!half(p + 0x2f4) && !p[0x2f7] && (p[0x2f6] == 0 || p[0x2f6] == 3)) ||
       (word(p + 0x2f4) == 0x10500u && !half(p + 0x3ac))) &&
      m->blend_frames == 10 && gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x830) &&
      !m->step_stage && !m->sequence_stage && !m->sequence_pending && isfinite(m->sequence_time) &&
      m->motion.frames && m->sequence_time >= 0 && m->sequence_time < m->motion.frames &&
      !memcmp(p + 0x41c, &m->sequence_time, 4))
    return 1;
  /*211C08 may publish15 or0700 while the same native98 idle C1
   *is still bound. Take19 retains this issued pair after the debit; the
   *caller independently certifies the actual source SEQ interval. */
  if (gh_r702_plain_binding(&m->b) && (word(p + 0x2f4) == 0x1500u || word(p + 0x2f4) == 0x700u) &&
      m->blend_frames == 10 &&
      (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x98) ||
       gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xb0)) &&
      !m->step_stage && !m->sequence_stage && !m->sequence_pending && isfinite(m->sequence_time) &&
      m->sequence_time >= 0 && m->sequence_time < m->motion.frames &&
      !memcmp(p + 0x41c, &m->sequence_time, 4))
    return 1;
  /*211C08/2705D8 may publish the next selector before its phase0
   *handler replaces MD2 idle828/830. Preserve the same sampled registered
   *C1 through queued home movement, approach/chase, turn, sidestep and melee entry.
   *The original idle remains the Take receiver until the new binding. */
  if (gh_r702_md2_binding(&m->b) && !p[0x2f6] &&
      ((half(p + 0x2f4) == 0x800 && p[0x2f7] <= 1) || (half(p + 0x2f4) == 0x900 && p[0x2f7] <= 2) ||
       ((half(p + 0x2f4) == 0x500 || half(p + 0x2f4) == 0x600 || half(p + 0x2f4) == 0x700 || half(p + 0x2f4) == 0x1500) &&
        !p[0x2f7])) &&
      m->blend_frames == 10 && !m->step_stage && !m->sequence_stage && !m->sequence_pending &&
      isfinite(m->sequence_time) && m->sequence_time >= 0 && m->motion.frames &&
      m->sequence_time < m->motion.frames && !memcmp(p + 0x41c, &m->sequence_time, 4) &&
      (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x828) ||
       gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x830)))
    return 1;
  /* 211D2C binds 828/82C and 211F2C enters idle phase one.
   * The next proximity decision can publish phase two without
   * replacing the sampled C1. Queued approaches are covered above. */
  if (gh_r702_md2_binding(&m->b) && (word(p + 0x2f4) == 0x10000u || word(p + 0x2f4) == 0x20000u) &&
      m->blend_frames == 10 && gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x828) &&
      !m->step_stage && !m->sequence_stage && !m->sequence_pending && isfinite(m->sequence_time) &&
      m->sequence_time >= 0 && m->sequence_time < m->motion.frames &&
      !memcmp(p + 0x41c, &m->sequence_time, 4))
    return 1;
  if(gh_r702_md2_binding(&m->b)&&p[0x2f6]==1&&!p[0x2f7]&&
     r702_md2_take19_wait_pair(m,half(p+0x2f4)))return 1;
  if (r702_md2_take19_grab_pair(m))
    return word(p + 0x2f4) == 0x14b00u;
  if (gh_r702_md2_binding(&m->b))
    return p[0x2f6] == 1 && ((word(p + 0x2f4) == 0x10600u &&
                              gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x840)) ||
                             (half(p + 0x2f4) == 0x900 && p[0x2f7] <= 2 &&
                              (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x84c) ||
                               gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x854))));
  if (gh_r702_em1e19_locomotion(m, p))
    return 1;
  if (gh_r702_em25_binding(&m->b) && word(p + 0x2f4) == 0x01014b00u)
    return !p[0x53c] && m->blend_frames == 10 && !m->flags && m->motion.offset == word(r + 0x1494) &&
           (m->sequence_offset == word(r + 0x1498) || m->sequence_offset == word(r + 0x149c));
  if (gh_r702_em25_binding(&m->b) && half(p + 0x2f4) == 0x800 && p[0x2f6] == 1 && p[0x2f7] <= 1)
    return m->blend_frames == 5 &&
           (m->motion.offset == word(r + 0x3cb8) || m->motion.offset == word(r + 0x3cc0));
  if (gh_r702_em24_binding(&m->b)) {
    if (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x18dc) ||
        gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x18e4))
      return (half(p + 0x2f4) == 0x6b00 || half(p + 0x2f4) == 0x6c00) && p[0x2f6] == 1 && !p[0x2f7];
    if (word(p + 0x2f4) == 0x14b00u)
      return m->blend_frames == 10 && m->motion.offset == word(r + 0x50c);
    if (half(p + 0x2f4) != 0x1500 || p[0x2f6] > 1 || p[0x2f7] > 1)
      return 0;
    if (!p[0x2f6])
      return 1;
    return m->motion.offset == word(r + 0x1610) || m->motion.offset == word(r + 0x18c4) ||
           m->motion.offset == word(r + 0x18d0);
  }
  if (gh_r702_armed_binding(&m->b)) {
    if(r702_armed_take19_navigation(m,p))return 1;
    if(word(p+0x2f4)==0x4700u&&r702_armed_turn_before_sweep_pair(m))return 1;
    if(word(p+0x2f4)==0x14700u && m->blend_frames==3 &&
       (gh_r702_pair(&m->b,m->motion.offset,m->sequence_offset,0x474)||
        gh_r702_pair(&m->b,m->motion.offset,m->sequence_offset,0x4a4)))return 1;
    if(p[0x2f6]==1 && !p[0x2f7] && gh_r702_201_recovery_pair(m,half(p+0x2f4)))return 1;
    if (half(p + 0x2f4) == 0x900 && p[0x2f6] == 1 && p[0x2f7] <= 2)
      return m->blend_frames == 10 &&
             (m->motion.offset == word(r + 0x464) || m->motion.offset == word(r + 0x46c));
    if (half(p + 0x2f4) != 0x1600 || p[0x2f7])
      return 0;
    const unsigned phase = p[0x2f6];
    return ((phase == 2 || phase == 3) && m->motion.offset == word(r + 0x4c0)) ||
           ((phase == 4 || phase == 5) && m->motion.offset == word(r + 0x4cc)) ||
           ((phase == 6 || phase == 7) && m->motion.offset == word(r + 0x4e0));
  }
  /*2147D0 completes the original looping CC/D4 sample and restores
   * idle through2705D8 before2097E0 consumes the queued Take19.
   * Keep the issued last interval and real wrapped430/end flag: idle
   * alone cannot authorize a stale sidestep C1.201 and TXE228 share it. */
  if (gh_r702_plain_binding(&m->b) && !word(p + 0x2f4) && m->blend_frames == 10 &&
      (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xcc) ||
       gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xd4)) &&
      (m->motion.flags & 1u) && m->motion.frames && p[0x436] && !m->step_stage && !m->sequence_stage &&
      !m->sequence_pending && isfinite(m->step_dt) && m->step_dt > 0 && isfinite(m->sequence_time) &&
      m->sequence_time <= (float)(m->motion.frames - 1) &&
      m->sequence_time > (float)(m->motion.frames - 1) - m->step_dt && number(p + 0x430) > 0 &&
      number(p + 0x430) <= m->step_dt && !memcmp(p + 0x41c, &m->sequence_time, 4) && !half(p + 0x3ac))
    return 1;
  if(gh_r702_md0_queued_pair(m,p)||gh_r702_md0_evade_incoming(m,p))return 1;
  if (gh_r702_plain19_navigation(m, p) || gh_r702_plain19_forward_grab(m, p))
    return 1;
  /*211C08's complete four-stage native idle/turn cycle retains98 at
   * phases1/2 andB0 at phases0/3. Phase2 precedes the turn bind; phase0
   * follows its return. Authenticate the same issued C1 and SEQ sample,
   * independently of the next AI selector, before the real Take debit. */
  if (gh_r702_plain_binding(&m->b) && !half(p + 0x2f4) && p[0x2f6] <= 3 && !p[0x2f7] &&
      m->blend_frames == 10 &&
      gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset,
                   p[0x2f6] == 1 || p[0x2f6] == 2 ? 0x98 : 0xb0) &&
      !m->step_stage && !m->sequence_stage && !m->sequence_pending && isfinite(m->sequence_time) &&
      m->sequence_time >= 0 && m->sequence_time < m->motion.frames &&
      !memcmp(p + 0x41c, &m->sequence_time, 4))
    return 1;
  /*2705D8 can publish idle before2097E0 completes the preceding
   * attack's body/Take work. Receiver admission above restricts the
   * still-live terminal C1 to its authored native pairs. */
  if (gh_r702_plain_binding(&m->b) && !word(p + 0x2f4) && m->blend_frames == 10 && p[0x436] &&
      (half(p + 0x3ac) & 0x10u) && m->motion.frames && !(m->motion.flags & 1u) &&
      number(p + 0x430) == (float)(m->motion.frames - 1))
    return 1;
  if (gh_r702_plain_binding(&m->b) && gh_r702_plain19_locomotion(m)) {
    const unsigned state = half(p + 0x2f4);
    if (state == 0x800 && !p[0x2f6] && p[0x2f7] <= 1 && m->blend_frames == 10)
      return gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xb0);
    if (p[0x2f6] != 1)
      return 0;
    if (state == 0x800)
      return p[0x2f7] <= 1 && m->blend_frames == 5;
    if (p[0x2f7] || m->blend_frames != 10)
      return 0;
    if (!state)
      return gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x98);
    return gh_r702_201_recovery_pair(m, state);
  }
  return word(p + 0x2f4) == 0x11500u;
}
static int gh_r702_19_packet(const gh_enemy_actor *enemy, const gh_title_player_view *player)
{
  if (!gh_r702_19_receiver(enemy) || !player || !player->bytes || player->size < 0x15f8)
    return 0;
  const gh_hitarea_object *b = &enemy->hitareas.units[0];
  return registered_player_take(enemy, b, player,
                                (r700_em26_melee19_receiver(enemy)||r700_em0d_melee19_receiver(enemy)) ? 0x276 :
                                r501_four_native_receiver(enemy) ? (gh_r506_native_resource(&enemy->motion.motion.b)?0x213:0x217)
                              : (r600_jump_take19_receiver(enemy)||r600_md4_melee19_receiver(enemy)||r600_em01_melee19_receiver(enemy)) ? 0x20d
                              : r605_em11_melee19_receiver(enemy)                ? 0x211
                              : r802_melee19_receiver(enemy)                     ? 0x23a
                              : r803_em2c_melee19_receiver(enemy)               ? 0x244
                                : r805_melee19_receiver(enemy)                  ? 0x24f
                                : gh_stage7_native19_receiver(enemy)            ? 0x21d
                                : gh_r702_em09_binding(&enemy->motion.motion.b) ? 0x209
                                                                                : 0x21e) &&
         word(player->bytes + 0x5e8) == 37 && half(b->bytes + 0x46) == 0x19 &&
         half(b->bytes + 0x44) == 10 && word(b->bytes + 0x4c) == 10;
}
static int gh_r702_19_post(const gh_enemy_actor *enemy, const gh_title_player_view *player)
{
  if(r702_corpse19_post(enemy,player))return 1;
  if (r700_em0d_melee19_receiver(enemy)) {
    const uint8_t *p = enemy->entry.object.view.bytes;
    const unsigned power = word(p + 0x17b4), before = word(p + 0x17ac), hp = half(p + 0x54a);
    if (!gh_r702_19_packet(enemy, player) || (power != 10 && power != 20) || !before ||
        before > half(p + 0x548) || word(p + 0x17a4) < power || word(p + 0x17a8) < power)
      return 0;
    if ((word(p + 0x2f4) == 0xa00u || word(p + 0x2f4) == 0x01006900u) && hp == before &&
        word(p + 0x17c4) == UINT32_MAX && !half(p + 0x17c8))
      return 1;
    return (word(p + 0x2f4) == 0x101u || word(p + 0x2f4) == 0x301u) &&
           hp == (before > power ? before - power : 0) && half(p + 0x17ca) == 10 &&
           word(p + 0x54c) == 0x40400000u;
  }
  if (r700_em26_melee19_receiver(enemy)) {
    const uint8_t *p = enemy->entry.object.view.bytes;
    const unsigned power = word(p + 0x17b4), before = word(p + 0x17ac), hp = half(p + 0x54a);
    if (gh_r702_19_packet(enemy, player) && word(p + 0x2f4) == 0xa00u && power == 10 && before > 0 &&
        before <= half(p + 0x548) && hp == before && word(p + 0x17c4) == UINT32_MAX && !half(p + 0x17c8))
      return 1;
    return gh_r702_19_packet(enemy, player) && word(p + 0x2f4) == 0x301u && (power == 10 || power == 20) &&
           before > 0 && before <= half(p + 0x548) && hp == (before > power ? before - power : 0) &&
           word(p + 0x17a4) >= power && word(p + 0x17a8) >= power && half(p + 0x17ca) == 10 &&
           word(p + 0x54c) == 0x40400000u;
  }
  if (!gh_r702_19_packet(enemy, player))
    return 0;
  const uint8_t *p = enemy->entry.object.view.bytes;
  const unsigned power = word(p + 0x17b4), before = word(p + 0x17ac);
  if (r803_em2c_melee19_receiver(enemy) && !r803_em1c_melee19_receiver(enemy) &&
      word(p + 0x2f4) == 0x0101u &&
      (((half(p+0x3ac)&0x100u)&&power==20)||
       (!(half(p+0x3ac)&0x12cu)&&power==10&&r803_front_native_retake_source(&enemy->entry.initialize.model.model))) && before > power &&
      before <= half(p + 0x548) && half(p + 0x54a) == before - power && half(p + 0x17ca) == 10 &&
      word(p + 0x54c) == 0x40400000u && word(p + 0x17a4) >= power && word(p + 0x17a8) >= power)
    return 1;
  /* CD00's alternate retreat has no threshold counter write. */
  if (r803_front_native_retake_source(&enemy->entry.initialize.model.model) && word(p + 0x2f4) == 0xa00u &&
      p[0x17b9] == 2 && !p[0x17ba] && !p[0x17bc] && !(half(p + 0x3ac) & 0x12cu) && power == 10 &&
      before > 10 && before <= half(p + 0x548) && half(p + 0x54a) == before && !half(p + 0x17c8) &&
      word(p + 0x17c4) == UINT32_MAX)
    return 1;
  if(r803_front_native_retake_source(&enemy->entry.initialize.model.model)&&
     word(p+0x2f4)==0x01006900u&&power==10&&before>10&&before<=half(p+0x548)&&
     half(p+0x54a)==before&&!half(p+0x17c8)&&word(p+0x17c4)==UINT32_MAX&&p[0x17bf]<=2)return 1;
  /*20DA18 can restore EM11's just-debited HP and publish0901.
   * Retain the real Take ledger, issued attack and exact counter writes. */
  if (((r605_em11_melee19_receiver(enemy)&&half(p+0x3ac)==0x20u)||
       (r600_jump_take19_receiver(enemy)&&(half(p+0x3ac)&0x24u)&&!(half(p+0x3ac)&0x108u))||
       (r702_em25_far_grab_call(&enemy->motion.motion)&&(half(p+0x3ac)&0x20u)&&!(half(p+0x3ac)&0x10cu))) && word(p + 0x2f4) == 0x901u &&
      before > 0 && before <= power && power == 10 && half(p + 0x54a) == before &&
      word(p + 0x54c) == 0x40000000u && word(p + 0x17c4) == UINT32_MAX && !half(p + 0x17c8) && !p[0x1867] &&
      half(p + 0x17ca) == 10 && word(p + 0x17a4) >= power && word(p + 0x17a8) >= power)
    return 1;
  return word(p + 0x2f4) == 0x301u && !half(p + 0x54a) && before > 0 && before <= half(p + 0x548) &&
         before <= power && power == ((half(p + 0x3ac) & 0x100u) ? 20u : 10u) &&
         word(p + 0x17a4) >= power && word(p + 0x17a8) >= power && half(p + 0x17ca) == 10 &&
         word(p + 0x54c) == 0x40400000u;
}
/*11B2E8's genuine wake kick publishes Give2A/10. It shares the
 *lethal20BC2C ->20CA90 tail with19, but430890[2A-1]=20A490 gives
 *zero initial Heat and4309F0[2A-1C]=20A578 skips power doubling. */
static int gh_r702_wake2a_packet(const gh_enemy_actor *enemy, const gh_title_player_view *player)
{
  /* Original430890[2A] and4309F0[2A] classify the player's Give,
   * independently of the receiver's runtime MD. Keep the same strict
   * registered EM1E receiver/C1 and original Take packet certificate. */
  if (!enemy || !player || !gh_r702_native_binding(&enemy->motion.motion.b) || !gh_r702_19_receiver(enemy))
    return 0;
  const gh_hitarea_object *b = &enemy->hitareas.units[0];
  /* Both 11B280 directions publish the same two Give2A packets. */
  if (!registered_player_take(enemy, b, player, 0x21e) || !player->bytes || player->size <= 0x1684)
    return 0;
  const uint32_t wake = word(player->bytes + 0x2f4);
  return (wake == 0x00010401u || wake == 0x01010401u) && wake_kick_packet(player, b, wake) &&
         word(player->bytes + 0x15f4) == 0x20u && word(player->bytes + 0x5e8) == 37;
}
static int gh_r702_wake2a_post_timer(const gh_enemy_actor *enemy, const gh_title_player_view *player,
                                    unsigned reaction_timer)
{
  const uint8_t *p = enemy->entry.object.view.bytes;
  return gh_r702_wake2a_packet(enemy, player) && word(p + 0x2f4) == 0x301u && !half(p + 0x54a) &&
         word(p + 0x17ac) > 0 && word(p + 0x17ac) <= 10 && word(p + 0x17b4) == 10 &&
         word(p + 0x17a4) >= 10 && word(p + 0x17a8) >= 10 && half(p + 0x17ca) == reaction_timer &&
         word(p + 0x54c) == 0x40400000u && gh_enemy_late_boss_19_retained(enemy, player);
}
/*HIT validates the commit before TIMERS. The original2090C4 tick
 *consumes one17CA count before24C0F0; it does not undo the debit. */
static int gh_r702_wake2a_post(const gh_enemy_actor *enemy, const gh_title_player_view *player)
{
  return gh_r702_wake2a_post_timer(enemy, player, 10);
}
/*The same committed original20BC2C/20CA90 receipt admits24C0F0.
 *Keep the real wake kick packet in this module rather than duplicating
 *its player variants, hit-area identity and paid ledger in Move. */
int gh_enemy_r702_wake2a_recoil_entry(const gh_enemy_actor *enemy, const gh_title_player_view *player)
{
  /*Only the phase12/reacted2A Move caller consumes this next-stage receipt.
  *Keep packet, source, epoch, exact HP debit and cooldown proofs intact. */
  return enemy && player && gh_r702_wake2a_post_timer(enemy, player, 9);
}
/* For Give19, CAC8 selector zero returns at CAF0..CB00 without
 * drawing. Selector two declines this Give later. D51C with 17BA
 * zero at rank one and CE78 with 17B9 zero both decline before MT.
 * Selector one would consume MT at CB18 and is separate. */
static int r803_front_retake(const gh_enemy_actor *enemy, const uint8_t *p,
                                     const gh_title_player_view *player, unsigned rank)
{
  return rank == 1 && r803_front_native_retake_source(&enemy->entry.initialize.model.model) &&
         word(p + 0x2f4) == 0x10101u &&
         (!p[0x17b9] || (p[0x17b9]==2 && !p[0x17bc] && isfinite(number(p+0x760)) &&
                         isfinite(number(p+0x5a8)))) && !p[0x17ba] && p[0x17bb] == 1 &&
         (p[0x17bc] == 0 || p[0x17bc] == 2) && !(half(p + 0x3ac) & 0x12cu) &&
         !enemy->entry.b.init->heat[0x10] && !word(player->bytes + 0x5fc);
}
static gh_actor_motion_status gh_r702_hit19(gh_enemy202_hit_call *call, gh_enemy_actor *enemy,
                                            const gh_title_player_view *player, unsigned rank,
                                            uint32_t *frontier)
{
  const unsigned effect=half(enemy->hitareas.units[0].bytes+0x46);
  const int wake2a=effect==0x2a&&gh_r702_wake2a_packet(enemy,player);
  if (!rank || rank > 5 || (!wake2a&&!gh_r702_19_packet(enemy, player)))
    return stop(frontier, 0x20a178);
  uint8_t *p = enemy->entry.object.view.bytes;
  const gh_actor_motion *m = &enemy->motion.motion;
  /* Original20A2F8 ignores a fresh contact while the prior hit cools. */
  if (!call->phase && number(p + 0x54c) > 0)
    return GH_ACTOR_MOTION_OK;
  if (call->phase == 5)
    return call->effect == effect && call->reacted &&
      (wake2a?gh_r702_wake2a_post(enemy,player):gh_r702_19_post(enemy, player))
               ? GH_ACTOR_MOTION_OK
               : stop(frontier, 0x20a178);
  if (call->phase > 4 || call->reacted || (call->phase && call->effect != effect))
    return stop(frontier, 0x20a178);
  if (!call->phase) {
    uint16_t count = 0, flags = 0;
    const uint8_t *records = gh_twin_sample_intervals(m, p, 1, &count, &flags);
    /* The original angry C5C grab keeps behavior800000 while its
     * unamplified Take19 still debits ten. It is not armor40000;
     * preserve the shared forced100 and later clear behavior separately. */
    const int r805_angry_grab = word(p + 0x2f4) == 0x14b00u && !p[0x53c] &&
                                (gh_r805_em4f_attack_binding(&m->b) || gh_r702_md2_binding(&m->b)) &&
                                m->blend_frames == 10 && !m->flags && owned_reaction_invocation(enemy) &&
                                m->motion.offset == word(m->b.resource + 0xc5c) &&
                                (m->sequence_offset == word(m->b.resource + 0xc60) ||
                                 m->sequence_offset == word(m->b.resource + 0xc64)) &&
                                (word(p + 0x16d0) & 0x846020u) == 0x800000u;
    /* EM1D3C4's original SEQ1F0240 has zero interval records.
     * The exact completed idle C1 still takes20A178 normally; a null
     * interval pointer is the empty authored track, not missing ownership. */
    const int r701_empty_idle =
        r701_em2a_wait_navigation19(enemy, p) && !word(p + 0x2f4) &&
        gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x3c4) && m->blend_frames == 10 &&
        p[0x436] && !(m->motion.flags & 1u) && m->sequence_time == (float)(m->motion.frames - 1) &&
        m->sequence_offset + 24 <= m->b.resource_bytes && !half(m->b.resource + m->sequence_offset + 18) &&
        !count && !flags && !half(p + 0x3ac);
    const int wave0d = r700_em0d_melee19_receiver(enemy);
    /* Original20D selector profile: CAC8=0,D398=0,CD00=2,D140=1.
     * Preserve the existing original D140 task continuation, including
     * both threshold/facing draws and any suspended274238 sound. */
    /* The registered EM24 uses these same original selectors at every
     * rank.20D234's five-way threshold is not a rank-one receiver gate. */
    if (wave0d &&
        ((rank != 1 && !gh_r700_em24_recovery_binding(&m->b)) || p[0x17bc] || p[0x17ba] || p[0x17b9] != 2 ||
         p[0x17bb] != 1 || p[0x17bd] != (gh_r700_em24_recovery_binding(&m->b) ? 1u : 2u) ||
         !isfinite(number(p + 0x760)) || !isfinite(number(p + 0x5a8))))
      return stop(frontier, 0x20d140);
    const int wave26 = r700_em26_melee19_receiver(enemy);
    /* Native CAC8(+17BC), D398(+17BA) and D140(+17BB) use
     * selector zero. CD00(+17B9) uses selector two; retain its real
     * angle/rate/rank-dependent MT probe after the native debit. */
    const int wave20f = wave26 && word(p + 0x564) == 0x20fu;
    if (wave26 &&
        (p[0x17bc] || p[0x17b9] != (wave20f ? 0u : 2u) || p[0x17bb] || p[0x17ba] ||
         p[0x17bd] != (wave20f ? 2u : 1u) || !isfinite(number(p + 0x760)) || !isfinite(number(p + 0x5a8))))
      return stop(frontier, 0x20cd00);
    if (!gh_r702_19_incoming(enemy) || (!records && !r701_empty_idle) || !isfinite(m->sequence_time) ||
        !isfinite(m->sequence_window) || m->sequence_window < 0 ||
        (!r701_empty_idle &&
         gh_actor_sequence_interval_mask(records, count, m->sequence_time, m->sequence_window) != flags) ||
        (flags & (r600_jump_take19_receiver(enemy) ? 0x08u
                  : (r605_em11_melee19_receiver(enemy) && flags == 0x20u) ||
                          (word(p + 0x2f4) == 0x01014b00u && r702_em25_far_grab_call(m) && (flags & 0x20u))
                      ? 0x0cu
                      : 0x2cu)) ||
        !half(p + 0x54a) || half(p + 0x54a) >= 0x8000 || p[0x17bd] > 2 ||
        (word(p + 0x16d0) & (r805_angry_grab ? 0x046020u : 0x846020u)) ||
        (word(p + 0x16d4) & 0x04140040u) || !isfinite(number(p + 0x770)) || number(p + 0x770) > 0 ||
        !isfinite(number(p + 0x54c)) || number(p + 0x54c) > 0 || !isfinite(number(p + 0x1734)) ||
        number(p + 0x1734) > 0 || !isfinite(number(p + 0x1740)) || number(p + 0x1740) > 0 ||
        !isfinite(number(p + 0x17cc)) || number(p + 0x17cc) > 0)
      return stop(frontier, 0x20a394);
    /*20A348 may clear authored100 before20A4CC. No armor-forced100 arm
   * is admitted by this shortest real lethal path. Preview before mutation. */
    if (half(p + 0x17ca))
      flags &= (uint16_t)~0x100u;
    int32_t prospective = 0;
    const int32_t power = !wake2a&&(flags & 0x100u) ? 20 : 10;
    gh_actor_motion_status st =
        prospective_player_power_0028fb88(p, player, enemy->entry.b.init, power, 0, &prospective, frontier);
    if (st)
      return st;
    /*20BCE8 amplified100 makes D398/CD00/D140 decline before MT.
     * Retain the exact registered EM44/22C Take19 certificate above. */
    const int native_retake = r803_front_retake(enemy, p, player, rank);
    if (prospective < (int32_t)half(p + 0x54a) && !native_retake && !wave26 && !wave0d &&
        !(r803_em2c_melee19_receiver(enemy) && !r803_em1c_melee19_receiver(enemy) && (flags & 0x100u) &&
          p[0x17bc] <= 2))
      return stop(frontier, 0x20bce8);
    /* 20A78C..20A818. This family uses dependencies below 270 and
     * committed powers of 10 or 20. Stop before consuming a hit if
     * 26ECD0 would start the separate pressure response. */
    if ((p[0x17bd] == 1 && rank >= 3) || (p[0x17bd] == 2 && rank >= 2)) {
      uint32_t points = word(p + 0x16e8);
      if ((int32_t)word(p + 0x16ec) <= 0)
        points += 20;
      if ((int32_t)points > 200)
        return stop(frontier, 0x26ecd0);
    }
    call->cleared_amplification = (uint8_t)(half(p + 0x17ca) && (half(p + 0x3ac) & 0x100u));
    put_half(p + 0x3ac, flags);
    put_half(p + 0x17ca, 10);
    call->effect = (uint16_t)effect;
    call->phase = 1;
  }
  if (call->phase == 1) {
    /*430890[19-1] ->20A470; every liveHP Take19 awards2 Heat. */
    gh_actor_motion_status st = wake2a?GH_ACTOR_MOTION_OK:gain_heat_002a9978(&enemy->entry.b, 2.0f, frontier);
    if (st)
      return st;
    call->phase = 2;
  }
  if (call->phase == 2) {
    /* 20A4CC..20A514: rank 5 awards one extra Heat instead of four. */
    if (!wake2a&&(half(p + 0x3ac) & 0x100u)) {
      gh_actor_motion_status st = gain_heat_002a9978(&enemy->entry.b, rank == 5 ? 1.0f : 4.0f, frontier);
      if (st)
        return st;
    }
    call->phase = 3;
  }
  if (call->phase == 3) {
    const unsigned power = !wake2a&&(half(p + 0x3ac) & 0x100u) ? 20u : 10u;
    put(p + 0x17ac, half(p + 0x54a));
    gh_actor_motion_status st =
        take_player_power_0028fb88(p, player, enemy->entry.b.init, (int32_t)power, 0, frontier);
    if (st)
      return st;
    if (half(p + 0x3ac) & 0x100u)
      put(p + 0x16d0, word(p + 0x16d0) & ~0x800000u);
    put(p + 0x17a4, word(p + 0x17a4) + power);
    put(p + 0x17a8, word(p + 0x17a8) + power);
    put(p + 0x17b4, power);
    put(p + 0x1940, 0xbd4ccccdu);
    /*20A6D8..20A6F8 cue override excludes this real runtime228. */
    put(p + 0x54c, 0x40400000u);
    put(p + 0x16dc, 0);
    if (((p[0x17bd] == 1 && rank >= 3) || (p[0x17bd] == 2 && rank >= 2)) && (int32_t)word(p + 0x16ec) <= 0)
      put(p + 0x16e8, word(p + 0x16e8) + 20);
    if (r700_em0d_melee19_receiver(enemy)) {
      if (half(p + 0x54a)) {
        if (!(half(p + 0x3ac) & 0x12cu) && number(p + 0x760) <= 2.3561945f && number(p + 0x5a8) >= 1.0f) {
          uint32_t draw;
          if (gh_game_mt_next_0030f348(&enemy->entry.b.init->random, &draw))
            return stop(frontier, 0x31cfe0);
          /*20CE78 selector2 uses the low four bits at rank2+,
           *and five bits at rank1. The SEQ100 check above draws neither. */
          if ((draw & (rank >= 2 ? 15u : 31u)) == 3u) {
            counter_mode(p, 0xa, 0);
            call->reacted = 1;
            call->phase = 5;
            return GH_ACTOR_MOTION_OK;
          }
        }
        int selected = 0;
        const gh_actor_motion_status status =
            original_d140_step(call, enemy, &enemy->hitareas.units[0], player, rank, &selected, frontier);
        if (status)
          return status;
        if (selected) {
          call->reacted = 1;
          return GH_ACTOR_MOTION_OK;
        }
        call->phase = 4;
      } else {
        enemy->late19.source = player;
        enemy->late19.source_bytes = player->bytes;
        enemy->late19.resource = enemy->entry.resource.source;
        enemy->late19.before = word(p + 0x17ac);
        enemy->late19.power = power;
        enemy->late19.valid = 1;
        put(p + 0x2f4, 0x301u);
        call->reacted = 1;
        call->phase = 5;
      }
      if (call->phase == 5)
        return GH_ACTOR_MOTION_OK;
    } else if (r700_em26_melee19_receiver(enemy)) {
      /*431EB0[19-1]->20CE34 and432010[19-0C]->20CE78.
       * The selector-two roll is low five bits at rank1, four at rank2+.
       * CAC8/D398 selector0 and D140 selector0 consume no random value. */
      if (p[0x17b9] && half(p + 0x54a) && !(half(p + 0x3ac) & 0x12cu) && number(p + 0x760) <= 2.3561945f &&
          number(p + 0x5a8) >= 1.0f) {
        uint32_t draw;
        if (gh_game_mt_next_0030f348(&enemy->entry.b.init->random, &draw))
          return stop(frontier, 0x31cfe0);
        if ((draw & (rank >= 2 ? 15u : 31u)) == 3u) {
          counter_mode(p, 0xa, 0);
          call->reacted = 1;
          call->phase = 5;
          return GH_ACTOR_MOTION_OK;
        }
      }
      /*20C31C..20C364 sends runtime226 to0301 even with live HP;
       * amplified/stunned20C2D4 takes the same state. Do not substitute
       * ordinary MD0's0101 or the EM76 boss's1901 death response. */
      enemy->late19.source = player;
      enemy->late19.source_bytes = player->bytes;
      enemy->late19.resource = enemy->entry.resource.source;
      enemy->late19.before = word(p + 0x17ac);
      enemy->late19.power = power;
      enemy->late19.valid = 1;
      put(p + 0x2f4, 0x301u);
      call->reacted = 1;
      call->phase = 5;
      return GH_ACTOR_MOTION_OK;
    }
    /*20B960 sees the real SEQ20 and calls20DA18 after Take19.
     *432420[19-1]->20DB14 shares the established one-in-four selector2
     *counter. A successful roll restoresHP and0901; a failed roll keeps
     *the lethal debit and proceeds through the original deadHP table. */
    /*20B960 tests24 even after lethal damage. A real flight Take19
     * calls20DA18; a failed counter reaches431520 ->20BAD4 ->0301.
     * Preserve the original MT draw and successful restored0901 branch. */
    if ((r605_em11_melee19_receiver(enemy) && half(p + 0x3ac) == 0x20u) ||
        (r600_jump_take19_receiver(enemy) && (half(p + 0x3ac) & 0x24u)) ||
        (word(p+0x2f4)==0x01014b00u&&r702_em25_far_grab_call(m)&&(half(p+0x3ac)&0x20u))) {
      int recovered = 0;
      const gh_actor_motion_status counter =
          fall_counter_0020da18(&enemy->entry, enemy, player, &recovered, frontier);
      if (counter)
        return counter;
      if (recovered) {
        call->reacted = 1;
        call->phase = 5;
        return GH_ACTOR_MOTION_OK;
      }
    }
    /* DeadHP dispatch431620[19-1] ->20BC2C ->20CA90 writes0301. */
    if(r700_em0d_melee19_receiver(enemy)&&call->phase==4){
      /* The paid debit and original probes have already completed. */
    }else if (half(p + 0x54a)) {
      const int native_retake = r803_front_retake(enemy, p, player, rank);
      if (!r803_em2c_melee19_receiver(enemy) || r803_em1c_melee19_receiver(enemy) ||
          (!(half(p + 0x3ac) & 0x100u)&&!native_retake) || p[0x17bc] > 2)
        return stop(frontier, 0x20bce8);
      if (native_retake) {
        /* 432044 -> 20CE78. After CAC8 and D398 decline, selector
         * two at rank one draws once at 20CEE8 if CD00 passes its
         * face and rate tests. The unamplified Take already checked
         * resistance, block, Heat, HP and SEQ. A miss continues to D140. */
        if (p[0x17b9] == 2 && number(p + 0x760) <= 2.3561945f && number(p + 0x5a8) >= 1.0f) {
          uint32_t draw;
          if (gh_game_mt_next_0030f348(&enemy->entry.b.init->random, &draw))
            return stop(frontier, 0x31cfe0);
          if ((draw & 31u) == 3) {
            counter_mode(p, 0xa, 0);
            call->reacted = 1;
            call->phase = 5;
            return GH_ACTOR_MOTION_OK;
          }
        }
        int selected = 0;
        gh_actor_motion_status status =
            original_d140_step(call, enemy, &enemy->hitareas.units[0], player, rank, &selected, frontier);
        if (status)
          return status;
        if (selected) {
          call->reacted = 1;
          return GH_ACTOR_MOTION_OK;
        }
      }
      /*20CAC8 selector1 draws before rejecting;100 suppresses the
       * later dodge/counter/threshold probes. Original20BDDC selects01/01. */
      if (p[0x17bc] == 1) {
        uint32_t draw;
        if (gh_game_mt_next_0030f348(&enemy->entry.b.init->random, &draw))
          return stop(frontier, 0x31cfe0);
      }
      call->phase = 4;
    } else {
      enemy->late19.source = player;
      enemy->late19.source_bytes = player->bytes;
      enemy->late19.resource = enemy->entry.resource.source;
      enemy->late19.before = word(p + 0x17ac);
      enemy->late19.power = power;
      enemy->late19.valid = 1;
      put(p + 0x2f4, 0x0301u);
      call->reacted = 1;
      call->phase = 5;
    }
  }
  if (call->phase == 4) {
    if (r700_em0d_melee19_receiver(enemy)) {
      /*431950[20D-20A]->20C484: ordinary live19 is0101. A real
       * stun or authored100 takes20C2D4->0301 before that dispatch. */
      const int launched = number(p + 0x17cc) > 0 || (half(p + 0x3ac) & 0x100u);
      if (launched) {
        /* A live amplified launch needs the same paid Take receipt as
         * the lethal route through 24F638 and its later landing. */
        enemy->late19.source = player;
        enemy->late19.source_bytes = player->bytes;
        enemy->late19.resource = enemy->entry.resource.source;
        enemy->late19.before = word(p + 0x17ac);
        enemy->late19.power = word(p + 0x17b4);
        enemy->late19.valid = 1;
        enemy->r700_wall19.valid = 0;
      }
      put(p + 0x2f4, launched ? 0x301u : 0x101u);
      call->reacted = 1;
      call->phase = 5;
      return GH_ACTOR_MOTION_OK;
    }
    if (!r803_em2c_melee19_receiver(enemy) || r803_em1c_melee19_receiver(enemy) || !half(p + 0x54a) ||
        !(((half(p + 0x3ac) & 0x100u) && word(p + 0x17b4) == 20) ||
          (rank == 1 && !(half(p + 0x3ac) & 0x12cu) && word(p + 0x17b4) == 10 &&
           r803_front_native_retake_source(&enemy->entry.initialize.model.model))) ||
        word(p + 0x17ac) != half(p + 0x54a) + word(p + 0x17b4))
      return stop(frontier, 0x20bce8);
    const gh_actor_motion_status st = first_punch_wall(enemy->b.actors, p, frontier);
    if (st)
      return st;
    put(p + 0x2f4, 0x0101u);
    call->reacted = 1;
    call->phase = 5;
  }
  return GH_ACTOR_MOTION_OK;
}

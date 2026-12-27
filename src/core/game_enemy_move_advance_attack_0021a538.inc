/* R300 AT2 physical EM0B stamp18 uses the original default200
 * selector. Validate the preceding navigation C1 at birth, then keep
 * the issued attack receipt across Give, 21FC4C and chooser tails. */
static int r300_md3_attack_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r300_street_owner(s, p) || !gh_r300_md3_attack_resource(&s->runtime.motion->b) ||
      s->pending_ai_pc != 0x21a538)
    return 0;
  if (gh_r300_md3_attack_bound(s->runtime.motion))
    return 1;
  if (half(p + 0x2f4) != 0x1500 || p[0x2f6] || p[0x2f7])
    return 0;
  if (s->substate67_stage == 161 && s->substate67_motion.active) {
    static const uint16_t rows[] = {0x1134, 0x114c, 0x1158, 0x1164};
    for (unsigned i = 0; i < 4; i++)
      if (s->reaction_resource_offset == rows[i])
        for (unsigned delta = 4; delta <= 8; delta += 4)
          if (gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion,
                                                         s->runtime.motion, rows[i], rows[i] + delta, 0, 10,
                                                         0, 1))
            return 1;
    return 0;
  }
  return (!s->substate67_stage || s->substate67_stage == 160) &&
         completed_registered_motion_call(s, 0, 10, 0) &&
         (bound_recovery_row(s, 0x10a8) || bound_recovery_row(s, 0x10b0) || bound_recovery_row(s, 0x10b8) ||
          bound_recovery_row(s, 0x10c0));
}

static int r300_245_attack_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r300_street_owner(s, p) || !gh_r300_245_resource(&s->runtime.motion->b) ||
      s->pending_ai_pc != 0x21a538)
    return 0;
  if (gh_r300_245_attack_bound(s->runtime.motion))
    return 1;
  if (half(p + 0x2f4) != 0x1500 || p[0x2f6] || p[0x2f7])
    return 0;
  if (s->substate67_stage == 161 && s->substate67_motion.active) {
    static const uint16_t rows[] = {0x93c, 0x8d8, 0x918, 0x8cc, 0x924, 0x930, 0x8f0, 0x8e4};
    for (unsigned i = 0; i < 8; i++)
      if (s->reaction_resource_offset == rows[i])
        for (unsigned delta = 4; delta <= 8; delta += 4)
          if (gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion,
                                                         s->runtime.motion, rows[i], rows[i] + delta, 0, 10,
                                                         0, 1))
            return 1;
    return 0;
  }
  return (!s->substate67_stage || s->substate67_stage == 160) &&
         completed_registered_motion_call(s, 0, 10, 0) &&
         (bound_recovery_row(s, 0x828) || bound_recovery_row(s, 0x830) || bound_recovery_row(s, 0x838) ||
          bound_recovery_row(s, 0x840));
}

static int r300_at2_attack_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r300_area2_owner(s, p) || word(p + 0x564) != 0x200 || !gh_r300_at2_resource(&s->runtime.motion->b) ||
      s->pending_ai_pc != 0x21a538)
    return 0;
  if (gh_r300_at2_attack_bound(s->runtime.motion))
    return 1;
  if (half(p + 0x2f4) != 0x1500 || p[0x2f6] || p[0x2f7])
    return 0;
  if (s->substate67_stage == 161 && s->substate67_motion.active) {
    static const uint16_t rows[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac, 0x21c};
    for (unsigned i = 0; i < 7; i++)
      if (s->reaction_resource_offset == rows[i])
        for (unsigned delta = 4; delta <= 8; delta += 4)
          if (gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion,
                                                         s->runtime.motion, rows[i], rows[i] + delta, 0, 10,
                                                         0, 1))
            return 1;
    return 0;
  }
  return (!s->substate67_stage || s->substate67_stage == 160) &&
         completed_registered_motion_call(s, 0, 10, 0) &&
         (bound_recovery_row(s, 0x98) || bound_recovery_row(s, 0xb0) || bound_recovery_row(s, 0xb8) ||
          bound_recovery_row(s, 0xc0));
}

static int r304_md0_attack_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || !s->runtime.motion || s->runtime.entry != &s->enemy->entry ||
      s->runtime.entry->object.view.bytes != p || s->runtime.entry->b.work->room != 0x304 ||
      !positive_hp(p) || !registered_unarmed_em00_choice_owner(s, p) || s->pending_ai_pc != 0x21a538)
    return 0;
  if (gh_stage2_md0_attack_bound(s->runtime.motion))
    return 1;
  if (half(p + 0x2f4) != 0x1500 || p[0x2f6] || p[0x2f7])
    return 0;
  if (s->substate67_stage == 161 && s->substate67_motion.active) {
    static const uint16_t rows[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac, 0x21c};
    for (unsigned i = 0; i < 7; i++)
      if (s->reaction_resource_offset == rows[i])
        for (unsigned delta = 4; delta <= 8; delta += 4)
          if (gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion,
                                                         s->runtime.motion, rows[i], rows[i] + delta, 0, 10,
                                                         2u * p[0x17c3], 1))
            return 1;
    return 0;
  }
  return (!s->substate67_stage || s->substate67_stage == 160) &&
         completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
         (bound_recovery_row(s, 0x98) || bound_recovery_row(s, 0xb0) || bound_recovery_row(s, 0xb8) ||
          bound_recovery_row(s, 0xc0));
}

static unsigned r302_reinforcement_attack_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !r302_reinforcement_jump_equipment(s, p) || s->pending_ai_pc != 0x21a538 || !positive_hp(p))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const unsigned family = s->runtime.entry->request.entry_number;
  if (gh_r302_reinforcement_attack_row(m))
    return family;
  if (half(p + 0x2f4) != 0x1500 || p[0x2f6] || p[0x2f7])
    return 0;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (s->substate67_stage == 161 && c->active && !c->complete) {
    static const uint16_t rows[] = {0x12c, 0x144,  0x150,  0x18c,  0x19c, 0x1ac,
                                    0x21c, 0x1134, 0x114c, 0x1158, 0x1164};
    const unsigned lo = family == 2 ? 7 : 0, hi = lo ? 11 : 7;
    for (unsigned i = lo; i < hi; i++)
      if (s->reaction_resource_offset == rows[i])
        for (unsigned d = 4; d <= 8; d += 4)
          if (gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, m, rows[i], rows[i] + d, 0,
                                                         10, 2u * p[0x17c3], 1))
            return family;
    return 0;
  }
  return (!s->substate67_stage || s->substate67_stage == 160) &&
                 (gh_r302_reinforcement_home_row(m) || gh_r302_reinforcement_approach_row(m))
             ? family
             : 0;
}
static int r300_carrier_attack_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || !s->runtime.motion || s->runtime.entry != &s->enemy->entry ||
      s->runtime.entry->object.view.bytes != p || !registered_motion(&s->runtime) || !positive_hp(p) ||
      !gh_r300_carrier_attack_resource(&s->runtime.motion->b) || s->pending_ai_pc != 0x21a538)
    return 0;
  if (gh_r300_carrier_attack_bound(s->runtime.motion))
    return 1;
  if (half(p + 0x2f4) != 0x1500 || p[0x2f6] || p[0x2f7])
    return 0;
  if (s->substate67_stage == 161 && s->substate67_motion.active) {
    static const uint16_t rows[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac, 0x21c};
    for (unsigned i = 0; i < 7; i++)
      if (s->reaction_resource_offset == rows[i])
        for (unsigned delta = 4; delta <= 8; delta += 4)
          if (gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion,
                                                         s->runtime.motion, rows[i], rows[i] + delta, 0, 10,
                                                         2u * p[0x17c3], 1))
            return 1;
    return 0;
  }
  return (!s->substate67_stage || s->substate67_stage == 160) &&
         ((completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]) &&
           (bound_recovery_row(s, 0xdc) || bound_recovery_row(s, 0xe4))) ||
          (completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
           (bound_recovery_row(s, 0x98) || bound_recovery_row(s, 0xb0) || bound_recovery_row(s, 0xb8) ||
            bound_recovery_row(s, 0xc0))) ||
          (completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) && bound_recovery_row(s, 0x10c)));
}

/* R600 REL13C8 EM0D/MD0 retains runtime201. 21A628 underflows
 * to21A654, with the original default melee resource rows. */
static int r600_em01_attack_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  const int initial =
      s && s->enemy && s->runtime.motion && s->runtime.entry == &s->enemy->entry &&
      s->runtime.motion == &s->enemy->motion.motion && s->runtime.entry->object.view.bytes == p &&
      gh_r600_initial_resource_state(&s->runtime.motion->b, 0) && word(p + 0x564) == 0x201 &&
      registered_stage6_owner(s, p) && registered_own_motion_resource(s) && !s->enemy->timers.held &&
      !s->enemy->timers.loose && !gh_enemy_timers_room_weapon(&s->enemy->timers);
  const int mount = s && s->enemy && gh_r600_mount_resource(&s->runtime.motion->b) &&
                    (word(p + 0x564) == 0x201 || word(p + 0x564) == 0x228) && registered_stage6_owner(s, p);
  if (!s || !s->enemy || s->pending_ai_pc != 0x21a538 ||
      (!mount && !initial && (word(p + 0x564) != 0x201 || !gh_r600_reinforcement_binding(&s->runtime.motion->b) ||
                  !r600_reinforcement_owner(s, p))) ||
      !positive_hp(p) || p[0x17c3] || p[0x2f7] || word(p + 0x6e4) || word(p + 0x6e8))
    return 0;
  const uint16_t rows[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac, 0x21c, 0x22c, 0x1fc};
  const unsigned state = word(p + 0x2f4), stage = s->substate67_stage;
  const int entering = half(p + 0x2f4) == 0x1500 && p[0x2f6] <= 1;
  if (entering && stage == 161 && s->substate67_motion.active) {
    for (unsigned i = 0; i < sizeof(rows) / sizeof(rows[0]); i++)
      if (s->reaction_resource_offset == rows[i])
        return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion,
                                                          s->runtime.motion, rows[i],
                                                          rows[i] + s->substate67_phase, 0, 10, 0, 1);
    return 0;
  }
  if (completed_registered_motion_call(s, 0, 10, 0) &&
      bound_attack_pair(s, rows, sizeof(rows) / sizeof(rows[0])))
    return entering || (stage >= 5 && stage <= 38) || (stage >= 164 && stage <= 167) ||
           stage == MELEE_FOLLOWUP_STAGE;
  if (state != 0x1500 || (stage && stage != 160))
    return 0;
  if (completed_registered_motion_call(s, 0, 5, 0) &&
      (bound_recovery_row(s, 0xdc) || bound_recovery_row(s, 0xe4)))
    return 1;
  return completed_registered_motion_call(s, 0, 10, 0) &&
         (bound_recovery_row(s, gh_enemy_home_row(0x201, 0, 0, 0)) ||
          bound_recovery_row(s, gh_enemy_home_row(0x201, 1, 0, 0)) || bound_recovery_row(s, 0xc0) ||
          (mount && bound_recovery_row(s, 0xb8)) ||
          /*218D30/219358 may retain the actual CC/D4 lateral approach
           * while the original common chooser switches into1500. */
          (initial &&
           (bound_recovery_row(s, 0xb8) || bound_recovery_row(s, 0xcc) || bound_recovery_row(s, 0xd4))));
}
/*437150[216-202]=21B1C8: EM16 uses the existing MD1 distance/
 *three-way melee selection, independently of pack217's MD registration. */
static int r500_em0e_attack_owner(const gh_enemy202_move *s, const uint8_t *p, int post)
{
  const gh_actor_motion *m = s ? s->runtime.motion : NULL;
  if (!s || !s->enemy || !m || s->runtime.entry != &s->enemy->entry ||
      s->runtime.entry->object.view.bytes != p || !gh_r500_em0e_attack_resource(&m->b) ||
      !registered_motion(&s->runtime) || !positive_hp(p) || s->pending_ai_pc != 0x21a538 || p[0x17c3] > 1 ||
      p[0x2f7] || word(p + 0x6ec) || word(p + 0x6f0) || word(p + 0x708) || s->runtime.timers->held ||
      s->runtime.timers->loose || gh_enemy_timers_room_weapon(s->runtime.timers))
    return 0;
  if (gh_r500_em0e_attack_row(m))
    return 1;
  if (post || half(p + 0x2f4) != 0x1500 || p[0x2f6])
    return 0;
  if (s->substate67_stage == 161 && s->substate67_motion.active) {
    static const uint16_t rows[] = {0x69c, 0x6a4, 0x6b0, 0x6dc, 0x6f4};
    for (unsigned i = 0; i < 5; i++)
      if (s->reaction_resource_offset == rows[i]) {
        const unsigned row = rows[i],
                       delta =
                           heat_category(s) == 5 && (row == 0x6a4 || row == 0x6dc || row == 0x6f4) ? 8 : 4;
        if (word(p + 0x564) == 0x24b && (row == 0x6a4 || row == 0x6b0))
          return 0;
        return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, row,
                                                          row + delta, 0, 10, 2u * p[0x17c3], 1);
      }
    return 0;
  }
  if (s->substate67_stage && s->substate67_stage != 160)
    return 0;
  if (completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]) &&
      (bound_recovery_row(s, 0x67c) || bound_recovery_row(s, 0x684)))
    return 1;
  if (!completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]))
    return 0;
  return bound_recovery_row(s, 0x648) || bound_recovery_row(s, 0x650) || bound_recovery_row(s, 0x658) ||
         bound_recovery_row(s, 0x660) || bound_recovery_row(s, 0x66c) || bound_recovery_row(s, 0x674);
}

static int r501_em16_attack_owner(const gh_enemy202_move *s, const uint8_t *p, int post_sample)
{
  /*202/203/216 share the same original MD1 attack selector and
   *completed648/650/658/660/66C/674 predecessors, independent of stamp. */
  const unsigned dep = word(p + 0x564);
  if (s->pending_ai_pc != 0x21a538 || (dep != 0x202 && dep != 0x203 && dep != 0x216) ||
      !gh_r501_em17_binding(&s->runtime.motion->b) || !registered_stage6_owner(s, p) || p[0x17c3] ||
      p[0x2f7] || word(p + 0x708) || word(p + 0x6ec) || gh_enemy_timers_weapon_kind(s->runtime.timers))
    return 0;
  if (post_sample)
    return bound_unarmed_melee_pair(s);
  if (half(p + 0x2f4) != 0x1500 || p[0x2f6] > 1)
    return 0;
  if (s->substate67_stage == 161 && s->substate67_motion.active) {
    static const uint16_t rows[] = {0x6f4, 0x6a4, 0x6b0, 0x69c, 0x6dc};
    for (unsigned i = 0; i < sizeof(rows) / sizeof(rows[0]); i++)
      if (s->reaction_resource_offset == rows[i]) {
        unsigned seq =
            rows[i] +
            ((heat_category(s) == 5 && (rows[i] == 0x6f4 || rows[i] == 0x6a4 || rows[i] == 0x6dc)) ? 8 : 4);
        return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion,
                                                          s->runtime.motion, rows[i], seq, 0, 10, 0, 1);
      }
    return 0;
  }
  if (bound_unarmed_melee_pair(s))
    return 1;
  if (p[0x2f6] || (s->substate67_stage && s->substate67_stage != 160))
    return 0;
  /* The original MD1 sidestep/retreat hands off directly to21A538.
   * Its67C/684 C1 uses blend5, unlike the six navigation predecessors.
   * Keep the exact registered call and row while selecting the attack. */
  if (completed_registered_motion_call(s, 0, 5, 0) &&
      (bound_recovery_row(s, 0x67c) || bound_recovery_row(s, 0x684)))
    return 1;
  if (!completed_registered_motion_call(s, 0, 10, 0))
    return 0;
  return bound_recovery_row(s, 0x648) || bound_recovery_row(s, 0x650) || bound_recovery_row(s, 0x658) ||
         bound_recovery_row(s, 0x660) || bound_recovery_row(s, 0x66c) || bound_recovery_row(s, 0x674);
}
/*437150[265-202]->21E3A0: one registered selector family, independent
 *of placement stamp. Every continuation authenticates its own issued C1. */
static int original_em65_attack_owner(const gh_enemy202_move *s, const uint8_t *p, int post)
{
  const gh_actor_motion *m = s->runtime.motion;
  if (!s->enemy || s->pending_ai_pc != 0x21a538 || s->runtime.entry != &s->enemy->entry ||
      m != &s->enemy->motion.motion || !gh_enemy_r704_model(m->b.model) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) || !positive_hp(p) ||
      p[0x17c3] || word(p + 0x6ec) || word(p + 0x6f0) || word(p + 0x744) || s->runtime.timers->held ||
      s->runtime.timers->loose || s->runtime.timers->room_weapon_handle)
    return 0;
  static const uint16_t rows[] = {0x37a0, 0x37d0, 0x37dc, 0x38f0, 0x38fc, 0x391c};
  const unsigned stage = s->substate67_stage;
  const int pair = completed_registered_motion_call(s, 0, 10, 0) && bound_attack_pair(s, rows, 6);
  if (post)
    return pair;
  if (half(p + 0x2f4) != 0x1500 || p[0x2f6] > 1 || p[0x2f7])
    return 0;
  if (stage == 161 && s->substate67_motion.active) {
    for (unsigned i = 0; i < 6; i++)
      if (s->reaction_resource_offset == rows[i]) {
        const unsigned delta = s->substate67_phase;
        return (delta == 4 || delta == 8) &&
               gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m,
                                                          rows[i], rows[i] + delta, 0, 10, 0, 1);
      }
    return 0;
  }
  if (p[0x2f6] || stage == 168)
    return pair;
  if (stage && stage != 160)
    return 0;
  if (pair)
    return (half(p + 0x3ac) & 0x10u) != 0;
  if (m->step_stage || m->sequence_stage || m->sequence_pending)
    return 0;
  /*226E28's actual terminal sample can select1500 without an
   *intervening idle C1. This is only a predecessor certificate;
   *post/Give/FX still require the newly issued own melee pair above. */
  if (gh_r704_ranged_issued_row(m) && r702_issued_attack_ended_sample(m, p))
    return 1;
  if (completed_registered_motion_call(s, 0, 5, 0))
    return bound_recovery_row(s, 0x3748) || bound_recovery_row(s, 0x3750) ||
           bound_recovery_row(s, 0x38d0) || bound_recovery_row(s, 0x38d8);
  return completed_registered_motion_call(s, 0, 10, 0) &&
         (bound_recovery_row(s, 0x3724) || bound_recovery_row(s, 0x3734) ||
          /*248058 has already issued the real floating idle C1 before
           *262AA8 publishes1500. Retain that call;21E3A0 still owns
           *its original one-draw normal/alternate attack table. */
          ((word(p + 0x16d4) & 0x20000000u) && bound_recovery_row(s, 0x38b8)));
}
#include "game_actor_motion_r303_em78_attack.h"
static int r303_em78_attack_owner(const gh_enemy202_move *s, const uint8_t *p, int post)
{
  const gh_actor_motion *m = s->runtime.motion;
  if (!s->enemy || s->pending_ai_pc != 0x21a538 || s->runtime.entry != &s->enemy->entry ||
      m != &s->enemy->motion.motion || !gh_enemy_r303_em78_wait_model(m->b.model) ||
      !registered_own_motion_resource(s) || !positive_hp(p) || p[0x17c3] || word(p + 0x6ec) ||
      word(p + 0x6f0) || word(p + 0x708) || gh_enemy_timers_weapon_kind(s->runtime.timers))
    return 0;
  if (post)
    return gh_r303_em78_attack_pair(m);
  if (half(p + 0x2f4) != 0x1500 || p[0x2f6] > 1 || p[0x2f7])
    return 0;
  const unsigned rows[] = {0x93c, 0x8cc, 0xcc8, 0x908, 0x930, 0x8e4, 0x200c};
  if (s->substate67_stage == 161 && s->substate67_motion.active) {
    for (unsigned i = 0; i < 7; i++)
      if (s->reaction_resource_offset == rows[i])
        return (s->substate67_phase == 4 || s->substate67_phase == 8) &&
               gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m,
                                                          rows[i], rows[i] + s->substate67_phase, 0, 10, 0,
                                                          1);
    return 0;
  }
  if (gh_r303_em78_attack_pair(m))
    return 1;
  if (p[0x2f6] || (s->substate67_stage && s->substate67_stage != 160) ||
      !completed_registered_motion_call(s, 0, 10, 0))
    return 0;
  return bound_recovery_row(s, 0x1fc8) || bound_recovery_row(s, 0x1fb0) || bound_recovery_row(s, 0x1fb8) ||
         bound_recovery_row(s, 0x2084) || bound_recovery_row(s, 0x208c) || bound_recovery_row(s, 0x2094) ||
         bound_recovery_row(s, 0x209c);
}
/* 437150 maps both native 275 and 276 to 21EBFC. Disguises use a different MD. */
static int r700_native15_owner(const gh_enemy202_move *s, const uint8_t *p, int post)
{
  if (!s || s->pending_ai_pc != 0x21a538 || !em75_76_walk_owner(s, p) || p[0x17c3] || p[0x2f7])
    return 0;
  const uint16_t rows[] = {0x22bc, 0x22c8, 0x22d4, 0x2310, 0x2318, 0x22ec, 0x2324};
  const int pair = completed_registered_motion_call(s, 0, 10, 0) && bound_attack_pair(s, rows, 7);
  if (post)
    return pair;
  if (half(p + 0x2f4) != 0x1500 || p[0x2f6] > 1)
    return 0;
  if (s->substate67_stage == 161 && s->substate67_motion.active) {
    for (unsigned i = 0; i < 7; i++)
      if (s->reaction_resource_offset == rows[i])
        return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion,
                                                          s->runtime.motion, rows[i],
                                                          rows[i] + s->substate67_phase, 0, 10, 0, 1);
    return 0;
  }
  if (p[0x2f6] || s->substate67_stage == 168)
    return pair;
  if (s->substate67_stage && s->substate67_stage != 160)
    return 0;
  if (pair)
    return 1;
  return em75_76_walk_handoff(s, p);
}
#include "game_actor_motion_r602_em64_attack.h"
static int r602_em64_attack_owner(const gh_enemy202_move *s, const uint8_t *p, int post)
{
  if (!s || !s->runtime.motion || s->pending_ai_pc != 0x21a538 || !late_boss_choice_family(s, p) ||
      !gh_r602_em64_attack_resource(&s->runtime.motion->b) || p[0x17c3] || p[0x2f7])
    return 0;
  if (post)
    return gh_r602_em64_attack_row(s->runtime.motion) != 0;
  if (half(p + 0x2f4) != 0x1500 || p[0x2f6] > 1)
    return 0;
  if (s->substate67_stage == 161 && s->substate67_motion.active) {
    const unsigned row = s->reaction_resource_offset;
    return (row == 0x328c || row == 0x32b8) && (s->substate67_phase == 4 || s->substate67_phase == 8) &&
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion,
                                                      s->runtime.motion, row, row + s->substate67_phase, 0,
                                                      10, 0, 1);
  }
  if (gh_r602_em64_attack_row(s->runtime.motion))
    return 1;
  if(!p[0x2f6]&&(!s->substate67_stage||s->substate67_stage==160)&&
     gh_r602_em64_turn_row(s->runtime.motion))return completed_interval_sample(s->runtime.motion,p,1);
  /*The shared idle toggles326C/3274 before262AA8 selects15.
   *3274 is the original56-frame loop, not a finished hurt or wait;
   *keep the real own blend10/release1 C1 until21F5A4 replaces it. */
  return !p[0x2f6] && (!s->substate67_stage || s->substate67_stage == 160) &&
         completed_registered_motion_call(s, 0, 10, 0) &&
         (bound_recovery_row(s, 0x326c) || bound_recovery_row(s, 0x3274));
}
static int r602_reverse44_owner(const gh_enemy202_move *s, const uint8_t *p, int post)
{
  if (!s || s->pending_ai_pc != 0x231ac0 || !late_boss_choice_family(s, p) ||
      !gh_r602_em64_attack_resource(&s->runtime.motion->b) || p[0x17c3] || p[0x2f7])
    return 0;
  if (post)
    return gh_r602_em64_reverse_row(s->runtime.motion) != 0;
  if (half(p + 0x2f4) != 0x4400 || p[0x2f6] > 1)
    return 0;
  if (s->substate67_stage == 161 && s->substate67_motion.active) {
    const unsigned row = s->reaction_resource_offset;
    return (row == 0x32c4 || row == 0x32d0 || row == 0x32e8 || row == 0x32f4) &&
           (s->substate67_phase == 4 || s->substate67_phase == 8) &&
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion,
                                                      s->runtime.motion, row, row + s->substate67_phase, 0,
                                                      3, 0, 1);
  }
  if (gh_r602_em64_reverse_row(s->runtime.motion))
    return 1;
  if (p[0x2f6] || (s->substate67_stage && s->substate67_stage != 160))
    return 0;
  if (gh_r602_em64_turn_row(s->runtime.motion))
    return completed_interval_sample(s->runtime.motion, p, 1);
  if (gh_r602_em64_attack_row(s->runtime.motion))
    return card_attack_ended(s->runtime.motion, p, s->runtime.motion->motion.frames, half(p + 0x3ac));
  return completed_registered_motion_call(s, 0, 10, 0) &&
         (bound_recovery_row(s, 0x326c) || bound_recovery_row(s, 0x3274) || bound_recovery_row(s, 0x33b8) ||
          bound_recovery_row(s, 0x33c0));
}
static gh_actor_motion_status advance_attack_0021a538(gh_enemy202_move *s,uint8_t *p)
{
    if(invalid_registered_motion_witness(s))return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
    enum { SELECT_ATTACK=160, OPEN_ATTACK, TRACK_ATTACK, STEP_ATTACK,
        ATTACK_ROTATION, ATTACK_TRANSLATION, FINISH_ATTACK, CHOOSE_REVERSE, ATTACK_EFFECT,
        ATTACK_FOLLOWUP=MELEE_FOLLOWUP_STAGE };
    const gh_enemy_move_actor *runtime=&s->runtime;
    gh_actor_motion *motion=runtime->motion;
    gh_game_init_state *init=runtime->entry->b.init;
    const gh_boot_work *work=runtime->entry->b.work;
    const uint32_t dependency=word(p+0x564);
    const int gate_em0a=r102_gate_em0a(work,p);
    const int east_em27=r102_east_em27(work,p);
    const int r102=(work->room==0x102&&dependency==0x200)||r102_area11_em02(work,p)||
        r102_gate_reinforcement(work,p)||gate_em0a||r102_em03_stamp8(work,p)||east_em27;
    const int r101_wave=s->enemy&&r101_arena_airborne(s->enemy)&&
        ((dependency==0x200&&(half(p+0x640)==0x16||half(p+0x640)==0x18))||
         (dependency==0x202&&half(p+0x640)==0x27)||
         (dependency==0x203&&(half(p+0x640)==0x20||half(p+0x640)==0x28)));
    const int r101=s->pending_ai_pc==0x21a538&&
        (r101_em00_stamp12(work->room,p)||r101_em00_stamp15(work->room,p)||
         r101_em02_stamp5(work->room,p)||r101_em03_stamp0(work->room,p)||r101_scenery_enemy(work,p)||r101_wave);
    const int r200_em1a=s->pending_ai_pc==0x21a538&&r200_em1a_combat_owner(s,p)&&
        ((half(p+0x2f4)==0x1500&&p[0x2f6]<=1&&!p[0x2f7])||
         (s->substate67_stage&&gh_r200_em1a_combat_row(motion,0)));
    /* 437150[(emNo-202)] selects the same 21BA1C group for
     * EM1A and the exchanged EM10 placements without a held item. */
    const int r400_melee =
        (work->room == 0x400 || r408_em1d_movement_owner(s,p)) && s->pending_ai_pc == 0x21a538 &&
        !gh_enemy_timers_weapon_kind(runtime->timers) &&
        ((word(p + 0x2f4) == 0x1500 && (registered_r400_wake_owner(s, p) || r408_em1d_movement_owner(s,p))) ||
         ((word(p + 0x2f4) == 0x11500 || (s->substate67_stage >= 5 && s->substate67_stage <= 38)) &&
          r400_strike_pair(s, p)));
    const int r203_shield15 =
        s->pending_ai_pc == 0x21a538 && r203_held_shield(s, p) && positive_hp(p) && !p[0x2f7] &&
        p[0x17c3] <= 1 &&
        ((half(p + 0x2f4) == 0x1500 && p[0x2f6] <= 1 && (!p[0x2f6] || gh_r203_shield15_pair(motion))) ||
         (((s->substate67_stage >= ATTACK_ROTATION && s->substate67_stage <= FINISH_ATTACK) ||
           s->substate67_stage == ATTACK_FOLLOWUP ||
           (s->substate67_stage >= 5 && s->substate67_stage <= 38)) &&
          gh_r203_shield15_pair(motion)));
    const unsigned r302_attack = r302_reinforcement_attack_owner(s, p);
    const int group_21ba1c = r302_attack == 2 || r300_md3_attack_owner(s, p) ||
                             (((work->room == 0x803 || work->room == 0x600) && dependency == 0x22c &&
                               mixed_attack_owner(s, p)) ||
                              (work->room == 0x600 && dependency == 0x21a &&
                               r600_reinforcement_owner(s,p) && mixed_attack_owner(s, p))) ||
                             r200_em1a || r400_melee || r203_shield15;
    /* dep0201 underflows 21A628 to the original default attack at 21A654. */
    const unsigned stamp=half(p+0x640);
    const int r200_wave=dependency==0x201&&(stamp==6||stamp==7)&&
        gh_enemy201_is_r200_entry(&runtime->entry->request,work->room)&&
        s->pending_ai_pc==0x21a538&&p[0x2f5]==0x15&&!p[0x2f7];
    /* 21A628 underflows dep0200 into the existing 21A654 default attack. */
    const int r200_em00=dependency==0x200&&gh_r200_creep05_resource(&motion->b)&&
        gh_enemy201_is_r200_entry(&runtime->entry->request,work->room)&&
        s->pending_ai_pc==0x21a538&&half(p+0x2f4)==0x1500&&p[0x2f6]<=1&&!p[0x2f7];
    const int post_sample =
        s->substate67_stage == ATTACK_ROTATION || s->substate67_stage == ATTACK_TRANSLATION ||
        s->substate67_stage == FINISH_ATTACK || s->substate67_stage == ATTACK_FOLLOWUP ||
        (s->substate67_stage >= 5 && s->substate67_stage <= 17) || s->substate67_stage == 37 ||
        s->substate67_stage == 38;
    const int r200_em0c =
        (dependency == 0x20c && stamp == 12 &&
         gh_enemy_entry_model_is_r200(&runtime->entry->initialize.model.model) &&
         s->pending_ai_pc == 0x21a538 && half(p + 0x2f4) == 0x1500 && p[0x2f6] <= 1 && !p[0x2f7]) ||
        r301_em0c_attack_owner(s, p, post_sample);
    const int r205_carrier_attack=r205_carrier_attack_owner(s,p,0);
    const int r205_carrier_post=r205_carrier_attack_owner(s,p,1);
    const int r200_alias=(dependency==0x227||dependency==0x228)&&
        gh_enemy_entry_model_is_r200(&runtime->entry->initialize.model.model)&&
        s->pending_ai_pc==0x21a538&&half(p+0x2f4)==0x1500&&p[0x2f6]<=1;
    const int r200=r200_em0c||r200_alias||r200_em1a||r200_wave||r200_em00||(gh_r200_square_resource(&motion->b)&&
        s->pending_ai_pc==0x21a538&&p[0x2f5]==0x15&&!p[0x2f7]);
    const int r105=r105_opening_enemy(work,p);
    const int arena=r103_arena_jumper(runtime->entry);
    const int r204_far_attack = s->pending_ai_pc == 0x21a538 && r204_far_exchange(s, p) &&
                                ((half(p + 0x2f4) == 0x1500 && p[0x2f6] <= 1 &&
                                  (!p[0x2f6] || gh_r204_far_exchange_attack_bound(motion))) ||
                                 (s->substate67_stage && gh_r204_far_exchange_attack_bound(motion)));
    const int arena_em27 =
        r204_far_attack ||
        (s->pending_ai_pc == 0x21a538 && !p[0x2f7] &&
         (r101_arena_em27(work, p) || (half(p + 0x2f4) == 0x1500 && p[0x2f6] <= 1 && p[0x17c3] <= 1 &&
                                       (registered_gate_unarmed(s, p) || registered_balcony_unarmed(s, p) ||
                                        registered_em27_default_placement(s, p)))));
    const int em27=dependency==0x227&&(r200_alias||r105||east_em27||r101_scenery_enemy(work,p)||arena_em27);
    const int em00_family=dependency==0x200||em27||(gh_r702_plain_binding(&motion->b)&&registered_unarmed_em00_choice_owner(s,p));
    const int boss=r103_arena_boss(runtime->entry);
    const int em14=boss&&dependency==0x214;
    const int em0f=((s->enemy&&r101_arena_em0f(s->enemy))||r700_em0f_attack_owner(s,p))&&s->pending_ai_pc==0x21a538&&!p[0x2f7];
    const int r104=(s->pending_ai_pc==0x21a538&&p[0x2f5]==0x15&&!p[0x2f7]&&
        gh_enemy203_is_r104_entry(&runtime->entry->request,work->room))||r202_melee_owner(s,p,0x15);
    const int mixed_melee=mixed_attack_owner(s,p);
    const int em42_melee=em42_attack_owner(s,p);
    const int r402_melee=r402_md0_attack_owner(s,p);
    const int r600_em01_attack=r600_em01_attack_owner(s,p);
    const int default_attack = r302_attack==1 || r300_carrier_attack_owner(s, p) ||
                               (r205_carrier_attack && dependency == 0x228) || r600_em01_attack ||
                               r402_melee || em00_family || boss || r200_wave || r200_alias;
    const int recovered_selector=(r205_carrier_attack&&dependency==0x228)||r200_em0c||r200_alias||em27||gh_r702_plain_binding(&motion->b);
    const int arena_em0a=r103_arena_em0a(runtime->entry);
    const int legacy_em0a=(dependency==0x20a&&!half(p+0x640)&&p[0x1650]==3)||gate_em0a||arena_em0a;
    const int md2_attack=r300_245_attack_owner(s,p)||
        (!legacy_em0a&&(dependency==0x20a||r702_md2_owner(s,p))&&registered_unarmed_em0a_attack(s,p));
    const int em0a=legacy_em0a||md2_attack;
    /*4398E0[21C-209] ->232010, own shield reverse1200. */
    const int r803_reverse =
        s->pending_ai_pc == 0x231ac0 && dependency == 0x21c && r203_held_shield(s, p) &&
        gh_r803_shield_binding(&motion->b) && positive_hp(p) && registered_own_motion_resource(s) &&
        !p[0x2f7] &&
        ((!s->substate67_stage && half(p + 0x2f4) == 0x4400 && p[0x2f6] <= 1 &&
          (!p[0x2f6] || (completed_registered_motion_call(s, 0, 3, 0) &&
                         bound_attack_pair(s, (const uint16_t[]){0x1200}, 1)))) ||
         (s->substate67_stage >= SELECT_ATTACK && s->substate67_stage <= FINISH_ATTACK) ||
         s->substate67_stage == CHOOSE_REVERSE || (s->substate67_stage >= 5 && s->substate67_stage <= 38));
    const int r104_wide=s->pending_ai_pc==0x232500&&dependency==0x250&&p[0x2f5]==0x45&&
        !p[0x2f7]&&gh_enemy203_is_r104_entry(&runtime->entry->request,work->room);
    const int em24_wide=r700_em24_wide_owner(s,p);
    const int r702_wide=em24_wide||r702_md2_wide_owner(s,p);
    const int wide_kick=(registered_em0a_wide_owner(runtime,p)||gate_em0a||arena_em0a||r702_wide)&&s->pending_ai_pc==0x232500;
    const int em03_45=s->pending_ai_pc==0x232500&&registered_em03_45_owner(s,p);
    const int wide_2326a0=registered_wide_002326a0(s,p);
    const int west_patrol=r100_west_em03_patrol(work,p);
    /* 21A538 groups the registered unarmed 202/203 resource selector.
     * Mode1 uses the same original call as mode6, including old-SEQ release.
     * Keep unverified mirror/weapon/variant inputs at their real boundary. */
    /*After STEP_ATTACK has returned, the original C continuation reads
     * collision/actor fields and the model tail, never the old clip bind.
     * ATTACK_EFFECT is pre-sample despite its higher enum value. */
    const int r202_escort=r202_escort_attack_owner(s,p);
    const int r700_reverse44=r700_em0f_reverse44_owner(s,p,post_sample);
    const int r602_reverse=r602_reverse44_owner(s,p,post_sample);
    const int reverse = (r602_reverse || em0a || r803_reverse || r700_reverse44) && s->pending_ai_pc == 0x231ac0;
    const int em0b=dependency==0x20b&&s->pending_ai_pc==0x21a538&&s->enemy&&
        runtime->entry==&s->enemy->entry&&motion==&s->enemy->motion.motion&&
        gh_actor_motion_r203_em0b_owner(&motion->b)&&registered_motion(runtime)&&
        registered_own_motion_resource(s)&&!s->enemy->timers.held&&!s->enemy->timers.room_weapon_handle&&
        ((half(p+0x2f4)==0x1500&&!p[0x2f7]&&p[0x2f6]<=1&&(!p[0x2f6]||r203_melee_pair(s,p)))||
         (post_sample&&r203_melee_pair(s,p)));
    const int em52=s->pending_ai_pc==0x21a538&&registered_r302_em52_owner(runtime)&&
        !word(p+0x6ec)&&!gh_enemy_timers_weapon_kind(runtime->timers)&&p[0x17c3]<=1&&
        ((half(p+0x2f4)==0x1500&&!p[0x2f7]&&p[0x2f6]<=1&&
          (!p[0x2f6]||registered_r302_em52_attack_pair(s,p)))||
         (post_sample&&registered_r302_em52_attack_pair(s,p)));
    const unsigned em08_em60=em08_em60_attack_owner(s,p,post_sample);
    const int em56=s->pending_ai_pc==0x21a538&&dependency==0x256&&
        gh_r406_ranged_binding(&motion->b)&&registered_own_motion_resource(s)&&
        half(p+0x2f4)==0x1500&&p[0x2f6]<=1&&!p[0x2f7]&&
        !runtime->timers->held&&!gh_enemy_timers_weapon_kind(runtime->timers);
    const int em1f=r703_em1f_attack_owner(s,p,post_sample);
    const int r701_em2a=r701_em2a_attack_owner(s,p,post_sample);
    const int r605_attack=r605_em11_attack_owner(s,p,post_sample);
    const int r805_attack=r805_em4f_attack_owner(s,p,post_sample);
    const int r602_attack=r602_em64_attack_owner(s,p,post_sample);
    const int r701_em26=r701_em26_attack_owner(s,p,post_sample);
    const int original_em65=original_em65_attack_owner(s,p,post_sample);
    const int native276_attack=r700_native15_owner(s,p,post_sample);
    const int r303_attack=r303_em78_attack_owner(s,p,post_sample);
    const int r702_em25=r702_em25_attack_owner(s,p,post_sample);
    const int r702_em24=r702_em24_attack_owner(s,p,post_sample);
    const int r201_attack=r201_guard_attack_owner(s,p,post_sample);
    const int canonical_post_sample =
        s->pending_ai_pc == 0x21a538 && post_sample && (r302_attack || registered_em00_motion_owner(s, p));
    const int canonical_attack =
        r302_attack || r304_md0_attack_owner(s, p) || r300_carrier_attack_owner(s, p) ||
        r300_md3_attack_owner(s, p) || r300_245_attack_owner(s, p) || r300_at2_attack_owner(s, p) ||
        r205_carrier_attack || r205_carrier_post || r201_attack || native276_attack || r303_attack || r602_attack ||
        original_em65 || r605_attack || r701_em26 || r805_attack || r702_em25 || r702_em24 || em1f ||
        mixed_melee || em42_melee || r402_melee || canonical_post_sample ||
        registered_unarmed_em00_attack(s, p);
    if(s->pending_ai_pc==0x21a538&&registered_unarmed_em00_choice_owner(s,p)&&!canonical_attack)
        return stop(s,0x21a538,GH_ACTOR_MOTION_UNSUPPORTED);
    const int registered_melee=r500_em0e_attack_owner(s,p,post_sample)||registered_em02_unarmed_melee(s,p,post_sample)||
        r501_em16_attack_owner(s,p,post_sample);
    /* A mode-one destination alone cannot authorize a stale 3AC. */
    if(!registered_melee&&s->pending_ai_pc==0x21a538&&!s->substate67_stage&&
       word(p+0x2f4)==0x1500&&unarmed_md4_counter_owner(s,p)&&bound_recovery_row(s,0x3ac))
        return stop(s,0x21a538,GH_ACTOR_MOTION_UNSUPPORTED);
    const int unarmed_attack=registered_melee||(s->pending_ai_pc==0x21a538&&
        (dependency==0x202||dependency==0x203)&&half(p+0x2f4)==0x1500&&
        p[0x2f6]<=1&&!p[0x2f7]&&!p[0x17c3]&&registered_unarmed_destination_owner(s,p));
    const int released_attack=s->enemy&&registered_released_formation_owner(s,p)&&
        s->pending_ai_pc==0x21a538&&half(p+0x2f4)==0x1500&&p[0x2f6]<=1&&!p[0x2f7];
    const int registered_devil=registered_devil_resource(s);
    const int devil222=dependency==0x222&&registered_devil&&gh_r301_devil222_resource(&motion->b);
    const int street_melee=dependency==0x221&&registered_devil&&gh_enemy_entry_r101_devil_matches(runtime->entry,p);
    const int devil=((dependency==0x220&&(work->room==0x100||registered_devil))||street_melee||devil222)&&half(p+0x2fe)==0x220&&
        half(p+0x640)==0xff&&s->pending_ai_pc==0x21a538&&(!p[0x2f7]||post_sample);
    /* A typed transform witness is authoritative even in an old admitted room.
     * Before the bind use its issued resource; thereafter retain the actual
     * 21F5A4 C1, including across a chooser which rewrites the AI state. */
    if ((runtime->entry->transform_owner ||
         gh_enemy_entry_model_is_registered(&runtime->entry->initialize.model.model)) &&
        (dependency == 0x220 || street_melee || devil222) &&
        (!registered_devil || (!post_sample && (half(p + 0x2f4) != 0x1500 || p[0x2f6] > 1 || p[0x2f7])) ||
         ((p[0x2f6] || post_sample || s->substate67_stage == ATTACK_EFFECT) &&
          !registered_devil_attack_motion(s))))
      return stop(s, 0x21a538, GH_ACTOR_MOTION_UNSUPPORTED);
    if(registered_devil&&!s->wait_resource.owner)s->wait_resource=runtime->entry->resource.source;
    uint32_t pc=0;
    if ((s->pending_ai_pc == 0x231ac0 && !reverse) ||
        (s->pending_ai_pc == 0x232500 && !wide_kick && !r104_wide && !em03_45 && !wide_2326a0) ||
        (!r600_em01_attack && !r602_reverse && !r803_reverse && !r700_reverse44 && !r701_em2a && !em08_em60 &&
         !r202_escort && !em0b && !em52 && !em56 && !r702_wide && !canonical_attack && !md2_attack &&
         !unarmed_attack && !released_attack && !r101 && !r102 && !r105 && !r200 && !r400_melee &&
         !r203_shield15 && !arena && !arena_em0a && !arena_em27 && !em0f && !boss && !devil && !r104 &&
         !r104_wide && !em03_45 && !wide_2326a0 && !west_patrol && !r100_at2_formation(work, p) &&
         !r100_at2_enemy(work, p) && !r100_at3_enemy(work, p) &&
         (work->room != 0x100 ||
          (!em00_family && !em0a && (dependency != 0x203 || half(p + 0x640) != 19)))) ||
        (!r302_attack && !r205_carrier_attack && !r205_carrier_post && !canonical_post_sample &&
         !r803_reverse && !r203_shield15 && !r200_em1a && !wide_2326a0 &&
         (word(p + 0x6ec) || gh_enemy_timers_weapon_kind(runtime->timers))))
      return stop(s, s->pending_ai_pc, GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        if(p[0x2f6]>1||(em0a&&p[0x2f7]))
            return stop(s,0x21f8f8,GH_ACTOR_MOTION_UNSUPPORTED);
        p[0x186a]=2;
        put(p+0x16d4,word(p+0x16d4)|0x400u);
        gh_actor_motion_status status=enemy_attack_record_contact_00262a10(s,p);
        if(status)return status;
        s->substate67_stage=p[0x2f6]?TRACK_ATTACK:SELECT_ATTACK;
    }
    if (s->substate67_stage == SELECT_ATTACK && wide_2326a0) {
      const unsigned heat = heat_category(s);
      uint32_t draw;
      if (!heat || heat > 5)
        return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
      put(p + 0x5f4, 0);
      put(p + 0x5f8, 1);
      put(p + 0x5fc, 0);
      put(p + 0x604, 0);
      put(p + 0x608, 0x3f800000u);
      put(p + 0x60c, 0);
      p[0x1864] = 0;
      if (gh_game_mt_next_0030f348(&init->random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      unsigned tracking;
      if ((draw & 1u) && !word(p + 0x6f0)) {
        stamp19_attack_parameters(p, 20, 0, 0x37);
        s->reaction_resource_offset = 0x1134;
        tracking = 15;
      } else {
        stamp19_attack_parameters(p, 15, 0, 0x3d);
        put(p + 0x1888, 20);
        put(p + 0x188c, 0x3e);
        s->reaction_resource_offset = 0x1158;
        tracking = 50;
      }
      static const float factor[] = {0, .75f, .8f, .9f, .9f, 1};
      fenv_t env;
      if (!set_round(&env, FE_TOWARDZERO))
        return stop(s, 0x232ef0, GH_ACTOR_MOTION_UNSUPPORTED);
      const uint32_t ticks = (uint32_t)mul((float)tracking, factor[heat]);
      if (fesetenv(&env))
        return stop(s, 0x232f80, GH_ACTOR_MOTION_CALLEE);
      put(p + 0x5f0, ticks);
      s->substate67_stage = OPEN_ATTACK;
    }
    if(s->substate67_stage==SELECT_ATTACK&&(wide_kick||r104_wide||em03_45)){
        /* 232500 selects the dependency-specific Give without drawing RNG. */
        const unsigned heat=heat_category(s);
        static const float factors[]={0,.75f,.8f,.9f,.9f,1.0f};
        fenv_t env;
        if(!heat||!set_round(&env,FE_TOWARDZERO))return stop(s,0x232ef0,GH_ACTOR_MOTION_UNSUPPORTED);
        const uint32_t tracking=(uint32_t)mul(15.0f,factors[heat]);
        if(fesetenv(&env))return stop(s,0x232f80,GH_ACTOR_MOTION_CALLEE);
        put(p+0x5f0,tracking);
        put(p+0x5f4,0);
        put(p+0x5f8,1);
        put(p+0x5fc,0);
        put(p+0x604,r104_wide?0x420c0000u:0);
        put(p+0x608,0x3f800000u);
        put(p+0x60c,0);
        p[0x1864]=0;
        if(r104_wide){
            /* Dependency 0250 uses Give45 and a 35-frame brace timer. */
            stamp19_attack_parameters(p,50,0x1b,0x45);
            s->reaction_resource_offset=0x19e8;
            s->substate67_phase=heat==5?8:4;
        } else if (em24_wide) {
          /* 439AF0[224-202] -> 232790. No hot column or random draw. */
          stamp19_attack_parameters(p, 20, 0, 0x37);
          s->reaction_resource_offset = 0x15dc;
        } else if (em03_45) {
          stamp19_attack_parameters(p, 20, 2, 0x37);
          s->reaction_resource_offset = 0x6f4;
        } else {
          stamp19_attack_parameters(p, 20, 0x29, 0x42);
          for (unsigned offset = 0x1870; offset <= 0x1884; offset += 0x14) {
            put(p + offset + 12, 0);
            put_half(p + offset + 16, 0xf6);
          }
          s->reaction_resource_offset = 0x8f0;
        }
        s->substate67_stage=OPEN_ATTACK;
    }
    if(s->substate67_stage==SELECT_ATTACK&&devil){
        const unsigned heat=heat_category(s);
        const float distance=number(word(p+0x618));
        static const uint8_t tracking[]={0,11,12,13,13,15};
        if(!heat||heat>=sizeof(tracking)||!isfinite(distance))
            return stop(s,0x21f648,GH_ACTOR_MOTION_UNSUPPORTED);
        const int close=distance<=4.0f;
        /* Both authored 0220 branches select a fixed motion without an MT draw. */
        p[0x1864]=0;
        put(p+0x5f0,tracking[heat]);put(p+0x5f4,0);put(p+0x5fc,0);
        put(p+0x604,0);put(p+0x608,0x3f800000u);put(p+0x60c,0);
        if(street_melee){
            /* 4371CC -> 21E760. One draw per attack, after fixing
             * the side from the actor's behavior word. */
            p[0x17c3]=(uint8_t)((word(p+0x16d0)>>28)&1u);
            uint32_t draw;
            if(gh_game_mt_next_0030f348(&init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            stamp19_attack_parameters(p,50,0,0x3e);
            put(p+0x187c,0);put_half(p+0x1880,0xf0);
            put(p+0x1890,0);put_half(p+0x1894,0xf0);
            s->reaction_resource_offset=close?((draw&1u)?0x1cb8:0x1c30):((draw&1u)?0x1c28:0x1cc4);
        } else if (devil222) {
          /*21E904: fixed near30/profile22/Give37, far60/profileD/Give3E.*/
          stamp19_attack_parameters(p, close ? 30 : 60, close ? 0x22 : 0xd, close ? 0x37 : 0x3e);
          if (close) {
            put(p + 0x187c, 0);
            put_half(p + 0x1880, 0xf0);
            put(p + 0x1890, 0);
            put_half(p + 0x1894, 0xf0);
          }
          s->reaction_resource_offset = close ? 0x1c70 : 0x1c44;
        } else {
          stamp19_attack_parameters(p, 40, close ? 0 : 0xd, 0x3e);
          s->reaction_resource_offset = close ? 0x1c30 : 0x1c44;
        }
        s->substate67_stage = OPEN_ATTACK;
    }
    /*437150[211-202] ->21CAD4. Near and far each consume exactly
     *one parity draw; rank5 changes only the authored sequence candidate. */
    if (s->substate67_stage == SELECT_ATTACK && native276_attack) {
      const unsigned heat = heat_category(s), flags = word(p + 0x16d4);
      const float distance = number(word(p + 0x618));
      if (!heat || heat > 5 || !isfinite(distance))
        return stop(s, 0x21ebfc, GH_ACTOR_MOTION_UNSUPPORTED);
      unsigned row, power, profile, effect;
      if (distance < 9.0f) {
        uint32_t draw;
        if (gh_game_mt_next_0030f348(&init->random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_CALLEE);
        unsigned pick = draw % 3u;
        if (flags & 0x80u) {
          if (gh_game_mt_next_0030f348(&init->random, &draw))
            return stop(s, 0x31cfe0, GH_ACTOR_MOTION_CALLEE);
          pick = (draw & 1u) ? 3 : 1;
        }
        if (flags & (0x100u | 0x10000u))
          pick = 1;
        if (flags & 0x200u)
          pick = (flags & 0x80u) ? 3 : 1;
        if (number(word(p + 0x760)) > number(0x3f490fdbu) && !(flags & 0x10380u)) {
          row = 0x2310;
          power = 30;
          profile = 0x2a;
          effect = 0x39;
        } else {
          row = pick == 0 ? 0x22bc : pick == 1 ? 0x22c8 : pick == 2 ? 0x22d4 : 0x2318;
          power = pick < 2 ? 30 : 50;
          profile = pick == 0 ? 0x27 : pick == 1 ? 0x26 : pick == 2 ? 0x28 : 0;
          effect = pick == 3 ? 0x3e : 0x38;
        }
      } else {
        row = (flags & 0x80u) ? 0x22ec : 0x2324;
        power = (flags & 0x80u) ? 50 : 30;
        profile = 10;
        effect = 0x3e;
      }
      stamp19_attack_parameters(p, power, profile, effect);
      for (unsigned off = 0x1870; off <= 0x1884; off += 0x14) {
        put(p + off + 12, distance < 9.0f && row != 0x2318 ? 0 : UINT32_MAX);
        put_half(p + off + 16, distance < 9.0f && row != 0x2318 ? 0xf5 : 0);
      }
      static const float factor[] = {0, .75f, .8f, .9f, .9f, 1};
      fenv_t env;
      if (!set_round(&env, FE_TOWARDZERO))
        return stop(s, 0x21f648, GH_ACTOR_MOTION_CALLEE);
      const uint32_t tracking = (uint32_t)mul(15.0f, factor[heat]);
      if (fesetenv(&env))
        return stop(s, 0x21f648, GH_ACTOR_MOTION_CALLEE);
      put(p + 0x5f0, tracking);
      put(p + 0x5f4, 0);
      put(p + 0x5fc, 0);
      put(p + 0x604, 0x420c0000u);
      put(p + 0x608, 0x3f800000u);
      put(p + 0x60c, 0);
      p[0x1864] = 0;
      s->reaction_resource_offset = (uint16_t)row;
      s->substate67_phase = heat == 5 && row != 0x2310 ? 8 : 4;
      s->substate67_stage = OPEN_ATTACK;
    }
    if (s->substate67_stage == SELECT_ATTACK && original_em65) {
      const unsigned heat = heat_category(s);
      uint32_t draw;
      if (!heat || heat > 5)
        return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
      if (gh_game_mt_next_0030f348(&init->random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_CALLEE);
      const unsigned pick = draw % 3u;
      const int alternate = (word(p + 0x16d4) & 0x20000000u) != 0;
      const em65_melee_row *row = &em65_melee[3u * alternate + pick];
      stamp19_attack_parameters(p, row->power, row->profile, row->effect);
      for (unsigned off = 0x1870; off <= 0x1884; off += 0x14) {
        put(p + off + 12, 0);
        put_half(p + off + 16, 0xf0);
      }
      if (!alternate && pick == 2) {
        /*21E630/21E650 call2609E0/2609F8 separately. */
        put(p + 0x1884, em65_second_37dc.profile);
        put(p + 0x1888, em65_second_37dc.power);
        put(p + 0x188c, em65_second_37dc.effect);
      }
      static const float factor[] = {0, .75f, .8f, .9f, .9f, 1};
      fenv_t env;
      if (!set_round(&env, FE_TOWARDZERO))
        return stop(s, 0x21f648, GH_ACTOR_MOTION_CALLEE);
      const uint32_t ticks = (uint32_t)mul(15.0f, factor[heat]);
      if (fesetenv(&env))
        return stop(s, 0x21f648, GH_ACTOR_MOTION_CALLEE);
      put(p + 0x5f0, ticks);
      put(p + 0x5f4, 0);
      put(p + 0x5fc, 0);
      put(p + 0x604, 0x41f00000u);
      put(p + 0x608, 0x3f800000u);
      put(p + 0x60c, 0);
      p[0x1864] = 0;
      s->reaction_resource_offset = row->motion;
      /*Original normal37D0 intentionally uses37D4 at every heat. */
      s->substate67_phase = heat == 5 && (alternate || pick != 1) ? 8 : 4;
      s->substate67_stage = OPEN_ATTACK;
    }
    if (s->substate67_stage == SELECT_ATTACK && r605_attack) {
      const float distance = number(word(p + 0x618));
      const unsigned heat = heat_category(s);
      uint32_t draw;
      if (!isfinite(distance) || distance < 0 || !heat || heat > 5)
        return stop(s, 0x21cad4, GH_ACTOR_MOTION_UNSUPPORTED);
      if (gh_game_mt_next_0030f348(&init->random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      const int near = distance < 4;
      const unsigned row = near ? ((draw & 1u) ? 0xe24 : 0xe30) : ((draw & 1u) ? 0xe00 : 0xdf4);
      stamp19_attack_parameters(p, near ? 15 : 5, near ? 2 : 0, 0x37);
      if (!near)
        put(p + 0x1884, 2);
      put(p + 0x187c, 0);
      put_half(p + 0x1880, 0xf0);
      put(p + 0x1890, 0);
      put_half(p + 0x1894, 0xf0);
      static const float factor[] = {0, .75f, .8f, .9f, .9f, 1};
      fenv_t env;
      if (!set_round(&env, FE_TOWARDZERO))
        return stop(s, 0x21f648, GH_ACTOR_MOTION_CALLEE);
      const unsigned tracking = (unsigned)mul(15, factor[heat]);
      if (fesetenv(&env))
        return stop(s, 0x21f648, GH_ACTOR_MOTION_CALLEE);
      put(p + 0x5f0, tracking);
      put(p + 0x5f4, 0);
      put(p + 0x5fc, 0);
      put(p + 0x604, 0);
      put(p + 0x608, 0x3f800000u);
      put(p + 0x60c, 0);
      p[0x1864] = 0;
      s->reaction_resource_offset = (uint16_t)row;
      s->substate67_phase = heat == 5 ? 8 : 4;
      s->substate67_stage = OPEN_ATTACK;
    }
    if (s->substate67_stage == SELECT_ATTACK && r701_em2a) {
      const unsigned heat = heat_category(s), dep = word(p + 0x564);
      const float distance = number(word(p + 0x618));
      if (!heat || heat > 5 || !isfinite(distance) || distance < 0)
        return stop(s, 0x21b1c8, GH_ACTOR_MOTION_UNSUPPORTED);
      const int near = distance < number(0x4038f5c3u);
      unsigned row = 0x6f4, delta = heat == 5 ? 8 : 4, ticks = 15, power = 20, mode = 0, effect = 0x37;
      uint32_t draw = 0;
      if (dep == 0x22a) {
        if (near)
          mode = 2;
        else {
          if (gh_game_mt_next_0030f348(&runtime->entry->b.init->random, &draw))
            return stop(s, 0x31cfe0, GH_ACTOR_MOTION_CALLEE);
          if (draw & 1u) {
            row = 0x69c;
            ticks = 50;
            power = 30;
            effect = 0x3e;
            delta = 4;
          } else
            row = 0x6dc;
        }
      } else {
        if (gh_game_mt_next_0030f348(&runtime->entry->b.init->random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_CALLEE);
        const unsigned choice = draw % 3u;
        if (near) {
          mode = 2;
          if (choice == 0)
            row = heat >= 2 ? 0x6f4 : 0x6a4;
          else if (choice == 1)
            row = 0x6a4;
          else {
            row = 0x6b0;
            ticks = 50;
            power = 60;
            effect = 0x3e;
            delta = 4;
          }
        } else {
          if (choice == 2 && heat >= 2)
            row = 0x6dc;
          else {
            row = 0x69c;
            ticks = 50;
            power = 30;
            effect = 0x3e;
            delta = 4;
          }
          /* Original216-only second draw at21B470, after the far choice. */
          if (gh_game_mt_next_0030f348(&runtime->entry->b.init->random, &draw))
            return stop(s, 0x31cfe0, GH_ACTOR_MOTION_CALLEE);
          if (draw & 1u) {
            row = 0x6d0;
            ticks = 140;
            power = 20;
            effect = 0x37;
            delta = heat == 5 ? 8 : 4;
          }
        }
      }
      stamp19_attack_parameters(p, power, mode, effect);
      static const float factors[] = {0, .75f, .8f, .9f, .9f, 1};
      fenv_t env;
      if (!set_round(&env, FE_TOWARDZERO))
        return stop(s, 0x21f648, GH_ACTOR_MOTION_CALLEE);
      const uint32_t tracking = (uint32_t)mul((float)ticks, factors[heat]);
      if (fesetenv(&env))
        return stop(s, 0x21f648, GH_ACTOR_MOTION_CALLEE);
      put(p + 0x5f0, tracking);
      put(p + 0x5f4, 0);
      put(p + 0x5fc, 0);
      put(p + 0x604, 0);
      put(p + 0x608, 0x3f800000u);
      put(p + 0x60c, 0);
      p[0x1864] = 0;
      s->reaction_resource_offset = (uint16_t)row;
      s->substate67_phase = (uint8_t)delta;
      s->substate67_stage = OPEN_ATTACK;
    }
    if (s->substate67_stage == SELECT_ATTACK && r702_em24) {
      const unsigned heat = heat_category(s);
      uint32_t draw = 0;
      if (!heat || heat > 5)
        return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
      if (!p[0x2f7] && gh_game_mt_next_0030f348(&init->random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      const int hand = p[0x2f7] || (draw & 1u);
      stamp19_attack_parameters(p, hand ? 40 : 20, hand ? 0 : 8, 0x37);
      for (unsigned off = 0x1870; off <= 0x1884; off += 0x14) {
        put(p + off + 12, hand ? 0 : UINT32_MAX);
        put_half(p + off + 16, hand ? 0xff : 0);
      }
      static const float factors[] = {0, .75f, .8f, .9f, .9f, 1};
      fenv_t env;
      if (!set_round(&env, FE_TOWARDZERO))
        return stop(s, 0x21f648, GH_ACTOR_MOTION_CALLEE);
      const uint32_t ticks = (uint32_t)mul(hand ? 20.0f : 60.0f, factors[heat]);
      if (fesetenv(&env))
        return stop(s, 0x21f648, GH_ACTOR_MOTION_CALLEE);
      put(p + 0x5f0, ticks);
      put(p + 0x5f4, 0);
      put(p + 0x5fc, 0);
      put(p + 0x604, 0);
      put(p + 0x608, 0x3f800000u);
      put(p + 0x60c, 0);
      p[0x1864] = 0;
      s->reaction_resource_offset = p[0x2f7] ? 0x18d0 : hand ? 0x18c4 : 0x1610;
      s->substate67_phase = heat == 5 ? 8 : 4;
      s->substate67_stage = OPEN_ATTACK;
    }
    if (s->substate67_stage == SELECT_ATTACK && r702_em25) {
      gh_actor_motion_status status = r702_em25_select_attack(s, p);
      if (status)
        return status;
      s->substate67_stage = OPEN_ATTACK;
    }
    if (s->substate67_stage == SELECT_ATTACK && em1f) {
      gh_actor_motion_status status = r703_em1f_select_attack(s, p);
      if (status)
        return status;
      s->substate67_stage = OPEN_ATTACK;
    }
#include "game_enemy_move_r202_escort_attack_select.inc"
    if(s->substate67_stage==SELECT_ATTACK&&em0b){
        gh_actor_motion_status status=r203_select_melee_0021d8d0(s,p);
        if(status)return status;
        s->substate67_stage=OPEN_ATTACK;
    }
    if (s->substate67_stage == SELECT_ATTACK && em08_em60) {
      const unsigned heat = heat_category(s);
      const float distance = number(word(p + 0x618));
      if (!heat || heat > 5 || !isfinite(distance) || distance < 0)
        return stop(s, 0x21a538, GH_ACTOR_MOTION_UNSUPPORTED);
      uint32_t ticks = 15;
      unsigned delta = 4, row = 0x15dc;
      stamp19_attack_parameters(p, 20, 0, 0x37);
      if (em08_em60 == 0x260) {
        uint32_t draw;
        if (gh_game_mt_next_0030f348(&init->random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        const unsigned choice = draw % 5u;
        static const uint16_t rows[] = {0x3080, 0x30cc, 0x308c, 0x30a4, 0x30b0};
        static const uint8_t tracking[] = {40, 15, 30, 30, 50};
        row = rows[choice];
        ticks = tracking[choice];
        delta = heat == 5 ? 8 : 4;
        stamp19_attack_parameters(p, 70, (choice == 1 || choice == 3) ? 0x31 : 0x30, 0x3e);
        for (unsigned off = 0x1870; off <= 0x1884; off += 0x14) {
          put(p + off + 12, 1);
          put_half(p + off + 16, 40);
        }
        if (choice == 0 || choice == 4)
          put(p + 0x1878, 0x37);
        put(p + 0x604, 0x41f00000u);
        if (heat >= 2) {
          if (gh_game_mt_next_0030f348(&init->random, &draw))
            return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
          if (!(draw & 3u) && distance < number(0x409ae148u)) {
            row = 0x30d8;
            stamp19_attack_parameters(p, 70, 0x1b, 0x45);
            for (unsigned off = 0x1870; off <= 0x1884; off += 0x14) {
              put(p + off + 12, 1);
              put_half(p + off + 16, 40);
            }
            put(p + 0x604, heat == 5 ? 0x41c80000u : 0x420c0000u);
          }
        }
      } else
        put(p + 0x604, 0);
      static const float factors[] = {0, .75f, .8f, .9f, .9f, 1.0f};
      fenv_t env;
      if (!set_round(&env, FE_TOWARDZERO))
        return stop(s, 0x21f648, GH_ACTOR_MOTION_CALLEE);
      const uint32_t scaled = (uint32_t)mul((float)ticks, factors[heat]);
      if (fesetenv(&env))
        return stop(s, 0x21f648, GH_ACTOR_MOTION_CALLEE);
      put(p + 0x5f0, scaled);
      put(p + 0x5f4, 0);
      put(p + 0x5fc, 0);
      put(p + 0x608, 0x3f800000u);
      put(p + 0x60c, 0);
      p[0x1864] = 0;
      s->reaction_resource_offset = (uint16_t)row;
      s->substate67_phase = (uint8_t)delta;
      s->substate67_stage = OPEN_ATTACK;
    }
    if(s->substate67_stage==SELECT_ATTACK&&em52){
        const unsigned heat=heat_category(s);
        if(!heat||heat>5||!s->player||!s->player->bytes||s->player->size<0x15f8)
            return stop(s,0x12c530,GH_ACTOR_MOTION_UNSUPPORTED);
        uint32_t draw;
        if(gh_game_mt_next_0030f348(&init->random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        static const uint16_t rows[]={0x2534,0x2540,0x2570,0x2564};
        s->reaction_resource_offset=rows[draw&3u];
        s->substate67_phase=(heat==5?8:4)|((draw&3u)<2?((draw&3u)+1u)<<4:0u)|(heat==5?0x40u:0u);
        stamp19_attack_parameters(p,20,0,0x37);
        put(p+0x188c,0x3e); /* 2609E0 and 2609F8 retain distinct Give kinds. */
        if(word(s->player->bytes+0x15f4)&0x1000u){
            if(gh_game_mt_next_0030f348(&init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            s->reaction_resource_offset=draw&1u?0x257c:0x2584;
            s->substate67_phase=(s->substate67_phase&~15u)|4u;
            stamp19_attack_parameters(p,5,3,0x37);
        }
        static const uint8_t tracking[]={0,37,40,45,45,50};
        put(p+0x5f0,tracking[heat]);put(p+0x5f4,0);put(p+0x5fc,0);
        put(p+0x604,0);put(p+0x608,0x3f800000u);put(p+0x60c,0);p[0x1864]=0;
        s->substate67_stage=OPEN_ATTACK;
    }
    if(s->substate67_stage==SELECT_ATTACK&&em56){
        const unsigned heat=heat_category(s);uint32_t draw;
        if(!heat||heat>5)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        if(gh_game_mt_next_0030f348(&init->random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        const unsigned choice=draw%GH_EM56_MELEE_COUNT;
        s->reaction_resource_offset=gh_em56_melee_rows[choice==4&&heat<3?2:choice];
        s->substate67_phase=(word(p+0x16d4)&0x04000000u)?8:4;
        stamp19_attack_parameters(p,40,choice==4&&heat>=3?0x11:0,choice==4&&heat>=3?0x4e:0x3e);
        if(choice==3||choice==5)put(p+0x1878,0x37);
        put(p+0x5f0,15);put(p+0x5f4,0);put(p+0x5fc,0);
        put(p+0x604,0);put(p+0x608,0x3f800000u);put(p+0x60c,0);p[0x1864]=0;
        s->substate67_stage=OPEN_ATTACK;
    }
    if (s->substate67_stage == SELECT_ATTACK && r602_reverse) {
      const unsigned heat = heat_category(s);
      const float face = number(word(p + 0x760)), side = number(word(p + 0x75c));
      if (!heat || heat > 5 || !isfinite(face) || !isfinite(side))
        return stop(s, 0x231d44, GH_ACTOR_MOTION_UNSUPPORTED);
      float target;
      if (gh_id_angle_reference_001f7d48(add(number(word(p + 0x104)), number(0x40490fdb)), &target))
        return stop(s, 0x1f7d48, GH_ACTOR_MOTION_UNSUPPORTED);
      unsigned row, shape;
      if (face > number(0x3ff5be0b)) {
        row = side > 0 ? 0x32f4 : 0x32e8;
        shape = 0x34;
      } else {
        row = side > 0 ? 0x32c4 : 0x32d0;
        shape = 0x35;
        if (gh_id_angle_reference_001f7d48(
                add(number(word(p + 0x104)), number(side > 0 ? 0x3f490fdb : 0xbf490fdb)), &target))
          return stop(s, 0x1f7d48, GH_ACTOR_MOTION_UNSUPPORTED);
      }
      put(p + 0x600, bits(target));
      put(p + 0x604, 0x41f00000u);
      put(p + 0x608, 0);
      put(p + 0x5fc, 0);
      p[0x1864] = 0;
      stamp19_attack_parameters(p, 60, shape, 0x3e);
      s->reaction_resource_offset = (uint16_t)row;
      s->substate67_phase = heat == 5 ? 8 : 4;
      s->substate67_stage = OPEN_ATTACK;
    }
    if(s->substate67_stage==SELECT_ATTACK&&reverse){
        float facing;
        if(gh_id_angle_reference_001f7d48(add(number(word(p+0x104)),3.1415927f),&facing))
            return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x600,bits(facing));
        put(p+0x604,0);
        put(p+0x608,0);
        put(p+0x5fc,0);
        p[0x1864]=0;
        /* 4398E4 selects 231BB0 for dependency 20A. 2609A8 writes
         * a1 to power and a2 to the shape in both attack records. */
        stamp19_attack_parameters(p,20,r803_reverse?9u:0u,0x3e);
        if(gh_r301_em0c_reverse44_resource(&motion->b)){
          for(unsigned off=0x1870;off<=0x1884;off+=0x14){put(p+off+12,0);put_half(p+off+16,0xf0);}
        }
        if(r803_reverse)put(p+0x604,0x41f00000u);
        s->reaction_resource_offset=r803_reverse?0x1200:0x8fc;
        s->substate67_stage=OPEN_ATTACK;
    }
    /*437150[264-202] ->21E2E4: one draw, two authored80-power boxes. */
    if (s->substate67_stage == SELECT_ATTACK && r602_attack) {
      const unsigned heat = heat_category(s);
      uint32_t draw;
      if (!heat || heat > 5)
        return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
      if (gh_game_mt_next_0030f348(&init->random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_CALLEE);
      const unsigned row = (draw & 1u) ? 0x328c : 0x32b8;
      stamp19_attack_parameters(p, 80, (draw & 1u) ? 0x33 : 0x36, 0x3e);
      static const float factors[] = {0, .75f, .8f, .9f, .9f, 1};
      fenv_t env;
      if (!set_round(&env, FE_TOWARDZERO))
        return stop(s, 0x21f648, GH_ACTOR_MOTION_CALLEE);
      const uint32_t tracking = (uint32_t)mul(15.0f, factors[heat]);
      if (fesetenv(&env))
        return stop(s, 0x21f648, GH_ACTOR_MOTION_CALLEE);
      put(p + 0x5f0, tracking);
      put(p + 0x5f4, 0);
      put(p + 0x5fc, 0);
      put(p + 0x604, 0x41f00000u);
      put(p + 0x608, 0x3f800000u);
      put(p + 0x60c, 0);
      p[0x1864] = 0;
      s->reaction_resource_offset = (uint16_t)row;
      s->substate67_phase = heat == 5 ? 8 : 4;
      s->substate67_stage = OPEN_ATTACK;
    }
    if (s->substate67_stage == SELECT_ATTACK && r701_em26) {
      const unsigned heat = heat_category(s);
      const float distance = number(word(p + 0x618));
      uint32_t draw;
      if (!heat || heat > 5 || !isfinite(distance) || distance < 0)
        return stop(s, 0x21cad4, GH_ACTOR_MOTION_UNSUPPORTED);
      if (gh_game_mt_next_0030f348(&runtime->entry->b.init->random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_CALLEE);
      const int near = distance < 4.0f;
      const unsigned row = near ? ((draw & 1u) ? 0xe24u : 0xe30u) : ((draw & 1u) ? 0xe00u : 0xdf4u);
      stamp19_attack_parameters(p, near ? 15 : 5, 2, 0x37);
      /*Far2609E0 sets the first hand shape0;2609F8 sets the second2. */
      if (!near)
        put(p + 0x1870, 0);
      for (unsigned off = 0x1870; off <= 0x1884; off += 0x14) {
        put(p + off + 12, 0);
        put_half(p + off + 16, 0xf0);
      }
      static const float factors[] = {0, .75f, .8f, .9f, .9f, 1};
      fenv_t env;
      if (!set_round(&env, FE_TOWARDZERO))
        return stop(s, 0x21f648, GH_ACTOR_MOTION_CALLEE);
      const uint32_t ticks = (uint32_t)mul(15.0f, factors[heat]);
      if (fesetenv(&env))
        return stop(s, 0x21f648, GH_ACTOR_MOTION_CALLEE);
      put(p + 0x5f0, ticks);
      put(p + 0x5f4, 0);
      put(p + 0x5fc, 0);
      put(p + 0x604, 0);
      put(p + 0x608, 0x3f800000u);
      put(p + 0x60c, 0);
      p[0x1864] = 0;
      s->reaction_resource_offset = (uint16_t)row;
      s->substate67_phase = heat == 5 ? 8 : 4;
      s->substate67_stage = OPEN_ATTACK;
    }
    if (s->substate67_stage == SELECT_ATTACK && r805_attack) {
      const unsigned heat = heat_category(s);
      uint32_t draw;
      if (!heat || heat > 5)
        return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
      if (gh_game_mt_next_0030f348(&runtime->entry->b.init->random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_CALLEE);
      const unsigned choice = dependency == 0x24f ? draw % 3u : (draw & 1u ? 0u : 1u);
      const unsigned row = choice == 0 ? 0x1f00u : choice == 1 ? 0x1ef0u : 0x1f4cu;
      stamp19_attack_parameters(p, choice == 0 ? 10 : 20, 0, choice == 0 ? 0x3d : 0x37);
      for (unsigned off = 0x1870; off <= 0x1884; off += 0x14) {
        put(p + off + 12, 0);
        put_half(p + off + 16, 0xf0);
      }
      static const float factors[] = {0, .75f, .8f, .9f, .9f, 1};
      fenv_t env;
      if (!set_round(&env, FE_TOWARDZERO))
        return stop(s, 0x21f648, GH_ACTOR_MOTION_CALLEE);
      const uint32_t tracking = (uint32_t)mul(choice == 0   ? 50.0f
                                              : choice == 1 ? 20.0f
                                                            : 60.0f,
                                              factors[heat]);
      if (fesetenv(&env))
        return stop(s, 0x21f648, GH_ACTOR_MOTION_CALLEE);
      put(p + 0x5f0, tracking);
      put(p + 0x5f4, choice == 0);
      put(p + 0x5fc, 0);
      put(p + 0x604, 0);
      put(p + 0x608, 0x3f800000u);
      put(p + 0x60c, 0);
      p[0x1864] = 0;
      s->reaction_resource_offset = (uint16_t)row;
      s->substate67_phase = heat == 5 ? 8 : 4;
      s->substate67_stage = OPEN_ATTACK;
    }
    if(s->substate67_stage==SELECT_ATTACK&&em0f){
        /* The dependency 020F case uses DB0/DB4 and fixed power 2. */
        const unsigned heat=heat_category(s);
        static const uint8_t tracking[]={0,11,12,13,13,15};
        if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x5f0,tracking[heat]);
        put(p+0x5f4,0);
        put(p+0x5fc,0);
        put(p+0x604,0);
        put(p+0x608,0x3f800000u);
        put(p+0x60c,0);
        p[0x1864]=0;
        stamp19_attack_parameters(p,2,2,0x37);
        s->reaction_resource_offset=0xdb0;
        s->substate67_stage=OPEN_ATTACK;
    }
    /*437150[278-202] ->21D420. Preserve both distance draws and
     * the independent heat>=2 overwrite decision at21D65C. */
    if (s->substate67_stage == SELECT_ATTACK && r303_attack) {
      const unsigned heat = heat_category(s);
      const float distance = number(word(p + 0x618));
      uint32_t draw;
      if (!heat || heat > 5 || !isfinite(distance))
        return stop(s, 0x21d420, GH_ACTOR_MOTION_UNSUPPORTED);
      if (gh_game_mt_next_0030f348(&init->random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_CALLEE);
      unsigned row, power = 30, shape = 0, kind = 0x3e, timed = 0;
      int32_t target = -1;
      uint16_t cue = 0;
      if (distance < 6.25f) {
        unsigned choice = draw % 3;
        row = choice == 0 ? 0x93c : choice == 1 ? 0x8cc : 0xcc8;
        if (!choice)
          shape = 2;
        if (choice == 1) {
          kind = 0x37;
          target = 0;
          cue = 0xf6;
        }
      } else {
        row = (draw & 1) ? 0x930 : 0x908;
        power = (draw & 1) ? 30 : 40;
        shape = (draw & 1) ? 12 : 0;
      }
      if (heat >= 2) {
        if (gh_game_mt_next_0030f348(&init->random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_CALLEE);
        if (draw & 1) {
          if (gh_game_mt_next_0030f348(&init->random, &draw))
            return stop(s, 0x31cfe0, GH_ACTOR_MOTION_CALLEE);
          row = (draw & 1) ? 0x8e4 : 0x200c;
          power = (draw & 1) ? 20 : 40;
          shape = (draw & 1) ? 0 : 0x29;
          kind = (draw & 1) ? 0x37 : 0x3e;
          target = 0;
          cue = 0xf6;
          timed = (draw & 1) != 0;
        }
      }
      static const float factors[] = {0, .75f, .8f, .9f, .9f, 1};
      fenv_t env;
      if (!set_round(&env, FE_TOWARDZERO))
        return stop(s, 0x21f648, GH_ACTOR_MOTION_CALLEE);
      const uint32_t tracking = (uint32_t)mul(15.0f, factors[heat]);
      if (fesetenv(&env))
        return stop(s, 0x21f648, GH_ACTOR_MOTION_CALLEE);
      put(p + 0x5f0, tracking);
      put(p + 0x5f4, timed);
      put(p + 0x5fc, 0);
      put(p + 0x604, 0);
      put(p + 0x608, 0x3f800000u);
      put(p + 0x60c, 0);
      p[0x1864] = 0;
      stamp19_attack_parameters(p, power, shape, kind);
      put(p + 0x187c, (uint32_t)target);
      put_half(p + 0x1880, cue);
      put(p + 0x1890, (uint32_t)target);
      put_half(p + 0x1894, cue);
      s->reaction_resource_offset = (uint16_t)row;
      s->substate67_phase = heat == 5 ? 8 : 4;
      s->substate67_stage = OPEN_ATTACK;
    }
    if (s->substate67_stage == SELECT_ATTACK && r500_em0e_attack_owner(s, p, 0) && dependency == 0x24b) {
      const unsigned heat = heat_category(s);
      const float distance = number(word(p + 0x618));
      if (!heat || heat > 5 || !isfinite(distance))
        return stop(s, 0x21b5c4, GH_ACTOR_MOTION_UNSUPPORTED);
      unsigned row = 0x6f4, power = 20, shape = 2, kind = 0x37, ticks = 15;
      if (!(distance < number(0x4038f5c3))) {
        uint32_t draw;
        if (gh_game_mt_next_0030f348(&init->random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        row = (draw & 1u) ? 0x69c : 0x6dc;
        shape = 0;
        if (draw & 1u) {
          power = 30;
          kind = 0x3e;
          ticks = 50;
        }
      }
      stamp19_attack_parameters(p, power, shape, kind);
      static const float factors[] = {0, .75f, .8f, .9f, .9f, 1};
      fenv_t env;
      if (!set_round(&env, FE_TOWARDZERO))
        return stop(s, 0x21f648, GH_ACTOR_MOTION_CALLEE);
      const uint32_t tracking = (uint32_t)mul((float)ticks, factors[heat]);
      if (fesetenv(&env))
        return stop(s, 0x21f648, GH_ACTOR_MOTION_CALLEE);
      put(p + 0x5f0, tracking);
      put(p + 0x5f4, 0);
      put(p + 0x5fc, 0);
      put(p + 0x604, 0);
      put(p + 0x608, 0x3f800000);
      put(p + 0x60c, 0);
      p[0x1864] = 0;
      s->reaction_resource_offset = (uint16_t)row;
      s->substate67_stage = OPEN_ATTACK;
    }
    if(s->substate67_stage==SELECT_ATTACK){
        const unsigned heat=heat_category(s);
        const float distance=number(word(p+0x618));
        if(!heat||!isfinite(distance))return stop(s,0x21b1c8,GH_ACTOR_MOTION_UNSUPPORTED);
        if(r104&&heat!=1)return stop(s,0x21def4,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_enemy_attack_selection alias_choice={0};
        if(recovered_selector){
          /*31CEF8 is the same global frame-byte stream used by235910. */
          gh_frame_random *frame = s->grab_frame_random ? s->grab_frame_random : motion->b.sequence_random;
          if (s->grab_frame_random && motion->b.sequence_random &&
              s->grab_frame_random != motion->b.sequence_random)
            return stop(s, 0x31cef8, GH_ACTOR_MOTION_ARGUMENT);
          gh_actor_motion_status status =
              r200_em0c ? gh_enemy_em0c_attack_select_0021da24(&init->random, &alias_choice, &pc)
                        : gh_enemy_attack_select_0021a654(&init->random, frame, dependency, heat, p[0x186b],
                                                          word(p + 0x618), &alias_choice, &pc);
          if (status)
            return stop(s, pc ? pc : 0x21a654, status);
        }
        uint32_t random=0;
        const int em79=em42_melee&&dependency==0x279;
        const int em79_far=em79&&!(number(word(p+0x618))<6.25f);
        if (!recovered_selector && !em79_far &&
            !(mixed_melee && (work->room == 0x506 || work->room == 0x501) && dependency != 0x20e) &&
            gh_game_mt_next_0030f348(&init->random, &random))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        const unsigned choice=random%3;
        unsigned row,power=20,shape=0,kind=0x37,tracking=15,timed=0;
        uint32_t target=UINT32_MAX;
        uint16_t cue=0;
        uint32_t speed=0x3f800000u;
        if (mixed_melee && dependency == 0x20e) {
          static const unsigned rows[] = {0x2fd4, 0x2fe0, 0x3000};
          row = rows[choice];
          shape = choice == 2 ? 2 : 0;
          power = choice == 0 ? 30 : choice == 1 ? 10 : 20;
          kind = choice == 1 ? 0x37 : 0x3e;
          tracking = choice == 0 ? 20 : choice == 1 ? 30 : 50;
        } else if (mixed_melee && !group_21ba1c && work->room != 0x803) {
          shape = 2;
          if (work->room == 0x506 || work->room == 0x501) {
            row = 0x2f60;
            kind = 0x3e;
          } else if ((random & 1u) || p[0x186b] == 3) {
            row = 0xdb0;
            power = 5;
            target = 1;
            cue = 0x20;
          } else {
            row = 0x2218;
            power = 60;
            kind = 0x38;
            target = 0;
            cue = 0x112;
          }
        } else if (em79) {
          /* 437150[279-202] ->21D75C. The long strike does not advance MT. */
          row = em79_far ? 0x908 : (random & 1u) ? 0xcc8 : 0x2018;
          power = em79_far ? 40 : 30;
          if (row == 0x2018) {
            target = 0;
            cue = 0xf6;
          } else
            kind = 0x3e;
        } else if (em42_melee && dependency == 0x244) {
          /*437150[244-202] ->21B8B0. An odd first draw owns3684;
           * only its even arm consumes the second original MT draw. */
          if (random & 1u) {
            row = 0x3684;
            tracking = 60;
          } else {
            if (gh_game_mt_next_0030f348(&init->random, &random))
              return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
            if (random & 1u) {
              row = 0x366c;
              power = 40;
              tracking = 55;
            } else {
              row = 0x365c;
              tracking = 80;
            }
          }
        } else if (em42_melee) {
          /* 21B7DC takes the extra high-power branch on odd draws.
             * Its even arm rejoins 21B778 with one fresh draw. */
          if (dependency == 0x243 && (random & 1u)) {
            row = 0x3678;
            power = 40;
            tracking = 32;
          } else {
            if (dependency == 0x243 && gh_game_mt_next_0030f348(&init->random, &random))
              return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
            row = (random & 1u) ? 0x3604 : 0x365c;
            tracking = (random & 1u) ? 55 : 80;
          }
        } else if (r205_carrier_attack && dependency == 0x229) {
          /*21B4DC: one original parity draw, no MD1 modulo-three.*/
          if (distance < number(0x4038f5c3u)) {
            row = (random & 1u) ? 0x730 : 0x6f4;
            shape = 2;
          } else if (random & 1u) {
            row = 0x69c;
            power = 30;
            kind = 0x3e;
            tracking = 50;
          } else
            row = 0x6dc;
        } else if (recovered_selector) {
          row = alias_choice.row;
          power = alias_choice.power;
          shape = alias_choice.shape;
          kind = alias_choice.kind;
          tracking = alias_choice.tracking;
          timed = alias_choice.timed;
          speed = alias_choice.speed_bits;
          if (r200_em0c) {
            target = 0;
            cue = 0xf0;
          }
        } else if (r104) {
          static const uint16_t rows[] = {0x1974, 0x19d0, 0x19e0, 0x924};
          const unsigned variant = random & 3u;
          unsigned sequence_delta = 4;
          row = rows[variant];
          power = 60;
          kind = variant == 3 ? 0x3c : 0x3e;
          target = 1;
          cue = 0x28;
          if (variant < 2) {
            if (gh_game_mt_next_0030f348(&init->random, &random))
              return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
            sequence_delta = random & 1u ? (variant ? 4u : 8u) : 12u;
          }
          s->substate67_phase = (uint8_t)sequence_delta;
        } else if (em0a) {
          const float face = number(word(p + 0x760));
          if (!isfinite(face))
            return stop(s, 0x21d0a0, GH_ACTOR_MOTION_UNSUPPORTED);
          if (distance < 2.89f) {
            static const uint16_t rows[] = {0x93c, 0x8d8, 0x918, 0x8cc};
            const unsigned variant = random & 3u;
            row = rows[variant];
            power = (variant == 0 || variant == 2) ? 15 : 20;
            shape = (variant == 0 || variant == 2) ? 2 : 0;
            kind = variant == 0 ? 0x3e : variant == 1 ? 0x3c : 0x37;
            if (variant & 1u) {
              target = 0;
              cue = 0xf6;
            }
          } else {
            static const uint16_t rows[] = {0x8cc, 0x8cc, 0x924, 0x930};
            const unsigned variant = random & 3u;
            row = rows[variant];
            if (variant < 2) {
              target = 0;
              cue = 0xf6;
            }
            if (variant == 3) {
              power = 15;
              shape = 12;
            }
          }
          if (face > number(0x3f060a92)) {
            if (gh_game_mt_next_0030f348(&init->random, &random))
              return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
            if (!(random % 3u)) { /* 21D194 DIVU */
              row = 0x8f0;
              power = 20;
              shape = 0;
              kind = 0x3e;
              target = 0;
              cue = 0xf6;
            }
          }
          if (heat > 1) {
            if (gh_game_mt_next_0030f348(&init->random, &random))
              return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
            if (random & 1u) {
              row = 0x8e4;
              power = 20;
              shape = 0;
              kind = 0x37;
              target = 0;
              cue = 0xf6;
              timed = 1;
            }
          }
        } else if (group_21ba1c) {
          /* 4371B0 selects 21BA1C. A second draw is used for its normal group. */
          /* 21BA30 tests the real left-hand shield. R205's native
           * attachment lives in the typed holder, not a guest pointer. */
          if (!(random & 3u) && !word(p + 0x6f0) && !r203_shield15 &&
              !(gh_r205_em1a_resource(&motion->b) && r200_em1a_independent_shield(s, p)))
            row = 0x1134;
          else {
            if (gh_game_mt_next_0030f348(&init->random, &random))
              return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
            row = 0x114c + 12 * (random % 3u);
            timed = 1;
            tracking = 50;
          }
        } else if (default_attack) {
          /* 21A654 uses the shared resource rows, then applies
             * the independent alternate and distance decisions at 21A860. */
          if (heat == 1)
            row = (random & 1u) ? 0x1ac : 0x150;
          else if (choice == 0) {
            row = 0x12c;
            power = 15;
          } else
            row = choice == 1 ? 0x150 : 0x1ac;
          if (em14) {
            uint32_t special;
            if (gh_game_mt_next_0030f348(&init->random, &special))
              return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
            if (special & 1u) {
              row = 0x1b18;
              shape = 0x11;
              kind = 0x4e;
              power = 20;
            }
          }
          uint32_t alternate;
          if (gh_game_mt_next_0030f348(&init->random, &alternate))
            return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
          if (alternate & 1u) {
            tracking = 30;
            /*240 exceeds21A880's [200,23B) switch: tracking30 only. */
            if (!r402_melee && !boss && p[0x186b] >= 5) {
              row = 0x21c;
              power = 20;
            }
          }
          if (distance > number(0x4038f5c3u)) {
            row = 0x144;
            shape = 1;
            kind = 0x37;
            power = 20;
          }
          if (distance > 4.0f) {
            uint32_t far_draw;
            if (gh_game_mt_next_0030f348(&init->random, &far_draw))
              return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
            row = (far_draw & 1u) ? 0x18c : 0x19c;
            timed = !(far_draw & 1u);
            shape = 0;
            power = timed ? 15 : 20;
          }
        } else if (distance < 2.89f) {
          shape = 2;
          if (choice == 2) {
            row = 0x6b0;
            power = 60;
            kind = 0x3e;
            tracking = 50;
          } else {
            row = heat > 1 && choice != 1 ? 0x6f4 : 0x6a4;
            power = 20;
            kind = 0x37;
          }
        } else {
          shape = 0;
          if (heat > 1 && choice == 2) {
            row = 0x6dc;
            power = 20;
            kind = 0x37;
          } else {
            row = 0x69c;
            power = 30;
            kind = 0x3e;
            tracking = 50;
          }
        }
        static const float factors[]={0,.75f,.8f,.9f,.9f,1};
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x21f648,GH_ACTOR_MOTION_CALLEE);
        const uint32_t track_frames=(uint32_t)mul((float)tracking,factors[heat]);
        if(fesetenv(&env))return stop(s,0x21f648,GH_ACTOR_MOTION_CALLEE);
        put(p+0x5f0,track_frames);
        put(p+0x5f4,timed);put(p+0x5fc,0);put(p+0x604,0);put(p+0x608,speed);put(p+0x60c,0);
        p[0x1864]=0;
        stamp19_attack_parameters(p,power,shape,kind);
        if (em42_melee && dependency == 0x244 && row == 0x3684) {
          /*21B8E0 ->2609F8: only the second Give changes shape/kind. */
          put(p + 0x1884, 2);
          put(p + 0x1888, 20);
          put(p + 0x188c, 0x4e);
        }
        if (em42_melee && row == 0x365c) {
          /* 21B9A0 ->2609F8 sets the second Give independently. */
          put(p + 0x1884, 2);
          put(p + 0x1888, 30);
          put(p + 0x188c, 0x3e);
        }
        if (mixed_melee && row == 0x2fe0) {
          put(p + 0x1884, 2);
          put(p + 0x1888, 20);
          put(p + 0x188c, 0x3e);
        }
        if(em79&&row==0x2018)put(p+0x188c,0x3e);
        if (em79 || mixed_melee || r200_em0c || em0a || r104) {
          put(p + 0x187c, target);
          put_half(p + 0x1880, cue);
          put(p + 0x1890, target);
          put_half(p + 0x1894, cue);
        }
        if (mixed_melee && work->room == 0x506 && dependency == 0x213 && word(p + 0x708)) {
          uint32_t at = 0;
          if (gh_enemy_r506_37a_attack_001d0678(s->enemy, heat == 5, &at))
            return stop(s, at ? at : 0x1d0678, GH_ACTOR_MOTION_UNSUPPORTED);
        }
        s->reaction_resource_offset=(uint16_t)row;
        s->substate67_stage=OPEN_ATTACK;
    }
    if(s->substate67_stage==OPEN_ATTACK){
        const gh_object_view *resource=&runtime->entry->resource;
        const size_t row=s->reaction_resource_offset;
        if(!s->substate67_motion.active){
            const unsigned heat=heat_category(s);
            if(reverse&&!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
            const int long_sequence =
                (devil222 && (row==0x1c44 || (row==0x1c70 && heat==5))) ||
                (em27 && row == 0x6b8) ||
                (!em24_wide && heat == 5 &&
                 (r803_reverse || r700_reverse44 || wide_2326a0 || mixed_melee || em42_melee || r200_em0c || group_21ba1c || default_attack ||
                  em0a || em0f || r702_wide || (r205_carrier_attack && row == 0x730) || row == 0x6a4 || row == 0x6dc || row == 0x6f4 || row == 0x1c30 ||
                  (street_melee && (row == 0x1cb8 || row == 0x1cc4))));
            const size_t seq =
                (em42_melee && dependency == 0x279)
                    ? gh_em79_attack_seq((unsigned)row) + (heat == 5 ? 4u : 0u)
                    : row + ((r605_attack || r701_em26 || r805_attack || r701_em2a || r702_em25 ||
                              r702_em24 || original_em65 || native276_attack || r303_attack ||
                              r602_attack || r602_reverse || em1f || em08_em60 || em0b || em52 || em56)
                                 ? (s->substate67_phase & 15u)
                             : (r104 || r104_wide) ? s->substate67_phase
                             : long_sequence       ? 8
                                                   : 4);
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent>resource->size||
               resource->file_extent<seq+4)
                return stop(s,0x21f5a4,GH_ACTOR_MOTION_BOUNDS);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                &s->substate67_motion,motion,&motion->b,word(resource->bytes+row),
                word(resource->bytes+seq),0,reverse?3:10,p[0x17c3]?2:0,
                /* Both 21F658 (blend 10) and 232090 (reverse, blend 3)
                 * clear raw t1, so 2A85B8 releases the previous SEQ. */
                s->pending_ai_pc==0x21a538||reverse||wide_kick||wide_2326a0||west_patrol||
                recovered_selector||(em00_family&&!r105&&!arena&&!r101&&!arena_em27));
            if(status)return stop(s,s->substate67_motion.frontier?s->substate67_motion.frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(&s->substate67_motion);
        if(status)return stop(s,s->substate67_motion.frontier?s->substate67_motion.frontier:0x2a8578,status);
        s->substate67_stage=ATTACK_EFFECT;
    }
    if(s->substate67_stage==ATTACK_EFFECT){
      if (em1f) {
        const unsigned group = r703_em1f_effect_group(s, p);
        gh_effect_create_call *effect = &s->death_effect_create;
        gh_effect_create_bindings bindings = s->impact_bindings;
        bindings.model = motion->b.model;
        if (!group || word(p + 0x704) || !bindings.storage.effects || bindings.work != work ||
            bindings.random != &init->random)
          return stop(s, 0x2a8608, GH_ACTOR_MOTION_UNSUPPORTED);
        if (!effect->active) {
          const gh_effect_create_request request = {.bank = 0x77,
                                                    .index = group,
                                                    .actor = &runtime->entry->object.view,
                                                    .mode = 0,
                                                    .selector = -1};
          if (gh_effect_create_begin(effect, &request))
            return stop(s, 0x2a8608, GH_ACTOR_MOTION_UNSUPPORTED);
          put(p + 0x574, 2);
          put_half(p + 0x570, 0);
          effect->configuration_model = motion->b.model;
          effect->configuration_nested_scale = (half(p + 0x434) & 2u) ? word(p + 0x114) : 0x3f800000u;
          effect->configuration_nested_flags = (half(p + 0x434) & 2u) ? 0x80u : 0;
        }
        runtime->entry->reaction_move = s;
        const int valid = gh_enemy_r703_attack_effect_request(motion->b.model, effect);
        const gh_effect_status fx =
            valid ? gh_game_effect_create_00306528(effect, &bindings) : GH_EFFECT_UNSUPPORTED;
        runtime->entry->reaction_move = NULL;
        if (fx || !effect->complete)
          return stop(s, effect->frontier ? effect->frontier : 0x2a8608, GH_ACTOR_MOTION_UNSUPPORTED);
      }
        if(em52&&(s->substate67_phase&0x30u)){
            gh_effect_create_call *effect=&s->death_effect_create;
            gh_effect_create_bindings bindings=s->impact_bindings;bindings.model=motion->b.model;
            if(!effect->active){
                const unsigned group=(s->substate67_phase>>4)&3u;
                if((group!=1&&group!=2)||word(p+0x734))return stop(s,0x2a8608,GH_ACTOR_MOTION_UNSUPPORTED);
                const gh_effect_create_request request={.bank=0xaa,
                    .index=0xdu+2u*(group-1u)+((s->substate67_phase&0x40u)?1u:0u),
                    .actor=&runtime->entry->object.view,.mode=0,.selector=-1};
                if(gh_effect_create_begin(effect,&request))return stop(s,0x2a8608,GH_ACTOR_MOTION_UNSUPPORTED);
                /* 2A867C/94. Registered EM52 has no companion at734;
                 * 2A8698 uses source434 bit2 for scale and node flag80. */
                put(p+0x574,2);put_half(p+0x570,0);
                effect->configuration_model=motion->b.model;
                effect->configuration_nested_scale=(half(p+0x434)&2u)?word(p+0x114):0x3f800000u;
                effect->configuration_nested_flags=(half(p+0x434)&2u)?0x80u:0u;
            }
            runtime->entry->reaction_move=s;
            const int valid=gh_enemy_r302_attack_effect_request(motion->b.model,effect);
            const gh_effect_status fx=valid&&bindings.work==work&&bindings.random==&init->random?
                gh_game_effect_create_00306528(effect,&bindings):GH_EFFECT_UNSUPPORTED;
            runtime->entry->reaction_move=NULL;
            if(fx||!effect->complete)return stop(s,effect->frontier?effect->frontier:0x306528,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        if(devil&&s->reaction_resource_offset==0x1c30){
            gh_effect_create_call *effect=&s->death_effect_create;
            const gh_title_player_view *actor=&runtime->entry->object.view;
            gh_effect_create_bindings bindings=s->impact_bindings;
            if(!bindings.storage.effects||bindings.work!=work||bindings.random!=&init->random)
                return stop(s,0x2a8608,GH_ACTOR_MOTION_UNSUPPORTED);
            bindings.model=motion->b.model;
            if(!effect->active){
                const unsigned heat=heat_category(s);
                if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
                const gh_effect_create_request request={
                    .bank=0x58,.index=street_melee?(heat==5?0xaf:0xae):(heat==5?0x4d:0x4c),.actor=actor,.mode=0,.selector=-1};
                const uint32_t scale=(half(p+0x434)&2u)?word(p+0x114):0x3f800000u;
                put(p+0x574,0);
                put_half(p+0x570,0);
                if(street_melee?gh_effect_create_actor_sequence_model_0014fb48(effect,&request,scale,bindings.model):
                   gh_effect_create_actor_sequence_0014fb48(effect,&request,scale))
                    return stop(s,0x2a8608,GH_ACTOR_MOTION_UNSUPPORTED);
            }
            if(gh_game_effect_create_00306528(effect,&bindings)||!effect->complete)
                return stop(s,effect->frontier?effect->frontier:0x306528,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        if(reverse){
            const unsigned heat=heat_category(s);
            static const uint8_t tracking[]={0,22,24,27,27,30};
            if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x5f0,tracking[heat]);
        }else put(p+0x600,word(p+0x104));
        ++p[0x2f6];
        s->substate67_stage=TRACK_ATTACK;
    }
    if(s->substate67_stage==TRACK_ATTACK){
        const float rate=number(word(p+0x5a8));
        /* 21F7D4..21F804 runs again on every tracking frame. The
         * original EM60 choices also set a positive brace timer. */
        const int timed_brace = r602_reverse || r602_attack || native276_attack || original_em65 || r803_reverse || r104_wide || em08_em60 == 0x260;
        const float brace = number(word(p + 0x604));
        if ((!timed_brace && word(p + 0x604)) || !isfinite(brace) || !isfinite(rate))
          return stop(s, 0x21f7d8, GH_ACTOR_MOTION_UNSUPPORTED);
        if (brace > 0.0f) {
          put(p + 0x16d0, word(p + 0x16d0) | 0x00800000u);
          put(p + 0x604, bits(sub(brace, rate)));
        }
        const uint32_t tracking=word(p+0x5f0);
        if(tracking){
            float origin[3],player[3],delta;
            if(!position(&runtime->entry->object.view,origin)||!position(s->player,player))
                return stop(s,0x2db6b0,GH_ACTOR_MOTION_UNSUPPORTED);
            const float previous=number(word(p+0x600)),yaw=number(word(p+0x104));
            if(gh_player_target_angle_002da038(s->elf,s->elf_bytes,origin,player,previous,
                mul(rate,(r700_reverse44&&!gh_actor_motion_r203_em08_binding(&motion->b))?0.3926991f:0.19634955f),&delta,&pc))
                return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
            float track_angle,actor_angle;
            if(gh_id_angle_reference_001f7d48(add(previous,delta),&track_angle)||
               gh_id_angle_reference_001f7d48(add(yaw,delta),&actor_angle))
                return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x5f0,tracking-1);
            put(p+0x600,bits(track_angle));
            put(p+0x104,bits(actor_angle));
        }
        s->substate67_stage=STEP_ATTACK;
    }
    if(s->substate67_stage==STEP_ATTACK){
        int ended;
        if(!runtime->bindings->canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*runtime->bindings->canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->state71_exit=(uint8_t)ended;
        if(em27&&!ended&&word(p+0x608)==0x40000000u)
            put(p+0x338,bits(mul(number(word(p+0x338)),2.0f)));
        s->substate67_stage=reverse&&ended?CHOOSE_REVERSE:ATTACK_ROTATION;
    }
    if(s->substate67_stage==CHOOSE_REVERSE){
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=ATTACK_ROTATION;
    }
    if(s->substate67_stage==ATTACK_ROTATION){
        if(!reverse&&word(p+0x608)!=0x3f800000u&&(!em27||word(p+0x608)!=0x40000000u))
            return stop(s,0x21f8d0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(gh_player_root_rotation_0014f9f0(&runtime->entry->object.view,runtime->entry->b.work,
            GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=ATTACK_TRANSLATION;
    }
    if(s->substate67_stage==ATTACK_TRANSLATION){
        if(gh_player_root_translation_0014f928(&runtime->entry->object.view,runtime->entry->b.work,
            GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=FINISH_ATTACK;
    }
    if(s->substate67_stage==FINISH_ATTACK){
        if(reverse){
            if(!p[0x1864]){
                gh_actor_motion_status status=gh_enemy_attack_area_00260b30(s);
                if(status)return status;
            }
            if(half(p+0x3ac)&3u)put(p+0x5fc,1);
            if(word(p+0x5fc))put(p+0x16d4,word(p+0x16d4)&~0x400u);
        }else if(s->state71_exit){
            const int check_activation=!wide_kick&&!r104_wide&&!em03_45&&!wide_2326a0;
            if(check_activation&&(!s->player||!s->player->bytes||s->player->size<0x15f8))
                return stop(s,0x12c530,GH_ACTOR_MOTION_BOUNDS);
            if(check_activation&&(word(s->player->bytes+0x15f4)&0x1000u))enemy_decision(p,0,0x6c,0);
            else{
                gh_actor_motion_status status=devil?choose_devil_002705d8(s,p):
                    choose_after_substate_002705d8(s,p);
                if(status)return status;
            }
        }else if(devil){
          /*21F910:222 consumes the authored secondary interval as the
             * original six-tick contact latch, not a second active Give.*/
          if (devil222 && !word(p + 0x5f4) && (half(p + 0x3ac) & 2u)) {
            put_half(p + 0x3ac, (uint16_t)(half(p + 0x3ac) & ~2u));
            p[0x1865] = 2;
            put(p + 0x17d4, 0x40c00000u);
          }
            const unsigned flags=half(p+0x3ac);
            if(word(p+0x5f4))stamp19_attack_parameters(p,flags&2u?20:5,0,flags&2u?0x3f:0x3d);
            gh_actor_motion_status status=gh_enemy_attack_area_00260b30(s);
            if(status)return status;
            s->substate67_stage=ATTACK_FOLLOWUP;
        }else{
            const unsigned hit_flags=half(p+0x3ac);
            const uint32_t timed=word(p+0x5f4);
            const unsigned tail_stamp=half(p+0x640);
            const int opening=work->room==0x100&&!p[0x1650]&&
                ((dependency==0x203&&tail_stamp==19)||(dependency==0x200&&tail_stamp==20));
            const int west_em0a=work->room==0x100&&em0a&&dependency==0x20a&&tail_stamp==0&&
                p[0x1650]==3&&!p[0x2f7];
            const int west_patrol_em00=work->room==0x100&&dependency==0x200&&tail_stamp==10&&
                p[0x1650]==5&&word(p+0x16c4)==6&&!p[0x2f7];
            /* 21FC4C also follows the late 6B8/6C0 window. The frame-one
             * 58:31 effect is over by then, but its original call is live. */
            const int long_em27=em27&&s->pending_ai_pc==0x21a538&&
                motion&&motion->b.model&&motion==motion->b.model->motion_owner&&
                gh_effect_registered_em27_long_source(motion->b.model,&runtime->entry->object.view)&&
                completed_interval_sample(motion,p,6);
            /* EM0D's MD2 unarmed pair falls through 21FC44 to the common
             * post-Give Heat/Devil test. Keep the sampled pair through re-entry. */
            const int md2_melee = md2_attack && dependency == 0x20d && r702_md2_owner(s, p) &&
                                  completed_md2_melee_sample(s, p);
            const int arena_melee = arena_melee_followup(s, p) || md2_melee;
            const int followup =
                r205_carrier_attack || r205_carrier_post || r200_em1a || r600_em01_attack || wide_2326a0 ||
                r702_wide || r203_shield15 || em08_em60 || r202_escort || (em0b && r203_melee_pair(s, p)) ||
                (em52 && registered_r302_em52_attack_pair(s, p)) || canonical_attack || registered_melee ||
                long_em27 || arena_melee || registered_em27_attack_sample(s, p) ||
                r100_at3_enemy(work, p) || opening || west_em0a || west_patrol_em00;
            if ((timed &&
                 ((!r303_attack && !r805_attack && !default_attack && !em0a && !em0b && !group_21ba1c && !r200_em0c) ||
                  timed != 1)) ||
                (!r602_attack && !r805_attack && !original_em65 && !r702_em25 && !r702_em24 && !em08_em60 && !r202_escort &&
                 !r205_carrier_post && !default_attack && !west_em0a && !registered_melee && !arena_melee && !em52 && !em0b &&
                 !r203_shield15 && !wide_2326a0 && !r702_wide && word(p + 0x5fc)) ||
                (heat_category(s) >= 3 && (hit_flags & 0x10u) && !followup))
              return stop(s, 0x21f8f8, GH_ACTOR_MOTION_UNSUPPORTED);
            if (timed && r303_attack) {
              /*437580[278-20B] ->21FAAC: rewrite both Give sets each frame. */
              stamp19_attack_parameters(p, hit_flags & 2u ? 20 : 40, 0, hit_flags & 2u ? 0x37 : 0x3e);
            } else if (timed && em0b) {
              /* 437580[0] selects 21F9D8 for the second short strike. */
              r203_give_parameters(p, hit_flags & 2u ? 20 : 10, hit_flags & 2u ? 0x3e : 0x37);
            } else if (timed && r805_attack) {
              r805_em4f_timed_0021fb34(p, hit_flags);
            } else if (timed && r200_em0c) {
              const gh_actor_motion_status status =
                  gh_enemy_em0c_attack_parameters_0021fa24(runtime->entry, hit_flags);
              if (status)
                return stop(s, 0x21fa24, status);
            } else if (timed) {
              /* 21FB34 default timed row19C rewrites both Give parameter
                 * sets each nonterminal frame before the hit-area test. */
              stamp19_attack_parameters(p, hit_flags & 2u ? 20 : 15, 0, hit_flags & 2u ? 0x37 : 0x3d);
            }
            gh_actor_motion_status status=gh_enemy_attack_area_00260b30(s);
            if(status)return status;
            if(followup)s->substate67_stage=ATTACK_FOLLOWUP;
            else if(word(p+0x5fc))put(p+0x16d4,word(p+0x16d4)&~0x400u);
        }
        if(s->substate67_stage!=ATTACK_FOLLOWUP)s->substate67_stage=5;
    }
    if(s->substate67_stage==ATTACK_FOLLOWUP){
        /* 21FC4C queries the authored post-Give gate. 12C530 reads Gene's
         * Devil activation flag before 262AA8 can choose a follow-up. */
        int left_attack=0;
        if(heat_category(s)>=3&&(half(p+0x3ac)&0x10u)){
            /* 233184 uses 26F1D8's timer before the selector. The
             * activation interrupt belongs to the 21FC4C attack. */
            if((wide_kick&&(arena_em0a||r702_wide))||wide_2326a0){
                if(!wide_2326a0&&!r702_wide&&!arena_melee_followup(s,p))return stop(s,0x233184,GH_ACTOR_MOTION_UNSUPPORTED);
                if(!(number(word(p+0x17cc))>0.0f)&&!p[0x1864]){
                    gh_actor_motion_status status=attack_choice_00262aa8(s,p,&left_attack);
                    if(status)return status;
                }
            }else if(!s->player||!s->player->bytes||s->player->size<0x15f8)
                return stop(s,0x12c530,GH_ACTOR_MOTION_BOUNDS);
            else if(word(s->player->bytes+0x15f4)&0x1000u){
                enemy_decision(p,0,0x6c,0);
                left_attack=1;
            }else if(!p[0x1864]){
                const gh_actor_motion_status status=devil?devil_near_choice_00262aa8(s,p,0,&left_attack):
                    attack_choice_00262aa8(s,p,&left_attack);
                if(status)return status;
            }
        }
        if(!left_attack&&word(p+0x5fc))put(p+0x16d4,word(p+0x16d4)&~0x400u);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

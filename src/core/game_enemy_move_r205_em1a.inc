#include "game_actor_motion_r200_em1a_combat.h"
/* Exact R20521A identity; shared behavior functions still own their state
 * transition, MT order, current pair and native contact publication. */
static int r205_em1a_move_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->enemy && s->runtime.motion == &s->enemy->motion.motion &&
         s->runtime.entry == &s->enemy->entry && s->runtime.timers == &s->enemy->timers &&
         s->runtime.entry->object.view.bytes == p && gh_r205_em1a_resource(&s->runtime.motion->b) &&
         registered_motion(&s->runtime) && registered_own_motion_resource(s) &&
         !invalid_registered_motion_witness(s) && positive_hp(p) &&
         registered_stage6_owner_mirror(s, p, p[0x17c3]) &&
         (!s->runtime.timers->held || r200_em1a_independent_shield(s, p));
}
static int r205_em01_wait_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->enemy && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == &s->enemy->timers &&
         s->runtime.entry->object.view.bytes == p && gh_r205_em01_wait_resource(&s->runtime.motion->b) &&
         registered_motion(&s->runtime) && registered_own_motion_resource(s) &&
         !invalid_registered_motion_witness(s) && positive_hp(p) && !s->runtime.timers->held &&
         !s->runtime.timers->loose && !s->runtime.timers->room_weapon_handle &&
         !s->runtime.timers->room_weapon_factory && !s->runtime.timers->room_weapon_stage;
}
int gh_enemy_r205_em01_wait_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  if (!s || !q || s->runtime.motion != m->motion_owner || s->substate67_stage != 109 ||
      (s->pending_ai_pc != 0x23b968 && s->pending_ai_pc != 0x23c620) ||
      (!r205_em1a_move_owner(s, m->root.bytes) && !r205_em01_wait_owner(s, m->root.bytes)) ||
      !gh_r205_em01_wait_row(m->motion_owner) || q != &s->reaction_sound)
    return 0;
  return q->model == m && q->actor == &e->object.view && q->bank == 1 &&
         (q->program == 10 || q->program == 11) && !word(m->root.bytes + 0x424) && !q->part &&
         !q->other_actor && !q->argument7 && !q->argument8 && !q->sequence_owner &&
         !q->sequence_record_index && !q->sequence_surface &&
         !memcmp(q->sequence_record, (const uint8_t[12]){0}, 12);
}
/*20FF94->2109CC can return while the app4 initial loop remains bound;
 * this is not an ended-MOT claim or a fabricated idle C1. */
static int r205_em1a_arrival_return(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r205_em1a_move_owner(s, p) || s->pending_ai_pc != 0x20fbb8 || s->substate67_stage != 93 ||
      half(p + 0x2f4) != 0x100 || p[0x2f6] != 2 || p[0x17c3] > 1 ||
      !completed_registered_motion_call(s, 0, 0, 2u * p[0x17c3]))
    return 0;
  const gh_enemy_request *r = &s->runtime.entry->request;
  const unsigned row = gh_r205_em1a_motion_row(s->runtime.motion);
  /*4331E0[21A-202]->20FCE8: appearance0 uses the10A8 loop.
   *433170[4]->21025C,433800[21A-202]->2102A8 uses1418.
   *Both reach210A48's chooser with their actual phase2 variant. */
  return (
      (!r->appearance && (r->entry_number == 2 || r->entry_number == 3) && !p[0x2f7] && row == 0x10a8) ||
      (r->appearance == 4 && r->entry_number == 4 && p[0x2f7] == 1 && row == 0x1418));
}
static int r205_em1a_choice_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r205_em1a_move_owner(s, p) || s->runtime.motion->step_stage || s->runtime.motion->sequence_stage ||
      s->runtime.motion->sequence_pending)
    return 0;
  if (s->pending_ai_pc == 0x21a538 && s->substate67_stage == MELEE_FOLLOWUP_STAGE &&
      r200_em1a_combat_owner(s, p) && gh_r200_em1a_combat_row(s->runtime.motion, 0) &&
      (half(p + 0x3ac) & 0x10u)) {
    uint16_t count = 0, observed = 0;
    return gh_twin_sample_intervals(s->runtime.motion, p, 1, &count, &observed) &&
           completed_interval_sample(s->runtime.motion, p, count);
  }
  const unsigned row = gh_r205_em1a_motion_row(s->runtime.motion);
  if (!row)
    return 0;
  const unsigned stage = s->substate67_stage;
  const uint32_t caller = s->pending_ai_pc;
  if (caller == 0x211c08 && stage == 46 && !half(p + 0x2f4) && (row == 0x10a8 || row == 0x10b0))
    return completed_interval_sample(s->runtime.motion, p, 0);
  if (caller == 0x213710 && stage == 79 && row == 0x10c0)
    return completed_interval_sample(s->runtime.motion, p, 0);
  if (caller == 0x213ea8 && stage == 209 && row == 0x10b8 &&
      ((half(p + 0x2f4) == 0x700 && p[0x2f6] == 1 && p[0x2f7] <= 1) ||
       (!word(p + 0x2f4) && card_attack_ended(s->runtime.motion, p, 65, 0))))
    return completed_interval_sample(s->runtime.motion, p, 0);
  if (caller == 0x2130c8 && stage >= 187 && stage <= 191 && row == 0x10b0)
    return completed_interval_sample(s->runtime.motion, p, 0);
  if (caller == 0x2147d0 && stage == 109 && (row == 0x10e4 || row == 0x10ec))
    return completed_interval_sample(s->runtime.motion, p, 0);
  if (caller == 0x214298 && (stage == 59 || stage == 60 || stage == 61) && (row == 0x10cc || row == 0x10d4))
    return completed_interval_sample(s->runtime.motion, p, 0);
  return 0;
}

static int r205_em1a_motion_return(const gh_enemy202_move *s, const uint8_t *p)
{
  if (r205_em1a_arrival_return(s, p))
    return 1;
  if (r205_em01_wait_owner(s, p) && s->substate67_stage == 105 &&
      (s->pending_ai_pc == 0x23b968 || s->pending_ai_pc == 0x23c620) &&
      gh_r205_em01_wait_row(s->runtime.motion) && p[0x436] == 1 &&
      !(s->runtime.motion->motion.flags & 1u) &&
      s->runtime.motion->sequence_time == (float)(s->runtime.motion->motion.frames - 1))
    return completed_interval_sample(s->runtime.motion, p, 0);
  if (!r205_em1a_move_owner(s, p))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if(s->pending_ai_pc==0x21a538&&s->substate67_stage==166&&s->state71_exit&&
     r200_em1a_combat_owner(s,p)&&gh_r200_em1a_combat_row(m,0))
    return r702_issued_attack_ended_sample(m,p);
  const unsigned row = gh_r205_em1a_motion_row(m);
  /*214184 chooses on an actual ended65-frame10B8;2141EC also
   *chooses from a live variant0 sample at distance squared>9. */
  if (s->pending_ai_pc == 0x213ea8 && row == 0x10b8 && completed_interval_sample(m, p, 0) &&
      !m->step_stage && !m->sequence_stage && !m->sequence_pending) {
    const int current = half(p + 0x2f4) == 0x700 && p[0x2f6] == 1 && p[0x2f7] <= 1;
    const int ended = card_attack_ended(m, p, 65, 0);
    if (s->substate67_stage == 203 && current && ended)
      return 1;
    if (s->substate67_stage == 207 && !p[0x2f7] && isfinite(number(word(p + 0x618))) &&
        number(word(p + 0x618)) > 9.0f && !(half(p + 0x3ac) & 0x20u) &&
        (current || (!word(p + 0x2f4) && ended)))
      return 1;
  }
  if ((s->pending_ai_pc == 0x23b968 || s->pending_ai_pc == 0x23c620) && s->substate67_stage == 105 &&
      half(p + 0x2f4) == (s->pending_ai_pc == 0x23b968 ? 0x6b00 : 0x6c00) && p[0x2f6] == 1 && !p[0x2f7] &&
      (row == 0x13e8 || row == 0x13f0) && p[0x436] == 1 && !(m->motion.flags & 1u) &&
      m->sequence_time == (float)(m->motion.frames - 1))
    return completed_interval_sample(m, p, row == 0x13e8 ? 1 : 0);
  if (s->pending_ai_pc == 0x2147d0 && s->substate67_stage == 106 && half(p + 0x2f4) == 0x900 &&
      p[0x2f6] == 1 && p[0x2f7] < 2 && (row == 0x10e4 || row == 0x10ec))
    return card_attack_ended(m, p, 26, 0) && completed_interval_sample(m, p, 0);
  if (s->pending_ai_pc == 0x214298 && s->substate67_stage == 60 && half(p + 0x2f4) == 0x800 &&
      p[0x2f7] <= 1 && (row == 0x10cc || row == 0x10d4))
    return card_attack_ended(m, p, 16, 0) && completed_interval_sample(m, p, 0);
  return 0;
}

#include "game_actor_motion_r205_carrier_combo.h"
/* 437980[228-200] ->220050/174; [229-200] ->220478/6C4. */
static int r205_carrier_combo_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->pending_ai_pc != 0x21fd50 || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !gh_r205_carrier_attack_resource(&s->runtime.motion->b) ||
      !registered_motion(&s->runtime) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) || !positive_hp(p) || p[0x17c3] > 1 || p[0x2f7] ||
      word(p + 0x6ec) || word(p + 0x6f0) || word(p + 0x708))
    return 0;
  const gh_enemy_timers *t = s->runtime.timers;
  if (t->loose || t->room_weapon_handle || t->room_weapon_factory || t->room_weapon_stage ||
      t->room_weapon_drop_stage)
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (gh_r205_carrier_combo_row(m))
    return 1;
  if (half(p + 0x2f4) != 0x1600 || p[0x2f6])
    return 0;
  if (s->substate67_stage == 200 && s->substate67_motion.active) {
    unsigned r = word(p+0x564)==0x229?0x6c4u:0x174u;
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, r,
                                                      r + (heat_category(s) == 5 ? 8u : 4u), 0, 10,
                                                      2u * p[0x17c3], 1);
  }
  if (s->substate67_stage)
    return 0;
  /* 262AA8 can select16 from the first sampled native idle, not only
  * immediately from the paid short reaction. 16983 is44C/450 at time1..2.
  * The two native idle SEQs have no intervals; keep release1 and exactmirror. */
  const unsigned idle = word(p+0x564)==0x229?0x44cu:0x98u;
  if (completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) && bound_recovery_row(s, idle) &&
      !m->step_stage && !m->sequence_stage && !m->sequence_pending && completed_interval_sample(m, p, 0))
    return 1;
  /*262AA8's native16 selection may follow the real held368 approach,
   *not just the unarmed idle. 17097 retains4B8/4BC at time30..31.
   *Keep the complete original release1 call, sampled interval and queues.*/
  if (gh_r301_cannon_armed_resource(&m->b) &&
      (gh_r301_armed_move_row(m) == 0x44c || gh_r301_armed_move_row(m) == 0x454 ||
       gh_r301_armed_move_row(m) == 0x4b8) &&
      completed_registered_motion_call(s, 0, 10, 0) && !m->step_stage && !m->sequence_stage &&
      !m->sequence_pending && completed_interval_sample(m, p, 0))
    return 1;
  if (gh_r205_carrier_attack_row(m))
    return completed_interval_sample(
        m, p,
        (uint16_t)(m->b.resource[m->sequence_offset + 18] | (m->b.resource[m->sequence_offset + 19] << 8)));
  unsigned hp = half(p + 0x54a), saved = word(p + 0x17ac),
           r = word(p+0x564)==0x229?0x774u:0x2d0u;
  return saved == hp + 3u && word(p + 0x17b4) == 3 &&
         !memcmp(p + 0x17b8, (const uint8_t[]){2, 2, 2, 1, 2, 2}, 6) &&
         completed_registered_motion_call(s, 0, 2, 0) &&
         (bound_recovery_row(s, r) || bound_recovery_row(s, r + 8)) && card_attack_ended(m, p, 11, 0) &&
         completed_interval_sample(m, p, 0);
}
static int r205_carrier_combo_return(const gh_enemy202_move *s, const uint8_t *p)
{
  return r205_carrier_combo_owner(s, p) && s->substate67_stage == 205 && half(p + 0x2f4) == 0x1600 &&
         p[0x2f6] == 1 && s->state71_exit && gh_r205_carrier_combo_row(s->runtime.motion) &&
         r702_issued_attack_ended_sample(s->runtime.motion, p);
}
static int r205_carrier_combo_followup(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r205_carrier_combo_owner(s, p) || s->substate67_stage != 206 || half(p + 0x2f4) != 0x1600 ||
      p[0x2f6] != 1 || p[0x1864])
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  uint16_t count, observed;
  const uint8_t *track = gh_twin_sample_intervals(m, p, 1, &count, &observed);
  return track && isfinite(m->sequence_time) && m->sequence_time >= 0 &&
         m->sequence_time < m->motion.frames && isfinite(m->sequence_window) && m->sequence_window >= 0 &&
         gh_actor_sequence_interval_mask(track, count, m->sequence_time, m->sequence_window) == observed;
}

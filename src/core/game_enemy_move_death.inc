#include "game_enemy_move_r101_md3_square_death.inc"
#include "game_enemy_move_r303_em78_square_death.inc"
#include "game_enemy_move_r804_weak_square_death.inc"
#include "game_actor_motion_r300_md2_square_death.h"
#include "game_actor_motion_r300_md4_square_death.h"
static int em70_team_death_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || invalid_registered_motion_witness(s) ||
      !gh_em70_paid_death(&s->runtime.motion->b))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (p[0x2f5] == 2)
    return gh_r101_md3_square_death_row(m) && p[0x436] &&
           (m->original_call.complete || (half(p + 0x62c) & 4u));
  if (p[0x2f6])
    return gh_r101_md3_square_death_row(m) != 0;
  return gh_actor_motion_matches_enemy_call(s->runtime.entry, m, 2, 1, 0) ||
         gh_actor_motion_matches_enemy_call(s->runtime.entry, m, 2, 0, 0);
}
static int r300_md2_square_death_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || invalid_registered_motion_witness(s) ||
      !gh_r300_md2_square_death_resource(&s->runtime.motion->b))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (p[0x2f5] == 2)
    return gh_r300_md2_square_death_row(m) && p[0x436] &&
           (m->original_call.complete || (half(p + 0x62c) & 4u));
  if (p[0x2f6])
    return gh_r300_md2_square_death_bound(m);
  const gh_actor_motion_invocation *c = &m->original_call;
  return completed_registered_motion_call(s, c->start_frame_bits, c->blend_frames, c->flags);
}
static int r300_md4_square_death_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || invalid_registered_motion_witness(s) ||
      !gh_r300_md4_square_death_resource(&s->runtime.motion->b))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (p[0x2f5] == 2)
    return gh_r300_md4_square_death_row(m) && p[0x436] &&
           (m->original_call.complete || (half(p + 0x62c) & 4u));
  if (p[0x2f6])
    return gh_r300_md4_square_death_bound(m);
  const gh_actor_motion_invocation *c = &m->original_call;
  return completed_registered_motion_call(s, c->start_frame_bits, c->blend_frames, c->flags);
}
int gh_enemy_r300_md4_death_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  return s && q && r300_md4_square_death_owner(s, m->root.bytes) && s->stage == 8 &&
         s->dispatch_pc == 0x25e600 && s->pending_ai_pc == 0x25e790 && s->death_phase == 4 &&
         gh_r300_md4_square_death_bound(m->motion_owner) && q == &s->reaction_sound && q->model == m &&
         q->actor == &e->object.view && q->bank == 1 &&
         q->program == (int16_t)(half(m->root.bytes + 0x424) + 8u) && !q->other_actor && !q->part &&
         !q->argument7 && !q->argument8 && !q->sequence_owner && !q->sequence_record_index &&
         !q->sequence_surface && !memcmp(q->sequence_record, (const uint8_t[12]){0}, 12);
}
int gh_enemy_r300_md2_death_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  return s && q && r300_md2_square_death_owner(s, m->root.bytes) && s->stage == 8 &&
         s->dispatch_pc == 0x25e600 && s->pending_ai_pc == 0x25e790 && s->death_phase == 4 &&
         gh_r300_md2_square_death_bound(m->motion_owner) && q == &s->reaction_sound && q->model == m &&
         q->actor == &e->object.view && q->bank == 1 &&
         q->program == (int16_t)(half(m->root.bytes + 0x424) + 8u) && !q->other_actor && !q->part &&
         !q->argument7 && !q->argument8 && !q->sequence_owner && !q->sequence_record_index &&
         !q->sequence_surface && !memcmp(q->sequence_record, (const uint8_t[12]){0}, 12);
}

#include "game_actor_motion_r702_lethal19_death.h"
#include "game_actor_motion_r702_take19_wall.h"
static int r702_body_death_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !gh_r702_body_death_base(&s->runtime.motion->b) ||
      invalid_registered_motion_witness(s) || positive_hp(p) || p[0x2f7] ||
      (half(p + 0x2f4) != 2 && half(p + 0x2f4) != 0x202) || !word(p + 0x17ac) || word(p + 0x17ac) > 10 ||
      (word(p + 0x17b4) != 10 &&
       !(gh_r600_reinforcement_resource(&s->runtime.motion->b) &&
         (word(p + 0x17b4) == 1 || word(p + 0x17b4) == 3 || word(p + 0x17b4) == 4) &&
         word(p + 0x17ac) <= word(p + 0x17b4)) &&
       !((gh_r501_em17_resource(&s->runtime.motion->b) || gh_r506_native_resource(&s->runtime.motion->b)) &&
         (word(p + 0x17b4) == 3 || word(p + 0x17b4) == 4) && word(p + 0x17ac) <= word(p + 0x17b4))))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  /*25F1F0 clears original_call at2A84A8. Preserve the previously captured
   * resource witness and exact completed1760/1768 corpse, not a live call. */
  if(half(p+0x2f4)==0x202 && (gh_enemy_r702_body_retained(s->enemy)||
      (gh_r600_reinforcement_resource(&m->b)&&
       (word(p+0x17b4)==1||word(p+0x17b4)==3||word(p+0x17b4)==4)&&word(p+0x17ac)<=word(p+0x17b4))||
      ((gh_r501_em17_resource(&m->b)||gh_r506_native_resource(&m->b))&&(word(p+0x17b4)==3||word(p+0x17b4)==4)&&word(p+0x17ac)<=word(p+0x17b4))) &&
      same_wait_resource(s,s->runtime.entry)&& !m->original_call.complete &&
      m->bound && m->complete && m->sequence_valid && (word(p + 0x16d4) & 0x101002u) == 2u &&
      p[0x531] == 0xff && (half(p + 0x62c) & 4u) && p[0x436] && m->motion.frames &&
      !(m->motion.flags & 1u) && number(word(p + 0x430)) == (float)(m->motion.frames - 1) &&
      gh_r702_body_death_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                    m->blend_frames, m->flags))
    return 1;
  if (completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]) &&
      gh_r702_body_death_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                    m->blend_frames, m->flags))
    return 1;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (s->death_phase == 2 && c->active && !c->complete &&
      (s->reaction_resource_offset == gh_r702_body_death_base(&m->b) ||
       s->reaction_resource_offset == gh_r702_body_death_base(&m->b)+8u) &&
      gh_actor_motion_matches_pending_enemy_call(
          s->runtime.entry, c, m, (unsigned)s->reaction_resource_offset,
          (unsigned)s->reaction_resource_offset + 4, 0, 5, 2u * p[0x17c3], 1))
    return 1;
  return half(p + 0x2f4) == 2 && !p[0x2f6] && s->death_phase <= 2 &&
         (/*4331E0/433E70 retain the real ordinary-wait C1 at lethal entry. */
          (gh_r600_reinforcement_resource(&m->b) && word(p + 0x17b4) == 1 && word(p + 0x17ac) == 1 &&
           word(p + 0x17a4) >= 1 && word(p + 0x17a8) >= 1 &&
           completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
           (bound_recovery_row(s, gh_r600_md0_dependency(word(p+0x564)) ? 0x98 : 0x10a8) ||
            bound_recovery_row(s, gh_r600_md0_dependency(word(p+0x564)) ? 0x414 : 0x1420))) ||
          gh_r501_square_result(m) || gh_enemy_r702_em24_body_death_entry(s->enemy) ||
          ((gh_r803_em1c_take19_binding(&m->b) || gh_r803_native_take19_binding(&m->b) ||
            gh_r600_reinforcement_resource(&m->b)) &&
           gh_enemy_r702_body_retained(s->enemy)));
}

#include "game_enemy_move_r702_armed_body_death.inc"
/* Give2E retains its actual non-player receipt; use the same original
 * MD0/MD1 default death tables without inventing a player Take19 ledger. */
static int r802_body_default_death_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->enemy && p && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == &s->enemy->timers &&
         s->runtime.entry->object.view.bytes == p &&
         (gh_r802_take19_binding(&s->runtime.motion->b) ||
          gh_r803_native_take19_binding(&s->runtime.motion->b) ||
          gh_r803_em1c_take19_binding(&s->runtime.motion->b) ||
          gh_r501_em17_resource(&s->runtime.motion->b) ||
          gh_r600_reinforcement_resource(&s->runtime.motion->b)) &&
         gh_enemy_r702_body_retained(s->enemy) && !p[0x2f7] && !positive_hp(p) &&
         (half(p + 0x2f4) == 2 || half(p + 0x2f4) == 0x202) && !invalid_registered_motion_witness(s);
}
static int r600_wall_timeout_death_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || !p || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || half(p + 0x2f4) != 0x202 || p[0x2f7] > 1 ||
      positive_hp(p) || invalid_registered_motion_witness(s) ||
      !gh_enemy_r600_wall_timeout_death(s->runtime.motion->b.model) || s->enemy->late19.source != s->player)
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (gh_r702_19_bound_death(m))
    return 1;
  if (s->death_phase == 2 && c->active && !c->complete &&
      gh_actor_motion_matches_pending_enemy_call(
          s->runtime.entry, c, m, (unsigned)s->reaction_resource_offset,
          (unsigned)s->reaction_resource_offset + 4, 0, 5, 2u * p[0x17c3], 1) &&
      gh_r702_19_death_parameters(&c->next, c->motion_offset, c->candidate_offset, c->start_frame_bits,
                                  c->blend_frames, c->flags))
    return 1;
  return !p[0x2f6] && p[0x2f7] == 1 && s->death_phase <= 2 && m->bound && m->complete &&
         m->sequence_valid && m->motion.offset == s->enemy->r600_wall_timeout_death.motion &&
         m->sequence_offset == s->enemy->r600_wall_timeout_death.sequence &&
         m->start_frame_bits == s->enemy->r600_wall_timeout_death.start &&
         m->blend_frames == s->enemy->r600_wall_timeout_death.blend &&
         m->flags == s->enemy->r600_wall_timeout_death.flags &&
         gh_actor_motion_matches_enemy_call(s->runtime.entry, m, 2, 1, 0);
}
/* 25FE30 preserves the sampled EM1D landing through phases 0..3,
 * the authored key drop and the fade. No new death motion is issued. */
static int r701_transformed_landing_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || !p || s->stage != 8 || s->dispatch_pc != 0x25e600 ||
      s->runtime.entry != &s->enemy->entry || s->runtime.motion != &s->enemy->motion.motion ||
      s->runtime.timers != &s->enemy->timers || s->runtime.entry->object.view.bytes != p ||
      !s->runtime.entry->b.work || s->runtime.entry->b.work->room != 0x701 ||
      !gh_r701_take19_owner(&s->runtime.motion->b) ||
      !((word(p + 0x564) == 0x22a && (half(p + 0x640) == 1 || half(p + 0x640) == 6)) ||
        (word(p + 0x564) == 0x225 && half(p + 0x640) == 5)) ||
      word(p + 0x560) != 0x3e3 || half(p + 0x2f4) != 0x202 || p[0x2f6] > 3 || p[0x2f7] || half(p + 0x54a) ||
      (word(p + 0x16d4) & 0x101000u) || (word(p + 0x16d0) & 0x200u) || p[0x17c3] > 1 || !gh_enemy_late_boss_19_retained(s->enemy, s->player) ||
      invalid_registered_motion_witness(s) ||
      (s->wait_resource.owner && !same_wait_resource(s, s->runtime.entry)))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  /* 250770 -> 25FE30 keeps the ground landing until 25F1F0 releases
   * it. The 560 sequence has three interval records, 568 has two.
   * The wall branch already passed its own entry check before release. */
  if (m->original_call.complete) {
    if (m->blend_frames != 5 || p[0x2f6] || s->death_phase > 1 ||
        !completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]))
      return 0;
  } else if (p[0x531] != 0xff || !(half(p + 0x62c) & 4u)) {
    /* 25F1F0 writes these fields only after the invocation is released. */
    return 0;
  }
  return m->complete && !m->start_frame_bits && m->flags == 2u * p[0x17c3] &&
         m->b.model == &s->runtime.entry->initialize.model.model &&
         m->b.resource == s->runtime.entry->resource.bytes &&
         m->b.resource_bytes == s->runtime.entry->resource.file_extent && r701_transform_sample(m, p) &&
         m->motion.frames && !(m->motion.flags & 1u) && isfinite(m->sequence_time) &&
         m->sequence_time >= 0 && m->sequence_time < m->motion.frames && !m->step_stage &&
         !m->sequence_stage && !m->sequence_pending;
}
static int r702_take19_death_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if(r701_transformed_landing_owner(s,p))return 1;
  if (r600_exit_released_motion(s, p))
    return 1;
  if (r600_wall_timeout_death_owner(s, p))
    return 1;
  /* Native0202 variant1 is a genuine209E10 out-of-world death. */
  if (s && s->enemy && p && s->runtime.entry == &s->enemy->entry &&
      s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == &s->enemy->timers &&
      s->runtime.entry->object.view.bytes == p && half(p + 0x2f4) == 0x202 && p[0x2f7] <= 1 &&
      !positive_hp(p) && !invalid_registered_motion_witness(s) &&
      gh_enemy_r600_void_death(s->runtime.motion->b.model)) {
    const gh_actor_motion *m = s->runtime.motion;
    const gh_actor_motion_call *c = &s->substate67_motion;
    if (gh_r702_19_bound_death(m))
      return 1;
    if (s->death_phase == 2 && c->active && !c->complete &&
        gh_actor_motion_matches_pending_enemy_call(
            s->runtime.entry, c, m, (unsigned)s->reaction_resource_offset,
            (unsigned)s->reaction_resource_offset + 4, 0, 5, 2u * p[0x17c3], 1) &&
        gh_r702_19_death_parameters(&c->next, c->motion_offset, c->candidate_offset, c->start_frame_bits,
                                    c->blend_frames, c->flags))
      return 1;
    return !p[0x2f6] && p[0x2f7] == 1 && s->death_phase <= 2 && m->bound && m->complete &&
           m->sequence_valid && m->motion.offset == s->enemy->r600_void_death.motion &&
           m->sequence_offset == s->enemy->r600_void_death.sequence &&
           m->start_frame_bits == s->enemy->r600_void_death.start &&
           m->blend_frames == s->enemy->r600_void_death.blend &&
           m->flags == s->enemy->r600_void_death.flags &&
           /*209E10 releases the original current C1, including the real
            * nonzero authored entry seek (stamp4 captured20.0). */
           gh_actor_motion_matches_enemy_call(s->runtime.entry,m,2,1,s->enemy->r600_void_death.start);
  }
  if(r802_body_default_death_owner(s,p))return 1;
  if(r702_armed_body_death_owner(s,p))return 1;
  if(r702_body_death_owner(s,p))return 1;
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p ||
      !gh_stage7_take19_owner(&s->runtime.motion->b) ||
      !gh_enemy_late_boss_19_retained(s->enemy, s->player) || p[0x2f7] ||
      (half(p + 0x2f4) != 0x102 && half(p + 0x2f4) != 0x202) || invalid_registered_motion_witness(s))
    return 0;
  if (gh_r702_19_bound_death(s->runtime.motion))
    return 1;
   if(!p[0x2f6]&&s->death_phase<=2&&gh_r702_19_wall_tail(s->runtime.motion)&&
    completed_registered_motion_call(s,0,3,2u*p[0x17c3]))return 1;
   /* The native R605 landing may already have completed25FE30 and
  * changed0102 to0202 before the next Move reaches25E600. Original
  *443CA0 then selectsF64/F6C; its existing pending/bound path takes over. */
   if ((half(p + 0x2f4) == 0x102 ||
        (half(p + 0x2f4) == 0x202 && gh_r605_em11_resource(&s->runtime.motion->b) &&
         same_wait_resource(s, s->runtime.entry))) &&
       !p[0x2f6] && s->death_phase <= 2 && gh_r702_19_landing_tail(s->runtime.motion) &&
       completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]) && ((half(p + 0x3ac) & 0x10u) || p[0x436]))
     return 1;
   const gh_actor_motion_call *c = &s->substate67_motion;
   return s->death_phase == 2 && c->active && !c->complete && s->wait_resource.owner &&
          same_wait_resource(s, s->runtime.entry) &&
          gh_actor_motion_matches_pending_enemy_call(
              s->runtime.entry, c, s->runtime.motion, (unsigned)s->reaction_resource_offset,
              (unsigned)s->reaction_resource_offset + 4, 0, 5, 2u * p[0x17c3], 1) &&
          gh_r702_19_death_parameters(&c->next, c->motion_offset, c->candidate_offset, c->start_frame_bits,
                                      c->blend_frames, c->flags);
}

#include "game_actor_motion_arena_md2.h"
#include "game_actor_motion_late19_death.h"
/*443CA0[265-205] ->25EF6C: both native sides name3818/C, no draw.
 * Keep the real depleted Give12 and the completed/pending C1 owner. */
static int r704_death_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if(s&&s->enemy&&s->runtime.entry==&s->enemy->entry&&s->runtime.motion==&s->enemy->motion.motion&&
     s->runtime.timers==&s->enemy->timers&&p==s->runtime.entry->object.view.bytes&&
     !invalid_registered_motion_witness(s)&&gh_r704_hold_death_binding(&s->runtime.motion->b))return 1;
  if (!s || !s->enemy || !p || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      !gh_enemy_r704_model(s->runtime.motion->b.model) || invalid_registered_motion_witness(s) ||
      !same_wait_resource(s, s->runtime.entry) || half(p + 0x54a) || p[0x2f7] || p[0x17c3] ||
      !word(p + 0x17ac) || word(p + 0x17ac) > 12 || word(p + 0x17b4) != 12 ||
      !gh_enemy_r704_fall_flags(word(p + 0x16d0) & ~0x30000u, word(p + 0x16d4) & ~2u) ||
      word(p + 0x6ec) || word(p + 0x6f0) || word(p + 0x708) || word(p + 0x744) || p[0x17b9] || p[0x17ba] ||
      p[0x17bb] || p[0x17bc] || p[0x17bd] != 2)
    return 0;
  const unsigned state = half(p + 0x2f4);
  if (state == 0x102 ? p[0x2f6] > 1 : state != 0x202 || (p[0x2f6] != 0 && p[0x2f6] != 5 && p[0x2f6] != 6))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, 0x3818,
                                                    0x381c, 0, 5, 0, 1) ||
         (bound_recovery_row(s, 0x3818) && registered_motion_invocation(s, 0, 5, 0, 1, 1));
}

#include "game_actor_motion_r703_square_death.h"
static int r703_square_death_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || p != s->enemy->entry.object.view.bytes ||
      invalid_registered_motion_witness(s) || !gh_r703_square_death_resource(&s->runtime.motion->b))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (gh_r703_square_death_row(m))
    return 1;
  if (s->death_phase == 2 && s->substate67_motion.active) {
    const unsigned row = (unsigned)s->reaction_resource_offset;
    return (row == 0x1760 || row == 0x1768) &&
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, row,
                                                      row + 4, 0, 5, 0, 1);
  }
  return word(p + 0x2f4) == 2u && s->death_phase <= 2 && m->bound && m->complete && m->sequence_valid &&
         !m->start_frame_bits && !m->blend_frames && !m->flags &&
         gh_actor_motion_matches_enemy_call(s->runtime.entry, m, 0, 1, 0) && bound_recovery_row(s, 0x3418);
}
int gh_enemy_r703_square_death_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  return s && q && r703_square_death_owner(s, m->root.bytes) && gh_r703_square_death_row(m->motion_owner) &&
         s->stage == 8 && s->dispatch_pc == 0x25e600 && s->pending_ai_pc == 0x25e790 &&
         s->death_phase == 4 && q == &s->reaction_sound && q->model == m && q->actor == &e->object.view &&
         q->bank == 1 && q->program == (int16_t)(half(m->root.bytes + 0x424) + 8u) && !q->other_actor &&
         !q->part && !q->argument7 && !q->argument8 && !q->sequence_owner && !q->sequence_record_index &&
         !q->sequence_surface && !memcmp(q->sequence_record, (const uint8_t[12]){0}, 12);
}
static int late19_death_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if(r703_square_death_owner(s,p))return 1;
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || !gh_late19_death_binding(&s->runtime.motion->b) ||
      !gh_enemy_late_boss_19_retained(s->enemy, s->player))
    return 0;
  /*250770: a successful25FE30 changes0401 directly to0202, keeping
   * the completed20BC/A58 wall C1. This skips the0102 death MOT bind.
   * 25F900 leaves the boss body in phases5/6 after its real reward/count. */
  if (s->stage == 8 && s->dispatch_pc == 0x25e600 && s->death_phase <= 1 &&
      (!s->pending_ai_pc || s->pending_ai_pc == 0x25f1f0) && gh_r804_entry_binding(&s->runtime.motion->b) &&
      half(p + 0x2f4) == 0x202 && (p[0x2f6] == 0 || p[0x2f6] == 5 || p[0x2f6] == 6) &&
      (word(p + 0x16d4) & 0x101000u) == 0x1000u && !(word(p + 0x16d0) & 0x200u) &&
      /* Services clears the entire Move cursor after each returned frame.
       * The original0202 selector, cleared transform-enable bit, retained
       * lethal source and exact wall C1 survive; the prior request does not. */
      completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) &&
      (bound_recovery_row(s, 0x20bc) || bound_recovery_row(s, 0xa58)) && p[0x436] &&
      s->runtime.motion->motion.frames && !(s->runtime.motion->motion.flags & 1u) &&
      number(word(p + 0x430)) == (float)(s->runtime.motion->motion.frames - 1))
    return 1;
  if (half(p + 0x2f4) == 0x102 && !p[0x2f6] && s->death_phase <= 2 &&
      gh_late19_bound_wall_tail(s->runtime.motion) &&
      completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]))
    return 1;
  if (gh_late19_bound_death(s->runtime.motion))
    return 1;
  /*25F1F0 releases the terminal C1 before ordinary alpha/timer fade.
  * The native producer receipt and exact terminal death row survive. */
  const gh_actor_motion *m = s->runtime.motion;
  /* Phase0 is the released25F1F0 corpse while2923E8 is still selecting
   * its item. The original increments phase only after that call returns. */
  if (half(p + 0x2f4) == 0x202 && p[0x2f6] <= 4 && !(word(p + 0x16d4) & 0x1000u) &&
      p[0x531] == 0xff && (half(p + 0x62c) & 4u) && !m->original_call.complete &&
      m->flags == 2u * p[0x17c3] && !m->start_frame_bits && m->blend_frames == 5 && m->bound &&
      m->complete && m->sequence_valid && half(p + 0x434) == m->flags && p[0x436] &&
      !(m->motion.flags & 1u) && m->motion.bytes == s->runtime.entry->resource.bytes &&
      m->motion.size == s->runtime.entry->resource.file_extent &&
      number(word(p + 0x430)) == (float)(m->motion.frames - 1) &&
      (word(p + 0x564) == 0x21f ? (bound_recovery_row(s, 0x17b0) || bound_recovery_row(s, 0x17b8))
                                : (bound_recovery_row(s, 0xb3c) || bound_recovery_row(s, 0xb44))))
    return 1;
  if (s->death_phase == 2 && s->substate67_motion.active) {
    const unsigned row = (unsigned)s->reaction_resource_offset;
    const int em1f = word(p + 0x564) == 0x21f;
    if ((em1f ? (row == 0x17b0 || row == 0x17b8) : (row == 0xb3c || row == 0xb44)) &&
        gh_actor_motion_matches_pending_enemy_call(&s->enemy->entry, &s->substate67_motion,
                                                   s->runtime.motion, row, row + 4, 0, 5, 2u * p[0x17c3],
                                                   1))
      return 1;
  }
  if (half(p + 0x2f4) != 0x102 || p[0x2f6] || s->death_phase > 2 ||
      !completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]) ||
      (!(half(p + 0x3ac) & 0x10u) && !p[0x436]))
    return 0;
  return word(p + 0x564) == 0x21f ? (bound_recovery_row(s, 0x16c0) || bound_recovery_row(s, 0x16c8))
                                  : (bound_recovery_row(s, 0xa10) || bound_recovery_row(s, 0xa18) ||
                                     bound_recovery_row(s, 0xa20));
}

#include "game_enemy_move_r202_escort_death.inc"
#include "game_enemy_move_r302_death.inc"
#include "game_enemy_move_late_death.inc"
#include "game_enemy_move_r201_wave_death.inc"
#include "game_enemy_move_r202_death.inc"

/*25F1F0 has completed the real lottery/count/fade. Its mode3 callback
 * removes this exact EMS owner, without declaring a general21F domain. */
int gh_enemy_r703_lethal19_retirement_owner(const gh_enemy202_move *s, const gh_enemy_actor *a)
{
  if (!s || !a || s->enemy != a || s->runtime.entry != &a->entry ||
      s->runtime.motion != &a->motion.motion || s->runtime.timers != &a->timers || s->stage != 8 ||
      s->dispatch_pc != 0x25e600 || s->pending_ai_pc != 0x25f1f0 || s->death_phase != 1 ||
      s->death_fade_phase != 10 || !a->entry.b.work || a->entry.b.work->room != 0x703 ||
      a->entry.request.object_kind != 0x21f || a->entry.request.dependency_kind != 0x21f)
    return 0;
  const uint8_t *p = a->entry.object.view.bytes;
  return p && word(p + 0x2f4) == 0x30202u && (word(p + 0x16d4) & 0x101002u) == 2u && !half(p + 0x54a) &&
         p[0x531] == 0xff && (half(p + 0x62c) & 4u) && isfinite(number(word(p + 0x600))) &&
         number(word(p + 0x600)) <= 0 && late19_death_owner(s, p);
}
static gh_actor_motion_status death_effect(gh_enemy202_move *s,int32_t effect,uint32_t mode)
{
    gh_actor_motion *motion=s->runtime.motion;
    if(!motion->b.effect)return stop(s,0x306200,GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t pc=0;
    gh_actor_motion_status status=motion->b.effect(motion->b.context,&motion->b.model->root,effect,mode,&pc);
    return status?stop(s,pc?pc:0x306200,status):GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy202_move_bind_devil_spawn(gh_enemy202_move *s,
 gh_enemy202_devil_spawn spawn,void *context)
{
    if(!s||!spawn)return GH_ACTOR_MOTION_ARGUMENT;
    if(s->devil_spawn&&(s->devil_spawn!=spawn||s->devil_spawn_context!=context))
        return GH_ACTOR_MOTION_BUSY;
    s->devil_spawn=spawn;
    s->devil_spawn_context=context;
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy202_move_bind_death_release(gh_enemy202_move *s,
    gh_enemy202_death_release release,void *context)
{
    if(!s||!release)return GH_ACTOR_MOTION_ARGUMENT;
    if(s->death_release&&(s->death_release!=release||s->death_release_context!=context))
        return GH_ACTOR_MOTION_BUSY;
    s->death_release=release;s->death_release_context=context;
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status count_death_and_mark_room(gh_enemy202_move *s,const uint8_t *p)
{
    const unsigned stamp=half(p+0x640);
    if(stamp==0xff)return GH_ACTOR_MOTION_OK;
    const gh_room_state *room=s->room_state;
    if(!room||!room->record||room->record->room!=s->enemy->b.entry.work->room||
       !room->active||room->size<12||room->active[8]>64||
       (size_t)room->active[8]>(room->size-12)/24)
        return stop(s,0x2bef60,GH_ACTOR_MOTION_UNSUPPORTED);
    for(unsigned i=0;i<room->active[8];++i){
        uint8_t *row=room->active+12+24*i;
        if(row[0x13]!=stamp)continue;
        if(row[0x14]!=1){
            const unsigned rank=heat_category(s);
            const gh_core_save_view save=s->enemy->b.entry.save;
            if(!rank||rank>5||!save.bytes||save.size<GH_CORE_SAVE_BYTES)
                return stop(s,0x1fbe40,GH_ACTOR_MOTION_UNSUPPORTED);
            uint8_t *local=save.bytes+0x8c+2*(rank-1);
            uint8_t *total=save.bytes+0xbac+2*(rank-1);
            put_half(local,(uint16_t)(half(local)+1));
            put_half(total,(uint16_t)(half(total)+1));
            row[0x14]=1;
        }
        break;
    }
    return GH_ACTOR_MOTION_OK;
}

enum {
    DEATH_FADE_PRIMARY_EFFECT = 1,
    DEATH_FADE_SECONDARY_EFFECT = 2,
    DEATH_FADE_RELEASE_MOTION = 3,
    DEATH_DROP_BEGIN = 4,
    DEATH_DROP_PITY = 5,
    DEATH_DROP_CURRENCY_DRAW = 6,
    DEATH_DROP_CURRENCY = 7,
    DEATH_DROP_COMPLETE = 8,
    DEATH_FADE_ADVANCE = 9,
    DEATH_FADE_RELEASE_ACTOR = 10,
    DEATH_FADE_TAIL = 11,
    DEATH_DROP_FALLBACK_DRAW = 12,
    DEATH_DROP_FALLBACK_SPAWN = 13,
    DEATH_DROP_FALLBACK_NEARBY = 14,
    DEATH_DROP_FALLBACK_CONTINUES = 15,
    DEATH_DROP_AUTHORED = 16,
    DEATH_DROP_DEVIL_COUNTED = 17,
    DEATH_TRANSFORM_BURST = 18,
    DEATH_TRANSFORM_FLASH = 19,
    DEATH_TRANSFORM_SOUND6 = 20,
    DEATH_TRANSFORM_SOUND3 = 21,
};

/* Declare the native MD2 domain before source validation, so a stale
 * acquisition cannot fall through a historical placement exception. */
int gh_enemy_r201_operator206_key_drop(const gh_enemy202_move *s, const gh_enemy_actor *a, uint16_t kind)
{
  if (!s || !a || s->enemy != a || s->runtime.entry != &a->entry ||
      s->runtime.motion != &a->motion.motion || s->runtime.timers != &a->timers || kind != 0x3d9 ||
      s->death_item != kind || s->stage != 8 || s->dispatch_pc != 0x25e600 ||
      s->pending_ai_pc != 0x25f1f0 || s->death_phase != 1 || s->death_fade_phase != DEATH_DROP_AUTHORED ||
      !gh_r201_operator206_resource(&a->motion.motion.b) ||
      !gh_r202_escort_bound_death(&a->motion.motion) ||
      (s->death_drop.selected_kind && s->death_drop.selected_kind != kind))
    return 0;
  const uint8_t *p = a->entry.object.view.bytes;
  return word(p + 0x2f4) == 0x202u && word(p + 0x560) == 0x3d9 && p[0x436] &&
         (word(p + 0x16d4) & 0x101002u) == 2u && p[0x531] == 0xff && (half(p + 0x62c) & 4u) &&
         !a->motion.motion.original_call.complete;
}

int gh_enemy_r205_carrier_death_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  if (!m || !q || !m->enemy_entry || !m->motion_owner ||
      (!gh_r205_carrier_resource(&m->motion_owner->b) &&
       !gh_r301_guard_death_resource(&m->motion_owner->b)) ||
      !gh_r200_em28_death_bound(m->motion_owner))
    return 0;
  const gh_enemy202_move *s = m->enemy_entry->reaction_move;
  return s && s->enemy && s->runtime.entry == m->enemy_entry && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == m->motion_owner && s->runtime.motion == &s->enemy->motion.motion &&
         s->dispatch_pc == 0x25e600 && s->pending_ai_pc == 0x25e790 && s->death_phase == 4 &&
         q == &s->reaction_sound && q->model == m && q->actor == &m->enemy_entry->object.view &&
         q->bank == 1 && q->program == 8 && !half(m->root.bytes + 0x424) && !q->other_actor && !q->part &&
         !q->argument7 && !q->argument8 && !q->sequence_owner && !q->sequence_record_index &&
         !q->sequence_surface && !memcmp(q->sequence_record, (const uint8_t[12]){0}, 12);
}
int gh_enemy_r205_carrier_key_drop(const gh_enemy202_move *s, const gh_enemy_actor *a, uint16_t kind)
{
  if (!s || !a || s->enemy != a || s->runtime.entry != &a->entry ||
      s->runtime.motion != &a->motion.motion || s->runtime.timers != &a->timers || kind != 0x3d9 ||
      s->death_item != kind || s->stage != 8 || s->dispatch_pc != 0x25e600 ||
      s->pending_ai_pc != 0x25f1f0 || s->death_phase != 1 || s->death_fade_phase != DEATH_DROP_AUTHORED ||
      !gh_r205_carrier_resource(&a->motion.motion.b) || !gh_r200_em28_death_paid(&a->motion.motion.b) ||
      !gh_r200_em28_death_row(&a->motion.motion) ||
      (s->death_drop.selected_kind && s->death_drop.selected_kind != kind))
    return 0;
  const uint8_t *p = a->entry.object.view.bytes;
  return word(p + 0x2f4) == 0x202u && word(p + 0x560) == kind && p[0x436] &&
         (word(p + 0x16d4) & 0x101002u) == 2u && p[0x531] == 0xff && (half(p + 0x62c) & 4u) &&
         !a->motion.motion.original_call.complete && !a->timers.held;
}
int gh_enemy_r205_carrier_retirement_owner(const gh_enemy202_move *s, const gh_enemy_actor *a)
{
  if (!s || !a || s->enemy != a || s->runtime.entry != &a->entry ||
      s->runtime.motion != &a->motion.motion || s->runtime.timers != &a->timers || s->stage != 8 ||
      s->dispatch_pc != 0x25e600 || s->pending_ai_pc != 0x25f1f0 || s->death_phase != 1 ||
      s->death_fade_phase != DEATH_FADE_RELEASE_ACTOR ||
      (!gh_r205_carrier_resource(&a->motion.motion.b)&&!gh_r301_guard_death_resource(&a->motion.motion.b)) ||
      !gh_r200_em28_death_paid(&a->motion.motion.b) || !gh_r200_em28_death_row(&a->motion.motion))
    return 0;
  const uint8_t *p = a->entry.object.view.bytes;
  const unsigned item=a->entry.request.object_kind==0x270?0x3c3:0x3d9;
  return word(p + 0x2f4) == 0x30202u && word(p + 0x560) == item && p[0x436] &&
         (word(p + 0x16d4) & 0x101002u) == 2u && p[0x531] == 0xff && (half(p + 0x62c) & 4u) &&
         (word(p + 0x16d0) & 0x30000u) == 0x30000u && p[0x617] == 1 &&
         !a->motion.motion.original_call.complete && isfinite(number(word(p + 0x600))) &&
         number(word(p + 0x600)) <= 0 && isfinite(number(word(p + 0x24c))) &&
         number(word(p + 0x24c)) == 0 && !a->timers.held;
}

static int registered_md2_drop_domain(const gh_enemy202_move *s)
{
 if(s&&s->enemy&&r300_md2_square_death_owner(s,s->enemy->entry.object.view.bytes))return 1;
 return s->enemy&&s->runtime.entry==&s->enemy->entry&&
    s->runtime.motion==&s->enemy->motion.motion&&
    (s->runtime.entry->request.object_kind==0x202||
     (s->runtime.entry->b.work&&r103_arena_em0a(s->runtime.entry)))&&
    s->runtime.entry->request.dependency_kind==0x20a;
}

static int r101_md3_drop_domain(const gh_enemy202_move *s)
{
    return s->enemy&&s->runtime.entry==&s->enemy->entry&&
        s->runtime.entry->request.dependency_kind==0x20f&&
        s->runtime.entry->b.work&&s->runtime.entry->b.work->room==0x101;
}

static int arena_pair_drop_domain(const gh_enemy202_move *s)
{
    if(!s->enemy||s->enemy->entry.request.object_kind!=0x204)return 0;
    const unsigned dependency=s->enemy->entry.request.dependency_kind;
    return dependency==0x200||dependency==0x203;
}

/* 273D30's ordinary mode-one call uses the dying actor's F0 alias. Its
 * released clip is no longer a source of either the position or the item. */
/* Like 25F1F0's currency branch, a successful pity roll keeps the R104
 * boss in phase 5. Keep the final call through item spawn. 25EBA4 uses
 * ACC/AD4 for standing death, while 25EE9C binds B44 on a SEQ200 fall. */
static int r104_retained_fallback_drop(const gh_enemy202_move *s)
{
  if (!s->enemy || s->runtime.entry != &s->enemy->entry || s->runtime.motion != &s->enemy->motion.motion)
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (!gh_actor_motion_r104_wall_resource(&m->b) || m->b.resource_bytes < 0xadc ||
      m->b.model != &s->enemy->entry.initialize.model.model)
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  if (word(p + 0x2f4) != 0x50202u || half(p + 0x54a) || !p[0x436] ||
      (word(p + 0x16d4) & 0x101002u) != 0x1002u || word(p + 0x560) != 0xffff)
    return 0;
  if (gh_actor_motion_r104_wall_call(m, 5))
    return gh_actor_motion_r104_wall_row(m, 0xacc) || gh_actor_motion_r104_wall_row(m, 0xad4);
  return half(p + 0x3ac) == 0x208 && m->motion.frames == 61 && bound_recovery_row(s, 0xb44) &&
         (gh_r104_fatal_contact(p) || (!word(p + 0x17ac) && word(p + 0x17b4) == 12)) &&
         m->blend_frames == 5 && m->flags == 2u * p[0x17c3] &&
         gh_actor_motion_matches_enemy_call(&s->enemy->entry, m, 2, 0, 0);
}

/* EM05 uses the same ordinary25F1F0 ->2923E8 lottery. 2A8718 has
 * released the invocation before the draw; authenticate the retained real
 * 1760/1768 C1 and its registered ledger, not original_call.complete. */
static int r202_escort_drop_domain(const gh_enemy202_move *s)
{
  const gh_enemy_entry *e = s->runtime.entry;
  return e && e->b.work && e->b.work->room == 0x202 && e->request.dependency_kind == 0x205 &&
         (e->request.entry_number == 1 || e->request.entry_number == 2);
}
/* 25F1F0 releases the call before the 2923E8 lottery. Retain the
 * terminal MD0/MD4 pair and the real 3B7 owner's paid-hit ledger. */
static int r204_3b7_corpse(const gh_enemy202_move *s, unsigned phase)
{
  const gh_enemy_actor *a = s->enemy;
  const gh_actor_motion *m = s->runtime.motion;
  if (!a || s->runtime.entry != &a->entry || m != &a->motion.motion || s->runtime.timers != &a->timers ||
      s->stage != 8 || s->dispatch_pc != 0x25e600 || s->pending_ai_pc != 0x25f1f0 || s->death_phase != 1 ||
      (!gh_r204_3b7_death_resource(&m->b)&&!gh_r204_unarmed_death_resource(&m->b)) || m->original_call.complete || a->timers.held ||
      a->timers.room_weapon_factory || a->timers.room_weapon_handle)
    return 0;
  /* Unlike a bare hand, 26B228 leaves this registered factory on the
   * owner's loose list until the game transfers it to the room. */
  if (a->timers.loose) {
    const gh_enemy_weapon_init *w = gh_enemy_timers_loose_weapon_runtime(&a->timers);
    if (!w || !gh_enemy_timers_loose_chain_is_registered(&a->timers) ||
        !gh_r204_dropped3b7_factory(w->weapon, &w->model) ||
        w->weapon->loose_source_handle != a->entry.handle)
      return 0;
  }
  const uint8_t *p = a->entry.object.view.bytes;
  const unsigned unarmed_row=gh_r204_unarmed_death_row(m);
  const size_t row=unarmed_row?unarmed_row:m->motion.frames==41?0x338:0x340;
  return a->entry.object.view.alias_f0 && word(p + 0x2f4) == (0x202u | phase << 16) &&
         word(p + 0x560) == 0xffff && (word(p + 0x16d4) & 0x101002u) == 2u && p[0x436] &&
         p[0x531] == 0xff && (half(p + 0x62c) & 4u) &&          (unarmed_row || m->motion.frames==41 || m->motion.frames==39) &&
         m->motion.offset == word(m->b.resource + row) &&
         m->sequence_offset == word(m->b.resource + row + 4);
}
static int r204_3b7_fallback_drop(const gh_enemy202_move *s)
{
  return r204_3b7_corpse(s, 0);
}

int gh_enemy_r201_pair_retirement_owner(const gh_enemy202_move *s, const gh_enemy_actor *a)
{
  if (!s || !a || s->enemy != a || s->death_fade_phase != DEATH_FADE_RELEASE_ACTOR ||
      s->pending_ai_pc != 0x25f1f0 || s->death_phase != 1 || s->stage != 8 ||
      !gh_r201_pair205_death_model(&a->entry.initialize.model.model))
    return 0;
  const uint8_t *p = a->entry.object.view.bytes;
  return word(p + 0x2f4) == 0x30202u && r202_escort_death_owner(s, p) &&
         (word(p + 0x16d0) & 0x30000u) == 0x30000u && p[0x617] == 1 && isfinite(number(word(p + 0x600))) &&
         number(word(p + 0x600)) <= 0 && number(word(p + 0x24c)) == 0;
}

/* 25F1F0 has already consumed the death C1 by phase3. The two
 * ambushers still own their MD2 clip and clamped debit until unlink. */
int gh_enemy_r301_pair_retirement_owner(const gh_enemy202_move *s, const gh_enemy_actor *a)
{
  if (!s || !a || s->enemy != a || s->runtime.entry != &a->entry ||
      s->runtime.motion != &a->motion.motion || s->runtime.timers != &a->timers || s->stage != 8 ||
      s->dispatch_pc != 0x25e600 || s->pending_ai_pc != 0x25f1f0 || s->death_phase != 1 ||
      s->death_fade_phase != DEATH_FADE_RELEASE_ACTOR ||
      !gh_r301_em0c_square_death_paid(&a->motion.motion.b) ||
      !gh_r300_md2_square_death_row(&a->motion.motion) || a->motion.motion.original_call.complete)
    return 0;
  const uint8_t *p = a->entry.object.view.bytes;
  return word(p + 0x2f4) == 0x30202u && word(p + 0x560) == 0xffffu && p[0x436] &&
         (word(p + 0x16d4) & 0x101002u) == 2u && (half(p + 0x62c) & 4u) &&
         (word(p + 0x16d0) & 0x30000u) == 0x30000u && p[0x617] == 1 && isfinite(number(word(p + 0x600))) &&
         number(word(p + 0x600)) <= 0 && number(word(p + 0x24c)) == 0;
}
int gh_enemy_r300_retirement_owner(const gh_enemy202_move *s, const gh_enemy_actor *a)
{
  if (!s || !a || s->enemy != a || s->runtime.entry != &a->entry ||
      s->death_fade_phase != DEATH_FADE_RELEASE_ACTOR || !a->entry.b.work ||
      a->entry.b.work->room != 0x300 || a->entry.request.object_kind != 0x20b ||
      !gh_enemy_stage3_is_cem00_entry(&a->entry.request, 0x300) ||
      !gh_enemy_entry_model_has_registered_resource(&a->entry.initialize.model.model) ||
      !a->entry.object.view.bytes || a->entry.object.view.size < 0x1978)
    return 0;
  const uint8_t *p = a->entry.object.view.bytes;
  return half(p + 0x640) == a->entry.request.entry_number && half(p + 0x2fe) == 0x20b && !half(p + 0x54a) &&
         word(p + 0x2f4) == 0x30202 && (word(p + 0x16d4) & 2u) &&
         (word(p + 0x16d0) & 0x30000u) == 0x30000u && p[0x617] == 1 && number(word(p + 0x600)) <= 0 &&
         number(word(p + 0x24c)) == 0;
}

int gh_enemy_r204_retirement_owner(const gh_enemy202_move *s, const gh_enemy_actor *a)
{
  if (!s || !a || s->enemy != a || s->death_fade_phase != DEATH_FADE_RELEASE_ACTOR ||
      !r204_3b7_corpse(s, 3))
    return 0;
  const uint8_t *p = a->entry.object.view.bytes;
  return (word(p + 0x16d0) & 0x30000u) == 0x30000u && p[0x617] == 1 && isfinite(number(word(p + 0x600))) &&
         number(word(p + 0x600)) <= 0 && isfinite(number(word(p + 0x24c))) && number(word(p + 0x24c)) == 0;
}
static int r202_escort_fallback_drop(const gh_enemy202_move *s)
{
  const gh_enemy_actor *a = s->enemy;
  const gh_actor_motion *m = s->runtime.motion;
  if (!r202_escort_drop_domain(s) || !a || s->runtime.entry != &a->entry || m != &a->motion.motion ||
      s->runtime.timers != &a->timers || !gh_r202_escort_bound_death(m) || a->timers.held ||
      a->timers.loose || a->timers.room_weapon_factory || a->timers.room_weapon_handle ||
      a->timers.room_weapon_stage || a->timers.room_weapon_drop_stage)
    return 0;
  const uint8_t *p = a->entry.object.view.bytes;
  return a->entry.object.view.alias_f0 && word(p + 0x2f4) == 0x202u && word(p + 0x560) == 0xffff &&
         (word(p + 0x16d4) & 0x101002u) == 2u && p[0x436] && p[0x531] == 0xff && (half(p + 0x62c) & 4u) &&
         half(p + 0x570) == 0xffff && word(p + 0x574) == 2 && !m->original_call.complete;
}

static int r400_registered_fallback_drop(const gh_enemy202_move *s)
{
  return s && s->enemy && s->stage == 8 && s->dispatch_pc == 0x25e600 && s->pending_ai_pc == 0x25f1f0 &&
         s->death_phase == 1 && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == &s->enemy->timers &&
         gh_r400_dead_drop_owner(s->enemy);
}
/*25F1F0 has released the completed native death C1, before its
 * unchanged original lottery. Keep the producer receipt and exact EMS. */
/*25FE30 success preserves the real landing C1 and publishes0202;
 *25F1F0 releases that C1 before292048. This is not a terminal death MOT.
 *REL's already assigned3E3 must still win over the older TXE9C1 bonus.*/
static int r701_transformed_key_corpse(const gh_enemy202_move *s, const uint8_t *p)
{
  return r701_transformed_landing_owner(s, p) && !s->runtime.motion->original_call.complete && s->pending_ai_pc == 0x25f1f0 && s->death_phase == 1 &&
         !p[0x2f6] && (word(p + 0x16d4) & 0x101002u) == 2u;
}
static int r702_take19_corpse(const gh_enemy202_move *s, const uint8_t *p)
{
  if(r701_transformed_key_corpse(s,p))return 1;
  if (!s || !s->enemy || s->stage != 8 || s->dispatch_pc != 0x25e600 || s->pending_ai_pc != 0x25f1f0 ||
      s->death_phase != 1 || !r702_take19_death_owner(s, p) || word(p + 0x2f4) != 0x202u ||
      (word(p + 0x16d4) & 0x101002u) != 2u || !p[0x436] || p[0x531] != 0xff || !(half(p + 0x62c) & 4u))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  return !m->original_call.complete && m->motion.frames && !(m->motion.flags & 1u) &&
         number(word(p + 0x430)) == (float)(m->motion.frames - 1);
}
/* REL 1A0 and C30 assign the key cards after 207DE0 selected the TXE
 * bonus. The current actor item at +560 takes priority at 292048. */
static int r701_take19_key(const gh_enemy202_move *s, const uint8_t *p)
{
  const unsigned stamp = half(p + 0x640);
  return word(p + 0x560) == 0x3e3 &&
         ((word(p + 0x564) == 0x22a && (stamp == 1 || stamp == 6)) ||
          (word(p + 0x564) == 0x225 && stamp == 5)) &&
         r702_take19_corpse(s, p) && gh_r701_take19_owner(&s->runtime.motion->b);
}

static int r702_take19_authored_currency(const gh_enemy202_move *s, const uint8_t *p)
{
  return r702_take19_corpse(s, p) &&
         (gh_r702_armed_binding(&s->runtime.motion->b) ||
          /* 207DE0 gives the exchanged R600 entries the same
           * 3C3 / 9C1 draw. Keep the item selected at creation. */
          (gh_r600_reinforcement_resource(&s->runtime.motion->b) &&
           (word(p + 0x564) == 0x228 || word(p + 0x564) == 0x22c)) ||
          /* The second TXE228 placement carries no weapon. Its entry can
           * select the same authored item as the armed placement. */
          (s->runtime.entry->request.entry_number == 9 && word(p + 0x564) == 0x228 &&
           gh_r702_plain_binding(&s->runtime.motion->b)) ||
          /* Stamp10's authored TXE24D currency is independent of the last
           * damage source. The outer corpse certificate already proves either
           * the retained playerTake19 or the separately captured Give2E death. */
          ((s->runtime.entry->request.entry_number == 1 || s->runtime.entry->request.entry_number == 10) &&
           word(p + 0x564) == 0x24d && gh_r702_em25_binding(&s->runtime.motion->b))) &&
         s->enemy->entry.exchange_item == 0x3c3 && gh_enemy_entry_has_exchange_item(&s->enemy->entry) &&
         word(p + 0x560) == 0x3c3;
}

static int stage8_retained_death(const gh_enemy202_move *, const uint8_t *);
/*25B30C invokes273D30 before publishing0202v1. R401's true
 *FFFF no-item value can take either the currency arm or292650's
 *original lottery. Retain only the completed lethal2374 ownC1. */
static int r401_native19_fallback_domain(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->enemy && p && s->stage == 8 && s->dispatch_pc == 0x24c0f0 &&
         s->pending_ai_pc == 0x25b158 && s->state1_phase == 202 && s->death_phase == 0 &&
         s->runtime.entry == &s->enemy->entry && s->runtime.motion == &s->enemy->motion.motion &&
         s->runtime.timers == &s->enemy->timers && s->runtime.entry->b.work &&
         s->runtime.entry->b.work->room == 0x401 && s->runtime.entry->request.object_kind == 0x275 &&
         s->runtime.entry->request.dependency_kind == 0x275 && s->runtime.entry->object.view.bytes == p &&
         word(p + 0x2f4) == 0x11901u && word(p + 0x560) == 0xffffu && (word(p + 0x16d4) & 2u) &&
         r700_native19_owner(s, p) && card_attack_ended(s->runtime.motion, p, 32, 0) &&
         completed_interval_sample(s->runtime.motion, p, 0);
}
static int registered_default_drop_owner(const gh_enemy202_move *s)
{
  if(s&&s->enemy&&r401_native19_fallback_domain(s,s->enemy->entry.object.view.bytes))return 1;
  /* An ordinary0202 primary21F has no1000 bit. Its released corpse
   * still runs292650 with exactly the same
   * original lottery; retain its lethal source and released terminal C1. */
  if (s && s->enemy && s->stage == 8 && s->dispatch_pc == 0x25e600 && s->pending_ai_pc == 0x25f1f0 &&
      s->death_phase == 1 && s->runtime.entry == &s->enemy->entry &&
      s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == &s->enemy->timers &&
      s->runtime.entry->b.work && s->runtime.entry->b.work->room == 0x703 &&
      s->runtime.entry->request.object_kind == 0x21f && s->runtime.entry->object.view.bytes &&
      word(s->runtime.entry->object.view.bytes + 0x2f4) == 0x202u &&
      (word(s->runtime.entry->object.view.bytes + 0x16d4) & 0x101002u) == 2u) {
    const uint8_t *p = s->runtime.entry->object.view.bytes;
    return p && s->runtime.entry->object.view.alias_f0 && word(p + 0x2f4) == 0x202u &&
           (word(p + 0x16d4) & 0x101002u) == 2u && word(p + 0x560) == 0xffffu && late19_death_owner(s, p) &&
           !s->runtime.motion->original_call.complete && p[0x531] == 0xff && (half(p + 0x62c) & 4u);
  }

  if (s && s->enemy && r702_take19_corpse(s, s->enemy->entry.object.view.bytes)) {
    const gh_enemy_entry *e = &s->enemy->entry;
    const uint8_t *p = e->object.view.bytes;
    return word(p + 0x560) == 0xffffu || (e->exchange_item == 0x9c1 && gh_enemy_entry_has_exchange_item(e));
  }
    if(s->runtime.entry&&s->runtime.entry->b.work&&s->runtime.entry->b.work->room==0x400)
        return r400_registered_fallback_drop(s);
    if(r202_escort_drop_domain(s))return r202_escort_fallback_drop(s);
    if(r204_3b7_fallback_drop(s)||r104_retained_fallback_drop(s))return 1;
    /* R202 and late bosses retain their original model through the 273D30
     * fallback draw. Verify the completed death and retained flag first. */
    if (s->enemy && (stage8_retained_death(s, s->enemy->entry.object.view.bytes) ||
                     late19_death_owner(s, s->enemy->entry.object.view.bytes) ||
                     late_death_owner(s, s->enemy->entry.object.view.bytes) ||
                     r202_death_owner(s, s->enemy->entry.object.view.bytes) ||
                     r704_death_owner(s, s->enemy->entry.object.view.bytes) ||
                     r804_weak_square_death_owner(s, s->enemy->entry.object.view.bytes) ||
                     (s->runtime.motion && gh_r506_native_resource(&s->runtime.motion->b) &&
                      s->enemy->entry.request.entry_number == 3 &&
                      r702_take19_death_owner(s, s->enemy->entry.object.view.bytes)))) {
      const uint8_t *p = s->enemy->entry.object.view.bytes;
      if (word(p + 0x2f4) == 0x50202u && (word(p + 0x16d4) & 0x101002u) == 0x1002u &&
          (word(p + 0x560) == 0xffff ||
           /* Original9C1 sentinel skips292620's direct factory and
            * rejoins292650's ordinary lottery on this retained corpse. */
           (word(p + 0x560) == 0x9c1 && s->runtime.motion &&
            gh_r803_native_take19_binding(&s->runtime.motion->b))) &&
          p[0x436])
        return 1;
    }
    /* Retained R302 uses the same273D30 fallback before REL observes phase6.
     * Its1000 bit deliberately survives; ordinary corpse rules below do not. */
    if(s->enemy&&s->runtime.entry==&s->enemy->entry&&r302_death_owner(s,s->enemy->entry.object.view.bytes)){
        const uint8_t *p=s->enemy->entry.object.view.bytes;
        if(word(p+0x2f4)==0x50202u&&(word(p+0x16d4)&0x101002u)==0x1002u&&
           word(p+0x560)==0xffff&&p[0x436]&&gh_r302_bound_death(s->runtime.motion))return 1;
    }
    if(!s->enemy||s->runtime.entry!=&s->enemy->entry||
       s->runtime.motion!=&s->enemy->motion.motion)return 0;
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_title_player_view *actor=&entry->object.view;
    const gh_actor_model *model=&entry->initialize.model.model;
    const int indirect=entry->exchange_item==0x9c1&&gh_enemy_entry_has_exchange_item(entry)&&
        (gh_enemy_entry_model_is_r105_em27(model)||gh_enemy_entry_model_is_r103_balcony(model)||
         gh_enemy_em27_unarmed_exchange(s->enemy)||
         gh_enemy_entry_model_is_r101_wave4(model)||
  (entry->b.work->room==0x101&&gh_enemy_entry_model_is_placed_em27(model)));
    return (indirect||gh_enemy_entry_model_is_default_counter(model)||
        (r101_md3_drop_domain(s)&&r101_arena_em0f(s->enemy)&&
         gh_enemy202_is_r101_em0f_defeat(actor)&&entry->initialize.model.occurrence==3&&
         entry->request.entry_number==half(actor->bytes+0x640))||
        (arena_pair_drop_domain(s)&&arena_unarmed_pair_owner(s,actor->bytes,
            entry->request.dependency_kind==0x203))||
        (registered_md2_drop_domain(s)&&(entry->request.object_kind==0x204?
            gh_effect_registered_em0a_charge_owner(model,actor):
            (gh_r300_md2_square_death_resource(&s->runtime.motion->b)||
             gh_actor_motion_registered_em0a_resource(&s->runtime.motion->b)))))&&
        gh_enemy_entry_model_has_registered_resource(model)&&s->runtime.motion->b.model==model&&
        actor->alias_f0&&half(actor->bytes+0x2f4)==0x0202&&!actor->bytes[0x2f6]&&
        !actor->bytes[0x2f7]&&!half(actor->bytes+0x54a)&&(indirect||word(actor->bytes+0x560)==0xffff)&&
        (word(actor->bytes+0x16d4)&0x101002u)==2u;
}

/* 292650 chooses the original item after the pity threshold succeeds. */
static gh_actor_motion_status fallback_death_item_00292650(gh_enemy202_move *s)
{
    gh_enemy_actor *enemy=s->enemy;
    gh_game_init_state *init=enemy->b.entry.init;
    const gh_core_save_view save=enemy->b.entry.save;
    if(init->random.index>624||!save.bytes||save.size<GH_CORE_SAVE_BYTES)
        return stop(s,0x31d000,GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t draw;
    if(gh_game_mt_next_0030f348(&init->random,&draw))
        return stop(s,0x31d000,GH_ACTOR_MOTION_UNSUPPORTED);
    float probability=number(gh_frame_unit_bits_0030f518_word(draw));
    unsigned kind=probability>=.9f?0x3df:probability>=.85f?0x3e2:probability>=.5f?0x3e0:0x3c1;
    if(kind==0x3c1||kind==0x3e0){
        if(gh_game_mt_next_0030f348(&init->random,&draw))
            return stop(s,0x31d000,GH_ACTOR_MOTION_UNSUPPORTED);
        probability=number(gh_frame_unit_bits_0030f518_word(draw));
        if(kind==0x3e0)kind=probability>=.95f?0x3de:probability>=.75f?0x3e1:0x3e0;
        else {
            kind=probability>=.95f?0x3d0:probability>=.85f?0x3d1:probability>=.55f?0x3c8:0x3c1;
            if(kind==0x3d0&&heat_category(s)>2){
                if(gh_game_mt_next_0030f348(&init->random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                if(draw&1u)kind=0x3d1;
            }
        }
    }
    s->death_item=(uint16_t)kind;
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status finish_death_item_00292804(gh_enemy202_move *s,unsigned kind)
{
    gh_game_init_state *init=s->enemy->b.entry.init;
    const gh_core_save_view save=s->enemy->b.entry.save;
    uint32_t draw;
    if(init->continue_count>=4&&save.bytes[0x1f]!=2){
        s->death_fade_phase=DEATH_DROP_FALLBACK_CONTINUES;return stop(s,0x292828,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    if(gh_game_mt_next_0030f348(&init->random,&draw))
        return stop(s,0x31d000,GH_ACTOR_MOTION_UNSUPPORTED);
    if(number(gh_frame_unit_bits_0030f518_word(draw))>=.75f)
        kind=word(s->enemy->entry.object.view.bytes+0x560)==0x9c1?0x3c3:0x3c4;
    if(word(init->enemies+0x5a8)==kind){
        if(gh_game_mt_next_0030f348(&init->random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        kind=(draw&1u)?0x3c1:0x3c8;
    }
    s->death_item=(uint16_t)kind;
    s->death_drop.selected_kind=(uint16_t)kind;
    s->death_fade_phase=DEATH_DROP_FALLBACK_SPAWN;
    return GH_ACTOR_MOTION_OK;
}

static int r100_opening_death_drop(const gh_boot_work *work,const uint8_t *actor)
{
    const unsigned stamp=half(actor+0x640);
    const uint32_t dependency=word(actor+0x564);
    return work->room==0x100&&!actor[0x1650]&&
        ((stamp==19&&dependency==0x203)||(stamp==20&&dependency==0x200));
}

static int fallback_drop_owner(gh_enemy202_move *s,const uint8_t *p)
{
  if(r401_native19_fallback_domain(s,p)){s->death_drop_registered=1;return 1;}
  if (s->runtime.entry && s->runtime.entry->b.work && s->runtime.entry->b.work->room == 0x400) {
    if (!r400_registered_fallback_drop(s))
      return 0;
    s->death_drop_registered = 1;
    return 1;
  }
  if ((s->runtime.entry && s->runtime.entry->b.work &&
       gh_enemy252_is_r302_entry(&s->runtime.entry->request, s->runtime.entry->b.work->room)) ||
      r204_3b7_fallback_drop(s) || r104_retained_fallback_drop(s) || r704_death_owner(s, p) || late19_death_owner(s, p) ||
      late_death_owner(s, p) || r202_death_owner(s, p) || r202_escort_drop_domain(s) ||
      s->death_drop_registered || registered_md2_drop_domain(s) || r101_md3_drop_domain(s) ||
      arena_pair_drop_domain(s) || r702_take19_death_owner(s,p) ||
      gh_enemy_entry_model_is_default_counter(&s->enemy->entry.initialize.model.model)) {
    if (!registered_default_drop_owner(s))
      return 0;
    s->death_drop_registered = 1;
    return 1;
  }
    const gh_enemy_entry *entry=&s->enemy->entry;
    const gh_boot_work *work=s->enemy->b.entry.work;
    const int opening=r100_opening_death_drop(work,p);
    const int west=r100_at2_formation(work,p)||r100_at2_enemy(work,p)||opening;
    const int side=r101_arena_airborne(s->enemy)&&
        ((word(p+0x564)==0x200&&half(p+0x640)==0x16)||
         (word(p+0x564)==0x203&&half(p+0x640)==0x20));
    const int east=r102_em03_stamp8(work,p)&&gh_enemy_entry_model_is_registered(&entry->initialize.model.model);
    return west||side||east||r102_em00_stamp3(work,p)||
        registered_r102_area11_stun_owner(s,p)||r101_arena_em27(work,p);
}

int gh_enemy202_move_has_selected_fallback_drop(const gh_enemy202_move *s,
    const gh_enemy_actor *enemy,uint16_t kind)
{
  return s && enemy && s->enemy == enemy && s->stage == 8 &&
         (s->dispatch_pc == 0x25e600 || r401_native19_fallback_domain(s, enemy->entry.object.view.bytes)) &&
         (s->pending_ai_pc == 0x25f1f0 ||
          r401_native19_fallback_domain(s, enemy->entry.object.view.bytes)) &&
         s->death_fade_phase == DEATH_DROP_FALLBACK_SPAWN && s->death_drop_registered &&
         s->death_item == kind && s->death_drop.selected_kind == kind && registered_default_drop_owner(s);
}

/* 292048 maps a direct 3C3 unchanged. A 9C1 can also produce 3C3
 * later at 2928F4, with its own registered fallback cursor. */
static int exchanged_authored_currency(const gh_enemy_actor *enemy)
{
 const gh_enemy_entry *e=&enemy->entry;
 const uint8_t *p=e->object.view.bytes;
 return p&&e->object.view.size>=0x16d8&&word(p+0x2f4)==0x0202&&
    e->exchange_item==0x3c3&&gh_enemy_entry_has_exchange_item(e)&&
    word(p+0x564)==0x227&&!half(p+0x54a)&&(word(p+0x16d4)&0x101002u)==2&&
    (gh_enemy_em27_unarmed_exchange(enemy)||
     (half(p+0x640)==2&&gh_enemy_entry_model_is_r105_em27(&e->initialize.model.model))||
     gh_enemy_entry_model_is_r103_balcony(&e->initialize.model.model));
}

/* 443AC0 selects 25EA54 for EM08 and 25EAF0 for EM1C. The
 * finishing hit retains the walk or charge C1 until 25E790. */
static int r203_partner_death(const gh_enemy202_move *s,const uint8_t *p)
{
 const gh_actor_motion *m=s->runtime.motion;
 if(!m||!p||!s->enemy||s->runtime.entry!=&s->enemy->entry||m!=&s->enemy->motion.motion||
    p!=s->enemy->entry.object.view.bytes||(!gh_actor_motion_r203_em08_binding(&m->b)&&
     !(gh_actor_motion_r203_em1c_binding(&m->b)&&r203_held_shield(s,p)))||
    half(p+0x2f4)!=2||p[0x2f7]||p[0x2f6]>1||half(p+0x54a)||p[0x17c3]>1||
    !gh_actor_motion_r203_partner_lethal(p))return 0;
 if (!p[0x2f6] && word(p + 0x17b4) == 3 && completed_registered_motion_call(s, 0, 3, 2 * p[0x17c3])) {
   const unsigned floor=gh_r203_partner_air_row(m);
   if(floor==(word(p+0x564)==0x21c?0x12e0u:0x1718u))return 1;
   const unsigned jump = word(p + 0x564) == 0x21c ? 0x110c : 0x15bc;
   if (bound_recovery_row(s, jump) || bound_recovery_row(s, jump + 8))
     return 1;
 }
 if(word(p+0x564)==0x21c)return p[0x2f6]?
    completed_registered_motion_call(s,0,5,2*p[0x17c3])&&(bound_recovery_row(s,0x1338)||bound_recovery_row(s,0x1340)):
    completed_registered_motion_call(s,0,10,2*p[0x17c3])&&bound_recovery_row(s,0x10c0);
 if(p[0x2f6])return completed_registered_motion_call(s,0,5,2*p[0x17c3])&&
    (bound_recovery_row(s,0x1760)||bound_recovery_row(s,0x1768));
 if(word(p+0x17b4)==3)return completed_registered_motion_call(s,0,10,2*p[0x17c3])&&
    bound_recovery_row(s,0x1578);
 return completed_registered_motion_call(s,0,3,2*p[0x17c3])&&m->b.resource_bytes>=0x1e2c&&
    m->motion.offset==word(m->b.resource+0x1e20)&&
    (m->sequence_offset==word(m->b.resource+0x1e24)||m->sequence_offset==word(m->b.resource+0x1e28));
}

/* Keep each completed death C1 while the room watches the retained
 * body. 25F900 issues 273D30 once at phase five. */
static int r203_retained_boss(const gh_enemy202_move *s,const uint8_t *p)
{
 const gh_actor_motion *m=s->runtime.motion;
 if(!m||!p||!s->enemy||s->runtime.entry!=&s->enemy->entry||m!=&s->enemy->motion.motion||
    p!=s->enemy->entry.object.view.bytes||s->enemy->entry.object.view.size<0x17c4||
    half(p+0x2f4)!=0x202||p[0x2f7]||(p[0x2f6]&&p[0x2f6]!=5&&p[0x2f6]!=6)||
    half(p+0x54a)||!(word(p+0x16d4)&0x1000u)||!word(p+0x17ac)||!p[0x436]||p[0x17c3]>1||
    !completed_registered_motion_call(s,0,5,2*p[0x17c3]))return 0;
 if(word(p+0x564)==0x21c)return gh_actor_motion_r203_em1c_binding(&m->b)&&r203_held_shield(s,p)&&
    gh_actor_motion_r203_partner_lethal(p)&&(bound_recovery_row(s,0x1338)||bound_recovery_row(s,0x1340));
 if(word(p+0x564)==0x208)return gh_actor_motion_r203_em08_binding(&m->b)&&
    gh_actor_motion_r203_partner_lethal(p)&&(bound_recovery_row(s,0x1760)||bound_recovery_row(s,0x1768));
 return gh_actor_motion_r203_em0b_binding(&m->b)&&word(p+0x17ac)<=3&&word(p+0x17b4)==3&&
    (bound_recovery_row(s,0xacc)||bound_recovery_row(s,0xad4));
}

/* R203 REL writes 3C4 - index to the three arrivals. Require the
 * specific identity assigned by the room, including on factory retry. */
static int r203_retained_drop(const gh_enemy202_move *s,const uint8_t *p,unsigned kind)
{
 return r203_retained_boss(s,p)&&p[0x2f6]==5&&(word(p+0x16d4)&2u)&&
    kind==0x3c4u-half(p+0x640)&&word(p+0x560)==kind;
}

/*25FE30 can publish0202 before replacing EM11's E54/E5C landing C1.
 * Original25F260 selects retained phase5 by1000, without requesting F64.
 * Preserve that separate issued call through the existing reward/phase6 tail. */
static int r605_retained_landing_death(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || !p || s->stage != 8 || s->dispatch_pc != 0x25e600 || s->death_phase > 1 ||
      (s->pending_ai_pc && s->pending_ai_pc != 0x25f1f0) || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !gh_r605_em11_resource(&s->runtime.motion->b) ||
      !gh_enemy_late_boss_19_retained(s->enemy, s->player) || invalid_registered_motion_witness(s) ||
      (s->wait_resource.owner && !same_wait_resource(s, s->runtime.entry)) || half(p + 0x2f4) != 0x202 ||
      (p[0x2f6] != 0 && p[0x2f6] != 5 && p[0x2f6] != 6) || p[0x2f7] || positive_hp(p) ||
      (word(p + 0x16d4) & 0x101000u) != 0x1000u || (word(p + 0x16d0) & 0x200u) ||
      (!(half(p + 0x3ac) & 0x10u) && !p[0x436]) ||
      !completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  return m->bound && m->complete && m->sequence_valid &&
         (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xe54) ||
          gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xe5c));
}
static int stage8_retained_death(const gh_enemy202_move *s, const uint8_t *p)
{
  if(r605_retained_landing_death(s,p))return 1;
  if (!s || !s->runtime.motion)
    return 0;
  const gh_actor_motion_bindings *b = &s->runtime.motion->b;
  return (gh_r805_em4f_attack_binding(b) || gh_r803_native_take19_binding(b) ||
          gh_r803_em1c_take19_binding(b) || gh_r605_em11_resource(b)) &&
         half(p + 0x2f4) == 0x202 && (p[0x2f6] == 0 || p[0x2f6] == 5 || p[0x2f6] == 6) &&
         (word(p + 0x16d4) & 0x101000u) == 0x1000u && r702_take19_death_owner(s, p) &&
         gh_r702_19_bound_death(s->runtime.motion);
}
/* R605 REL assigns OM3D2 before its battle wait. Preserve the native
 * EM11 lethal receipt and completed own death C1 through273D30. */
static int r605_retained_reward(const gh_enemy202_move *s, const uint8_t *p, unsigned kind)
{
  return kind == 0x3d2 && p && word(p + 0x560) == kind && word(p + 0x2f4) == 0x50202u && !half(p + 0x54a) &&
         (word(p + 0x16d4) & 2u) && gh_r605_em11_resource(&s->runtime.motion->b) &&
         stage8_retained_death(s, p);
}
/* The two EM44 currency assignments survive the room's retained
 * death. 292048 maps their 3C3 directly, ahead of the pity draw. */
static int r803_retained_currency(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->enemy && s->runtime.motion && p && word(p + 0x560) == 0x3c3 &&
         word(p + 0x2f4) == 0x50202u && !half(p + 0x54a) && (word(p + 0x16d4) & 2u) &&
         gh_r803_native_take19_binding(&s->runtime.motion->b) && stage8_retained_death(s, p);
}
/* R802's TXE placement keeps the authored EM42 bank and runs as EM43. */
static int r802_exchanged_currency(const gh_enemy202_move *s, const uint8_t *p)
{
  return p && word(p + 0x560) == 0x3c3 && word(p + 0x564) == 0x243 && r702_take19_corpse(s, p) &&
         gh_r802_take19_binding(&s->runtime.motion->b);
}
/* R506 REL037C/038C overrides the first two native EM13 drops after
 * EV5C: stamp0=03C8, stamp1=03D7. 292048 maps both unchanged, before
 * the pity branch. Retained phase5 keeps the completed death C1 alive. */
static int r506_retained_authored_drop(const gh_enemy202_move *s, const uint8_t *p, unsigned kind)
{
  if (!s || !s->enemy || !s->runtime.motion || !p || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || !gh_r506_native_resource(&s->runtime.motion->b) ||
      half(p + 0x640) > 2 ||
      kind != (half(p + 0x640) == 2 ? 0x3d8u
               : half(p + 0x640)    ? 0x3d7u
                                    : 0x3c8u) ||
      word(p + 0x560) != kind || word(p + 0x2f4) != 0x50202u || half(p + 0x54a) ||
      (word(p + 0x16d4) & 0x101002u) != 0x1002u || !r702_take19_death_owner(s, p))
    return 0;
  return gh_r702_19_bound_death(s->runtime.motion) &&
         gh_actor_motion_matches_enemy_call(&s->enemy->entry, s->runtime.motion, 2, 1, 0);
}
/* R301 assigns the leader 3D0 and the four other crew 3C1 on entry.
 * 25F900 leaves the marked corpse in its room slot after this single issue. */
static int r301_crew_reward(const gh_enemy202_move *s, const uint8_t *p, unsigned kind)
{
  if (kind == 0x3c3 && s && s->runtime.motion && gh_r301_guard_death_resource(&s->runtime.motion->b) &&
      gh_r200_em28_death_row(s->runtime.motion))
    return s->death_phase == 1 && s->pending_ai_pc == 0x25f1f0 && word(p + 0x2f4) == 0x202 &&
           (word(p + 0x16d4) & 0x101002) == 2 && word(p + 0x560) == kind && p[0x436] && p[0x531] == 0xff &&
           (half(p + 0x62c) & 4) && !s->runtime.motion->original_call.complete &&
           !s->runtime.timers->held && s->runtime.entry->exchange_item == kind &&
           gh_enemy_entry_has_exchange_item(s->runtime.entry);
  return em70_team_death_owner(s, p) && s->runtime.entry->b.work->room == 0x301 && s->death_phase == 1 &&
         s->pending_ai_pc == 0x25f1f0 && word(p + 0x2f4) == 0x50202 &&
         (word(p + 0x16d4) & 0x101002) == 0x1002 && word(p + 0x560) == kind &&
         kind == (half(p + 0x640) ? 0x3c1u : 0x3d0u);
}
int gh_enemy202_move_has_selected_currency_drop(const gh_enemy202_move *s,
    const gh_enemy_actor *enemy,uint16_t kind)
{
 if(!s||!enemy||s->enemy!=enemy||s->runtime.entry!=&enemy->entry||
    s->stage!=8||s->dispatch_pc!=0x25e600||s->pending_ai_pc!=0x25f1f0||
    s->death_item!=kind||(s->death_drop.selected_kind&&s->death_drop.selected_kind!=kind))return 0;
 if(s->death_fade_phase==DEATH_DROP_AUTHORED&&r301_crew_reward(s,enemy->entry.object.view.bytes,kind))return 1;
 if(s->death_fade_phase==DEATH_DROP_AUTHORED&&!s->death_drop.selected_kind)
   return r506_retained_authored_drop(s,enemy->entry.object.view.bytes,kind) ||
           r605_retained_reward(s,enemy->entry.object.view.bytes,kind) ||
          (kind == 0x3c3 && (exchanged_authored_currency(enemy) ||
                             r803_retained_currency(s, enemy->entry.object.view.bytes) ||
                             r802_exchanged_currency(s, enemy->entry.object.view.bytes))) ||
          r203_retained_drop(s, enemy->entry.object.view.bytes, kind);
 if(s->death_fade_phase!=DEATH_DROP_CURRENCY||kind!=0x3c4)return 0;
 const gh_enemy_entry *e=&enemy->entry;const uint8_t *p=e->object.view.bytes;
 if(!p||e->object.view.size<0x16d8||!e->b.work)return 0;
 /* 25F1F0 keeps a defeated boss in phase 5 until the room outro.
  * 2925EC selects exactly the same currency as for an ordinary corpse. */
 const int retained=gh_enemy203_is_r104_entry(&e->request,e->b.work->room);
 if(retained&&(!(word(p+0x16d4)&0x1000u)||word(p+0x564)!=0x250))return 0;
 const int leader = stage8_retained_death(s, p) ||
                    (late19_death_owner(s, p) && (word(p + 0x16d4) & 0x1000u)) || late_death_owner(s, p) ||
                    r302_death_owner(s, p) || r704_death_owner(s,p) ||
                    (gh_r506_native_resource(&s->runtime.motion->b)&&
                     e->request.entry_number==3&&r702_take19_death_owner(s,p)) ||
                    (e->b.work->room == 0x202 && r202_death_owner(s, p));
 return word(p+0x2f4)==(retained||leader?0x50202u:0x0202u)&&
    !half(p+0x54a)&&(word(p+0x16d4)&2u)&&word(p+0x560)==0xffff&&
    gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model);
}

/* The service still resolves this exact live EMS and pending drop cursor. */
int gh_enemy_r702_take19_selected_drop(const gh_enemy202_move *s, const gh_enemy_actor *a, uint16_t kind)
{
  if (!s || !a || s->enemy != a || s->runtime.entry != &a->entry || s->death_item != kind ||
      (s->death_drop.selected_kind && s->death_drop.selected_kind != kind) ||
      !r702_take19_corpse(s, a->entry.object.view.bytes))
    return 0;
  const uint8_t *p = a->entry.object.view.bytes;
  if (s->death_fade_phase == DEATH_DROP_AUTHORED)
    return (kind == 0x3c3 && r702_take19_authored_currency(s, p)) ||
           (kind == 0x3e3 && r701_take19_key(s,p));
  if (s->death_fade_phase == DEATH_DROP_CURRENCY)
    return kind == 0x3c4 && word(p + 0x560) == 0xffff;
  return s->death_fade_phase == DEATH_DROP_FALLBACK_SPAWN && s->death_drop_registered &&
         s->death_drop.selected_kind == kind && registered_default_drop_owner(s);
}
int gh_enemy_r702_take19_retirement_owner(const gh_enemy202_move *s, const gh_enemy_actor *a)
{
  if(r600_exit_retirement_owner(s,a))return 1;
  if (!s || !a || s->enemy != a || s->runtime.entry != &a->entry || s->runtime.timers != &a->timers ||
      s->stage != 8 || s->dispatch_pc != 0x25e600 || s->pending_ai_pc != 0x25f1f0 || s->death_phase != 1 ||
      s->death_fade_phase != DEATH_FADE_RELEASE_ACTOR)
    return 0;
  const uint8_t *p = a->entry.object.view.bytes;
  return p && word(p + 0x2f4) == 0x30202u && (word(p + 0x16d4) & 0x101002u) == 2u && p[0x531] == 0xff &&
         (half(p + 0x62c) & 4u) && (word(p + 0x16d0) & 0x30000u) == 0x30000u && p[0x617] == 1 &&
         isfinite(number(word(p + 0x600))) && number(word(p + 0x600)) <= 0 &&
         isfinite(number(word(p + 0x24c))) && number(word(p + 0x24c)) == 0 && r702_take19_death_owner(s, p);
}

/* Keep the original RNG choice while the item factory works through its
 * typed construction and placement. */
static gh_actor_motion_status death_drop_002923e8(gh_enemy202_move *s,uint8_t *p)
{
    gh_game_init_state *init=s->enemy->b.entry.init;
    if (s->death_fade_phase >= DEATH_DROP_FALLBACK_DRAW &&
        s->death_fade_phase <= DEATH_DROP_FALLBACK_CONTINUES &&
        (s->death_drop_registered || r702_take19_death_owner(s,p) || r202_escort_drop_domain(s) || registered_md2_drop_domain(s) ||
         r101_md3_drop_domain(s) ||
         gh_enemy_entry_model_is_default_counter(&s->enemy->entry.initialize.model.model))) {
      /* Once this invocation uses the registered native domain, a stale
         * source must not fall through an older room/item exception. */
      if (!registered_default_drop_owner(s)) {
        const uint32_t pc = s->death_fade_phase == DEATH_DROP_FALLBACK_DRAW    ? 0x292650
                            : s->death_fade_phase == DEATH_DROP_FALLBACK_SPAWN ? 0x30fa98
                                                                               : 0x291010;
        return stop(s, pc, GH_ACTOR_MOTION_UNSUPPORTED);
      }
      s->death_drop_registered = 1;
    }
    if(s->death_fade_phase==DEATH_DROP_BEGIN){
        if(word(p+0x16d4)&2u){s->death_fade_phase=DEATH_DROP_COMPLETE;return GH_ACTOR_MOTION_OK;}
        put(p+0x16d4,word(p+0x16d4)|2u);
        const unsigned stamp=half(p+0x640);
        const uint32_t item=word(p+0x560);
        /* REL0E54 gives both bosses explicit drops in the 292048 identity range. */
        const int r101_key_card=item==0x3e3&&s->enemy->b.entry.work->room==0x101&&
            ((stamp==9&&word(p+0x564)==0x227&&p[0x1650]==4)||
             (stamp==7&&word(p+0x564)==0x20a&&p[0x1650]==1));
        /* Original 292620 skips the direct factory for the 9C1 sentinel.
         * 292648 then continues to the ordinary 292650 draw. */
        /* REL1578 writes an ordinary identity-mapped room key on stamps 0 and 11. */
        const gh_enemy_entry *entry=&s->enemy->entry;
        const int r200_key=item==0x3d9&&!p[0x1650]&&
            gh_enemy201_is_r200_key_carrier(&entry->request,entry->b.work->room,stamp);
        /* R300 REL EC8 assigns the authored room key to the suspended
         * carrier. The released 204/1 uses the 22B texture exchange. */
        const int r300_key =
            item == 0x3d9 && entry->b.work->room == 0x300 && !stamp && !entry->request.entry_number &&
            entry->request.object_kind == 0x20b && entry->request.dependency_kind == 0x204 &&
            entry->request.dependency_flags == 1 &&
            gh_enemy_stage3_is_cem00_entry(&entry->request, 0x300) && word(p + 0x564) == 0x22b &&
            !half(p + 0x54a) && word(p + 0x2f4) == 0x202 && (word(p + 0x16d4) & 2u) &&
            gh_enemy_entry_model_has_registered_resource(&entry->initialize.model.model);
        if(item==0x9c1&&registered_default_drop_owner(s)){
            s->death_drop_registered=1;
            s->death_fade_phase=DEATH_DROP_FALLBACK_DRAW;
        }else if(item==0x9c1&&r101_arena_em27(s->enemy->b.entry.work,p))
            s->death_fade_phase=DEATH_DROP_FALLBACK_DRAW;
        else if (item == 0x9c2 && r700_native19_owner(s, p)) {
          /* Original292048:9C2 maps to3DC before the actual factory. */
          s->death_item = 0x3dc;
          s->death_fade_phase = DEATH_DROP_AUTHORED;
        } else if (r506_retained_authored_drop(s, p, item) || r605_retained_reward(s, p, item) ||
                   (item==0x3d9&&r300_md4_square_death_owner(s,p)) ||
                   r101_key_card || (item == 0x3e3 && r701_take19_key(s, p)) || r200_key || r300_key ||
                   r303_em78_authored_key(s,p,item) ||r301_crew_reward(s,p,item)||
                   (item == 0x3d9 && gh_r205_carrier_resource(&s->runtime.motion->b) &&
                    gh_r200_em28_death_paid(&s->runtime.motion->b) &&
                    gh_r200_em28_death_row(s->runtime.motion)) ||
                   (item == 0x3d9 && (gh_enemy201_is_pair_carrier(&entry->request, entry->b.work->room,
                                                                  stamp, p[0x1650], word(p + 0x564)) ||
                                      (gh_r201_operator206_resource(&s->runtime.motion->b) &&
                                       gh_r202_escort_bound_death(s->runtime.motion)))) ||
                   r203_retained_drop(s, p, item) ||
                   (item == 0x3c3 &&
                    (r702_take19_authored_currency(s, p) || r802_exchanged_currency(s, p) ||
                     r803_retained_currency(s, p) || r101_arena_em27(s->enemy->b.entry.work, p) ||
                     exchanged_authored_currency(s->enemy))) ||
                   (r103_arena_boss(&s->enemy->entry) && item == (stamp == 0 ? 0x3d1u : 0x3d7u))) {
          s->death_item = (uint16_t)item;
          s->death_fade_phase = DEATH_DROP_AUTHORED;
        } else
          s->death_fade_phase = DEATH_DROP_PITY;
    }
    if(s->death_fade_phase==DEATH_DROP_PITY){
        /* Actual dependency203 uses the default branch and original
         * item-code FFFF stays FFFF through 292048. */
        if(word(p+0x560)!=0xffff)return stop(s,0x292048,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_core_save_view save=s->enemy->b.entry.save;
        const unsigned rank=heat_category(s);
        const uint32_t pity=word(init->enemies+0x534);
        if(!save.bytes||save.size<GH_CORE_SAVE_BYTES||!rank||rank>5||pity>INT32_MAX/10)
            return stop(s,0x292498,GH_ACTOR_MOTION_UNSUPPORTED);
        static const float factors[]={1,.9f,.8f,.8f,.65f};
        const unsigned difficulty=save.bytes[0x1f];
        const unsigned modulus=difficulty!=2&&(difficulty==0||init->continue_count>=4)?40:50;
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x292498,GH_ACTOR_MOTION_CALLEE);
        volatile float scaled=mul((float)(pity*10u),factors[rank-1]);
        if(fesetenv(&env)||!isfinite(scaled)||scaled<0||scaled>=2147483648.0f)
            return stop(s,0x292498,GH_ACTOR_MOTION_UNSUPPORTED);
        uint32_t draw;
        if(gh_game_mt_next_0030f348(&init->random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        if((uint32_t)scaled<draw%modulus){
            put(init->enemies+0x534,pity+1);
            s->death_fade_phase=DEATH_DROP_CURRENCY_DRAW;
        }else{
            put(init->enemies+0x534,0);
            s->death_fade_phase=DEATH_DROP_FALLBACK_DRAW;
        }
    }
    if(s->death_fade_phase==DEATH_DROP_CURRENCY_DRAW){
        uint32_t draw;
        if(gh_game_mt_next_0030f348(&init->random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(draw&3u)s->death_fade_phase=DEATH_DROP_COMPLETE;
        else{s->death_item=0x3c4;s->death_fade_phase=DEATH_DROP_CURRENCY;}
    }
    if(s->death_fade_phase==DEATH_DROP_FALLBACK_DRAW){
        if(!fallback_drop_owner(s,p))return stop(s,0x292650,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_actor_motion_status status=fallback_death_item_00292650(s);
        if(status)return status;
        s->death_fade_phase=DEATH_DROP_FALLBACK_NEARBY;
    }
    if(s->death_fade_phase==DEATH_DROP_FALLBACK_NEARBY){
        unsigned kind=s->death_item;
        if(kind==0x3df){
            if(!registered_default_drop_owner(s)&&!r102_em00_stamp3(s->enemy->b.entry.work,p)&&
               !r101_arena_em27(s->enemy->b.entry.work,p))
                return stop(s,0x291010,GH_ACTOR_MOTION_UNSUPPORTED);
            float origin[3];
            uint32_t pc=0;
            gh_player_target nearby={0};
            const gh_enemy_actor *enemy=s->enemy;
            if(s->targets.pools!=enemy->b.entry.pools||s->targets.actors!=enemy->b.actors||
               !position(&enemy->entry.object.view,origin))
                return stop(s,0x291010,GH_ACTOR_MOTION_UNSUPPORTED);
            const gh_player_target_status status=gh_death_drop_target_00291010(&s->targets,init,origin,&nearby,&pc);
            if(status)return stop(s,pc?pc:0x291010,GH_ACTOR_MOTION_UNSUPPORTED);
            if(!nearby.handle){
                uint32_t draw;
                if(gh_game_mt_next_0030f348(&init->random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                kind=(draw&1u)?0x3e0:0x3c8;
                s->death_item=(uint16_t)kind;
            }
        }
        const gh_actor_motion_status status=finish_death_item_00292804(s,kind);
        if(status)return status;
    }
    if(s->death_fade_phase==DEATH_DROP_FALLBACK_CONTINUES)return stop(s,0x292828,GH_ACTOR_MOTION_UNSUPPORTED);
    const int authored=s->death_fade_phase==DEATH_DROP_AUTHORED;
    if(authored||s->death_fade_phase==DEATH_DROP_CURRENCY||s->death_fade_phase==DEATH_DROP_FALLBACK_SPAWN){
        if(!s->death_item)return stop(s,0x31d000,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_boot_work *work=s->enemy->entry.b.work;
        const int opening=r100_opening_death_drop(work,p);
        const int registered_fallback=s->death_fade_phase==DEATH_DROP_FALLBACK_SPAWN&&
            registered_default_drop_owner(s);
        if(!authored&&!registered_fallback&&!r102_em00_stamp3(work,p)&&
           !(s->death_item==0x3c1&&registered_r102_area11_stun_owner(s,p))&&
           s->death_item!=0x3c4&&s->death_item!=0x3d0&&!(opening&&(s->death_item==0x3e0||s->death_item==0x3e1))&&
           !(r101_arena_em27(s->enemy->b.entry.work,p)&&(s->death_item==0x3c3||s->death_item==0x3df||
             (s->death_fade_phase==DEATH_DROP_FALLBACK_SPAWN&&s->death_item==0x3c1)))&&
           !(s->death_item==0x3e0&&gh_enemy204_is_r103_entry(&s->enemy->entry.request,work->room))&&
           !((s->death_item==0x3c8||
              (s->death_item==0x3c1&&s->death_fade_phase==DEATH_DROP_FALLBACK_SPAWN))&&
             r103_arena_em0a(&s->enemy->entry)))
            return stop(s,0x30fa98,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!s->death_item_spawn)return stop(s,0x30fa98,GH_ACTOR_MOTION_UNSUPPORTED);
        uint32_t pc=0;
        gh_actor_motion_status status=s->death_item_spawn(s->death_item_context,&s->death_drop,
            s->enemy,s->death_item,&pc);
        if(status)return stop(s,pc?pc:0x30fa98,status);
        s->death_fade_phase=DEATH_DROP_COMPLETE;
    }
    return GH_ACTOR_MOTION_OK;
}

/* R804's real EM79 child is physical220/runtime221, not the placed
 * parent. 25F260 sends its retained1000 flag straight to25F900; the
 * interrupted own recovery C1 remains live through phase6. */
static int r804_child221_retained_death(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !p || s->enemy || !s->runtime.entry || !s->runtime.motion || !registered_devil_resource(s))
    return 0;
  const gh_enemy_entry *e = s->runtime.entry;
  const gh_actor_motion *m = s->runtime.motion;
  if (!e->b.work || e->b.work->room != 0x804 || e->object.view.bytes != p ||
      e->request.object_kind != 0x220 || e->request.dependency_kind != 0x221 ||
      e->request.entry_number != 0xff || e->request.appearance || e->request.flags ||
      e->request.dependency_flags || !gh_enemy_entry_em20_variant_matches(e, p) ||
      half(p + 0x2fe) != 0x220 || e->resource.file_extent != 1240192u || !m->b.model ||
      m->b.model != &e->initialize.model.model || m->b.model->part_count != 31 ||
      half(p + 0x2f4) != 0x202 || (p[0x2f6] != 0 && p[0x2f6] != 5 && p[0x2f6] != 6) || p[0x2f7] ||
      half(p + 0x54a) || !word(p + 0x17ac) || word(p + 0x17ac) > 3 || word(p + 0x17ac) > half(p + 0x548) ||
      word(p + 0x17b4) != 3 || (word(p + 0x16d4) & 0x101000u) != 0x101000u || p[0x17c3] > 1 ||
      word(p + 0x6e4) || word(p + 0x6e8) || word(p + 0x6ec) || word(p + 0x6f0) || word(p + 0x6f4) ||
      word(p + 0x704) || !gh_actor_motion_bound_transform_recovery(m))
    return 0;
  /* The original shared23C168/23CFF0 authored pair, not a guessed death row. */
  return (bound_recovery_row(s, 0x1d68) && m->motion.frames == 60) ||
         (bound_recovery_row(s, 0x1d70) && m->motion.frames == 75);
}
int gh_enemy_r804_child221_selected_drop(const gh_actor_model *model, const gh_om_box_item_drop *drop,
                                         uint16_t kind)
{
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  return s && drop && s->runtime.entry == e && s->runtime.motion == model->motion_owner &&
         model == &e->initialize.model.model && r804_child221_retained_death(s, model->root.bytes) &&
         s->dispatch_pc == 0x25e600 && s->pending_ai_pc == 0x25f1f0 && s->death_phase == 1 &&
         model->root.bytes[0x2f6] == 5 && s->death_fade_phase == DEATH_DROP_AUTHORED &&
         drop == &s->death_drop && kind == s->death_item && word(model->root.bytes + 0x560) == kind &&
         (word(model->root.bytes + 0x16d4) & 2u) && (!drop->selected_kind || drop->selected_kind == kind);
}

static gh_actor_motion_status devil_death_reward_00273d30(gh_enemy202_move *s,uint8_t *p)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const uint8_t *work=(const uint8_t *)entry->b.work;
    const gh_core_save_view save=entry->b.save;
    uint32_t draw;
    if(s->death_fade_phase==DEATH_DROP_BEGIN){
        const uint32_t flags=word(p+0x16d4);
        if(flags&2u){s->death_fade_phase=DEATH_DROP_COMPLETE;return GH_ACTOR_MOTION_OK;}
        if(!save.bytes||save.size<GH_CORE_SAVE_BYTES)return stop(s,0x2920b0,GH_ACTOR_MOTION_UNSUPPORTED);
        unsigned item=0x3d8;
        if(half(work+0x5b0)==0x801){
            if(gh_game_mt_next_0030f348(&entry->b.init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            const unsigned value=draw%100;
            item=value<20?0x3c1:value<40?0x3c8:value<49?0x3d1:value<50?0x3d0:
                value<59?0x3e0:value<80?0x3de:value<90?0x3e2:0x3df;
        }else{
            static const uint16_t rows[]={0x490,0x4a8,0x4b8,0x4d0,0x4e8,0x500,0x518,0x530};
            static const uint8_t counts[]={6,4,5,5,5,5,5,5};
            const unsigned stage=work[0x5b1];
            if(stage>=1&&stage<=8){
                const unsigned row=stage-1;
                const uint8_t *programs=elf_span(s->elf,s->elf_bytes,0x3c0000u+rows[row],4u*counts[row]);
                if(!programs)return stop(s,0x2920b0,GH_ACTOR_MOTION_BOUNDS);
                unsigned unowned[6],count=0;
                for(unsigned i=0;i<counts[row];++i){
                    const unsigned skill=word(programs+4u*i);
                    if(skill>=0x72)return stop(s,0x1faf58,GH_ACTOR_MOTION_UNSUPPORTED);
                    if(!(word(work+0x594)&0x800000u)&&(int8_t)save.bytes[0xb0+skill]<0)
                        unowned[count++]=skill;
                }
                if(count){
                    if(gh_game_mt_next_0030f348(&entry->b.init->random,&draw))
                        return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                    item=0xa00u+unowned[draw%count];
                }
            }
            if(gh_game_mt_next_0030f348(&entry->b.init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            if(draw%100>=70)item=0x3d8;
        }
        put(p+0x16d4,flags|2u);
        put(p+0x560,item);
        s->death_item=(uint16_t)item;
        s->death_fade_phase=DEATH_DROP_AUTHORED;
    }
    if(s->death_fade_phase==DEATH_DROP_AUTHORED){
        if(!s->devil_item_spawn)return stop(s,0x2923e8,GH_ACTOR_MOTION_UNSUPPORTED);
        uint32_t pc=0;
        const int retained_child = r804_child221_retained_death(s, p);
        if (retained_child && entry->reaction_move)
          return stop(s, 0x2923e8, GH_ACTOR_MOTION_BUSY);
        if (retained_child)
          s->runtime.entry->reaction_move = s;
        const gh_actor_motion_status status=s->devil_item_spawn(s->devil_item_context,
            &s->death_drop,&entry->object.view,s->death_item,&pc);
        if (retained_child) s->runtime.entry->reaction_move = NULL;
        if(status)return stop(s,pc?pc:0x2923e8,status);
        s->death_fade_phase=DEATH_DROP_COMPLETE;
    }
    return GH_ACTOR_MOTION_OK;
}

static int registered_transform_fade(const gh_enemy202_move *s,const uint8_t *p)
{
    return (word(p+0x16d4)&0x101000u)==0x100000u&&half(p+0x2f4)==0x0202&&
        !p[0x2f7]&&!half(p+0x54a)&&word(p+0x564)==0x220&&half(p+0x2fe)==0x220&&
        half(p+0x640)==0xff&&registered_devil_resource(s);
}

/* 25F58C..25F7A8, 25F980. The first clock shades RGB, then the second
 * hides the actor. A suspended emitter or sound owns its own continuation:
 * neither the timer crossing nor the shared 292F18 test can be repeated. */
static gh_actor_motion_status transform_fade_step(gh_enemy202_move *s,uint8_t *p)
{
    gh_enemy_entry *entry=s->runtime.entry;
    gh_actor_motion *motion=s->runtime.motion;
    const float rate=number(word(p+0x5a8));
    fenv_t env;
    if(!isfinite(rate))return stop(s,0x25f1f0,GH_ACTOR_MOTION_UNSUPPORTED);
    if(s->death_fade_phase==DEATH_FADE_ADVANCE){
        const float tint=number(word(p+0x240)),first=number(word(p+0x600)),second=number(word(p+0x604));
        if(!isfinite(tint)||!isfinite(first)||!isfinite(second)||(first<=0&&second<=0)||
           !set_round(&env,FE_TOWARDZERO))
            return stop(s,0x25f1f0,GH_ACTOR_MOTION_UNSUPPORTED);
        const float rgb=sub(tint,.1f),next=sub(first>0?first:second,rate);
        if(fesetenv(&env)||!isfinite(rgb)||!isfinite(next))
            return stop(s,0x25f1f0,GH_ACTOR_MOTION_CALLEE);
        for(unsigned i=0;i<3;i++)put(p+0x240+4*i,rgb<=0?0:bits(rgb));
        put(p+(first>0?0x600:0x604),bits(next));
        if(next<=0){
            if(first>0)s->death_fade_phase=DEATH_TRANSFORM_BURST;
            else{put(p+0x24c,0);p[0x2f6]=2;}
        }
    }
    while(s->death_fade_phase==DEATH_TRANSFORM_BURST||s->death_fade_phase==DEATH_TRANSFORM_FLASH){
        const int burst=s->death_fade_phase==DEATH_TRANSFORM_BURST;
        const gh_effect_create_request request={.bank=0x58,.index=burst?0x3d:0x3e,
            .actor=&entry->object.view,.mode=0,.selector=-1};
        gh_effect_create_call *call=&s->death_effect_create;
        if(!call->active||call->complete){
            if(gh_effect_create_begin(call,&request))return stop(s,0x306528,GH_ACTOR_MOTION_ARGUMENT);
        }else if(call->request.bank!=request.bank||call->request.index!=request.index||
                 call->request.actor!=request.actor||call->request.mode||call->request.selector!=-1)
            return stop(s,0x306528,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_effect_create_bindings bindings=s->impact_bindings;
        bindings.model=motion->b.model;
        const gh_effect_status result=gh_game_effect_create_00306528(call,&bindings);
        if(result||!call->complete)return stop(s,call->frontier?call->frontier:0x306528,
            result==GH_EFFECT_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE);
        if(burst&&!entry->b.init->enemies[0x539]){
            entry->b.init->enemies[0x539]=15;
            s->death_fade_phase=DEATH_TRANSFORM_FLASH;
        }else{
            put(p+0x608,0x40a00000);
            s->death_fade_phase=DEATH_FADE_ADVANCE;
        }
    }
    if(s->death_fade_phase==DEATH_FADE_ADVANCE){
        const float sound=number(word(p+0x608));
        if(!isfinite(sound))return stop(s,0x25f1f0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(sound>0){
            if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x25f1f0,GH_ACTOR_MOTION_CALLEE);
            const float next=sub(sound,rate);
            if(fesetenv(&env)||!isfinite(next))return stop(s,0x25f1f0,GH_ACTOR_MOTION_CALLEE);
            put(p+0x608,bits(next));
            if(next==0)s->death_fade_phase=DEATH_TRANSFORM_SOUND6;
        }
    }
    while(s->death_fade_phase==DEATH_TRANSFORM_SOUND6||s->death_fade_phase==DEATH_TRANSFORM_SOUND3){
        const int first=s->death_fade_phase==DEATH_TRANSFORM_SOUND6;
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_motion_sound_request request={.model=motion->b.model,.actor=&entry->object.view,
            .bank=0,.program=first?6:3};
        uint32_t handle,pc=0;
        const gh_actor_motion_status status=motion->b.sound(motion->b.sound_context,&request,&handle,&pc);
        if(status)return stop(s,pc?pc:0x2cba48,status);
        s->death_fade_phase=first?DEATH_TRANSFORM_SOUND3:DEATH_FADE_ADVANCE;
    }
    s->death_fade_phase=DEATH_FADE_TAIL;
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status death_fade_0025f1f0(gh_enemy202_move *s,uint8_t *p)
{
    gh_enemy_actor *enemy=s->enemy;
    const gh_enemy_move_actor *runtime=&s->runtime;
    const gh_enemy_entry *entry=runtime->entry;
    gh_game_init_state *init=entry->b.init;
    uint32_t pc=0;
    const uint32_t flags=word(p+0x16d4);
    const int r104_boss=gh_enemy203_is_r104_entry(&entry->request,entry->b.work->room)&&
        !positive_hp(p);
    const int retained_boss =
        (flags & 0x1000u) &&
        /* 25F260 and 443E80[5] send the retained Stage 8 trios to 25F900.
         * Count the defeat once and leave the sampled actor for the room script. */
        (stage8_retained_death(s, p) || late19_death_owner(s, p) || late_death_owner(s, p) ||
         r302_death_owner(s, p) || r202_death_owner(s, p) || r704_death_owner(s, p) ||
         (entry->b.work->room==0x401 && r700_native19_owner(s,p)) ||
         /*25F260: retained flag1000 publishes phase5 before the table
          * dispatch. R506 keeps the authenticated corpse for its room. */
         (gh_r506_native_resource(&runtime->motion->b)&&r702_take19_death_owner(s,p)) ||
         r103_arena_boss(entry) || r104_boss || r203_retained_boss(s, p) ||
         r804_weak_square_death_owner(s,p)||r804_child221_retained_death(s,p)||
         r303_em78_square_death_owner(s,p)||em70_team_death_owner(s,p));
    const int special=(flags&0x100000u)!=0;
    if(special||s->wait_resource.owner){
        if(!(r702_armed_body_death_owner(s,p)&&!special)&&
           !registered_transform_fade(s,p)&&!r804_child221_retained_death(s,p)&&
           !(r704_death_owner(s,p)&&!special)&&
           !(r702_body_death_owner(s,p)&&!special)&&
           !(r605_retained_landing_death(s,p)&&!special)&&
           !(r701_transformed_landing_owner(s,p)&&!special))return stop(s,0x25f1f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->wait_resource=entry->resource.source;
    }
    if(!s->death_fade_phase){
        put(p+0x54c,0x40400000);
        put(p+0x16d0,word(p+0x16d0)|0x10000u);
        if(gh_collision_solid_set_enabled_001351d8(runtime->bindings->solids,&runtime->entry->object.view,0,&pc))
            return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x16d0,word(p+0x16d0)|0x20000u);
        put(p+0x250,word(p+0x250)|0x10000u);
        p[0x617]=1;
        /* 209E10 or 251614 selected 0202 variant 1 before reaching 25F1F0.
         * Only the ordinary placed-enemy, non-transforming exit is covered. */
        const int fell_out = p[0x2f7] == 1 && !special && !retained_boss && enemy &&
                             half(p + 0x640) != 0xff && half(p + 0x2f4) == 0x202 && !positive_hp(p) &&
                             (r700_native19_owner(s,p) || gh_enemy_r600_void_death(&entry->initialize.model.model) ||
                              gh_enemy_r600_wall_timeout_death(&entry->initialize.model.model));
        if ((p[0x2f7] && !fell_out && !(retained_boss && entry->b.work->room==0x401 && r700_native19_owner(s,p))) || number(word(p + 0x770)) != 0)
          return stop(s, 0x25f1f0, GH_ACTOR_MOTION_UNSUPPORTED);
        if(retained_boss){
            /* 25F900 records the defeat and leaves the body for the room outro. */
            if(p[0x2f6]==6)s->death_fade_phase=DEATH_FADE_TAIL;
            else if(p[0x2f6]==0||p[0x2f6]==5){
                p[0x2f6]=5;
                put_half(p+0x54a,0);
                put(p+0x608,0);
                s->death_fade_phase=DEATH_DROP_BEGIN;
            }else return stop(s,0x25f1f0,GH_ACTOR_MOTION_UNSUPPORTED);
        }else{
            if(flags&0x1000u)return stop(s,0x25f1f0,GH_ACTOR_MOTION_UNSUPPORTED);
            s->death_fade_phase=p[0x2f6]?DEATH_FADE_ADVANCE:DEATH_FADE_PRIMARY_EFFECT;
        }
    }
    if(s->death_fade_phase==DEATH_FADE_PRIMARY_EFFECT){
        gh_actor_motion_status status=death_effect(s,1,2);
        if(status)return status;
        s->death_fade_phase=DEATH_FADE_SECONDARY_EFFECT;
    }
    if(s->death_fade_phase==DEATH_FADE_SECONDARY_EFFECT){
        gh_actor_motion_status status=death_effect(s,9,2);
        if(status)return status;
        s->death_fade_phase=DEATH_FADE_RELEASE_MOTION;
    }
    if(s->death_fade_phase==DEATH_FADE_RELEASE_MOTION){
        gh_actor_motion *motion=runtime->motion;
        if(!s->substate67_motion.active){
            gh_actor_motion_status status=gh_actor_motion_call_open_release_002a84a8(
                &s->substate67_motion,motion,motion->b.effect,motion->b.context);
            if(status)return stop(s,0x2a8718,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_release_step_002a84a8(&s->substate67_motion);
        if(status)return stop(s,s->substate67_motion.frontier?s->substate67_motion.frontier:0x2a8718,status);
        put_half(p+0x54a,0);p[0x531]=0xff;
        put(p+0x600,special?0x41700000:0);put(p+0x604,special?0x41900000:0);
        put_half(p+0x62c,half(p+0x62c)|4u);
        if (p[0x2f7] == 1) {
          /* 25F488 branches to 25F53C. For a non-FF stamp it also
             * skips the defeat count and RoomSave mark at 25F4EC. */
          put(p + 0x608, 0);
          ++p[0x2f6];
          s->death_fade_phase = DEATH_FADE_ADVANCE;
        } else
          s->death_fade_phase = DEATH_DROP_BEGIN;
    }
    const int deferred=special&&p[0x2f6]==3;
    const int dropping=(s->death_fade_phase>=DEATH_DROP_BEGIN&&s->death_fade_phase<=DEATH_DROP_COMPLETE)||
       (s->death_fade_phase>=DEATH_DROP_FALLBACK_DRAW&&s->death_fade_phase<=DEATH_DROP_DEVIL_COUNTED);
    if(dropping&&!deferred){
        if(!enemy&&s->death_fade_phase!=DEATH_DROP_DEVIL_COUNTED){
            /* 25F4A0 defers the special reward to step 3. The two held
             * object calls precede the FF save tally in either branch. */
            if(!special || r804_child221_retained_death(s,p)){
                const gh_actor_motion_status status=devil_death_reward_00273d30(s,p);
                if(status)return status;
            }else if(word(p+0x6f4)||word(p+0x704))return stop(s,0x1cf4a8,GH_ACTOR_MOTION_UNSUPPORTED);
            /*25F900 ->273630 (native no-op) ->28FB38: stampFF skips
             * 1FBE40 at25F948. The ordinary fade branch still counts once. */
            if (!r804_child221_retained_death(s,p)) {
            /* 25F574 increments difficulty totals without marking stamp FF. */
            const unsigned rank=heat_category(s);
            const gh_core_save_view save=entry->b.save;
            if(!rank||rank>5||!save.bytes||save.size<GH_CORE_SAVE_BYTES)
                return stop(s,0x1fbe40,GH_ACTOR_MOTION_UNSUPPORTED);
            uint8_t *local=save.bytes+0x8c+2u*(rank-1);
            uint8_t *total=save.bytes+0xbac+2u*(rank-1);
            put_half(local,(uint16_t)(half(local)+1));
            put_half(total,(uint16_t)(half(total)+1));
            }
            /* 25F574 has committed before the later strict held-object guard.
             * Unlike a placed enemy, stamp FF has no RoomSave row as a cursor. */
            s->death_fade_phase=DEATH_DROP_DEVIL_COUNTED;
        }else if(enemy){
            gh_actor_motion_status status=death_drop_002923e8(s,p);
            if(status)return status;
            if(half(p+0x640)==0xff)return stop(s,0x1fbe40,GH_ACTOR_MOTION_UNSUPPORTED);
            status=count_death_and_mark_room(s,p);
            if(status)return status;
        }
        if(retained_boss){
            p[0x531]=0xff;
            ++p[0x2f6];
            s->death_fade_phase=DEATH_FADE_TAIL;
        }else{
            if(word(p+0x6f4)||word(p+0x704))return stop(s,0x1cf4a8,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x608,0);
            ++p[0x2f6];
            s->death_fade_phase=DEATH_FADE_ADVANCE;
        }
    }
    if(special&&((s->death_fade_phase==DEATH_FADE_ADVANCE&&p[0x2f6]==1)||
                 s->death_fade_phase>=DEATH_TRANSFORM_BURST)){
        const gh_actor_motion_status status=transform_fade_step(s,p);
        if(status)return status;
    }
    if(s->death_fade_phase==DEATH_FADE_ADVANCE){
        const unsigned phase=p[0x2f6];
        fenv_t env;
        if(phase==1){
            const float alpha=number(word(p+0x24c));
            if(!isfinite(alpha)||!set_round(&env,FE_TOWARDZERO))
                return stop(s,0x25f1f0,GH_ACTOR_MOTION_UNSUPPORTED);
            const float next=sub(alpha,.1f);
            if(fesetenv(&env)||!isfinite(next))return stop(s,0x25f1f0,GH_ACTOR_MOTION_CALLEE);
            put(p+0x24c,next<=0?0:bits(next));
            if(next<=0)p[0x2f6]=2;
        }else if(phase==2||phase==3){
            if(phase==2){put(p+0x600,special?0x422c0000:0x41f00000);p[0x2f6]=3;}
            const float timer=number(word(p+0x600)),rate=number(word(p+0x5a8));
            if(!isfinite(timer)||!isfinite(rate)||!set_round(&env,FE_TOWARDZERO))
                return stop(s,0x25f1f0,GH_ACTOR_MOTION_UNSUPPORTED);
            const float next=sub(timer,rate);
            if(fesetenv(&env)||!isfinite(next))return stop(s,0x25f1f0,GH_ACTOR_MOTION_CALLEE);
            if(timer>0)put(p+0x600,bits(next));
            else{
                if(special)s->death_fade_phase=DEATH_DROP_BEGIN;
                else{
                    gh_actor_motion_status status=count_death_and_mark_room(s,p);
                    if(status)return status;
                    if(init->enemies[0x53e])--init->enemies[0x53e];
                    s->death_fade_phase=DEATH_FADE_RELEASE_ACTOR;
                }
            }
        }else if(phase!=4)return stop(s,0x25f1f0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(s->death_fade_phase==DEATH_FADE_ADVANCE)s->death_fade_phase=DEATH_FADE_TAIL;
    }
    /* A delayed 273D30 can suspend after the draw. Resume that item, never
     * the initial save tally. FF has no placed RoomSave row to mark. */
    if(deferred&&(s->death_fade_phase==DEATH_DROP_BEGIN||s->death_fade_phase==DEATH_DROP_AUTHORED)){
        const gh_actor_motion_status reward=devil_death_reward_00273d30(s,p);
        if(reward)return reward;
        if(init->enemies[0x53e])--init->enemies[0x53e];
        s->death_fade_phase=DEATH_FADE_RELEASE_ACTOR;
    }
    if(s->death_fade_phase==DEATH_FADE_RELEASE_ACTOR){
        gh_actor_motion_status status;
        if(enemy){
            if(!s->death_release)return stop(s,0x290770,GH_ACTOR_MOTION_UNSUPPORTED);
            status=s->death_release(s->death_release_context,enemy,&pc);
        }else{
            if(!s->devil_release)return stop(s,0x290770,GH_ACTOR_MOTION_UNSUPPORTED);
            status=s->devil_release(s->devil_release_context,entry,&pc);
        }
        if(status)return stop(s,pc?pc:0x290770,status);
        ++p[0x2f6];
        s->death_fade_phase=DEATH_FADE_TAIL;
    }
    /* 208BE0 resumes with body nodes after the mode2 handler. */
    if(!s->substate67_stage)s->substate67_stage=7;
    return advance_state0_tail(s,p);
}

/* 25E600 dispatches by the original state byte for these registered default
 * resources, including authored200 promoted to runtime227. The completed
 * native invocation authenticates entry; later original phases retain the
 * same registered MD owner after releasing the previous motion. */
static int r204_3b7_square_death_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || !registered_motion(&s->runtime) || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.entry->object.view.bytes != p ||
      !gh_r204_3b7_death_resource(&s->runtime.motion->b))
    return 0;
  if (p[0x2f6])
    return 1;
  if (gh_r204_3b7_death_bound(s->runtime.motion))
    return 1;
  const unsigned mirror = 2u * p[0x17c3];
  return (s->runtime.entry->request.dependency_kind == 0x200 && bound_recovery_row(s, 0x4cc) &&
          word(p + 0x17b4) == 6 && s->runtime.motion->motion.frames == 38 &&
          completed_registered_motion_call(s, 0, 2, mirror)) ||
         (s->runtime.entry->request.dependency_kind == 0x200 && bound_recovery_row(s, 0x98) &&
          s->runtime.motion->motion.frames == 101 && completed_registered_motion_call(s, 0, 0, 0)) ||
         (( (bound_recovery_row(s,0x4f4)&&s->runtime.motion->motion.frames==37)||
           (bound_recovery_row(s,0x3e4)&&s->runtime.motion->motion.frames==91))&&
         completed_registered_motion_call(s,0,10,mirror))||
         ((bound_recovery_row(s, 0x474) || bound_recovery_row(s, 0x4a4)) &&
          completed_registered_motion_call(s, 0, 3, mirror));
}

static int r204_unarmed_square_death_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !registered_motion(&s->runtime) ||
      invalid_registered_motion_witness(s) || !gh_r204_unarmed_death_resource(&s->runtime.motion->b))
    return 0;
  if (p[0x2f6] || p[0x2f5] == 2)
    return gh_r204_unarmed_death_row(s->runtime.motion) != 0;
  if (gh_r204_unarmed_death_bound(s->runtime.motion))
    return 1;
  if (half(p + 0x640) == 6 && bound_recovery_row(s, 0xb8))
    return completed_registered_motion_call(s, 0, 10, 0) && s->runtime.motion->motion.frames == 70;
  if (half(p + 0x640) == 6 && bound_recovery_row(s, 0x3d4))
    return completed_registered_motion_call(s, 0, 10, 0) && s->runtime.motion->motion.frames == 51;
  const unsigned row = half(p + 0x640) == 5 ? 0x828 : half(p + 0x640) == 7 ? 0x1eac : 0x98;
  return bound_recovery_row(s, row) && completed_registered_motion_call(s, 0, 0, 0) &&
         s->runtime.motion->motion.frames == (half(p + 0x640) == 7 ? 73u : 101u);
}

int gh_enemy_r204_unarmed_death_sound_request(const gh_actor_model *model, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  if (!s || !q || !s->enemy || s->runtime.entry != e ||
      s->enemy != ((const gh_enemy_actor *)(const void *)e) || s->runtime.motion != model->motion_owner ||
      s->stage != 8 || s->dispatch_pc != 0x25e600 || s->death_phase != 4 ||
      !gh_r204_unarmed_death_bound(model->motion_owner) || q != &s->reaction_sound || q->model != model ||
      q->actor != &e->object.view || q->bank != 1 ||
      q->program != (int16_t)(half(model->root.bytes + 0x424) + 8u) || q->other_actor || q->part ||
      q->argument7 || q->argument8 || q->sequence_owner || q->sequence_record_index ||
      q->sequence_surface || memcmp(q->sequence_record, (uint8_t[12]){0}, 12))
    return 0;
  return 1;
}

static int registered_default_death_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    if(em70_team_death_owner(s,p)||r300_md4_square_death_owner(s,p))return 1;
    if(r300_md2_square_death_owner(s,p))return 1;
    if(r700_native19_owner(s,p)&&half(p+0x2f4)==0x202)return 1;
    if(r101_md3_square_death_owner(s,p))return 1;
    if(r204_3b7_square_death_owner(s,p))return 1;
    if(r204_unarmed_square_death_owner(s,p))return 1;
    if(r201_wave_death_owner(s,p))return 1;
    if(r802_body_default_death_owner(s,p))return 1;
    if(!s->enemy||!registered_motion(&s->runtime)||!p||positive_hp(p)||p[0x2f7])return 0;
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_actor_model *model=&entry->initialize.model.model;
    const gh_actor_motion *motion=s->runtime.motion;
    const gh_object_view *resource=&entry->resource;
    const unsigned dep=entry->request.dependency_kind;
    /* Physical EM0B's authored dep200 reaches the very same default
     * 25E790 leaf (dep200 is below the 443AC0 lower bound205).
     * Retain the real clamped Give07 debit through C1 release/fade. */
    if (entry->request.object_kind == 0x20b && entry->b.work && entry->b.work->room == 0x300 &&
        gh_enemy_entry_model_is_default_counter(model)) {
      const unsigned before = word(p + 0x17ac), power = word(p + 0x17b4);
      if (entry != &s->enemy->entry || motion != &s->enemy->motion.motion || model->root.bytes != p ||
          dep != 0x200 || !before || before > power || before > half(p + 0x548) ||
          (power != 3 && power != 4 && power != 6) || p[0x2f4] != 2)
        return 0;
      if (p[0x2f6])
        return 1;
      const gh_actor_motion_invocation *call = &motion->original_call;
      return completed_registered_motion_call(s, call->start_frame_bits, call->blend_frames, call->flags);
    }
    unsigned occurrence;
    gh_bundle_entry md;
    if(entry!=&s->enemy->entry||motion!=&s->enemy->motion.motion||model->root.bytes!=p||
       entry->request.object_kind!=0x202||dep<0x200||dep>0x203||
       (entry->request.dependency_flags&~1u)||p[0x1650]!=entry->request.appearance||
       resource->kind!=0x202||!resource->file_extent_known||resource->file_extent<0x5f0||
       resource->file_extent>resource->size||motion->b.resource_bytes!=resource->file_extent||
       gh_enemy_model_occurrence_002ddea0(0x202,dep,&occurrence)||
       entry->initialize.model.occurrence!=occurrence||
       gh_enemy_bundle_find(resource->bytes,resource->file_extent,"MD",occurrence,&md)||
       model->script.bytes!=md.bytes||model->script.size!=md.size)return 0;
    if(p[0x2f6])return 1;
    const gh_actor_motion_invocation *call=&motion->original_call;
    return completed_registered_motion_call(s,call->start_frame_bits,call->blend_frames,call->flags);
}

/* 25E600 and its motion leaves dispatch by the actual dependency. The
 * registered MD2 and completed prior invocation supply the native owner. */
static int registered_em0a_death_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    if(r303_em78_square_death_owner(s,p))return 1;
    if(r804_weak_square_death_owner(s,p))return 1;
    if(r300_md2_square_death_owner(s,p))return 1;
    if(s&&p&&r204_unarmed_square_death_owner(s,p)&&word(p+0x564)!=0x200)return 1;
    if(!s->enemy||!p||half(p+0x54a)||p[0x2f4]!=2||p[0x2f7]||
       !registered_motion(&s->runtime))return 0;
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_actor_motion *motion=s->runtime.motion;
    if(entry!=&s->enemy->entry||motion!=&s->enemy->motion.motion||
       motion->b.model->root.bytes!=p||p[0x1650]!=entry->request.appearance)return 0;
    if(r103_arena_em0a(entry)){
        if(!gh_actor_motion_arena_md2_standing_death(&motion->b)||invalid_registered_motion_witness(s))return 0;
        if(p[0x2f6])return completed_registered_motion_call(s,0,5,p[0x17c3]?2:0)&&
            gh_actor_motion_bound_em0a_standing_death(motion);
        const uint8_t *leaf=elf_span(s->elf,s->elf_bytes,0x443ad4,4);
        if (leaf && word(leaf) == 0x25e8d4 && completed_registered_motion_call(s, 0, 10, p[0x17c3] ? 2 : 0) &&
    gh_enemy_r103_md2_lethal_attack(s->enemy)) return 1;
return leaf&&word(leaf)==0x25e8d4&&half(p+0x3ac)==0x10&&
            completed_registered_motion_call(s,0,3,p[0x17c3]?2:0)&&
            gh_actor_motion_arena_md2_flip_sample(motion,p);
    }
    if(!gh_actor_motion_registered_em0a_resource(&motion->b))return 0;
    if(p[0x2f6])return 1;
    const gh_actor_motion_invocation *call=&motion->original_call;
    return completed_registered_motion_call(s,call->start_frame_bits,call->blend_frames,call->flags);
}

/* 443CA0[dependency-205] selects 25EDF4 for 214, 215 and 227.
 * SEQ200 survives the 253DE8
 * landing. 25EDBC passes the original mirror through the single draw
 * to 25F07C. A queued call already owns its selected row. */
static int registered_arena_landing_death(const gh_enemy202_move *s,const uint8_t *p)
{
    const unsigned dependency=word(p+0x564);
    if(dependency==0x227){
        if(!registered_balcony_unarmed(s,p)||p[0x17c3]>1)return 0;
    }else if((dependency!=0x214&&dependency!=0x215)||!registered_boss_reaction_owner(s,p))return 0;
    if(half(p+0x54a)||half(p+0x2f4)!=0x0102||
       p[0x2f6]>1||(dependency==0x227?!balcony_lethal_ledger(p):
        word(p+0x17b4)!=12||word(p+0x17ac)>12))return 0;
    const unsigned flags=p[0x17c3]?2:0;
    const uint8_t *choice=elf_span(s->elf,s->elf_bytes,0x443ca0u+4u*(dependency-0x205),4);
    const gh_object_view *r=&s->runtime.entry->resource;
    if(!choice||word(choice)!=0x25edf4||!r->file_extent_known||r->file_extent<0x5f0||
       r->file_extent>r->size)return 0;
    if(!p[0x2f6]&&s->death_phase<=2){
        const gh_actor_motion_call *call=&s->substate67_motion;
        if(s->death_phase==2){
            const size_t row=s->reaction_resource_offset;
            if(row!=0x380&&row!=0x388)return 0;
            if(call->active)return recovery_call_has_row(s,row)&&!call->complete&&
                call->next.model==s->runtime.motion->b.model&&call->next.work==s->runtime.entry->b.work&&
                call->next.resource_bytes==r->file_extent&&!call->start_frame_bits&&
                call->blend_frames==5&&call->flags==flags&&call->release_previous;
        }
        return completed_registered_motion_call(s,0,5,flags)&&
            gh_actor_motion_twin_contact_sample(s->runtime.motion,p,flags?0x5e8:0x5e0,1);
    }
    return completed_registered_motion_call(s,0,5,flags)&&
        (bound_recovery_row(s,0x380)||bound_recovery_row(s,0x388));
}

int gh_enemy_r704_death_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  return s && q && s->death_phase == 4 && (s->pending_ai_pc == 0x25ed00 ||
         (s->pending_ai_pc==0x25e790&&gh_r704_hold_death_binding(&s->runtime.motion->b)&&gh_r704_hold_bound(s->runtime.motion,0x3988))) &&
         r704_death_owner(s, m->root.bytes) && q == &s->reaction_sound && q->model == m &&
         q->actor == &e->object.view && q->bank == 1 && q->program == 8 && !half(m->root.bytes + 0x424) &&
         !q->other_actor && !q->part && !q->argument7 && !q->argument8 && !q->sequence_owner;
}

static gh_actor_motion_status advance_knockdown_death_0025ed00(gh_enemy202_move *s,uint8_t *p)
{
    gh_enemy_actor *enemy=s->enemy;
    const gh_enemy_move_actor *runtime=&s->runtime;
    const gh_enemy_entry *entry=runtime->entry;
    gh_actor_motion *motion=runtime->motion;
    gh_title_player_view *actor=&runtime->entry->object.view;
    const gh_boot_work *work=entry->b.work;
    uint32_t pc=0;
    const int devil=!enemy&&(work->room==0x100||registered_transform_fade(s,p))&&word(p+0x564)==0x220&&
        half(p+0x2fe)==0x220&&half(p+0x640)==0xff&&!positive_hp(p);
    const int em0a=r102_gate_em0a(work,p)||r103_arena_em0a(entry)||registered_em0a_death_owner(s,p);
    const int md3=r101_arena_em0f(enemy)&&gh_enemy202_is_r101_em0f_defeat(actor);
    const int em03=gh_enemy203_is_r104_entry(&entry->request,work->room);
    const int r200_stamp0=r200_shockwave_recoil_actor(entry,p)&&!half(p+0x640);
    const int west=registered_default_death_owner(s,p)||
        (r100_west_em00_patrol(work,p)&&word(p+0x17b4)==80)||
        gh_actor_motion_bound_em00_death(motion)||gh_actor_motion_bound_arena_death(motion);
    /* Actual 25ED00 default dependency203 keeps276468's mirror bit and
     * selects the original 370/378 or380/388 pair with one irand. */
    const int om307_death=r100_om307_knockdown_death_owner(s,p);
    const int em70_knockdown=em70_team_death_owner(s,p) &&
        entry->b.work && entry->b.work->room==0x301 && p[0x2f5]==1;
    const int r70219=r702_take19_death_owner(s,p);
    const int late19=late19_death_owner(s,p);
    const int em65=r704_death_owner(s,p);
    const int twin=r103_arena_boss(entry)&&(p[0x17c3]||word(p+0x17b4)==12);
    const int balcony=gh_enemy_entry_model_is_r103_balcony(motion->b.model);
    if((twin||balcony)&&!registered_arena_landing_death(s,p))
        return stop(s,0x25ed00,GH_ACTOR_MOTION_UNSUPPORTED);
    if(s->death_phase==1){
        if(p[0x2f6]>1||positive_hp(p)||(!r70219&&!late19&&!em0a&&!em03&&!md3&&!r200_stamp0&&!west&&!devil&&!om307_death&&!twin&&!balcony&&p[0x17c3]))
            return stop(s,0x25ed00,GH_ACTOR_MOTION_UNSUPPORTED);
        if(p[0x2f6])s->death_phase=5;
        else{
            const gh_object_view *resource=&entry->resource;
            const size_t required = r70219&&gh_r605_em11_resource(&motion->b)?0xf74:
                                    r70219&&gh_stage7_take19_md2(&motion->b)?0xb4c:
                                    r70219 && (gh_stage7_take19_em24(&motion->b)||gh_r702_em09_binding(&motion->b))   ? 0x17c0
                                    : r70219 && (gh_stage7_take19_em25(&motion->b)||gh_r600_md4_take19(&motion->b)) ? 0x13a0
                                    : em65                                       ? 0x3820
                                    : late19         ? (word(p + 0x564) == 0x21f ? 0x17c0 : 0xb4c)
                                    : r200_stamp0    ? 0x13a0
                                    : (md3 || em70_knockdown) ? 0xf74
                                    : (em0a || em03) ? 0xb4c
                                                     : 0x390;
            if(!resource->file_extent_known||resource->file_extent<required||
               resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x25ed00,GH_ACTOR_MOTION_BOUNDS);
            if (r70219 && gh_r605_em11_resource(&motion->b)) {
              /*443CA0[211-205]->25EFFC, no random draw. */
              s->reaction_resource_offset = (half(p + 0x3ac) & 0x200u) ? 0xf6c : 0xf64;
            } else if (r70219 && gh_stage7_take19_md2(&motion->b)) {
              s->reaction_resource_offset=(half(p+0x3ac)&0x200u)?0xb44:0xb3c;
            } else if (r70219 && (gh_stage7_take19_em24(&motion->b) || gh_r702_em09_binding(&motion->b))) {
              /*443CA0[224-205]=25EF9C: the sampled200 bit, no draw. */
              s->reaction_resource_offset = (half(p + 0x3ac) & 0x200u) ? 0x17b8 : 0x17b0;
            } else if (em65) {
              s->reaction_resource_offset=0x3818;
            } else if (late19) {
              /*443CA0[279-205]->25EE6C, [21F-205]->25EFCC.
                 * Read the completed landing's200 before replacing C1. */
              s->reaction_resource_offset =
                  (word(p + 0x564) == 0x21f ? 0x17b0u : 0xb3cu) + ((half(p + 0x3ac) & 0x200u) ? 8u : 0u);
            } else if (md3 || em70_knockdown) {
              /*443CA0[270..274-205]=25EFFC: sampled200 selectsF64/F6C,
               * exactly as20F. No default370/378 irand belongs here. */
              s->reaction_resource_offset = half(p + 0x3ac) & 0x200u ? 0xf6c : 0xf64;
            } else if (r200_stamp0 || (r70219 && (gh_stage7_take19_em25(&motion->b)||gh_r600_md4_take19(&motion->b)))) {
              /* Dependency 021A uses 25F02C and EM1A's death row pair. */
              s->reaction_resource_offset = half(p + 0x3ac) & 0x200u ? 0x1398 : 0x1390;
            } else if (em0a || em03) {
              /* 020A uses 25EE6C. 0250 uses 25EE9C and adds a
                 * local voice before binding the same offset pair. */
              s->reaction_resource_offset = half(p + 0x3ac) & 0x200u ? 0xb44 : 0xb3c;
            } else {
              uint32_t draw;
              if (gh_game_mt_next_0030f348(&entry->b.init->random, &draw))
                return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
              const uint32_t offset = half(p + 0x3ac) & 0x200u ? 0x380u : 0x370u;
              s->reaction_resource_offset = offset + ((draw & 1u) ? 0u : 8u);
            }
            if(r70219)s->wait_resource=entry->resource.source;
            s->death_phase=em03?3:2;
        }
    }
    if(s->death_phase==3){
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_motion_sound_request request={.model=motion->b.model,.actor=actor,
            .bank=1,.program=(int16_t)(half(p+0x424)+0x23u)};
        uint32_t handle;
        const gh_actor_motion_status result=motion->b.sound(motion->b.sound_context,&request,&handle,&pc);
        if(result)return stop(s,pc?pc:0x2cba48,result);
        s->death_phase=2;
    }
    if(s->death_phase==2){
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const uint8_t *row=entry->resource.bytes+s->reaction_resource_offset;
            gh_actor_motion_bindings bindings=motion->b;
            if(devil){bindings.effect=runtime->bindings->effect;bindings.context=runtime->bindings->effect_context;}
            const gh_actor_motion_status result=gh_actor_motion_call_open_parameters_002a8578(
                /* Added west identity: 25F07C raw t1=0. */
                call,motion,&bindings,word(row),word(row+4),0,5,p[0x17c3]?2:0,em65?1:west?1:!em03);
            if(result)return stop(s,call->frontier?call->frontier:0x2a8578,result);
        }
        const gh_actor_motion_status result=gh_actor_motion_call_step_002a8578(call);
        if(result)return stop(s,call->frontier?call->frontier:0x2a8578,result);
        s->death_phase=4;
    }
    if(s->death_phase==4){
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_motion_sound_request request={.model=motion->b.model,.actor=actor,
            .bank=1,.program=(int16_t)(half(p+0x424)+8u)};
        uint32_t handle;
        const gh_motion_sound_request *cue = &request;
        const gh_enemy202_move *previous = entry->reaction_move;
        if (em65 || twin) {
          if (previous && previous != s)
            return stop(s, 0x2cba48, GH_ACTOR_MOTION_BUSY);
          s->reaction_sound = request;
          cue = &s->reaction_sound;
          enemy->entry.reaction_move = s;
        }
        const gh_actor_motion_status result = motion->b.sound(motion->b.sound_context, cue, &handle, &pc);
        if (em65 || twin)
          enemy->entry.reaction_move = previous;
        if(result)return stop(s,pc?pc:0x2cba48,result);
        p[0x2f6]=1;
        s->death_phase=5;
    }
    if(s->death_phase==5){
        int ended;
        const gh_actor_motion_status result=gh_actor_motion_step_00157c18(motion,
            *runtime->bindings->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(result)return stop(s,pc?pc:0x157c18,result);
        if(ended){
            p[0x2f5]=(word(p+0x1644)&0x800000u)?3:2;
            p[0x2f6]=p[0x2f7]=0;
            s->death_phase=9;
        }else s->death_phase=6;
    }
    if(s->death_phase==6){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->death_phase=7;
    }
    if(s->death_phase==7){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->death_phase=9;
    }
    if(!s->substate67_stage)s->substate67_stage=5;
    return advance_state0_tail(s,p);
}

/* R100 stamp8 25FA18, including the forced child creation and caller's
 * second Take disable. The child spawn callback owns 2905D0's native result. */
static gh_actor_motion_status stamp8_transform_death_0025fa18(gh_enemy202_move *s,uint8_t *p)
{
    gh_enemy_actor *enemy=s->enemy;
    gh_enemy_entry *entry=&enemy->entry;
    gh_actor_motion *motion=&enemy->motion.motion;
    uint8_t *manager=enemy->b.entry.init->enemies;
    if(s->death_phase==1){
        if(!s->player)return stop(s,0x2db6b0,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x54c,0x40400000);
        if(p[0x2f6]==1)s->death_phase=6;
        else if(p[0x2f6])return stop(s,0x25fa18,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    if(s->death_phase==1){
        const gh_object_view *resource=&entry->resource;
        if(!resource->file_extent_known||resource->file_extent<0x44c||
           resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
            return stop(s,0x25fa18,GH_ACTOR_MOTION_BOUNDS);
        const uint8_t *row=resource->bytes+0x444;
        if(!s->substate67_motion.active){
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                &s->substate67_motion,motion,&motion->b,word(row),word(row+4),0,0,0,1);
            if(status)return stop(s,s->substate67_motion.frontier?s->substate67_motion.frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(&s->substate67_motion);
        if(status)return stop(s,s->substate67_motion.frontier?s->substate67_motion.frontier:0x2a8578,status);
        p[0x617]=1;
        put_half(p+0x3ac,half(p+0x3ac)&~0x200u);
        s->death_phase=2;
    }
    if(s->death_phase==2){
        if(!(word(p+0x16d4)&0x1000000u)&&manager[0x53e])
            return stop(s,0x294998,GH_ACTOR_MOTION_UNSUPPORTED);
        uint32_t frontier=0,kind;
        if(gh_enemy_transform_ready_kind_0025ff90(entry->b.room_objects,
            &entry->b.resources,&kind,&frontier))
            return stop(s,frontier,GH_ACTOR_MOTION_UNSUPPORTED);
        if(kind!=0x220)return stop(s,0x25fe30,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_actor_motion_status status=prepare_fixed_220_request(s,p,0x400000);
        if(status)return status;
        s->death_phase=3;
    }
    uint32_t pc=0;
    if(s->death_phase==3){
        if(!s->devil_spawn)return stop(s,0x2905d0,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=s->devil_spawn(s->devil_spawn_context,enemy,
            &s->death_transform_request,&pc);
        if(status)return stop(s,pc?pc:0x2905d0,status);
        s->death_phase=4;
    }
    if(s->death_phase==4){
        if(!enemy->hitareas.created[0]||
           gh_hitarea_object_set_active_001fd668(&enemy->hitareas.units[0],0,&pc))
            return stop(s,pc?pc:0x1fd668,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x16d0,word(p+0x16d0)&~0x200u);
        s->death_phase=5;
    }
    if(s->death_phase==5){
        if(gh_hitarea_object_set_active_001fd668(&enemy->hitareas.units[0],0,&pc))
            return stop(s,pc?pc:0x1fd668,GH_ACTOR_MOTION_UNSUPPORTED);
        put_half(p+0x568,0xdd);
        p[0x2f6]=1;
        s->death_phase=6;
    }
    if(s->death_phase==6){
        put_half(p+0x434,half(p+0x434)|8u);
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*enemy->b.canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->death_phase=7;
    }
    if(s->death_phase==7){
        if(gh_player_root_rotation_0014f9f0(&entry->object.view,entry->b.work,
            GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->death_phase=8;
    }
    if(s->death_phase==8){
        if(gh_player_root_translation_0014f928(&entry->object.view,entry->b.work,
            GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        const unsigned timer=half(p+0x568);
        if(timer)put_half(p+0x568,(uint16_t)(timer-1));
        else enemy_decision(p,2,2,0);
        s->substate67_stage=5;
        s->death_phase=9;
    }
    return advance_state0_tail(s,p);
}

/* A suspended 25E790 must retain its own source after 2A8578 releases
 * the flip. Do not repeat the draw, release, or bank-1 request on retry. */
static int arena_md2_standing_death_retry(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_actor_motion *m=s->runtime.motion;
    const gh_object_source_witness *a=&s->wait_resource,*b=&entry->resource.source;
    const size_t row=s->reaction_resource_offset;
    if(!s->enemy||entry!=&s->enemy->entry||m!=&s->enemy->motion.motion||m->b.model!=&entry->initialize.model.model||
       !gh_actor_motion_arena_md2_standing_death(&m->b)||!a->owner||a->owner!=b->owner||
       a->owner_identity!=b->owner_identity||a->generation!=b->generation||a->bytes!=b->bytes||
       a->size!=b->size||a->kind!=b->kind||(row!=0xacc&&row!=0xad4))return 0;
    if(s->death_phase==2){
        const gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active)return registered_em0a_death_owner(s,p);
        return recovery_call_has_row(s,row)&&call->release_previous&&!call->start_frame_bits&&
            call->blend_frames==5&&call->flags==(p[0x17c3]?2u:0u)&&call->next.model==m->b.model&&
            gh_actor_motion_arena_md2_standing_death(&call->next);
    }
    const gh_motion_sound_request *cue=&s->reaction_sound;
    if(s->death_phase==4&&cue->actor&&(cue->actor!=&entry->object.view||cue->model!=m->b.model||
       cue->bank!=1||cue->program!=(int16_t)(half(p+0x424)+8u)||cue->sequence_owner))return 0;
    return p[0x2f6]==(s->death_phase>=5)&&completed_registered_motion_call(s,0,5,p[0x17c3]?2:0)&&
        bound_recovery_row(s,row);
}

/* 25E630 precedes the mode-2 substate table. A lethal standing hit
 * can leave 21FD50's swing bound, just as a landing retains 253DE8's
 * fall. The typed drop validates the live attachment again on resume. */
static int registered_equipped_death(const gh_enemy202_move *s,const uint8_t *p)
{
    if(r204_3b7_square_death_owner(s,p)&&s->runtime.timers==&s->enemy->timers)return 1;
    if(r702_armed_body_death_owner(s,p)&&s->runtime.timers==&s->enemy->timers&&
       bound_recovery_row(s,0x3e4)&&completed_registered_motion_call(s,0,10,0))return 1;
    if(r702_take19_death_owner(s,p)&&gh_r702_armed_binding(&s->runtime.motion->b)&&
       s->runtime.timers==&s->enemy->timers&&(gh_r702_19_landing_tail(s->runtime.motion)||gh_r702_19_wall_tail(s->runtime.motion)))return 1;
    if(!registered_default_death_owner(s,p)||s->runtime.timers!=&s->enemy->timers||
       half(p+0x54a)||p[0x17c3]>1)return 0;
    const gh_enemy_entry *entry=s->runtime.entry;
    if(entry->request.dependency_kind==0x203)
        /* 25FE30 returns state 0202 after the child spawn and Take
         * disable. 25E630 drops the attachment before either death leaf. */
        return registered_md1_recovery(s,p)&&(word(p+0x2f4)==0x102||
            (word(p+0x2f4)==0x202&&!(word(p+0x16d0)&0x200u)&&
             completed_fall_sample(s->runtime.motion,p)))&&(half(p+0x3ac)&0x10u)&&
            bound_recovery_row(s,p[0x17c3]?0x5e8:0x5e0)&&
            completed_registered_motion_call(s,0,5,2*p[0x17c3]);
    return entry->request.dependency_kind==0x202&&!entry->request.dependency_flags&&
        word(p+0x564)==0x202&&word(p+0x2f4)==2&&!word(p+0x6f0)&&!word(p+0x708)&&
        !invalid_registered_motion_witness(s)&&own_motion_resource(&s->runtime.motion->b)&&
        same_wait_resource(s,entry)&&(bound_recovery_row(s,0x474)||bound_recovery_row(s,0x4a4))&&
        completed_registered_motion_call(s,0,3,2*p[0x17c3]);
}

/* 25BD7C binds the lethal counter before 25BE90 commits a direct
 * 50. 25BF28 selects 0202 with the previous Take still in 17AC.
 * The fade releases effects, retaining the completed 530 sample. */
static int balcony_counter_death(const gh_enemy202_move *s,const uint8_t *p)
{
    const unsigned saved=word(p+0x17ac);
    const gh_actor_motion *m=s->runtime.motion;
    return half(p+0x2f4)==0x202&&p[0x2f6]<=3&&!p[0x2f7]&&!half(p+0x54a)&&
        half(p+0x568)==1&&!word(p+0x5f4)&&word(p+0x17b4)==12&&
        saved>12&&saved<=62&&saved<=half(p+0x548)&&
        exchanged_escape_entry(s)&&bound_recovery_row(s,0x530)&&
        card_attack_ended(m,p,96,8)&&
        (p[0x2f6]?(p[0x531]==0xff&&(half(p+0x62c)&4)&&m->complete&&
            !m->original_call.complete&&!m->flags&&!m->start_frame_bits&&!m->blend_frames):
            completed_registered_motion_call(s,0,0,0));
}

/* 443AC0[248-205] ->25EAF0: EM10 uses 1338/1340, one MT draw.
 * Retain the real stamp0 MD1 and lethal Give07 receipt after C1 release. */
static int r400_death_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s->enemy || !p || positive_hp(p) || p[0x2f4] != 2 || p[0x2f7] || !registered_motion(&s->runtime) ||
      invalid_registered_motion_witness(s) || !registered_own_motion_resource(s))
    return 0;
  const gh_enemy_entry *e = s->runtime.entry;
  const gh_actor_motion *m = s->runtime.motion;
  unsigned native_model;
  if (e != &s->enemy->entry || m != &s->enemy->motion.motion || !e->b.work || e->b.work->room != 0x400 ||
      !gh_enemy_r400_em10_model(&e->request, word(p + 0x564), &native_model) ||
      e->request.flags || e->initialize.model.occurrence != native_model ||
      e->resource.file_extent != 3634176u || m->b.model != &e->initialize.model.model ||
      !gh_enemy_entry_model_has_registered_resource(m->b.model) || m->b.model->root.bytes != p ||
      half(p + 0x640) != e->request.entry_number || word(p + 0x1644) != e->request.flags ||
      word(p + 0x1648) != e->request.dependency_kind || word(p + 0x164c) != e->request.dependency_flags || p[0x1650] ||
      p[0x1651] != e->request.entry_number || p[0x17c3] ||
      memcmp(p + 0x17b8, (const uint8_t[]){1, 1, 0, 1, 0, 1}, 6) || !word(p + 0x17ac) ||
      word(p + 0x17ac) > 3 || word(p + 0x17b4) != 3 || s->enemy->timers.held || s->enemy->timers.loose ||
      s->enemy->timers.room_weapon_handle || word(p + 0x6ec) || word(p + 0x6f0))
    return 0;
  /* 25F1F0 has deliberately released the original invocation after the
  * terminal native sample; fresh Move calls continue the authored fade. */
  if (p[0x2f5] == 2 && p[0x2f6] >= 1 && p[0x2f6] <= 4 && !m->original_call.complete &&
      (word(p + 0x16d4) & 0x101002u) == 2u && p[0x531] == 0xff && (half(p + 0x62c) & 4u) &&
      !half(p + 0x434) && p[0x436] && m->bound && m->complete && m->sequence_valid &&
      !(m->motion.flags & 1u) && number(word(p + 0x430)) == (float)(m->motion.frames - 1) &&
      (bound_recovery_row(s, 0x1338) || bound_recovery_row(s, 0x1340)))
    return 1;
  if (!m->original_call.release_previous)
    return 0;
  if (!p[0x2f5] && !p[0x2f6] && s->death_phase < 2)
    return (bound_recovery_row(s, 0x13f0) || gh_enemy_r400_standing_lethal_sample(s->enemy)) &&
           completed_registered_motion_call(s, 0,
             (bound_recovery_row(s, 0x10cc) || bound_recovery_row(s, 0x10d4)) ? 5 : 10, 0);
  return (bound_recovery_row(s, 0x1338) || bound_recovery_row(s, 0x1340)) &&
         completed_registered_motion_call(s, 0, 5, 0);
}

int gh_enemy_r400_death_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  if (!m || !q || m->native_identity != m || !m->enemy_entry || !m->enemy_entry->reaction_move)
    return 0;
  const gh_enemy202_move *s = m->enemy_entry->reaction_move;
  return s->runtime.entry == m->enemy_entry && s->runtime.motion == m->motion_owner &&
         r400_death_owner(s, m->root.bytes) && s->death_phase == 4 && s->pending_ai_pc == 0x25e790 &&
         q == &s->reaction_sound && q->model == m && q->actor == &m->enemy_entry->object.view &&
         q->bank == 1 && q->program == 8 && !word(m->root.bytes + 0x424) && !q->other_actor && !q->part &&
         !q->argument7 && !q->argument8 && !q->sequence_owner && !q->sequence_record_index &&
         !q->sequence_surface && !memcmp(q->sequence_record, (const uint8_t[12]){0}, 12);
}

/* The two R103 EM14s use 443AC0[dep-205] -> 25E8A0. The default
 * standing branch below already draws once and selects 338 or 340.
 * Once the new C1 is installed the old Take will be consumed. */
/* Authenticate the interrupted 3D4 or 3EC call once. subsequent frames
 * retain the paid ledger and the actual338/340 invocation or its retired tail. */
static int r200_em28_square_death_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || !s->player || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || !gh_r200_em28_death_paid(&s->runtime.motion->b) ||
      s->enemy->timers.room_weapon_handle || s->runtime.timers!=&s->enemy->timers)
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const int deck=gh_r301_guard_death_resource(&s->runtime.motion->b);
  const int r205=gh_r205_carrier_resource(&s->runtime.motion->b);
  const int armed = deck||s->runtime.entry->request.entry_number == 0x11 || (r205&&!s->runtime.entry->request.entry_number);
  const gh_enemy_timers *timers = s->runtime.timers;
  if (!armed && (timers->held || timers->loose))
    return 0;
  if (armed && timers->held &&
      (timers->loose ||
       !gh_registered_equipment_owner(s->runtime.entry, gh_enemy_timers_held_weapon(timers), 0x368)))
    return 0;
  if (armed && timers->loose && !gh_enemy_timers_loose_chain_is_registered(timers))
    return 0;
  if (gh_r200_em28_death_row(m)) {
    if(timers->held)return 0;
    if (!p[0x2f5])
      return gh_r200_em28_death_bound(m);
    if (!p[0x436] || p[0x2f6] > 4)
      return 0;
    if (!p[0x2f6])
      return completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]);
    return !m->original_call.complete && (half(p + 0x62c) & 4u);
  }
  if (r205||deck) {
    /* A real paid lethal strike may interrupt15/16 at a nonzero SEQ mask.
     * Validate the same full sampled C1 before the original338/340 draw. */
    if (!p[0x2f5] && !p[0x2f6] && s->death_phase <= 2 && !invalid_registered_motion_witness(s) &&
        (gh_r205_carrier_combat_sample(m)||gh_r205_carrier_amplified_receipt(&m->b)))return 1;
    if (p[0x2f5] || p[0x2f6] || s->death_phase > 2 || invalid_registered_motion_witness(s) ||
        half(p + 0x3ac) || !completed_registered_motion_call(s, 0, m->blend_frames, 2u * p[0x17c3]) ||
        !completed_interval_sample(m, p, 0))
      return 0;
    if (!m->blend_frames)
      return bound_recovery_row(s, 0x98);
    if (m->blend_frames != 10)
      return 0;
    if (armed)
      return bound_recovery_row(s, 0x3e4) || bound_recovery_row(s, 0x648) || bound_recovery_row(s, 0x650);
    static const unsigned rows[] = {0x98, 0xb0, 0x3c4, 0x3cc, 0x3d4, 0x3dc, 0x3e4, 0x3ec};
    for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++)
      if (bound_recovery_row(s, rows[i]))
        return 1;
    return 0;
  }
  const int incoming = s->runtime.entry->request.entry_number == 0x15;
  if (p[0x2f5] || p[0x2f6] || s->death_phase > 2 || invalid_registered_motion_witness(s) ||
      (incoming ? !(bound_recovery_row(s, 0xb8) && m->motion.frames == 70 && word(p + 0x16c4) == 2)
             : armed ? !((bound_recovery_row(s, 0x98) && m->motion.frames == 101) ||
                 (bound_recovery_row(s, 0x3e4) && m->motion.frames == 91))
             : !((bound_recovery_row(s, 0x3d4) && m->motion.frames == 51) ||
                 (bound_recovery_row(s, 0x3ec) && m->motion.frames == 73))) ||
      half(p + 0x3ac) || !gh_actor_motion_matches_enemy_call(s->runtime.entry, m, 2, armed || incoming, 0) ||
      m->blend_frames != (armed && bound_recovery_row(s, 0x98) ? 0u : 10u) || m->flags != 2u * p[0x17c3] ||
      !completed_interval_sample(m, p, 0))
    return 0;
  const gh_hitarea_object *t = &s->enemy->hitareas.units[0];
  gh_title_player_view *actor = NULL;
  const gh_title_player_view *source = NULL;
  return s->enemy->hitareas.created[0] && !t->fallback && t->bytes && t->size >= 0x64 && t->group == 2 &&
         t->state == s->runtime.entry->b.init && !gh_hitarea_object_actor(t, &actor) &&
         actor == &s->runtime.entry->object.view && !gh_hitarea_object_last_hit_actor(t, &source) &&
         source == s->player && half(t->bytes + 0x46) == 7 && half(t->bytes + 0x44) == 100 &&
         !word(t->bytes + 0x40) && word(t->bytes + 0x60) == 3 && word(t->bytes + 0x4c) == 3;
}

static int r103_twin_square_death(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_entry *e = s->runtime.entry;
  const gh_actor_motion *m = s->runtime.motion;
  if (!s->enemy || !s->player || !e || !m || e != &s->enemy->entry || m != &s->enemy->motion.motion ||
      e->object.view.bytes != p || half(p + 0x2f4) != 2 || p[0x2f6] > 1 || p[0x2f7] ||
      !r103_arena_boss(e) || !gh_r103_twin_dead_binding(&m->b) || word(p + 0x6ec) ||
      s->enemy->timers.held || s->enemy->timers.loose || invalid_registered_motion_witness(s))
    return 0;
  const unsigned dep = e->request.dependency_kind;
  const uint8_t *leaf = elf_span(s->elf, s->elf_bytes, 0x443ac0u + 4u * (dep - 0x205u), 4);
  if (!leaf || word(leaf) != 0x25e8a0 || word(p + 0x17b4) != 3)
    return 0;
  if (p[0x2f6]) {
    const unsigned row = gh_r103_twin_dead_bound(m);
    return row == 0x338 || row == 0x340;
  }
  const gh_hitarea_object *take = &s->enemy->hitareas.units[0];
  gh_title_player_view *actor = NULL;
  const gh_title_player_view *source = NULL;
  return s->enemy->hitareas.created[0] && !take->fallback && take->bytes && take->size >= 0x64 &&
         take->group == 2 && take->state == e->b.init && !gh_hitarea_object_actor(take, &actor) &&
         actor == &e->object.view && !gh_hitarea_object_last_hit_actor(take, &source) &&
         source == s->player && half(take->bytes + 0x46) == 7 && half(take->bytes + 0x44) == 100 &&
         !word(take->bytes + 0x40) && word(take->bytes + 0x60) == 3 && word(take->bytes + 0x4c) == 3 &&
         completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
         /* Preserve the interrupted idle, turn, sidestep, or the
         * pre-strike part of the common 1AC attack. The original
         * Give07 lethal selector tests SEQ8, not the next AI action. */
         !half(p + 0x3ac) &&
         ((((bound_recovery_row(s, 0x10a8) && m->motion.frames == 121) ||
            (bound_recovery_row(s, 0x10b0) && m->motion.frames == 61) ||
            ((bound_recovery_row(s, 0x10e4) || bound_recovery_row(s, 0x10ec)) && m->motion.frames == 26)) &&
           completed_interval_sample(m, p, 0)) ||
          (bound_recovery_row(s, 0x1ac) && m->motion.frames == 51 && m->sequence_time <= 10 &&
           completed_interval_sample(m, p, 4)));
}

/* 20BB9C installs0200 directly, before25E600 binds338/340.
 * Keep each R103 MD0 or MD1 actor's published Square and interrupted C1. */
static int r103_short_square_death_entry(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s->enemy || !s->player || half(p + 0x2f4) != 2 || p[0x2f6] > 1 || p[0x2f7] || positive_hp(p) ||
      !s->runtime.entry || (!r103_arena_em00(s->runtime.entry) && !r103_arena_em03(s->runtime.entry)) || !registered_motion(&s->runtime) ||
      invalid_registered_motion_witness(s) || !registered_own_motion_resource(s))
    return 0;
  const gh_enemy_entry *e = s->runtime.entry;
  const gh_actor_motion *m = s->runtime.motion;
  const unsigned md1=e->request.dependency_kind==0x203;
  if (e != &s->enemy->entry || m != &s->enemy->motion.motion || e->initialize.model.occurrence != md1 ||
      (md1 && !gh_actor_motion_registered_arena_deflect(&m->b)) || p[0x17c3] > 1 ||
      !(p[0x2f6] ? completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3])
                 : (completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) ||
                    (!md1 && gh_actor_motion_registered_arena_md0_counter(&m->b) &&
                     (completed_registered_motion_call(s, 0, 2, 2u * p[0x17c3]) ||
                      completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]))))) ||
      !gh_enemy_entry_model_has_registered_resource(m->b.model) || word(p + 0x16d0) != 0x04200002u ||
      word(p + 0x16d4) != 0x08000000u || e->object.view.bytes != p || word(p + 0x6ec) ||
      s->enemy->timers.held || s->enemy->timers.loose)
    return 0;
  /* The original25E790 transition has already bound338/340 and set
  * phase1. reset_b clears the incoming packet next frame; authenticate
  * the persistent paid ledger and complete own-resource death C1 above,
  * as the shared default death path does, rather than reread that packet. */
  if (p[0x2f6])
    return word(p + 0x17ac) && word(p + 0x17ac) <= half(p + 0x548) &&
           word(p + 0x17ac) <= word(p + 0x17b4) &&
           (word(p + 0x17b4) == 3 || word(p + 0x17b4) == 4 || word(p + 0x17b4) == 6) &&
           (bound_recovery_row(s, 0x338) || bound_recovery_row(s, 0x340));
  const gh_hitarea_object *take = &s->enemy->hitareas.units[0];
  gh_title_player_view *actor = NULL;
  const gh_title_player_view *source = NULL;
  if (!s->enemy->hitareas.created[0] || take->fallback || take->size < 0x64 || take->group != 2 ||
      take->state != e->b.init || gh_hitarea_object_actor(take, &actor) || actor != &e->object.view ||
      gh_hitarea_object_last_hit_actor(take, &source) || source != s->player ||
      half(take->bytes + 0x46) != 7 || word(take->bytes + 0x40) || word(take->bytes + 0x60) != 3)
    return 0;
  const unsigned power = word(take->bytes + 0x4c), cue = half(take->bytes + 0x44), saved = word(p + 0x17ac);
  if (!(((power == 3 || power == 4) && cue == 100) || (power == 6 && cue == 10)) || !saved ||
      saved > half(p + 0x548) || saved > word(p + 0x17b4) ||
      word(p + 0x17b4) != power * (1u + !!(half(p + 0x3ac) & 0x100u)))
    return 0;
  if (md1) {
    /*234E24's own7CC/7D0 (Heat7D4) catch can be interrupted before
     * its [25,27] catch window. 20BB9C has already paid the real
     * Square and selected0200;25E790 must replace this61-frame C1
     * with338/340, rather than requiring an attack or stun predecessor.
     * The unchanged packet/ledger/registeredMD1 gates above still apply. */
    if (m->b.resource_bytes == 5274560u && !m->motion.flags && arena_rank_grab_sample(s, p, 0x7cc, 61))
      return 1;
    /* A finishing Square can land during 25887C recovery. The
     * nonlethal stun ledger has just been replaced by the lethal one. */
    if (bound_recovery_row(s, 0x648))
      return m->motion.frames == 111 && m->motion.flags == 1 && completed_interval_sample(m, p, 0);
    const unsigned count = gh_arena_md1_attack_intervals(&m->b, m->motion.offset, m->sequence_offset);
    return count && completed_interval_sample(m, p, count);
  }
  /* Native MD0 234DE0's 50C catch has four authored intervals,
   * independently of the MD1 7CC pair's two. A paid interrupt does not
   * require reaching the [25,27] grab window or ending the old clip. */
  if (gh_actor_motion_registered_arena_md0_counter(&m->b) && m->b.resource_bytes == 5274560u) {
    if (completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3])) {
      if (!m->motion.flags && m->motion.frames == 61 && m->motion.offset == word(m->b.resource + 0x50c) &&
          (m->sequence_offset == word(m->b.resource + 0x510) ||
           m->sequence_offset == word(m->b.resource + 0x514)) &&
          completed_interval_sample(m, p, 4))
        return 1;
      /* 25886C's own recovery can receive the next real Square. */
      if (bound_recovery_row(s, 0x98) && m->motion.frames == 101 && m->motion.flags == 1 &&
          completed_interval_sample(m, p, 0))
        return 1;
    }
    if (completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) && bound_recovery_row(s, 0x5f0) &&
        m->motion.frames == 86 && m->motion.flags == 1 && completed_interval_sample(m, p, 0))
      return 1;
    /* The debit replaces the preceding nonlethal ledger. Authenticate
     * the interrupted short/long hurt call and its actual sampled mask. */
    if (completed_registered_motion_call(s, 0, 2, 2u * p[0x17c3]) && !m->motion.flags) {
      if ((bound_recovery_row(s, 0x2d0) || bound_recovery_row(s, 0x2d8)) && m->motion.frames == 11 &&
          completed_interval_sample(m, p, 0))
        return 1;
      if (((bound_recovery_row(s, 0x2e0) && m->motion.frames == 58) ||
           (bound_recovery_row(s, 0x2e8) && m->motion.frames == 81)) &&
          completed_interval_sample(m, p, 1))
        return 1;
    }
  }
  const gh_em27_short_attack *row =
      gh_em27_short_pair(m->b.resource, m->b.resource_bytes, m->motion.offset, m->sequence_offset, NULL);
  return completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) && row &&
         row->frames == m->motion.frames && completed_interval_sample(m, p, row->intervals);
}

static gh_actor_motion_status advance_death_0025e600(gh_enemy202_move *s,uint8_t *p)
{
    gh_enemy_actor *enemy=s->enemy;
    const gh_enemy_move_actor *runtime=&s->runtime;
    const gh_enemy_entry *entry=runtime->entry;
    gh_actor_motion *motion=runtime->motion;
    gh_title_player_view *actor=&runtime->entry->object.view;
    const gh_boot_work *work=entry->b.work;
    uint32_t pc=0;
    /* The FF actor owns 0202 through 25F1F0, including its next Move
     * after releasing C1. A matching dependency alone is insufficient. */
    const int devil=r804_child221_retained_death(s,p)||
        (!enemy&&(work->room==0x100||registered_transform_fade(s,p))&&
         word(p+0x564)==0x220&&half(p+0x2fe)==0x220&&half(p+0x640)==0xff&&!positive_hp(p));
    if(!s->death_phase){
        const uint32_t dependency=word(p+0x564);
        const unsigned stamp=half(p+0x640);
        const int opening=work->room==0x100&&((dependency==0x203&&stamp==19)||
            (dependency==0x200&&(stamp==20||(stamp==8&&(p[0x2f5]==3||p[0x2f5]==2)))));
        const int guard=stamp==0x10&&!p[0x1650]&&(p[0x2f5]==0||p[0x2f5]==2);
        const int stamp11=r102_em00_stamp11(work,p)&&(p[0x2f5]==0||p[0x2f5]==2);
        const int story_counter=p[0x2f5]==2&&
            (r102_em00_stamp3(work,p)||r102_em00_stamp7_grab(work,p));
        /* Same registered AT0B EM00, now entering the original standing
         * Give07 zero-HP row rather than the paired-grab counter row. */
        const int area11_square_dead=r102_em00_stamp7_grab(work,p)&&!p[0x2f5]&&
            registered_motion(runtime)&&gh_enemy_entry_model_is_registered(&entry->initialize.model.model)&&
            entry->request.object_kind==0x202&&entry->request.dependency_kind==0x200&&
            entry->request.entry_number==7&&!entry->request.appearance&&!entry->request.flags&&
            !entry->request.dependency_flags&&entry->resource.kind==0x202&&
            (word(p+0x17b4)==3||word(p+0x17b4)==6);
        const int gate_em0a=r102_gate_em0a(work,p)&&(p[0x2f5]==1||p[0x2f5]==2||
            (!p[0x2f5]&&gh_actor_motion_registered_em0a_resource(&motion->b)));
        const int em03=r102_em03_stamp8(work,p)&&(p[0x2f5]==0||p[0x2f5]==2);
        const int area11_em02_dead=registered_r102_area11_stun_owner(s,p)&&(p[0x2f5]==0||p[0x2f5]==2)&&
            word(p+0x17b4)==3;
        const int r102=work->room==0x102&&((dependency==0x200&&(guard||stamp11))||
            story_counter||area11_square_dead||area11_em02_dead||gate_em0a||em03)&&
            !positive_hp(p)&&!p[0x2f7];
        const int arena=!positive_hp(p)&&(p[0x2f5]==1||p[0x2f5]==2||r103_short_square_death_entry(s,p)||r103_twin_square_death(s,p))&&
            (r103_arena_em00(entry)||r103_arena_em03(entry)||
             r103_arena_em0a(entry)||r103_arena_boss(entry)||
             (registered_balcony_unarmed(s,p)&&!p[0x2f7]&&
              (bound_recovery_row(s,0x530)?balcony_counter_death(s,p):balcony_lethal_ledger(p))));
        const int at3=r100_at3_enemy(work,p);
        const int west=(r100_at2_formation(work,p)||r100_at2_enemy(work,p)||at3||
            r100_west_em03_patrol(work,p)||(r100_west_em00_patrol(work,p)&&word(p+0x17b4)==80))&&!positive_hp(p)&&
            (p[0x2f5]==1||p[0x2f5]==2)&&!p[0x2f7];
        const int r104 = gh_enemy203_is_r104_entry(&entry->request, work->room) && !positive_hp(p) &&
                         !p[0x2f7] &&
                         ((word(p + 0x17b4) == 80 && (p[0x2f5] == 1 || p[0x2f5] == 2)) ||
                          (p[0x2f5]<=2 && gh_actor_motion_r104_wall_resource(&motion->b) &&
                           (gh_r104_fatal_contact(p)||r104_spent_fall_death(s,p))));
        const int side=r101_arena_airborne(enemy)&&
            ((dependency==0x200&&(stamp==0x16||stamp==0x18))||(dependency==0x202&&stamp==0x27)||
             (dependency==0x203&&(stamp==0x20||stamp==0x28)))&&
            !positive_hp(p)&&!p[0x2f7]&&(p[0x2f5]==0||p[0x2f5]==2);
        const int md3=r101_arena_em0f(enemy)&&gh_enemy202_is_r101_em0f_defeat(&entry->object.view)&&
            !p[0x2f7]&&(p[0x2f5]==1||p[0x2f5]==2);
        const int wave4=r101_arena_em27(work,p)&&!positive_hp(p)&&!p[0x2f7]&&
            (p[0x2f5]==0||p[0x2f5]==2);
        const int r200 =
        !positive_hp(p) && !p[0x2f7] &&
        ((!stamp && r200_shockwave_recoil_actor(entry, p) && (p[0x2f5] == 1 || p[0x2f5] == 2)) ||
             (gh_r200_em1a_square_dead(&motion->b) &&
              (!p[0x2f5] ||
               (p[0x2f5] == 2 &&
                /* 25F488 has retired C1 and tallied the drop. The per-move
               * collision flags are rebuilt each frame; 62C bit4 persists. */
                (p[0x2f6] ? (p[0x2f6] <= 4 && (half(p + 0x62c) & 4u) && p[0x436] &&
                             !motion->original_call.complete &&
                             (bound_recovery_row(s, 0x1338) || bound_recovery_row(s, 0x1340)))
                          : (p[0x436] && completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]) &&
                             (bound_recovery_row(s, 0x1338) || bound_recovery_row(s, 0x1340))))))));
        if (!opening && !r102 && !arena && !west && !r104 && !side && !md3 && !wave4 && !r200 &&
            !r200_em28_square_death_owner(s,p) &&
            !r203_em0b_square_response(s, p) && !r203_partner_death(s, p) && !r203_retained_boss(s, p) &&
            !r202_death_owner(s, p) && !r202_escort_death_owner(s, p) && !r302_death_owner(s, p) &&
            !r702_take19_death_owner(s,p) && !stage8_retained_death(s,p) &&
            !late_death_owner(s, p) && !late19_death_owner(s, p) && !r400_death_owner(s, p) &&
            !r704_death_owner(s, p) && !registered_default_death_owner(s, p) &&
            !registered_em0a_death_owner(s, p) && !gh_actor_motion_bound_em00_death(motion) &&
            !(devil && (p[0x2f5] == 1 || p[0x2f5] == 2) && !p[0x2f7]))
          return stop(s, 0x25e600, GH_ACTOR_MOTION_UNSUPPORTED);
        if(r702_armed_body_death_owner(s,p))s->wait_resource=entry->resource.source;
        if ((word(p + 0x6e4) || word(p + 0x6e8)) && r101_md3_square_death_owner(s, p)) {
          for (unsigned hand = 0; hand < 2; hand++) {
            const gh_actor_motion_status released = em0f_release_throw(s, p, hand, 1, 0);
            if (released)
              return released;
          }
        }
        if(word(p+0x6e4)||word(p+0x6e8))return stop(s,0x26a938,GH_ACTOR_MOTION_UNSUPPORTED);
        /* 25E630 unconditionally calls 26B1E8. The live room object has
         * no guest 6EC pointer. A retry after detach must finish 1CF4A8. */
        if(word(p+0x6ec))return stop(s,0x26b1e8,GH_ACTOR_MOTION_UNSUPPORTED);
        const int left_shield =
            runtime->timers && runtime->timers->held && enemy && runtime->timers == &enemy->timers &&
            ((gh_r600_initial_resource_state(&motion->b, 0) && gh_enemy_r600_void_death(motion->b.model) &&
              !enemy->timers.loose && !enemy->timers.room_weapon_handle &&
              gh_registered_equipment_owner(entry, gh_enemy_timers_held_weapon(runtime->timers), 0x366)) ||
             (word(p + 0x564) == 0x21e && r300_md2_square_death_owner(s, p)) ||
             (r200 && gh_r200_em1a_square_dead(&motion->b) && !enemy->timers.loose &&
              !enemy->timers.room_weapon_handle && r200_em1a_independent_shield(s, p)) ||
             (r203_held_shield(s, p) && (r203_partner_death(s, p) || r203_retained_boss(s, p))) ||
             /* The attack owner requires positive HP. At death the retained
              * hit and the registered left-hand OM366 prove ownership. */
             (work->room == 0x803 && gh_r803_em1c_take19_binding(&s->runtime.motion->b) &&
              r702_take19_death_owner(s, p) && !enemy->timers.loose && !enemy->timers.room_weapon_handle &&
              gh_registered_equipment_owner(entry, gh_enemy_timers_held_weapon(runtime->timers), 0x366)));
        if(runtime->timers&&runtime->timers->held&&!left_shield){
            if(!registered_equipped_death(s,p) && !r200_em28_square_death_owner(s,p))
                return stop(s,0x26b1e8,GH_ACTOR_MOTION_UNSUPPORTED);
            const gh_actor_motion_status drop=gh_enemy_timers_drop_equipped_0026b1e8(
                &enemy->timers,&enemy->entry,enemy->b.actors,&pc);
            if(drop)return stop(s,pc?pc:0x26b1e8,drop);
        }else if(room_pickup_pending(runtime->timers)){
            if(!enemy||runtime->timers!=&enemy->timers||!registered_default_death_owner(s,p)||
               !enemy->timers.room_weapon_handle||
               (!enemy->timers.room_weapon_drop_stage&&!gh_enemy_room363_attached(enemy)))
                return stop(s,0x26b1e8,GH_ACTOR_MOTION_UNSUPPORTED);
            const gh_actor_motion_status drop=gh_enemy_timers_drop_room_weapon_0026b1e8(
                &enemy->timers,&enemy->entry,enemy->b.actors,enemy->b.weapon_scroll,&pc);
            if(drop)return stop(s,pc?pc:0x26b1e8,drop);
        }else if(!left_shield&&gh_enemy_timers_weapon_kind(runtime->timers))
            return stop(s,0x26b1e8,GH_ACTOR_MOTION_UNSUPPORTED);
        if(word(p+0x70c))return stop(s,0x1c2318,GH_ACTOR_MOTION_UNSUPPORTED);
        if(word(p+0x730))return stop(s,0x1d0108,GH_ACTOR_MOTION_UNSUPPORTED);
        /* 26BB70 acts only on dependency211. */
        if (word(p + 0x738)) {
          gh_om_factory *f = s->projectile_factory;
          void *raw = NULL;
          pc = 0;
          if (!f || !s->enemy ||
              !gh_enemy_stage5_is_cem00_entry(&s->enemy->entry.request, s->enemy->entry.b.work->room) ||
              s->enemy->entry.request.appearance != 0x1a ||
              gh_room_object_lookup(f->bindings.pools, word(p + 0x738), GH_ROOM_OBJECT_OM, f, &raw) ||
              !raw || !gh_om_r500_1a_3b1_bound(raw, &s->enemy->entry.initialize.model.model) ||
              gh_om_r500_1a_3b1_release(raw, 1, &pc))
            return stop(s, pc ? pc : 0x1d0408, GH_ACTOR_MOTION_UNSUPPORTED);
          put(p + 0x738, 0);
        }
        if(word(p+0x6f0))return stop(s,0x1d04d0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(left_shield){
            /* 25E694 -> 1D04D0 resets all four selector bytes. The
             * shield stays attached and the actor retains its owner. */
            const gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon(runtime->timers);
            if(!held||held->model.root.size<0x2f8)return stop(s,0x1d04d0,GH_ACTOR_MOTION_BOUNDS);
            put(held->model.root.bytes+0x2f4,0x600);
        }
        if(word(p+0x708)){uint32_t at=0;if(gh_enemy_r506_37a_idle_001d05c0(s->enemy,&at))return stop(s,at?at:0x1d05c0,GH_ACTOR_MOTION_UNSUPPORTED);}
        if(word(p+0x16d4)&0x20u){
            gh_actor_motion_status status=death_effect(s,1,2);
            if(status)return status;
            put(p+0x16d4,word(p+0x16d4)&~0x20u);
        }
        p[0x1864]=0;
        if(p[0x2f5]>=5)p[0x2f5]=0;
        const uint8_t *descriptor=elf_span(s->elf,s->elf_bytes,0x3bf878+8u*p[0x2f5],8);
        if(!descriptor||half(descriptor)||half(descriptor+2)!=0xffff)
            return stop(s,0x25e600,GH_ACTOR_MOTION_UNSUPPORTED);
        s->pending_ai_pc=word(descriptor+4);
        s->death_phase=1;
    }
    if(s->wait_resource.owner&&s->death_phase<=7&&s->wait_resource.kind==0x204&&
       (!r103_arena_em0a(entry)||s->pending_ai_pc!=0x25e790))
        return stop(s,0x25e790,GH_ACTOR_MOTION_UNSUPPORTED);
    if(s->pending_ai_pc==0x25fa18&&half(p+0x640)==8)
        return stamp8_transform_death_0025fa18(s,p);
    if(s->pending_ai_pc==0x25f1f0)return death_fade_0025f1f0(s,p);
    if(s->pending_ai_pc==0x25ed00)return advance_knockdown_death_0025ed00(s,p);
    if(s->pending_ai_pc!=0x25e790)return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
    const int arena_md2=r103_arena_em0a(entry);
    if(s->death_phase>=2&&s->death_phase<=7&&arena_md2&&
       !arena_md2_standing_death_retry(s,p))return stop(s,0x25e790,GH_ACTOR_MOTION_UNSUPPORTED);
    if (s->death_phase == 1 && gh_r704_hold_death_binding(&motion->b) && !p[0x2f6]) {
      /*443AC0[265-205]=25EA24: exact3988, release1:2, no MT. */
      gh_actor_motion_status status = death_effect(s, 1, 2);
      if (status)
        return status;
      s->reaction_resource_offset = 0x3988;
      s->death_phase = 2;
    }
    if(s->death_phase==1){
        if(late_death_owner(s,p)&&!p[0x2f6]){
            const unsigned dep=word(p+0x564);uint32_t draw=0;
            /* 25E97C consumes its draw although both arms name31A4. */
            if(dep!=0x264&&gh_game_mt_next_0030f348(&entry->b.init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            s->reaction_resource_offset=dep==0x256?((draw&1u)?0x340:0x338):
                dep==0x250?((draw&1u)?0xacc:0xad4):dep==0x260?0x31a4:
                ((word(p+0x16d4)&0x10000000u)?0x33a8:0x33b0);
            s->death_phase=dep==0x250?12:2;
            /* The optional EM64 companion call precedes C1. */

        }
    }
    if(s->death_phase==1){
        if(arena_md2){
            if(!registered_em0a_death_owner(s,p))return stop(s,0x25e790,GH_ACTOR_MOTION_UNSUPPORTED);
            s->wait_resource=entry->resource.source;
            if(p[0x2f6])s->reaction_resource_offset=bound_recovery_row(s,0xacc)?0xacc:0xad4;
        }
        if(p[0x2f6]>1){s->substate67_stage=5;s->death_phase=9;return advance_state0_tail(s,p);}
        if(p[0x2f6])s->death_phase=5;
        else{
            const gh_object_view *resource=&entry->resource;
            const int r202=r202_death_owner(s,p);
            const int r104=gh_enemy203_is_r104_entry(&entry->request,work->room);
            /*443AC0[20C-205] ->25E8D4: the same ACC/AD4 branch,
             * with the two real AT6 actors' paid Square provenance. */
            const int gate_em0a = gh_r301_em0c_square_death_paid(&motion->b) ||
                                  (late19_death_owner(s, p) && word(p + 0x564) == 0x279) || r104 || r202 ||
                                  arena_md2 || r102_gate_em0a(work, p) ||
                                  registered_em0a_death_owner(s, p) || r203_em0b_square_response(s, p);
            /* Retain the already authenticated body-hit death source before
             * its original C1 is eventually released by25F1F0. */
            if (r702_body_death_owner(s, p))
              s->wait_resource = entry->resource.source;
            /*443AC0[21A-205]=25EAF0: one original low-bit draw,
             * 0 ->1338, 1 ->1340. Do not use the MD0 338/340 pair. */
            const size_t partner = (gh_r200_em1a_square_dead(&motion->b) ||
                (word(p+0x564)==0x21e && r300_md2_square_death_owner(s,p))) ? 0x1338u
                                   : r702_body_death_owner(s, p) ? gh_r702_body_death_base(&motion->b)
                                   : (late19_death_owner(s, p) && word(p + 0x564) == 0x21f) ? 0x1760
                                   : (r400_death_owner(s, p) || r302_death_owner(s, p))     ? 0x1338
                                   : r202_escort_death_owner(s, p)                          ? 0x1760
                                   : r203_partner_death(s, p) ? (word(p + 0x564) == 0x208 ? 0x1760 : 0x1338)
                                                              : 0;
            const size_t required=partner?partner+16:gate_em0a?0xadc:0x348;
            if(!resource->file_extent_known||resource->file_extent<required||
               resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x25e790,GH_ACTOR_MOTION_BOUNDS);
            uint32_t draw;
            if(gh_game_mt_next_0030f348(&entry->b.init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            /* 443AC0[dependency-205] selects 25E8D4 for 020A..020E. */
            if(partner)s->reaction_resource_offset=(r702_body_death_owner(s,p)&&(gh_r702_md2_binding(&motion->b)||
                (gh_r506_native_resource(&motion->b)&&word(p+0x564)==0x20e)))?
                ((draw&1u)?0xaccu:0xad4u):partner+8u*(draw&1u);
            else if(gate_em0a)s->reaction_resource_offset=(draw&1u)?0xacc:0xad4;
            else if (r101_md3_square_death_owner(s, p)||em70_team_death_owner(s,p)) {
              const uint8_t *leaf = elf_span(s->elf, s->elf_bytes, 0x443ac0u + 4u * (word(p+0x564) - 0x205u), 4);
              if (!leaf || word(leaf) != 0x25eabc)
                return stop(s, 0x25e790, GH_ACTOR_MOTION_UNSUPPORTED);
              s->reaction_resource_offset = (draw & 1u) ? 0xf0c : 0xf14;
            } else
              s->reaction_resource_offset = (draw & 1u) ? 0x340 : 0x338;
            s->death_phase=(r202||r104)?12:2;
        }
    }
    if(s->death_phase==12){
        gh_actor_motion_status status=registered_death_sound(s,p,0x23);
        if(status)return status;
        s->death_phase=2;
    }
    if(s->death_phase==2&&late_death_owner(s,p)&&word(p+0x564)==0x264&&word(p+0x740))
        return stop(s,0x27dcd0,GH_ACTOR_MOTION_UNSUPPORTED);
    if(s->death_phase==2){
        if(!s->substate67_motion.active){
            const uint8_t *row=entry->resource.bytes+s->reaction_resource_offset;
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                &s->substate67_motion,motion,&motion->b,word(row),word(row+4),0,5,p[0x17c3]?2:0,1);
            if(status)return stop(s,s->substate67_motion.frontier?s->substate67_motion.frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(&s->substate67_motion);
        if(status)return stop(s,s->substate67_motion.frontier?s->substate67_motion.frontier:0x2a8578,status);
        s->death_phase=3;
    }
    if(s->death_phase==3){
        /* 25FE30's first valid bounded branch: ordinary spawn flags and
         * dependency203 without the transform-on-death bit. 294998 has
         * no decrement when the shared manager byte is zero. */
        if(!s->pending_transform_resource&&!(word(p+0x16d4)&0x1000000u)&&
           !(word(p+0x1644)&0x800000u)&&entry->b.init->enemies[0x53e]&&
           (registered_default_death_owner(s,p)||r400_death_owner(s,p)||registered_native_death_transform(s,p))&&
           gh_enemy_entry_model_has_registered_resource(&entry->initialize.model.model)){
            /* 25FE98 -> 294998 decrements the nonzero signed byte, then
             * 25FEA8/B0 returns0 before flags200, quota or any MT draw.
             * Keep this committed across a suspended death sound. */
            --entry->b.init->enemies[0x53e];
        }else if(s->pending_transform_resource||(!(word(p+0x1644)&0x800000u)&&(word(p+0x16d0)&0x200u))){
            int selected;
            gh_actor_motion_status status=registered_transform(s,p,0,&selected);
            if(status)return status;
            if(selected){
                status=disable_transform_take(s);
                if(status)return status;
            }
            s->pending_transform_resource=0;
            s->transform_submit_stage=0;
        }else if(!(word(p+0x1644)&0x800000u)&&
           ((word(p+0x16d4)&0x1000000u)||(word(p+0x16d0)&0x200u)||
            entry->b.init->enemies[0x53e]))
            return stop(s,0x25fe30,GH_ACTOR_MOTION_UNSUPPORTED);
        s->death_phase=4;
    }
    if(s->death_phase==4&&(gh_enemy203_is_r104_entry(&entry->request,work->room)||
       r201_wave_death_owner(s,p)||r400_death_owner(s,p)||r202_death_owner(s,p)||r202_escort_death_owner(s,p)||r302_death_owner(s,p)||late_death_owner(s,p)||
       r804_weak_square_death_owner(s,p)||gh_r704_hold_death_binding(&motion->b)||r103_arena_boss(entry))){
        gh_actor_motion_status status=registered_death_sound(s,p,8);
        if(status)return status;
        ++p[0x2f6];s->death_phase=5;
    }
    if(s->death_phase==4){
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!s->reaction_sound.actor)s->reaction_sound=(gh_motion_sound_request){
            .model=motion->b.model,.actor=actor,.bank=1,.program=(int16_t)(half(p+0x424)+8u)};
        uint32_t handle;
        const gh_enemy202_move *previous=entry->reaction_move;
        const int md3_square=(r101_md3_square_death_owner(s,p)||em70_team_death_owner(s,p))&&gh_r101_md3_square_death_row(motion);
        const int r204_unarmed=(r703_square_death_owner(s,p)&&gh_r703_square_death_row(motion))||
          (r303_em78_square_death_owner(s,p)&&gh_r303_em78_square_death_bound(motion))||
          (r204_unarmed_square_death_owner(s,p)&&gh_r204_unarmed_death_bound(motion))||
          (r300_md2_square_death_owner(s,p)&&gh_r300_md2_square_death_bound(motion)) ||
          (r300_md4_square_death_owner(s,p)&&gh_r300_md4_square_death_bound(motion));
        const int r205_square=((gh_r205_carrier_resource(&motion->b)||gh_r301_guard_death_resource(&motion->b))&&gh_r200_em28_death_bound(motion))||
          ((gh_r205_em1a_shield_square_resource(&motion->b)||gh_r205_em1a_melee_resource(&motion->b))&&
           gh_r200_em1a_square_death_bound(motion));
        if(r205_square||md3_square||r204_unarmed){if(previous&&previous!=s)return stop(s,0x2cba48,GH_ACTOR_MOTION_BUSY);s->enemy->entry.reaction_move=s;}
        gh_actor_motion_status status=motion->b.sound(motion->b.sound_context,&s->reaction_sound,&handle,&pc);
        if(r205_square||md3_square||r204_unarmed)s->enemy->entry.reaction_move=previous;
        if(status)return stop(s,pc?pc:0x2cba48,status);
        ++p[0x2f6];
        s->death_phase=5;
    }
    if(s->death_phase==5){
        put(p+0x54c,0x40400000);
        put_half(p+0x434,half(p+0x434)|8u);
        int ended=0;
        if(!runtime->bindings->canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*runtime->bindings->canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        if(ended){
            p[0x2f5]=(word(p+0x1644)&0x800000u)?3:2;
            p[0x2f6]=p[0x2f7]=0;
            s->substate67_stage=5;
            s->death_phase=9;
        }else s->death_phase=6;
    }
    if(s->death_phase==6){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->death_phase=7;
    }
    if(s->death_phase==7){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=5;
        s->death_phase=9;
    }
    return advance_state0_tail(s,p);
}

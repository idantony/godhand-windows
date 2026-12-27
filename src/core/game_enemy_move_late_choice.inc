#include "game_actor_motion_r806_combo16.h"
#include "game_actor_motion_r602_em64_wait.h"
#include "game_enemy_late_choice.h"
static int r401_em75_owner(const gh_enemy202_move *, const uint8_t *);
static int r700_native_boss_combat_owner(const gh_enemy202_move *, const uint8_t *);
/* 43AC50 and 43AEE0 give native EM75 and EM76 the same fixed wait
 * (23BB58 / 23C864). Disguise MDs do not own this pair. */
static int r700_native_boss_wait_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if ((!r700_native_boss_combat_owner(s,p) && !r401_em75_owner(s,p)) ||
      (s->pending_ai_pc != 0x23b968 && s->pending_ai_pc != 0x23c620) ||
      half(p + 0x2f4) != (s->pending_ai_pc == 0x23b968 ? 0x6b00 : 0x6c00) || p[0x2f6] > 1 || p[0x2f7] ||
      p[0x17c3] > 1)
    return 0;
  /*23D134 may suspend while replacing the old C1. Keep the actual
   *pending23E8/23EC call, rather than trying to recertify its predecessor. */
  if (!p[0x2f6] && s->substate67_stage == 102 && s->substate67_motion.active &&
      !s->substate67_motion.complete)
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion,
                                                      s->runtime.motion, 0x23e8, 0x23ec, 0, 10,
                                                      2u * p[0x17c3], 1);
  if (p[0x2f6])
    return completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) && bound_recovery_row(s, 0x23e8);
  /* 2705D8 publishes 6C while the final sample of 15, 16 or 17
   * remains bound. Use the issued call to distinguish the two-sequence
   * attacks from 16's fixed 2308, even after a rank change. */
  const gh_actor_motion *attack = s->runtime.motion;
  const unsigned row=gh_r700_native_own_call_row(attack);
  if (s->pending_ai_pc == 0x23c620 && !p[0x17c3] &&
      (row==0x22bc||row==0x22c8||row==0x22d4||row==0x2310||row==0x2318||
       row==0x22ec||row==0x2324||row==0x2304)&&
      completed_registered_motion_call(s,0,attack->blend_frames,0)&&
      !(attack->motion.flags & 1u) && p[0x436] == 1 && !attack->step_stage && !attack->sequence_stage &&
      !attack->sequence_pending && attack->motion.frames > 0 &&
      isfinite(attack->step_dt) && attack->step_dt > 0 && isfinite(attack->sequence_window) &&
      attack->sequence_window > 0 && attack->sequence_window <= attack->motion.frames &&
      /*157C18 keeps the completed fractional sample at41C while430
       *is clamped to frames-1. A real end step need not sample an integer. */
      r702_issued_attack_ended_sample(attack,p))
    return 1;
  /*2371DC..1F0: the real53 hold's terminal240C sample publishes6C.
   *The existing C1 remains bound until23C620 selects the fixed23E8 pair.*/
  const gh_actor_motion *held = s->runtime.motion;
  if (s->pending_ai_pc == 0x23c620 && !p[0x17c3] && completed_registered_motion_call(s, 0, 0, 0) &&
      bound_recovery_row(s, 0x240c) && held->motion.frames == 139 && !(held->motion.flags & 1u) &&
      p[0x436] == 1 && !half(p + 0x3ac) && !held->step_stage && !held->sequence_stage &&
      !held->sequence_pending && isfinite(held->step_dt) && held->step_dt > 0 &&
      isfinite(held->sequence_window) && held->sequence_window > 0 &&
      held->sequence_window <= 139.0f && r702_issued_attack_ended_sample(held,p))
    return 1;
  return (completed_registered_motion_call(s, 0, 0, 2u * p[0x17c3]) ||
          completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3])) &&
         (bound_recovery_row(s, 0x2274) || bound_recovery_row(s, 0x227c));
}
static int r700_native_boss_combat_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !s->runtime.entry->b.work ||
      s->runtime.entry->b.work->room != 0x700 || invalid_registered_motion_witness(s) ||
      !registered_own_motion_resource(s) || !positive_hp(p))
    return 0;
  const gh_enemy_entry *e = s->runtime.entry;
  const gh_late_boss *b = gh_late_boss_placement(&e->request, 0x700);
  return b && b->dependency == 0x276 && e->resource.file_extent == 5777856 &&
         !e->initialize.model.occurrence &&
         gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model) &&
         word(p + 0x564) == 0x276 && word(p + 0x1648) == 0x276 && !word(p + 0x1644) && !word(p + 0x164c) &&
         !half(p + 0x640) && !p[0x1650] && !p[0x1651] && word(p + 0x118) == b->scale && !word(p + 0x6ec) &&
         !word(p + 0x6f0) && !s->runtime.timers->held && !s->runtime.timers->loose;
}
/* Native276 Give19 receipt survives replacement of its predecessor C1. */
/*435940/435B40[276-200] ->2144D8/214684. Retain the actual
 *own turn C1 through the shared chooser until the next bind. */
/* Original native276 handoff: a new action selector does not turn
 *the retained C1 into idle. Authenticate the complete own invocation and
 *its original row/parameters, shared by each recovered destination. */
/* EM75/76 share the same motion and sequence pairs relative to
 * their own EFF directory. Only transfer completed calls from the
 * verified movement and charge set on the R401 branch. */
static int em75_76_walk_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  return r700_native_boss_combat_owner(s, p) || r401_em75_owner(s, p);
}
static int r700_native_handoff_call(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r700_native_boss_combat_owner(s, p) || p[0x17c3])
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const gh_late_boss *profile = gh_late_take_profile(m->b.model);
  if (!profile || profile->dependency != 0x276 || !m->bound || !m->complete || !m->sequence_valid ||
      m->step_stage || m->sequence_stage || m->sequence_pending || !m->motion.frames ||
      !isfinite(m->sequence_time) || m->sequence_time < 0 || m->sequence_time >= m->motion.frames ||
      !isfinite(m->sequence_window) || m->sequence_window < 0 || m->sequence_window > m->motion.frames ||
      memcmp(p + 0x41c, &m->sequence_time, 4))
    return 0;
  return gh_r700_native_own_call_row(m) != 0;
}

static int em75_76_walk_handoff(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r401_em75_owner(s, p))
    return r700_native_handoff_call(s, p);
  const gh_actor_motion *m = s->runtime.motion;
  if (p[0x17c3] || !m->bound || !m->complete || !m->sequence_valid || m->step_stage || m->sequence_stage ||
      m->sequence_pending || !m->motion.frames || !isfinite(m->sequence_time) || m->sequence_time < 0 ||
      m->sequence_time > m->motion.frames || memcmp(p + 0x41c, &m->sequence_time, 4) ||
      !completed_registered_motion_call(s, 0, m->blend_frames, 0))
    return 0;
  switch (gh_r700_native_authored_call_row(m->b.resource, m->b.resource_bytes, m->motion.offset,
                                           m->sequence_offset, m->blend_frames, m->flags)) {
  case 0x2274:
  case 0x227c:
  case 0x228c:
  case 0x2294:
  case 0x229c:
  case 0x22a4:
  case 0x22ac:
  case 0x2330:
  case 0x233c:
  case 0x2348:
  case 0x2388:
  case 0x23e8:
  case 0x22bc:
  case 0x22c8:
  case 0x22d4:
  case 0x2310:
  case 0x2318:
  case 0x22ec:
  case 0x2324:
    return 1;
  default:
    return 0;
  }
}
static int r700_native08_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || s->pending_ai_pc != 0x214298 || !em75_76_walk_owner(s, p) || p[0x17c3] ||
      p[0x2f7] > 1)
    return 0;
  const unsigned stage = s->substate67_stage;
  const int pair = completed_registered_motion_call(s, 0, 5, 0) &&
                   (bound_recovery_row(s, 0x22a4) || bound_recovery_row(s, 0x22ac));
  if (pair && ((half(p + 0x2f4) == 0x800 && p[0x2f6] >= 1 && p[0x2f6] <= 2) ||
               (stage == 57 || stage == 58 || stage == 59 || stage == 60 || stage == 61)))
    return 1;
  if (half(p + 0x2f4) != 0x800 || p[0x2f6])
    return 0;
  if (s->substate67_motion.active && !s->substate67_motion.complete) {
    const gh_actor_motion_call *c = &s->substate67_motion;
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion, 0x22a4,
                                                      0x22a8, 0, 5, 0, 1) ||
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion, 0x22ac,
                                                      0x22b0, 0, 5, 0, 1);
  }
  if (stage && stage != 54)
    return 0;
  return em75_76_walk_handoff(s, p);
}
static int r700_native08_return(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->substate67_stage == 60 && r700_native08_owner(s, p) &&
         completed_registered_motion_call(s, 0, 5, 0) && !s->runtime.motion->step_stage &&
         !s->runtime.motion->sequence_stage && !s->runtime.motion->sequence_pending;
}
/* 437980[276-200] -> 221278. The second arm uses 2308 even at
 * Heat 5. Preserve the sequence signed at the start of the call. */
static int r700_native16_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || s->pending_ai_pc != 0x21fd50 || !r700_native_boss_combat_owner(s, p) ||
      half(p + 0x2f4) != 0x1600 || p[0x2f6] > 1 || p[0x2f7] || p[0x17c3])
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const gh_actor_motion_call *call = &s->substate67_motion;
  const unsigned row = word(p + 0x5f8) ? 0x2304u : 0x22ecu;
  if (call->active && !call->complete) {
    if (p[0x2f6] || s->substate67_stage != 200 || s->reaction_resource_offset != row ||
        (s->substate67_phase != 4 && (row != 0x22ec || s->substate67_phase != 8)))
      return 0;
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, call, m, row,
                                                      row + s->substate67_phase, 0, 10, 0, 1);
  }
  if (!p[0x2f6])
    return !s->substate67_stage && r700_native_handoff_call(s, p);
  return word(p + 0x5f8) <= 1 && gh_r700_native_own_call_row(m) == row &&
         completed_registered_motion_call(s, 0, 10, 0);
}
/*438E90[276-209] ->2302E8: two fixed own MD0 pairs, no draw. */
static int r700_native17_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || s->pending_ai_pc != 0x22fae0 || !em75_76_walk_owner(s, p) ||
      half(p + 0x2f4) != 0x1700 || p[0x2f6] > 1 || p[0x2f7] || p[0x17c3])
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const unsigned row = (word(p + 0x16d4) & 0x80u) ? 0x22ec : 0x2324;
  if (s->substate67_motion.active && !s->substate67_motion.complete)
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, row,
                                                      row + (heat_category(s) == 5 ? 8 : 4), 0, 3, 0, 1);
  if (completed_registered_motion_call(s, 0, 3, 0) &&
      bound_attack_pair(s, (const uint16_t[]){0x22ec, 0x2324}, 2))
    return 1;
  if (p[0x2f6] || s->substate67_stage)
    return 0;
  return em75_76_walk_handoff(s, p);
}
static int r700_native17_return(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->substate67_stage == 204 && r700_native17_owner(s, p) &&
         completed_registered_motion_call(s, 0, 3, 0) && !s->runtime.motion->step_stage &&
         !s->runtime.motion->sequence_stage && !s->runtime.motion->sequence_pending;
}
static int r700_native_front_take_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r700_native_boss_combat_owner(s, p) || !s->runtime.hitareas ||
      s->runtime.hitareas != &s->enemy->hitareas || p[0x2f7] || p[0x17c3] > 1 ||
      !gh_r700_native19_paid(p) ||
      !isfinite(number(word(p + 0x17cc))))
    return 0;
  /* 1FCDxx's ordinary hitarea frame consumes +44 and last_hit_actor
  * after the first reaction frame. The surviving original receipt is
  * actor+17AC/+17B4 and the genuinely issued2364 C1, not a live contact. */
  if (s->state1_phase <= 6 && !p[0x2f6]) {
    const gh_hitarea_object *body = &s->runtime.hitareas->units[0];
    if (!body->bytes || body->size < 0x48 || half(body->bytes + 0x44) != 10 ||
        half(body->bytes + 0x46) != 0x19)
      return 0;
  }
  /* 24E138 writes native step1. The common frame tail clears the
  * transient dispatch cursor, not the completed2364 invocation. */
  if (s->state1_phase <= 6)
    return half(p + 0x2f4) == 0x101 && p[0x2f6] <= 1 &&
           (p[0x2f6] == 0 ? gh_late_square_post(s->runtime.motion)
                          : completed_registered_motion_call(s, 0, 2, 2u * p[0x17c3]) &&
                                bound_recovery_row(s, 0x2364));
  if (s->pending_ai_pc != 0x24da80 || s->reaction_resource_offset != 0x2364)
    return 0;
  if (s->state1_phase == 7 && s->substate67_motion.active && !s->substate67_motion.complete)
    return s->substate67_motion.current == s->runtime.motion;
  return completed_registered_motion_call(s, 0, 2, 2u * p[0x17c3]) && bound_recovery_row(s, 0x2364);
}
/*24DB6C's actual rear heading retains the debit and interrupted
 *own C1, then43E2F0[276-200] selects236C without a motion draw. */
static int r700_native_rear_take_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s ||
      (!(!s->pending_ai_pc && s->state1_phase <= 6 && p[0x2f6] == 3) && s->pending_ai_pc != 0x24da80) ||
      !r700_native_boss_combat_owner(s, p) || p[0x17c3] || !gh_r700_native19_paid(p))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (s->state1_phase >= 31 && s->state1_phase <= 40)
    return completed_registered_motion_call(s, 0, 2, 0x40) && bound_recovery_row(s, 0x236c);
  if (half(p + 0x2f4) != 0x101 || p[0x2f7])
    return 0;
  if (!p[0x2f6] && s->state1_phase <= 6)
    return gh_late_square_post(m);
  /* The ordinary frame clears its transient AI cursor after24ECxx.
  * Native step3 still owns the issued rear236C, including on the next
  * Move before24C0F0 reconstructs the24DA80 dispatch. */
  if (p[0x2f6] == 3)
    return s->state1_phase <= 6 && completed_registered_motion_call(s, 0, 2, 0x40) &&
           bound_recovery_row(s, 0x236c) && !m->step_stage && !m->sequence_stage && !m->sequence_pending;
  if (p[0x2f6] != 2)
    return 0;
  if (s->state1_phase == 30 && s->substate67_motion.active && !s->substate67_motion.complete)
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, 0x236c,
                                                      0x2370, 0, 2, 0x40, 1);
  if (s->state1_phase > 30)
    return 0;
  return gh_late_square_call(m);
}
static int r700_native_rear_take_return(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->state1_phase == 34 && r700_native_rear_take_owner(s, p) &&
         !s->runtime.motion->step_stage && !s->runtime.motion->sequence_stage &&
         !s->runtime.motion->sequence_pending;
}
static int r700_native_front_take_return(const gh_enemy202_move *s, const uint8_t *p)
{
  return r700_native_front_take_owner(s, p) && s->state1_phase == 13 && half(p + 0x2f4) == 0x101 &&
         p[0x2f6] == 1;
}
/* EV36 removes the spectator. SetEm0 owns the EM75 MD0 resource. */
static int r401_em75_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->enemy && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == &s->enemy->timers &&
         s->runtime.entry->object.view.bytes == p && gh_r401_em75_binding(&s->runtime.motion->b) &&
         !invalid_registered_motion_witness(s) && registered_own_motion_resource(s) && positive_hp(p) &&
         !word(p + 0x6ec) && !word(p + 0x6f0) && !s->runtime.timers->held && !s->runtime.timers->loose;
}
static int r700_native_buff_return(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->pending_ai_pc == 0x2457d0 && s->substate67_stage == 232 && word(p + 0x2f4) == 0x58a00u &&
         (r700_native_boss_combat_owner(s, p) || r401_em75_owner(s, p)) && completed_registered_motion_call(s, 0, 0, 0) &&
         bound_recovery_row(s, 0x2388) && card_attack_ended(s->runtime.motion, p, 15, 0);
}
/* Original2457D0, three real C1s. Buff flags are written only after the
 * second Bind returns; no original state is forced to bypass a clip. */
static gh_actor_motion_status advance_r700_native_buff_002457d0(gh_enemy202_move *s, uint8_t *p)
{
  if ((!r700_native_boss_combat_owner(s, p) && !r401_em75_owner(s, p)) || half(p + 0x2f4) != 0x8a00 || p[0x2f6] > 5 || p[0x2f7])
    return stop(s, 0x2457d0, GH_ACTOR_MOTION_UNSUPPORTED);
  gh_enemy_actor *a = s->enemy;
  gh_actor_motion *m = s->runtime.motion;
  uint32_t pc = 0;
  put(p + 0x250, word(p + 0x250) | 0x10000u);
  if (!s->substate67_stage)
    s->substate67_stage = 230;
  if (s->substate67_stage == 230) {
    const unsigned phase = p[0x2f6];
    if (!(phase & 1u)) {
      const unsigned row = phase == 0 ? 0x23d8 : phase == 2 ? 0x23e0 : 0x2388;
      gh_actor_motion_call *call = &s->substate67_motion;
      if (!call->active) {
        gh_actor_motion_status st = gh_actor_motion_call_open_parameters_002a8578(
            call, m, &m->b, word(a->entry.resource.bytes + row), word(a->entry.resource.bytes + row + 4), 0,
            phase == 0 ? 3 : 0, 0, 1);
        if (st)
          return stop(s, call->frontier ? call->frontier : 0x2a8578, st);
      }
      gh_actor_motion_status st = gh_actor_motion_call_step_002a8578(call);
      if (st)
        return stop(s, call->frontier ? call->frontier : 0x2a8578, st);
      *call = (gh_actor_motion_call){0};
      if (phase == 2) {
        p[0x17be] = (uint8_t)(((unsigned)p[0x17be] + 1u) % 3u);
        uint32_t flags = word(p + 0x16d4) & 0xfffefc7fu;
        if (p[0x17be] == 1)
          flags |= word(p + 0x564) == 0x276 ? 0x280u : 0x80u;
        else if (p[0x17be] == 2)
          flags |= word(p + 0x564) == 0x276 ? 0x300u : 0x100u;
        put(p + 0x16d4, flags);
        p[0x1869] = 4;
        put(p + 0x17a8, 0);
      }
      p[0x2f6]++;
    }
    s->substate67_stage = 231;
  }
  if (s->substate67_stage == 231) {
    if (p[0x2f6] == 1)
      put(p + 0x54c, 0x40400000u);
    else if (p[0x2f6] == 3)
      put(p + 0x54c, 0x40000000u);
    if (!a->b.canonical_rate)
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    int ended = 0;
    gh_actor_motion_status st =
        gh_actor_motion_step_00157c18(m, *a->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (st)
      return stop(s, pc ? pc : 0x157c18, st);
    if (ended && p[0x2f6] < 5)
      p[0x2f6]++;
    s->substate67_stage = ended && p[0x2f6] == 5 && bound_recovery_row(s, 0x2388) ? 232 : 233;
  }
  if (s->substate67_stage == 232) {
    gh_actor_motion_status st = choose_after_substate_002705d8(s, p);
    if (st)
      return st;
    s->substate67_stage = 233;
  }
  if (s->substate67_stage == 233) {
    if (gh_player_root_rotation_0014f9f0(&a->entry.object.view, a->b.entry.work,
                                         GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = 234;
  }
  if (s->substate67_stage == 234) {
    if (gh_player_root_translation_0014f928(&a->entry.object.view, a->b.entry.work,
                                            GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}
/* 262AA8 receives these own-resource idle C1 calls from211C08. */
/* Only native256 admits the original276468 mirror. Other late
 * families retain their existing zero-flag boundary. Use this same
 * receipt flag at each consumer after strict family/resource checks. */
static uint16_t late_boss_call_flags(const uint8_t *p)
{
  return word(p + 0x564) == 0x256 ? 2u * p[0x17c3] : 0;
}
static const gh_late_boss *late_boss_choice_family(const gh_enemy202_move*s,const uint8_t*p)
{
 if(!s->enemy||s->runtime.entry!=&s->enemy->entry||s->runtime.motion!=&s->enemy->motion.motion||
    s->runtime.timers!=&s->enemy->timers||s->runtime.entry->object.view.bytes!=p||
    invalid_registered_motion_witness(s)||!registered_own_motion_resource(s))return NULL;
 const gh_enemy_entry*e=s->runtime.entry;const gh_actor_model*m=&e->initialize.model.model;if(!e->b.work)return NULL;
 const gh_late_boss*b=gh_late_boss_placement(&e->request,e->b.work->room);
 if(!b||(b->dependency!=0x256&&b->dependency!=0x260&&b->dependency!=0x264)||m->native_identity!=m||m->enemy_entry!=e||
    !gh_enemy_entry_model_has_registered_resource(m)||e->initialize.model.occurrence||
    word(p+0x564)!=b->dependency||word(p+0x1644)!=b->flags||word(p+0x1648)!=b->dependency||word(p+0x164c)||
    half(p+0x640)!=b->stamp||p[0x1650]!=b->appearance||p[0x1651]!=b->stamp||p[0x17c3]>(b->dependency==0x256?1u:0u)||
    word(p+0x118)!=b->scale||!positive_hp(p)||word(p+0x6ec)||
    s->runtime.timers->held||s->runtime.timers->room_weapon_factory||s->runtime.timers->room_weapon_handle||
    s->runtime.timers->room_weapon_stage||s->runtime.timers->room_weapon_drop_stage)return NULL;
 return b;
}
/* Only the observed R806 native EM56 turn C1. Reuse262AA8 and
 *2705D8 at their existing completed-sample continuation points. */
/* 2146F0 uses the completed turn, while 2147AC can select a follow-up
 * after clearing the packed state. Neither call replaces the issued C1. */
static int r804_turn_choice(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !p || !s->enemy || s->pending_ai_pc != 0x214298 || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.entry->object.view.bytes != p ||
      !positive_hp(p) || p[0x17c3] > 1 || !registered_own_motion_resource(s) || word(p + 0x6ec) ||
      word(p + 0x6f0) || s->enemy->timers.held || s->enemy->timers.loose ||
      s->enemy->timers.room_weapon_handle)
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const int stage = s->substate67_stage;
  if ((stage != 56 && stage != 59 && stage != 60 && stage != 61) ||
      !completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]) ||
      !gh_r804_turn_pair(&m->b, m->motion.offset, m->sequence_offset) || m->motion.frames != 29 ||
      m->step_stage || m->sequence_stage || m->sequence_pending || !completed_interval_sample(m, p, 0))
    return 0;
  if (half(p + 0x2f4) == 0x800 && p[0x2f6] == 1 && p[0x2f7] <= 1)
    return 1;
  return (stage == 59 || stage == 61) && !word(p + 0x2f4) && card_attack_ended(m, p, 29, 0);
}

static int r806_turn_choice(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_late_boss *b = late_boss_choice_family(s, p);
  if (!b || b->dependency != 0x256 || s->runtime.entry->b.work->room != 0x806 ||
      s->pending_ai_pc != 0x214298 ||
      !((half(p + 0x2f4) == 0x800 && p[0x2f6] == 1 && p[0x2f7] <= 1) ||
        /* 214700 returns to idle before 2147AC's second chooser. The
         * original last turn C1 remains current through that same Move. */
        (!word(p + 0x2f4) && s->substate67_stage == 59 && s->runtime.motion->motion.frames == 11 &&
         card_attack_ended(s->runtime.motion, p, 11, 0))) ||
      (s->substate67_stage != 56 && s->substate67_stage != 59 && s->substate67_stage != 60) ||
      !completed_registered_motion_call(s, 0, 5, late_boss_call_flags(p)) ||
      (!bound_recovery_row(s, 0x259c) && !bound_recovery_row(s, 0x25a4)))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  return !m->step_stage && !m->sequence_stage && !m->sequence_pending && isfinite(m->sequence_time) &&
         m->sequence_time >= 0;
}

/* 24CF18 has already consumed the original modulo-12 recovery draw.
 * Its ordinary failure arm calls262AA8 at24CF90 while the short hurt
 * is still playing: this is a completed sample, not an end-frame gate.
 * Keep the paid own3300/3308/3310 receipt; never substitute idle C1. */
static int r602_front_hurt_choice(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || s->pending_ai_pc != 0x24c3c8 || s->state1_phase != 26 || !late_boss_choice_family(s, p) ||
      !r602_front_hurt(s, p) || word(p + 0x2f4) != 0x10001u || word(p + 0x5f4) ||
      !isfinite(number(word(p + 0x17cc))) || number(word(p + 0x17cc)) > 0)
    return 0;
  return completed_interval_sample(s->runtime.motion, p, 0);
}

static int r602_turn_choice(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || s->pending_ai_pc != 0x214298 || !late_boss_choice_family(s, p) ||
      !gh_r602_em64_attack_resource(&s->runtime.motion->b) || !gh_r602_em64_turn_row(s->runtime.motion) ||
      (s->substate67_stage != 56 && s->substate67_stage != 59 && s->substate67_stage != 60 &&
       s->substate67_stage != 61) ||
      !completed_interval_sample(s->runtime.motion, p, 1))
    return 0;
  if (half(p + 0x2f4) == 0x800 && p[0x2f6] == 1 && p[0x2f7] <= 1)
    return 1;
  return !word(p + 0x2f4) && (s->substate67_stage == 59 || s->substate67_stage == 61) &&
         card_attack_ended(s->runtime.motion, p, 36, 0x10);
}
static int r602_turn_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || s->pending_ai_pc != 0x214298 || !late_boss_choice_family(s, p) ||
      !gh_r602_em64_attack_resource(&s->runtime.motion->b) || p[0x17c3] || p[0x2f7] > 1)
    return 0;
  if (half(p + 0x2f4) != 0x800)
    return r602_turn_choice(s, p);
  if (p[0x2f6] > 1)
    return 0;
  if (s->substate67_stage == 54 && s->substate67_motion.active) {
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion,
                                                      s->runtime.motion, 0x327c, 0x3280, 0, 5, 0, 1) ||
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion,
                                                      s->runtime.motion, 0x3284, 0x3288, 0, 5, 0, 1);
  }
  if (gh_r602_em64_turn_row(s->runtime.motion))
    return 1;
  if (p[0x2f6])
    return 0;
  if (gh_r602_em64_attack_row(s->runtime.motion))
    return card_attack_ended(s->runtime.motion, p, s->runtime.motion->motion.frames, half(p + 0x3ac));
  return completed_registered_motion_call(s, 0, 10, 0) &&
         (bound_recovery_row(s, 0x326c) || bound_recovery_row(s, 0x3274) || bound_recovery_row(s, 0x33b8) ||
          bound_recovery_row(s, 0x33c0));
}
/* 436120[275/276-205] -> 21508C leaves duration zero and speed one. */
static int r700_em76_rear_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  /* 21508C selects 22B4/22B8 without changing the initial zero
   * duration. Both variants at 2151E8 therefore start at sample zero. */
  if (s->pending_ai_pc != 0x214de0 || p[0x2f7] > 1 || p[0x17c3] > 1 ||
      !em75_76_walk_owner(s, p))
    return 0;
  /* 215984 calls 262AA8 before 215C60 calls 2705D8. That first call
   * can change 2F5 even though the last 22B4 sample still owns the frame.
   * Keep both calls and the original random stream on this path. */
  if (s->substate67_stage == 245 && !p[0x2f4] && !p[0x2f6])
    return (r401_em75_owner(s,p) ? completed_registered_motion_call(s,0,3,0x40u|2u*p[0x17c3])
                                 : r700_native_handoff_call(s, p)) && bound_recovery_row(s, 0x22b4) &&
           (p[0x436] || (half(p + 0x3ac) & 0x10u));
  if (half(p + 0x2f4) != 0xa00)
    return 0;
  if (!p[0x2f6]) {
    const gh_actor_motion_call *c = &s->substate67_motion;
    if (c->active && !c->complete)
      return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion, 0x22b4,
                                                        0x22b8, 0, 3, 0x40u | 2u * p[0x17c3], 1);
    /* 214298 can turn directly into this step. Keep the issued
     * turn, walk or idle sample until 2151E8 binds 22B4. */
    return em75_76_walk_handoff(s, p);
  }
  return p[0x2f6] == 1 && bound_recovery_row(s, 0x22b4) &&
         completed_registered_motion_call(s, 0, 3, 0x40u | 2u * p[0x17c3]);
}

static int r700_native_chase_sample(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || s->pending_ai_pc != 0x213ea8 || !r700_native_handoff_call(s, p) ||
      !bound_recovery_row(s, 0x2284) || !completed_registered_motion_call(s, 0, 10, 0))
    return 0;
  if (half(p + 0x2f4) == 0x700 && p[0x2f6] == 1 && p[0x2f7] <= 1)
    return 1;
  /* 214184 can choose a successor before the final root update.
   * Both the far check at 2141EC and the attack at 214274 still
   * consume the original chase sample in that same Move. */
  if ((s->substate67_stage != 207 && s->substate67_stage != 209) ||
      !stride_wrapped(s->runtime.motion, p, 110))
    return 0;
  const uint32_t state = word(p + 0x2f4);
  return !state || state == 0x800 || state == 0x1300 || state == 0x6c00 || state == 0x8800 ||
         state == 0x8900;
}
static int late_boss_choice_owner(const gh_enemy202_move*s,const uint8_t*p)
{
  if (r804_turn_choice(s,p))return 1;
  if(s&&s->substate67_stage==206&&r700_native16_owner(s,p)&&!p[0x1864]&&
     (half(p+0x3ac)&0x10u)&&completed_interval_sample(s->runtime.motion,p,6))return 1;
  /* 214274 passes the sampled 2284 chase to the common attack
   * selector before replacing its own C1. Variant one also pursues
   * beyond the normal distance gate. */
  if (s && s->substate67_stage == 209 && r700_native_chase_sample(s, p))
    return 1;
  /* 21FC4C..21FCB4 can enter 262AA8 during the last interval of
   * 22BC, 22C8, 22D4 or 2318. The final motion sample can still be
   * several frames away when the original follow-up window opens. */
  if (s && s->substate67_stage == MELEE_FOLLOWUP_STAGE && r700_native15_owner(s, p, 1) &&
      word(p + 0x2f4) == 0x11500u && !p[0x1864] && (half(p + 0x3ac) & 0x10u) &&
      completed_interval_sample(s->runtime.motion, p, 4))
    return 1;
  /* 235D04..235D28 offers a follow-up in the active grab interval.
   * The current 2400/2414 motion belongs to the boss, including rank 5. */
  if (s && s->pending_ai_pc == 0x234d30 && s->substate67_stage == 180 && (half(p + 0x3ac) & 0x10u) &&
      ((word(p + 0x2f4) == 0x14b00 && r700_native_grab_owner(s, p)) ||
       (!word(p + 0x2f4) && r700_native_handoff_call(s, p) &&
        bound_attack_pair(s, (const uint16_t[]){0x2400, 0x2414}, 2) &&
        r702_issued_attack_ended_sample(s->runtime.motion, p))) &&
      completed_registered_motion_call(s, 0, 10, 0) && !s->runtime.motion->step_stage &&
      !s->runtime.motion->sequence_stage && !s->runtime.motion->sequence_pending && heat_category(s) >= 3 &&
      !(number(word(p + 0x17cc)) > 0))
    return 1;
  if(s&&s->substate67_stage==188&&r700_native05_owner(s,p))return 1;
  if(s&&s->state1_phase==37&&r700_native_rear_take_owner(s,p))return 1;
  if(s&&s->pending_ai_pc==0x214298&&(s->substate67_stage==52||s->substate67_stage==56||s->substate67_stage==59||s->substate67_stage==61)&&
     r700_native08_owner(s,p)&&completed_registered_motion_call(s,0,5,0))return 1;
  if (s->substate67_stage == 244 && p[0x2f6] == 1 && r700_em76_rear_owner(s,p)) return 1;
  /*24E498 ->262AA8 after the actual hurt wait reaches zero. This
  * is still the issued2364 C1 and retained debit, not an idle claim. */
  if (r700_native_front_take_owner(s, p) && s->pending_ai_pc == 0x24da80 && s->state1_phase == 22 &&
      half(p + 0x2f4) == 0x101 && p[0x2f6] == 1)
    return 1;
  if ((r700_native_boss_combat_owner(s, p) || r401_em75_owner(s, p)) && s->pending_ai_pc == 0x211c08 && s->substate67_stage == 46 &&
      !half(p + 0x2f4) && p[0x2f6] <= 3 && !p[0x2f7] && p[0x17c3] <= 1 &&
      completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
      (bound_recovery_row(s, 0x2274) || bound_recovery_row(s, 0x227c)))
    return 1;
  if (s->pending_ai_pc == 0x211c08 && s->substate67_stage == 46 && s->enemy &&
      s->runtime.entry == &s->enemy->entry && s->runtime.motion == &s->enemy->motion.motion &&
      gh_r804_entry_binding(&s->runtime.motion->b) && s->runtime.entry->object.view.bytes == p &&
      !word(p + 0x6ec) && !word(p + 0x6f0) && !half(p + 0x2f4) && p[0x2f6] <= 3 && !p[0x2f7] &&
      /*211F10 passes276468's retained mirror to the real idle C1.
       *262AA8 does not clear17C3 before continuing ordinary selection. */
      p[0x17c3]<=1 && completed_registered_motion_call(s, 0, 10, 2u*p[0x17c3]) &&
      (bound_recovery_row(s, 0x1fb0) || bound_recovery_row(s, 0x1fb8)))
    return 1;
  const gh_late_boss *b = late_boss_choice_family(s, p);
  if (!b)
    return 0;
  return s->pending_ai_pc == 0x211c08 && s->substate67_stage == 46 && !half(p + 0x2f4) && p[0x2f6] <= 3 &&
         !p[0x2f7] && completed_registered_motion_call(s, 0, 10, late_boss_call_flags(p)) &&
         (bound_recovery_row(s, b->first) ||
          bound_recovery_row(s, b->dependency == 0x256 ? 0x25dc : b->first + 8));
}

static int late_boss_wait_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 const gh_late_boss*b=late_boss_choice_family(s,p);if(!b||p[0x2f7]||
  (s->pending_ai_pc!=0x23b968&&s->pending_ai_pc!=0x23c620))return 0;
 if (b->dependency == 0x264 && !p[0x2f6]) {
   const gh_actor_motion *m = s->runtime.motion;
   const gh_actor_motion_call *c = &s->substate67_motion;
   if (s->substate67_stage == 102 && c->active && !c->complete)
     return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, m, 0x33b8, 0x33bc, 0, 10,
                                                       2u * p[0x17c3], 1);
   if (s->substate67_stage >= 102 && s->substate67_stage <= 109 && gh_r602_em64_wait_row(m))
     return 1;
   /*2705D8 replaces the finished own attack at23D134.  Keep the
    * actual sampled C1, not a fictitious intervening idle bind. */
   if (s->pending_ai_pc == 0x23c620 &&
       (gh_r602_em64_reverse_row(m) || gh_r602_em64_attack_row(m) || gh_r602_em64_turn_row(m) ||
        gh_r602_em64_hold_row(m)) &&
       r702_issued_attack_ended_sample(m, p))
     return 1;
 }
 if (!p[0x2f6]) {
   if (completed_registered_motion_call(s, 0, 0, late_boss_call_flags(p)) && bound_recovery_row(s, b->first))
     return 1;
   /* 21F8B8/2357D4 can select6C after an attack has ended. The
   * original23C620 phase0 does not require the old clip to be idle;
   * it replaces it at23D134 after its one table-selection draw.
   * Authenticate the retained completed own C1, not the newly changed
   * packed selector, and never redraw or reissue that predecessor. */
   const gh_actor_motion *m = s->runtime.motion;
   if (b->dependency != 0x256 || s->pending_ai_pc != 0x23c620 || !m->motion.frames)
     return 0;
   /* 2383D0 ends a grab on a zero-blend release, with the last
   * sequence mask already clear when the recovery selector runs. */
   if (completed_registered_motion_call(s, 0, 0, 2u * p[0x17c3]))
     return (bound_recovery_row(s, 0x2b2c) || bound_recovery_row(s, 0x2b48)) &&
            card_attack_ended(m, p, m->motion.frames, 0);
   if (completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3])) {
     /* 438FC4 ->230104 selects all three original paired attacks.
      * 230E7C enters2705D8 after their last sample; that selector may
      * choose6C before23D134 replaces the retained own C1. */
     static const uint16_t paired_rows[] = {0x2a3c, 0x2a30, 0x2670};
     for (unsigned i = 0; i < 3; i++) {
       const size_t paired = paired_rows[i];
       const uint8_t *r = m->b.resource;
       if (paired + 12 <= m->b.resource_bytes && m->motion.offset == word(r + paired) &&
           (m->sequence_offset == word(r + paired + 4) ||
            (paired != 0x2670 && m->sequence_offset == word(r + paired + 8))) &&
           card_attack_ended(m, p, m->motion.frames, paired == 0x2670 ? 0x50 : 0x10))
         return 1;
     }
     const unsigned row = gh_r806_combo16_row(&m->b, m->motion.offset, m->sequence_offset);
     /* The 2B34 finisher retains bit 0x40 until the replacement clip. */
     return (row == 0x2c60 || row == 0x2a8c || row == 0x2b34) &&
            card_attack_ended(m, p, m->motion.frames, row == 0x2b34 ? 0x50 : 0x10);
   }
   if (!completed_registered_motion_call(s, 0, 10, late_boss_call_flags(p)) || !card_attack_ended(m, p, m->motion.frames, 0x10))
     return 0;
   static const uint16_t attack_rows[] = {0x2a8c, 0x2a98, 0x2aa4, 0x2ab0, 0x2abc, 0x2ae4, 0x2bd8};
   for (unsigned i = 0; i < sizeof(attack_rows) / sizeof(*attack_rows); i++) {
     const size_t row = attack_rows[i];
     const uint8_t *r = m->b.resource;
     if (row + 12 <= m->b.resource_bytes && m->motion.offset == word(r + row) &&
         (m->sequence_offset == word(r + row + 4) || m->sequence_offset == word(r + row + 8)))
       return 1;
   }
   return 0;
 }
 if(p[0x2f6]!=1||!completed_registered_motion_call(s,0,10,late_boss_call_flags(p)))return 0;
 if(b->dependency==0x260)return bound_recovery_row(s,0x31c4)||bound_recovery_row(s,0x31cc)||
    bound_recovery_row(s,0x31d4)||bound_recovery_row(s,0x31dc);
 return b->dependency==0x264?bound_recovery_row(s,0x33b8):
  bound_recovery_row(s,0x2afc)||bound_recovery_row(s,0x2b04)||
  (s->pending_ai_pc==0x23c620&&bound_recovery_row(s,0x2be4));
}
int gh_enemy_late_boss_recovery_sound_request(const gh_actor_model*m,const gh_motion_sound_request*q)
{
 if(!m||!q||m->native_identity!=m||!m->enemy_entry||!m->enemy_entry->reaction_move)return 0;
 const gh_enemy202_move*s=m->enemy_entry->reaction_move;
 if(s->runtime.entry!=m->enemy_entry||!late_boss_wait_owner(s,m->root.bytes)||
    s->substate67_stage!=109||q!=&s->reaction_sound||q->model!=m||q->actor!=&m->enemy_entry->object.view||
    q->bank!=1||q->other_actor||q->part||q->argument7||q->argument8||q->sequence_owner||
    q->sequence_record_index||q->sequence_surface||memcmp(q->sequence_record,(const uint8_t[12]){0},12))return 0;
 const uint16_t cue=(uint16_t)((uint16_t)q->program-(uint16_t)word(m->root.bytes+0x424));
 if(word(m->root.bytes+0x564)==0x260)return cue==10||cue==11||cue==14||cue==15||cue==16;
 return word(m->root.bytes+0x564)==0x264?(cue==10||cue==11):
  ((half(m->root.bytes+0x3ac)&2u)?cue==11:cue==11||cue==14||cue==15||cue==16||cue==17);
}
static int late_boss_wait_return(const gh_enemy202_move*s,const uint8_t*p)
{
 return s->substate67_stage==105&&p[0x2f6]==1&&p[0x1864]<=1&&
  half(p+0x2f4)==(s->pending_ai_pc==0x23b968?0x6b00:0x6c00)&&
  (late_boss_wait_owner(s,p)||r700_native_boss_wait_owner(s,p));
}

/* 444140[264-209] selects2632B8 before268068. */
static gh_actor_motion_status late_boss_rear_choice(gh_enemy202_move*s,uint8_t*p,
 float distance,float angle,int*chosen)
{
 if(word(p+0x564)!=0x264)return GH_ACTOR_MOTION_OK;
 const float timer=number(word(p+0x16e4));
 if(!isfinite(timer))return stop(s,0x2632b8,GH_ACTOR_MOTION_UNSUPPORTED);
 if(timer>0||ordered_abs(angle)<=number(0x3f060a92u)||distance>=25)return GH_ACTOR_MOTION_OK;
 gh_game_mt random=s->enemy->b.entry.init->random;uint32_t draw;
 if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
 if(!(draw&3u)&&word(p+0x740))return stop(s,0x27dd00,GH_ACTOR_MOTION_UNSUPPORTED);
 s->enemy->b.entry.init->random=random;enemy_decision(p,0,0x44,0);*chosen=1;
 return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status triangle_rear_clear_00273c38(gh_enemy202_move *,const uint8_t *,int *);

/* Distinct original unarmed leaves: EM56=265FD8/267DC4,
 * EM64=2649E4/266960. Neither uses the ordinary263584 player-angle gate. */
static gh_actor_motion_status late_boss_unarmed_choice(gh_enemy202_move*s,uint8_t*p,
 float distance,float height,unsigned heat,gh_game_mt random,int*chosen)
{
 uint32_t draw;gh_game_init_state*init=s->enemy->b.entry.init;
 /*444770[276] ->26466C. The first native state has1869=0 and
  * therefore selects the original8A preparation without an MT draw. */
 /* 444770[275] enters at2646C4, after the 276-only grab test.
  * 2458FC/245914 likewise add the 0x200 bit only for 276. */
 if (word(p + 0x564) == 0x276 || word(p + 0x564) == 0x275) {
   uint32_t route = word(p + 0x16d4);
   if (word(p + 0x564) == 0x276 && distance < 25.0f && (route & 0x200u)) {
     int grab = (route & 0x100u) != 0;
     if (!grab) {
       if (gh_game_mt_next_0030f348(&random, &draw))
         return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
       grab = (draw & 1u) != 0;
     }
     /* Original270D00 excludes only221/20B/242; native276 compares
    * the actual aliased player/actor Y delta with0.1, no extra draw. */
     if (grab && height <= number(0x3dcccccdu))
       return commit_attack_0026ee40(s, p, random, heat, 0x4b, 100, 0, chosen);
   }
   if ((route & 0x10000u) || (int8_t)p[0x1869] <= 0) {
     init->random = random;
     enemy_decision(p, 0, 0x8a, 0);
     *chosen = 1;
     return GH_ACTOR_MOTION_OK;
   }
   /* 2646EC: rank1 uses4, later ranks9. Out of that near range,
   * 2647D8 accepts only9<distance<16 for17; all other distances
   * reach2663A8 and444BD0[276-205] ->267D40, without a draw. */
   if (distance < (heat < 2 ? 4.0f : 9.0f)) {
     /* 264724 halves the signed maximum HP toward zero. Only the
      * lower half consumes the first draw, even with a blocked 16. */
     if ((int16_t)half(p + 0x54a) <= (int16_t)half(p + 0x548) / 2) {
       if (gh_game_mt_next_0030f348(&random, &draw))
         return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
       if ((draw & 1u) && !(route & 0x10380u))
         return commit_attack_0026ee40(s, p, random, heat, 0x16, 100, 0, chosen);
     }
     if (distance < 6.25f) {
       if (gh_game_mt_next_0030f348(&random, &draw))
         return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
       if (!(draw & 3u)) {
         int clear;
         gh_actor_motion_status status = triangle_rear_clear_00273c38(s, p, &clear);
         if (status)
           return status;
         if (clear) {
           /* 267F3C sets variant 1 without the 267C4C attack timers. */
           init->random = random;
           enemy_decision(p, 0, 0x0a, 1);
           *chosen = 1;
           return GH_ACTOR_MOTION_OK;
         }
       }
     }
     return commit_attack_0026ee40(s, p, random, heat, 0x15, 100, 0, chosen);
   }
   if (distance > 9.0f && distance < 16.0f && (!(route & 0x100u) || (int8_t)p[0x1869] <= 0)) {
     init->random = random;
     enemy_decision(p, 0, 0x17, 0);
     *chosen = 1;
     return GH_ACTOR_MOTION_OK;
   }
   init->random = random;
   if (word(p + 0x16e0))
     return GH_ACTOR_MOTION_OK;
   if ((route & 0x100u) && (int8_t)p[0x1869] > 0 && distance > 9.0f) {
     enemy_decision(p, 0, 0x39, 0);
     *chosen = 1;
     return GH_ACTOR_MOTION_OK;
   }
   if (!(route & 0x380u) && distance > 9.0f && (int32_t)word(p + 0x17a8) >= 31) {
     enemy_decision(p, 0, 0x3a, 0);
     *chosen = 1;
   }
   return GH_ACTOR_MOTION_OK;
 }

 /* 444770[279-200] -> 264F68. 12C4F0 tests 501/601, 10B670 tests 700.
  * Only the grab and 15 take 267C4C's 100/30 attack timers. */
 if (word(p + 0x564) == 0x279) {
   const int near = distance < (heat < 2 ? 6.25f : 9.0f);
   if (!near && !(distance > 9.0f && distance < 20.25f)) {
     init->random = random;
     return GH_ACTOR_MOTION_OK;
   }
   if (gh_game_mt_next_0030f348(&random, &draw))
     return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
   int grab = draw % 6u == 0;
   if (near && !grab) {
     const unsigned state = half(s->player->bytes + 0x2f4);
     grab = state == 0x501 || state == 0x601;
     if (state == 0x700) {
       if (gh_game_mt_next_0030f348(&random, &draw))
         return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
       grab = (draw & 1u) != 0;
     }
   }
   if (grab && height <= number(0x3dcccccdu))
     return commit_attack_0026ee40(s, p, random, heat, 0x4b, 100, 0, chosen);
   unsigned next = 0x17;
   if (near) {
     if (gh_game_mt_next_0030f348(&random, &draw))
       return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
     next = 0x4a;
     if (draw % 3u) {
       if (gh_game_mt_next_0030f348(&random, &draw))
         return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
       if (!(draw & 1u))
         return commit_attack_0026ee40(s, p, random, heat, 0x15, 100, 0, chosen);
       next = 0x16;
     }
   }
   init->random = random;
   enemy_decision(p, 0, (uint8_t)next, 0);
   *chosen = 1;
   return GH_ACTOR_MOTION_OK;
 }
 if(word(p+0x564)==0x256){
  if(distance<(heat<2?4.0f:6.25f)){
   if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
   const uint16_t state=half(s->player->bytes+0x2f4);
   int grab=!(draw&3u)||state==0x501||state==0x601;
   if(!grab&&state==0x700){
    if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
    grab=(draw&1u)!=0;
   }
   if(grab&&height<=number(0x3dcccccdu)){
    init->random=random;enemy_decision(p,0,0x4b,0);*chosen=1;return GH_ACTOR_MOTION_OK;
   }
   if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
   return commit_attack_0026ee40(s,p,random,heat,(draw&1u)?0x16:0x15,100,0,chosen);
  }
  if(distance>9&&distance<16){
   if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
   init->random=random;enemy_decision(p,0,(draw&3u)?0x17:0x16,0);*chosen=1;return GH_ACTOR_MOTION_OK;
  }
  init->random=random;
  if(!word(p+0x16e0)&&!(word(p+0x16d4)&0x04000000u)&&distance>16){
   put(p+0x16e0,450);enemy_decision(p,0,0x23,0);*chosen=1;
  }
  return GH_ACTOR_MOTION_OK;
 }
 if(word(p+0x564)==0x260){
  if(distance<20.25f){
   if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
   if(draw%5u==3)return commit_attack_0026ee40(s,p,random,heat,0x16,100,0,chosen);
   if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
   return commit_attack_0026ee40(s,p,random,heat,draw%5u==3?0x22:0x15,100,0,chosen);
  }
  if(!word(p+0x16e0)&&distance>12.25f&&distance<225){
   if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
   if(draw%3u&&!(word(p+0x16d4)&0x800u)){init->random=random;put(p+0x16e0,30);return GH_ACTOR_MOTION_OK;}
   unsigned attack=0;
   if(distance<25){
    if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
    if(draw&1u)attack=0x16;
   }
   if(!attack){
    if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
    attack=(draw&1u)?0x23:0x1a;
   }
   init->random=random;put(p+0x16d4,word(p+0x16d4)&~0x800u);put(p+0x16e0,300);
   enemy_decision(p,0,(uint8_t)attack,0);*chosen=1;return GH_ACTOR_MOTION_OK;
  }
  init->random=random;return GH_ACTOR_MOTION_OK;
 }
 const float timer=number(word(p+0x16e4));
 if(!isfinite(timer))return stop(s,0x2649e4,GH_ACTOR_MOTION_UNSUPPORTED);
 if(timer<=0&&distance<16){
  if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
  init->random=random;enemy_decision(p,0,!(draw%3u)&&height<=number(0x3dcccccdu)?0x4b:0x15,0);*chosen=1;
  return GH_ACTOR_MOTION_OK;
 }
 if(!word(p+0x16e0)&&timer<=0&&distance>49&&distance<225&&word(p+0x740))
  return stop(s,0x27dd00,GH_ACTOR_MOTION_UNSUPPORTED);
 init->random=random;return GH_ACTOR_MOTION_OK;
}

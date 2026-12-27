/* R206's genuine EM0C/EM1A placements own a left-hand366. The
 * original right-hand+6EC test remains empty in all recovered calls. */
static int r206_shield_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 const gh_enemy_entry*e=s->runtime.entry;const gh_enemy_timers*t=s->runtime.timers;
 if(!s->enemy||!e||!t||e->object.view.bytes!=p||e->object.view.size<0x1869||!e->b.work||e->b.work->room!=0x206||
  e->request.object_kind!=0x20c||e->request.dependency_kind!=0x21a||e->request.appearance||
  !gh_enemy_stage2_is_cem00_entry(&e->request,0x206)||word(p+0x564)!=0x21a||
  half(p+0x640)!=e->request.entry_number||p[0x1650]||p[0x17c3]||!positive_hp(p)||
  word(p+0x6ec)||word(p+0x6f0)||t->loose||t->room_weapon_handle||t->room_weapon_factory||
  t->room_weapon_stage||t->room_weapon_drop_stage||!registered_motion(&s->runtime)||!registered_own_motion_resource(s))return 0;
 const gh_enemy_weapon_init*held=gh_enemy_timers_held_weapon(t);gh_object_view resource;
 return gh_enemy_entry_model_requests_weapon(s->runtime.motion->b.model,0x366)&&
  gh_registered_equipment_owner(e,held,0x366)&&gh_registered_equipment_resource(held->weapon,&resource);
}
/* 433240->20FCE8 binds10A8/10AC;2109C8 consumes its one draw before
 * 210A48. 436740->218E00 binds10C0/10C4 for mode2, and219F2C returns
 * the moving/arrived call to the same chooser without another entry draw. */
static int registered_r206_entry_return(const gh_enemy202_move*s,const uint8_t*p)
{
  /* 210A48 invokes 2705D8 after the appearance-zero draw. The five
  * unarmed placements still own the entry clip from 4331E0 here. */
  if (s->pending_ai_pc == 0x20fbb8 && s->substate67_stage == 93 && word(p + 0x2f4) == 0x20100 &&
      !p[0x1650] && positive_hp(p) && r206_initial_owner(s, p) && !s->runtime.entry->request.appearance &&
      !word(p + 0x6f0) && !s->runtime.timers->loose && registered_motion_invocation(s, 0, 0, 0, 1, 1)) {
    const unsigned dependency = word(p + 0x564);
    return (dependency == 0x201 && bound_recovery_row(s, 0x98)) ||
           (dependency == 0x20c && bound_recovery_row(s, 0x1eac));
  }
  if (s->pending_ai_pc == 0x218c48 && word(p + 0x564) == 0x205 &&
      (s->substate67_stage == 102 || s->substate67_stage == 104))
    return word(p + 0x2f4) == 0x11300 && r206_landed_em05(s, p) &&
           registered_motion_invocation(s, 0, 10, 0, 1, 1) && bound_recovery_row(s, 0x1578);
  if (!r206_shield_owner(s, p))
    return 0;
  if (s->pending_ai_pc == 0x20fbb8)
    return s->substate67_stage == 93 && word(p + 0x2f4) == 0x20100 &&
           registered_motion_invocation(s, 0, 0, 0, 1, 1) && bound_recovery_row(s, 0x10a8);
  if (s->pending_ai_pc == 0x214298)
    return s->substate67_stage == 60 && (word(p + 0x2f4) == 0x10800 || word(p + 0x2f4) == 0x1010800) &&
           registered_motion_invocation(s, 0, 5, 0, 1, 1) &&
           (bound_recovery_row(s, 0x10cc) || bound_recovery_row(s, 0x10d4));
  return s->pending_ai_pc == 0x218c48 && (s->substate67_stage == 102 || s->substate67_stage == 104) &&
         word(p + 0x16c4) == 2 && word(p + 0x2f4) == 0x11300 &&
         registered_motion_invocation(s, 0, 10, 0, 1, 1) && bound_recovery_row(s, 0x10c0);
}
/* 211C08 can request a choice after selecting the next phase.
 * A transition to phase 2 still owns the idle pair. Phase 0 on a
 * completed turn still owns the turning pair, with the same blend. */
static int r206_initial_idle(const gh_enemy202_move *s, const uint8_t *p)
{
  if (s->pending_ai_pc != 0x211c08 || s->substate67_stage != 46 || half(p + 0x2f4) || p[0x2f7] ||
      !r206_initial_owner(s, p) || !positive_hp(p) || word(p + 0x6f0) || s->runtime.timers->loose ||
      !registered_motion_invocation(s, 0, 10, 0, 1, 1))
    return 0;
  const unsigned dep = word(p + 0x564);
  if (dep != 0x201 && dep != 0x20c)
    return 0;
  if (p[0x2f6] == 1 || p[0x2f6] == 2)
    return bound_recovery_row(s, dep == 0x201 ? 0x98 : 0x1eac);
  return (p[0x2f6] == 0 || p[0x2f6] == 3) && bound_recovery_row(s, dep == 0x201 ? 0xb0 : 0x1eb4);
}
/* 435D60 selects CC/D4 or 1ED0/1ED8. The random direction (variant 2)
 * is drawn once, so a resumed motion must identify the selected row. */
static int r206_initial_step(const gh_enemy202_move *s, const uint8_t *p)
{
  if (s->pending_ai_pc != 0x2147d0 || !r206_initial_owner(s, p) || !positive_hp(p) || word(p + 0x6f0) ||
      s->runtime.timers->loose)
    return 0;
  const unsigned dep = word(p + 0x564), variant = p[0x2f7];
  if (dep != 0x201 && dep != 0x20c)
    return 0;
  if (s->substate67_stage == 109 && half(p + 0x2f4) != 0x900) {
    const unsigned mode = half(p + 0x2f4);
    if (p[0x2f6] || variant || (mode && mode != 0x800 && mode != 0x1300 && mode != 0x8900 && mode != 0x6c00))
      return 0;
    return registered_motion_invocation(s, 0, 10, 0, 1, 1) &&
           (bound_recovery_row(s, gh_enemy_sidestep_row(dep, 0, 0)) ||
            bound_recovery_row(s, gh_enemy_sidestep_row(dep, 1, 0)));
  }
  if (half(p + 0x2f4) != 0x900 || p[0x2f6] > 1 || variant > 2)
    return 0;
  if (!p[0x2f6])
    return !s->substate67_stage;
  if (s->substate67_stage == 106 && (variant == 2 || p[0x436] != 1))
    return 0;
  return registered_motion_invocation(s, 0, 10, 0, 1, 1) &&
         (bound_recovery_row(s, gh_enemy_sidestep_row(dep, variant == 1, 0)) ||
          (variant == 2 && bound_recovery_row(s, gh_enemy_sidestep_row(dep, 1, 0))));
}
/* Original213170: dep201 underflows to B0;4352E0[emNo-202]
 * selects 1EB4 for 20C and 10B0 for 21A and R400. Left-hand366 does not satisfy right-hand6EC. */
/* In R607 the approach MOT is always the creep pair plus 16 bytes
 * (4352E0 and 435500, indexed by runtime dependency minus 202). */
static unsigned em42_walk_row(const gh_enemy202_move *s, const uint8_t *p)
{
  /* EM79 shares the +16 stride, using 213208 and 213820. */
  if (s->enemy && s->runtime.entry == &s->enemy->entry && s->runtime.motion == &s->enemy->motion.motion &&
      s->runtime.entry->object.view.bytes == p && s->runtime.timers == &s->enemy->timers &&
      word(p + 0x564) == 0x279 && gh_r804_entry_binding(&s->runtime.motion->b) && !p[0x17c3] &&
      !word(p + 0x6ec) && !word(p + 0x6f0) && !s->runtime.timers->held && !s->runtime.timers->loose &&
      positive_hp(p) && registered_motion(&s->runtime) && registered_own_motion_resource(s))
    return 0x1fb8;
  const gh_enemy_entry *e = s->runtime.entry;
  if (!e || !e->b.work ||
      !((e->b.work->room == 0x703 && e->request.object_kind == 0x21f &&
         gh_enemy_entry_is_em1f_combatant(e)) ||
        (e->b.work->room == 0x607 && e->request.object_kind == 0x242) ||
        (e->b.work->room==0x702 && e->request.object_kind==0x21e &&
         gh_enemy_stage7_is_cem00_entry(&e->request,0x702)) ||
        ((e->b.work->room == 0x506 || (e->b.work->room == 0x603 || e->b.work->room == 0x301) || e->b.work->room == 0x803) &&
         gh_enemy_mixed_is_cem00_entry(&e->request, e->b.work->room))) ||
      !registered_stage6_owner(s, p) ||
      (s->enemy->timers.held &&
       !(e->b.work->room == 0x803 && word(p + 0x564) == 0x21c && r203_held_shield(s, p))))
    return 0;
  switch (word(p + 0x564)) {
  /* EM1F shares the original4352E0/435500 locomotion dispatch.
   * 213248 uses3420/3424;213860 uses3430/3434, exactly+16. */
  case 0x21f:return 0x3420;
  /* Actual4352E0/435500: R506213/217 use650/660,20E830/840. */
  /* Original4352E0 ->213310 usesD00,435500 ->2139D0 uses2154. */
  case 0x270:
  case 0x271:
  case 0x272:
  case 0x273:
  case 0x274:
    return 0xd00;
  case 0x244:
    return 0x35d4;
  case 0x21c:
    return 0x10b0;
  case 0x213:
  case 0x217:
    return 0x650;
  case 0x20d:
  case 0x20e:
    return 0x830;
  case 0x242:
  case 0x243:
    return 0x35d4;
  case 0x201:
  case 0x228:
    return 0xb0;
  case 0x21a:
  case 0x22c:
    return 0x10b0;
  case 0x225:
  case 0x24d:
    return 0x3c90;
  case 0x224:
  case 0x206:
    return 0x1568;
  default:
    return 0;
  }
}
static unsigned registered_creep_row(const gh_enemy202_move *s, const uint8_t *p)
{
  if (registered_r303_em78_owner(&s->runtime) &&
      gh_enemy_r303_em78_wait_model(s->runtime.motion->b.model) && positive_hp(p) &&
      !s->runtime.timers->held && !s->runtime.timers->loose && !s->runtime.timers->room_weapon_handle &&
      !s->runtime.timers->room_weapon_factory && !s->runtime.timers->room_weapon_stage &&
      !word(p + 0x6ec) && !word(p + 0x6f0))
    return 0x1fb8;

  if(r300_street_owner(s,p)&&gh_r300_street_walk_resource(&s->runtime.motion->b))
    return gh_r300_street_walk_row(&s->runtime.motion->b,0x500);
  /* 4352E0[240/24A - 202] selects 213198 for both unarmed
   * stage-four MD0 dependencies. 2133D0 binds the B0/B4 pair. */
  if (s->runtime.entry && (word(p + 0x564) == 0x240 || word(p + 0x564) == 0x24a) &&
      stage4_md0_registered(s, p))
    return 0xb0;
  if(word(p+0x564)==0x279)return em42_walk_row(s,p);
  if (s->runtime.entry &&
      ((s->runtime.entry->b.work->room==0x702&&gh_enemy_stage7_is_cem00_entry(&s->runtime.entry->request,0x702)) ||
       (s->runtime.entry->b.work->room==0x703 &&
        gh_enemy_entry_is_em1f_combatant(s->runtime.entry)) ||
       s->runtime.entry->request.object_kind == 0x242 ||
       ((s->runtime.entry->b.work->room == 0x506 || (s->runtime.entry->b.work->room == 0x603 || s->runtime.entry->b.work->room == 0x301) ||
         s->runtime.entry->b.work->room == 0x803) &&
        gh_enemy_mixed_is_cem00_entry(&s->runtime.entry->request, s->runtime.entry->b.work->room))))
    return em42_walk_row(s, p);
  if (r206_shield_owner(s, p) || registered_r400_wake_owner(s,p))
    return 0x10b0;
  if (!r206_initial_owner(s, p) || !positive_hp(p) || word(p + 0x6f0) || s->runtime.timers->loose)
    return 0;
  return word(p + 0x564) == 0x201 ? 0xb0 : word(p + 0x564) == 0x20c ? 0x1eb4 : 0;
}
static int registered_creep_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  const unsigned row = registered_creep_row(s, p);
  if (!row || s->pending_ai_pc != 0x2130c8)
    return 0;
  const unsigned stage = s->substate67_stage;
  const int tail = stage >= 5 && stage <= 38;
  if (!tail && (half(p + 0x2f4) != 0x500 || p[0x2f6] > 1 || p[0x2f7]))
    return 0;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (c->active && !c->complete)
    return stage == 180 && gh_actor_motion_matches_pending_enemy_call(
                               s->runtime.entry, c, s->runtime.motion, row, row + 4, 0, 10, 2u*p[0x17c3], 1);
  if (!tail && !p[0x2f6] && !stage)
    return 1;
  return registered_motion_invocation(s, 0, 10, 2u*p[0x17c3], 1, 1) && bound_recovery_row(s, row);
}
/* Both original post-sample selectors consume the SAME issued walk C1.
 * Validate its authored interval mask rather than requiring clip end. */
static int registered_creep_sample(const gh_enemy202_move *s, const uint8_t *p, unsigned stage)
{
  if (s->substate67_stage != stage || !registered_creep_owner(s, p) || p[0x2f6] != 1)
    return 0;
  uint16_t count = 0, mask = 0;
  const uint8_t *track = gh_twin_sample_intervals(s->runtime.motion, p, 1, &count, &mask);
  return track && completed_interval_sample(s->runtime.motion, p, count);
}
static int registered_creep_return(const gh_enemy202_move *s, const uint8_t *p)
{
  return registered_creep_sample(s, p, 190);
}
static int registered_creep_attack(const gh_enemy202_move *s, const uint8_t *p)
{
  return registered_creep_sample(s, p, 188);
}

/* 435500 selects C0 or 1EC4 for the two unarmed dependencies in
 * R206. The near choice at 213C74 can update the state before the
 * attack query at stage 79. The issued clip stays live for both. */
static int r206_initial_approach(const gh_enemy202_move *s, const uint8_t *p)
{
  if (s->pending_ai_pc != 0x213710)
    return 0;
  const unsigned dep = word(p + 0x564), stage = s->substate67_stage;
  const unsigned em42 = em42_walk_row(s, p);
  const int r300 = r300_street_owner(s, p) && gh_r300_street_walk_resource(&s->runtime.motion->b);
  const unsigned r600_row = gh_r600_initial_approach_row(&s->runtime.motion->b);
  if (r600_row) {
    const gh_enemy_actor *a = s->enemy;
    const gh_enemy_weapon_init *shield = gh_enemy_timers_held_weapon(s->runtime.timers);
    if (!a || s->runtime.entry != &a->entry || s->runtime.motion != &a->motion.motion ||
        s->runtime.timers != &a->timers || a->entry.object.view.bytes != p ||
        !registered_stage6_owner(s, p) || !registered_own_motion_resource(s) || !positive_hp(p) ||
        p[0x2f7] || word(p + 0x6ec) || a->timers.loose || a->timers.room_weapon_handle ||
        a->timers.room_weapon_factory)
      return 0;
    /* The independent left366 is not the right-hand6EC override. */
    if (shield) {
      if (!shield->weapon || shield->weapon->kind != 0x366 ||
          shield != gh_enemy_timers_held_weapon_runtime_at(&a->timers, shield->weapon->handle) ||
          shield->parent != &a->entry.object.view || shield->parent_model != s->runtime.motion->b.model ||
          shield->attach_stage != 5 || shield->weapon->bindings.work != s->runtime.motion->b.work ||
          shield->weapon->bindings.pools != a->entry.b.pools ||
          !gh_enemy_entry_model_requests_weapon(s->runtime.motion->b.model, 0x366))
        return 0;
    } else if (a->timers.held || word(p + 0x6f0))
      return 0;
  } else if (r300) {
    if (p[0x17c3] || p[0x2f7])
      return 0;
  } else if (em42) {
    if (p[0x17c3]&&!(s->runtime.entry->b.work->room==0x803&&
        gh_enemy_mixed_is_cem00_entry(&s->runtime.entry->request,0x803)))
      return 0;
  } else if ((dep == 0x20c || dep == 0x24f) && s->runtime.entry->b.work->room == 0x805) {
    if (!gh_r805_em4f_attack_binding(&s->runtime.motion->b) || !registered_stage6_owner(s, p) ||
        !positive_hp(p) || p[0x2f7] || s->runtime.timers->held || s->runtime.timers->loose ||
        word(p + 0x6ec) || word(p + 0x6f0))
      return 0;
  } else if (dep == 0x21a) {
    if (!r206_shield_owner(s,p)) return 0;
  } else if ((dep != 0x201 && dep != 0x20c) || !r206_initial_owner(s, p) || !positive_hp(p) ||
             word(p + 0x6f0) || s->runtime.timers->loose)
    return 0;
  const unsigned row = r600_row ? r600_row : r300           ? gh_r300_street_walk_row(&s->runtime.motion->b, 0x600)
                       : em42         ? (dep >= 0x270 && dep <= 0x274 ? 0x2154 : em42 + 16)
                       : dep == 0x201 ? 0xc0
                       : dep == 0x21a ? 0x10c0
                                      : 0x1ec4;
  const gh_actor_motion_call *call = &s->substate67_motion;
  if (call->active && !call->complete)
    return stage == 72 && word(p + 0x2f4) == 0x600 &&
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, call, s->runtime.motion, row,
                                                      row + 4, 0, 10, 2u*p[0x17c3], 1);
  if (!stage && word(p + 0x2f4) == 0x600)
    return 1;
  if (!registered_motion_invocation(s, 0, 10, 2u*p[0x17c3], 1, 1) || !bound_recovery_row(s, row))
    return 0;
  if (stage >= 5 && stage <= 38)
    return 1;
  if (stage == 79 || stage == 80 || stage == 81) {
    if (!p[0x2f6] && (!half(p + 0x2f4) || half(p + 0x2f4) == 0x800 || half(p + 0x2f4) == 0x1300 ||
                      half(p + 0x2f4) == 0x8900 || half(p + 0x2f4) == 0x6c00))
      return 1;
  }
  return word(p + 0x2f4) == 0x10600 || (stage == 73 && word(p + 0x2f4) == 0x600);
}
static int r206_approach_sample(const gh_enemy202_move *s, const uint8_t *p)
{
  if ((s->substate67_stage != 78 && s->substate67_stage != 79) || !r206_initial_approach(s, p))
    return 0;
  uint16_t count = 0, mask = 0;
  return gh_twin_sample_intervals(s->runtime.motion, p, 1, &count, &mask) &&
         completed_interval_sample(s->runtime.motion, p, count);
}

static int registered_r206_walk_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 if(!r206_shield_owner(s,p)||word(p+0x16c4)!=2)return 0;
 if(s->substate67_stage>=95||p[0x2f6]==1)return
  registered_motion_invocation(s,0,10,0,1,1)&&bound_recovery_row(s,0x10c0);
 return word(p+0x2f4)==0x1300;
}
/* 21A can enter the turn from the approach walk or from idle. */
static int registered_r206_turn_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 if(!r206_shield_owner(s,p)||word(p+0x16c4)!=2)return 0;
 if(s->substate67_stage>=55||p[0x2f6]==1)return
  registered_motion_invocation(s,0,5,0,1,1)&&(bound_recovery_row(s,0x10cc)||bound_recovery_row(s,0x10d4));
 return registered_motion_invocation(s,0,10,0,1,1)&&
   ((word(p+0x2f4)==0x1000800&&bound_recovery_row(s,0x10c0))||
    (word(p+0x2f4)==0x800&&bound_recovery_row(s,0x10a8)));
}

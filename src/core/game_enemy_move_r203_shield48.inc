/* 233E50/233E84: EM1C chooses1/2 nearby, then optionally3 beyond3m.
 * Every MT read and C1 release is committed before a retry can repeat it. */
static int r302_shield48_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->enemy && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == &s->enemy->timers &&
         s->runtime.entry->object.view.bytes == p && gh_r302_shield48_resource(&s->runtime.motion->b) &&
         r302_reinforcement_jump_equipment(s, p) && registered_motion(&s->runtime) &&
         registered_own_motion_resource(s) && !invalid_registered_motion_witness(s) && positive_hp(p);
}
static int r203_shield48_return(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s->runtime.motion;
  return s->pending_ai_pc == 0x233dd8 && s->substate67_stage == 218 && word(p + 0x2f4) == 0x00014800u &&
         (r203_held_shield(s, p)||r302_shield48_owner(s,p)) && gh_r203_shield48_pair(m) && m->motion.frames &&
         card_attack_ended(m, p, m->motion.frames, 0x10);
}
static int r203_shield48_give(const gh_enemy202_move *s, const uint8_t *p, size_t params, unsigned profile)
{
  const unsigned row = gh_r203_shield48_pair(s->runtime.motion);
  return s->pending_ai_pc == 0x233dd8 && s->substate67_stage == 219 && word(p + 0x2f4) == 0x00014800u &&
         (r203_held_shield(s, p)||r302_shield48_owner(s,p)) &&
         ((row==0x1170&&r302_shield48_owner(s,p)&&profile==0x14&&word(p+params+4)==30&&word(p+params+8)==0x3e)||
          (row == 0x11a8 && profile == 0x14 && word(p + params + 4) == 20 &&
           word(p + params + 8) == 0x3e) ||
          ((row == 0x1188 || row == 0x1194) && profile == 0x15 && word(p + params + 4) == 30 &&
           word(p + params + 8) == 0x45)) &&
         !word(p + params + 12) && half(p + params + 16) == 0xf5;
}
static gh_actor_motion_status advance_r203_shield48_00233dd8(gh_enemy202_move *s, uint8_t *p)
{
  enum { SELECT = 210, BIND, WEAPON, TIMER, TURN, SAMPLE, ROTATE, TRANSLATE, EXIT, GIVE, FOLLOW };
  gh_enemy_actor *e = s->enemy;
  gh_actor_motion *m = s->runtime.motion;
  uint32_t pc = 0;
  const int r302=r302_shield48_owner(s,p);
  if ((!r203_held_shield(s, p)&&!r302) || !positive_hp(p) || p[0x2f7] || p[0x17c3] > 1 ||
      !registered_motion(&s->runtime) || invalid_registered_motion_witness(s) ||
      !registered_own_motion_resource(s) ||
      (half(p + 0x2f4) != 0x4800 && s->substate67_stage < ROTATE &&
       !(s->substate67_stage >= 5 && s->substate67_stage <= 38 && gh_r203_shield48_pair(m))))
    return stop(s, 0x233dd8, GH_ACTOR_MOTION_UNSUPPORTED);
  if (!s->substate67_stage) {
    if (p[0x2f6] > 1)
      return stop(s, 0x233dd8, GH_ACTOR_MOTION_UNSUPPORTED);
    p[0x186a] = 2;
    put(p + 0x16d4, word(p + 0x16d4) | 0x400u);
    const gh_actor_motion_status z = enemy_attack_record_contact_00262a10(s, p);
    if (z)
      return z;
    if (p[0x2f6]) {
      if (!gh_r203_shield48_pair(m))
        return stop(s, 0x233dd8, GH_ACTOR_MOTION_UNSUPPORTED);
      s->substate67_stage = TURN;
    } else {
      s->substate67_stage = SELECT;
      p[0x1864] = 0;
      put(p + 0x5f4, 0);
    }
  }
  if (s->substate67_stage == SELECT) {
    const float d = number(word(p + 0x618));
    if (!isfinite(d))
      return stop(s, 0x233e64, GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t draw;
    if (gh_game_mt_next_0030f348(&e->entry.b.init->random, &draw))
      return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
    unsigned choice = r302?(draw&1u):((draw&1u)?1u:2u);
    if (!r302 && d > 9.0f) {
      if (gh_game_mt_next_0030f348(&e->entry.b.init->random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      if (draw & 1u)
        choice = 3;
    }
    s->substate67_phase = (uint8_t)choice;
    s->reaction_resource_offset = choice==0?0x1170:choice==1?0x1188:choice==2?0x11a8:0x1194;
    stamp19_attack_parameters(p,choice==2?20:30,(choice==0||choice==2)?0x14:0x15,
                              (choice==0||choice==2)?0x3e:0x45);
    put(p + 0x187c, 0);
    put(p + 0x1890, 0);
    put_half(p + 0x1880, 0xf5);
    put_half(p + 0x1894, 0xf5);
    s->substate67_stage = BIND;
  }
  if (s->substate67_stage == BIND) {
    const unsigned heat = heat_category(s);
    if (!heat)
      return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
    const size_t row = s->reaction_resource_offset;
    gh_actor_motion_call *c = &s->substate67_motion;
    if (!c->active) {
      const gh_actor_motion_status z = gh_actor_motion_call_open_parameters_002a8578(
          c, m, &m->b, word(m->b.resource + row), word(m->b.resource + row + (heat == 5 ? 8 : 4)), 0, 10,
          2u * p[0x17c3], 1);
      if (z)
        return stop(s, c->frontier ? c->frontier : 0x2a8578, z);
    }
    const gh_actor_motion_status z = gh_actor_motion_call_step_002a8578(c);
    if (z)
      return stop(s, c->frontier ? c->frontier : 0x2a8578, z);
    s->substate67_stage = WEAPON;
  }
  if (s->substate67_stage == WEAPON) {
    const unsigned heat = heat_category(s);
    const gh_enemy_weapon_init *left = gh_enemy_timers_held_weapon(&e->timers);
    if (!heat || !left || !left->weapon)
      return stop(s, 0x1d0528, GH_ACTOR_MOTION_UNSUPPORTED);
    const unsigned phase = s->substate67_phase==0?2:s->substate67_phase==1?6:s->substate67_phase==2?14:12;
    put(left->weapon->object.view.bytes + 0x2f4, 0x600u | (phase << 16) | (heat == 5 ? 0x01000000u : 0));
    s->substate67_stage = TIMER;
  }
  if (s->substate67_stage == TIMER) {
    const unsigned heat = heat_category(s);
    if (!heat)
      return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
    const unsigned base = (s->substate67_phase==0||s->substate67_phase==2)?40:25;
    unsigned count = base;
    if (heat != 5) {
      fenv_t env;
      if (!set_round(&env, FE_TOWARDZERO))
        return stop(s, 0x234210, GH_ACTOR_MOTION_CALLEE);
      count = (unsigned)mul((float)base, heat == 1   ? number(0x3f400000)
                                         : heat == 2 ? number(0x3f4ccccd)
                                                     : number(0x3f666666));
      if (fesetenv(&env))
        return stop(s, 0x234210, GH_ACTOR_MOTION_CALLEE);
    }
    put(p + 0x5f0, count);
    put(p + 0x5fc, 0);
    p[0x2f6] = 1;
    s->substate67_stage = TURN;
  }
  if (s->substate67_stage == TURN) {
    const uint32_t count = word(p + 0x5f0);
    if (count) {
      float from[3], to[3];
      if (!position(&e->entry.object.view, from) || !position(s->player, to))
        return stop(s, 0x2db6b0, GH_ACTOR_MOTION_UNSUPPORTED);
      const gh_actor_motion_status z = turn_pi16_002a7498(s, p, from, to);
      if (z)
        return z;
      put(p + 0x5f0, count - 1);
    }
    s->substate67_stage = SAMPLE;
  }
  if (s->substate67_stage == SAMPLE) {
    int ended = 0;
    if (!e->b.canonical_rate)
      return stop(s, 0x157c18, GH_ACTOR_MOTION_ARGUMENT);
    const gh_actor_motion_status z =
        gh_actor_motion_step_00157c18(m, *e->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (z)
      return stop(s, pc ? pc : 0x157c18, z);
    s->state71_exit = (uint8_t)ended;
    s->substate67_stage = ROTATE;
  }
  if (s->substate67_stage == ROTATE) {
    if (gh_player_root_rotation_0014f9f0(&e->entry.object.view, e->entry.b.work,
                                         GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = TRANSLATE;
  }
  if (s->substate67_stage == TRANSLATE) {
    if (gh_player_root_translation_0014f928(&e->entry.object.view, e->entry.b.work,
                                            GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = s->state71_exit ? EXIT : GIVE;
  }
  if (s->substate67_stage == EXIT) {
    const gh_actor_motion_status z = choose_after_substate_002705d8(s, p);
    if (z)
      return z;
    s->substate67_stage = 5;
  }
  if (s->substate67_stage == GIVE) {
    const gh_actor_motion_status z = gh_enemy_attack_area_00260b30(s);
    if (z)
      return z;
    s->substate67_stage = FOLLOW;
  }
  if (s->substate67_stage == FOLLOW) {
    const gh_actor_motion_status z = finish_attack_followup(s, p, 1);
    if (z)
      return z;
  }
  return advance_state0_tail(s, p);
}

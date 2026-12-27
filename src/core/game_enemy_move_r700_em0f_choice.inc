/* Actual211FBC calls262AA8 after the retained native sidestep/home
 * continuation. Do not route EM0F through EM0B's 265380 decisions. */
/* Native shared callers retain their own complete C1 after their chooser
 * can publish idle. Each route below is an original262AA8 call site. */
/* The R201 REL1248 solo EM08/MD3 units retain their actual C1.
 * 444330[20F-208] selects263584, the same original leaf already
 * recovered below for the registered R70020F family. */
static int r201_solo_attack_source(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || !s->runtime.motion || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !gh_r201_solo_resource(&s->runtime.motion->b) ||
      !registered_motion(&s->runtime) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) || !registered_stage6_owner_mirror(s, p, p[0x17c3]) ||
      !positive_hp(p) || p[0x17c3] > 1 || word(p + 0x6e4) || word(p + 0x6e8) || word(p + 0x6ec) ||
      word(p + 0x6f0) || word(p + 0x708) || s->enemy->timers.held || s->enemy->timers.loose ||
      s->enemy->timers.room_weapon_handle || s->enemy->timers.room_weapon_factory ||
      s->enemy->timers.room_weapon_stage || s->runtime.motion->step_stage ||
      s->runtime.motion->sequence_stage || s->runtime.motion->sequence_pending)
    return 0;
  if (s->pending_ai_pc == 0x2130c8 && s->substate67_stage == 188)
    return r201_solo_creep_owner(s, p);
  if(stage_turn_choice(s,p)&&gh_r201_solo_turn_pair(s->runtime.motion)&&
     completed_interval_sample(s->runtime.motion,p,0))return 1;
  if (s->pending_ai_pc != 0x211c08 || s->substate67_stage != 46 || word(p + 0x2f4) || p[0x2f6] > 3 ||
      p[0x2f7] || !completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) ||
      !completed_interval_sample(s->runtime.motion, p, 0))
    return 0;
  /* 212634 may have reset phase0 after either issued turn. */
  return ((!p[0x2f6] || p[0x2f6] == 1) && bound_recovery_row(s, 0xcf8)) ||
         ((!p[0x2f6] || p[0x2f6] >= 2) && (bound_recovery_row(s, 0xd18) || bound_recovery_row(s, 0xd20)));
}

static int r700_wave_attack_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if(r201_solo_attack_source(s,p))return 1;
  if (!s || !s->enemy || !s->runtime.motion || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      !gh_r700_wave_walk_binding(&s->runtime.motion->b) || !positive_hp(p) || p[0x17c3] > 1 ||
      !registered_stage6_owner_mirror(s, p, p[0x17c3]) || s->enemy->timers.held || s->enemy->timers.loose ||
      s->runtime.motion->step_stage || s->runtime.motion->sequence_stage ||
      s->runtime.motion->sequence_pending)
    return 0;
  const uint32_t state = word(p + 0x2f4);
  const unsigned stage = s->substate67_stage;
  const int idle = !state;
  switch (s->pending_ai_pc) {
  case 0x211c08: /*21262C, after the native home continuation. */
    return stage==46&&r700_wave_idle_call(s,p);
  case 0x2147d0: /*214D10/214D84, active or just chosen idle. */
    return (stage == 106 || stage == 109) &&
           (idle || (half(p + 0x2f4) == 0x900 && p[0x2f6] == 1 && p[0x2f7] <= 1)) &&
           completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
           (bound_recovery_row(s, 0xd18) || bound_recovery_row(s, 0xd20));
  case 0x214298: /*2146F0/2147AC: original turn's finished/turning arms. */
    return (stage == 52 || stage == 56 || stage == 59 || stage == 61) &&
           (idle || (half(p + 0x2f4) == 0x800 && p[0x2f6] == 1 && p[0x2f7] <= 1)) && !p[0x17c3] &&
           completed_registered_motion_call(s, 0, 5, 0) &&
           (bound_recovery_row(s, 0xd28) || bound_recovery_row(s, 0xd40) || bound_recovery_row(s, 0xd48) ||
            bound_recovery_row(s, 0xd50));
  case 0x213710: /*213E58, original D10 approach near bands. */
    return stage == 79 && (idle || (half(p + 0x2f4) == 0x600 && p[0x2f6] == 1 && !p[0x2f7])) &&
           completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) && bound_recovery_row(s, 0xd10);
  case 0x213ea8: /*214274, original D08 chase after its return chooser. */
    return stage == 209 && (idle || (half(p + 0x2f4) == 0x700 && p[0x2f6] == 1 && p[0x2f7] <= 1)) &&
           completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) && bound_recovery_row(s, 0xd08);
  default:
    return 0;
  }
}
static gh_actor_motion_status r700_wave_attack_choice(gh_enemy202_move *s, uint8_t *p, float distance,
                                                      float angle, unsigned heat, int *chosen)
{
  if (!r700_wave_attack_owner(s, p) || heat < 1 || heat > 5)
    return stop(s, 0x263584, GH_ACTOR_MOTION_UNSUPPORTED);
  static const uint32_t limits[] = {0, 0x3f860a92, 0x3fc90fdb, 0x4016cbe4, 0x4016cbe4, 0x40490fdb};
  if (angle > number(limits[heat])) {
    if (!s->enemy->entry.b.work->language && heat < 3)
      return GH_ACTOR_MOTION_OK;
    fenv_t env;
    if (!set_round(&env, FE_TOWARDZERO))
      return stop(s, 0x26363c, GH_ACTOR_MOTION_UNSUPPORTED);
    const float next = sub(number(word(p + 0x171c)), number(word(p + 0x5a8)));
    if (fesetenv(&env) || !isfinite(next))
      return stop(s, 0x263644, GH_ACTOR_MOTION_UNSUPPORTED);
    put(p + 0x171c, bits(next));
    if (next > 0)
      return GH_ACTOR_MOTION_OK;
  } else
    put(p + 0x171c, heat < 3 ? 0x44160000u : 0x43960000u);
  gh_game_mt random = s->enemy->entry.b.init->random;
  uint32_t draw;
  unsigned action, variant = 0;
  /* Both 20F and 226 reach 263584, and use the same unarmed
   * angle timer. 444770[226-200] selects 265BE4 after that gate. */
  if (word(p + 0x564) == 0x226) {
    if (distance < 16.0f) {
      if (gh_game_mt_next_0030f348(&random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      s->enemy->entry.b.init->random = random;
      /* 265C10 even: 262CCC returns 1 without issuing a new action. */
      if (draw & 1u)
        enemy_decision(p, 0, 0x15, 0);
      *chosen = 1;
      return GH_ACTOR_MOTION_OK;
    }
    /* 2663A8 -> 444BD0[226-205] -> 26711C. */
    if (word(p + 0x16e0) || angle >= number(0x3f060a92u) || distance <= 16.0f || distance >= 64.0f)
      return GH_ACTOR_MOTION_OK;
    if (gh_game_mt_next_0030f348(&random, &draw))
      return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
    if (draw % 3u && !(word(p + 0x16d4) & 0x800u)) {
      s->enemy->entry.b.init->random = random;
      put(p + 0x16e0, 30);
      *chosen = 1;
      return GH_ACTOR_MOTION_OK;
    }
    put(p + 0x16d4, word(p + 0x16d4) & ~0x800u);
    return commit_attack_0026ee40(s, p, random, heat, 0x32, 100, 30, chosen);
  }
  if (distance < 20.25f) {
    if (number(word(p + 0x1714)) > 0)
      draw = 1;
    else if (gh_game_mt_next_0030f348(&random, &draw))
      return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
    if (draw & 1u) {
      if (distance > 6.25f) {
        float a[3], b[3];
        if (!position(&s->enemy->entry.object.view, a) || !position(s->player, b))
          return stop(s, 0x270d00, GH_ACTOR_MOTION_UNSUPPORTED);
        if (fabsf(sub(a[1], b[1])) > number(0x3dcccccdu))
          goto far_choice;
        if (gh_game_mt_next_0030f348(&random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        action = (draw & 1u) ? 0x4b : 0x63;
      } else {
        if (gh_game_mt_next_0030f348(&random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        action = (draw & 1u) ? 0x15 : 0xa;
        variant = action == 0xa;
      }
    } else {
      if (gh_game_mt_next_0030f348(&random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      action = (draw & 1u) ? 0xa : 0x34;
      variant = action == 0xa;
    }
    s->enemy->entry.b.init->random = random;
    enemy_decision(p, 0, (uint8_t)action, (uint8_t)variant);
    *chosen = 1;
    return GH_ACTOR_MOTION_OK;
  }
far_choice:
  /*444BD0[20F] ->266FFC. Preserve both draws and the forced800 bit. */
  if (word(p + 0x16e0) || angle >= number(0x3f060a92) || number(word(p + 0x1714)) > 0 || distance <= 16 ||
      distance >= 36) {
    s->enemy->entry.b.init->random = random;
    return GH_ACTOR_MOTION_OK;
  }
  if ((int16_t)half(p + 0x54a) < (int16_t)half(p + 0x548) / 2) {
    s->enemy->entry.b.init->random = random;
    enemy_decision(p, 0, 0x36, 0);
    *chosen = 1;
    return GH_ACTOR_MOTION_OK;
  }
  if (gh_game_mt_next_0030f348(&random, &draw))
    return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
  if ((draw & 1u) && !(word(p + 0x16d4) & 0x800u)) {
    s->enemy->entry.b.init->random = random;
    put(p + 0x16e0, 30);
    *chosen = 1;
    return GH_ACTOR_MOTION_OK;
  }
  put(p + 0x16d4, word(p + 0x16d4) & ~0x800u);
  if (gh_game_mt_next_0030f348(&random, &draw))
    return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
  action = (draw & 1u) || distance > 64 ? 0x34 : 0x63;
  return commit_attack_0026ee40(s, p, random, heat, action, 100, 30, chosen);
}

/* Original2873B8 switch walk. Phase16..21 rejoins the same
 * authored route only after the mode4 target has really cleared. */
enum {
  R408_SW_BIND = 232,
  R408_SW_CUE,
  R408_SW_RANDOM,
  R408_SW_ROUTE,
  R408_SW_TURN,R408_SW_STEP,R408_SW_WORLD,R408_SW_QUERY,R408_SW_TIMER,
 R408_SW_ESCAPE_QUERY,R408_SW_PERIODIC_RANDOM,R408_SW_PERIODIC_CUE };
static gh_actor_motion_status heavy_r408_switch_002873b8(gh_enemy_other_move *s,
                                                         gh_enemy2a2_virtual_init *actor)
{
  gh_enemy2a2_init *a = &actor->prefix;
  uint8_t *p = a->root->bytes;
  uint32_t pc = 0;
  if (!gh_enemy2a2_is_r408_entry(&a->request, a->bindings.work->room) || a->root->size < GH_EM2A2_BYTES ||
      a->root->original_vtable214 != 0x448ca0 || word(p + 0x214) != 0x448ca0 ||
      word(p + 0x4ac) != 0x448a00 || half(p + 0x640) != a->request.entry_number ||
      word(p + 0x564) != 0x2a7 || p[0x1560] != 8 ||
      !gh_enemy_entry_model_is_registered_heavy(&a->model.model) || a->motion.b.model != &a->model.model ||
      a->motion.b.resource != a->resource.bytes || a->motion.b.resource_bytes != a->resource.file_extent ||
      a->motion.b.borrowed_resource_owner || a->motion.b.borrowed_resource_entry ||
      a->motion.b.borrowed_resource_handle ||
      gh_game_objects_validate_source(a->resource.source.owner, &a->resource.source, a->resource.bytes,
                                      a->resource.file_extent))
    return stop(s, 0x2873b8, GH_ACTOR_MOTION_UNSUPPORTED);
  if (s->stage == 5) {
    if (p[0x2f4] || p[0x2f5] != 7 || p[0x2f7])
      return stop(s, 0x2873b8, GH_ACTOR_MOTION_UNSUPPORTED);
    if (gh_collision_solid_set_enabled_001351d8(actor->pose.bindings.solids, a->root, 0, &pc))
      return stop(s, pc ? pc : 0x1351d8, GH_ACTOR_MOTION_UNSUPPORTED);
    float current[3];
    if (!point(a->root, current))
      return stop(s, 0x2873f4, GH_ACTOR_MOTION_BOUNDS);
    memcpy(p + 0x1590, current, 12);
    p[0x1604] = 0;
    switch (p[0x2f6]) {
    case 0:case 2:case 4:case 6:case 16:case 18:case 20:s->stage=R408_SW_BIND;break;
    case 1:case 7:case 17:case 19:case 21:s->stage=R408_SW_STEP;break;
    case 3:
      s->stage = R408_SW_ROUTE;
      break;
    case 5:
      s->stage = R408_SW_TURN;
      break;
    default: {
      static const uint32_t original[] = {0x287844, 0x287960, 0x287a44, 0x287ab8, 0x287b04,
                                          0x287b3c, 0x287b5c, 0x287b94, 0x287bec, 0x287c24,
                                          0x287c70, 0x287cb0, 0x287dd4, 0x287e0c};
      return stop(s, p[0x2f6] >= 8 && p[0x2f6] <= 21 ? original[p[0x2f6] - 8] : 0x287e30,
                  GH_ACTOR_MOTION_UNSUPPORTED);
    }
    }
  }
  if (s->stage == R408_SW_BIND) {
    const unsigned phase = p[0x2f6];
    if (!s->motion.active) {
      unsigned row=phase==0||phase==6?0x140:phase==4?0x138:
       phase==16?0x48:phase==18?0x28:phase==20?0x30:0;
      /*2874F0/287568: dependency2A7 always selects38, even at
    * full HP. Only the ordinary classes consume the 1-bit draw here. */
      if (phase == 2)
        row = 0x38;
      if (!row || !a->resource.file_extent_known || a->resource.file_extent > a->resource.size ||
          a->resource.file_extent < row + 8)
        return stop(s, 0x2873b8, GH_ACTOR_MOTION_BOUNDS);
      gh_actor_motion_bindings b = a->motion.b;
      b.effect = s->effect;
      b.context = s->effect_context;
      b.sound = s->sound;
      b.sound_context = s->sound_context;
      gh_actor_motion_status z = gh_actor_motion_call_open_parameters_002a8578(
          &s->motion, &a->motion, &b, word(a->resource.bytes + row), word(a->resource.bytes + row + 4), 0,phase==4?3:10,0,phase>=16?1:0);
      if (z)
        return stop(s, s->motion.frontier ? s->motion.frontier : 0x2a8578, z);
    }
    gh_actor_motion_status z = gh_actor_motion_call_step_002a8578(&s->motion);
    if (z)
      return stop(s, s->motion.frontier ? s->motion.frontier : 0x2a8578, z);
    if (phase == 2) {
      s->sound_request =
          (gh_motion_sound_request){.model = &a->model.model, .actor = a->root, .bank = 1, .program = 0x5a};
      s->stage = R408_SW_CUE;
    } else{++p[0x2f6];if(phase==6)put_float(p+0x600,90.0f);
   if(phase==18)put_half(p+0x568,15);
   s->stage=phase==4?R408_SW_TURN:R408_SW_STEP;}
  }
  if (s->stage == R408_SW_CUE) {
    uint32_t handle;
    if (!s->sound)
      return stop(s, 0x2cba48, GH_ACTOR_MOTION_UNSUPPORTED);
    gh_actor_motion_status z = s->sound(s->sound_context, &s->sound_request, &handle, &pc);
    if (z)
      return stop(s, pc ? pc : 0x2cba48, z);
    s->stage = R408_SW_RANDOM;
  }
  if (s->stage == R408_SW_RANDOM) {
    uint32_t draw;
    fenv_t env;
    if (!a->bindings.random || !begin(&env))
      return stop(s, 0x31d000, GH_ACTOR_MOTION_UNSUPPORTED);
    if (gh_game_mt_next_0030f348(a->bindings.random, &draw)) {
      (void)fesetenv(&env);
      return stop(s, 0x31d000, GH_ACTOR_MOTION_ARGUMENT);
    }
    const uint32_t bits = gh_frame_unit_bits_0030f518_word(draw);
    const float timer = add(mul(scalar(&bits), 90.0f), 90.0f);
    if (fesetenv(&env))
      return stop(s, 0x31d000, GH_ACTOR_MOTION_CALLEE);
    put_float(p + 0x15bc, timer);
    ++p[0x2f6];
    s->stage = R408_SW_ROUTE;
  }
  if (s->stage == R408_SW_ROUTE) {
    float origin[3], target[3];
    if (!point(a->root, origin))
      return stop(s, 0x2a74e0, GH_ACTOR_MOTION_BOUNDS);
    memcpy(target, p + 0x15a0, 12);
    gh_actor_motion_status z = gh_enemy_route_clear_002a74e0(
        &s->route, p, origin, target, s->navigation, actor->pose.bindings.actors, actor->pose.bindings.init,
        a->bindings.work->room);
    if (z)
      return stop(s, s->route.frontier, z);
    gh_enemy_route_waypoint_002a7ca0(p, p + 0x1570);
    s->stage = R408_SW_TURN;
  }
  if (s->stage == R408_SW_TURN) {
    float origin[3], target[3], delta;
    const gh_player_target_bindings *b = s->target_bindings;
    fenv_t env;
    if (p[0x2f6] == 5) {
      put(p + 0x5c0, 0xc118ed91u);
      put(p + 0x5c4, 0x3f800000u);
      put(p + 0x5c8, 0x41c9d2f2u);
      memcpy(target, p + 0x5c0, 12);
    } else
      memcpy(target, p + 0x1570, 12);
    if (!b || !point(a->root, origin) || !begin(&env))
      return stop(s, 0x2a7498, GH_ACTOR_MOTION_UNSUPPORTED);
    gh_player_target_status z = gh_player_target_angle_002da038(
        b->elf, b->elf_bytes, origin, target, scalar(p + 0x104), 0x1.921fb6p-4f, &delta, &pc);
    float yaw = z ? 0 : add(scalar(p + 0x104), delta);
    if (fesetenv(&env) || z || gh_id_angle_reference_001f7d48(yaw, &yaw))
      return stop(s, pc ? pc : 0x2a7498, GH_ACTOR_MOTION_UNSUPPORTED);
    put_float(p + 0x104, yaw);
    s->stage = R408_SW_STEP;
  }
  if (s->stage == R408_SW_STEP) {
    if (p[0x2f6] == 17) {
      put(p + 0x15b0, word(p + 0x15b0) | 1u);
      put_float(p + 0x54c, 3.0f);
    } else if (p[0x2f6] == 19)
      put_float(p + 0x54c, 3.0f);
    if (!actor->pose.bindings.rate)
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    int ended = 0;
    gh_actor_motion_status z = gh_actor_motion_step_00157c18(&a->motion, *actor->pose.bindings.rate,
                                                             a->bindings.policy, &ended, &pc);
    if (z)
      return stop(s, pc ? pc : 0x157c18, z);
    s->nearby = p[0x2f6];
    if (p[0x2f6] == 17 && ended)
      ++p[0x2f6];
    else if (p[0x2f6] == 21 && ended)
      p[0x2f6] = 2;
    if (p[0x2f6] == 5 && ended) {
      put(p + 0x15b0, word(p + 0x15b0) & ~0x80u);
      ++p[0x2f6];
    }
    s->stage = R408_SW_WORLD;
  }
  if (s->stage == R408_SW_WORLD) {
    gh_actor_motion_status z = heavy_root_motion_002da9b8(s, a);
    if (z)
      return z;
    if (s->nearby == 1) {
      if (word(p + 0x15b0) & 0x80u)
        ++p[0x2f6];
      s->stage = 12;
    } else if (s->nearby == 3)
      s->stage = R408_SW_QUERY;
    else if(s->nearby==7)s->stage=R408_SW_TIMER;
  else if(s->nearby==19)s->stage=R408_SW_ESCAPE_QUERY;
  else if(s->nearby==17)s->stage=scalar(p+0x15bc)<=0?R408_SW_PERIODIC_RANDOM:12;
    else
      s->stage = 12;
  }
  if (s->stage == R408_SW_QUERY) {
    /*287638..287694 performs arrival before the independent mode4 probe. */
    float origin[3];
    fenv_t env;
    if (!point(a->root, origin) || !begin(&env))
      return stop(s, 0x1f7eb0, GH_ACTOR_MOTION_UNSUPPORTED);
    const float dx = sub(scalar(p + 0x15a0), origin[0]), dz = sub(scalar(p + 0x15a8), origin[2]);
    const float distance = add(mul(dx, dx), mul(dz, dz));
    const float height = fabsf(sub(scalar(p + 0x1594), origin[1]));
    if (fesetenv(&env) || !isfinite(distance) || !isfinite(height))
      return stop(s, 0x287638, GH_ACTOR_MOTION_UNSUPPORTED);
    if (distance < 1.0f && height < 1.0f)
      p[0x2f6] = 4;
    const gh_player_target_bindings *bindings = s->target_bindings;
    gh_player_target selected = {0};
    if (!bindings || bindings->pools != a->bindings.pools)
      return stop(s, 0x291010, GH_ACTOR_MOTION_UNSUPPORTED);
    gh_player_target_status z =
        gh_enemy_switch_target_00291010(bindings, actor->pose.bindings.init, origin, scalar(p + 0x104),
                                        100.0f, 0x1.921fb6p+1f, &selected, &pc);
    if (z)
      return stop(s, pc ? pc : 0x291010,
                  z == GH_PLAYER_TARGET_UNSUPPORTED ? GH_ACTOR_MOTION_UNSUPPORTED : GH_ACTOR_MOTION_CALLEE);
    if (selected.view.bytes) {
      float target[3];
      if (!point(&selected.view, target))
        return stop(s, 0x2876e4, GH_ACTOR_MOTION_BOUNDS);
      if (target[0] <= 0)
        p[0x2f6] = 16;
    }
    s->stage = 12;
  }
  /*287CD4 uses this frame's post-root position, not the earlier
  * route origin; mode4 remains a distinct registered-world query. */
  if (s->stage == R408_SW_ESCAPE_QUERY) {
    const gh_player_target_bindings *bindings = s->target_bindings;
    float origin[3];
    gh_player_target selected = {0};
    if (!bindings || bindings->pools != a->bindings.pools || !point(a->root, origin))
      return stop(s, 0x291010, GH_ACTOR_MOTION_UNSUPPORTED);
    gh_player_target_status z =
        gh_enemy_switch_target_00291010(bindings, actor->pose.bindings.init, origin, scalar(p + 0x104),
                                        100.0f, 0x1.921fb6p+1f, &selected, &pc);
    if (z)
      return stop(s, pc ? pc : 0x291010,
                  z == GH_PLAYER_TARGET_UNSUPPORTED ? GH_ACTOR_MOTION_UNSUPPORTED : GH_ACTOR_MOTION_CALLEE);
    int blocked = 0;
    if (selected.view.bytes) {
      float target[3];
      if (!point(&selected.view, target))
        return stop(s, 0x287d20, GH_ACTOR_MOTION_BOUNDS);
      blocked = target[0] <= 0.0f;
    }
    if (blocked)
      put_half(p + 0x568, 15);
    else {
      const int16_t timer = (int16_t)(uint16_t)(half(p + 0x568) - 1u);
      put_half(p + 0x568, (uint16_t)timer);
      if (timer <= 0)
        ++p[0x2f6];
    }
    s->stage = scalar(p + 0x15bc) <= 0 ? R408_SW_PERIODIC_RANDOM : 12;
  }
  if (s->stage == R408_SW_PERIODIC_RANDOM) {
    uint32_t draw;
    fenv_t env;
    if (!a->bindings.random || !begin(&env))
      return stop(s, 0x31d000, GH_ACTOR_MOTION_UNSUPPORTED);
    if (gh_game_mt_next_0030f348(a->bindings.random, &draw)) {
      (void)fesetenv(&env);
      return stop(s, 0x31d000, GH_ACTOR_MOTION_ARGUMENT);
    }
    const uint32_t unit = gh_frame_unit_bits_0030f518_word(draw);
    const float timer = add(mul(scalar(&unit), 90.0f), 90.0f);
    if (fesetenv(&env))
      return stop(s, 0x31d000, GH_ACTOR_MOTION_CALLEE);
    put_float(p + 0x15bc, timer);
    s->sound_request =
        (gh_motion_sound_request){.model = &a->model.model, .actor = a->root, .bank = 1, .program = 0x5a};
    s->stage = R408_SW_PERIODIC_CUE;
  }
  if (s->stage == R408_SW_PERIODIC_CUE) {
    uint32_t handle;
    if (!s->sound)
      return stop(s, 0x2cba48, GH_ACTOR_MOTION_UNSUPPORTED);
    const gh_actor_motion_status z = s->sound(s->sound_context, &s->sound_request, &handle, &pc);
    if (z)
      return stop(s, pc ? pc : 0x2cba48, z);
    s->stage = 12;
  }
  if (s->stage == R408_SW_TIMER) {
    fenv_t env;
    if (!begin(&env))
      return stop(s, 0x28781c, GH_ACTOR_MOTION_CALLEE);
    float timer = sub(scalar(p + 0x600), scalar(p + 0x5a8));
    if (fesetenv(&env) || !isfinite(timer))
      return stop(s, 0x28781c, GH_ACTOR_MOTION_UNSUPPORTED);
    put_float(p + 0x600, timer);
    if (timer <= 0)
      ++p[0x2f6];
    s->stage = 12;
  }
  return GH_ACTOR_MOTION_OK;
}

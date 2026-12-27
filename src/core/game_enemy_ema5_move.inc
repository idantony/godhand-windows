#include "game_enemy_ema5_spring.inc"
/* EMA5 Move289E38, default28A4A0/28A560. Deliberately distinct from EMA2. */
gh_actor_motion_status gh_enemy_ema5_move_00289e38(gh_enemy_other_move *s, gh_enemy2a2_virtual_init *actor,
                                                   const gh_title_player_view *player)
{
  if (!s || !actor || !actor->final.complete || !actor->prefix.root || !player || !player->alias_f0 ||
      !actor->prefix.bindings.work || !actor->pose.bindings.rate || !actor->pose.bindings.solids)
    return GH_ACTOR_MOTION_ARGUMENT;
  gh_enemy2a2_init *a = &actor->prefix;
  gh_actor_model *model = &a->model.model;
  gh_title_player_view *root = a->root;
  uint8_t *p = root->bytes;
  if (!p || root->size < 0x1600 || !root->alias_f0 || root->original_vtable214 != 0x448e20 ||
      !gh_enemy_ema5_is_entry(&a->request, a->bindings.work->room) || model->root.bytes != p ||
      a->motion.b.model != model || a->motion.b.resource != a->resource.bytes ||
      a->motion.b.resource_bytes != a->resource.file_extent ||
      gh_game_objects_validate_source(a->resource.source.owner, &a->resource.source, a->resource.bytes,
                                      a->resource.file_extent))
    return stop(s, 0x289e38, GH_ACTOR_MOTION_UNSUPPORTED);
  if (s->owner && (s->owner != actor || s->player != player))
    return GH_ACTOR_MOTION_BUSY;
  if (s->original_returned)
    return GH_ACTOR_MOTION_OK;
  s->owner = actor;
  s->player = player;
  s->frontier = 0;
  uint32_t pc = 0;
  if (!s->stage) {
    if (word((const uint8_t *)a->bindings.work + 0x5d8) & 0x40000000u)
      return finished(s);
    fenv_t env;
    if (!begin(&env))
      return stop(s, 0x1f7eb0, GH_ACTOR_MOTION_CALLEE);
    const float x = sub(scalar(player->alias_f0), scalar(root->alias_f0));
    const float z = sub(scalar(player->alias_f0 + 8), scalar(root->alias_f0 + 8));
    const float distance = add(mul(x, x), mul(z, z));
    if (fesetenv(&env) || !isfinite(distance))
      return stop(s, 0x1f7eb0, GH_ACTOR_MOTION_UNSUPPORTED);
    put_float(p + 0x618, distance);
    s->stage = 1;
  }
  if (s->stage == 1) {
    /*28A2E8 is not EMA2's damage algorithm. Preserve its exact boundary.*/
    const gh_hitarea_object *hit = &actor->pose.hitarea;
    if ((int16_t)half(p + 0x54a) > 0 && hit->bytes && (word(hit->bytes + 0x60) & 1u) &&
        scalar(p + 0x54c) <= 0)
      return stop(s, 0x28a2e8, GH_ACTOR_MOTION_UNSUPPORTED);
    put(p + 0x15a0, word(p + 0x15a0) & 0xfffeffdfu);
    s->stage = 2;
  }
  if (s->stage == 2) {
    if (gh_collision_solid_set_enabled_001351d8(actor->pose.bindings.solids, root, 1, &pc))
      return stop(s, pc ? pc : 0x1351d8, GH_ACTOR_MOTION_UNSUPPORTED);
    s->stage = 3;
  }
  if (s->stage == 3) {
    fenv_t env;
    const float timer = scalar(p + 0x15ac), rate = scalar(p + 0x5a8);
    if (!isfinite(timer) || !isfinite(rate) || !begin(&env))
      return stop(s, 0x289eb4, GH_ACTOR_MOTION_UNSUPPORTED);
    if (timer > 0)
      put_float(p + 0x15ac, sub(timer, rate));
    if (fesetenv(&env))
      return stop(s, 0x289eb4, GH_ACTOR_MOTION_CALLEE);
    s->stage = 4;
  }
  if (s->stage == 4) {
    if (p[0x2f4])
      return stop(s, 0x289edc, GH_ACTOR_MOTION_UNSUPPORTED);
    p[0x2f5] = 0; /*28A4B0 clamps every nonzero default substate.*/
    /*28A570..28A588: phases other than0/1 return from the leaf;
   * the outer default wrapper still executes its real2A87E8 and pose tail.*/
    s->stage = p[0x2f6] > 1 ? 9 : p[0x2f6] ? 6 : 5;
  }
  if (s->stage == 5) {
    const unsigned row = (word(p + 0x564) == 0x2a7 || word(p + 0x564) == 0x2ab) ? 0x78 : 0x50;
    if (a->resource.file_extent < row + 8)
      return stop(s, 0x28a58c, GH_ACTOR_MOTION_BOUNDS);
    if (!s->motion.active) {
      gh_actor_motion_bindings b = a->motion.b;
      b.effect = s->effect;
      b.context = s->effect_context;
      b.sound = s->sound;
      b.sound_context = s->sound_context;
      gh_actor_motion_status z = gh_actor_motion_call_open_parameters_002a8578(
          &s->motion, &a->motion, &b, word(a->resource.bytes + row), word(a->resource.bytes + row + 4), 0,
          5, 0, 1);
      if (z)
        return stop(s, s->motion.frontier ? s->motion.frontier : 0x2a8578, z);
    }
    gh_actor_motion_status z = gh_actor_motion_call_step_002a8578(&s->motion);
    if (z)
      return stop(s, s->motion.frontier ? s->motion.frontier : 0x2a8578, z);
    memcpy(p + 0x5c0, root->alias_f0, 12);
    ++p[0x2f6];
    s->stage = 6;
  }
  if (s->stage == 6) {
    fenv_t env;
    if (!begin(&env))
      return stop(s, 0x28a638, GH_ACTOR_MOTION_CALLEE);
    const float oldx = scalar(root->alias_f0), oldz = scalar(root->alias_f0 + 8);
    const float x = add(mul(oldx, scalar(&(uint32_t){0x3f7d70a4})), mul(scalar(p + 0x5c0), .01f));
    const float z = add(mul(oldz, scalar(&(uint32_t){0x3f7d70a4})), mul(scalar(p + 0x5c8), .01f));
    if (fesetenv(&env) || !isfinite(x) || !isfinite(z))
      return stop(s, 0x28a638, GH_ACTOR_MOTION_UNSUPPORTED);
    put_float(root->alias_f0, x);
    put_float(root->alias_f0 + 8, z);
    put(p + 0x15a0, word(p + 0x15a0) | 1u);
    s->stage = 7;
  }
  if (s->stage == 7) {
    int ended;
    gh_actor_motion_status z = gh_actor_motion_step_00157c18(&a->motion, *actor->pose.bindings.rate,
                                                             a->bindings.policy, &ended, &pc);
    if (z)
      return stop(s, pc ? pc : 0x157c18, z);
    s->stage = 8;
  }
  if (s->stage == 8) {
    gh_actor_motion_status z = heavy_root_motion_002da9b8(s, a);
    if (z)
      return z;
    s->stage = 9;
  }
  if (s->stage == 9) {
    if (gh_game_object_opacity_002a87e8(root, NULL, a->bindings.work, s->opacity,
                                        GH_CAMERA_NATIVE_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x2a87e8, GH_ACTOR_MOTION_UNSUPPORTED);
    s->stage = 10;
  }
  if (s->stage == 10) {
    const uint32_t flags = word(p + 0x15a0);
    const int far = scalar(p + 0x618) > 900 && (flags & 1u) && p[0x15f4];
    uint32_t draw = word(p + 0x250) & ~2u;
    float alpha = scalar(p + 0x24c);
    fenv_t env;
    if (!isfinite(alpha) || !begin(&env))
      return stop(s, 0x289f5c, GH_ACTOR_MOTION_UNSUPPORTED);
    alpha = far ? sub(alpha > 1 ? 1 : alpha, .1f) : add(alpha, .1f);
    if (fesetenv(&env) || !isfinite(alpha))
      return stop(s, 0x289f5c, GH_ACTOR_MOTION_UNSUPPORTED);
    if (far) {
      if (alpha <= .15f) {
        alpha = 0;
        draw = (draw | 2u) & ~16u;
      } else
        draw |= 16u;
    } else if (alpha >= 1) {
      alpha = 1;
      draw &= ~16u;
    } else
      draw |= 16u;
    put_float(p + 0x24c, alpha);
    put(p + 0x250, draw);
    if (!point(root, s->old))
      return stop(s, 0x28a0cc, GH_ACTOR_MOTION_BOUNDS);
    s->stage = far ? 15 : 11;
  }
  if (s->stage == 15) {
    if (gh_collision_solid_set_enabled_001351d8(actor->pose.bindings.solids, root, 0, &pc))
      return stop(s, pc ? pc : 0x1351d8, GH_ACTOR_MOTION_UNSUPPORTED);
    s->stage = 16;
  }
  if (s->stage == 16)
    s->stage = 20;
  if (s->stage == 11) {
    if (half(p + 0x3ae))
      return stop(s, 0x14fb48, GH_ACTOR_MOTION_UNSUPPORTED);
    if (gh_actor_model_update_hierarchy_00149eb8(model, a->bindings.policy))
      return stop(s, model->frontier ? model->frontier : 0x149eb8, GH_ACTOR_MOTION_UNSUPPORTED);
    s->stage = 12;
  }
  if (s->stage == 12) {
    gh_motion_solve_bindings b = {.model = model,
                                  .work = a->bindings.work,
                                  .actors = actor->pose.bindings.actors,
                                  .ik_globals = a->bindings.ik,
                                  .atan_coeff = actor->pose.bindings.atan_coeff};
    gh_actor_motion_status z = gh_actor_motion_solve_00152a20(&s->solve, &b, a->bindings.policy, &pc);
    if (z)
      return stop(s, pc ? pc : 0x152a20, z);
    s->stage = 13;
  }
  if (s->stage == 13) {
    if (gh_actor_finish_model_resume_0014a038(&s->finish, model, a->bindings.policy))
      return stop(s, model->frontier ? model->frontier : 0x14a038, GH_ACTOR_MOTION_UNSUPPORTED);
    s->stage = 14;
  }
  if (s->stage == 14) {
    pc = ema5_part_spring_0028ae18(a);
    if (pc)
      return stop(s, pc, GH_ACTOR_MOTION_UNSUPPORTED);
    s->stage = 17;
  }
  if (s->stage == 17) {
    int hit;
    if (gh_collision_solid_step_resume_001348e8(actor->pose.bindings.solids, root, a->bindings.policy,
                                                &s->solid, &hit, &pc))
      return stop(s, pc ? pc : 0x1348e8, GH_ACTOR_MOTION_UNSUPPORTED);
    s->stage = 18;
  }
  s->sphere.work = a->bindings.work;
  gh_player_terrain_bindings terrain = {actor->pose.bindings.actors, root, gh_terrain_sphere_query_001321d8,
                                        &s->sphere};
  if (s->stage == 18) {
    if (!(word(p + 0x15a0) & 0x20u)) {
      float position[3];
      int hit;
      if (gh_player_terrain_wall_00132da0(&s->wall, &terrain, .4f, 0, position, NULL, 0, NULL, &hit, &pc))
        return stop(s, pc ? pc : 0x132da0, GH_ACTOR_MOTION_UNSUPPORTED);
      if (hit) {
        put_float(root->alias_f0, position[0]);
        put_float(root->alias_f0 + 8, position[2]);
      }
    }
    s->stage = 19;
  }
  if (s->stage == 19) {
    if (!(word(p + 0x15a0) & 0x10000u)) {
      float position[3], normal[3];
      int hit;
      if (gh_player_terrain_floor_001329c0(&s->floor, &terrain, 10, position, normal, &s->report, &hit,
                                           &pc))
        return stop(s, pc ? pc : 0x1329c0, GH_ACTOR_MOTION_UNSUPPORTED);
      fenv_t env;
      if (!begin(&env))
        return stop(s, 0x28a218, GH_ACTOR_MOTION_CALLEE);
      const float velocity = sub(scalar(p + 0x15a8), scalar(p + 0x15a4));
      const float y = scalar(root->alias_f0 + 4), next = add(y, velocity), floor = hit ? position[1] : y;
      if (fesetenv(&env) || !isfinite(velocity) || !isfinite(next) || !isfinite(floor))
        return stop(s, 0x28a218, GH_ACTOR_MOTION_UNSUPPORTED);
      put_float(p + 0x15a8, next < floor ? 0 : velocity);
      put_float(root->alias_f0 + 4, next < floor ? floor : next);
    }
    s->stage = 20;
  }
  if (s->stage == 20) {
    float now[3], delta[3];
    fenv_t env;
    if (!point(root, now) || !begin(&env))
      return stop(s, 0x28a258, GH_ACTOR_MOTION_UNSUPPORTED);
    for (unsigned i = 0; i < 3; i++)
      delta[i] = sub(now[i], s->old[i]);
    if (fesetenv(&env))
      return stop(s, 0x28a258, GH_ACTOR_MOTION_CALLEE);
    memcpy(p + 0x550, delta, 12);
    memcpy(p + 0x490, now, 12);
    return finished(s);
  }
  return stop(s, 0x289e38, GH_ACTOR_MOTION_UNSUPPORTED);
}

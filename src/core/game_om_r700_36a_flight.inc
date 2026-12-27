#include "game_om_r700_36a_flight.h"
const gh_om_object *gh_om_r700_36a_registered_owner(const gh_actor_model *m, const gh_om_factory **factory)
{
  if (factory)
    *factory = NULL;
  /* The common model-owner helper is OMS-only. Reuse the genuine
  *runtime36A registry/resource witness shared with its issued effects. */
  const gh_om_factory *f = NULL;
  const gh_om_object *o = gh_om_r700_36a_effect_owner(m, &f);
  if (!o || !f || !o->view.alias_f0)
    return NULL;
  const gh_om382_state *s = (const gh_om382_state *)o->initialization;
  if (s->hit_owned != 3)
    return NULL;
  if (factory)
    *factory = f;
  return o;
}
/* Only these two native factories allocate gh_om382_state. A Take from
 * another OM (notably EM0D's3BE13) must be rejected before reading any
 * weapon-only field or interpreting its initializer's bytes as a model. */
static const gh_om382_state *r700_projectile_typed_state(const gh_om_factory *f, const gh_om_object *o,
                                                         const gh_room_pools *pools,
                                                         const gh_boot_work *work)
{
  if (!f || !f->bound || !o || !o->runtime_created || !o->registered || o->stage != 4 ||
      f->bindings.work != work || f->bindings.pools != pools || !f->bindings.initializer ||
      !o->initialization || !o->view.bytes || o->view.size != 0x790 || !o->view.alias_f0 ||
      o->resource_manager != f->bindings.room_objects ||
      !((o->runtime_kind == 0x36a && gh_om_r700_36a_resource(o)) ||
        (o->runtime_kind == 0x373 && gh_om_r700_373_resource(o))))
    return NULL;
  void *same = NULL;
  if (gh_room_object_lookup(pools, o->handle, GH_ROOM_OBJECT_OM, f, &same) || same != o)
    return NULL;
  const gh_om382_state *s = (const gh_om382_state *)o->initialization;
  if (s->common.object != o || s->common.stage != 6 || s->common.bindings != f->bindings.initializer ||
      s->common.model.native_identity != &s->common.model || s->common.model.root.bytes != o->view.bytes ||
      s->common.model.root.alias_f0 != o->view.alias_f0 || s->hit_owned != 3)
    return NULL;
  return s;
}
unsigned gh_om_r700_projectile_row(const gh_room_pools *pools, const gh_boot_work *work,
                                   const gh_title_player_view *view)
{
  if (!pools || !pools->initialized || !pools->objects || pools->object_slots > pools->object_capacity ||
      !work || !view)
    return 0;
  for (size_t i = 0; i < pools->object_slots; i++) {
    const gh_room_object_binding *b = pools->objects + i;
    if (b->kind != GH_ROOM_OBJECT_OM || !b->object || !b->owner)
      continue;
    const gh_om_object *o = b->object;
    const gh_om_factory *f = b->owner;
    if (view != &o->view || o->handle != b->handle || f->bindings.work != work ||
        f->bindings.pools != pools || !o->initialization)
      continue;
    const gh_om382_state *s=r700_projectile_typed_state(f,o,pools,work);
    if(!s)return 0;
    const gh_om_factory *same = NULL;
    gh_title_player_view *actor = NULL;
    const int spiral = o->runtime_kind == 0x373;
    const uint32_t launcher = spiral ? s->r700_373_launcher : s->r700_36a_launcher;
    const gh_om_object *registered = spiral ? gh_om_r700_373_registered_owner(&s->common.model, &same)
                                            : gh_om_r700_36a_registered_owner(&s->common.model, &same);
    if (registered != o || same != f || !s->r700_shot_give_issued || !launcher ||
        word(o->view.bytes + 0x670) != launcher || !s->hit[0].bytes || s->hit[0].fallback ||
        s->hit[0].state != s->common.bindings->init || gh_hitarea_object_actor(&s->hit[0], &actor) ||
        actor != view || s->shape_index[0] < 0)
      return 0;
    return spiral ? 0x111u : 0x123u;
  }
  return 0;
}
int gh_om_r700_36a_sound_request(const gh_actor_model *m, const gh_motion_sound_request *r)
{
  const gh_om_object *o = gh_om_r700_36a_registered_owner(m, NULL);
  if (!o || !r)
    return 0;
  const gh_om382_state *s = (const gh_om382_state *)o->initialization;
  const uint8_t *p = o->view.bytes;
  return r == &s->landing_sound && s->dagger_impact_stage == 2 && s->landing_effect.complete &&
         s->r700_36a_launcher && word(p + 0x670) == s->r700_36a_launcher && !p[0x2f4] && p[0x2f5] == 0x11 &&
         p[0x2f6] == 2 && !p[0x2f7] && r->model == m && r->actor == &o->view && !r->bank &&
         r->program == 2 && !r->part && !r->other_actor && !r->argument7 && !r->argument8 &&
         !r->sequence_owner && !r->sequence_record_index && !r->sequence_surface &&
         !memcmp(r->sequence_record, (uint8_t[12]){0}, 12);
}
/* 1CD9C0 and 1CE068 share publication and impact. The spiral is added
 * in world space before steering, and its ray begins at the pre-orbit point. */
static gh_object_step_status r700_boss_flight(gh_om382_state *s, const gh_om_frame_runtime *runtime,
                                             const gh_object_opacity_environment *env, uint8_t *phase,
                                             float rate, uint32_t *pc)
{
  const int spiral = s->common.object->runtime_kind == 0x373;
  const uint32_t entry = spiral ? 0x1ce068 : 0x1cd9c0;
  const uint32_t launcher = spiral ? s->r700_373_launcher : s->r700_36a_launcher;
  const gh_om_object *o = spiral ? gh_om_r700_373_registered_owner(&s->common.model, NULL)
                                 : gh_om_r700_36a_registered_owner(&s->common.model, NULL);
  if (!o || o != s->common.object || !o->view.alias_f0 || !env || !env->player_binding_known ||
      !env->current_player || !env->current_player->bytes || !env->current_player->alias_f0 ||
      !isfinite(rate) || rate < 0 || !launcher || word(o->view.bytes + 0x670) != launcher)
    return stop(pc, entry, GH_OBJSTEP_UNSUPPORTED);
  uint8_t *p = o->view.bytes;
  const gh_title_player_view *player = env->current_player;
  if (p[0x2f4] || p[0x2f5] != (spiral ? 0x12 : 0x11) || p[0x2f7] || p[0x2f6] > 3)
    return stop(pc, entry, GH_OBJSTEP_UNSUPPORTED);
  /* A blocked Give/warning must finish the same Move even on a ray hit. */
  if (*phase == 1 && p[0x2f6] == 2) {
    if (!s->dagger_impact_stage) {
      if (!runtime->release_effect)
        return stop(pc, 0x306200, GH_OBJSTEP_UNSUPPORTED);
      gh_actor_motion_status e = runtime->release_effect(runtime->context, &o->view, 8, 2, pc);
      if (e)
        return stop(pc, *pc ? *pc : 0x306200, GH_OBJSTEP_UNSUPPORTED);
      s->dagger_impact_stage = 1;
    }
    if (s->dagger_impact_stage == 1) {
      if (!s->landing_effect.active) {
        uint32_t pos[3];
        memcpy(pos, o->view.alias_f0, 12);
        if (spiral ? gh_effect_create_om373_impact_begin_00306838(&s->landing_effect, pos)
                   : gh_effect_create_om36a_impact_begin_00306838(&s->landing_effect, pos))
          return stop(pc, 0x306838, GH_OBJSTEP_ARGUMENT);
      }
      if (!(spiral ? gh_om_r700_373_effect_request(&s->common.model, &s->landing_effect)
                     : gh_om_r700_36a_effect_request(&s->common.model, &s->landing_effect)) || !runtime->create_effect)
        return stop(pc, 0x306838, GH_OBJSTEP_UNSUPPORTED);
      gh_object_step_status e =
          runtime->create_effect(runtime->context, &s->landing_effect, &s->common.model, pc);
      if (e)
        return e;
      if (!s->landing_effect.complete)
        return stop(pc, 0x306838, GH_OBJSTEP_CALLEE);
      s->landing_sound =
          (gh_motion_sound_request){.model = &s->common.model, .actor = &o->view, .bank = 0, .program = 2};
      s->dagger_impact_stage = 2;
    }
    if (s->dagger_impact_stage == 2) {
      if (!runtime->break_sound || !(spiral ? gh_om_r700_373_sound_request(&s->common.model, &s->landing_sound)
                              : gh_om_r700_36a_sound_request(&s->common.model, &s->landing_sound)))
        return stop(pc, 0x2cba48, GH_OBJSTEP_UNSUPPORTED);
      uint32_t handle;
      gh_actor_motion_status e = runtime->break_sound(runtime->context, &s->landing_sound, &handle, pc);
      if (e)
        return stop(pc, *pc ? *pc : 0x2cba48, GH_OBJSTEP_UNSUPPORTED);
      /*Originals0 is the incoming phase2: the same Move then decrements2 to1. */
      put_half(p + 0x568, 2);
      p[0x2f6] = 3;
      s->dagger_impact_stage = 3;
    }
  }
  if (p[0x2f6] == 3) {
    const uint16_t count = (uint16_t)(half(p + 0x568) - 1u);
    put_half(p + 0x568, count);
    if ((int16_t)count <= 0) {
      p[0x2f4] = 1;
      p[0x2f5] = p[0x2f6] = p[0x2f7] = 0;
    }
    *phase = 6;
    return GH_OBJSTEP_OK;
  }
  if (*phase == 1 && !p[0x2f6]) {
    gh_effect_create_call *c = &s->dagger_effect[0];
    if (!c->active) {
      const gh_effect_create_request r = {
          .bank = 0xcd, .index = spiral ? 0x1a : 0x19, .actor = &o->view, .mode = 8, .selector = -1};
      if (gh_effect_create_begin(c, &r))
        return stop(pc, 0x306528, GH_OBJSTEP_ARGUMENT);
    }
    if (!(spiral ? gh_om_r700_373_effect_request(&s->common.model, c)
                     : gh_om_r700_36a_effect_request(&s->common.model, c)) || !runtime->create_effect)
      return stop(pc, 0x306528, GH_OBJSTEP_UNSUPPORTED);
    gh_object_step_status e = runtime->create_effect(runtime->context, c, &s->common.model, pc);
    if (e)
      return e;
    if (!c->complete)
      return stop(pc, 0x306528, GH_OBJSTEP_CALLEE);
    const float x = value(p + 0x640), y = value(p + 0x644), z = value(p + 0x648);
    float pitch, yaw;
    const float horizontal = sqrtf(add(mul(x, x), mul(z, z)));
    if (!isfinite(horizontal) ||
        gh_game_angle_001f8180(y, horizontal, &pitch, GH_CAMERA_NATIVE_BINARY32_REFERENCE, pc) ||
        gh_game_angle_001f8180(x, z, &yaw, GH_CAMERA_NATIVE_BINARY32_REFERENCE, pc))
      return stop(pc, *pc ? *pc : 0x1f8180, GH_OBJSTEP_UNSUPPORTED);
    put_float(p + 0x100, -pitch);
    put_float(p + 0x104, yaw);
    put(p + 0x108, 0);
    put_float(p + 0x660, 300);
    p[0x531] = 2;
    if (spiral) {
      uint32_t draw;
      if (gh_game_mt_next_0030f348(&runtime->init->random, &draw))
        return stop(pc, 0x31cfe0, GH_OBJSTEP_UNSUPPORTED);
      put_float(p + 0x674, 30);
      put(p + 0x678, (draw & 1u) ? 0x3b64c388u : 0xbb64c388u);
      put(p + 0x67c, 0);
    } else {
      put_float(p + 0x674, 20);
      const uint32_t serial = word(runtime->init->enemies + 0x55c);
      put(runtime->init->enemies + 0x55c, serial + 1u);
      put(p + 0x678, (serial & 1u) ? 0x3c8efa35u : 0xbc8efa35u);
      put(p + 0x67c, 0x3c8efa35u);
    }
    put(p + 0x640, 0);
    put(p + 0x644, 0);
    put(p + 0x648, spiral ? 0x3d4ccccdu : 0x3e99999au);
    p[0x2f6] = 1;
    s->dagger_setup = 1;
  }
  if (*phase == 1)
    *phase = 2;
  if (*phase == 2) {
    float old[3], position[3], target[3], angles[4], direction[3], matrix[16];
    memcpy(old, o->view.alias_f0, 12);
    memcpy(position, old, 12);
    memcpy(target, player->alias_f0, 12);
    memcpy(angles, p + 0x100, 16);
    for (unsigned i = 0; i < 3; i++)
      if (!isfinite(old[i]) || !isfinite(target[i]) || !isfinite(angles[i]))
        return stop(pc, entry, GH_OBJSTEP_UNSUPPORTED);
    target[1] = add(target[1], spiral ? 1.8f : 1.6f);
    float warm = value(p + 0x674), turn = value(p + 0x67c), speed = value(p + 0x648), yaw_delta;
    if (!isfinite(warm) || !isfinite(turn) || !isfinite(speed) || !isfinite(value(p + 0x678)))
      return stop(pc, spiral ? 0x1ce228 : 0x1cdba0, GH_OBJSTEP_UNSUPPORTED);
    if (spiral) {
      float sine, cosine;
      if (gh_id_sincos_reference(turn, &sine, &cosine))
        return stop(pc, 0x1f7ef0, GH_OBJSTEP_UNSUPPORTED);
      position[0] = add(position[0], mul(mul(cosine, rate), .1f));
      position[1] = add(position[1], mul(mul(sine, rate), .1f));
      turn = add(turn, mul(rate, value((const uint8_t[]){0x92, 0x0a, 0x06, 0x3f})));
      if (gh_id_angle_reference_001f7d48(turn, &turn))
        return stop(pc, 0x1f7d48, GH_OBJSTEP_UNSUPPORTED);
    }
    if (!spiral && warm > 0) {
      warm = add(warm, -rate);
      if (warm <= 13) {
        angles[0] = add(angles[0], -mul(rate, value((const uint8_t[]){0x50, 0x77, 0xd6, 0x3e})));
        if (gh_id_angle_reference_001f7d48(angles[0], &angles[0]))
          return stop(pc, 0x1f7d48, GH_OBJSTEP_UNSUPPORTED);
        position[1] = add(position[1], mul(rate, 0.13f));
      }
      angles[1] = add(angles[1], mul(value(p + 0x678), rate));
      if (gh_id_angle_reference_001f7d48(angles[1], &angles[1]))
        return stop(pc, 0x1f7d48, GH_OBJSTEP_UNSUPPORTED);
    } else if (!spiral || warm > 0) {
      float cap;
      if (spiral) {
        warm = add(warm, -rate);
        cap = mul(rate, value((const uint8_t[]){0x50, 0x77, 0xd6, 0x3d}));
      } else {
        turn = add(turn, mul(rate, value((const uint8_t[]){0x88, 0xc3, 0xe4, 0x3a})));
        const float limit = value((const uint8_t[]){0x7c, 0xd9, 0xa0, 0x3d});
        if (turn > limit)
          turn = limit;
        cap = mul(turn, rate);
      }
      const float dx = add(target[0], -position[0]), dz = add(target[2], -position[2]);
      const float distance = add(mul(dx, dx), mul(dz, dz));
      if (spiral || distance > 9) {
        if (gh_player_target_angle_002da038(s->common.bindings->elf, s->common.bindings->elf_bytes,
                                            position, target, angles[1], cap, &yaw_delta, pc))
          return stop(pc, *pc ? *pc : 0x2a7498, GH_OBJSTEP_UNSUPPORTED);
        angles[1] = add(angles[1], yaw_delta);
        if (gh_id_angle_reference_001f7d48(angles[1], &angles[1]))
          return stop(pc, 0x1f7d48, GH_OBJSTEP_UNSUPPORTED);
      }
      if (spiral || distance > 0.25f) {
        const float y = add(target[1], -position[1]), horizontal = sqrtf(add(mul(dx, dx), mul(dz, dz)));
        float desired;
        if (gh_game_angle_001f8180(y, horizontal, &desired, GH_CAMERA_NATIVE_BINARY32_REFERENCE, pc))
          return stop(pc, *pc ? *pc : 0x1f8180, GH_OBJSTEP_UNSUPPORTED);
        float delta = add(-desired, -angles[0]);
        const float pi = 3.1415927f, tau = 6.2831855f;
        if (delta > pi)
          delta = add(delta, -tau);
        if (delta < -pi)
          delta = add(delta, tau);
        if (delta > cap)
          delta = cap;
        else if (delta < -cap)
          delta = -cap;
        angles[0] = add(angles[0], delta);
        if (gh_id_angle_reference_001f7d48(angles[0], &angles[0]))
          return stop(pc, 0x1f7d48, GH_OBJSTEP_UNSUPPORTED);
      }
    }
    /* 1CE388 uses the incoming timer. 1CE41C caps next frame's speed
     * only after the current velocity has been rotated. */
    if (value(p + 0x674) <= 0) {
      speed = add(speed, mul(rate, spiral ? .25f : .005f));
      unsigned rank;
      if (gh_core_save_game_level_001fa010(s->common.bindings->save, s->common.bindings->elf,
                                           s->common.bindings->elf_bytes, &rank) ||
          !rank || rank > 5)
        return stop(pc, 0x1fa010, GH_OBJSTEP_UNSUPPORTED);
      const float limit_speed = spiral ? (rank == 5 ? 2.0f : 1.5f) : (rank == 5 ? 1.0f : 0.5f);
      if (speed > limit_speed)
        speed = limit_speed;
    }
    const float velocity[3] = {value(p + 0x640), value(p + 0x644), speed};
    if (gh_actor_matrix_rotation_00147728(angles, 0, matrix, GH_STATIC_BINARY32_REFERENCE, pc) ||
        gh_scene_at_apply_world_001508d8(matrix, velocity, direction))
      return stop(pc, *pc ? *pc : 0x147728, GH_OBJSTEP_UNSUPPORTED);
    for (unsigned i = 0; i < 3; i++) {
      position[i] = add(position[i], mul(direction[i], rate));
      if (!isfinite(position[i]))
        return stop(pc, spiral ? 0x1ce49c : 0x1cdde0, GH_OBJSTEP_UNSUPPORTED);
    }
    memcpy(s->r700_shot_from, old, 12);
    memcpy(s->r700_shot_to, position, 12);
    memcpy(s->r700_shot_velocity, direction, 12);
    memcpy(o->view.alias_f0, position, 12);
    memcpy(p + 0x100, angles, 12);
    put_float(p + 0x674, warm);
    put_float(p + 0x67c, turn);
    if (spiral) {
      speed = add(speed, mul(rate, .005f));
      if (speed > .2f)
        speed = .2f;
    }
    put_float(p + 0x648, speed);
    *phase = 3;
  }
  if (*phase == 3) {
    float point[4];
    const gh_scene_ray_request ray = {
        .from = {s->r700_shot_from[0], s->r700_shot_from[1], s->r700_shot_from[2], 1},
        .to = {s->r700_shot_to[0], s->r700_shot_to[1], s->r700_shot_to[2], 1},
        .hit_position = point,
        .mask = 7,
        .flags = 0x534,
        .segmented = 1};
    int hit;
    if (!runtime->scene_tables || gh_scene_ray_query_00131e10(runtime->scene_tables, &ray, &hit, pc))
      return stop(pc, *pc ? *pc : 0x131e10, GH_OBJSTEP_UNSUPPORTED);
    if (hit) {
      memcpy(o->view.alias_f0, point, 12);
      p[0x2f6] = 2;
      if (!spiral) {
        *phase = 6;
        return GH_OBJSTEP_OK;
      }
      /* 1CE530 still issues Give, warning and age on terrain contact. */
    }
    *phase = 4;
  }
  if (*phase == 4) {
    if (!s->hit[0].bytes || s->shape_index[0] < 0)
      return stop(pc, 0x1fd988, GH_OBJSTEP_UNSUPPORTED);
    if (gh_hitarea_object_set_mode_001fd988(&s->hit[0], 1, pc))
      return stop(pc, *pc ? *pc : 0x1fd988, GH_OBJSTEP_UNSUPPORTED);
    put_half(s->hit[0].bytes + 0x46, 0x3e);
    /*1CDEFC's original source276 doubles60 to120. These registered
     *factories admit only R700/276 and R401/275; no live shooter lookup
     *or renewable AI witness is needed after the genuine launch. */
    put(s->hit[0].bytes + 0x4c, s->common.bindings->work->room == 0x700 ? 120u : 60u);
    if (gh_hitarea_object_set_active_001fd668(&s->hit[0], 1, pc) ||
        gh_hitarea_object_set_node_scalar_001fd7b0(&s->hit[0], (int16_t)s->shape_index[0], 0x3e99999a, pc))
      return stop(pc, *pc ? *pc : 0x1fd7b0, GH_OBJSTEP_UNSUPPORTED);
    put_half(s->hit[0].bytes + 0x44, spiral ? 0x111 : 0x123);
    put(s->hit[0].bytes + 0x40, 0);
    memcpy(s->hit[0].bytes + 0x10, s->r700_shot_velocity, 12);
    s->r700_shot_give_issued = 1;
    *phase = 5;
  }
  if (*phase == 5) {
    gh_object_step_status e = dagger_warning(s, runtime, env, pc);
    if (e)
      return e;
    if (!spiral && word(s->hit[0].bytes + 0x34))
      p[0x2f6] = 2;
    else {
      const float age = add(value(p + 0x660), -rate);
      if (!isfinite(age))
        return stop(pc, spiral ? 0x1ce5dc : 0x1cdf84, GH_OBJSTEP_UNSUPPORTED);
      put_float(p + 0x660, age);
      if (age <= 0)
        p[0x2f6] = 2;
    }
    *phase = 6;
  }
  return GH_OBJSTEP_OK;
}

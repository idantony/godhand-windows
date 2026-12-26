#include "game_actor_motion_r801_a45.h"
/* Original24A1C8..24A35C: scale the local(-.0904,0,.9754),
 * rotate/translate it, then aim a horizontal vector of at most5 at PL00. */
static gh_actor_motion_status r801_a4_initial_velocity(gh_enemy202_move *s, uint8_t *p)
{
  float root[3], player[3], sine, cosine;
  uint32_t pc = 0;
  const float yaw = number(word(p + 0x104)), sx = number(word(p + 0x110)), sz = number(word(p + 0x118));
  if (!position(&s->runtime.entry->object.view, root) || !position(s->player, player) || !isfinite(yaw) ||
      !isfinite(sx) || !isfinite(sz))
    return stop(s, 0x24a1c8, GH_ACTOR_MOTION_BOUNDS);
  if (gh_sdk_rotation_sincos_reference_0030a5d0(yaw, &sine, &cosine, GH_STATIC_BINARY32_REFERENCE, &pc))
    return stop(s, pc ? pc : 0x147988, GH_ACTOR_MOTION_UNSUPPORTED);
  fenv_t env;
  if (!set_round(&env, FE_TONEAREST))
    return stop(s, 0x30a2b0, GH_ACTOR_MOTION_CALLEE);
  const float x = mul(number(0xbdb923a3u), sx), z = mul(number(0x3f79b3d0u), sz);
  /*30A2B0's x/y/z/w accumulation order, with w=1. */
  const float targetx = add(add(add(mul(cosine, x), mul(0, 0)), mul(sine, z)), root[0]);
  const float targetz = add(add(add(mul(-sine, x), mul(0, 0)), mul(cosine, z)), root[2]);
  float dx = sub(player[0], targetx), dz = sub(player[2], targetz);
  if (fesetenv(&env) || !isfinite(dx) || !isfinite(dz))
    return stop(s, 0x30a2b0, GH_ACTOR_MOTION_BOUNDS);
  if (!set_round(&env, FE_TOWARDZERO))
    return stop(s, 0x24a258, GH_ACTOR_MOTION_CALLEE);
  const float length = sqrtf(add(mul(dx, dx), mul(dz, dz))), cap = length > 5 ? 5 : length;
  if (!isfinite(length)) {
    fesetenv(&env);
    return stop(s, 0x101e28, GH_ACTOR_MOTION_BOUNDS);
  }
  if (length > 0) {
    volatile float inverse = 1.0f / length;
    dx = mul(dx, inverse);
    dz = mul(dz, inverse);
  } else
    dx = dz = 0;
  if (fesetenv(&env))
    return stop(s, 0x101e28, GH_ACTOR_MOTION_CALLEE);
  if (!set_round(&env, FE_TONEAREST))
    return stop(s, 0x24a330, GH_ACTOR_MOTION_CALLEE);
  const float velocity[3] = {mul(dx, cap), 0, mul(dz, cap)};
  if (fesetenv(&env) || !isfinite(velocity[0]) || !isfinite(velocity[2]))
    return stop(s, 0x24a330, GH_ACTOR_MOTION_BOUNDS);
  memcpy(p + 0x580, velocity, 12);
  return GH_ACTOR_MOTION_OK;
}
/*24A368..24A408: apply .1 of remaining velocity times rate, then
 * subtract that same step from the remainder and add it to position. */
static gh_actor_motion_status r801_a4_approach(gh_enemy202_move *s, uint8_t *p)
{
  float root[3], velocity[3], delta[3], next[3], left[3];
  memcpy(velocity, p + 0x580, 12);
  const float rate = number(word(p + 0x5a8));
  if (!position(&s->runtime.entry->object.view, root) || !isfinite(rate) || rate < 0)
    return stop(s, 0x24a368, GH_ACTOR_MOTION_BOUNDS);
  fenv_t env;
  if (!set_round(&env, FE_TONEAREST))
    return stop(s, 0x24a368, GH_ACTOR_MOTION_CALLEE);
  int valid = 1;
  for (unsigned i = 0; i < 3; i++) {
    delta[i] = mul(mul(velocity[i], number(0x3dcccccdu)), rate);
    left[i] = sub(velocity[i], delta[i]);
    next[i] = add(root[i], delta[i]);
    if (!isfinite(velocity[i]) || !isfinite(delta[i]) || !isfinite(left[i]) || !isfinite(next[i]))
      valid = 0;
  }
  if (fesetenv(&env) || !valid)
    return stop(s, 0x24a408, GH_ACTOR_MOTION_BOUNDS);
  memcpy(p + 0x580, left, 12);
  memcpy(s->runtime.entry->object.view.alias_f0, next, 12);
  return GH_ACTOR_MOTION_OK;
}
/*445790[0]=26DBAC: same root fallback, optional child74C part14,
 * player-height override only in that child branch, room2:11C, type35. */
static gh_actor_motion_status r801_a4_projectile_0026db00(gh_enemy202_move *s)
{
  gh_enemy_entry *e = s->runtime.entry;
  gh_om_factory *f = s->projectile_factory;
  gh_actor_motion *m = s->runtime.motion;
  if (!f || e->reaction_move != s || s->pending_ai_pc != 0x24a0b0 || s->substate67_stage != 227 ||
      !gh_r801_a4_source(e))
    return stop(s, 0x26db00, GH_ACTOR_MOTION_UNSUPPORTED);
  gh_om_runtime_create *c = &s->projectile_create[0];
  if (!s->r801_projectile_stage) {
    gh_om_object *object = NULL;
    if (gh_om_factory_create_r801_3be(f, c, e, &object))
      return stop(s, f->frontier ? f->frontier : 0x30fa98, GH_ACTOR_MOTION_UNSUPPORTED);
    if (!object) {
      *c = (gh_om_runtime_create){0};
      return GH_ACTOR_MOTION_OK;
    }
    s->r801_projectile_stage = 1;
  }
  gh_om_object *object = c->object;
  if (!object || object->runtime_kind != 0x3be)
    return stop(s, 0x30fa98, GH_ACTOR_MOTION_ARGUMENT);
  if (s->r801_projectile_stage == 1) {
    if (word(e->object.view.bytes + 0x74c))
      return stop(s, 0x26dbac, GH_ACTOR_MOTION_UNSUPPORTED);
    if (!position(&e->object.view, s->r801_projectile_origin))
      return stop(s, 0x26db58, GH_ACTOR_MOTION_BOUNDS);
    s->r801_projectile_origin[3] = 0;
    s->r801_projectile_yaw = word(e->object.view.bytes + 0x104);
    s->r801_projectile_stage = 2;
  }
  if (s->r801_projectile_stage == 2) {
    uint32_t pc = 0;
    if (m->b.sound != gh_actor_attached_sound_motion)
      return stop(s, 0x2cb968, GH_ACTOR_MOTION_UNSUPPORTED);
    gh_actor_motion_status x = gh_actor_attached_sound_r801_positioned(
        m->b.sound_context, m->b.model, 0x11c, s->r801_projectile_origin, s->r801_projectile_sound, &pc);
    if (x)
      return stop(s, pc ? pc : 0x2cb968, x);
    s->r801_projectile_stage = 4;
  }
  if (s->r801_projectile_stage == 4) {
    if (gh_om_factory_initialize_runtime_3be(f, object))
      return stop(s, f->frontier ? f->frontier : 0x1b90d0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->r801_projectile_stage = 5;
  }
  const unsigned rank = heat_category(s);
  gh_om3be_state *state = (gh_om3be_state *)object->initialization;
  if (!rank || rank > 5 || !state || s->r801_projectile_stage != 5)
    return stop(s, 0x1bb548, GH_ACTOR_MOTION_ARGUMENT);
  if (gh_om3be_launch_r801_001bb548(state, e, s->r801_projectile_origin, (const float[3]){0}, rank, 35,
                                    &s->impact_bindings))
    return stop(s, state->common.frontier ? state->common.frontier : 0x1bb548, GH_ACTOR_MOTION_UNSUPPORTED);
  put(object->view.bytes + 0x104, s->r801_projectile_yaw);
  *c = (gh_om_runtime_create){0};
  s->r801_projectile_stage = 0;
  return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status advance_r801_a4_0024a0b0(gh_enemy202_move *s, uint8_t *p)
{
  enum { BIND = 220, CHILDREN, INIT, MOVE, STEP, ROTATE, TRANSLATE, SHOT, DONE };
  gh_actor_motion *m = s->runtime.motion;
  uint32_t pc = 0;
  if (!r801_a29_owner(s, p))
    return stop(s, 0x24a0b0, GH_ACTOR_MOTION_UNSUPPORTED);
  if (!s->substate67_stage) {
    if ((word(p + 0x2f4) & 0xff00ffffu) != 0xa400u || p[0x2f6] > 1)
      return stop(s, 0x24a0b0, GH_ACTOR_MOTION_UNSUPPORTED);
    put(p + 0x16d0, word(p + 0x16d0) | 0x30400u);
    if (!p[0x2f6]) {
      p[0x1864] = 0;
      s->substate67_stage = BIND;
    } else
      s->substate67_stage = MOVE;
  }
  if (s->substate67_stage == BIND) {
    gh_actor_motion_status x = r801_a29_bind(s, 0x3d70);
    if (x)
      return x;
    s->substate67_stage = CHILDREN;
  }
  if (s->substate67_stage == CHILDREN) {
    if (word(p + 0x748))
      return stop(s, 0x2812a8, GH_ACTOR_MOTION_UNSUPPORTED);
    if (word(p + 0x74c))
      return stop(s, 0x2831c8, GH_ACTOR_MOTION_UNSUPPORTED);
    if (word(p + 0x750))
      return stop(s, 0x283170, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = INIT;
  }
  if (s->substate67_stage == INIT) {
    gh_actor_motion_status x = r801_a4_initial_velocity(s, p);
    if (x)
      return x;
    ++p[0x2f6];
    s->substate67_stage = MOVE;
  }
  if (s->substate67_stage == MOVE) {
    if (gh_r801_a45_row(m) != 0x3d70)
      return stop(s, 0x24a368, GH_ACTOR_MOTION_UNSUPPORTED);
    gh_actor_motion_status x = r801_a4_approach(s, p);
    if (x)
      return x;
    const unsigned rank = heat_category(s);
    if (!rank || rank > 5)
      return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
    static const uint32_t times[] = {0x43160000u, 0x42f00000u, 0x42b40000u, 0x42b40000u, 0x42700000u};
    put(p + 0x176c, times[rank - 1]);
    s->substate67_stage = STEP;
  }
  if (s->substate67_stage == STEP) {
    int ended = 0;
    gh_actor_motion_status x = gh_actor_motion_step_00157c18(m, *s->enemy->b.canonical_rate,
                                                             GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (x)
      return stop(s, pc ? pc : 0x157c18, x);
    if (ended) {
      put(p + 0x16d0, word(p + 0x16d0) | 0x01000000u);
      enemy_decision(p, 0, 0xa5, 0);
    }
    s->substate67_stage = ROTATE;
  }
  if (s->substate67_stage == ROTATE) {
    gh_actor_motion_status x = r801_a29_root(s, p, 0);
    if (x)
      return x;
    s->substate67_stage = TRANSLATE;
  }
  if (s->substate67_stage == TRANSLATE) {
    gh_actor_motion_status x = r801_a29_root(s, p, 1);
    if (x)
      return x;
    s->substate67_stage = SHOT;
  }
  if (s->substate67_stage == SHOT) {
    if (half(p + 0x3ac) & 1u) {
      gh_enemy_entry *e = s->runtime.entry;
      if (e->reaction_move && e->reaction_move != s)
        return stop(s, 0x26db00, GH_ACTOR_MOTION_BUSY);
      e->reaction_move = s;
      gh_actor_motion_status x = r801_a4_projectile_0026db00(s);
      e->reaction_move = NULL;
      if (x)
        return x;
    }
    s->substate67_stage = DONE;
  }
  if (s->substate67_stage == DONE)
    s->substate67_stage = 5;
  return advance_state0_tail(s, p);
}
static gh_actor_motion_status advance_r801_a5_0024a518(gh_enemy202_move *s, uint8_t *p)
{
  enum { BIND = 240, CHILDREN, TIMER, ORBIT, STEP, ROTATE, TRANSLATE, DONE };
  gh_actor_motion *m = s->runtime.motion;
  uint32_t pc = 0;
  if (!r801_a29_owner(s, p))
    return stop(s, 0x24a518, GH_ACTOR_MOTION_UNSUPPORTED);
  if (!s->substate67_stage) {
    if ((word(p + 0x2f4) & 0xff00ffffu) != 0xa500u || p[0x2f6] > 3)
      return stop(s, 0x24a518, GH_ACTOR_MOTION_UNSUPPORTED);
    put(p + 0x16d0, word(p + 0x16d0) | 0x30400u);
    s->substate67_phase = p[0x2f6];
    if (p[0x2f6] == 0 || p[0x2f6] == 2) {
      p[0x1864] = 0;
      s->substate67_stage = BIND;
    } else
      s->substate67_stage = p[0x2f6] == 1 ? STEP : TIMER;
  }
  if (s->substate67_stage == BIND) {
    gh_actor_motion_status x = r801_a29_bind(s, s->substate67_phase ? 0x3d84 : 0x3d7c);
    if (x)
      return x;
    s->substate67_stage = CHILDREN;
  }
  if (s->substate67_stage == CHILDREN) {
    if (word(p + 0x748))
      return stop(s, 0x2812a8, GH_ACTOR_MOTION_UNSUPPORTED);
    if (word(p + 0x74c))
      return stop(s, 0x2831c8, GH_ACTOR_MOTION_UNSUPPORTED);
    if (s->substate67_phase == 2)
      put(p + 0x600, 0x41f00000u);
    ++p[0x2f6];
    s->substate67_phase = p[0x2f6];
    s->substate67_stage = p[0x2f6] == 1 ? STEP : TIMER;
  }
  if (s->substate67_stage >= TIMER && s->substate67_stage <= DONE &&
      gh_r801_a45_row(m) != (s->substate67_phase == 1 ? 0x3d7cu : 0x3d84u))
    return stop(s, 0x24a518, GH_ACTOR_MOTION_UNSUPPORTED);
  if (s->substate67_stage == TIMER) {
    const float timer = number(word(p + 0x600)), rate = number(word(p + 0x5a8));
    if (!isfinite(timer) || !isfinite(rate) || rate < 0)
      return stop(s, 0x24a6b8, GH_ACTOR_MOTION_BOUNDS);
    if (timer > 0) {
      fenv_t env;
      if (!set_round(&env, FE_TOWARDZERO))
        return stop(s, 0x24a6d4, GH_ACTOR_MOTION_CALLEE);
      const float next = sub(timer, rate);
      if (fesetenv(&env))
        return stop(s, 0x24a6d4, GH_ACTOR_MOTION_CALLEE);
      put(p + 0x600, bits(next));
    } else
      put(p + 0x16d0, word(p + 0x16d0) & ~0x01000000u);
    s->substate67_stage = ORBIT;
  }
  if (s->substate67_stage == ORBIT) {
    gh_actor_motion_status x = r801_orbit_002495e0(s, p);
    if (x)
      return x;
    put(p + 0x16d0, word(p + 0x16d0) | 0x800000u);
    s->substate67_stage = STEP;
  }
  if (s->substate67_stage == STEP) {
    int ended = 0;
    gh_actor_motion_status x = gh_actor_motion_step_00157c18(m, *s->enemy->b.canonical_rate,
                                                             GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (x)
      return stop(s, pc ? pc : 0x157c18, x);
    if (s->substate67_phase == 3 && ended) {
      put(p + 0x16d0, word(p + 0x16d0) & ~0x01000000u);
      enemy_decision(p, 0, 0xa1, 0);
    }
    s->substate67_stage = ROTATE;
  }
  if (s->substate67_stage == ROTATE) {
    gh_actor_motion_status x = r801_a29_root(s, p, 0);
    if (x)
      return x;
    s->substate67_stage = TRANSLATE;
  }
  if (s->substate67_stage == TRANSLATE) {
    gh_actor_motion_status x = r801_a29_root(s, p, 1);
    if (x)
      return x;
    s->substate67_stage = DONE;
  }
  if (s->substate67_stage == DONE) {
    if (s->substate67_phase == 1) {
      const float timer = number(word(p + 0x176c));
      if (!isfinite(timer))
        return stop(s, 0x24a610, GH_ACTOR_MOTION_BOUNDS);
      if (timer <= 0)
        ++p[0x2f6];
    }
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}

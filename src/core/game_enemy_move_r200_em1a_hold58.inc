#include "game_actor_motion_r200_em1a_pair.h"
/* Native58 ->237F98: own146C, independent of the PL1474 borrower. */
static gh_actor_motion_status advance_r200_em1a_hold58_00237f98(gh_enemy202_move *s, uint8_t *p)
{
  enum { ENTER = 200, BIND, HEIGHT, SAMPLE, ROTATE, TRANSLATE };
  gh_enemy_actor *e = s->enemy;
  gh_actor_motion *m = s->runtime.motion;
  uint32_t pc = 0;
  if (!r200_em1a_combat_owner(s, p) || s->pending_ai_pc != 0x237f98 ||
      (half(p + 0x2f4) != 0x5800 && !(s->substate67_stage == ROTATE || s->substate67_stage == TRANSLATE)) ||
      (half(p + 0x2f4) == 0x5800 && (p[0x2f6] > 1 || p[0x2f7])))
    return stop(s, 0x237f98, GH_ACTOR_MOTION_UNSUPPORTED);
  gh_title_player_view *a = &e->entry.object.view;
  if (!s->substate67_stage)
    s->substate67_stage = ENTER;
  if (s->substate67_stage == ENTER) {
    if (!e->b.solids || gh_collision_solid_set_enabled_001351d8(e->b.solids, a, 0, &pc))
      return stop(s, pc ? pc : 0x1351d8, GH_ACTOR_MOTION_UNSUPPORTED);
    put(p + 0x54c, 0x40400000);
    s->substate67_stage = p[0x2f6] ? SAMPLE : BIND;
  }
  if (s->substate67_stage == BIND) {
    gh_actor_motion_call *c = &s->substate67_motion;
    if (!c->active) {
      p[0x1864] = 0;
      const gh_actor_motion_status z = gh_actor_motion_call_open_parameters_002a8578(
          c, m, &m->b, word(m->b.resource + 0x146c), word(m->b.resource + 0x1470), 0, 0, 0, 1);
      if (z)
        return stop(s, c->frontier ? c->frontier : 0x2a8578, z);
    }
    const gh_actor_motion_status z = gh_actor_motion_call_step_002a8578(c);
    if (z)
      return stop(s, c->frontier ? c->frontier : 0x2a8578, z);
    s->substate67_stage = HEIGHT;
  }
  if (s->substate67_stage == HEIGHT) {
    fenv_t env;
    if (!a->alias_f0 || !set_round(&env, FE_TOWARDZERO))
      return stop(s, 0x238018, GH_ACTOR_MOTION_UNSUPPORTED);
    float y;
    memcpy(&y, a->alias_f0 + 4, 4);
    const float value = sub(y, mul(sub(number(word(p + 0x114)), 1.0f), number(0x3fcccccd)));
    if (fesetenv(&env) || !isfinite(value))
      return stop(s, 0x238040, GH_ACTOR_MOTION_UNSUPPORTED);
    memcpy(a->alias_f0 + 4, &value, 4);
    ++p[0x2f6];
    s->substate67_stage = SAMPLE;
  }
  if (s->substate67_stage == SAMPLE) {
    put(p + 0x16d0, word(p + 0x16d0) | 0x10000u);
    if (!s->runtime.bindings->canonical_rate)
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    int ended = 0;
    const gh_actor_motion_status z = gh_actor_motion_step_00157c18(
        m, *s->runtime.bindings->canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (z)
      return stop(s, pc ? pc : 0x157c18, z);
    if (ended) {
      put(p + 0x16d0, word(p + 0x16d0) & ~0x10000u);
      enemy_decision(p, 0, 0x6c, 0);
    }
    s->substate67_stage = ROTATE;
  }
  if (s->substate67_stage == ROTATE) {
    if (gh_player_root_rotation_0014f9f0(a, e->entry.b.work, GH_STATIC_BINARY32_REFERENCE, &pc)) {
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    }
    s->substate67_stage = TRANSLATE;
  }
  if (s->substate67_stage == TRANSLATE) {
    if (gh_player_root_translation_0014f928(a, e->entry.b.work, GH_STATIC_BINARY32_REFERENCE, &pc)) {
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    }
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}

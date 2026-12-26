#include "game_om_r700_373_launch.h"
/* 22C1A8: the single throw has a 35-tick brace and one edge at
 * frame 28. The SEQ variant and the independent side draw are distinct. */
enum {
  N3A_PREPARE = 230,
  N3A_BIND,
  N3A_BRACE,
  N3A_TRACK,
  N3A_ADVANCE,
  N3A_RETURN,
  N3A_ROTATE,
  N3A_TRANSLATE,
  N3A_LAUNCH,
  N3A_FLAGS
};
static int r700_native3a_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || s->pending_ai_pc != 0x22c1a8 || !r700_native_boss_combat_owner(s, p) || p[0x17c3] > 1)
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (s->substate67_stage >= N3A_RETURN && s->substate67_stage <= N3A_FLAGS)
    return gh_r700_native_own_call_row(m) == 0x22e0;
  if (half(p + 0x2f4) != 0x3a00 || p[0x2f6] > 1 || p[0x2f7] > 1)
    return 0;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (c->active && !c->complete)
    return s->substate67_stage == N3A_BIND && !p[0x2f6] &&
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, m, 0x22e0,
                                                      heat_category(s) == 5 ? 0x22e8 : 0x22e4, 0, 3,
                                                      2u * p[0x17c3], 1);
  if (!p[0x2f6])
    return r700_native_handoff_call(s, p);
  return gh_r700_native_own_call_row(m) == 0x22e0 && m->flags == 2u * p[0x17c3];
}

static int r700_native3a_return(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->substate67_stage == N3A_RETURN && r700_native3a_owner(s, p) && half(p + 0x2f4) == 0x3a00 &&
         p[0x2f6] == 1 && p[0x436] == 1 && !s->runtime.motion->step_stage &&
         !s->runtime.motion->sequence_stage && !s->runtime.motion->sequence_pending;
}

static gh_actor_motion_status advance_r700_native3a_0022c1a8(gh_enemy202_move *s, uint8_t *p)
{
  if (!r700_native3a_owner(s, p))
    return stop(s, 0x22c1a8, GH_ACTOR_MOTION_UNSUPPORTED);
  gh_enemy_actor *a = s->enemy;
  gh_actor_motion *m = s->runtime.motion;
  gh_boot_work *work = a->b.entry.work;
  uint32_t pc = 0;
  p[0x186a] = 2;
  put(p + 0x16d0, word(p + 0x16d0) | 0x400u);
  put(p + 0x16d4, word(p + 0x16d4) | 0x400u);
  if (!s->substate67_stage)
    s->substate67_stage = p[0x2f6] ? N3A_BRACE : N3A_PREPARE;
  if (s->substate67_stage == N3A_PREPARE) {
    p[0x1864] = 0;
    uint32_t draw;
    if (gh_game_mt_next_0030f348(&a->b.entry.init->random, &draw))
      return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
    p[0x2f7] = (uint8_t)(draw & 1u);
    s->substate67_stage = N3A_BIND;
  }
  if (s->substate67_stage == N3A_BIND) {
    gh_actor_motion_call *c = &s->substate67_motion;
    if (!c->active) {
      const unsigned rank = heat_category(s);
      if (!rank || rank > 5)
        return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
      gh_actor_motion_status st = gh_actor_motion_call_open_parameters_002a8578(
          c, m, &m->b, word(m->b.resource + 0x22e0), word(m->b.resource + (rank == 5 ? 0x22e8 : 0x22e4)), 0,
          3, 2u * p[0x17c3], 1);
      if (st)
        return stop(s, c->frontier ? c->frontier : 0x2a8578, st);
    }
    gh_actor_motion_status st = gh_actor_motion_call_step_002a8578(c);
    if (st)
      return stop(s, c->frontier ? c->frontier : 0x2a8578, st);
    *c = (gh_actor_motion_call){0};
    put(p + 0x5f0, 1);
    put(p + 0x604, 0x420c0000u);
    put(p + 0x5fc, 0);
    p[0x2f6] = 1;
    s->substate67_stage = N3A_BRACE;
  }
  if (s->substate67_stage == N3A_BRACE) {
    const float remaining = number(word(p + 0x604)), rate = number(word(p + 0x5a8));
    if (!isfinite(remaining) || !isfinite(rate))
      return stop(s, 0x22c2a0, GH_ACTOR_MOTION_UNSUPPORTED);
    if (remaining > 0) {
      fenv_t env;
      if (!set_round(&env, FE_TOWARDZERO))
        return stop(s, 0x22c2c0, GH_ACTOR_MOTION_UNSUPPORTED);
      float next = add(remaining, -rate);
      if (fesetenv(&env) || !isfinite(next))
        return stop(s, 0x22c2c0, GH_ACTOR_MOTION_UNSUPPORTED);
      put(p + 0x604, bits(next));
      put(p + 0x16d0, word(p + 0x16d0) | 0x800000u);
    }
    s->substate67_stage = N3A_TRACK;
  }
  if (s->substate67_stage == N3A_TRACK) {
    gh_actor_motion_status st = r700_projectile_track_002a7498(s, p);
    if (st)
      return st;
    s->substate67_stage = N3A_ADVANCE;
  }
  if (s->substate67_stage == N3A_ADVANCE) {
    if (!a->b.canonical_rate)
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    int ended;
    gh_actor_motion_status st =
        gh_actor_motion_step_00157c18(m, *a->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (st)
      return stop(s, pc ? pc : 0x157c18, st);
    s->substate67_stage = ended ? N3A_RETURN : N3A_ROTATE;
  }
  if (s->substate67_stage == N3A_RETURN) {
    gh_actor_motion_status st = choose_after_substate_002705d8(s, p);
    if (st)
      return st;
    s->substate67_stage = N3A_ROTATE;
  }
  if (s->substate67_stage == N3A_ROTATE) {
    if (gh_player_root_rotation_0014f9f0(&a->entry.object.view, work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = N3A_TRANSLATE;
  }
  if (s->substate67_stage == N3A_TRANSLATE) {
    if (gh_player_root_translation_0014f928(&a->entry.object.view, work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = N3A_FLAGS;
    if (!(half(p + 0x3ac) & 1u))
      put(p + 0x5f0, 1);
    else if (word(p + 0x5f0)) {
      put(p + 0x5f0, 0);
      s->substate67_stage = N3A_LAUNCH;
    }
  }
  if (s->substate67_stage == N3A_LAUNCH) {
    gh_om_r202_dagger_call *shot = &s->dagger[0];
    if (!s->projectile_factory)
      return stop(s, 0x26aa30, GH_ACTOR_MOTION_UNSUPPORTED);
    const gh_enemy202_move *previous = a->entry.reaction_move;
    if (previous && previous != s)
      return stop(s, 0x26aa30, GH_ACTOR_MOTION_BUSY);
    a->entry.reaction_move = s;
    gh_actor_motion_status st = gh_om_r700_native373_0026bdd0(shot, s->projectile_factory, &a->entry, &pc);
    a->entry.reaction_move = previous;
    if (st)
      return stop(s, pc ? pc : 0x26aa30, st);
    if (shot->object)
      put(p + 0x16d4, word(p + 0x16d4) | 0x10000u);
    *shot = (gh_om_r202_dagger_call){0};
    s->substate67_stage = N3A_FLAGS;
  }
  if (s->substate67_stage == N3A_FLAGS) {
    if (half(p + 0x3ac) & 3u)
      put(p + 0x5fc, 1);
    if (word(p + 0x5fc))
      put(p + 0x16d4, word(p + 0x16d4) & ~0x400u);
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}

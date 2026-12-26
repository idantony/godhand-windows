#include "game_actor_motion_r700_em0f64.h"
/* Original23A010, reached only after successful270DB0/arg9. */
static gh_actor_motion_status advance_r700_em0f64_0023a010(gh_enemy202_move *s, uint8_t *p)
{
  enum { BIND = 240, FOLLOW, SAMPLE, ROTATE, TRANSLATE };
  gh_actor_motion *m = s->runtime.motion;
  uint32_t pc = 0;
  if (!s->enemy || s->runtime.entry != &s->enemy->entry || m != &s->enemy->motion.motion ||
      s->runtime.timers != &s->enemy->timers || s->runtime.entry->object.view.bytes != p ||
      !gh_r700_em0f64_lender(s->runtime.entry, s->runtime.entry->b.work) || !positive_hp(p) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) || p[0x2f7] ||
      p[0x2f6] > 1 ||
      (half(p + 0x2f4) != 0x6400 && !(half(p + 0x2f4) == 0x6c00 && s->substate67_stage >= ROTATE)))
    return stop(s, 0x23a010, GH_ACTOR_MOTION_UNSUPPORTED);
  if (!s->substate67_stage) {
    if (!p[0x2f6] && !(registered_motion_invocation(s, 0, 3, 0, 1, 0) && bound_recovery_row(s, 0x104c) &&
                       card_attack_ended(m, p, 36, 0xc000)))
      return stop(s, 0x23a010, GH_ACTOR_MOTION_UNSUPPORTED);
    if (p[0x2f6] && !(registered_motion_invocation(s, 0, 0, 0, 1, 0) && bound_recovery_row(s, 0x1054)))
      return stop(s, 0x23a010, GH_ACTOR_MOTION_UNSUPPORTED);
    put(p + 0x54c, 0x40400000);
    s->substate67_stage = p[0x2f6] ? FOLLOW : BIND;
    if (!s->runtime.bindings->solids ||
        gh_collision_solid_set_enabled_001351d8(s->runtime.bindings->solids, &s->runtime.entry->object.view,
                                                0, &pc))
      return stop(s, pc ? pc : 0x1351d8, GH_ACTOR_MOTION_UNSUPPORTED);
  }
  if (s->substate67_stage == BIND) {
    if (!s->substate67_motion.active) {
      p[0x1864] = 0;
      gh_actor_motion_status st = gh_actor_motion_call_open_parameters_002a8578(
          &s->substate67_motion, m, &m->b, word(m->b.resource + 0x1054), word(m->b.resource + 0x1058), 0, 0,
          0, 0);
      if (st)
        return stop(s, 0x2a8578, st);
    }
    gh_actor_motion_status st = gh_actor_motion_call_step_002a8578(&s->substate67_motion);
    if (st)
      return stop(s, s->substate67_motion.frontier ? s->substate67_motion.frontier : 0x2a8578, st);
    p[0x2f6] = 1;
    put_half(p + 0x56e, 15);
    s->substate67_stage = FOLLOW;
  }
  if (s->substate67_stage == FOLLOW) {
    unsigned remaining = half(p + 0x56e);
    if (remaining) {
      if (!s->player || s->player->size < 0x55c || !s->runtime.entry->object.view.alias_f0)
        return stop(s, 0x23a0c8, GH_ACTOR_MOTION_UNSUPPORTED);
      float xyz[3];
      memcpy(xyz, s->runtime.entry->object.view.alias_f0, 12);
      for (unsigned i = 0; i < 3; i++) {
        xyz[i] = add(xyz[i], number(word(s->player->bytes + 0x550 + 4 * i)));
        if (!isfinite(xyz[i]))
          return stop(s, 0x23a0d4, GH_ACTOR_MOTION_UNSUPPORTED);
      }
      put_half(p + 0x56e, remaining - 1);
      memcpy(s->runtime.entry->object.view.alias_f0, xyz, 12);
    }
    s->substate67_stage = SAMPLE;
  }
  if (s->substate67_stage == SAMPLE) {
    int ended = 0;
    if (!s->runtime.bindings->canonical_rate)
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    gh_actor_motion_status st = gh_actor_motion_step_00157c18(m, *s->runtime.bindings->canonical_rate,
                                                              GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (st)
      return stop(s, pc ? pc : 0x157c18, st);
    if (ended)
      enemy_decision(p, 0, 0x6c, 0);
    s->substate67_stage = ROTATE;
  }
  if (s->substate67_stage == ROTATE) {
    if (gh_player_root_rotation_0014f9f0(&s->runtime.entry->object.view, s->runtime.entry->b.work,
                                         GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = TRANSLATE;
  }
  if (s->substate67_stage == TRANSLATE) {
    if (gh_player_root_translation_0014f928(&s->runtime.entry->object.view, s->runtime.entry->b.work,
                                            GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}

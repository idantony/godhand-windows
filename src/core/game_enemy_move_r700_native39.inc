#include "game_enemy_r700_native39.h"
#include "game_om_r700_36a_launch.h"
enum {
  N39_PREPARE = 220,
  N39_BIND,
  N39_INITIAL,
  N39_VOICE,
  N39_WEAPON,
  N39_ADVANCE,
  N39_RETURN,
  N39_ROTATE,
  N39_TRANSLATE,
  N39_FLAGS
};
static unsigned r700_native39_row(unsigned phase)
{
  return phase < 2 ? 0x2330u : phase < 4 ? 0x233cu : 0x2348u;
}
static int r700_native39_pair(const gh_enemy202_move *s)
{
  /*22BD10 issues2330/233C/2348 with either original +4 or +8 SEQ.
  *Use the same typed own-call catalogue as every subsequent handoff. */
  const unsigned row = gh_r700_native_own_call_row(s->runtime.motion);
  return row == 0x2330 || row == 0x233c || row == 0x2348;
}
static int r700_native39_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || s->pending_ai_pc != 0x22bd10 || !r700_native_boss_combat_owner(s, p) || p[0x17c3] ||
      p[0x2f7] > 1)
    return 0;
  if (s->substate67_stage >= N39_RETURN && s->substate67_stage <= N39_FLAGS && r700_native39_pair(s))
    return 1;
  if (half(p + 0x2f4) != 0x3900 || p[0x2f6] > 5)
    return 0;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (c->active && !c->complete) {
    const unsigned row = r700_native39_row(p[0x2f6]);
    return !(p[0x2f6] & 1u) && s->substate67_stage == N39_BIND &&
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion, row,
                                                      row + (heat_category(s) == 5 ? 8u : 4u), 0, 3, 0, 1);
  }
  if (s->substate67_stage >= N39_INITIAL && s->substate67_stage <= N39_ADVANCE)
    return r700_native39_pair(s);
  if (p[0x2f6] & 1u)
    return r700_native39_pair(s);
  return r700_native_handoff_call(s, p);
}
int gh_enemy_r700_native39_sound_request(const gh_actor_model *m, const gh_motion_sound_request *r)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  if (!s || !r || m != s->runtime.motion->b.model || s->runtime.entry != e || r->model != m ||
      r->actor != &e->object.view || r->other_actor || r->part || r->bank != 1 || r->program != 0x23 ||
      r->argument7 || r->argument8 || r->sequence_owner || r->sequence_record_index ||
      r->sequence_surface || memcmp(r->sequence_record, (const uint8_t[12]){0}, 12) ||
      s->substate67_stage != N39_VOICE || !r700_native39_owner(s, e->object.view.bytes))
    return 0;
  const uint8_t *p = e->object.view.bytes;
  return p[0x2f6] == 2 && bound_attack_pair(s, (const uint16_t[]){0x233c}, 1) &&
         completed_registered_motion_call(s, 0, 3, 0);
}
static int r700_native39_return(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->substate67_stage == N39_RETURN && r700_native39_owner(s, p) && half(p + 0x2f4) == 0x3900 &&
         p[0x2f6] == 5 && bound_attack_pair(s, (const uint16_t[]){0x2348}, 1) && p[0x436] == 1 &&
         !s->runtime.motion->step_stage && !s->runtime.motion->sequence_stage &&
         !s->runtime.motion->sequence_pending;
}
/* 22BD10 and 22C1A8 use the same capped player tracking step. */
static gh_actor_motion_status r700_projectile_track_002a7498(gh_enemy202_move *s, uint8_t *p)
{
  gh_enemy_actor *a = s->enemy;
  gh_boot_work *work = a->b.entry.work;
  uint32_t pc = 0;
  float origin[3], target[3], delta;
  const gh_title_player_view *actor = &a->entry.object.view;
  const float rate = number(word(p + 0x5a8)), wrate = number(word((const uint8_t *)work + 0x55c)),
              yaw = number(word(p + 0x104));
  fenv_t env;
  if (!position(actor, origin) || !position(s->player, target) || !isfinite(rate) || !isfinite(wrate) ||
      !isfinite(yaw) || !set_round(&env, FE_TOWARDZERO))
    return stop(s, 0x2a7498, GH_ACTOR_MOTION_UNSUPPORTED);
  const float cap = mul(mul(rate, number(0x3e490fdb)), wrate);
  gh_player_target_status e =
      gh_player_target_angle_002da038(s->elf, s->elf_bytes, origin, target, yaw, cap, &delta, &pc);
  float next = e ? 0 : add(yaw, delta);
  if (fesetenv(&env) || e || gh_id_angle_reference_001f7d48(next, &next))
    return stop(s, pc ? pc : 0x2a7498, GH_ACTOR_MOTION_UNSUPPORTED);
  put(p + 0x104, bits(next));
  return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status advance_r700_native39_0022bd10(gh_enemy202_move *s, uint8_t *p)
{
  if (!r700_native39_owner(s, p))
    return stop(s, 0x22bd10, GH_ACTOR_MOTION_UNSUPPORTED);
  gh_enemy_actor *a = s->enemy;
  gh_actor_motion *m = s->runtime.motion;
  gh_boot_work *work = a->b.entry.work;
  uint32_t pc = 0;
  p[0x186a] = 2;
  put(p + 0x16d0, word(p + 0x16d0) | 0x400u);
  put(p + 0x16d4, word(p + 0x16d4) | 0x400u);
  if (!s->substate67_stage)
    s->substate67_stage = (p[0x2f6] & 1u) ? N39_ADVANCE : N39_PREPARE;
  if (s->substate67_stage == N39_PREPARE) {
    p[0x1864] = 0;
    uint32_t draw;
    if (gh_game_mt_next_0030f348(&a->b.entry.init->random, &draw))
      return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
    p[0x2f7] = (uint8_t)(draw & 1u);
    s->substate67_stage = N39_BIND;
  }
  if (s->substate67_stage == N39_BIND) {
    const unsigned row = r700_native39_row(p[0x2f6]);
    gh_actor_motion_call *c = &s->substate67_motion;
    if (!c->active) {
      const unsigned rank = heat_category(s);
      if (!rank || rank > 5)
        return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
      gh_actor_motion_status st = gh_actor_motion_call_open_parameters_002a8578(
          c, m, &m->b, word(m->b.resource + row), word(m->b.resource + row + (rank == 5 ? 8 : 4)), 0, 3, 0,
          1);
      if (st)
        return stop(s, c->frontier ? c->frontier : 0x2a8578, st);
    }
    gh_actor_motion_status st = gh_actor_motion_call_step_002a8578(c);
    if (st)
      return stop(s, c->frontier ? c->frontier : 0x2a8578, st);
    *c = (gh_actor_motion_call){0};
    s->substate67_stage = N39_INITIAL;
  }
  if (s->substate67_stage == N39_INITIAL) {
    if (p[0x2f6] == 0) {
      put(p + 0x5fc, 0);
      put(p + 0x604, 0x420c0000u);
      put_half(p + 0x568, 1);
      put(p + 0x5f0, 1);
      const unsigned rank = heat_category(s);
      if (!rank || rank > 5)
        return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
      unsigned count = rank == 1 ? 1u : rank == 5 ? 4u : 2u;
      if (rank < 5) {
        uint32_t draw;
        if (gh_game_mt_next_0030f348(&a->b.entry.init->random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        if (draw & 1u)
          count = rank == 1 ? 2u : rank == 2 ? 3u : 4u;
      }
      const int limit = (int8_t)p[0x1869];
      put_half(p + 0x568, (uint16_t)(limit < (int)count ? limit : (int)count));
      p[0x2f6] = 1;
      s->substate67_stage = N39_ADVANCE;
    } else if (p[0x2f6] == 2) {
      put(p + 0x5fc, 0);
      put(p + 0x5f0, 1);
      s->substate67_stage = N39_VOICE;
    } else {
      p[0x2f6] = 5;
      s->substate67_stage = N39_ADVANCE;
    }
  }
  if (s->substate67_stage == N39_VOICE) {
    if (!m->b.sound)
      return stop(s, 0x2cba48, GH_ACTOR_MOTION_UNSUPPORTED);
    const gh_motion_sound_request request = {
        .model = m->b.model, .actor = &a->entry.object.view, .bank = 1, .program = 0x23};
    uint32_t handle;
    const gh_enemy202_move *previous = a->entry.reaction_move;
    a->entry.reaction_move = s;
    gh_actor_motion_status st = m->b.sound(m->b.sound_context, &request, &handle, &pc);
    a->entry.reaction_move = previous;
    if (st)
      return stop(s, pc ? pc : 0x2cba48, st);
    put_half(p + 0x568, (uint16_t)(half(p + 0x568) - 1u));
    s->substate67_stage = N39_WEAPON;
  }
  if (s->substate67_stage == N39_WEAPON) {
    /*22BFD4 requests the real36A before advancing phase. The dedicated
   *26AA30/26BBD0 consumer replaces this exact boundary, never a fake shot. */
    if ((int8_t)p[0x1869] > 0 || s->dagger[0].stage) {
      gh_om_r202_dagger_call *shot = &s->dagger[0];
      if (!s->projectile_factory)
        return stop(s, 0x26aa30, GH_ACTOR_MOTION_UNSUPPORTED);
      if (!shot->stage) {
        const gh_enemy202_move *previous = a->entry.reaction_move;
        a->entry.reaction_move = s;
        gh_actor_motion_status st = gh_om_r700_native36a_0026aa30(&shot->create, s->projectile_factory,
                                                                  &a->entry, &shot->object, &pc);
        a->entry.reaction_move = previous;
        if (st)
          return stop(s, pc ? pc : 0x26aa30, st);
        if (shot->object)
          shot->stage = 1;
      }
      if (shot->object) {
        const gh_enemy202_move *previous = a->entry.reaction_move;
        a->entry.reaction_move = s;
        gh_actor_motion_status st =
            gh_om_r700_native36a_0026bbd0(shot, s->projectile_factory, &a->entry, &pc);
        a->entry.reaction_move = previous;
        if (st)
          return stop(s, pc ? pc : 0x26bbd0, st);
      }
      *shot = (gh_om_r202_dagger_call){0};
    }
    p[0x2f6] = 3;
    s->substate67_stage = N39_ADVANCE;
  }
  if (s->substate67_stage == N39_ADVANCE) {
    if (p[0x2f6] == 1)
      put(p + 0x16d0, word(p + 0x16d0) | 0x800000u);
    gh_actor_motion_status track=r700_projectile_track_002a7498(s,p);
    if(track)return track;
    if (!a->b.canonical_rate)
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    int ended;
    gh_actor_motion_status st =
        gh_actor_motion_step_00157c18(m, *a->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (st)
      return stop(s, pc ? pc : 0x157c18, st);
    if (ended && p[0x2f6] == 1)
      p[0x2f6] = 2;
    else if (ended && p[0x2f6] == 3)
      p[0x2f6] = (int16_t)half(p + 0x568) > 0 ? 2 : 4;
    s->substate67_stage = ended && p[0x2f6] == 5 ? N39_RETURN : N39_ROTATE;
  }
  if (s->substate67_stage == N39_RETURN) {
    gh_actor_motion_status st = choose_after_substate_002705d8(s, p);
    if (st)
      return st;
    s->substate67_stage = N39_ROTATE;
  }
  if (s->substate67_stage == N39_ROTATE) {
    if (gh_player_root_rotation_0014f9f0(&a->entry.object.view, work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = N39_TRANSLATE;
  }
  if (s->substate67_stage == N39_TRANSLATE) {
    if (gh_player_root_translation_0014f928(&a->entry.object.view, work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = N39_FLAGS;
  }
  if (s->substate67_stage == N39_FLAGS) {
    if (half(p + 0x3ac) & 3u)
      put(p + 0x5fc, 1);
    if (word(p + 0x5fc))
      put(p + 0x16d4, word(p + 0x16d4) & ~0x400u);
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}

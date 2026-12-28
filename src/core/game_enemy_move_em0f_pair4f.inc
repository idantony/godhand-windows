/*2367C0: EM0F/EM26's original eight-case captor, paired with PL00 0C.
 * The phase cursor belongs to the original enemy. Native continuation stages
 * only retain incomplete calls within this same frame. */
static gh_actor_motion_status em0f_hold_region_00274e98(gh_enemy202_move *s, uint8_t *p, int *chosen)
{
  *chosen = 0;
  if (s->runtime.entry->b.work->room != 0x700)
    return GH_ACTOR_MOTION_OK;
  gh_scene_at_manager *at = s->scene_jump_at;
  float point[3];
  if (!at || !at->ready || !position(&s->runtime.entry->object.view, point))
    return stop(s, 0x2c2638, GH_ACTOR_MOTION_UNSUPPORTED);
  gh_at_native_unit unit;
  if (gh_scene_at_first_unit_002c30c0(at, &unit))
    return stop(s, 0x2c30c0, GH_ACTOR_MOTION_UNSUPPORTED);
  size_t remaining = gh_scene_at_native_unit_count(at);
  while (unit.bytes) {
    const uint8_t *r = unit.bytes;
    if (!remaining-- || unit.size != 0x9c)
      return stop(s, 0x2c30c8, GH_ACTOR_MOTION_UNSUPPORTED);
    if ((r[0x34] & 1u) && r[0x35] == 12) {
      int inside = 0;
      if (word(r + 0x48))
        return stop(s, 0x2c1d68, GH_ACTOR_MOTION_UNSUPPORTED);
      if (gh_scene_at_region_contains_001f83e8(r + 4, point, &inside))
        return stop(s, 0x1f83e8, GH_ACTOR_MOTION_UNSUPPORTED);
      if (inside) {
        float center[3];
        if (gh_scene_at_center_002c0e78(unit, center))
          return stop(s, 0x2c0e78, GH_ACTOR_MOTION_UNSUPPORTED);
        memcpy(p + 0x580, center, 12);
        memcpy(p + 0x598, r + 0x10, 4);
        enemy_decision(p, 0, 0x88, 0);
        *chosen = 1;
        return GH_ACTOR_MOTION_OK;
      }
    }
    if (gh_scene_at_next_unit_002c30c8(at, unit, &unit))
      return stop(s, 0x2c30c8, GH_ACTOR_MOTION_UNSUPPORTED);
  }
  return GH_ACTOR_MOTION_OK;
}
#include "game_actor_motion_r301_em71_pair.h"
static int em71_escape_follow_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_actor *enemy = s ? s->enemy : NULL;
  const gh_enemy_entry *e = enemy ? &enemy->entry : NULL;
  const gh_actor_motion *m = e ? &enemy->motion.motion : NULL;
  if (!e || !p || e->object.view.size < 0x1978 || m->b.model != &e->initialize.model.model ||
      !e->published || !e->handle || s->runtime.entry != e || s->runtime.motion != m ||
      e->object.view.bytes != p || s->pending_ai_pc != 0x2367c0 || s->substate67_phase != 7 ||
      !s->state71_exit || !p[0x436] || !gh_r301_em71_body_resource(&m->b) ||
      (word(p + 0x2f4) != 0x00074f00u && !(s->substate67_stage == 11 && word(p + 0x2f4) == 0x0d01u)) ||
      p[0x17c3] > 1 || word(p + 0x17b4) != 3 || word(p + 0x17ac) > half(p + 0x548) || word(p + 0x6ec) ||
      word(p + 0x6f0) || word(p + 0x700) || word(p + 0x704) || !bound_recovery_row(s, 0xffc) ||
      !completed_registered_motion_call(s, 0, 3, 0))
    return 0;
  const unsigned rank = heat_category(s), hp = half(p + 0x54a);
  const unsigned debit = hold_escape_damage(rank);
  return rank >= 1 && rank <= 5 && hp && hp < 0x8000 && hp <= half(p + 0x548) &&
         word(p + 0x17ac) == hp + 3u + debit;
}
static gh_actor_motion_status advance_em0f_hold_002367c0(gh_enemy202_move *s, uint8_t *p)
{
  enum {
    HOLD_BIND = 200,
    HOLD_CONFIG,
    HOLD_FOLLOW,
    HOLD_PROMPT,
    HOLD_INPUT,
    HOLD_SAMPLE,
    HOLD_DECIDE,
    HOLD_ROTATE,
    HOLD_TRANSLATE,
    HOLD_ESCAPE,
    HOLD_DONE,
    HOLD_RECOVER
  };
  gh_enemy_actor *enemy = s->enemy;
  gh_actor_motion *motion = s->runtime.motion;
  gh_title_player_view *actor = enemy ? &enemy->entry.object.view : NULL;
  const gh_boot_work *work = s->runtime.entry->b.work;
  uint32_t pc = 0;
  /*2367C0 does not read276468: its hold calls have flags0 even
   *when the real EM71 kept mirror1 from its preceding turn/FEC. */
  const int em71_escape_follow=s->substate67_stage==HOLD_RECOVER&&em71_escape_follow_owner(s,p);
  const int em71_hold = enemy && (gh_r301_em71_pair_source(&enemy->entry, work)||em71_escape_follow);
  if (em71_hold&&!em71_escape_follow) {
    /*236968 selectsFF4/FF8 with the same zero start/blend/flags.
     *The normal100C predecessor may already be released during this bind. */
    /*236AA8/AD0: phase4 owns1004/1008, start0,blend3,flags0. */
    const unsigned em71_row = p[0x2f6] >= 6   ? 0xffcu
                              : p[0x2f6] >= 4 ? 0x1004u
                              : p[0x2f6] >= 2 ? 0xff4u
                                              : 0x100cu;
    const int pending =
        s->substate67_stage == HOLD_BIND && s->substate67_motion.active && !s->substate67_motion.complete &&
        gh_actor_motion_matches_pending_enemy_call(&enemy->entry, &s->substate67_motion, motion, em71_row,
                                                   em71_row + 4, 0, p[0x2f6] >= 4 ? 3u : 0u, 0, 1);
    if (!pending && !gh_r301_em71_pair_lender(&enemy->entry, work))
      return stop(s, 0x236820, GH_ACTOR_MOTION_UNSUPPORTED);
  }
  if (!enemy || s->pending_ai_pc != 0x2367c0 || s->runtime.entry != &enemy->entry ||
      motion != &enemy->motion.motion || s->runtime.timers != &enemy->timers || actor->bytes != p ||
      (!gh_em0f_hold4f_binding(&motion->b)&&!em71_hold) ||
      (!em71_hold&&!registered_stage6_owner(s, p) &&
       /* R101 D68's actual MD3 already passed hold4f_binding above.
        * Its native2367C0 eight-phase table is identical; stage6's
        * room-domain helper must not reject this registered own lender.
        * Full request/stamp/appearance/occurrence/epoch remains in the
        * shared pair certificate, with all live owner/empty-slot/player
        * and solid checks below unchanged. */
       !(gh_r101_em0f_pair_resource(&motion->b) && positive_hp(p) && !p[0x17c3]) &&
       !(s->substate67_phase == 7 && s->state71_exit &&
         (s->substate67_stage == HOLD_ROTATE || s->substate67_stage == HOLD_TRANSLATE) &&
         word(p + 0x2f4) == 0x102u && !half(p + 0x54a) && bound_recovery_row(s, 0xffc) &&
         completed_registered_motion_call(s, 0, 3, 0))) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) || !s->player ||
      !s->player->bytes || s->player->size < GH_TITLE_PLAYER_BYTES ||
      s->player->original_vtable214 != 0x41d220u || word(s->player->bytes + 0x214) != 0x41d220u ||
      !s->player->alias_f0 || !actor->alias_f0 || !s->runtime.bindings->solids || enemy->timers.held ||
      enemy->timers.loose || enemy->timers.room_weapon_handle || enemy->timers.room_weapon_factory ||
      enemy->timers.room_weapon_stage)
    return stop(s, 0x2367c0, GH_ACTOR_MOTION_UNSUPPORTED);
  uint8_t *player = s->player->bytes;
  if (!s->substate67_stage) {
    if (half(p + 0x2f4) != 0x4f00 || p[0x2f6] > 7 || p[0x2f7] ||
        (!em71_hold&&p[0x17c3]) || !positive_hp(p) ||
        (positive_hp(player) && half(player + 0x2f4) != 0xc01 && !(p[0x2f6] >= 4 && !half(player + 0x2f4))))
      return stop(s, 0x2367c0, GH_ACTOR_MOTION_UNSUPPORTED);
    if (!p[0x2f6] && !(bound_recovery_row(s, 0xfec) &&
        completed_registered_motion_call(s, 0, 10, em71_hold?2u*p[0x17c3]:0)))
      return stop(s, 0x236820, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_phase = p[0x2f6];
    s->substate67_stage = !(p[0x2f6] & 1) ? HOLD_BIND : p[0x2f6] < 4 ? HOLD_FOLLOW : HOLD_SAMPLE;
  }
  if (gh_collision_solid_set_enabled_001351d8(s->runtime.bindings->solids, actor, 0, &pc))
    return stop(s, pc ? pc : 0x1351d8, GH_ACTOR_MOTION_UNSUPPORTED);
  if (s->substate67_stage == HOLD_BIND) {
    const unsigned phase = s->substate67_phase;
    const unsigned row = phase == 0 ? 0x100c : phase == 2 ? 0xff4 : phase == 4 ? 0x1004 : 0xffc;
    gh_actor_motion_call *call = &s->substate67_motion;
    if (!call->active) {
      p[0x1864] = 0;
      gh_actor_motion_status status = gh_actor_motion_call_open_parameters_002a8578(
          call, motion, &motion->b, word(motion->b.resource + row), word(motion->b.resource + row + 4), 0,
          phase >= 4 ? 3 : 0, 0, 1);
      if (status)
        return stop(s, call->frontier ? call->frontier : 0x2a8578, status);
    }
    gh_actor_motion_status status = gh_actor_motion_call_step_002a8578(call);
    if (status)
      return stop(s, call->frontier ? call->frontier : 0x2a8578, status);
    *call = (gh_actor_motion_call){0};
    s->substate67_stage = HOLD_CONFIG;
  }
  if (s->substate67_stage == HOLD_CONFIG) {
    if (!s->substate67_phase) {
      const unsigned rank = heat_category(s);
      if (!rank || rank > 5)
        return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
      put_half(p + 0x568, rank == 1 ? 20 : rank == 2 ? 30 : rank == 5 ? 50 : 40);
      put_half(p + 0x56a, 4);
      put_half(p + 0x56e, 15);
    }
    p[0x2f6] = (uint8_t)(s->substate67_phase + 1);
    s->substate67_phase = p[0x2f6];
    s->substate67_stage = p[0x2f6] < 4 ? HOLD_FOLLOW : HOLD_SAMPLE;
  }
  const unsigned phase = s->substate67_phase;
  if (s->substate67_stage == HOLD_FOLLOW) {
    if (phase == 1 || (phase == 3 && (int16_t)half(p + 0x56e) != 0)) {
      float next[3];
      memcpy(next, actor->alias_f0, 12);
      fenv_t env;
      if (!set_round(&env, FE_TOWARDZERO))
        return stop(s, 0x2368c0, GH_ACTOR_MOTION_CALLEE);
      int valid = 1;
      for (unsigned i = 0; i < 3; i++) {
        next[i] = add(next[i], number(word(player + 0x550 + 4 * i)));
        valid &= isfinite(next[i]);
      }
      if (fesetenv(&env) || !valid)
        return stop(s, 0x2368d0, GH_ACTOR_MOTION_UNSUPPORTED);
      memcpy(actor->alias_f0, next, 12);
      if (phase == 3)
        put_half(p + 0x56e, (uint16_t)(half(p + 0x56e) - 1u));
    }
    s->substate67_stage = phase == 1 ? HOLD_SAMPLE : HOLD_PROMPT;
  }
  if (s->substate67_stage == HOLD_PROMPT) {
    const gh_action_set_request request = {.priority = 11, .life = 19, .unknown20 = 16};
    int original;
    unsigned slot;
    if (!s->grab_buttons)
      return stop(s, 0x2db770, GH_ACTOR_MOTION_UNSUPPORTED);
    if (gh_action_button_set_001f7858(s->grab_buttons, &request, &original, &slot, &pc))
      return stop(s, pc ? pc : 0x1f7858, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = HOLD_INPUT;
  }
  if (s->substate67_stage == HOLD_INPUT) {
    const uint32_t pressed = word((const uint8_t *)work + 8);
    put_half(p + 0x568, (uint16_t)(half(p + 0x568) - ((pressed & 0xf0u) ? 1u : 0u) -
                                   ((pressed & 0xf00000u) ? 4u : 0u)));
    s->substate67_stage = phase == 1 ? HOLD_DONE : HOLD_SAMPLE;
  }
  if (s->substate67_stage == HOLD_SAMPLE) {
    put(p + 0x54c, 0x40400000u);
    if (!enemy->b.canonical_rate)
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    int ended;
    gh_actor_motion_status status = gh_actor_motion_step_00157c18(
        motion, *enemy->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (status)
      return stop(s, pc ? pc : 0x157c18, status);
    s->state71_exit = (uint8_t)ended;
    s->substate67_stage = HOLD_DECIDE;
  }
  if (s->substate67_stage == HOLD_DECIDE) {
    if (s->state71_exit) {
      if (phase == 1)
        p[0x2f6] = 2;
      else if (phase == 3) {
        p[0x2f6] = 4;
        if (positive_hp(player))
          player[0x2f6] = 4;
        else
          enemy_decision(player, 2, 0, 0);
      } else if (phase == 5)
        enemy_decision(p, 0, 0x6c, 0);
      else if (phase == 7) {
        const unsigned rank = heat_category(s);
        if (!rank || rank > 5)
          return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
        int hp = (int16_t)half(p + 0x54a) - (int)hold_escape_damage(rank);
        if (hp < 0)
          hp = 0;
        const int maximum = (int16_t)half(p + 0x548);
        put_half(p + 0x54a, (uint16_t)(hp >= maximum ? maximum : hp));
        if (hp <= 0)
          enemy_decision(p, 2, 1, 0);
        else
          s->substate67_stage = HOLD_RECOVER;
      }
    }
    if (s->substate67_stage != HOLD_RECOVER)
      s->substate67_stage = HOLD_ROTATE;
  }
  if (s->substate67_stage == HOLD_RECOVER) {
    /*274E98: room301 returns0 at274EB8;274150 likewise returns0
     *at274174. Dependency271 follows275100's ordinary17C1/timer/
     *distance branch, already implemented by choose_after_knockdown.
     *Keep the real RNG and selected0D/14, never force a successor. */
    if (em71_hold && !em71_escape_follow_owner(s, p))
      return stop(s, 0x274fe8, GH_ACTOR_MOTION_UNSUPPORTED);
    int chosen;
    gh_actor_motion_status status = em0f_hold_region_00274e98(s, p, &chosen);
    if (status)
      return status;
    if (!chosen) {
      status = choose_after_knockdown_00274fe8(s, p);
      if (status)
        return status;
    }
    s->substate67_stage = HOLD_ROTATE;
  }
  if (s->substate67_stage == HOLD_ROTATE) {
    if (gh_player_root_rotation_0014f9f0(actor, work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = HOLD_TRANSLATE;
  }
  if (s->substate67_stage == HOLD_TRANSLATE) {
    if (gh_player_root_translation_0014f928(actor, work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = phase == 1 ? HOLD_PROMPT : phase == 3 ? HOLD_ESCAPE : HOLD_DONE;
  }
  if (s->substate67_stage == HOLD_ESCAPE) {
    if (positive_hp(player) && (int16_t)half(p + 0x568) <= 0){
      p[0x2f6] = player[0x2f6] = 6;
      /*236B38 next binds ownFFC/1000 with start0/blend3/flags0. */
    }
    s->substate67_stage = HOLD_DONE;
  }
  /* Phase1's prompt/input are after root movement, unlike phase3. */
  if (s->substate67_stage == HOLD_PROMPT || s->substate67_stage == HOLD_INPUT) {
    const gh_action_set_request request = {.priority = 11, .life = 19, .unknown20 = 16};
    int original;
    unsigned slot;
    if (s->substate67_stage == HOLD_PROMPT) {
      if (!s->grab_buttons)
        return stop(s, 0x2db770, GH_ACTOR_MOTION_UNSUPPORTED);
      if (gh_action_button_set_001f7858(s->grab_buttons, &request, &original, &slot, &pc))
        return stop(s, pc ? pc : 0x1f7858, GH_ACTOR_MOTION_UNSUPPORTED);
    }
    const uint32_t pressed = word((const uint8_t *)work + 8);
    put_half(p + 0x568, (uint16_t)(half(p + 0x568) - ((pressed & 0xf0u) ? 1u : 0u) -
                                   ((pressed & 0xf00000u) ? 4u : 0u)));
    s->substate67_stage = HOLD_DONE;
  }
  if (s->substate67_stage != HOLD_DONE)
    return stop(s, 0x2367c0, GH_ACTOR_MOTION_UNSUPPORTED);
  s->substate67_stage = 5;
  return advance_state0_tail(s, p);
}

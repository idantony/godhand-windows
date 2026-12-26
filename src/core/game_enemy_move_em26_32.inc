#include "game_actor_motion_em26_32.h"
#include "game_enemy_em26_32.h"
static int em26_32_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->enemy && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == &s->enemy->timers &&
         s->runtime.entry->object.view.bytes == p && gh_em26_32_resource(&s->runtime.motion->b) &&
         registered_own_motion_resource(s) && !invalid_registered_motion_witness(s) && positive_hp(p) &&
         !s->runtime.timers->held && !s->runtime.timers->loose && !s->runtime.timers->room_weapon_handle &&
         !s->runtime.timers->room_weapon_factory;
}
int gh_enemy_em26_32_recovery_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  return s && q && s->pending_ai_pc == 0x22a3f8 && s->substate67_stage == 217 && s->substate67_phase == 4 &&
         m->motion_owner == s->runtime.motion && em26_32_owner(s, m->root.bytes) &&
         word(m->root.bytes + 0x2f4) == 0x43200u && gh_em26_32_row(m->motion_owner) == 0xe1c &&
         q == &s->recovery.sound && q->model == m && q->actor == &e->object.view && !q->part &&
         !q->other_actor && !q->bank && q->program == 0x8c && !q->argument7 && !q->argument8 &&
         !q->sequence_owner && !q->sequence_record_index && !q->sequence_surface &&
         !memcmp(q->sequence_record, (const uint8_t[12]){0}, 12);
}
static gh_actor_motion_status em26_32_turn(gh_enemy202_move *s, uint8_t *p)
{
  float from[3], to[3], turn, heading, yaw;
  uint32_t pc = 0;
  if (!position(&s->runtime.entry->object.view, from) || !position(s->player, to) ||
      !isfinite(number(word(p + 0x5a8))) ||
      gh_player_target_angle_002da038(s->elf, s->elf_bytes, from, to, number(word(p + 0x600)),
                                      mul(number(word(p + 0x5a8)), number(0x3dc90fdbu)), &turn, &pc))
    return stop(s, pc ? pc : 0x2da038, GH_ACTOR_MOTION_UNSUPPORTED);
  if (gh_id_angle_reference_001f7d48(add(number(word(p + 0x600)), turn), &heading) ||
      gh_id_angle_reference_001f7d48(add(number(word(p + 0x104)), turn), &yaw))
    return stop(s, 0x1f7d48, GH_ACTOR_MOTION_UNSUPPORTED);
  put(p + 0x600, bits(heading));
  put(p + 0x104, bits(yaw));
  return GH_ACTOR_MOTION_OK;
}
/* 438840: six original phases; retry stages are local uint8 cursors. */
static gh_actor_motion_status advance_em26_32_0022a3f8(gh_enemy202_move *s, uint8_t *p)
{
  enum { BIND = 210, TURN, SAMPLE, ROTATE = 214, TRANSLATE, GIVE, RECOVERY };
  gh_actor_motion *m = s->runtime.motion;
  const gh_enemy_entry *e = s->runtime.entry;
  const gh_title_player_view *actor = &e->object.view;
  uint32_t pc = 0;
  if (!em26_32_owner(s, p) || !s->player || !s->runtime.hitareas || !s->runtime.bindings->canonical_rate)
    return stop(s, 0x22a3f8, GH_ACTOR_MOTION_UNSUPPORTED);
  if (s->substate67_stage == 5)
    return advance_state0_tail(s, p);
  if (!s->substate67_stage) {
    if (half(p + 0x2f4) != 0x3200 || p[0x2f6] > 5 || p[0x2f7] ||
        (p[0x2f6] ? !gh_em26_32_bound(m) : !completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3])))
      return stop(s, 0x22a3f8, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_phase = p[0x2f6];
    s->substate67_stage = (p[0x2f6] & 1u) ? TURN : BIND;
    p[0x186a] = 2;
    put(p + 0x16d4, word(p + 0x16d4) | 0x400u);
    gh_actor_motion_status rc = enemy_attack_record_contact_00262a10(s, p);
    if (rc)
      return rc;
  }
  const unsigned phase = s->substate67_phase, row = phase < 2 ? 0xe0c : phase < 4 ? 0xe14 : 0xe1c;
  if (phase > 5)
    return stop(s, 0x22a3f8, GH_ACTOR_MOTION_UNSUPPORTED);
  gh_actor_motion_call *c = &s->substate67_motion;
  if (c->active && !c->complete) {
    if (s->substate67_stage != BIND ||
        !gh_actor_motion_matches_pending_enemy_call(e, c, m, row, row + 4, 0, row == 0xe0c ? 10u : 0u,
                                                    2u * p[0x17c3], 1))
      return stop(s, 0x22a3f8, GH_ACTOR_MOTION_UNSUPPORTED);
  } else if (s->substate67_stage != BIND && gh_em26_32_row(m) != row)
    return stop(s, 0x22a3f8, GH_ACTOR_MOTION_UNSUPPORTED);
  if (s->substate67_stage == BIND) {
    if (c->active && c->complete &&
        (c->motion_offset != word(e->resource.bytes + row) ||
         c->candidate_offset != word(e->resource.bytes + row + 4)))
      memset(c, 0, sizeof(*c));
    if (!c->active) {
      if (phase && gh_em26_32_row(m) != (phase == 2 ? 0xe0cu : 0xe14u))
        return stop(s, 0x22a3f8, GH_ACTOR_MOTION_UNSUPPORTED);
      if (!phase)
        p[0x1864] = 0;
      gh_actor_motion_status rc = gh_actor_motion_call_open_parameters_002a8578(
          c, m, &m->b, word(e->resource.bytes + row), word(e->resource.bytes + row + 4), 0,
          row == 0xe0c ? 10u : 0u, 2u * p[0x17c3], 1);
      if (rc)
        return stop(s, c->frontier ? c->frontier : 0x2a8578, rc);
    }
    gh_actor_motion_status rc = gh_actor_motion_call_step_002a8578(c);
    if (rc)
      return stop(s, c->frontier ? c->frontier : 0x2a8578, rc);
    if (!phase) {
      stamp19_attack_parameters(p, 5, 0x23, 0x3d);
      for (unsigned at = 0x1870; at <= 0x1884; at += 0x14) {
        put(p + at + 12, 0);
        put_half(p + at + 16, 0xf0);
      }
      put(p + 0x5fc, 0);
      put(p + 0x600, word(p + 0x104));
    } else if (phase == 2) {
      const unsigned rank = heat_category(s);
      static const uint8_t repeats[] = {5, 6, 7, 7, 8};
      if (!rank || rank > 5)
        return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
      put_half(p + 0x568, repeats[rank - 1]);
    } else {
      put(p + 0x5f4, 0);
      put(p + 0x5b4, 99999);
      for (unsigned at = 0x5d0; at <= 0x5d8; at += 4)
        put(p + at, 0x47c34ff3u);
      s->substate67_stage = RECOVERY;
    }
    if (phase != 4) {
      ++p[0x2f6];
      s->substate67_phase = p[0x2f6];
      s->substate67_stage = TURN;
    }
  }
  if (s->substate67_stage == RECOVERY) {
    int triggered = 0;
    const gh_enemy202_move *old = s->enemy->entry.reaction_move;
    s->enemy->entry.reaction_move = s;
    gh_actor_motion_status rc =
        gh_enemy_recovery_0026f120(&s->recovery, actor, m->b.model, m->b.sound, m->b.sound_context,
                                   &e->b.init->random, &triggered, &pc);
    s->enemy->entry.reaction_move = old;
    if (rc)
      return stop(s, pc ? pc : 0x26f120, rc);
    if (!triggered)
      return stop(s, 0x26f120, GH_ACTOR_MOTION_UNSUPPORTED);
    ++p[0x2f6];
    s->substate67_phase = p[0x2f6];
    s->substate67_stage = TURN;
  }
  if (s->substate67_stage == TURN) {
    const unsigned current = s->substate67_phase;
    if (current == 1 || (current == 3 && number(word(p + 0x618)) > 9.0f)) {
      gh_actor_motion_status rc = em26_32_turn(s, p);
      if (rc)
        return rc;
    }
    if (current == 3 && p[0x1864] && (int16_t)half(p + 0x568) >= 2)
      put_half(p + 0x568, 1);
    s->substate67_stage = SAMPLE;
  }
  if (s->substate67_stage == SAMPLE) {
    int ended = 0;
    gh_actor_motion_status rc = gh_actor_motion_step_00157c18(m, *s->runtime.bindings->canonical_rate,
                                                              GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (rc)
      return stop(s, pc ? pc : 0x157c18, rc);
    if (s->substate67_phase == 1 && ended)
      ++p[0x2f6];
    else if (s->substate67_phase == 3) {
      if (ended) {
        if ((int16_t)half(p + 0x568))
          put_half(p + 0x568, (uint16_t)(half(p + 0x568) - 1u));
        else
          p[0x2f6] = 4;
      }
      if (e->b.init->enemies[0x53d] || e->b.init->enemies[0x53c])
        p[0x2f6] = 4;
    } else if (s->substate67_phase == 5 && ended) {
      /*270C78 default226 publishes the original stunned selector0F.*/
      p[0x2f4] = 1;
      p[0x2f5] = 0x0f;
      p[0x2f6] = p[0x2f7] = 0;
    }
    s->substate67_stage = ROTATE;
  }
  if (s->substate67_stage == ROTATE) {
    if (gh_player_root_rotation_0014f9f0(actor, e->b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = TRANSLATE;
  }
  if (s->substate67_stage == TRANSLATE) {
    if (s->substate67_phase == 3) {
      const unsigned rank = heat_category(s);
      if (!rank || rank > 5)
        return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
      put(p + 0x330, 0);
      put(p + 0x334, 0);
      put(p + 0x338, bits(mul(number(rank == 5 ? 0x3e4ccccdu : 0x3e19999au), number(word(p + 0x5a8)))));
      if (gh_player_root_heading_translation_0014fa60(actor, e->b.work, number(word(p + 0x600)), 1,
                                                      GH_STATIC_BINARY32_REFERENCE, &pc))
        return stop(s, pc ? pc : 0x14fa60, GH_ACTOR_MOTION_UNSUPPORTED);
    } else if (gh_player_root_translation_0014f928(actor, e->b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = GIVE;
  }
  if (s->substate67_stage == GIVE) {
    gh_actor_motion_status rc = gh_enemy_attack_area_00260b30(s);
    if (rc)
      return rc;
    if (half(p + 0x3ac) & 3u)
      put(p + 0x5fc, 1);
    if (word(p + 0x5fc))
      put(p + 0x16d4, word(p + 0x16d4) & ~0x400u);
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}

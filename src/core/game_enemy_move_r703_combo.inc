/*437980[21F-200] ->22116C. Exact ownMD0 combo3550/3570. */
static int r703_em1f_combo_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_entry *e = s ? s->runtime.entry : NULL;
  if (!e || !s->enemy || s->pending_ai_pc != 0x21fd50 || !e->b.work || e->b.work->room != 0x703 ||
      e->request.object_kind != 0x21f || !gh_enemy_stage7_is_cem00_entry(&e->request, 0x703) ||
      word(p + 0x564) != 0x21f || !registered_stage6_owner(s, p) || e->initialize.model.occurrence ||
      e->resource.file_extent != 1312256u || !positive_hp(p) || p[0x17c3] > 1 || p[0x2f7] ||
      word(p + 0x6ec) || word(p + 0x6f0) || word(p + 0x704) || s->runtime.timers->held ||
      s->runtime.timers->loose || s->runtime.timers->room_weapon_handle ||
      !e->initialize.effect_bank.bytes || !e->initialize.second_effect_bank.bytes)
    return 0;
  const unsigned row = s->reaction_resource_offset, delta = s->substate67_phase;
  if (s->substate67_stage == 200 && s->substate67_motion.active)
    return (row == 0x3550 || row == 0x3570) && (delta == 4 || delta == 8) &&
           gh_actor_motion_matches_pending_enemy_call(e, &s->substate67_motion, s->runtime.motion, row,
                                                      row + delta, 0, 10, 2u * p[0x17c3], 1);
  if (completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
      bound_attack_pair(s, (const uint16_t[]){0x3550, 0x3570}, 2))
    return 1;
  return word(p + 0x2f4) == 0x1600 && !s->substate67_stage &&
         completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
         /*2147D0 can choose15/16 before its sidestep MOT ends. The
          * original343C/3444 C1 remains the caller until this bind. */
         (bound_recovery_row(s, 0x3418) || bound_recovery_row(s, 0x3420) || bound_recovery_row(s, 0x3430) ||
          bound_recovery_row(s, 0x343c) || bound_recovery_row(s, 0x3444));
}
static unsigned r703_em1f_combo_group(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r703_em1f_combo_owner(s, p) || !completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]))
    return 0;
  const gh_object_view *r = &s->runtime.entry->resource;
  const gh_actor_motion *m = s->runtime.motion;
  const unsigned row = s->reaction_resource_offset, delta = s->substate67_phase;
  if ((row != 0x3550 && row != 0x3570) || (delta != 4 && delta != 8) ||
      m->motion.offset != word(r->bytes + row) || m->sequence_offset != word(r->bytes + row + delta))
    return 0;
  return (row == 0x3550 ? 12u : 17u) + (delta == 8);
}
static gh_actor_motion_status r703_em1f_combo_effect(gh_enemy202_move *s, uint8_t *p)
{
  gh_effect_create_call *c = &s->death_effect_create;
  const gh_enemy_move_actor *r = &s->runtime;
  gh_effect_create_bindings b = s->impact_bindings;
  b.model = r->motion->b.model;
  const unsigned group = r703_em1f_combo_group(s, p);
  if (!group || !b.storage.effects || b.work != r->entry->b.work || b.random != &r->entry->b.init->random)
    return stop(s, 0x2a8608, GH_ACTOR_MOTION_UNSUPPORTED);
  if (!c->active) {
    const gh_effect_create_request q = {
        .bank = 0x77, .index = group, .actor = &r->entry->object.view, .mode = 0, .selector = -1};
    if (gh_effect_create_begin(c, &q))
      return stop(s, 0x2a8608, GH_ACTOR_MOTION_UNSUPPORTED);
    put(p + 0x574, 2);
    put_half(p + 0x570, 0);
    c->configuration_model = b.model;
    c->configuration_nested_scale = (half(p + 0x434) & 2u) ? word(p + 0x114) : 0x3f800000u;
    c->configuration_nested_flags = (half(p + 0x434) & 2u) ? 0x80u : 0;
  }
  r->entry->reaction_move = s;
  const int valid = gh_enemy_r703_attack_effect_request(b.model, c);
  const gh_effect_status st = valid ? gh_game_effect_create_00306528(c, &b) : GH_EFFECT_UNSUPPORTED;
  r->entry->reaction_move = NULL;
  return st || !c->complete ? stop(s, c->frontier ? c->frontier : 0x2a8608, GH_ACTOR_MOTION_UNSUPPORTED)
                            : GH_ACTOR_MOTION_OK;
}

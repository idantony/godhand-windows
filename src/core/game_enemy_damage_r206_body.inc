/* 240734 calls262750(mode2): authored Give2E/power1 is published by
 * the falling actor, and cEm00::Take20A178 applies it to other enemies.
 * Keep the actual Take ledger and both live native resource owners. */
static int r206_jump_body_take(const gh_enemy_actor *enemy, const gh_hitarea_object *body,
                               const gh_title_player_view *source)
{
  if (!enemy || !source || source == &enemy->entry.object.view)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const uint8_t *p = e->object.view.bytes;
  gh_title_player_view *owner = NULL;
  const gh_title_player_view *last = NULL;
  if (!e->b.work || e->b.work->room != 0x206 || !p || e->object.view.size < 0x1944 ||
      !gh_enemy_is_cem00_placement(&e->request, 0x206) || e->request.object_kind != 0x20c ||
      (e->request.dependency_kind != 0x201 && e->request.dependency_kind != 0x21a) ||
      half(p + 0x2fe) != 0x20c || word(p + 0x564) != e->request.dependency_kind ||
      !gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model) ||
      !owned_reaction_invocation(enemy) || !enemy->hitareas.created[0] ||
      body != &enemy->hitareas.units[0] || !body->bytes || body->size < 0x64 || body->fallback ||
      body->group != 2 || body->state != e->b.init || word(body->bytes + 0x40) != UINT32_MAX ||
      word(body->bytes + 0x44) != 0x002e0000u || word(body->bytes + 0x4c) != 1 ||
      word(body->bytes + 0x60) != 3 || gh_hitarea_object_actor(body, &owner) || owner != &e->object.view ||
      gh_hitarea_object_last_hit_actor(body, &last) || last != source || !source->bytes ||
      source->size < 0x1944 || source->original_vtable214 != 0x4479c8 ||
      word(source->bytes + 0x214) != 0x4479c8 || half(source->bytes + 0x2fe) != 0x20c ||
      word(source->bytes + 0x564) != 0x205 || half(source->bytes + 0x2f4) != 0x7500 ||
      source->bytes[0x2f6] < 1 || source->bytes[0x2f6] > 2 || source->bytes[0x2f7] ||
      !(word(source->bytes + 0x16d0) & 0x1000u))
    return 0;
  const gh_enemy_entry *sender = registered_body_sender(e, source);
  if (!sender || sender == e || sender->request.object_kind != 0x20c ||
      sender->request.dependency_kind != 0x205 || !gh_enemy_is_cem00_placement(&sender->request, 0x206) ||
      !gh_enemy_entry_model_has_registered_resource(&sender->initialize.model.model) ||
      !sender->resource.file_extent_known || sender->resource.file_extent < 0x15c4)
    return 0;
  const gh_actor_motion *m = sender->initialize.model.model.motion_owner;
  return m && registered_reaction_invocation(sender, m, 2) && m->blend_frames == 3 &&
         source->bytes[0x17c3] <= 1 && m->flags == 2u * source->bytes[0x17c3] &&
         m->motion.offset == word(sender->resource.bytes + 0x15bc) &&
         m->sequence_offset == word(sender->resource.bytes + 0x15c0) && !m->step_stage &&
         !m->sequence_stage && !m->sequence_pending;
}

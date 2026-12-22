/* 240734 calls262750(mode2): authored Give2E/power1 is published by
 * the falling actor, and cEm00::Take20A178 applies it to other enemies.
 * Keep the actual Take ledger and both live native resource owners. */
/* Both actors use 240734. TXE can change the live dependency on
 * the EM42 page, so the model kind alone cannot identify the pair. */
static unsigned r607_contact_row(const gh_enemy_entry *e)
{
  /* The same original240734 bodyGive2E/power1 is issued by R600's
   * authored MD0 jumpers; select by their retained runtime identity. */
  if (e && e->initialize.model.model.motion_owner &&
      gh_r600_reinforcement_binding(&e->initialize.model.model.motion_owner->b)) {
    const unsigned dep = word(e->object.view.bytes + 0x564);
    return dep == 0x201 ? 0x104u : dep == 0x22c ? 0x110cu : 0u;
  }
  if (!e || !e->b.work || e->b.work->room != 0x607 || e->request.object_kind != 0x242 ||
      !gh_enemy_stage6_is_cem00_entry(&e->request, 0x607))
    return 0;
  const uint8_t *p = e->object.view.bytes;
  unsigned txe = 0;
  uint32_t dep = e->request.dependency_kind;
  gh_enemy_texture_exchange_selection_002082c0(dep, e->request.dependency_flags, &txe, &dep);
  if (!p || e->object.view.size < 0x1944 || half(p + 0x2fe) != 0x242 ||
      half(p + 0x640) != e->request.entry_number || word(p + 0x564) != dep ||
      word(p + 0x164c) != e->request.dependency_flags || p[0x1650] != e->request.appearance)
    return 0;
  switch (dep) {
  case 0x206:
    return 0x15bc;
  case 0x21a:
  case 0x22c:
  case 0x24d:
    return 0x110c;
  case 0x201:
  case 0x228:
  case 0x242:
  case 0x243:
    return 0x104;
  default:
    return 0;
  }
}
static int r206_jump_body_take(const gh_enemy_actor *enemy, const gh_hitarea_object *body,
                               const gh_title_player_view *source)
{
  if (!enemy || !source || source == &enemy->entry.object.view)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const uint8_t *p = e->object.view.bytes;
  gh_title_player_view *owner = NULL;
  const gh_title_player_view *last = NULL;
  const unsigned receiver_row=r607_contact_row(e);
  if (!e->b.work || !p || e->object.view.size < 0x1944 ||
      (!receiver_row && (e->b.work->room != 0x206 ||
      !gh_enemy_is_cem00_placement(&e->request, 0x206) || e->request.object_kind != 0x20c ||
      (e->request.dependency_kind != 0x201 && e->request.dependency_kind != 0x21a) ||
      half(p + 0x2fe) != 0x20c || word(p + 0x564) != e->request.dependency_kind)) ||
      !gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model) ||
      !owned_reaction_invocation(enemy) || !enemy->hitareas.created[0] ||
      body != &enemy->hitareas.units[0] || !body->bytes || body->size < 0x64 || body->fallback ||
      body->group != 2 || body->state != e->b.init || word(body->bytes + 0x40) != UINT32_MAX ||
      word(body->bytes + 0x44) != 0x002e0000u || word(body->bytes + 0x4c) != 1 ||
      word(body->bytes + 0x60) != 3 || gh_hitarea_object_actor(body, &owner) || owner != &e->object.view ||
      gh_hitarea_object_last_hit_actor(body, &last) || last != source || !source->bytes ||
      source->size < 0x1944 || source->original_vtable214 != 0x4479c8 ||
      word(source->bytes + 0x214) != 0x4479c8 || (!receiver_row && (half(source->bytes + 0x2fe) != 0x20c ||
      word(source->bytes + 0x564) != 0x205)) || half(source->bytes + 0x2f4) != 0x7500 ||
      source->bytes[0x2f6] < 1 || source->bytes[0x2f6] > 2 || source->bytes[0x2f7] ||
      !(word(source->bytes + 0x16d0) & 0x1000u))
    return 0;
  const gh_enemy_entry *sender = registered_body_sender(e, source);
  const unsigned row=receiver_row?r607_contact_row(sender):0x15bc;
  if (!sender || sender == e || !row || (!receiver_row && (sender->request.object_kind != 0x20c ||
      sender->request.dependency_kind != 0x205 || !gh_enemy_is_cem00_placement(&sender->request, 0x206))) ||
      !gh_enemy_entry_model_has_registered_resource(&sender->initialize.model.model) ||
      !sender->resource.file_extent_known || sender->resource.file_extent < row+8)
    return 0;
  const gh_actor_motion *m = sender->initialize.model.model.motion_owner;
  return m && registered_reaction_invocation(sender, m, 2) && m->blend_frames == 3 &&
         source->bytes[0x17c3] <= 1 && m->flags == 2u * source->bytes[0x17c3] &&
         m->motion.offset == word(sender->resource.bytes + row) &&
         m->sequence_offset == word(sender->resource.bytes + row+4) && !m->step_stage &&
         !m->sequence_stage && !m->sequence_pending;
}

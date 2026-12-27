/* Existing native slots only:290770/2908C0 unpublish the living
 *EM01 carrier before freeing it. This grants no new effect request. */
static int r200_marked_attack_owner(const gh_actor_model *model, const gh_title_player_view *actor,
                                    unsigned member)
{
  if (member && member != 0x2b && member != 0x2c && member != 0x46 && member != 0x5a)
    return 0;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!e || !model->work || model->work->room != 0x200 || e->published ||
      !gh_enemy_entry_model_has_marked_resource(model) || !gh_enemy201_is_r200_entry(&e->request, 0x200) ||
      (e->request.dependency_kind != 0x200 && e->request.dependency_kind != 0x201 &&
       (member || (e->request.dependency_kind != 0x202 && e->request.dependency_kind != 0x21a &&
                   e->request.dependency_kind != 0x20c))) ||
      model != &e->initialize.model.model || model->native_identity != model || !model->ready ||
      !model->parts_ready || actor != &e->object.view || !actor->bytes || actor->size < 0x1978 ||
      model->root.bytes != actor->bytes || model->root.size != actor->size ||
      model->root.alias_f0 != actor->alias_f0 || model->work != e->b.work || model->pools != e->b.pools ||
      !e->handle || actor->original_vtable214 != 0x4479c8 || w(actor->bytes + 0x214) != 0x4479c8 ||
      (w(actor->bytes + 0x250) & 0xe0000002u) != 0xe0000002u || (int16_t)h(actor->bytes + 0x54a) <= 0 ||
      h(actor->bytes + 0x2fe) != 0x201 || h(actor->bytes + 0x640) != e->request.entry_number ||
      actor->bytes[0x1651] != e->request.entry_number || actor->bytes[0x1650] != e->request.appearance ||
      w(actor->bytes + 0x1648) != e->request.dependency_kind ||
      w(actor->bytes + 0x164c) != e->request.dependency_flags ||
      !gh_enemy_placement_flags_match(e->request.flags, w(actor->bytes + 0x1644)) ||
      e->resource.kind != 0x201 || e->resource.file_extent != 5101120u ||
      e->initialize.model.resource != e->resource.bytes)
    return 0;
  unsigned runtime = e->request.dependency_kind;
  if (e->request.dependency_flags & 1u)
    runtime += 0x27;
  return w(actor->bytes + 0x564) == runtime;
}
/* A serial/record match proves the original emitter even if its own
 *actor links were already cleared by the destroy pass. Keep the exact
 *EST row and the existing typed ESP certificate across actor retirement. */
static int r200_marked_attack_esp(const gh_game_effects *e, const gh_effect_esp_view *v,
                                  const gh_actor_model *model, const gh_title_player_view *actor)
{
  if (!e || !e->native || e->native->owner != e || !v || !v->payload || v->payload_size != 0x400 ||
      !v->record.bytes || v->record.size != 0x2f0 || v->actor != actor || v->selector != actor)
    return 0;
  const unsigned member = w(v->payload + 0x23a) >> 16;
  if ((w(v->payload + 0x23a) & 65535u) != 0x58 || !r200_marked_attack_owner(model, actor, member) ||
      !r200_attack_row(e, member, v->record) || v->type != v->record.bytes[0x133] ||
      (v->type != 0x12 && v->type != 9 && v->type != 0x1a))
    return 0;
  const uintptr_t base = (uintptr_t)e->native->esp, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 1024u * 0x400u || (at - base) % 0x400u)
    return 0;
  const unsigned slot = (unsigned)((at - base) / 0x400u);
  const esp_metadata *m = e->native->esps + slot;
  if (!m->associated || !m->initialized || m->quiesced || m->serial != v->serial || m->type != v->type ||
      m->actor != actor || m->selector != actor || m->record.bytes != v->record.bytes ||
      (m->r200_attack_member && m->r200_attack_member != member) || !m->emitter_serial ||
      m->emitter_slot >= 256 ||
      !(w(e->native->esp + 0x100000 + (slot >> 5) * 4) & (UINT32_C(0x80000000) >> (slot & 31))))
    return 0;
  const unsigned source = m->emitter_slot, off = (source >> 5) * 4;
  const uint32_t bit = UINT32_C(0x80000000) >> (source & 31);
  const emitter_metadata *origin = e->native->slots + source;
  const uint8_t *x = e->native->emitters + (size_t)source * 0x260;
  return origin->associated && origin->initialized && origin->serial == m->emitter_serial &&
         origin->record == m->record.bytes && (!origin->actor || origin->actor == actor) &&
         (!origin->selector || origin->selector == actor) && (!origin->model || origin->model == model) &&
         (w(e->native->emitters + 0x26000 + off) & bit) &&
         ((w(e->native->emitters + 0x26020 + off) | w(e->native->emitters + 0x26040 + off)) & bit) &&
         w(x + 0xf0) == 0x44fd58u && (w(x + 0x114) & 0x40000000u) &&
         w(x + 0x18c) == ((uint32_t)member << 16 | 0x58u) && !w(x + 4) && !w(x + 8) && !w(x + 0x10);
}

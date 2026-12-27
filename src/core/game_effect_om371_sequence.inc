/* OM371's authored Run dust and stumble group. Birth is signed by the
 * real1B1C78 queue. Retained particles use resource/part epochs, not live C1. */
static int om371_effect_record(const gh_game_effects *e, uint32_t profile, gh_effect_view row)
{
  unsigned bank = profile & 0xffffu, index = profile >> 16;
  if (!row.bytes || row.size != 0x2f0 || !((!bank && index == 0x54) || (bank == 1 && index == 1)))
    return 0;
  gh_effect_view est;
  if (lookup_est(e, bank, index, &est) || !est.bytes || w(est.bytes) != 0x545345u ||
      w(est.bytes + 4) != (!bank ? 1u : 7u) || est.size < 16 + (size_t)w(est.bytes + 4) * 0x2f0)
    return 0;
  for (unsigned i = 0; i < w(est.bytes + 4); i++)
    if (row.bytes == est.bytes + 16 + (size_t)i * 0x2f0)
      return gh_om371_sequence_row(bank, index, i, row.bytes, row.size);
  return 0;
}
static int om371_captured_owner(const object_effect_owner *c, const gh_object_source_witness *source,
                                const gh_actor_model *model, const gh_title_player_view *actor)
{
  if (!c || !source || !model || !actor || c->model != model || !c->handle || c->pools != model->pools)
    return 0;
  const gh_om_factory *f = NULL;
  const gh_om_object *o = gh_om371_registered_owner(model, &f);
  return o && f == c->factory && o->handle == c->handle && actor == &o->view &&
         source->owner == o->resource.source.owner &&
         source->owner_identity == o->resource.source.owner_identity &&
         source->generation == o->resource.source.generation && source->kind == o->resource.source.kind &&
         source->bytes == o->resource.source.bytes &&
         !gh_game_objects_validate_source(o->resource_manager, source, o->resource.bytes,
                                          o->resource.file_extent);
}
static int om371_mode(uint32_t profile, uint32_t mode)
{
  return profile == 0x00540000u ? mode == 1 : profile == 0x00010001u && mode == UINT32_MAX;
}
static int om371_emitter_bound(const gh_game_effects *e, const gh_effect_emitter_view *v)
{
  if (!e || !e->native || e->native->owner != e || !v || !v->initialized || !v->payload ||
      v->payload_size != 0x260 || !v->actor || v->actor != v->selector || !v->model || !v->part ||
      !om371_mode(w(v->payload + 0x18c), w(v->payload + 0x110)) || v->payload[0x1ec] != 0xff ||
      w(v->payload + 0x1e8) || !om371_effect_record(e, w(v->payload + 0x18c), v->record))
    return 0;
  const uintptr_t base = (uintptr_t)e->native->emitters, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 256u * 0x260u || (at - base) % 0x260u)
    return 0;
  const unsigned slot = (unsigned)((at - base) / 0x260u);
  const emitter_metadata *m = e->native->slots + slot;
  unsigned part = v->record.bytes[0xbe];
  return m->associated && m->initialized && !m->quiesced && m->serial == v->serial &&
         m->record == v->record.bytes && m->actor == v->actor && m->selector == v->selector &&
         m->model == v->model && m->part_index == part && part < v->model->part_count &&
         v->part == v->model->parts + part && m->part_handle == v->part->handle &&
         om371_captured_owner(&m->object, &m->source, v->model, v->actor) &&
         (w(e->native->emitters + 0x26000 + (slot >> 5) * 4) & (UINT32_C(0x80000000) >> (slot & 31))) != 0;
}
/* The original unlinked ESP1A already owns world XYZ. Its emitter may
 * be gone/reused, so provenance is the captured ESP serial/row and final
 * display receipt, never the current contents of the old emitter slot. */
static int om371_retired_run_particle_bound(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  if (!e || !e->native || e->native->owner != e || !v || !v->payload || v->payload_size != 0x400 ||
      v->creator_identity != e->native->identity || v->actor || v->selector || !v->initialized ||
      v->type != 0x1a || !v->retired_actor.valid || w(v->payload + 0x23a) != 0x00540000u ||
      w(v->payload + 0x10c) != 1 || !om371_effect_record(e, 0x00540000u, v->record))
    return 0;
  const uintptr_t base = (uintptr_t)e->native->esp, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 1024u * 0x400u || (at - base) % 0x400u)
    return 0;
  const unsigned slot = (unsigned)((at - base) / 0x400u);
  const esp_metadata *m = e->native->esps + slot;
  return m->associated && m->initialized && !m->quiesced && m->serial == v->serial && m->type == v->type &&
         m->record.bytes == v->record.bytes && m->record.size == v->record.size &&
         m->object_profile == 0x00540000u && !m->actor && !m->selector && !m->object.handle &&
         !m->object.model && !m->object.factory && !m->source.owner && !m->source.bytes && !m->light_part &&
         !m->heat_model && m->retired_actor.valid &&
         (m->retired_actor.flags & 0xe0000002u) == 0xe0000002u &&
         m->retired_actor.flags == v->retired_actor.flags && m->emitter_serial && m->emitter_slot < 256 &&
         m->parent_emitter == -1 && !m->parent_serial && m->previous == -1 && m->next == -1 &&
         m->target120_known_null && !w(v->payload + 4) && !w(v->payload + 8) && !w(v->payload + 0xc) &&
         !w(v->payload + 0x10) && !w(v->payload + 0x114) && !w(v->payload + 0x120) &&
         (w(e->native->esp + 0x100000 + (slot >> 5) * 4) & (UINT32_C(0x80000000) >> (slot & 31))) != 0;
}
static int om371_particle_bound(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  if (om371_retired_run_particle_bound(e, v))
    return 1;
  if (!e || !e->native || e->native->owner != e || !v || !v->payload || v->payload_size != 0x400 ||
      !v->actor || v->actor != v->selector || !v->record.bytes || v->record.size != 0x2f0 ||
      (v->type != 0 && v->type != 0x18 && v->type != 0x1a) || v->type != v->record.bytes[0x133])
    return 0;
  const uintptr_t base = (uintptr_t)e->native->esp, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 1024u * 0x400u || (at - base) % 0x400u)
    return 0;
  const unsigned slot = (unsigned)((at - base) / 0x400u);
  const esp_metadata *m = e->native->esps + slot;
  return m->associated && !m->quiesced && m->serial == v->serial && m->record.bytes == v->record.bytes &&
         m->record.size == v->record.size && m->actor == v->actor && m->selector == v->selector &&
         m->type == v->type && m->object_profile == w(v->payload + 0x23a) &&
         om371_mode(m->object_profile, w(v->payload + 0x10c)) &&
         om371_effect_record(e, m->object_profile, v->record) &&
         om371_captured_owner(&m->object, &m->source, m->object.model, v->actor) &&
         (w(e->native->esp + 0x100000 + (slot >> 5) * 4) & (UINT32_C(0x80000000) >> (slot & 31))) != 0;
}

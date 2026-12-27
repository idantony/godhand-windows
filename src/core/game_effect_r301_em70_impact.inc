/* Original1B95BC and type6's1BA420: C8:3 at the copied impactXYZ.
 *World rows retain the EM70 DAT epoch, not a projectile already retired. */
static int r301_em70_c803_source(const gh_object_source_witness *source, gh_effect_view row)
{
  static const uint64_t hashes[] = {UINT64_C(0x120832a67de74538), UINT64_C(0x0900bdcfa9b1bb75),
                                    UINT64_C(0x2e790753fe1cdb1e), UINT64_C(0xc9c4f1e1475b8a6d),
                                    UINT64_C(0x951cc1ca2523ba6e), UINT64_C(0x0dffdd88b42b1aeb),
                                    UINT64_C(0x3f9a3afd57e1a3c2), UINT64_C(0x5969b40435943cbc)};
  if (!source || !source->owner || source->kind != 0x270 || !source->bytes || source->size < 5085312u ||
      gh_game_objects_validate_source(source->owner, source, source->bytes, 5085312u) || !row.bytes ||
      row.size != 0x2f0)
    return 0;
  for (unsigned i = 0; i < 8; ++i)
    if (row.bytes == source->bytes + 0x4991e0u + i * 0x2f0u) {
      uint64_t hash = UINT64_C(0xcbf29ce484222325);
      for (unsigned j = 0; j < 0x2f0; ++j)
        hash = (hash ^ row.bytes[j]) * UINT64_C(0x100000001b3);
      return hash == hashes[i];
    }
  return 0;
}
static const gh_om3be_state *r301_em70_c803_request(const gh_effect_create_call *c,
                                                    const gh_effect_create_bindings *b)
{
  if (!c || !b || !b->model || !b->work || b->work != b->model->work || b->work->room != 0x301 ||
      c->request.bank != 0xc8 || c->request.index != 3 || c->request.actor || c->attachment_selector ||
      c->request.mode != -1 || c->request.selector != -1 || !c->configuration_positioned ||
      c->configuration_model || c->configuration_nested_scale || c->configuration_scale_explicit ||
      !gh_om3be_r301_em70_impact_request(b->model, c))
    return NULL;
  const gh_om_object *o = gh_om3be_r301_em70_registered_owner(b->model, NULL);
  return o ? (const gh_om3be_state *)o->initialization : NULL;
}
static int r301_em70_c803_emitter(const gh_game_effects *e, const gh_effect_emitter_view *v)
{
  if (!e || !e->native || e->native->owner != e || !v || v->creator != e ||
      v->creator_identity != e->native->identity || !v->initialized || !v->payload ||
      v->payload_size != 0x260 || v->actor || v->selector || v->model || v->part ||
      w(v->payload + 0x18c) != 0x000300c8u || w(v->payload + 0x110) != UINT32_MAX)
    return 0;
  uintptr_t base = (uintptr_t)e->native->emitters, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 256u * 0x260u || (at - base) % 0x260u)
    return 0;
  const unsigned slot = (unsigned)((at - base) / 0x260u);
  const emitter_metadata *m = e->native->slots + slot;
  return m->r301_em70_impact && m->associated && m->initialized && !m->quiesced && m->serial == v->serial &&
         m->record == v->record.bytes && !m->actor && !m->selector && !m->model && !m->object.handle &&
         r301_em70_c803_source(&m->source, v->record) &&
         (w(e->native->emitters + 0x26000 + (slot >> 5) * 4) & (UINT32_C(0x80000000) >> (slot & 31)));
}
static int r301_em70_c803_esp(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  if (!e || !e->native || e->native->owner != e || !v || !v->payload || v->payload_size != 0x400 ||
      v->creator_identity != e->native->identity || v->actor || v->selector ||
      w(v->payload + 0x23a) != 0x000300c8u || w(v->payload + 0x10c) != UINT32_MAX)
    return 0;
  uintptr_t base = (uintptr_t)e->native->esp, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 1024u * 0x400u || (at - base) % 0x400u)
    return 0;
  const unsigned slot = (unsigned)((at - base) / 0x400u);
  const esp_metadata *m = e->native->esps + slot;
  return m->r301_em70_impact && m->associated && !m->quiesced && m->serial == v->serial &&
         m->record.bytes == v->record.bytes && m->record.size == v->record.size && m->type == v->type &&
         !m->actor && !m->selector && !m->object.handle && r301_em70_c803_source(&m->source, v->record) &&
         (w(e->native->esp + 0x100000 + (slot >> 5) * 4) & (UINT32_C(0x80000000) >> (slot & 31)));
}

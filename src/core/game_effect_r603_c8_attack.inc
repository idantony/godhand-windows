/* Original EM70 C8 positive-part attack effects. Source authentication
 * survives changing C1; slot serial, real EST generation and captured DAT
 * witness remain required through ESP initialization/update/pause/free. */
static int r603_c8_row(const gh_game_effects *effects, const gh_actor_model *model,
                       const gh_title_player_view *actor, unsigned member, gh_effect_view row)
{
  const gh_actor_motion *motion = model ? model->motion_owner : NULL;
  if (!effects || !motion || motion->b.model != model || !gh_r603_attack_owner(&motion->b) ||
      actor != &model->enemy_entry->object.view || !row.bytes || row.size != 0x2f0)
    return 0;
  static const uint32_t groups[][4] = {
      {4, 0x49a960u, 5, 0x2cdef378u}, {10, 0x49ca10u, 4, 0x7279d32du}, {11, 0x49d5e0u, 4, 0x365ef5fdu}};
  for (unsigned j = 0; j < 3; j++)
    if (member == groups[j][0]) {
      gh_effect_view est;
      const gh_object_view *resource = &model->enemy_entry->resource;
      if (gh_effect_est_at_00306030(effects, 0xc8, member, &est) ||
          est.bytes != resource->bytes + groups[j][1] || est.size != 16 + groups[j][2] * 0x2f0 ||
          w(est.bytes + 4) != groups[j][2])
        return 0;
      uint32_t hash = 2166136261u;
      for (size_t i = 0; i < est.size; i++)
        hash = (hash ^ est.bytes[i]) * 16777619u;
      if (hash != groups[j][3])
        return 0;
      for (unsigned i = 0; i < groups[j][2]; i++)
        if (row.bytes == est.bytes + 16 + i * 0x2f0)
          return !row.bytes[0xbe] && !row.bytes[0x128] && !row.bytes[0x136] &&
                 (row.bytes[0x133] == 0 || row.bytes[0x133] == 0x12 || row.bytes[0x133] == 0x1a);
    }
  return 0;
}
static int r603_c8_request(const gh_effect_create_call *c, const gh_effect_create_bindings *b)
{
  if (!c || !b || !c->configuration_model || b->model != c->configuration_model ||
      b->work != b->model->work || c->request.bank != 0xc8 || c->request.mode ||
      c->request.selector != -1 || !c->configuration_nested_scale ||
      c->configuration_nested_scale != w(b->model->root.bytes + 0x114))
    return 0;
  const uint8_t *fx = gh_r603_attack_effect_record(b->model, c->request.actor);
  return fx && fx[8] == c->request.index;
}
static int r603_c8_source_live(const gh_actor_model *model, const gh_object_source_witness *source)
{
  if (!model || !model->enemy_entry || !source->owner)
    return 0;
  const gh_object_view *resource = &model->enemy_entry->resource;
  return !gh_game_objects_validate_source(source->owner, source, resource->bytes, resource->file_extent);
}
static int r603_c8_emitter(const gh_game_effects *effects, const gh_effect_emitter_view *v)
{
  if (!effects || !effects->native || effects->native->owner != effects || !v || !v->initialized ||
      !v->payload || v->payload_size != 0x260 || !v->model || v->actor != v->selector ||
      (w(v->payload + 0x18c) & 65535u) != 0xc8 || w(v->payload + 0x110) || v->payload[0x1ec] != 0xff ||
      v->part != v->model->parts)
    return 0;
  const uintptr_t base = (uintptr_t)effects->native->emitters, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 256u * 0x260u || (at - base) % 0x260u)
    return 0;
  const unsigned slot = (unsigned)((at - base) / 0x260u), member = w(v->payload + 0x18c) >> 16;
  const emitter_metadata *m = effects->native->slots + slot;
  return m->associated && !m->quiesced && m->initialized && m->serial == v->serial &&
         m->model == v->model && m->provider_model == v->model && m->actor == v->actor &&
         m->selector == v->selector && m->record == v->record.bytes && !m->part_index &&
         m->part_handle == v->part->handle && r603_c8_source_live(v->model, &m->source) &&
         r603_c8_row(effects, v->model, v->actor, member, v->record) &&
         (w(effects->native->emitters + 0x26000 + (slot >> 5) * 4) & (0x80000000u >> (slot & 31)));
}
/* -1 means another family;0 is a claimed C8 slot whose proof failed. */
static int r603_c8_esp(const gh_game_effects *effects, const gh_effect_esp_view *v)
{
  if (!effects || !effects->native || effects->native->owner != effects || !v || !v->payload)
    return -1;
  const uintptr_t base = (uintptr_t)effects->native->esp, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 1024u * 0x400u || (at - base) % 0x400u)
    return -1;
  const unsigned slot = (unsigned)((at - base) / 0x400u);
  const esp_metadata *m = effects->native->esps + slot;
  if (!m->r603_c8_member)
    return -1;
  return v->payload_size == 0x400 && v->record.bytes && v->record.size == 0x2f0 && m->associated &&
         !m->quiesced && m->serial == v->serial && m->type == v->type &&
         v->type == v->record.bytes[0x133] && m->record.bytes == v->record.bytes &&
         m->record.size == v->record.size && m->actor == v->actor && m->selector == v->selector &&
         v->actor == v->selector && m->target120_known_null && m->emitter_serial && m->emitter_slot < 256 &&
         m->heat_model && r603_c8_source_live(m->heat_model, &m->source) &&
         r603_c8_row(effects, m->heat_model, v->actor, m->r603_c8_member, v->record) &&
         (!m->initialized || (w(v->payload + 0x23a) == ((uint32_t)m->r603_c8_member << 16 | 0xc8u) &&
                              !w(v->payload + 0x10c))) &&
         (w(effects->native->esp + 0x100000 + (slot >> 5) * 4) & (0x80000000u >> (slot & 31)));
}

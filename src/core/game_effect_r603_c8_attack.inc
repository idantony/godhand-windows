/* Original EM70 C8 positive-part attack effects. Source authentication
 * survives changing C1; slot serial, real EST generation and captured DAT
 * witness remain required through ESP initialization/update/pause/free. */
static int r603_c8_row(const gh_game_effects *effects, const gh_actor_model *model,
                       const gh_title_player_view *actor, unsigned member, gh_effect_view row)
{
  const gh_actor_motion *motion = model ? model->motion_owner : NULL;
  if (!effects || !motion || motion->b.model != model || !gh_r603_attack_owner_mode(&motion->b, 1) ||
      actor != &model->enemy_entry->object.view || !row.bytes || row.size != 0x2f0)
    return 0;
  static const uint32_t groups[][4] = {
      {9, 0x49c420u, 2, 0xc0b0e2f0u}, {4, 0x49a960u, 5, 0x2cdef378u}, {10, 0x49ca10u, 4, 0x7279d32du}, {11, 0x49d5e0u, 4, 0x365ef5fdu}};
  for (unsigned j = 0; j < sizeof(groups)/sizeof(*groups); j++)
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
  const uint8_t *fx = r603_pair3e_effect_record(b->model,c->request.actor);
  if(!fx)fx=gh_r603_attack_effect_record(b->model,c->request.actor);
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
/* A detached child retains its original source witness while the actor
 * backing is released. Source borrowing keeps this DAT epoch alive. */
static int r603_c8_retired_row(const gh_game_effects *effects, const esp_metadata *m)
{
  (void)effects;
  if (!m->source.owner || m->source.kind != 0x270 || !m->source.bytes || m->source.size < 5085312u ||
      gh_game_objects_validate_source(m->source.owner, &m->source, m->source.bytes, 5085312u))
    return 0;
  static const uint32_t groups[][4] = {
      {9, 0x49c420u, 2, 0xc0b0e2f0u}, {4, 0x49a960u, 5, 0x2cdef378u}, {10, 0x49ca10u, 4, 0x7279d32du}, {11, 0x49d5e0u, 4, 0x365ef5fdu}};
  for (unsigned j = 0; j < sizeof(groups)/sizeof(*groups); j++)
    if (m->r603_c8_member == groups[j][0]) {
      const uint8_t *est = m->source.bytes + groups[j][1];
      const size_t bytes = 16 + groups[j][2] * 0x2f0u;
      uint32_t hash = 2166136261u;
      for (size_t k = 0; k < bytes; k++)
        hash = (hash ^ est[k]) * 16777619u;
      if (hash != groups[j][3] || w(est + 4) != groups[j][2])
        return 0;
      for (unsigned i = 0; i < groups[j][2]; i++)
        if (m->record.bytes == est + 16 + i * 0x2f0)
          return m->record.size == 0x2f0 && !m->record.bytes[0xbe] && !m->record.bytes[0x128] &&
                 !m->record.bytes[0x136] && (m->type == 0 || m->type == 0x12 || m->type == 0x1a);
    }
  return 0;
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
  if (m->retired_actor.valid) {
    const uint32_t bit = 0x80000000u >> (slot & 31);
    return v->payload_size == 0x400 && v->record.bytes && v->record.size == 0x2f0 && v->initialized &&
           m->initialized && m->associated && !m->quiesced && m->serial == v->serial &&
           m->type == v->type && v->record.bytes == m->record.bytes && v->record.size == m->record.size &&
           v->type == v->record.bytes[0x133] && !v->actor && !v->selector && !m->actor && !m->selector &&
           !m->heat_model && !m->light_part && m->parent_emitter == -1 && !m->parent_serial &&
           m->previous == -1 && m->next == -1 && m->target120_known_null && !w(v->payload + 4) &&
           !w(v->payload + 8) && !w(v->payload + 12) && !w(v->payload + 16) && !w(v->payload + 0x114) &&
           !w(v->payload + 0x120) && w(v->payload + 0x23a) == ((uint32_t)m->r603_c8_member << 16 | 0xc8u) &&
           !w(v->payload + 0x10c) && (w(effects->native->esp + 0x100000 + (slot >> 5) * 4) & bit) &&
           r603_c8_retired_row(effects, m);
  }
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

static int contains_source(uintptr_t, size_t, const void *);
static uint32_t esp_vtable(unsigned);
/* C8 is registered by each EM70 instance. Releasing one reference must
 * leave the other original owners running; the final305778 pauses the bank.
 * Validate every remaining borrow before admitting either original branch. */
static int r603_c8_bank_epoch(gh_effect_view bank, const gh_object_source_witness *source)
{
  return source && source->owner && source->kind == 0x270 && source->bytes && source->size >= 5085312u &&
         bank.bytes == source->bytes + 0x497540u &&
         !gh_game_objects_validate_source(source->owner, source, source->bytes, 5085312u);
}
static int r603_c8_bank_row(gh_effect_view bank, unsigned member, const uint8_t *row)
{
  static const uint32_t groups[][3] = {
      {9, 0x49c420u - 0x497540u, 2}, {4, 0x49a960u - 0x497540u, 5}, {10, 0x49ca10u - 0x497540u, 4}, {11, 0x49d5e0u - 0x497540u, 4}};
  for (unsigned j = 0; j < sizeof(groups)/sizeof(*groups); j++)
    if (member == groups[j][0])
      for (unsigned i = 0; i < groups[j][2]; i++)
        if (row == bank.bytes + groups[j][1] + 16 + i * 0x2f0u)
          return 1;
  return 0;
}
int gh_effect_r603_c8_bank_release_is_bound(const gh_game_effects *e, gh_effect_view bank)
{
  if (!e || !e->native || e->native->owner != e || !bank.bytes || bank.size != 104704u)
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (size_t i = 0; i < bank.size; i++)
    hash = (hash ^ bank.bytes[i]) * UINT64_C(1099511628211);
  if (hash != UINT64_C(0x3a99ea341bfb577e))
    return 0;
  gh_bundle bundle;
  gh_bundle_entry a, b;
  if (gh_bundle_open(bank.bytes, bank.size, &bundle) || gh_bundle_find(&bundle, "TBL", 0, &a) ||
      gh_bundle_find(&bundle, "TBL", 1, &b))
    return 0;
  const gh_effect_resource *resource = NULL;
  for (unsigned i = 0; i < 64; i++)
    if (e->resources[i].kind == 0xc8) {
      resource = e->resources + i;
      break;
    }
  if (!resource || resource->tbl0.bytes != a.bytes || resource->tbl0.size != a.size ||
      resource->tbl1.bytes != b.bytes || resource->tbl1.size != b.size ||
      (!resource->releasing && !resource->references) || (resource->releasing && resource->references))
    return 0;
  const int shared = !resource->releasing && resource->references > 1;
  const struct gh_effect_native *n = e->native;
  if (contains_source((uintptr_t)bank.bytes, bank.size, e->event_data.bytes))
    return 0;
  for (unsigned i = 0; i < 256; i++) {
    const unsigned off = (i >> 5) * 4;
    const uint32_t bit = 0x80000000u >> (i & 31);
    if (!(w(n->emitters + 0x26000 + off) & bit))
      continue;
    const emitter_metadata *m = n->slots + i;
    const uint8_t *p = n->emitters + i * 0x260u;
    const int points = contains_source((uintptr_t)bank.bytes, bank.size, m->record);
    if ((w(p + 0x18c) & 65535u) != 0xc8) {
      if (points)
        return 0;
      continue;
    }
    if (!points) {
      if (m->associated && m->initialized && !m->record && !m->actor && !m->selector && !m->model &&
          m->first_esp_child == -1 && (w(p + 0x114) & 0x40000000u) &&
          ((w(n->emitters + 0x26020 + off) | w(n->emitters + 0x26040 + off)) & bit))
        continue;
      return 0;
    }
    if (!m->associated || !m->initialized || m->quiesced || !m->serial ||
        !r603_c8_bank_row(bank, w(p + 0x18c) >> 16, m->record))
      return 0;
    if (shared && m->model) {
      gh_effect_emitter_view v;
      if (gh_effect_create_emitter_at(e, i, &v) || !r603_c8_emitter(e, &v) ||
          !r603_c8_bank_epoch(bank, &m->source))
        return 0;
    } else if (m->actor || m->selector || m->model || m->first_esp_child != -1 || w(p + 4) || w(p + 8) ||
               w(p + 0x10) || w(p + 0xf0) != 0x44fd58u || !(w(p + 0x114) & 0x40000000u) ||
               !((w(n->emitters + 0x26020 + off) | w(n->emitters + 0x26040 + off)) & bit))
      return 0;
  }
  for (unsigned i = 0; i < 1024; i++) {
    const unsigned off = (i >> 5) * 4;
    const uint32_t bit = 0x80000000u >> (i & 31);
    if (!(w(n->esp + 0x100000 + off) & bit))
      continue;
    const esp_metadata *m = n->esps + i;
    const uint8_t *p = n->esp + i * 0x400u;
    const int points = contains_source((uintptr_t)bank.bytes, bank.size, m->record.bytes) ||
                       contains_source((uintptr_t)bank.bytes, bank.size, m->texture.bytes) ||
                       contains_source((uintptr_t)bank.bytes, bank.size, m->secondary_texture.bytes);
    if ((w(p + 0x23a) & 65535u) != 0xc8) {
      if (points)
        return 0;
      continue;
    }
    if (!points) {
      if (m->associated && m->initialized && !m->record.bytes && !m->texture.bytes &&
          !m->secondary_texture.bytes && !m->actor && !m->selector && !m->source.owner && !m->heat_model &&
          !m->light_part && !m->trail_pools && !m->heat.pools && m->parent_emitter == -1 &&
          !m->parent_serial && m->previous == -1 && m->next == -1 && w(p + 0xf0) == esp_vtable(m->type) &&
          ((w(n->esp + 0x100080 + off) | w(n->esp + 0x100100 + off)) & bit))
        continue;
      return 0;
    }
    gh_effect_esp_view v;
    if (gh_effect_create_esp_at(e, i, &v) || r603_c8_esp(e, &v) != 1 || !m->initialized || m->trail_pools ||
        m->heat.pools || !r603_c8_bank_epoch(bank, &m->source) ||
        !r603_c8_bank_row(bank, m->r603_c8_member, m->record.bytes) ||
        (!shared && (!m->retired_actor.valid || m->actor || m->selector || m->heat_model || m->light_part ||
                     m->parent_emitter != -1 || m->parent_serial || m->previous != -1 || m->next != -1)))
      return 0;
  }
  return 1;
}
gh_effect_status gh_effect_r603_c8_finish_bank_release(gh_game_effects *e, gh_effect_view bank)
{
  if (!gh_effect_r603_c8_bank_release_is_bound(e, bank))
    return GH_EFFECT_UNSUPPORTED;
  struct gh_effect_native *n = e->native;
  /* Original3062A8 has already paused every selected child. Preserve the
  * original payload/type/serial for its deferred virtual destructor. */
  for (unsigned i = 0; i < 1024; i++) {
    const unsigned off = (i >> 5) * 4;
    const uint32_t bit = 0x80000000u >> (i & 31);
    if (!(w(n->esp + 0x100000 + off) & bit) ||
        !contains_source((uintptr_t)bank.bytes, bank.size, n->esps[i].record.bytes))
      continue;
    if (!((w(n->esp + 0x100080 + off) | w(n->esp + 0x100100 + off)) & bit))
      return GH_EFFECT_UNSUPPORTED;
  }
  for (unsigned i = 0; i < 256; i++) {
    const unsigned off = (i >> 5) * 4;
    const uint32_t bit = 0x80000000u >> (i & 31);
    if (!(w(n->emitters + 0x26000 + off) & bit) ||
        !contains_source((uintptr_t)bank.bytes, bank.size, n->slots[i].record))
      continue;
    emitter_metadata *m = n->slots + i;
    *m = (emitter_metadata){.serial = m->serial,
                            .associated = 1,
                            .initialized = 1,
                            .first_esp_child = -1,
                            .cleanup_stage = (w(n->emitters + 0x26040 + off) & bit) ? 1 : 2};
  }
  for (unsigned i = 0; i < 1024; i++) {
    const unsigned off = (i >> 5) * 4;
    const uint32_t bit = 0x80000000u >> (i & 31);
    if (!(w(n->esp + 0x100000 + off) & bit) ||
        !contains_source((uintptr_t)bank.bytes, bank.size, n->esps[i].record.bytes))
      continue;
    esp_metadata *m = n->esps + i;
    const uint32_t serial = m->serial;
    const uint8_t type = m->type;
    *m = (esp_metadata){.serial = serial,
                        .associated = 1,
                        .initialized = 1,
                        .type = type,
                        .parent_emitter = -1,
                        .previous = -1,
                        .next = -1};
  }
  return GH_EFFECT_OK;
}

/* 2908C0 may unpublish a live actor after 3029C0 stops its two
 * part lights but before 2FBED0 observes the actor's destroy bit.
 * Keep the real parent/child link until 2FBE50. Only the actor and
 * model borrows end here, while the original CORE58 record stays live. */
static int r200_retain_linked_light(gh_game_effects *e, const gh_actor_model *model,
                                    const gh_title_player_view *actor, unsigned slot)
{
  emitter_metadata *m = e->native->slots + slot;
  const unsigned runtime = w(actor->bytes + 0x564);
  const unsigned member = runtime == 0x21a ? 0x6du : runtime == 0x20c ? 0xcu : 0xbu;
  const uint32_t tag = (member << 16) | 0x58u;
  if (m->ambient_member != member || m->first_esp_child < 0 || m->first_esp_child >= 1024 ||
      m->actor != actor || m->selector != actor || m->model != model || !m->initialized || !m->associated ||
      m->quiesced || m->cleanup_stage || !m->serial)
    return 0;
  gh_effect_emitter_view source;
  gh_effect_esp_view child;
  const unsigned index = (unsigned)m->first_esp_child;
  if (gh_effect_create_emitter_at(e, slot, &source) || source.model != model ||
      !gh_effect_enemy_light_emitter_is_bound(e, &source) || gh_effect_create_esp_at(e, index, &child) ||
      !child.initialized || child.type || !gh_effect_enemy_light_esp_is_bound(e, &child) ||
      child.actor != actor || child.selector != actor || child.parent_emitter != (int32_t)slot ||
      child.parent_serial != source.serial || child.previous != -1 || child.next != -1 ||
      child.emitter_slot != slot || child.emitter_serial != source.serial ||
      child.record.bytes != source.record.bytes || !child.target120_known_null || !child.serial)
    return 0;
  const uint8_t *a = source.payload, *b = child.payload;
  if (w(a + 0xf0) != 0x44fd58 || w(a + 0x18c) != tag || w(a + 0x110) != 4 ||
      !(w(a + 0x114) & 0x40000000u) || w(a + 4) || w(a + 8) || w(a + 0x10) || w(b + 0xf0) != 0x44fad0 ||
      w(b + 0x23a) != tag || w(b + 0x10c) != 4 || w(b + 4) || w(b + 8) || w(b + 12) || w(b + 16) ||
      w(b + 0x114) || w(b + 0x120))
    return 0;
  esp_metadata *c = e->native->esps + index;
  if (c->enemy_ambient_member != member || !retain_actor_display(c, actor->bytes))
    return 0;
  c->light_part = NULL;
  c->heat_model = NULL;
  c->source = (gh_object_source_witness){0};
  *m = (emitter_metadata){.record = m->record,
                          .serial = m->serial,
                          .associated = 1,
                          .initialized = 1,
                          .first_esp_child = (int32_t)index,
                          .cleanup_stage = 4};
  return 1;
}

/* The surviving transform has multiple attached and independent 58:03
 * children. Validate the entire graph before ending any actor borrow.
 * Preserve the live serials, links and draw inputs for the next ordinary
 * 3029C0 / 2FBED0 passes, including type 1F's final update. */
static gh_effect_status r200_retain_aura(gh_game_effects *e, const gh_actor_model *model,
                                         const gh_title_player_view *actor)
{
  struct gh_effect_native *n = e->native;
  uint8_t parents[256] = {0}, linked[1024] = {0}, keep[1024] = {0};
  float tint;
  memcpy(&tint, actor->bytes + 0x24c, 4);
  if (!isfinite(tint))
    return GH_EFFECT_UNSUPPORTED;
  for (unsigned i = 0; i < 256; i++) {
    emitter_metadata *m = n->slots + i;
    if (m->actor != actor || !(w(n->emitters + 0x26000 + 4 * (i >> 5)) & (0x80000000u >> (i & 31))))
      continue;
    gh_effect_emitter_view v;
    if (gh_effect_create_emitter_at(e, i, &v) || !m->burst.handle || v.model != model ||
        v.selector != actor || w(v.payload + 0x18c) != 0x30058 || w(v.payload + 0x110) != 1 ||
        w(v.payload + 0xf0) != 0x44fd58 || w(v.payload + 4) || w(v.payload + 8) || w(v.payload + 0x10) ||
        !gh_effect_devil_emitter_is_bound(e, &v))
      return GH_EFFECT_UNSUPPORTED;
    parents[i] = 1;
    int previous = -1, index = v.first_esp_child;
    while (index != -1) {
      if (index < 0 || index >= 1024 || linked[index])
        return GH_EFFECT_UNSUPPORTED;
      const esp_metadata *c = n->esps + index;
      if (c->actor != actor || c->previous != previous || c->parent_emitter != (int32_t)i ||
          c->parent_serial != m->serial || c->emitter_slot != i || c->emitter_serial != m->serial ||
          m->record != c->record.bytes)
        return GH_EFFECT_UNSUPPORTED;
      linked[index] = 1;
      previous = index;
      index = c->next;
    }
  }
  for (unsigned i = 0; i < 1024; i++) {
    esp_metadata *m = n->esps + i;
    if (m->actor != actor || !(w(n->esp + 0x100000 + 4 * (i >> 5)) & (0x80000000u >> (i & 31)))) {
      if (linked[i])
        return GH_EFFECT_UNSUPPORTED;
      continue;
    }
    gh_effect_esp_view v;
    if (gh_effect_create_esp_at(e, i, &v) || !v.initialized || !m->burst.handle || v.selector != actor ||
        (v.type && v.type != 0x1f) || !v.emitter_serial || v.emitter_slot >= 256 ||
        (!linked[i] && (v.parent_emitter != -1 || v.parent_serial || v.previous != -1 || v.next != -1)) ||
        !v.target120_known_null || w(v.payload + 0x120) || w(v.payload + 0x114) || w(v.payload + 4) ||
        w(v.payload + 8) || w(v.payload + 12) || w(v.payload + 16) || w(v.payload + 0x23a) != 0x30058 ||
        w(v.payload + 0x10c) != 1 || !gh_effect_devil_esp_is_bound(e, &v))
      return GH_EFFECT_UNSUPPORTED;
    keep[i] = 1;
  }
  for (unsigned i = 0; i < 1024; i++)
    if (keep[i]) {
      esp_metadata *c = n->esps + i;
      if (!retain_actor_display(c, actor->bytes))
        return GH_EFFECT_UNSUPPORTED;
      c->burst = (burst_owner){0};
      c->source = (gh_object_source_witness){0};
      c->light_part = NULL;
      c->heat_model = NULL;
    }
  for (unsigned i = 0; i < 256; i++)
    if (parents[i]) {
      emitter_metadata *m = n->slots + i;
      *m = (emitter_metadata){.record = m->record,
                              .serial = m->serial,
                              .associated = 1,
                              .initialized = 1,
                              .first_esp_child = m->first_esp_child,
                              .cleanup_stage = 4};
    }
  return GH_EFFECT_OK;
}

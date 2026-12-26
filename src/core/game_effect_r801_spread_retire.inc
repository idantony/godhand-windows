static int r801_spread_bank_model(const gh_actor_model *model, gh_effect_view bank)
{
  const gh_om_object *o = gh_om3be_r801_registered_owner(model, NULL);
  if (!o)
    return 0;
  const gh_om3be_state *s = (const gh_om3be_state *)o->initialization;
  const gh_object_view *r = &s->r801_resource;
  return s->r801_issued_type == 31 && r->kind == 0x26a && r->file_extent_known &&
         r->file_extent == 1492672u && r->source.owner && r->source.kind == 0x26a &&
         r->source.bytes == r->bytes && r->source.size == r->file_extent &&
         r->bytes + 0x1008c0 == bank.bytes && bank.size == r->file_extent - 0x1008c0;
}
/* Original305778 final C2 owner may retire with already-fired A6
 * OM3BE31 still alive. Match every bank pointer before3062A8, then
 * verify its real pause/unlink result before discarding any borrow. */
/* The last-owner scan concerns bank borrows, not every old C2 tag.
 *300628/3028E8 may still own a stopped slot whose original DAT/model
 *was already relinquished by a separately authenticated cleanup pass. */
static int r801_c2_clean_emitter(const gh_game_effects *e, gh_effect_view bank, unsigned slot)
{
  const struct gh_effect_native *n = e->native;
  const emitter_metadata *m = n->slots + slot;
  const uint8_t *p = n->emitters + slot * 0x260u;
  const unsigned off = 4 * (slot >> 5);
  const uint32_t bit = UINT32_C(0x80000000) >> (slot & 31), tag = w(p + 0x18c);
  if ((tag & 65535u) != 0xc2 || !m->associated || !m->serial || m->first_esp_child != -1 || m->actor ||
      m->selector || m->model || m->provider_model || m->part_handle || m->part_index || m->source.owner ||
      m->source.bytes || m->source.size || m->object.handle || m->object.factory || m->object.pools ||
      m->object.model || m->r203_owner.handle || m->r203_owner.entry || m->r203_owner.pools ||
      w(p + 0xf0) != 0x44fd58u || !(w(p + 0x114) & 0x40000000u) || w(p + 4) || w(p + 8) || w(p + 0x10) ||
      contains_source((uintptr_t)bank.bytes, bank.size, m->record))
    return 0;
  /* quiesce_actor overwrites the complete receipt only after validating
  * all native links and paused/hidden slots. No reader retains a row. */
  if (m->quiesced)
    return !m->record && !m->initialized &&
           ((w(n->emitters + 0x26020 + off) | w(n->emitters + 0x26040 + off)) & bit);
  if (!m->initialized || !m->cleanup_stage)
    return 0;
  gh_effect_emitter_view v;
  if (gh_effect_create_emitter_at(e, slot, &v) || !v.cleanup_only || v.serial != m->serial || v.actor ||
      v.selector || v.model || v.part || v.first_esp_child != -1)
    return 0;
  /* EV33's C20C cache is independent of the C20D launch bank borrow. */
  if (tag == 0xc00c2u && w(p + 0x110) == 1 && m->cleanup_stage == 1 && n->retiring_c2_known &&
      m->record == n->retiring_c2_row && em6a_entry_record((gh_effect_view){m->record, 0x2f0}))
    return 1;
  /* Already paused spread slots keep only their own three copied rows. */
  if (tag == 0xd00c2u && !w(p + 0x110) && m->cleanup_stage == 3)
    for (unsigned j = 0; j < 3; j++)
      if (m->record == n->r801_spread_retiring[j] && r801_spread_row(m->record, j))
        return 1;
  return 0;
}
static int r801_c2_clean_particle(const gh_game_effects *e, gh_effect_view bank, unsigned slot)
{
  const struct gh_effect_native *n = e->native;
  const esp_metadata *m = n->esps + slot;
  const uint8_t *p = n->esp + slot * 0x400u;
  const unsigned off = 4 * (slot >> 5);
  const uint32_t bit = UINT32_C(0x80000000) >> (slot & 31);
  if ((w(p + 0x23a) & 65535u) != 0xc2 || !m->associated || !m->serial || m->record.bytes ||
      m->record.size || m->texture.bytes || m->secondary_texture.bytes || m->actor || m->selector ||
      m->light_part || m->heat_model || m->source.owner || m->source.bytes || m->source.size ||
      m->object.handle || m->object.factory || m->object.pools || m->object.model || m->heat.pools ||
      m->trail_pools || m->parent_emitter != -1 || m->parent_serial || m->previous != -1 || m->next != -1 ||
      m->emitter_serial || w(p + 4) || w(p + 8) || w(p + 12) || w(p + 16) ||
      !((w(n->esp + 0x100080 + off) | w(n->esp + 0x100100 + off)) & bit))
    return 0;
  for (unsigned i = 0; i < 4; i++)
    if (m->trail[i].pointer)
      return 0;
  /* Both terminal protocols leave the real mask/type destructor to the
  * ordinary Effects passes. This scan neither consumes nor resets them. */
  if (m->quiesced)
    return !m->initialized;
  (void)bank;
  return m->initialized && !m->type && w(p + 0xf0) == esp_vtable(0);
}
static int r801_spread_release_scan(const gh_game_effects *e, gh_effect_view bank, int swept,
                                    uint8_t rows[256], uint8_t paused[1024])
{
  if (!e || !e->ready || !e->native || e->native->owner != e || !bank.bytes || bank.size != 441856u)
    return 0;
  const struct gh_effect_native *n = e->native;
  const uintptr_t base = (uintptr_t)bank.bytes;
  gh_bundle b;
  gh_bundle_entry a, t;
  if (contains_source(base, bank.size, e->event_data.bytes) || gh_bundle_open(bank.bytes, bank.size, &b) ||
      gh_bundle_find(&b, "TBL", 0, &a) || gh_bundle_find(&b, "TBL", 1, &t))
    return 0;
  const gh_effect_resource *r = NULL;
  for (unsigned i = 0; i < 64; i++)
    if (e->resources[i].kind == 0xc2) {
      r = e->resources + i;
      break;
    }
  if (!r || r->tbl0.bytes != a.bytes || r->tbl0.size != a.size || r->tbl1.bytes != t.bytes ||
      r->tbl1.size != t.size || !(r->releasing ? !r->references : (!swept && r->references == 1)))
    return 0;
  gh_effect_view group;
  if (lookup_est(e, 0xc2, 0xd, &group) || !group.bytes || group.size != 16 + 3 * 0x2f0 ||
      w(group.bytes + 4) != 3)
    return 0;
  for (unsigned j = 0; j < 3; j++)
    if (!r801_spread_row(group.bytes + 16 + j * 0x2f0, j))
      return 0;
  for (unsigned i = 0; i < 256; i++) {
    const unsigned off = 4 * (i >> 5);
    const uint32_t bit = UINT32_C(0x80000000) >> (i & 31);
    if (!(w(n->emitters + 0x26000 + off) & bit))
      continue;
    const emitter_metadata *m = n->slots + i;
    const uint8_t *p = n->emitters + i * 0x260u;
    const int points = contains_source(base, bank.size, m->record);
    if (!points) {
      if ((w(p + 0x18c) & 65535u) != 0xc2)
        continue;
      if (!r801_c2_clean_emitter(e, bank, i))
        return 0;
      continue;
    }
    gh_effect_emitter_view v;
    if (!points || w(p + 0x18c) != 0xd00c2u || w(p + 0x110) || w(p + 0xf0) != 0x44fd58u || w(p + 4) ||
        w(p + 8) || w(p + 0x10) || m->sprite_projectile != 2 || gh_effect_create_emitter_at(e, i, &v) ||
        !sprite_projectile_emitter_bound(e, &v, m) || !r801_spread_bank_model(m->object.model, bank) ||
        (swept && (v.first_esp_child != -1 || !(w(p + 0x114) & 0x40000000u))))
      return 0;
    for (unsigned j = 0; j < 3; j++)
      if (m->record == group.bytes + 16 + j * 0x2f0)
        rows[i] = (uint8_t)(j + 1);
    if (!rows[i])
      return 0;
  }
  for (unsigned i = 0; i < 1024; i++) {
    const unsigned off = 4 * (i >> 5);
    const uint32_t bit = UINT32_C(0x80000000) >> (i & 31);
    if (!(w(n->esp + 0x100000 + off) & bit))
      continue;
    const esp_metadata *m = n->esps + i;
    const uint8_t *p = n->esp + i * 0x400u;
    const int points = contains_source(base, bank.size, m->record.bytes);
    const int aliases = points || contains_source(base, bank.size, m->texture.bytes) ||
                        contains_source(base, bank.size, m->secondary_texture.bytes);
    if (!aliases) {
      if ((w(p + 0x23a) & 65535u) != 0xc2)
        continue;
      if (!r801_c2_clean_particle(e, bank, i))
        return 0;
      continue;
    }
    gh_effect_esp_view v;
    if (!points || w(p + 0x23a) != 0xd00c2u || w(p + 0x10c) || m->type || m->sprite_projectile != 2 ||
        !m->initialized || m->heat.pools || m->trail_pools || w(p + 0xf0) != esp_vtable(0) || w(p + 4) ||
        w(p + 8) || w(p + 12) || w(p + 16) || gh_effect_create_esp_at(e, i, &v) ||
        !sprite_projectile_esp_bound(e, &v, m) || !r801_spread_bank_model(m->object.model, bank))
      return 0;
    /* A trail particle can already be detached before the bank sweep.
   * Its birth serial belongs to the particle, independent of a reused
   * emitter slot. After the sweep every borrowed particle must be paused. */
    const int paused_now = ((w(n->esp + 0x100080 + off) | w(n->esp + 0x100100 + off)) & bit) != 0;
    if (paused_now || m->parent_emitter == -1) {
      if ((swept && !paused_now) || m->parent_emitter != -1 || m->parent_serial || m->previous != -1 ||
          m->next != -1 || !m->emitter_serial || m->emitter_slot >= 256 ||
          m->emitter_slot != v.emitter_slot || m->emitter_serial != v.emitter_serial)
        return 0;
    } else if (swept || m->parent_emitter < 0 || m->parent_emitter >= 256 || !rows[m->parent_emitter] ||
               n->slots[m->parent_emitter].serial != m->parent_serial ||
               n->slots[m->parent_emitter].record != m->record.bytes ||
               n->slots[m->parent_emitter].actor != m->actor)
      return 0;
    paused[i] = 1;
  }
  return 1;
}
int gh_effect_r801_spread_bank_release_is_bound(const gh_game_effects *e, gh_effect_view bank)
{
  uint8_t rows[256] = {0}, paused[1024] = {0};
  return r801_spread_release_scan(e, bank, 0, rows, paused);
}
gh_effect_status gh_effect_r801_spread_finish_bank_release(gh_game_effects *e, gh_effect_view bank)
{
  uint8_t rows[256] = {0}, paused[1024] = {0};
  if (!r801_spread_release_scan(e, bank, 1, rows, paused))
    return GH_EFFECT_UNSUPPORTED;
  struct gh_effect_native *n = e->native;
  /* C2:0D belongs to EM6A, but the projectile advances with its own
  * registered OM resource. Drop its issuer references only after a
  * successful final bank sweep. Multiple rows may share the same shot. */
  gh_om3be_state *shots[256] = {0};
  for (unsigned i = 0; i < 256; i++)
    if (rows[i]) {
      const gh_om_object *object = gh_om3be_r801_registered_owner(n->slots[i].object.model, NULL);
      if (!object || !object->initialization)
        return GH_EFFECT_UNSUPPORTED;
      shots[i] = (gh_om3be_state *)object->initialization;
    }
  for (unsigned i = 0; i < 256; i++)
    if (shots[i]) {
      shots[i]->r801_resource = (gh_object_view){0};
      shots[i]->r801_shooter = NULL;
      shots[i]->shooter = NULL;
      shots[i]->r801_trail_released = 1;
    }
  /* Preserve300628's immutable row reader and the original slot masks,
  * serials and virtual destructors. Do not destroy or recycle any slot. */
  for (unsigned i = 0; i < 256; i++)
    if (rows[i])
      defer_projectile_emitter(n->slots + i, n->r801_spread_retiring[rows[i] - 1]);
  for (unsigned i = 0; i < 1024; i++)
    if (paused[i])
      defer_projectile_particle(n->esps + i);
  return GH_EFFECT_OK;
}

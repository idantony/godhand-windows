/* 305778 can run with a fired OM373 still registered. Its motion belongs
 * to the projectile, but CD:1A belongs to the departing EM76. Validate all
 * aliases before letting 3062A8 stop the bank. Never drop a live link. */
static int om373_release_scan(const gh_game_effects *e, gh_effect_view bank, int swept, uint8_t rows[256],
                              uint8_t paused[1024])
{
  if (!e || !e->ready || !e->native || e->native->owner != e || !bank.bytes || bank.size != 260480)
    return 0;
  const struct gh_effect_native *n = e->native;
  const uintptr_t base = (uintptr_t)bank.bytes;
  gh_bundle b;
  gh_bundle_entry tbl, est;
  if (contains_source(base, bank.size, e->event_data.bytes) || gh_bundle_open(bank.bytes, bank.size, &b) ||
      gh_bundle_find(&b, "TBL", 0, &tbl) || gh_bundle_find(&b, "TBL", 1, &est))
    return 0;
  const gh_effect_resource *r = NULL;
  for (unsigned i = 0; i < 64; i++)
    if (e->resources[i].kind == 0xcd) {
      r = e->resources + i;
      break;
    }
  if (!r || r->tbl0.bytes != tbl.bytes || r->tbl0.size != tbl.size || r->tbl1.bytes != est.bytes ||
      r->tbl1.size != est.size || !(r->releasing ? !r->references : (!swept && r->references == 1)))
    return 0;
  gh_effect_view group;
  if (lookup_est(e, 0xcd, 0x1a, &group) || !group.bytes || group.size != 16 + 4 * 0x2f0)
    return 0;
  for (unsigned i = 0; i < 256; i++) {
    const unsigned off = 4 * (i >> 5);
    const uint32_t bit = UINT32_C(0x80000000) >> (i & 31);
    if (!(w(n->emitters + 0x26000 + off) & bit))
      continue;
    const emitter_metadata *m = n->slots + i;
    const uint8_t *p = n->emitters + i * 0x260u;
    const int points = contains_source(base, bank.size, m->record);
    if (!points && (w(p + 0x18c) & 65535) != 0xcd)
      continue;
    gh_effect_emitter_view v;
    if (!points || w(p + 0x18c) != 0x1a00cdu || w(p + 0xf0) != 0x44fd58 || w(p + 4) || w(p + 8) ||
        w(p + 0x10) || gh_effect_create_emitter_at(e, i, &v) ||
        !gh_effect_registered_object_emitter_is_bound(e, &v) ||
        (swept && (v.first_esp_child != -1 || !(w(p + 0x114) & 0x40000000u))))
      return 0;
    for (unsigned j = 0; j < 4; j++)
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
    if (!points && !contains_source(base, bank.size, m->texture.bytes) &&
        !contains_source(base, bank.size, m->secondary_texture.bytes) && (w(p + 0x23a) & 65535) != 0xcd)
      continue;
    gh_effect_esp_view v;
    if (!points || w(p + 0x23a) != 0x1a00cdu || (m->type != 0 && m->type != 9) ||
        w(p + 0xf0) != esp_vtable(m->type) || w(p + 4) || w(p + 8) || w(p + 12) || w(p + 16) ||
        !m->initialized || m->heat.pools || m->light_part ||
        (m->type == 9 ? (!m->trail_pools || m->trail_pools != n->trail_pools || !m->trail[0].pointer ||
                         !m->trail[1].pointer || !m->trail[2].pointer)
                      : m->trail_pools != NULL) ||
        gh_effect_create_esp_at(e, i, &v) || !gh_effect_registered_object_esp_is_bound(e, &v))
      return 0;
    if ((w(n->esp + 0x100080 + off) | w(n->esp + 0x100100 + off)) & bit) {
      if (m->parent_emitter != -1 || m->parent_serial || m->previous != -1 || m->next != -1)
        return 0;
    } else if (swept || m->parent_emitter < 0 || m->parent_emitter >= 256 || !rows[m->parent_emitter] ||
               n->slots[m->parent_emitter].serial != m->parent_serial ||
               n->slots[m->parent_emitter].record != v.record.bytes ||
               n->slots[m->parent_emitter].actor != v.actor)
      return 0;
    paused[i] = 1;
  }
  return 1;
}

int gh_effect_om373_bank_release_is_bound(const gh_game_effects *e, gh_effect_view bank)
{
  uint8_t rows[256] = {0}, paused[1024] = {0};
  return om373_release_scan(e, bank, 0, rows, paused);
}

gh_effect_status gh_effect_om373_finish_bank_release(gh_game_effects *e, gh_effect_view bank)
{
  uint8_t rows[256] = {0}, paused[1024] = {0};
  if (!om373_release_scan(e, bank, 1, rows, paused))
    return GH_EFFECT_UNSUPPORTED;
  struct gh_effect_native *n = e->native;
  /* 300628 still reads the immutable row flags before setting pause.
   * One copy per authored row suffices even for overlapping missiles.
   * The original masks, payloads and destructor serials stay in place. */
  for (unsigned i = 0; i < 256; i++)
    if (rows[i]) {
      emitter_metadata *m = n->slots + i;
      uint8_t *row = n->om373_retiring[rows[i] - 1];
      defer_projectile_emitter(m, row);
    }
  for (unsigned i = 0; i < 1024; i++)
    if (paused[i]) {
      esp_metadata *m = n->esps + i;
      defer_projectile_particle(m);
    }
  return GH_EFFECT_OK;
}

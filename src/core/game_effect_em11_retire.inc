/* EM11's exact original69 bank can outlive its actor only in the
 * already paused/destroy-only slots. Do not weaken the live source query. */
static int em11_bank_reject(unsigned reason, unsigned slot)
{
  (void)reason;
  (void)slot;
  return 0;
}
static int em11_bank_row(const gh_game_effects *e, gh_effect_view row, uint32_t tag)
{
  gh_effect_view est;
  if ((tag & 65535u) != 0x69u || !row.bytes || row.size != 0x2f0 || lookup_est(e, 0x69, tag >> 16, &est) ||
      !est.bytes || est.size < 16)
    return 0;
  const unsigned count = w(est.bytes + 4);
  const uintptr_t first = (uintptr_t)est.bytes + 16, at = (uintptr_t)row.bytes;
  return count <= (est.size - 16) / 0x2f0 && at >= first && at - first < (size_t)count * 0x2f0 &&
         (at - first) % 0x2f0 == 0;
}
int gh_effect_retired_em11_bank_is_bound(const gh_game_effects *e, gh_effect_view bank)
{
  if (!e || !e->native || e->native->owner != e || !bank.bytes || bank.size != 67712)
    return em11_bank_reject(1, 0);
  uint64_t hash = UINT64_C(14695981039346656037);
  for (size_t i = 0; i < bank.size; i++)
    hash = (hash ^ bank.bytes[i]) * UINT64_C(1099511628211);
  if (hash != UINT64_C(0xa5f1ba891b4ea2f4))
    return em11_bank_reject(2, 0);
  gh_bundle bundle;
  gh_bundle_entry a, b;
  if (gh_bundle_open(bank.bytes, bank.size, &bundle) || gh_bundle_find(&bundle, "TBL", 0, &a) ||
      gh_bundle_find(&bundle, "TBL", 1, &b))
    return em11_bank_reject(3, 0);
  const gh_effect_resource *resource = NULL;
  for (unsigned i = 0; i < 64; i++)
    if (e->resources[i].kind == 0x69) {
      resource = e->resources + i;
      break;
    }
  if (!resource || resource->tbl0.bytes != a.bytes || resource->tbl0.size != a.size ||
      resource->tbl1.bytes != b.bytes || resource->tbl1.size != b.size ||
      (!resource->releasing && resource->references != 1) || (resource->releasing && resource->references))
    return em11_bank_reject(4, 0);
  if (contains_source((uintptr_t)bank.bytes, bank.size, e->event_data.bytes))
    return em11_bank_reject(5, 0);
  const struct gh_effect_native *n = e->native;
  for (unsigned i = 0; i < 256; i++) {
    const unsigned off = 4 * (i >> 5);
    const uint32_t bit = UINT32_C(0x80000000) >> (i & 31);
    if (!(w(n->emitters + 0x26000 + off) & bit))
      continue;
    const emitter_metadata *m = n->slots + i;
    const uint8_t *v = n->emitters + i * 0x260u;
    if (!m->associated)
      return em11_bank_reject(103, i);
    const int points = contains_source((uintptr_t)bank.bytes, bank.size, m->record);
    if ((w(v + 0x18c) & 65535u) != 0x69u) {
      if (points)
        return em11_bank_reject(101, i);
      continue;
    }
    if (m->quiesced && !points)
      continue;
    if (!m->associated || !m->initialized || m->quiesced || m->actor || m->selector || m->model ||
        m->first_esp_child != -1 ||
        !((w(n->emitters + 0x26020 + off) | w(n->emitters + 0x26040 + off)) & bit) ||
        w(v + 0xf0) != 0x44fd58u || !(w(v + 0x114) & 0x40000000u) || w(v + 4) || w(v + 8) || w(v + 0x10) ||
        !points || !em11_bank_row(e, (gh_effect_view){m->record, 0x2f0}, w(v + 0x18c)))
      return em11_bank_reject(102, i);
  }
  for (unsigned i = 0; i < 1024; i++) {
    const unsigned off = 4 * (i >> 5);
    const uint32_t bit = UINT32_C(0x80000000) >> (i & 31);
    if (!(w(n->esp + 0x100000 + off) & bit))
      continue;
    const esp_metadata *m = n->esps + i;
    const uint8_t *v = n->esp + i * 0x400u;
    if (!m->associated)
      return em11_bank_reject(203, i);
    const int points = contains_source((uintptr_t)bank.bytes, bank.size, m->record.bytes) ||
                       contains_source((uintptr_t)bank.bytes, bank.size, m->texture.bytes) ||
                       contains_source((uintptr_t)bank.bytes, bank.size, m->secondary_texture.bytes);
    if ((w(v + 0x23a) & 65535u) != 0x69u) {
      if (points)
        return em11_bank_reject(201, i);
      continue;
    }
    /* A paused ESP still needs its original 2FB0E8 destructor. Only slots
   * detached by the child cleanup may retain their type without a bank. */
    if (m->em11_cleanup) {
      const uint32_t tag = w(v + 0x23a);
      if (points || !m->associated || !m->serial || !m->initialized || m->quiesced ||
          (tag != 0x00040069u && tag != 0x00090069u) ||
          (m->type != 0 && m->type != 0x14 && m->type != 0x1a && m->type != 0x26) ||
          !((w(n->esp + 0x100080 + off) | w(n->esp + 0x100100 + off)) & bit) || m->record.bytes ||
          m->texture.bytes || m->secondary_texture.bytes || m->actor || m->selector || m->light_part ||
          m->heat_model || m->source.owner || m->source.bytes || m->object.handle || m->object.model ||
          m->trail_pools || m->heat.pools || m->parent_emitter != -1 || m->parent_serial ||
          m->previous != -1 || m->next != -1 || w(v + 0xf0) != esp_vtable(m->type) || w(v + 4) ||
          w(v + 8) || w(v + 12) || w(v + 16) || w(v + 0x114) || w(v + 0x120))
        return em11_bank_reject(204, i);
      continue;
    }
    if (m->quiesced && !points)
      continue;
    if (!m->associated || !m->initialized || m->quiesced || m->actor || m->selector ||
        m->parent_emitter != -1 || m->parent_serial || m->previous != -1 || m->next != -1 ||
        m->trail_pools || m->heat.pools ||
        !((w(n->esp + 0x100080 + off) | w(n->esp + 0x100100 + off)) & bit) || !m->target120_known_null ||
        w(v + 0xf0) != esp_vtable(m->type) || w(v + 4) || w(v + 8) || w(v + 12) || w(v + 16) ||
        w(v + 0x114) || w(v + 0x120) || !points || !em11_bank_row(e, m->record, w(v + 0x23a)) ||
        m->record.bytes[0x133] != m->type)
      return em11_bank_reject(202, i);
  }
  return 1;
}
gh_effect_status gh_effect_release_retired_em11_bank(gh_game_effects *e, gh_effect_view bank)
{
  if (!gh_effect_retired_em11_bank_is_bound(e, bank))
    return GH_EFFECT_UNSUPPORTED;
  struct gh_effect_native *n = e->native;
  /* Both scans finished before any host borrow is relinquished. Original
  * payloads, masks and serial ownership still reach their deferred dtor. */
  for (unsigned i = 0; i < 256; i++) {
    const unsigned off = 4 * (i >> 5);
    const uint32_t bit = UINT32_C(0x80000000) >> (i & 31);
    if (!(w(n->emitters + 0x26000 + off) & bit) ||
        (w(n->emitters + i * 0x260u + 0x18c) & 65535u) != 0x69u || n->slots[i].quiesced)
      continue;
    emitter_metadata *m = n->slots + i;
    *m = (emitter_metadata){.serial = m->serial,
                            .associated = 1,
                            .initialized = 1,
                            .first_esp_child = -1,
                            .cleanup_stage = (w(n->emitters + 0x26040 + off) & bit) ? 1 : 2};
  }
  for (unsigned i = 0; i < 1024; i++) {
    const unsigned off = 4 * (i >> 5);
    const uint32_t bit = UINT32_C(0x80000000) >> (i & 31);
    if (!(w(n->esp + 0x100000 + off) & bit) || (w(n->esp + i * 0x400u + 0x23a) & 65535u) != 0x69u ||
        n->esps[i].quiesced || n->esps[i].em11_cleanup)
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

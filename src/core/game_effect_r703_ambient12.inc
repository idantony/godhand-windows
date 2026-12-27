/* Original R703 SSD, IDD0's two EST rows: ESP06 then ESP12.
 * The immutable SSD and canonical native slot own this actorless screen
 * capture. A retired/reused emitter is never consulted after unlink. */
int gh_effect_r703_ambient_esp12_is_bound(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  if (!e || !e->ready || !e->native || e->native->owner != e || !e->ssd.bytes || e->ssd.size != 0x680 ||
      !v || v->type != 0x12 || !v->payload || v->payload_size != 0x400 ||
      v->creator_identity != e->native->identity || v->actor || v->selector || v->light_part ||
      v->record.size != 0x2f0 || v->record.bytes != e->ssd.bytes + 0x370 || !v->target120_known_null ||
      w(v->payload + 0x120) || w(v->payload + 0x114) || w(v->payload + 0x23a) != 3 ||
      w(v->payload + 0x10c) != 0x2200u || w(v->payload + 0xf0) != 0x44eb70u)
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (size_t i = 0; i < e->ssd.size; i++)
    hash = (hash ^ e->ssd.bytes[i]) * UINT64_C(1099511628211);
  if (hash != UINT64_C(0x25860a378e8af528) ||
      !gh_effect_ambient_row_is_bound((gh_game_effects *)e, 0, v->record))
    return 0;
  const uintptr_t base = (uintptr_t)e->native->esp, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 1024u * 0x400u || (at - base) % 0x400u)
    return 0;
  const unsigned slot = (unsigned)((at - base) / 0x400u);
  const esp_metadata *m = e->native->esps + slot;
  if (!m->associated || m->quiesced || m->serial != v->serial || m->type != 0x12 ||
      m->initialized != v->initialized || m->record.bytes != v->record.bytes ||
      m->record.size != v->record.size || m->actor || m->selector || m->heat_model || m->light_part ||
      m->parent_emitter != v->parent_emitter || m->parent_serial != v->parent_serial ||
      m->previous != v->previous || m->next != v->next || !m->emitter_serial || m->emitter_slot >= 256 ||
      !m->target120_known_null ||
      !(w(e->native->esp + 0x100000 + (slot >> 5) * 4) & (0x80000000u >> (slot & 31))))
    return 0;
  if (m->parent_emitter < 0)
    return m->parent_emitter == -1 && !m->parent_serial && m->previous == -1 && m->next == -1;
  const unsigned parent = (unsigned)m->parent_emitter;
  if (parent >= 256 || parent != m->emitter_slot || m->parent_serial != m->emitter_serial)
    return 0;
  const emitter_metadata *owner = e->native->slots + parent;
  const uint8_t *p = e->native->emitters + parent * 0x260u;
  if (!owner->associated || owner->quiesced || !owner->initialized || owner->serial != m->parent_serial ||
      owner->record != v->record.bytes || owner->actor || owner->selector || owner->model ||
      owner->provider_model || w(p + 0x18c) != 3 || w(p + 0x110) != 0x2200u ||
      !(w(e->native->emitters + 0x26000 + (parent >> 5) * 4) & (0x80000000u >> (parent & 31))))
    return 0;
  int index = owner->first_esp_child, previous = -1;
  for (unsigned count = 0; index >= 0 && count < 1024; count++) {
    if (index >= 1024)
      return 0;
    const esp_metadata *child = e->native->esps + (unsigned)index;
    if (!child->associated || child->quiesced || child->parent_emitter != (int)parent ||
        child->parent_serial != owner->serial || child->previous != previous ||
        !(w(e->native->esp + 0x100000 + ((unsigned)index >> 5) * 4) &
          (0x80000000u >> ((unsigned)index & 31))))
      return 0;
    if ((unsigned)index == slot)
      return 1;
    previous = index;
    index = child->next;
  }
  return 0;
}

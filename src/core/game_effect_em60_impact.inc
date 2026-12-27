/* 1B9458 copies the projectile root into B8:05 world children. 1BA420
 * calls C8:03 with no actor; its first bone row follows 30678C's zero return. */
static int em60_projectile_impact_row(const gh_game_effects *e,unsigned bank,gh_effect_view row)
{
  const unsigned index = bank == 0xb8 ? 5u : 3u, count = bank == 0xb8 ? 8u : 5u;
  if ((bank != 0xb8 && bank != 0xc8) || !row.bytes || row.size != 0x2f0)
    return 0;
  gh_effect_view est = {0};
  if (lookup_est(e, bank, index, &est) || !est.bytes || est.size != 16 + count * 0x2f0 ||
      w(est.bytes) != 0x545345u || w(est.bytes + 4) != count)
    return 0;
  static const uint64_t impact[] = {UINT64_C(0x41b8a6b5440fdd98), UINT64_C(0x17f7d9c0a9802e6a),
                                    UINT64_C(0x4181935a28a2c4e3), UINT64_C(0x15e19962a89aebeb),
                                    UINT64_C(0xb419d4790b506183), UINT64_C(0xa08e82b4734194e0),
                                    UINT64_C(0xd7231245424b4628), UINT64_C(0x4a4ee001645568ec)};
  static const uint64_t world[] = {UINT64_C(0x35ee730a9da0e045), UINT64_C(0x981083e05866072b),
                                   UINT64_C(0x38dfefb549bd8f5a), UINT64_C(0xe99d6d8c7f0ecaf1),
                                   UINT64_C(0x1effb68d30a7a327)};
  for (unsigned i = 0; i < count; i++)
    if (row.bytes == est.bytes + 16 + i * 0x2f0) {
      uint64_t hash = UINT64_C(0xcbf29ce484222325);
      for (unsigned j = 0; j < 0x2f0; j++)
        hash = (hash ^ row.bytes[j]) * UINT64_C(0x100000001b3);
      return hash == (bank == 0xb8 ? impact[i] : world[i]);
    }
  return 0;
}
/* Issued world particles own their copied position; they do not borrow a
 * projectile which has already entered retirement. */
static int em60_projectile_impact_esp_bound(const gh_game_effects *e,const gh_effect_esp_view *v)
{
  if(r301_em70_c803_esp(e,v))return 1;
  if (!e || !e->native || e->native->owner != e || !v || !v->payload || v->payload_size != 0x400 ||
      v->creator_identity != e->native->identity || v->actor || v->selector ||
      w(v->payload + 0x23a) != 0x000500b8u || w(v->payload + 0x10c) != UINT32_MAX ||
      !em60_projectile_impact_row(e, 0xb8, v->record))
    return 0;
  uintptr_t at = (uintptr_t)v->payload, base = (uintptr_t)e->native->esp;
  if (at < base || at - base >= 1024u * 0x400u || (at - base) % 0x400u)
    return 0;
  const esp_metadata *m = e->native->esps + (at - base) / 0x400;
  return m->associated && !m->quiesced && m->serial == v->serial && m->type == v->type &&
         m->record.bytes == v->record.bytes && !m->actor && !m->selector && !m->object.handle;
}

/* World impact children do not borrow the retired projectile/shooter. */
int gh_effect_em60_impact_emitter_is_bound(const gh_game_effects *e, const gh_effect_emitter_view *v)
{
  if(r301_em70_c803_emitter(e,v))return 1;
  if (!e || !e->native || e->native->owner != e || !v || v->creator != e ||
      v->creator_identity != e->native->identity || !v->initialized || !v->payload ||
      v->payload_size != 0x260 || v->actor || v->selector || v->model || v->part ||
      w(v->payload + 0x18c) != 0x000500b8u || w(v->payload + 0x110) != UINT32_MAX ||
      w(v->payload + 0xf0) != 0x44fd58u || !em60_projectile_impact_row(e, 0xb8, v->record))
    return 0;
  uintptr_t at = (uintptr_t)v->payload, base = (uintptr_t)e->native->emitters;
  if (at < base || at - base >= 256u * 0x260u || (at - base) % 0x260u)
    return 0;
  const emitter_metadata *m = e->native->slots + (at - base) / 0x260;
  return m->associated && m->initialized && !m->quiesced && m->serial == v->serial &&
         m->record == v->record.bytes && !m->actor && !m->selector && !m->model && !m->object.handle;
}
int gh_effect_em60_impact_esp_is_bound(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  return em60_projectile_impact_esp_bound(e, v);
}

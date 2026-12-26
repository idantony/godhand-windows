/* Original EM76 EFF+2270 CD:19/13, exact immutable row identities. */
static int om36a_effect_row(const gh_game_effects *e, unsigned index, gh_effect_view row)
{
  if ((index != 0x19 && index != 0x13) || !row.bytes || row.size != 0x2f0)
    return 0;
  const unsigned count = index == 0x19 ? 3 : 7;
  static const uint64_t tail[3] = {UINT64_C(0xc576e7523a3723a6), UINT64_C(0x02af5321e8f152ac),
                                   UINT64_C(0x236ec0a1488a4c61)};
  static const uint64_t impact[7] = {UINT64_C(0x47b472f4d8b2b0b4), UINT64_C(0xf8bf771626a1bb57),
                                     UINT64_C(0xc3cafddf85813979), UINT64_C(0x4be6563570cc51e5),
                                     UINT64_C(0x7182d8a85967f545), UINT64_C(0xbdb6899b3ef7caaa),
                                     UINT64_C(0x4a1e05eda46c77b0)};
  gh_effect_view est;
  if (lookup_est(e, 0xcd, index, &est) || !est.bytes || est.size != 16 + count * 0x2f0 ||
      w(est.bytes) != 0x545345u || w(est.bytes + 4) != count)
    return 0;
  for (unsigned i = 0; i < count; i++)
    if (row.bytes == est.bytes + 16 + i * 0x2f0) {
      uint64_t h = UINT64_C(14695981039346656037);
      for (unsigned j = 0; j < 0x2f0; j++)
        h = (h ^ row.bytes[j]) * UINT64_C(1099511628211);
      return h == (index == 0x19 ? tail[i] : impact[i]);
    }
  return 0;
}
static int om36a_captured_owner(const object_effect_owner *owner, const gh_object_source_witness *source,
                                const gh_title_player_view *actor)
{
  if (!owner || !source || !object_owner_live(owner))
    return 0;
  const gh_om_factory *f = NULL;
  const gh_om_object *o = gh_om_r700_36a_effect_owner(owner->model, &f);
  return o && f == owner->factory && o->handle == owner->handle && actor == &o->view &&
         source->owner == o->resource_manager &&
         !gh_game_objects_validate_source(source->owner, source, o->resource.bytes,
                                          o->resource.file_extent);
}
/*306838 copies the world point. Its children no longer borrow the36A. */
static int om36a_impact_esp_bound(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  if (!e || !e->native || e->native->owner != e || !v || !v->payload || v->payload_size != 0x400 ||
      v->creator_identity != e->native->identity || v->actor || v->selector ||
      w(v->payload + 0x23a) != 0x001300cdu || w(v->payload + 0x10c) != UINT32_MAX ||
      !om36a_effect_row(e, 0x13, v->record))
    return 0;
  uintptr_t at = (uintptr_t)v->payload, base = (uintptr_t)e->native->esp;
  if (at < base || at - base >= 1024u * 0x400u || (at - base) % 0x400u)
    return 0;
  const esp_metadata *m = e->native->esps + (at - base) / 0x400;
  return m->associated && !m->quiesced && m->serial == v->serial && m->type == v->type &&
         m->record.bytes == v->record.bytes && !m->actor && !m->selector && !m->object.handle;
}

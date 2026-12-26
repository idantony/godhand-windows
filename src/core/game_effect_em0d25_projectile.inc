/* Shared CORE58:40/41, immutable original rows; subtype13 has its own birth proof. */
static int em0d25_projectile_row(const gh_game_effects *e, unsigned index, gh_effect_view row)
{
  static const uint64_t tail[] = {UINT64_C(0x076689e14b7a4645), UINT64_C(0xf7415433544d8d92),
                                  UINT64_C(0x577589b22b1ca600), UINT64_C(0x7615fa9e1bfefd48)};
  static const uint64_t impact[] = {UINT64_C(0x27de6c6f2b0af454), UINT64_C(0x6e8d0696a177aab3),
                                    UINT64_C(0xe251e8a98a42341f), UINT64_C(0xd939028df6bd0d16),
                                    UINT64_C(0x9c63cf4e0878a313)};
  if ((index != 0x40 && index != 0x41) || !row.bytes || row.size != 0x2f0)
    return 0;
  gh_effect_view est;
  unsigned count = index == 0x40 ? 4 : 5;
  if (lookup_est(e, 0x58, index, &est) || !est.bytes || est.size != 16 + count * 0x2f0 ||
      w(est.bytes) != 0x545345 || w(est.bytes + 4) != count)
    return 0;
  for (unsigned i = 0; i < count; i++)
    if (row.bytes == est.bytes + 16 + i * 0x2f0) {
      uint64_t h = UINT64_C(14695981039346656037);
      for (unsigned j = 0; j < 0x2f0; j++)
        h = (h ^ row.bytes[j]) * UINT64_C(1099511628211);
      return h == (index == 0x40 ? tail[i] : impact[i]);
    }
  return 0;
}
static int em0d25_projectile_captured(const object_effect_owner *owner,
                                      const gh_object_source_witness *source,
                                      const gh_title_player_view *actor)
{
  if (!owner || !source || !object_owner_live(owner))
    return 0;
  const gh_om_factory *f = NULL;
  const gh_om_object *o = gh_om3be_em0d25_registered_owner(owner->model, &f);
  return o && f == owner->factory && o->handle == owner->handle && actor == &o->view &&
         source->owner == o->resource_manager &&
         !gh_game_objects_validate_source(source->owner, source, o->resource.bytes,
                                          o->resource.file_extent);
}

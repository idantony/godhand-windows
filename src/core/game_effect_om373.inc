/*OriginalCD1A four exact part0 rows. CD13 shares the seven world rows
 *already recovered for36A, with its own373 issuing callback. */
static int om373_effect_row(const gh_game_effects *e, unsigned index, gh_effect_view row)
{
  if (index == 0x13)
    return om36a_effect_row(e, index, row);
  if (index != 0x1a || !row.bytes || row.size != 0x2f0)
    return 0;
  static const uint64_t hashes[] = {UINT64_C(0x1d7ca52dadff0d91), UINT64_C(0x6a8b2ae2e49312de),
                                    UINT64_C(0xa12f01109992371b), UINT64_C(0xcc3f84d65ff41f7e)};
  gh_effect_view est;
  if (lookup_est(e, 0xcd, index, &est) || !est.bytes || est.size != 16 + 4 * 0x2f0 ||
      w(est.bytes) != 0x545345 || w(est.bytes + 4) != 4)
    return 0;
  for (unsigned i = 0; i < 4; i++)
    if (row.bytes == est.bytes + 16 + i * 0x2f0) {
      uint64_t h = UINT64_C(14695981039346656037);
      for (unsigned j = 0; j < 0x2f0; j++)
        h = (h ^ row.bytes[j]) * UINT64_C(1099511628211);
      return h == hashes[i];
    }
  return 0;
}
/* An already-issued effect retains the actual model until Kill8 has
 *audited and detached it. Derived HitArea release is not model retirement. */
static int om373_captured_owner(const object_effect_owner *owner, const gh_object_source_witness *source,
                                const gh_title_player_view *actor)
{
  if (!owner || !source || !actor || !object_owner_live(owner))
    return 0;
  void *raw = NULL;
  const gh_om_factory *f = owner->factory;
  if (!f || !f->bindings.work || owner->pools != f->bindings.pools || !owner->model ||
      owner->model->pools != owner->pools ||
      gh_room_object_lookup(owner->pools, owner->handle, GH_ROOM_OBJECT_OM, f, &raw))
    return 0;
  const gh_om_object *o = raw;
  if (!gh_om_r700_373_resource(o) || !o->registered || o->stage != 4 || o->handle != owner->handle ||
      !o->initialization || actor != &o->view || owner->model->root.bytes != o->view.bytes ||
      owner->model->part_count != 2 || owner->model->work != f->bindings.work ||
      f->bindings.work->room != 0x700 || source->owner != o->resource_manager ||
      source->kind != o->resource.source.kind || source->bytes != o->resource.source.bytes ||
      source->size != o->resource.source.size ||
      source->owner_identity != o->resource.source.owner_identity ||
      source->generation != o->resource.source.generation ||
      gh_game_objects_validate_source(source->owner, source, o->resource.bytes, o->resource.file_extent))
    return 0;
  const gh_om382_state *s = (const gh_om382_state *)o->initialization;
  return &s->common.model == owner->model && s->common.object == o && s->common.stage == 6 &&
         s->common.bindings == f->bindings.initializer && s->r700_373_launcher &&
         w(o->view.bytes + 0x670) == s->r700_373_launcher && w(o->view.bytes + 0x214) == 0x42aa98;
}

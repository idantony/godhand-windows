/* Actual R507 placed OM333: common1BC0A0 door, own OM33 DAT.
 * Mutable turn phase is checked only at issuance, never for finite tails. */
static int r507_door_voice_owner(const gh_actor_model *m)
{
  if (!m || !m->work || m->work->room != 0x507 || m->native_identity != m || !m->ready || !m->parts_ready ||
      !m->root.bytes || m->root.size != 0x8f0 || m->root.original_vtable214 != 0x425d48 ||
      w(m->root.bytes + 0x214) != 0x425d48 || h(m->root.bytes + 0x2fe) != 0x333)
    return 0;
  const gh_om_factory *f = NULL;
  const gh_om_object *o = gh_om_registered_model_owner(m, &f);
  if (!o || !f || f->bindings.work != m->work || o->runtime_created || o->stage != 7 ||
      o->source.type != 0x333 || !o->source.bytes || o->view.bytes != m->root.bytes || !o->initialization ||
      &o->initialization->model != m || !o->initialization->geometry_state.complete ||
      o->initialization->geometry_state.object != o || !o->resource_manager || o->resource.kind != 0x333 ||
      !o->resource.bytes || !o->resource.file_extent_known || o->resource.file_extent != 13216u ||
      o->resource.size < 13216u ||
      gh_game_objects_validate_source(o->resource_manager, &o->resource.source, o->resource.bytes, 13216u))
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (size_t i = 0; i < 13216u; ++i)
    hash = (hash ^ o->resource.bytes[i]) * UINT64_C(1099511628211);
  return hash == UINT64_C(0x0032b9e8f638bc28);
}

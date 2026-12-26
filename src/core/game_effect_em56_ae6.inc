/* AE6 is an attached type25 Init trail. Capture its native owner,
 *then keep that exact handle/resource generation after the shooter changes AI. */
static const gh_om_object *em56_ae6_owner(const gh_actor_model *m, const gh_om_factory **factory)
{
  if (factory)
    *factory = NULL;
  if (!m || m->native_identity != m || !m->bound || !m->ready || !m->parts_ready || !m->work ||
      (m->work->room != 0x406 && m->work->room != 0x806) || !m->pools)
    return NULL;
  const gh_room_pools *p = m->pools;
  if (!p->initialized || !p->objects || p->object_slots > p->object_capacity)
    return NULL;
  for (size_t i = 0; i < p->object_slots; i++) {
    const gh_room_object_binding *b = p->objects + i;
    if (b->kind != GH_ROOM_OBJECT_OM || !b->owner || !b->object)
      continue;
    const gh_om_factory *f = b->owner;
    const gh_om_object *o = b->object;
    if (!f->bound || f->bindings.pools != p || f->bindings.work != m->work || !o->registered ||
        !o->runtime_created || o->runtime_kind != 0x3be || o->runtime_resource_id != 0xffff ||
        o->stage != 4 || o->handle != b->handle || o->source.bytes || o->view.bytes != m->root.bytes ||
        o->view.size != 0x630 || o->view.original_vtable214 != 0x4290c8 || !o->initialization ||
        !o->resource_manager || !o->resource.file_extent_known || o->resource.kind != 0x3be ||
        gh_game_objects_validate_source(o->resource_manager, &o->resource.source, o->resource.bytes,
                                        o->resource.file_extent))
      continue;
    const gh_om3be_state *s = (const gh_om3be_state *)o->initialization;
    const gh_object_view *r = &s->r406_resource;
    if (m != &s->common.model || s->common.object != o || s->common.stage != 3 || s->stage < 7 ||
        s->stage > 9 || w(o->view.bytes + 0x610) != 25 || !s->r406_issued || !s->r406_shooter ||
        s->shooter != &s->r406_shooter->object.view || r->kind != 0x256 || !r->source.owner ||
        !r->file_extent_known ||
        gh_game_objects_validate_source(r->source.owner, &r->source, r->bytes, r->file_extent))
      continue;
    void *live = NULL;
    gh_actor_model *canonical = NULL;
    if (gh_room_object_lookup(p, b->handle, GH_ROOM_OBJECT_OM, f, &live) || live != o ||
        gh_om_factory_model_at(f, b->handle, &canonical) || canonical != m)
      continue;
    if (factory)
      *factory = f;
    return o;
  }
  return NULL;
}
static int em56_ae6_row(const gh_game_effects *e, gh_effect_view row)
{
  if (!e || !row.bytes || row.size != 0x2f0)
    return 0;
  gh_effect_view est;
  if (lookup_est(e, 0xae, 6, &est) || !est.bytes || est.size != 16 + 2 * 0x2f0 ||
      w(est.bytes) != 0x545345 || w(est.bytes + 4) != 2)
    return 0;
  for (unsigned i = 0; i < 2; i++)
    if (row.bytes == est.bytes + 16 + i * 0x2f0) {
      static const uint64_t hashes[] = {UINT64_C(0x453b86a4595eec0d), UINT64_C(0x88c00e1e04801fd1)};
      uint64_t hash = UINT64_C(0xcbf29ce484222325);
      for (unsigned j = 0; j < 0x2f0; j++)
        hash = (hash ^ row.bytes[j]) * UINT64_C(0x100000001b3);
      return hash == hashes[i];
    }
  return 0;
}
static int em56_ae6_captured(const object_effect_owner *owner, const gh_object_source_witness *source,
                             const gh_title_player_view *actor)
{
  if (!owner || !source || !object_owner_live(owner))
    return 0;
  const gh_om_factory *f = NULL;
  const gh_om_object *o = em56_ae6_owner(owner->model, &f);
  return o && f == owner->factory && o->handle == owner->handle && actor == &o->view &&
         source->owner == o->resource_manager &&
         !gh_game_objects_validate_source(source->owner, source, o->resource.bytes,
                                          o->resource.file_extent);
}

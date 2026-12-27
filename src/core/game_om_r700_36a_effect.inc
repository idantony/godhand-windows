/*1CD9C0 owns the registered projectile, independently of its creator's AI. */
const gh_om_object *gh_om_r700_36a_effect_owner(const gh_actor_model *m, const gh_om_factory **factory)
{
  if (factory)
    *factory = NULL;
  if (!m || m->native_identity != m || !m->work || (m->work->room != 0x700 && m->work->room != 0x401) || !m->pools || !m->bound ||
      !m->ready || !m->parts_ready || m->part_count != 2 || !m->root.bytes || m->root.size != 0x790 ||
      m->root.original_vtable214 != 0x42aa98 || word(m->root.bytes + 0x214) != 0x42aa98 ||
      half(m->root.bytes + 0x2fe) != 0x36a)
    return NULL;
  const gh_room_pools *pools = m->pools;
  if (!pools->initialized || !pools->objects || pools->object_slots > pools->object_capacity)
    return NULL;
  for (size_t i = 0; i < pools->object_slots; i++) {
    const gh_room_object_binding *b = pools->objects + i;
    void *same = NULL;
    if (b->kind != GH_ROOM_OBJECT_OM || !b->owner || !b->object ||
        gh_room_object_lookup(pools, b->handle, GH_ROOM_OBJECT_OM, b->owner, &same) || same != b->object)
      continue;
    const gh_om_factory *f = b->owner;
    const gh_om_object *o = b->object;
    if (!f->bound || f->bindings.work != m->work || f->bindings.pools != pools ||
        !gh_om_r700_36a_resource(o) || o->stage != 4 || !o->registered || o->handle != b->handle ||
        o->resource_manager != f->bindings.room_objects || !o->initialization ||
        o->view.bytes != m->root.bytes || o->view.alias_f0 != m->root.alias_f0)
      continue;
    const gh_om382_state *s = (const gh_om382_state *)o->initialization;
    if (&s->common.model != m || s->common.object != o || s->common.stage != 6 ||
        s->common.bindings != f->bindings.initializer || !word(o->view.bytes + 0x670))
      continue;
    if (factory)
      *factory = f;
    return o;
  }
  return NULL;
}
int gh_om_r700_36a_effect_request(const gh_actor_model *m, const gh_effect_create_call *c)
{
  const gh_om_object *o = gh_om_r700_36a_effect_owner(m, NULL);
  if (!o || !c || !c->active || c->identity != c)
    return 0;
  const gh_om382_state *s = (const gh_om382_state *)o->initialization;
  const uint8_t *p = o->view.bytes;
  if (p[0x2f4] || p[0x2f5] != 0x11 || p[0x2f7] || c->request.bank != 0xcd || c->configuration_model ||
      c->attachment_selector || c->configuration_nested_group || c->configuration_nested_scale ||
      c->configuration_nested_flags || c->configuration_scale_explicit)
    return 0;
  if (c == &s->dagger_effect[0])
    return !p[0x2f6] && !s->dagger_setup && c->request.index == 0x19 && c->request.actor == &o->view &&
           c->request.mode == 8 && c->request.selector == -1 && !c->configuration_positioned;
  return c == &s->landing_effect && p[0x2f6] == 2 && s->dagger_impact_stage == 1 &&
         c->request.index == 0x13 && !c->request.actor && c->request.mode == -1 &&
         c->request.selector == -1 && c->configuration_positioned && !c->configuration_positioned_yaw &&
         !memcmp(c->configuration_positioned_position, o->view.alias_f0, 12);
}

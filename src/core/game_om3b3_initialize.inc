/* Original316380/1B39D0 and virtual1B3AB8, exact OM B3 resource. */
int gh_om3b3_resource(const gh_om_object *o)
{
  if (!o || !o->runtime_created || o->runtime_kind != 0x3b3 || o->source.bytes ||
      o->runtime_resource_id != 0xffff || !o->r300_3b3_factory || !o->r300_3b3_factory->bound ||
      !o->r300_3b3_factory->bindings.work || o->r300_3b3_factory->bindings.work->room != 0x300 ||
      !o->view.bytes || o->view.size != 0x970 || o->view.original_vtable214 != 0x428778 ||
      w(o->view.bytes + 0x214) != 0x428778 || o->resource.kind != 0x3b3 || !o->resource.file_extent_known ||
      o->resource.file_extent != 67040 || o->resource.file_extent > o->resource.size ||
      !o->resource.source.owner ||
      gh_game_objects_validate_source(o->resource.source.owner, &o->resource.source, o->resource.bytes,
                                      o->resource.file_extent))
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (size_t i = 0; i < o->resource.file_extent; i++)
    hash = (hash ^ o->resource.bytes[i]) * UINT64_C(1099511628211);
  return hash == UINT64_C(0xc2c7933caf326256);
}
const gh_om_object *gh_om3b3_registered_owner(const gh_actor_model *m, const gh_om_factory **out)
{
  if (out)
    *out = NULL;
  if (!m || !m->work || m->work->room != 0x300 || !m->pools || m->native_identity != m)
    return NULL;
  const gh_room_pools *p = m->pools;
  for (size_t i = 0; i < p->object_slots; i++) {
    const gh_room_object_binding *slot = p->objects + i;
    if (!slot->handle || slot->kind != GH_ROOM_OBJECT_OM || !slot->object || !slot->owner)
      continue;
    const gh_om_object *o = slot->object;
    const gh_om_factory *f = slot->owner;
    if (o->r300_3b3_factory != f || !gh_om3b3_resource(o) || !o->registered || o->stage != 4 ||
        !o->initialization)
      continue;
    const gh_om3b3_state *s = (const gh_om3b3_state *)o->initialization;
    if (&s->common.model == m && s->common.object == o && s->stage == 8 && m->root.bytes == o->view.bytes &&
        m->work == f->bindings.work && m->pools == f->bindings.pools) {
      if (out)
        *out = f;
      return o;
    }
  }
  return NULL;
}
gh_scene_placement_status gh_om3b3_construct_001b39d0(void *memory, size_t size, gh_title_player_view *out)
{
  if (!memory || !out || size != 0x970)
    return GH_PLACE_ARGUMENT;
  gh_scene_placement_status status = gh_om_base_construct_001b6e90(memory, size, out);
  if (status)
    return status;
  uint8_t *p = memory;
  put(p, 0x214, 0x428778);
  out->original_vtable214 = 0x428778;
  put(p, 0x600, 0);
  for (unsigned i = 0; i < 8; i++) {
    uint8_t *r = p + 0x660 + 0x60 * i;
    for (unsigned j = 0; j < 5; j++) {
      memset(r + 16 * j, 0, 12);
      put(r, 16 * j + 12, 0x3f800000);
    }
    r[0x54] = 0;
  }
  const unsigned offsets[] = {0x648, 0x64c, 0x650, 0x654, 0x658};
  for (unsigned i = 0; i < 5; i++)
    put(p, offsets[i], 0);
  return GH_PLACE_OK;
}
static gh_scene_placement_status om3b3_area(gh_om3b3_state *s, unsigned i)
{
  const gh_om_initializer_bindings *b = s->common.bindings;
  gh_om_object *o = s->common.object;
  gh_hitarea_object *areas[] = {&s->hurt, &s->attack, &s->contact};
  gh_hitarea_object *a = areas[i];
  uint32_t pc = 0;
  if (!s->created[i]) {
    int nonnull = 0;
    gh_hitarea_status e = i ? gh_hitarea_object_create_001fe0e8(b->init, &o->view, i == 1, a, &nonnull, &pc)
                            : gh_hitarea_object_create_001fe218(b->init, &o->view, 2, a, &nonnull, &pc);
    if (e)
      return fail(&s->common, pc ? pc : (i ? 0x1fe0e8 : 0x1fe218), GH_PLACE_UNSUPPORTED);
    s->created[i] = (uint8_t)(nonnull ? 1 : 2);
  }
  if (s->created[i] == 1 && !s->shaped[i]) {
    const gh_actor_part *root = NULL;
    if (!b->shapes || gh_actor_model_part_at(&s->common.model, 0, &root) || !root || !root->bytes)
      return fail(&s->common, 0x1fdc00, GH_PLACE_UNSUPPORTED);
    const uint32_t zero[3] = {0};
    volatile float radius = .8f * (i ? 1.8f : .7f);
    uint32_t rb;
    memcpy(&rb, (const void *)&radius, 4);
    int index;
    if (gh_hitarea_add_cylinder_001fdc00(a, b->shapes, root->bytes + 0x80, zero, zero, 0x400ccccd, rb,
                                         &index, &pc))
      return fail(&s->common, pc ? pc : 0x1fdc00, GH_PLACE_UNSUPPORTED);
    if (gh_hitarea_object_set_active_001fd668(a, i == 0, &pc))
      return fail(&s->common, pc ? pc : 0x1fd668, GH_PLACE_UNSUPPORTED);
    if (i) {
      uint16_t effect = i == 1 ? 0x3e : 0x2f;
      memcpy(a->bytes + 0x46, &effect, 2);
      put(a->bytes, 0x4c, 20);
      effect = 0xf0;
      memcpy(a->bytes + 0x44, &effect, 2);
      put(a->bytes, 0x40, 0);
    }
    s->shaped[i] = 1;
  }
  return GH_PLACE_OK;
}
gh_scene_placement_status gh_om3b3_initialize_001b3ab8(gh_om3b3_state *s, gh_om_object *o,
                                                       const gh_om_initializer_bindings *b, int *out)
{
  if (!s || !o || !b || !out || !gh_om3b3_resource(o) || !b->init || !b->shapes || !b->dynamic)
    return GH_PLACE_ARGUMENT;
  *out = 0;
  gh_scene_placement_status status;
  if (!s->stage) {
    int original = 0;
    status = gh_om_common_initialize_001b6fb8(&s->common, o, b, &original);
    if (status || !original)
      return status ? status : GH_PLACE_UNSUPPORTED;
    s->stage = 1;
  }
  while (s->stage <= 3) {
    status = om3b3_area(s, s->stage - 1);
    if (status)
      return status;
    ++s->stage;
  }
  uint8_t *p = o->view.bytes;
  if (s->stage == 4) {
    static const uint8_t attributes[96] = {
        0, 0, 2, 0, 80, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 80, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 1, 0, 80, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 80, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 1, 0, 80, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 80, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    const gh_actor_part *root = NULL;
    if (gh_actor_model_part_at(&s->common.model, 0, &root) || !root || !root->bytes)
      return fail(&s->common, 0x12ead8, GH_PLACE_UNSUPPORTED);
    const float offset[3] = {0, 1.1f, 0}, rot[3] = {0}, size[3] = {.8f, 2.2f, .8f};
    int nonnull = 0;
    if (gh_scene_dynamic_box_create_0012ead8(b->dynamic, &o->view, root->bytes + 0x80, offset, rot, size,
                                             attributes, &s->box, &nonnull))
      return fail(&s->common, 0x12ead8, GH_PLACE_UNSUPPORTED);
    if (s->box && gh_scene_dynamic_box_bind_slot(b->dynamic, s->box, &s->box))
      return fail(&s->common, 0x12ead8, GH_PLACE_UNSUPPORTED);
    s->stage = 5;
  }
  if (s->stage == 5) {
    uint16_t hp = 75;
    memcpy(p + 0x548, &hp, 2);
    memcpy(p + 0x54a, &hp, 2);
    put(p, 0x5b8, w(p + 0x5b8) | 0x108);
    put(p, 0x600, w(p + 0x600) | 4);
    const unsigned zeros[] = {0x604, 0x610, 0x620, 0x630, 0x638, 0x648};
    for (unsigned i = 0; i < 6; i++)
      put(p, zeros[i], 0);
    memset(p + 0x608, 0, 4);
    memset(p + 0x2f4, 0, 3);
    put(p, 0x60c, 0x3d888889);
    put(p, 0x614, 0x3b91a2b4);
    put(p, 0x618, 0x3b91a2b4);
    put(p, 0x61c, 0x3f20d97c);
    put(p, 0x624, 0x3d2b92a6);
    put(p, 0x628, 0x3d2b92a6);
    put(p, 0x62c, 0x42b40000);
    put(p, 0x634, 0x43160000);
    s->stage = 6;
  }
  if (s->stage == 6) {
    for (unsigned i = 0; i < s->common.model.script.mesh_count; i++) {
      const gh_actor_node_packets *n;
      if (gh_actor_model_packet_at(&s->common.model, i, &n))
        return fail(&s->common, 0x1b7280, GH_PLACE_UNSUPPORTED);
      if (n->node[0x40c] == 0 || n->node[0x40c] == 1)
        put(n->node, 0x380, w(n->node + 0x380) & ~1u);
      else if (n->node[0x40c] == 0x40)
        put(n->node, 0x380, w(n->node + 0x380) | 1u);
    }
    for (unsigned i = 1; i < 8 && i < s->common.model.part_count; i++) {
      const gh_actor_part *part;
      if (gh_actor_model_part_at(&s->common.model, i, &part))
        return fail(&s->common, 0x1b3fd0, GH_PLACE_UNSUPPORTED);
      put(part->bytes, 0x154, w(part->bytes + 0x154) | 0x18);
    }
    s->stage = 8;
  }
  *out = 1;
  return GH_PLACE_OK;
}
gh_scene_placement_status gh_om3b3_set_point_table_001b5180(gh_om_object *o, const float (*points)[4],
                                                            unsigned count)
{
  if (!gh_om3b3_resource(o) || !o->initialization || !points || count > 65535)
    return GH_PLACE_ARGUMENT;
  gh_om3b3_state *s = (gh_om3b3_state *)o->initialization;
  if (s->stage != 8)
    return GH_PLACE_ARGUMENT;
  s->points = points;
  s->point_count = count;
  uint16_t n = (uint16_t)count;
  memcpy(o->view.bytes + 0x608, &n, 2);
  return GH_PLACE_OK;
}
gh_scene_placement_status gh_om3b3_set_next_point_001b5190(gh_om_object *o, unsigned next)
{
  if (!gh_om3b3_resource(o) || !o->initialization)
    return GH_PLACE_ARGUMENT;
  gh_om3b3_state *s = (gh_om3b3_state *)o->initialization;
  const uint16_t n = (uint16_t)next;
  if (n < s->point_count)
    memcpy(o->view.bytes + 0x60a, &n, 2);
  return GH_PLACE_OK;
}
gh_scene_placement_status gh_om3b3_release_collision_001b55a0(gh_om3b3_state *s)
{
  if (!s)
    return GH_PLACE_ARGUMENT;
  const gh_om_initializer_bindings *b = s->common.bindings;
  gh_om_object *o = s->common.object;
  if (!b || !o || !o->view.bytes || o->view.size != 0x970) {
    if (s->box || s->created[0] == 1 || s->created[1] == 1 || s->created[2] == 1)
      return GH_PLACE_ARGUMENT;
    return GH_PLACE_OK; /* Constructor/failed prefix has allocated no derived slots. */
  }
  uint8_t *p = o->view.bytes;
  uint32_t pc = 0;
  /* Original1B55B0: dynamic64C precedes B650, A654 and A658. */
  if (s->box) {
    gh_scene_dynamic_box_view view;
    if (!b->dynamic || gh_scene_dynamic_box_view_at(b->dynamic, s->box, &view) || !view.actor ||
        view.actor->bytes != o->view.bytes || view.actor->size != o->view.size ||
        gh_scene_dynamic_box_abort(b->dynamic, s->box))
      return fail(&s->common, 0x12ec58, GH_PLACE_UNSUPPORTED);
    s->box = NULL;
  }
  put(p, 0x64c, 0);
  gh_hitarea_object *areas[] = {&s->hurt, &s->attack, &s->contact};
  for (unsigned n = 0; n < 3; n++) {
    if (s->created[n] == 1) {
      /* The typed pool receipt retains group/serial and authenticates native A/B release. */
      int original = 0;
      if (gh_hitarea_object_clear_shapes_001fd580(areas[n], &original, &pc) ||
          gh_hitarea_object_release_empty_001fe278(areas[n], &pc))
        return fail(&s->common, pc ? pc : (n ? 0x1fe148 : 0x1fe278), GH_PLACE_UNSUPPORTED);
      s->created[n] = 0;
      s->shaped[n] = 0;
    }
    put(p, 0x650 + 4 * n, 0);
  }
  return GH_PLACE_OK;
}
/* A captured destructor receipt is used only after strict live-owner admission.
 * The original base destructor rewrites214 and releases its resource before
 * model retirement. Neither event invalidates that same in-flight destructor. */
const gh_om_object *gh_om3b3_retirement_owner(const gh_actor_model *m)
{
  if (!m || m->native_identity != m || !m->pools || !m->work || m->work->room != 0x300)
    return NULL;
  for (size_t n = 0; n < m->pools->object_slots; n++) {
    const gh_room_object_binding *b = m->pools->objects + n;
    if (!b->handle || b->kind != GH_ROOM_OBJECT_OM || !b->object || !b->owner)
      continue;
    const gh_om_object *o = b->object;
    const gh_om_factory *f = b->owner;
    if (!o->runtime_created || o->runtime_kind != 0x3b3 || o->runtime_resource_id != 0xffff ||
        o->source.bytes || !o->registered || o->handle != b->handle || o->r300_3b3_factory != f ||
        !f->bound || f->bindings.pools != m->pools || f->bindings.work != m->work || o->stage != 4 ||
        !o->initialization || !o->view.bytes || o->view.size != 0x970 ||
        o->view.original_vtable214 != 0x428778)
      continue;
    const gh_om3b3_state *s = (const gh_om3b3_state *)o->initialization;
    const uint32_t vt = w(o->view.bytes + 0x214);
    if (s->retirement_authorized == 1 && s->stage == 8 && s->common.object == o && &s->common.model == m &&
        m->root.bytes == o->view.bytes && (w(o->view.bytes + 0x250) & 0xa0000000u) == 0xa0000000u &&
        (vt == 0x428778 || vt == 0x428a20 || vt == 0x44ae28 || vt == 0x41ebe8 || vt == 0x41eaf0 ||
         vt == 0x41ea90))
      return o;
  }
  return NULL;
}
gh_scene_placement_status gh_om3b3_abort(gh_om3b3_state *s)
{
  gh_scene_placement_status status = gh_om3b3_release_collision_001b55a0(s);
  if (status)
    return status;
  return gh_om_initialize_abort(&s->common);
}

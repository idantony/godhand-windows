#include "game_enemy_move.h"
#include "game_actor_motion_late_take.h"
/* Native2080B8+2268: original padded member, never standalone OM73. */
int gh_om_r700_373_view(const gh_object_view *v)
{
  if (!v || v->kind != 0x373 || !v->bytes || !v->file_extent_known || v->file_extent != 56320u ||
      v->file_extent > v->size || !v->source.owner || v->source.kind != 0x373 ||
      gh_game_objects_validate_source(v->source.owner, &v->source, v->bytes, v->file_extent))
    return 0;
  uint64_t h = UINT64_C(14695981039346656037);
  for (size_t i = 0; i < v->file_extent; i++)
    h = (h ^ v->bytes[i]) * UINT64_C(1099511628211);
  return h == UINT64_C(0x58f2b0b2b03a3885);
}
int gh_om_r700_373_resource(const gh_om_object *o)
{
  return o && o->runtime_created && o->runtime_kind == 0x373 && o->runtime_resource_id == 0xffff &&
         !o->source.bytes && o->view.size == 0x790 && o->view.original_vtable214 == 0x42aa98 &&
         o->acquired && o->resource_manager == o->resource.source.owner &&
         gh_om_r700_373_view(&o->resource);
}
static int r700_373_source(const gh_enemy_entry *e)
{
  const gh_actor_model *model = e ? &e->initialize.model.model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_late_boss *b = model ? gh_late_take_profile(model) : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  if (!b || b->dependency != 0x276 || !m || !s || s->runtime.entry != e || s->runtime.motion != m ||
      s->pending_ai_pc != 0x22c1a8 || s->substate67_stage != 238 || !e->published || !e->handle ||
      !gh_enemy_entry_model_has_registered_resource(model) || e->resource.kind != 0x276 ||
      e->resource.file_extent != 5777856u || e->initialize.model.occurrence || model->part_count != 33 ||
      m->b.model != model || m->b.resource != e->resource.bytes ||
      m->b.resource_bytes != e->resource.file_extent || !m->bound || !m->complete || !m->sequence_valid ||
      m->start_frame_bits || m->blend_frames != 3 || m->sequence_stage || m->sequence_pending ||
      m->step_stage || !gh_actor_motion_matches_enemy_call(e, m, m->flags, 1, 0))
    return 0;
  const uint8_t *p = e->object.view.bytes, *r = e->resource.bytes;
  if (half(p + 0x2f4) != 0x3a00 || p[0x2f6] != 1 || p[0x2f7] > 1 || p[0x17c3] > 1 ||
      m->flags != 2u * p[0x17c3] || (int16_t)half(p + 0x54a) <= 0 || m->motion.offset != word(r + 0x22e0) ||
      (m->sequence_offset != word(r + 0x22e4) && m->sequence_offset != word(r + 0x22e8)) ||
      !isfinite(m->sequence_time) || !isfinite(m->sequence_window) || m->sequence_window <= 0 ||
      memcmp(p + 0x41c, &m->sequence_time, 4))
    return 0;
  const size_t seq = m->sequence_offset, n = e->resource.file_extent;
  if (seq > n || n - seq < 32)
    return 0;
  const unsigned at = half(r + seq + 16), count = half(r + seq + 18);
  if (memcmp(r + seq, "SEQ", 4) || at < 32 || at > n - seq || count > (n - seq - at) / 8)
    return 0;
  const unsigned mask =
      gh_actor_sequence_interval_mask(r + seq + at, count, m->sequence_time, m->sequence_window);
  return (mask & 1u) && half(p + 0x3ac) == mask;
}
const gh_om_object *gh_om_r700_373_registered_owner(const gh_actor_model *m, const gh_om_factory **factory)
{
  if (factory)
    *factory = NULL;
  if (!m || m->native_identity != m || !m->work || m->work->room != 0x700 || !m->pools ||
      !m->pools->initialized || !m->pools->objects || m->pools->object_slots > m->pools->object_capacity ||
      !m->bound || !m->ready || !m->parts_ready || m->part_count != 2 || !m->root.bytes ||
      m->root.size != 0x790 || m->root.original_vtable214 != 0x42aa98 ||
      word(m->root.bytes + 0x214) != 0x42aa98 || half(m->root.bytes + 0x2fe) != 0x373)
    return NULL;
  for (size_t i = 0; i < m->pools->object_slots; i++) {
    const gh_room_object_binding *b = m->pools->objects + i;
    void *same = NULL;
    if (b->kind != GH_ROOM_OBJECT_OM || !b->owner || !b->object)
      continue;
    const gh_om_factory *f = b->owner;
    const gh_om_object *o = b->object;
    if (!f->bound || f->bindings.pools != m->pools || f->bindings.work != m->work ||
        !gh_om_r700_373_resource(o) || !o->registered || o->stage != 4 || o->handle != b->handle ||
        !o->initialization || o->resource_manager != f->bindings.room_objects ||
        gh_room_object_lookup(m->pools, o->handle, GH_ROOM_OBJECT_OM, f, &same) || same != o ||
        o->view.bytes != m->root.bytes || o->view.alias_f0 != m->root.alias_f0)
      continue;
    const gh_om382_state *s = (const gh_om382_state *)o->initialization;
    if (&s->common.model != m || s->common.object != o || s->common.stage != 6 ||
        s->common.bindings != f->bindings.initializer || s->hit_owned != 3 || !s->r700_373_launcher ||
        word(o->view.bytes + 0x670) != s->r700_373_launcher)
      continue;
    if (factory)
      *factory = f;
    return o;
  }
  return NULL;
}
/*26AA6C ->26BDD0 ->1D0240, preserving each completed prefix on retry. */
gh_actor_motion_status gh_om_r700_native373_0026bdd0(gh_om_r202_dagger_call *c, gh_om_factory *f,
                                                     gh_enemy_entry *source, uint32_t *pc)
{
  if (!pc)
    return GH_ACTOR_MOTION_ARGUMENT;
  *pc = 0;
  if (!c || c->stage > 5 || !f || !f->bound || !source || !r700_373_source(source) ||
      f->bindings.work != source->b.work || f->bindings.pools != source->b.pools ||
      !f->bindings.initializer || f->bindings.initializer->init != source->b.init)
    return r202_dagger_stop(pc, 0x26bdd0, GH_ACTOR_MOTION_UNSUPPORTED);
  if ((c->stage || c->create.bound) &&
      (c->factory != f || c->source != source || c->source_handle != source->handle))
    return r202_dagger_stop(pc, 0x26bdd0, GH_ACTOR_MOTION_BUSY);
  if (c->complete)
    return c->stage == 5 ? GH_ACTOR_MOTION_OK : r202_dagger_stop(pc, 0x26bdd0, GH_ACTOR_MOTION_BUSY);
  if (!c->stage) {
    c->factory = f;
    c->source = source;
    c->source_handle = source->handle;
    gh_scene_placement_status made =
        gh_om_factory_create_0030fa98(f, &c->create, 0x373, 0xffff, &c->object);
    if (made)
      return r202_dagger_stop(pc, f->frontier ? f->frontier : 0x30fa98, GH_ACTOR_MOTION_UNSUPPORTED);
    if (!c->object) {
      c->stage = 5;
      c->complete = 1;
      return GH_ACTOR_MOTION_OK;
    }
    c->stage = 1;
  }
  gh_om_object *o = c->object;
  void *same = NULL;
  if (!o || !gh_om_r700_373_resource(o) || o->stage != 4 || !o->registered ||
      o->resource_manager != f->bindings.room_objects ||
      gh_room_object_lookup(f->bindings.pools, o->handle, GH_ROOM_OBJECT_OM, f, &same) || same != o)
    return r202_dagger_stop(pc, 0x312778, GH_ACTOR_MOTION_UNSUPPORTED);
  if (c->stage == 1) {
    gh_scene_placement_status made = gh_om_factory_initialize_runtime_weapon_001c9268(f, o);
    if (made)
      return r202_dagger_stop(pc, f->frontier ? f->frontier : 0x1c9268, GH_ACTOR_MOTION_UNSUPPORTED);
    if (!o->initialization || o->initialization->stage != 6 || !source->object.view.alias_f0 ||
        !o->view.alias_f0)
      return r202_dagger_stop(pc, 0x26aaa0, GH_ACTOR_MOTION_UNSUPPORTED);
    memcpy(o->view.alias_f0, source->object.view.alias_f0, 12);
    memcpy(o->view.bytes + 0x490, o->view.alias_f0, 12);
    memset(o->view.bytes + 0x100, 0, 12);
    c->stage = 2;
  }
  gh_actor_model *model = o->initialization ? &o->initialization->model : NULL;
  if (!model || !model->ready || !model->parts_ready || model->part_count != 2 ||
      model->native_identity != model || model->root.bytes != o->view.bytes ||
      model->work != source->b.work || model->pools != source->b.pools || model->external_owner ||
      model->external_parent)
    return r202_dagger_stop(pc, 0x1d0240, GH_ACTOR_MOTION_UNSUPPORTED);
  if (c->stage == 2) {
    const gh_actor_part *node = NULL;
    if (gh_actor_model_part_at(&source->initialize.model.model, 10, &node) || !node || !node->bytes ||
        !node->alias_f0 || model->parts[0].parent != -1 || !model->parts[0].parent_is_model ||
        word(o->view.bytes + 0x600))
      return r202_dagger_stop(pc, 0x26be04, GH_ACTOR_MOTION_UNSUPPORTED);
    memcpy(c->origin, node->alias_f0, 12);
    float sine, cosine;
    if (gh_sdk_rotation_sincos_reference_0030a5d0(value(source->object.view.bytes + 0x104), &sine, &cosine,
                                                  GH_STATIC_BINARY32_REFERENCE, pc))
      return r202_dagger_stop(pc, *pc ? *pc : 0x147988, GH_ACTOR_MOTION_UNSUPPORTED);
    c->velocity[0] = mul(sine, .1f);
    c->velocity[1] = 0;
    c->velocity[2] = mul(cosine, .1f);
    for (unsigned i = 0; i < 3; i++)
      if (!isfinite(c->origin[i]) || !isfinite(c->velocity[i]))
        return r202_dagger_stop(pc, 0x26bdd0, GH_ACTOR_MOTION_UNSUPPORTED);
    memcpy(o->view.alias_f0, c->origin, 12);
    memcpy(o->view.bytes + 0x490, c->origin, 12);
    put_float(o->view.bytes + 0x24c, 1);
    put(o->view.bytes + 0x250, word(o->view.bytes + 0x250) & ~0x10u);
    put(o->view.bytes + 0x600, 0);
    put(o->view.bytes + 0x630, 0);
    memset(model->parts[0].bytes + 0x100, 0, 12);
    c->stage = 3;
  }
  if (c->stage == 3) {
    if (gh_actor_model_update_hierarchy_00149eb8(model, GH_STATIC_BINARY32_REFERENCE))
      return r202_dagger_stop(pc, model->frontier ? model->frontier : 0x149eb8,
                              GH_ACTOR_MOTION_UNSUPPORTED);
    c->stage = 4;
  }
  if (c->stage == 4) {
    ((gh_om382_state *)o->initialization)->r700_373_launcher = source->handle;
    put(o->view.bytes + 0x670, source->handle);
    memcpy(o->view.bytes + 0x640, c->velocity, 12);
    o->view.bytes[0x2f4] = 0;
    o->view.bytes[0x2f5] = 0x12;
    o->view.bytes[0x2f6] = o->view.bytes[0x2f7] = 0;
    c->stage = 5;
    c->complete = 1;
  }
  return GH_ACTOR_MOTION_OK;
}

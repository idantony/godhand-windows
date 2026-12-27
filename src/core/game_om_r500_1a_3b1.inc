/* Original246B70/1CF160 and1D0340/1D0408, actual authored R5001A.
 * The pre-existing EMA2 part2 owner remains separate from this part10 owner. */
#include "game_enemy_near.h"
static int r500_1a_parent(const gh_actor_model *m)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const uint8_t *p = m ? m->root.bytes : NULL;
  return e && m->work && m->work->room == 0x500 && m->native_identity == m && m->root.size >= 0x1978 &&
         e->b.work == m->work && e->object.view.bytes == p && m == &e->initialize.model.model &&
         gh_enemy_stage5_is_cem00_entry(&e->request, 0x500) && e->request.appearance == 0x1a &&
         p[0x1650] == 0x1a && half(p + 0x2fe) == 0x20e && p[0x17c3] <= 1 &&
         gh_enemy_entry_model_has_registered_resource(m);
}
int gh_om_r500_1a_3b1_resource(const gh_om_object *o)
{
  const gh_om_factory *f = o ? o->r500_1a_factory : NULL;
  void *same = NULL;
  if (!f || !f->bound || !f->bindings.work || f->bindings.work->room != 0x500 ||
      !o->r500_1a_parent_handle || !o->runtime_created || o->runtime_kind != 0x3b1 ||
      o->runtime_resource_id != 0xffff || o->source.bytes || o->stage != 4 || !o->registered ||
      !o->acquired || o->view.size != 0x790 || o->view.original_vtable214 != 0x42aa98 ||
      o->resource.kind != 0x3b1 || !o->resource.file_extent_known || o->resource.file_extent != 17248 ||
      o->resource.size < 17248 || !o->resource.bytes || o->resource_manager != o->resource.source.owner ||
      gh_game_objects_validate_source(o->resource_manager, &o->resource.source, o->resource.bytes, 17248) ||
      gh_room_object_lookup(f->bindings.pools, o->handle, GH_ROOM_OBJECT_OM, f, &same) || same != o)
    return 0;
  uint64_t h = UINT64_C(14695981039346656037);
  for (size_t i = 0; i < 17248; i++)
    h = (h ^ o->resource.bytes[i]) * UINT64_C(1099511628211);
  return h == UINT64_C(0x54546c6bb4f13313);
}
int gh_om_r500_1a_3b1_bound(const gh_om_object *o, const gh_actor_model *parent)
{
  return gh_om_r500_1a_3b1_resource(o) && r500_1a_parent(parent) &&
         parent->pools == o->r500_1a_factory->bindings.pools &&
         parent->enemy_entry->handle == o->r500_1a_parent_handle &&
         word(parent->root.bytes + 0x738) == o->handle && o->initialization &&
         o->initialization->model.external_parent == parent &&
         o->initialization->model.external_owner == o &&
         o->initialization->model.external_parent_index == 10 && word(o->view.bytes + 0x604) == 10;
}
gh_scene_placement_status gh_om_r500_1a_3b1_attach(gh_om_factory *f, gh_om_object *o,
                                                   gh_actor_model *parent, gh_game_scene_tables *tables,
                                                   gh_collision_scroll_mutation *scroll, uint32_t *pc)
{
  if (!pc)
    return GH_PLACE_ARGUMENT;
  *pc = 0x1cf160;
  if (!f || !o || !tables || !scroll || !r500_1a_parent(parent) || f->bindings.work != parent->work ||
      f->bindings.pools != parent->pools || word(parent->root.bytes + 0x738) != o->handle ||
      !o->initialization || o->initialization->stage != 6)
    return GH_PLACE_ARGUMENT;
  if (o->r500_1a_factory &&
      (o->r500_1a_factory != f || o->r500_1a_parent_handle != parent->enemy_entry->handle))
    return GH_PLACE_BUSY;
  o->r500_1a_factory = f;
  o->r500_1a_parent_handle = parent->enemy_entry->handle;
  if (!gh_om_r500_1a_3b1_resource(o))
    return GH_PLACE_ARGUMENT;
  gh_actor_model *child = &o->initialization->model;
  const gh_actor_part *part = NULL;
  if (gh_actor_model_part_at(child, 0, &part) || !part->alias_d0)
    return GH_PLACE_BOUNDS;
  if (child->external_owner && !gh_om_r500_1a_3b1_bound(o, parent))
    return GH_PLACE_BUSY;
  if (!child->external_owner) {
    if (gh_actor_model_bind_external_parent(child, 0, parent, 10, o))
      return GH_PLACE_UNSUPPORTED;
    memcpy(o->view.alias_f0, parent->root.alias_f0, 12);
    memcpy(o->view.bytes + 0x490, parent->root.alias_f0, 12);
    memset(o->view.bytes + 0x100, 0, 12);
    const uint32_t offset[] = {0, 0xbe99999a, 0x3dcccccd}, rotation[] = {0x3fa66666, 0, 0};
    memcpy(part->alias_d0, offset, 12);
    memcpy(part->bytes + 0x100, rotation, 12);
    memcpy(o->view.bytes + 0x610, offset, 12);
    memcpy(o->view.bytes + 0x620, rotation, 12);
    put(o->view.bytes + 0x604, 10);
    put(o->view.bytes + 0x2f4, 0x100);
    o->view.bytes[0x664] = 0;
  }
  const gh_event_weapon_attachment link = {&o->view, child, &parent->root, parent, 10};
  if (gh_event_weapon_follow_001cf3a8(&link, GH_STATIC_BINARY32_REFERENCE, pc) ||
      gh_actor_model_update_hierarchy_00149eb8(child, GH_STATIC_BINARY32_REFERENCE))
    return GH_PLACE_UNSUPPORTED;
  uint64_t key;
  uint32_t changed = 0;
  memcpy(&key, o->view.bytes + 0x540, 8);
  if (gh_collision_scroll_set_key_enabled_001331b8(tables, scroll, key, 0, &changed))
    return GH_PLACE_UNSUPPORTED;
  *pc = 0;
  return GH_PLACE_OK;
}
gh_scene_placement_status gh_om_r500_1a_3b1_release(gh_om_object *o, int discard, uint32_t *pc)
{
  if (!pc)
    return GH_PLACE_ARGUMENT;
  *pc = discard ? 0x1d0408 : 0x1d0340;
  if (!gh_om_r500_1a_3b1_resource(o) || !o->initialization)
    return GH_PLACE_ARGUMENT;
  gh_actor_model *m = &o->initialization->model;
  uint8_t *p = o->view.bytes;
  if (m->external_owner) {
    if (!gh_om_r500_1a_3b1_bound(o, m->external_parent))
      return GH_PLACE_ARGUMENT;
    memcpy(p + 0x490, m->external_parent->root.alias_f0, 12);
    if (gh_actor_model_clear_external_parent(m, o))
      return GH_PLACE_BUSY;
  }
  put_float(p + 0x24c, 1);
  put(p + 0x250, word(p + 0x250) & ~0x10u);
  put(p + 0x600, 0);
  put(p + 0x630, 0);
  const gh_actor_part *part = NULL;
  if (gh_actor_model_part_at(m, 0, &part))
    return GH_PLACE_BOUNDS;
  memset(part->bytes + 0x100, 0, 12);
  if (gh_actor_model_update_hierarchy_00149eb8(m, GH_STATIC_BINARY32_REFERENCE))
    return GH_PLACE_UNSUPPORTED;
  put(p + 0x2f4, discard ? 0x1500 : 0x1400);
  put(p + 0x670, 0);
  *pc = 0;
  return GH_PLACE_OK;
}
static gh_object_step_status r500_1a_3b1_flight(gh_om382_state *s, const gh_om_frame_runtime *runtime,
                                                const gh_object_opacity_environment *env, uint8_t *phase,
                                                float rate, uint32_t *pc)
{
  gh_om_object *o = s->common.object;
  uint8_t *p = o->view.bytes;
  if (!gh_om_r500_1a_3b1_resource(o) || !runtime->init || s->common.model.external_owner || p[0x2f4] ||
      (p[0x2f5] != 0x14 && p[0x2f5] != 0x15) || p[0x2f6] > 1 || p[0x2f7])
    return stop(pc, 0x1ce870, GH_OBJSTEP_UNSUPPORTED);
  const int discard = p[0x2f5] == 0x15;
  const gh_game_title_player *target = NULL;
  const gh_om_initializer_bindings *b = s->common.bindings;
  if (!p[0x2f6]) {
    put(p + 0x630, 0x3c54fdf4);
    put_float(p + 0x660, discard ? 15 : 30);
    if (discard)
      put_float(p + 0x674, -value(p + 0x630));
    else {
      put(p + 0x640, 0);
      put(p + 0x644, 0);
      put(p + 0x648, 0x3dcccccd);
      if (gh_enemy_find_ema2_near_00292dc8(runtime->init, &o->view, 10, b->elf, b->elf_bytes, &target, pc))
        return stop(pc, *pc, GH_OBJSTEP_UNSUPPORTED);
      if (target) {
        const float dx = add(value(target->view.alias_f0), -value(o->view.alias_f0));
        const float dz = add(value(target->view.alias_f0 + 8), -value(o->view.alias_f0 + 8));
        const float dy = add(add(value(target->view.alias_f0 + 4), 1.8f), -value(o->view.alias_f0 + 4));
        volatile float quotient = fabsf(dy) / value(p + 0x630);
        volatile float duration = add(sqrtf(quotient), 20);
        const float horizontal = sqrtf(add(mul(dx, dx), mul(dz, dz)));
        if (!isfinite(duration) || duration <= 0 || !isfinite(horizontal))
          return stop(pc, 0x1cea1c, GH_OBJSTEP_UNSUPPORTED);
        if (horizontal > 0) {
          volatile float inverse = 1.0f / horizontal;
          volatile float speed = horizontal / duration;
          put_float(p + 0x640, mul(mul(dx, inverse), speed));
          put_float(p + 0x648, mul(mul(dz, inverse), speed));
        }
        put_float(p + 0x644, mul(value(p + 0x630), 10));
        put_float(p + 0x660, add(duration, -2));
      }
      float angle = 0;
      if (gh_game_angle_001f8180(value(p + 0x640), value(p + 0x648), &angle,
                                 GH_CAMERA_NATIVE_BINARY32_REFERENCE, pc))
        return stop(pc, *pc, GH_OBJSTEP_UNSUPPORTED);
      put(p + 0x100, 0xbe32b8c2);
      put_float(p + 0x104, angle);
      put(p + 0x108, 0);
      put_half(p + 0x568, 1);
      p[0x531] = 2;
    }
    p[0x2f6]++;
  }
  if (discard) {
    put_float(o->view.alias_f0 + 4, add(value(o->view.alias_f0 + 4), mul(value(p + 0x674), rate)));
    put_float(p + 0x674, add(value(p + 0x674), -mul(value(p + 0x630), rate)));
  } else {
    const gh_actor_part *part = NULL;
    if (gh_actor_model_part_at(&s->common.model, 0, &part))
      return stop(pc, 0x1ce8b8, GH_OBJSTEP_UNSUPPORTED);
    put_float(part->bytes + 0x104, add(value(part->bytes + 0x104), mul(rate, 0.5235988f)));
    for (unsigned i = 0; i < 3; i++)
      put_float(o->view.alias_f0 + i * 4,
                add(value(o->view.alias_f0 + i * 4), mul(value(p + 0x640 + i * 4), rate)));
    put_float(p + 0x644, add(value(p + 0x644), -mul(value(p + 0x630), rate)));
    gh_object_step_status x = dagger_warning(s, runtime, env, pc);
    if (x)
      return x;
  }
  put_float(p + 0x660, add(value(p + 0x660), -rate));
  if (value(p + 0x660) <= 0) {
    if (!discard) {
      if (gh_enemy_find_ema2_near_00292dc8(runtime->init, &o->view, 10, b->elf, b->elf_bytes, &target, pc))
        return stop(pc, *pc, GH_OBJSTEP_UNSUPPORTED);
      /* Original2896B0 does not debit HP: it starts the receiver's mode8 phase2. */
      if (target && !target->view.bytes[0x2f4] && target->view.bytes[0x2f5] == 8)
        target->view.bytes[0x2f6] = 2;
    }
    put(p + 0x2f4, 1);
  }
  *phase = 6;
  return GH_OBJSTEP_OK;
}

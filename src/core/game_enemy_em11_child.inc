#include "game_om300_retire.h"
#include <fenv.h>
#include <math.h>
const gh_enemy_entry *gh_om3b8_parent(const gh_om_object *o)
{
  if (!o || !o->runtime_created || o->runtime_kind != 0x3b8 || o->runtime_resource_id != 0xffff ||
      !o->registered || !o->acquired || (o->stage != 4 && o->stage != 7) || o->source.bytes ||
      !o->view.bytes || o->view.size != 0x790 || o->view.original_vtable214 != 0x42aa98 ||
      word(o->view.bytes, 0x214) != 0x42aa98 || (word(o->view.bytes, 0x2fc) >> 16) != 0x3b8 ||
      o->resource.kind != 0x3b8 || !o->resource_manager || !o->resource.file_extent_known ||
      !o->resource.file_extent || o->resource.file_extent > o->resource.size ||
      gh_game_objects_validate_source(o->resource_manager, &o->resource.source, o->resource.bytes,
                                      o->resource.file_extent) ||
      !o->em11_factory || !o->em11_parent || !o->em11_parent_handle)
    return NULL;
  const gh_om_factory *f = o->em11_factory;
  const gh_enemy_entry *e = o->em11_parent;
  void *registered = NULL;
  if (!f->bound || !f->bindings.work || f->bindings.work->room != 0x605 ||
      gh_room_object_lookup(f->bindings.pools, o->handle, GH_ROOM_OBJECT_OM, f, &registered) ||
      registered != o ||
      gh_room_object_lookup(f->bindings.pools, o->em11_parent_handle, GH_ROOM_OBJECT_ENEMY, e, &registered))
    return NULL;
  if (registered != &e->object || !e->published || e->handle != o->em11_parent_handle ||
      e->b.work != f->bindings.work || e->b.pools != f->bindings.pools ||
      e->request.dependency_kind != 0x211 ||
      !gh_enemy_mixed_matches_runtime(&e->request, 0x605, word(e->object.view.bytes, 0x564)) ||
      !gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model))
    return NULL;
  return e;
}
gh_scene_placement_status gh_om3b8_release_bank_pin(gh_om_object *o)
{
  if (!o)
    return GH_PLACE_ARGUMENT;
  if (!o->em11_bank_owner)
    return GH_PLACE_OK;
  if (o->runtime_kind != 0x3b8 || gh_game_objects_release_reference_001ff0b0(o->em11_bank_owner, 0x211))
    return GH_PLACE_BUSY;
  o->em11_bank_owner = NULL;
  o->em11_bank_resource = (gh_object_view){0};
  return GH_PLACE_OK;
}

gh_object_step_status gh_om3b8_follow_001cd7a8(gh_om_object *o, uint32_t *frontier)
{
  if (!frontier)
    return GH_OBJSTEP_ARGUMENT;
  *frontier = 0x1cd7a8;
  const gh_enemy_entry *parent = gh_om3b8_parent(o);
  if (!parent || word(o->view.bytes, 0x2f4) != 0x20f00 || !o->initialization ||
      o->initialization->stage != 6)
    return GH_OBJSTEP_UNSUPPORTED;
  float xyz[3];
  memcpy(xyz, parent->object.view.alias_f0, 12);
  if (!isfinite(xyz[0]) || !isfinite(xyz[1]) || !isfinite(xyz[2]))
    return GH_OBJSTEP_UNSUPPORTED;
  fenv_t env;
  if (feholdexcept(&env))
    return GH_OBJSTEP_UNSUPPORTED;
  if (fesetround(FE_TONEAREST)) {
    (void)fesetenv(&env);
    return GH_OBJSTEP_UNSUPPORTED;
  }
  volatile float y = xyz[1] - 0.6f;
  xyz[1] = y;
  if (fesetenv(&env) || !isfinite(xyz[1]))
    return GH_OBJSTEP_UNSUPPORTED;
  memcpy(o->view.alias_f0, xyz, 12);
  *frontier = 0;
  return GH_OBJSTEP_OK;
}

gh_actor_motion_status gh_enemy211_child_initialize_0026b9e8(gh_enemy_actor *a)
{
  if (!a || !a->bound || a->stage != 12 || a->entry.request.dependency_kind != 0x211 || !a->entry.b.work ||
      a->entry.b.work->room != 0x605 ||
      !gh_enemy_mixed_matches_runtime(&a->entry.request, 0x605, word(a->entry.object.view.bytes, 0x564)))
    return GH_ACTOR_MOTION_ARGUMENT;
  if (a->em11_child_stage == 4)
    return GH_ACTOR_MOTION_OK;
  gh_om_factory *f = a->b.om_factory;
  if (!f || !f->bound || f->bindings.work != a->entry.b.work || f->bindings.pools != a->entry.b.pools) {
    a->frontier = 0x26b9e8;
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  gh_om_object *o = NULL;
  if (!a->em11_child_stage) {
    gh_scene_placement_status status = gh_om_factory_create_r605_em11_3b8(f, &a->em11_child, &a->entry, &o);
    if (status) {
      a->frontier = f->frontier ? f->frontier : 0x30fa98;
      return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    if (!o) {
      a->em11_child_stage = 4;
      return GH_ACTOR_MOTION_OK;
    }
    a->em11_child_stage = 1;
  }
  o = a->em11_child.object;
  if (!o || gh_om3b8_parent(o) != &a->entry) {
    a->frontier = 0x26b9e8;
    return GH_ACTOR_MOTION_ARGUMENT;
  }
  if (a->em11_child_stage == 1) {
    gh_scene_placement_status status = gh_om_factory_initialize_runtime_weapon_001c9268(f, o);
    if (status) {
      a->frontier = f->frontier ? f->frontier : 0x1c9268;
      return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    a->em11_child_stage = 2;
  }
  if (a->em11_child_stage == 2) {
    uint8_t *p = o->view.bytes;
    float xyz[3];
    memcpy(xyz, a->entry.object.view.alias_f0, 12);
    if (!isfinite(xyz[0]) || !isfinite(xyz[1]) || !isfinite(xyz[2])) {
      a->frontier = 0x26ba48;
      return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    fenv_t env;
    if (feholdexcept(&env))
      return GH_ACTOR_MOTION_UNSUPPORTED;
    if (fesetround(FE_TONEAREST)) {
      (void)fesetenv(&env);
      return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    volatile float y = xyz[1] - 0.6f;
    xyz[1] = y;
    if (fesetenv(&env) || !isfinite(xyz[1]))
      return GH_ACTOR_MOTION_UNSUPPORTED;
    memcpy(o->view.alias_f0, xyz, 12);
    memmove(p + 0x490, o->view.alias_f0, 12);
    memset(p + 0x100, 0, 12);
    /* Actual1D0090 stores a typed target, not a cNode external parent. */
    put(p, 0x24c, 0x3f800000);
    put(p, 0x250, word(p, 0x250) & ~0x10u);
    put(p, 0x600, 0);
    put(p, 0x630, 0);
    p[0x2f4] = 0;
    p[0x2f5] = 0xf;
    p[0x2f7] = 0; /* Init's2F6=2 is preserved. */
    a->em11_child_stage = 4;
  }
  return GH_ACTOR_MOTION_OK;
}
gh_actor_motion_status gh_enemy211_child_mark(gh_enemy_actor *a, gh_se_voice_engine *voices,
                                              uint32_t *frontier)
{
  if (!a || !a->em11_child.object)
    return GH_ACTOR_MOTION_OK;
  gh_om_object *o = a->em11_child.object;
  if (!o->em11_parent)
    return GH_ACTOR_MOTION_OK;
  if (gh_om3b8_parent(o) != &a->entry) {
    *frontier = 0x26bad8;
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  gh_room_pool_status status = gh_om_retire_mark_00312708(o->em11_factory, o->handle, voices, frontier);
  if (status)
    return GH_ACTOR_MOTION_UNSUPPORTED;
  o->em11_parent = NULL; /* End the typed670 target before the parent can retire. */
  return GH_ACTOR_MOTION_OK;
}
void gh_enemy211_child_cancel_native(gh_enemy_actor *a)
{
  if (a && a->em11_child.object && a->em11_child.object->em11_parent == &a->entry)
    a->em11_child.object->em11_parent = NULL;
}

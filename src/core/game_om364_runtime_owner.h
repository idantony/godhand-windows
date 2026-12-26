#ifndef GH_GAME_OM364_RUNTIME_OWNER_H
#define GH_GAME_OM364_RUNTIME_OWNER_H
#include "game_om_frame.h"
/* The original1B0CE8 allocation, live model and acquired resource. */
static inline const gh_actor_model *
gh_r700_om364_actor(const gh_room_pools *pools, const gh_title_player_view *actor, const gh_boot_work *work)
{
  if (!pools || !actor || !work || work->room != 0x700 || !pools->initialized || !pools->objects ||
      pools->object_slots > pools->object_capacity)
    return NULL;
  for (size_t i = 0; i < pools->object_slots; i++) {
    const gh_room_object_binding *binding = pools->objects + i;
    if (binding->kind != GH_ROOM_OBJECT_OM || !binding->owner || !binding->object)
      continue;
    const gh_om_object *o = binding->object;
    const gh_om_factory *f = binding->owner;
    if (actor != &o->view && actor->bytes != o->view.bytes)
      continue;
    const gh_om364_state *s = (const gh_om364_state *)o->initialization;
    if (!o->registered || !o->runtime_created || o->runtime_kind != 0x364 ||
        o->runtime_resource_id != 0xffff || o->handle != binding->handle || o->source.bytes || !s ||
        s->setup_stage != 8 || s->common.object != o || f->bindings.pools != pools ||
        f->bindings.work != work || o->view.size != 0x680 || o->view.original_vtable214 != 0x4282f0 ||
        !o->resource_manager || !o->resource.file_extent_known || o->resource.kind != 0x364 ||
        !o->resource.file_extent || o->resource.file_extent > o->resource.size ||
        gh_game_objects_validate_source(o->resource_manager, &o->resource.source, o->resource.bytes,
                                        o->resource.file_extent))
      return NULL;
    gh_actor_model *m = NULL;
    if (gh_om_factory_model_at(f, o->handle, &m) || m != &s->common.model || !m->ready || !m->parts_ready ||
        m->native_identity != m || m->root.bytes != o->view.bytes || m->pools != pools || m->work != work)
      return NULL;
    return m;
  }
  return NULL;
}
static inline int gh_r700_om364_model(const gh_actor_model *m)
{
  return m && gh_r700_om364_actor(m->pools, &m->root, m->work) == m;
}
#endif

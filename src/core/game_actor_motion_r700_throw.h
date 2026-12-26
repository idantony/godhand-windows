#ifndef GH_GAME_ACTOR_MOTION_R700_THROW_H
#define GH_GAME_ACTOR_MOTION_R700_THROW_H
#include "game_actor_motion_r701_em26.h"
#include "game_om_initialize.h"
/* Walking is unarmed.34/36's6E4/6E8 instead name real held OM364s. */
static inline int gh_r700_em0f_throw_binding(const gh_actor_motion_bindings *b)
{
  if (!gh_r700_wave_resource(b))
    return 0;
  const gh_actor_model *m = b->model;
  const gh_enemy_entry *e = m->enemy_entry;
  const uint8_t *p = m->root.bytes;
  if (e->request.dependency_kind != 0x20f || e->request.dependency_flags || p[0x17c3] > 1 ||
      gh_r702_word(p + 0x6ec) || gh_r702_word(p + 0x6f0) || gh_r702_word(p + 0x708))
    return 0;
  const gh_room_pools *pools = e->b.pools;
  if (!pools || !pools->initialized || !pools->objects || pools->object_slots > pools->object_capacity)
    return 0;
  for (unsigned hand = 0; hand < 2; hand++) {
    const uint32_t handle = gh_r702_word(p + 0x6e4 + hand * 4);
    if (!handle)
      continue;
    if (hand && handle == gh_r702_word(p + 0x6e4))
      return 0;
    int found = 0;
    for (size_t i = 0; i < pools->object_slots; i++) {
      const gh_room_object_binding *slot = pools->objects + i;
      if (slot->kind != GH_ROOM_OBJECT_OM || slot->handle != handle || !slot->owner || !slot->object)
        continue;
      const gh_om_factory *f = slot->owner;
      const gh_om_object *o = slot->object;
      const gh_om364_state *s = (const gh_om364_state *)o->initialization;
      if (f->bindings.pools != pools || f->bindings.work != e->b.work || !o->registered ||
          !o->runtime_created || o->runtime_kind != 0x364 || o->runtime_resource_id != 0xffff ||
          o->handle != handle || o->source.bytes || !s || s->setup_stage != 8 || s->common.object != o ||
          s->parent != m || s->parent_handle != e->handle || !o->view.bytes || o->view.size != 0x680 ||
          o->view.original_vtable214 != 0x4282f0 || gh_r702_word(o->view.bytes + 0x214) != 0x4282f0 ||
          gh_r702_word(o->view.bytes + 0x600) != e->handle ||
          gh_r702_word(o->view.bytes + 0x604) != (hand ? 16u : 10u) || !o->resource_manager ||
          !o->resource.file_extent_known || o->resource.kind != 0x364 || !o->resource.file_extent ||
          o->resource.file_extent > o->resource.size ||
          gh_game_objects_validate_source(o->resource_manager, &o->resource.source, o->resource.bytes,
                                          o->resource.file_extent))
        return 0;
      gh_actor_model *canonical = NULL;
      if (gh_om_factory_model_at(f, handle, &canonical) || canonical != &s->common.model ||
          canonical->root.bytes != o->view.bytes || canonical->pools != pools ||
          canonical->work != e->b.work)
        return 0;
      found = 1;
      break;
    }
    if (!found)
      return 0;
  }
  return 1;
}
#endif

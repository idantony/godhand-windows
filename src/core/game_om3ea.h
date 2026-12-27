#ifndef GH_GAME_OM3EA_H
#define GH_GAME_OM3EA_H
#include "game_om_initialize.h"
#include "game_om_frame.h"
#include "game_om_base.h"
#include <string.h>
/* R001's three real cOmea placements, not cOmItem pickups. */
static inline int gh_om3ea_resource(const gh_om_object *o)
{
  if (!o || o->runtime_created || o->source.type != 0x3ea || !o->source.bytes || o->source.size < 64 ||
      o->source.version < 2 || gh_om_record_type(o->source.bytes, o->source.version) != 0x3ea ||
      !o->view.bytes || o->view.size != 0x610 || o->view.original_vtable214 != 0x429620 ||
      !o->resource.bytes || !o->resource.file_extent_known || o->resource.file_extent != 18272 ||
      o->resource.file_extent > o->resource.size)
    return 0;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (size_t i = 0; i < o->resource.file_extent; ++i)
    hash = (hash ^ o->resource.bytes[i]) * UINT64_C(0x100000001b3);
  return hash == UINT64_C(0x2567c27e34b55772);
}
static inline const gh_om_object *gh_om3ea_registered_owner(const gh_actor_model *model,
                                                            const gh_om_factory **factory)
{
  const gh_om_factory *owner = NULL;
  const gh_om_object *o = gh_om_registered_model_owner(model, &owner);
  if (!o || !owner || !owner->bindings.work || owner->bindings.work->room != 1 || !gh_om3ea_resource(o) ||
      !o->resource_manager ||
      gh_game_objects_validate_source(o->resource_manager, &o->resource.source, o->resource.bytes,
                                      o->resource.file_extent))
    return NULL;
  if (factory)
    *factory = owner;
  return o;
}
static inline gh_scene_placement_status gh_om3ea_construct_001be8b0(void *memory, size_t size,
                                                                    gh_title_player_view *view)
{
  if (size != 0x610)
    return GH_PLACE_BOUNDS;
  gh_scene_placement_status status = gh_om_base_construct_001b6e90(memory, size, view);
  if (status)
    return status;
  const uint32_t vt = 0x429620, resource_kind = 0x3e9, zero = 0;
  memcpy((uint8_t *)memory + 0x214, &vt, 4);
  view->original_vtable214 = vt;
  memcpy((uint8_t *)memory + 0x604, &resource_kind, 4);
  memcpy((uint8_t *)memory + 0x600, &zero, 4);
  return GH_PLACE_OK;
}
/* REL2E4/348/3AC calls the item method1C25A0 on a610-byte cOmea.
 * Its original +676 bit4 lies outside this allocation. Preserve that
 * method's logical bit in an adjunct, never write into a neighbouring actor.
 * ChkTreasureBox still uses its original fixed distance strictly below1. */
static inline int gh_om3ea_set_get_range_long(gh_om_object *o, int enabled)
{
  if (!o || !o->initialization || gh_om3ea_registered_owner(&o->initialization->model, NULL) != o ||
      (enabled != 0 && enabled != 1))
    return 1;
  o->casino_range_long = (uint8_t)enabled;
  return 0;
}
#endif

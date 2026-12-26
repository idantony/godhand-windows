#include "game_om_r700_36a_flight.h"
#include "game_om_r700_373_launch.h"
/* Original1CDFFC CORE2 is the same native detached positional PCM
 * class as other authored impacts, with its own registered36A receipt. */
static int r700_36a_hit_live(const struct voice *v)
{
  if (!v->registered_r700_36a_hit || !v->direct_request || !v->source_owner || v->part_index != -1 ||
      v->requested_bank || v->requested_program != 2 || v->info.bank || v->info.program != 2 || v->variants)
    return 0;
  if (v->r700_36a_hit_detached)
    return !v->model;
  const gh_om_factory *f = NULL;
  /* Both original impacts issue identical detached CORE2. The captured
   * factory/handle/DAT epoch keeps the two runtime classes distinct. */
  const gh_om_object *o = v->model && h(v->model->root.bytes + 0x2fe) == 0x373
                              ? gh_om_r700_373_registered_owner(v->model, &f)
                              : gh_om_r700_36a_registered_owner(v->model, &f);
  const gh_object_view *r = &v->r700_36a_hit_resource;
  return o && f == v->object_factory && o->handle == v->object_handle && o->resource.bytes == r->bytes &&
         o->resource.file_extent == r->file_extent && same_finite_source(&o->resource.source, &r->source) &&
         !gh_game_objects_validate_source(o->resource_manager, &r->source, r->bytes, r->file_extent);
}
static int r700_36a_hit_profile(const struct voice *v, int16_t bank, int16_t program, const uint8_t *row,
                                const uint8_t *sample)
{
  if (!r700_36a_hit_live(v) || bank || program != 2 || w(row) != 0x00020000u)
    return 0;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ row[i]) * UINT64_C(0x100000001b3);
  return hash == UINT64_C(0xc0201545b1ec2526) &&
         (!sample || (w(sample) == 0x436f0u && w(sample + 4) == 18000u && w(sample + 8) == 0x5fc080ffu &&
                      !w(sample + 12)));
}

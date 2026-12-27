#include "game_r600_outer_sound.h"
/* Exact R600.SES room descriptors and their two ordinary finite samples. */
static int r600_outer_voice(const struct voice *v, const gh_sequence_sound_proof *o, const uint8_t *sample)
{
  const gh_actor_model *m = v ? v->model : NULL;
  if (!v || !m || o || !v->source_owner || !v->direct_request || v->part_index != -1 ||
      v->requested_bank != 2 || v->info.bank != 2 || v->requested_program != v->info.program ||
      v->variants || (v->requested_program != 0x69 && v->requested_program != 0x6a))
    return 0;
  const unsigned stamp = v->requested_program == 0x69 ? 0x3d : 0x3c;
  if (!gh_r600_outer_sound_resource(m, stamp))
    return 0;
  if (v->registered_finite_voice) {
    const gh_enemy_entry *e = m->enemy_entry;
    if (!v->finite_source_known || v->finite_resource != e->resource.bytes ||
        v->finite_resource_bytes != e->resource.file_extent ||
        !same_finite_source(&v->finite_source, &e->resource.source) ||
        gh_game_objects_validate_source(v->finite_source.owner, &v->finite_source, v->finite_resource,
                                        v->finite_resource_bytes))
      return 0;
  } else if (!gh_r600_outer_sound_request(m, (const gh_motion_sound_request *)v->request_key))
    return 0;
  const uint8_t *r = v->descriptor;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ r[i]) * UINT64_C(0x100000001b3);
  const int first = v->requested_program == 0x69;
  return w(r) == ((uint32_t)v->requested_program << 16 | 2u) &&
         hash == (first ? UINT64_C(0x9409491d916e9777) : UINT64_C(0x5c6f6f7243cb6884)) &&
         (!sample || (w(sample) == (first ? 0u : 0x1de0u) && w(sample + 4) == 14000u &&
                      w(sample + 8) == 0x5fc080ffu && !w(sample + 12)));
}

#include "game_enemy_r700_native276_pressure.h"
/* Original26ED68/26EDA0 native276 pressure pair. Local14 is a real
 * zero-gain EM75 descriptor, not an absent/disabled program. Decode its
 * original bounded8kHz sample and preserve the ordinary finite lifetime. */
static int r700_native_pressure_voice(const struct voice *v, const gh_sequence_sound_proof *origin,
                                      const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (origin || !e || !m || !model->work || model->work->room != 0x700 || !v->source_owner ||
      !v->direct_request || v->part_index != -1 || v->variants || v->requested_bank != v->info.bank ||
      v->requested_program != v->info.program || !gh_enemy_entry_model_has_registered_resource(model) ||
      e->resource.kind != 0x276 || e->resource.file_extent != 5777856u || e->initialize.model.occurrence ||
      model->part_count != 33 || m->b.model != model || m->b.resource != e->resource.bytes ||
      m->b.resource_bytes != e->resource.file_extent || m->b.borrowed_resource_owner ||
      m->b.borrowed_resource_entry || m->b.borrowed_resource_pools || m->b.borrowed_resource_handle ||
      m->b.borrowed_resource_snapshot_known)
    return 0;
  const gh_late_boss *profile = gh_late_boss_placement(&e->request, 0x700);
  if (!profile || profile->dependency != 0x276)
    return 0;
  const int local = v->requested_bank == 1 && v->info.bank > 0 && v->info.program == 0x14;
  if (!local && (v->requested_bank || v->info.bank || v->info.program != 0xf7))
    return 0;
  if (w(v->descriptor) != ((uint32_t)(uint16_t)v->info.program << 16 | (uint16_t)v->info.bank))
    return 0;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ v->descriptor[i]) * UINT64_C(0x100000001b3);
  static const uint32_t pcm[2][4] = {{0x49c0, 0x3e80, 0x5fc080ff, 0}, {0, 0x1f40, 0x5fcb80ff, 0}};
  if (hash != (local ? UINT64_C(0xb56a513ed3f2ce4d) : UINT64_C(0x3618cd1bee305062)) ||
      (sample && memcmp(sample, pcm[local], 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  return gh_enemy_r700_native276_pressure_sound_request(model,
                                                        (const gh_motion_sound_request *)v->request_key);
}

/* 22BF9C..22BFB8: native276 state39 directly issues EM75 bank1:23.
 * Its two233C C1 variants have no SEQ sound records. The producer's
 * temporary witness proves the exact original call and zero arguments;
 * registered finite voices subsequently use the shared captured-source,
 * PCM cache, duplicate reservation and age/stop consumers. */
#include "game_enemy_r700_native39.h"
#include "se_voice_r700_native_pressure.inc"
#include "se_voice_r700_native3a.inc"
static int r700_native39_direct_voice(const struct voice *v, const gh_sequence_sound_proof *origin,
                                      const uint8_t *sample)
{
  if(r700_native_pressure_voice(v,origin,sample))return 1;
  if(r700_native3a_voice(v,origin,sample))return 1;
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const int em75 = model && model->work && model->work->room == 0x401;
  if (origin || !e || !m || !model->work || (!em75 && model->work->room != 0x700) || !v->source_owner ||
      !v->direct_request || v->part_index != -1 || v->requested_bank != 1 || v->info.bank <= 0 ||
      v->requested_program != 0x23 || v->info.program != 0x23 || v->variants ||
      !gh_enemy_entry_model_has_registered_resource(model) || e->resource.file_extent != (em75 ? 2764480u : 5777856u) ||
      e->initialize.model.occurrence || model->part_count != (em75 ? 38u : 33u) || m->b.model != model ||
      m->b.resource != e->resource.bytes || m->b.resource_bytes != e->resource.file_extent ||
      m->b.borrowed_resource_owner || m->b.borrowed_resource_entry || m->b.borrowed_resource_pools ||
      m->b.borrowed_resource_handle || m->b.borrowed_resource_snapshot_known)
    return 0;
  const gh_late_boss *profile = gh_late_boss_placement(&e->request, model->work->room);
  if (!profile || profile->stamp || profile->dependency != (em75 ? 0x275 : 0x276) ||
      w(v->descriptor) != (0x00230000u | (uint16_t)v->info.bank))
    return 0;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ v->descriptor[i]) * UINT64_C(0x100000001b3);
  static const uint32_t pcm[4] = {0x2a0f0, 0x4650, 0x5fcb80ff, 0};
  if (hash != UINT64_C(0x550e6f8da07459b4) || (sample && memcmp(sample, pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  return gh_enemy_r700_native39_sound_request(model, (const gh_motion_sound_request *)v->request_key);
}

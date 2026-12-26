#include "game_enemy_r700_body_air.h"
#include "game_actor_motion_r700_wave_take19.h"
#include "se_voice_r700_em24_grenade_air.inc"
#include "se_voice_r700_em0f_grenade_air.inc"
/* Original254958 local0 and254D48 EBC's single literal landingB4.
 * EB4 is silent; no cue is synthesized for that airborne track. */
static int r700_wave_body_air_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                    const uint8_t *sample)
{
  if(r700_em0f_grenade_voice(v,o,sample))return 1;
  if(r700_em24_grenade_air_voice(v,o,sample))return 1;
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || m->b.model != model || !gh_r700_wave_take19_resource(&m->b) || !v->source_owner ||
      v->part_index != -1 || v->variants || v->requested_bank != v->info.bank ||
      v->requested_program != v->info.program)
    return 0;
  const unsigned dep = w(model->root.bytes + 0x564), bank = v->info.bank > 0,
                 program = (uint16_t)v->info.program;
  if (dep != 0x20f && dep != 0x226)
    return 0;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ v->descriptor[i]) * UINT64_C(0x100000001b3);
  const uint32_t local0f[4] = {0x87c0, 0x2b11, 0x5fcb80ff, 0};
  const uint32_t local26[4] = {0x9800, 0x2b11, 0x5fcb80ff, 0};
  const uint32_t landing[4] = {0xe6d0, 0x3e80, 0x5fc080ff, 0};
  const uint32_t *pcm;
  if (bank && program == 0) {
    if (hash != (dep == 0x20f ? UINT64_C(0x505030201238db92) : UINT64_C(0x0bd908adf639f13b)))
      return 0;
    pcm = dep == 0x20f ? local0f : local26;
  } else if (!bank && program == 0xb4 && hash == UINT64_C(0x660157c4c8f01ac2))
    pcm = landing;
  else
    return 0;
  if (w(v->descriptor) != (program << 16 | (uint16_t)v->info.bank) || (sample && memcmp(sample, pcm, 16)))
    return 0;
  /* A successfully issued finite sample retains its registered source epoch,
  * independent of later landing/return C1 and live HP changes. */
  if (v->registered_finite_voice)
    return 1;
  if (v->direct_request)
    return bank && program == 0 && !o &&
           gh_r700_wave_body_air_sound(model, (const gh_motion_sound_request *)v->request_key);
  if (bank || program != 0xb4 || !o || v->request_key != &m->pending_sound || !m->bound || !m->complete ||
      !m->sequence_valid || m->start_frame_bits || m->blend_frames != 3 || model->root.bytes[0x17c3] > 1 ||
      m->flags != 2u * model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(e, m, m->flags, 1, 0) ||
      m->motion.offset != w(e->resource.bytes + 0xebc) ||
      m->sequence_offset != w(e->resource.bytes + 0xec0) || o->model != model ||
      o->resource != e->resource.bytes || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->record_index || o->source_bank || o->bank ||
      o->source_program != 0xb4 || o->program != 0xb4 || o->source_flags || o->variations)
    return 0;
  gh_sequence_sound_proof actual;
  if (!gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) || actual.resource != o->resource ||
      actual.resource_bytes != o->resource_bytes || actual.sequence_offset != o->sequence_offset ||
      actual.record_index)
    return 0;
  const size_t seq = m->sequence_offset, n = e->resource.file_extent;
  if (seq > n || n - seq < 32)
    return 0;
  const unsigned off = h(e->resource.bytes + seq + 12), count = h(e->resource.bytes + seq + 14);
  const uint8_t literal[12] = {1, 0, 0xb4, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  return off >= 32 && off <= n - seq && count == 1 && count <= (n - seq - off) / 12 &&
         !memcmp(e->resource.bytes + seq + off, literal, 12) &&
         !memcmp(m->pending_sound.sequence_record, literal, 12);
}

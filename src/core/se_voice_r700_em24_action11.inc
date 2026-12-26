#include "game_actor_motion_r202_escort11.h"
/*1668's actual two-record SEQ; the side steps' CORE8D remains handled
 *by the shared registered turn descriptor service. */
static int r700_em24_11_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                              const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!e || !m || m->b.model != model || !gh_r700_em24_recovery_binding(&m->b) || !v->source_owner ||
      v->direct_request || v->part_index != -1 || v->variants || v->requested_bank != v->info.bank ||
      v->requested_program != v->info.program)
    return 0;
  const unsigned program = (uint16_t)v->info.program;
  const int local = v->info.bank > 0;
  if (local ? program != 6 : program != 0x82)
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ v->descriptor[i]) * UINT64_C(1099511628211);
  const uint32_t pcm6[4] = {0x39f0, 0x2b11, 0x5fcb80ff, 0}, pcm82[4] = {0xa3bc0, 0x3e80, 0x5fc080ff, 0};
  if (hash != (local ? UINT64_C(0xf9843ef0a0b814d1) : UINT64_C(0xb170add9e500380c)) ||
      w(v->descriptor) != (program << 16 | (uint16_t)v->info.bank) ||
      (sample && memcmp(sample, local ? pcm6 : pcm82, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  if (!o || w(p + 0x2f4) != 0x31100 || !gh_r202_escort11_clip(model, &e->object.view, 3) ||
      v->request_key != &m->pending_sound || o->model != model || o->resource != r ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_flags || o->variations || o->source_bank != (local ? 1 : 0) || o->bank != (local ? 1 : 0) ||
      o->source_program != (int)program || o->program != (int)program ||
      o->record_index != (local ? 0u : 1u))
    return 0;
  gh_sequence_sound_proof actual;
  if (!gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) || actual.resource != o->resource ||
      actual.resource_bytes != o->resource_bytes || actual.sequence_offset != o->sequence_offset ||
      actual.record_index != o->record_index)
    return 0;
  const size_t se = m->sequence_offset, n = e->resource.file_extent;
  if (se > n || n - se < 32)
    return 0;
  const unsigned off = h(r + se + 12), count = h(r + se + 14);
  static const uint8_t literal[24] = {3, 0, 6,    0, 0, 0, 0, 0, 1, 0, 0, 0,
                                      4, 0, 0x82, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  return count == 2 && off >= 32 && off <= n - se && 2 <= (n - se - off) / 12 &&
         !memcmp(r + se + off, literal, 24) &&
         !memcmp(m->pending_sound.sequence_record, literal + 12 * o->record_index, 12);
}

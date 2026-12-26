#include "game_actor_motion_late_take.h"
/*The registered finite consumer below retains this native lender receipt.
 *CORE CF uses the existing PL00 language row7; E2 maps to actual PL00 row26.*/
static int r700_player10_pcm_parameters(const struct voice *v, const uint8_t *sample)
{
  static const struct {
    unsigned request, bank, program;
    uint64_t hash;
    uint32_t pcm[4];
  } rows[] = {{0x46, 0, 0x47, UINT64_C(0x85f039da3bde9d51), {0x89af0u, 0x36b0u, 0x5fc080ffu, 0x0u}},
              {0x12b, 0, 0x12b, UINT64_C(0x7004c7321136a766), {0x7dc80u, 0x3e80u, 0x5fc080ffu, 0x0u}},
              {0x11c, 0, 0x11c, UINT64_C(0xaf3d596ab918109f), {0xcde10u, 0x3e80u, 0x5fc080ffu, 0x0u}},
              {0x123, 0, 0x123, UINT64_C(0x13255d625073ad71), {0x35460u, 0x4650u, 0x5fc080ffu, 0x0u}},
              {0x50, 0, 0x50, UINT64_C(0xa515a3b04efde8f0), {0xe6d0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
              {0x121, 0, 0x121, UINT64_C(0x2fa671170c932b23), {0x176d0u, 0x4e20u, 0x5fc080ffu, 0x0u}},
              {0x4a, 0, 0x4a, UINT64_C(0xee89192a00811466), {0x9a790u, 0x36b0u, 0x5fc080ffu, 0x0u}},
              {0x29, 0, 0x29, UINT64_C(0x65176afab8f87389), {0x95340u, 0x3e80u, 0x5fc080ffu, 0x0u}},
              {0x46, 0, 0x46, UINT64_C(0xdc6414793993851d), {0x89480u, 0x36b0u, 0x5fc080ffu, 0x0u}},
              {0x8d, 0, 0x8d, UINT64_C(0x9145ef4a3542c459), {0x95340u, 0x3e80u, 0x5fc080ffu, 0x0u}},
              {0xe2, 3, 0x1a, UINT64_C(0xbfbf1b1077e46ef2), {0x12c80u, 0x2b11u, 0x5fcb80ffu, 0x0u}}};
  if (v->direct_request || !v->source_owner || v->part_index != -1 || v->requested_bank ||
      v->variants != (v->requested_program == 0x46 ? 1u : 0u))
    return 0;
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++)
    if ((unsigned)v->requested_program == rows[i].request && (unsigned)v->info.bank == rows[i].bank &&
        (unsigned)v->info.program == rows[i].program) {
      if (w(v->descriptor) != (rows[i].program << 16 | rows[i].bank))
        return 0;
      uint64_t hash = UINT64_C(14695981039346656037);
      for (unsigned k = 4; k < 48; k++)
        hash = (hash ^ v->descriptor[k]) * UINT64_C(1099511628211);
      return hash == rows[i].hash && (!sample || !memcmp(sample, rows[i].pcm, 16));
    }
  return 0;
}
static const gh_enemy_entry *r700_player10_sound_birth(const struct voice *v,
                                                       const gh_sequence_sound_proof *o)
{
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = m ? m->b.borrowed_resource_entry : NULL;
  if (!o || !m || !e || !r700_player10_pcm_parameters(v, NULL) || !gh_r700_hold53_lender(e, model->work) ||
      !model->root.bytes || h(model->root.bytes + 0x2f4) != 0x1001 || model->root.bytes[0x2f7] ||
      (model->root.bytes[0x2f6] != 1 && model->root.bytes[0x2f6] != 3) ||
      v->request_key != &m->pending_sound)
    return NULL;
  gh_sequence_sound_proof actual;
  if (!gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) || actual.model != model ||
      actual.resource != e->resource.bytes || actual.resource_bytes != e->resource.file_extent ||
      actual.sequence_offset != m->sequence_offset || actual.record_index != o->record_index ||
      o->model != actual.model || o->resource != actual.resource ||
      o->resource_bytes != actual.resource_bytes || o->sequence_offset != actual.sequence_offset ||
      o->source_flags || o->variations || o->source_bank || o->bank ||
      o->source_program != (unsigned)v->requested_program || o->program != v->requested_program)
    return NULL;
  return e;
}
static int r700_player10_pcm_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                   const uint8_t *sample)
{
  if (!r700_player10_pcm_parameters(v, sample))
    return 0;
  return v->registered_finite_voice ? (v->r804_player17_entry && v->model &&
                                       gh_r700_hold53_lender(v->r804_player17_entry, v->model->work))
                                    : r700_player10_sound_birth(v, o) != NULL;
}

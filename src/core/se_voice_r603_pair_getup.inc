#include "game_actor_motion_r603_pair_getup.h"
/* Reuse the already-issued R603 finite_source/handle/epoch lane. */
static int r603_pair_getup_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                 const uint8_t *sample)
{
  if (!v || !v->source_owner || v->direct_request || v->part_index != -1 || v->requested_bank ||
      v->info.bank)
    return 0;
  const unsigned base = (uint16_t)v->requested_program, selected = (uint16_t)v->info.program;
  if (v->variants != (base == 0x8d ? 0u : 1u) || selected < base || selected > base + v->variants)
    return 0;
  static const struct {
    unsigned program;
    uint64_t hash;
    uint32_t pcm[4];
  } profiles[] = {{0xaa, UINT64_C(0xe0881026bb7b9ff7), {0x89480, 0x36b0, 0x5fc080ff, 0}},
                  {0xab, UINT64_C(0x2c5729411d3544e7), {0x89af0, 0x36b0, 0x5fc080ff, 0}},
                  {0xac, UINT64_C(0x9e72ad0b004c51f9), {0x89df0, 0x36b0, 0x5fc080ff, 0}},
                  {0xad, UINT64_C(0x5ffda55e07212721), {0x89df0, 0x36b0, 0x5fc080ff, 0}},
                  {0xb9, UINT64_C(0xf084c5755ea7ffeb), {0x9b9b0, 0x36b0, 0x5fc080ff, 0}},
                  {0xba, UINT64_C(0x0992a90931885ae9), {0x9b9b0, 0x36b0, 0x5fc080ff, 0}},
                  {0xb6, UINT64_C(0x504a4bd6fda1c31d), {0x9d3f0, 0x36b0, 0x5fc080ff, 0}},
                  {0xb7, UINT64_C(0x5c078a79dc442dd5), {0x9d9a0, 0x36b0, 0x5fc080ff, 0}},
                  {0xb0, UINT64_C(0x4b1253b5c74bada3), {0x9cf00, 0x36b0, 0x5fc080ff, 0}},
                  {0xb1, UINT64_C(0x584a6400f8370f07), {0x9cf00, 0x36b0, 0x5fc080ff, 0}},
                  {0x8d, UINT64_C(0x9145ef4a3542c459), {0x95340, 0x3e80, 0x5fc080ff, 0}}};
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ v->descriptor[i]) * UINT64_C(1099511628211);
  unsigned k;
  for (k = 0; k < sizeof(profiles) / sizeof(*profiles); k++)
    if (profiles[k].program == selected && profiles[k].hash == hash)
      break;
  if (k == sizeof(profiles) / sizeof(*profiles) || w(v->descriptor) != (selected << 16) ||
      (sample && memcmp(sample, profiles[k].pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return v->registered_r603_pair3e != 0;
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const unsigned row = m ? gh_r603_pair_getup_row(m) : 0;
  if (!o || !m || (row != 0xf34 && row != 0xf3c) || !gh_r603_pair_getup_resource(&m->b) ||
      m->b.model != model || v->request_key != &m->pending_sound || o->model != model ||
      o->resource != m->b.resource || o->resource_bytes != m->b.resource_bytes ||
      o->sequence_offset != m->sequence_offset || o->record_index > 1 || o->source_bank || o->bank ||
      o->source_flags || o->variations || o->program != (int)base)
    return 0;
  const unsigned aa = !o->record_index;
  const uint32_t literal[3] = {(aa ? 0xaa0000u : 0x8d0000u) |
                                   (aa ? (row == 0xf34 ? 29u : 13u) : (row == 0xf34 ? 11u : 5u)),
                               0, aa && row == 0xf3c ? 0x8000u : 0};
  if (o->source_program != (aa ? 0xaa : 0x8d) ||
      !literal_pending_sound_row_at(m, 0x20, 2, o->record_index, literal))
    return 0;
  return aa ? gh_actor_sequence_core_footstep_base(o) == (int)base : base == 0x8d;
}

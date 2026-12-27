#include "game_actor_motion_em60_charge1a.h"
/*Original3104/310C/3114 sound directory20:3/1/2 records.*/
static int em60_charge1a_voice_birth(const struct voice *v, const gh_sequence_sound_proof *o, int adx)
{
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  /* EM60 also uses the same local footstep conversion on both 2146C0
   * turns. The first contact differs by two frames with the direction. */
  if (!adx && m && o && gh_em60_charge1a_resource(&m->b) && m->b.model == model &&
      gh_actor_motion_matches_enemy_call(model->enemy_entry, m, 2, 1, 0) && m->blend_frames == 5 &&
      w(model->root.bytes + 0x2f4) == 0x10800 && !h(model->root.bytes + 0x424) && v->source_owner &&
      !v->direct_request && v->part_index == -1 && !v->variants && v->requested_bank == 1 &&
      v->info.bank == 1 && v->requested_program == 17 && v->info.program == 17 &&
      v->request_key == &m->pending_sound && o->model == model && o->resource == m->b.resource &&
      o->resource_bytes == m->b.resource_bytes && o->sequence_offset == m->sequence_offset &&
      !o->source_flags && !o->variations && !o->source_bank && o->source_program == 0xaa && o->bank == 1 &&
      o->program == 17 && o->record_index < 2) {
    for (unsigned turn = 0x3068; turn <= 0x3070; turn += 8) {
      if (m->motion.offset != w(m->b.resource + turn) || m->sequence_offset != w(m->b.resource + turn + 4))
        continue;
      const uint32_t expected[3] = {o->record_index  ? 0xaa001e
                                    : turn == 0x3068 ? 0xaa0016
                                                     : 0xaa0014,
                                    0, 0};
      return literal_pending_sound_row_at(m, 0x28, 3, o->record_index, expected);
    }
  }
  const unsigned row = gh_em60_charge1a_row(m);
  if (!o || !row || !m->bound || !m->complete || !m->sequence_valid || !v->source_owner ||
      v->direct_request || v->part_index != -1 || v->requested_bank < 1 ||
      v->requested_bank != v->info.bank || v->request_key != &m->pending_sound || o->model != model ||
      o->resource != m->b.resource || o->resource_bytes != m->b.resource_bytes ||
      o->sequence_offset != m->sequence_offset || o->source_flags || o->variations ||
      o->program != v->requested_program)
    return 0;
  const uint8_t *p = model->root.bytes;
  const unsigned phase = row == 0x3104 ? 1 : row == 0x310c ? 3 : 5;
  if (w(p + 0x2f4) != (phase << 16 | 0x1a00u))
    return 0;
  static const uint32_t initial[3][3] = {{0x00060004, 0, 1}, {0x00aa0026, 0, 0}, {0x00400028, 0, 1}};
  static const uint32_t loop[1][3] = {{0x00aa000b, 0, 0}};
  static const uint32_t recover[2][3] = {{0x00aa0009, 0, 0}, {0x00040005, 0, 1}};
  const unsigned count = row == 0x3104 ? 3 : row == 0x310c ? 1 : 2, i = o->record_index;
  if (i >= count)
    return 0;
  const uint32_t *a = row == 0x3104 ? initial[i] : row == 0x310c ? loop[i] : recover[i];
  if (!literal_pending_sound_row_at(m, 0x20, count, i, a) || o->source_bank != (int)a[2] ||
      o->source_program != (int)(a[0] >> 16))
    return 0;
  if (adx)
    return row == 0x3104 && i == 2 && o->bank == 1 && v->requested_program == 0x40 &&
           v->info.program == 0x40 && !v->variants;
  if (a[2])
    return o->bank == 1 && v->requested_program == (int)(a[0] >> 16) &&
           ((v->requested_program == 4 && v->variants == 2 && v->info.program >= 4 &&
             v->info.program <= 6) ||
            (v->requested_program == 6 && !v->variants && v->info.program == 6));
  return !h(p + 0x424) && o->bank == 1 && v->requested_program == 17 && v->info.program == 17 &&
         !v->variants;
}
static int em60_charge1a_pcm(const struct voice *v, const gh_sequence_sound_proof *o, const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!m || !gh_em60_charge1a_resource(&m->b) ||
      (v->registered_finite_voice ? !v->registered_em60_charge1a : !em60_charge1a_voice_birth(v, o, 0)))
    return 0;
  const unsigned p = (unsigned)v->info.program;
  static const struct {
    unsigned cue;
    uint64_t hash;
    uint32_t offset, rate, flags;
  } profiles[] = {{4, UINT64_C(0xb1a7bae7bbd61360), 0x4e050, 16000, 0x5fcb80ff},
                  {5, UINT64_C(0x0724c69c74b5fa1f), 0x4f090, 16000, 0x5fcb80ff},
                  {6, UINT64_C(0x6c1d90108bec94ec), 0x50340, 16000, 0x5fcb80ff},
                  {17, UINT64_C(0x8ed99dbdf7e478e7), 0x1c290, 20000, 0x5fcb80ff}};
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned j = 4; j < 48; ++j)
    hash = (hash ^ v->descriptor[j]) * UINT64_C(1099511628211);
  for (unsigned i = 0; i < sizeof(profiles) / sizeof(*profiles); ++i)
    if (p == profiles[i].cue)
      return w(v->descriptor) == (p << 16 | (uint16_t)v->info.bank) && hash == profiles[i].hash &&
             (!sample || (w(sample) == profiles[i].offset && w(sample + 4) == profiles[i].rate &&
                          w(sample + 8) == profiles[i].flags && !w(sample + 12)));
  return 0;
}

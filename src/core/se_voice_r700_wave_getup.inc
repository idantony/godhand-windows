#include "game_actor_motion_r700_wave_take19.h"
static int r700_wave_getup_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                 const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || !gh_r700_wave_take19_resource(&m->b) || m->b.model != model || !v->source_owner ||
      v->part_index != -1 || v->direct_request || v->requested_bank || v->info.bank)
    return 0;
  const unsigned base = (uint16_t)v->requested_program, selected = (uint16_t)v->info.program;
  if (v->variants != (base == 0x8d ? 0u : 1u) || selected < base || selected > base + v->variants)
    return 0;
  static const struct {
    unsigned program;
    uint64_t hash;
    uint32_t pcm[4];
  } profiles[] = {{0xaa, UINT64_C(0xe0881026bb7b9ff7), {0x89480, 0x36b0, 0x5fc080ff, 0x0}},
                  {0xab, UINT64_C(0x2c5729411d3544e7), {0x89af0, 0x36b0, 0x5fc080ff, 0x0}},
                  {0xac, UINT64_C(0x9e72ad0b004c51f9), {0x89df0, 0x36b0, 0x5fc080ff, 0x0}},
                  {0xad, UINT64_C(0x5ffda55e07212721), {0x89df0, 0x36b0, 0x5fc080ff, 0x0}},
                  {0xb9, UINT64_C(0xf084c5755ea7ffeb), {0x9b9b0, 0x36b0, 0x5fc080ff, 0x0}},
                  {0xba, UINT64_C(0x992a90931885ae9), {0x9b9b0, 0x36b0, 0x5fc080ff, 0x0}},
                  {0xb6, UINT64_C(0x504a4bd6fda1c31d), {0x9d3f0, 0x36b0, 0x5fc080ff, 0x0}},
                  {0xb7, UINT64_C(0x5c078a79dc442dd5), {0x9d9a0, 0x36b0, 0x5fc080ff, 0x0}},
                  {0xb0, UINT64_C(0x4b1253b5c74bada3), {0x9cf00, 0x36b0, 0x5fc080ff, 0x0}},
                  {0xb1, UINT64_C(0x584a6400f8370f07), {0x9cf00, 0x36b0, 0x5fc080ff, 0x0}},
                  {0x8d, UINT64_C(0x9145ef4a3542c459), {0x95340, 0x3e80, 0x5fc080ff, 0x0}}};
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned k = 4; k < 48; k++)
    hash = (hash ^ v->descriptor[k]) * UINT64_C(0x100000001b3);
  unsigned k;
  for (k = 0; k < sizeof(profiles) / sizeof(*profiles); k++)
    if (profiles[k].program == selected && profiles[k].hash == hash)
      break;
  if (k == sizeof(profiles) / sizeof(*profiles) || w(v->descriptor) != (selected << 16) ||
      (sample && memcmp(sample, profiles[k].pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  if (!o || v->request_key != &m->pending_sound || !m->bound || !m->complete || !m->sequence_valid ||
      m->start_frame_bits || m->blend_frames != 10 || model->root.bytes[0x17c3] > 1 ||
      m->flags != 2u * model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(e, m, m->flags, 1, 0) || o->model != model ||
      o->resource != e->resource.bytes || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->record_index > 1 || o->source_bank || o->bank ||
      o->source_flags || o->variations || o->program != (int)base)
    return 0;
  unsigned row = 0;
  if (m->motion.offset == w(e->resource.bytes + 0xf34) &&
      m->sequence_offset == w(e->resource.bytes + 0xf38))
    row = 0xf34;
  if (m->motion.offset == w(e->resource.bytes + 0xf3c) &&
      m->sequence_offset == w(e->resource.bytes + 0xf40))
    row = 0xf3c;
  if (!row)
    return 0;
  const unsigned aa = !o->record_index;
  if (aa ? (o->source_program != 0xaa || gh_actor_sequence_core_footstep_base(o) != (int)base)
         : (o->source_program != 0x8d || base != 0x8d))
    return 0;
  gh_sequence_sound_proof actual;
  if (!gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) || actual.resource != o->resource ||
      actual.resource_bytes != o->resource_bytes || actual.sequence_offset != o->sequence_offset ||
      actual.record_index != o->record_index)
    return 0;
  const uint8_t literal[12] = {aa ? (row == 0xf34 ? 29 : 13) : (row == 0xf34 ? 11 : 5),
                               0,
                               aa ? 0xaa : 0x8d,
                               0,
                               0,
                               0,
                               0,
                               0,
                               0,
                               aa && row == 0xf3c ? 0x80 : 0,
                               0,
                               0};
  const size_t seq = m->sequence_offset, n = e->resource.file_extent;
  if (seq > n || n - seq < 32)
    return 0;
  const unsigned off = h(e->resource.bytes + seq + 12), count = h(e->resource.bytes + seq + 14);
  return off >= 32 && off <= n - seq && count == 2 && count <= (n - seq - off) / 12 &&
         !memcmp(e->resource.bytes + seq + off + o->record_index * 12, literal, 12) &&
         !memcmp(m->pending_sound.sequence_record, literal, 12);
}

/*2276B0 literal MD1 ranged-track sounds, including every CORE record.
 * Capture an issued row and real record once; retain its source epoch for
 * existing finite PCM, duplicate and age consumers after the AI handoff. */
#include "se_voice_r700_em0d_wait.inc"
#include "se_voice_r700_em0d_move.inc"
#include "se_voice_r700_em0d_hurt.inc"
static int r700_em0d25_finite_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                    const uint8_t *sample)
{
 if(r700_em0d_hurt_voice(v,o,sample)||r700_em0d_move_voice(v,o,sample)||r700_em0d_wait_voice(v,o,sample))return 1;
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || !gh_r700_em0d25_owner(&m->b) || m->b.model != model || !v->source_owner ||
      v->direct_request || v->part_index != -1 || v->requested_bank != v->info.bank)
    return 0;
  const unsigned bank = v->info.bank > 0, selected = (uint16_t)v->info.program,
                 base = (uint16_t)v->requested_program;
  const unsigned variations = (bank && base == 4) || (!bank && base == 0xaa) ? 1u : 0u;
  if (v->variants != variations || selected < base || selected > base + variations)
    return 0;
  static const struct {
    unsigned bank, program;
    uint64_t hash;
    uint32_t pcm[4];
  } profiles[] = {
      {1, 4, UINT64_C(0x2a8638b1ee3d9f9d), {0x9ef0, 0x2b11, 0x5fcb80ff, 0x0}},
      {1, 5, UINT64_C(0x044efc03ff4ffec5), {0xa690, 0x2b11, 0x5fcb80ff, 0x0}},
      {1, 6, UINT64_C(0x23e141c01d0dd356), {0xb620, 0x2b11, 0x5fcb80ff, 0x0}},
      {1, 17, UINT64_C(0x16e54e9fc01549ad), {0x5be0, 0x3e80, 0x5fcb80ff, 0x0}},
      {0, 2, UINT64_C(0xc0201545b1ec2526), {0x436f0, 0x4650, 0x5fc080ff, 0x0}},
      {0, 141, UINT64_C(0x9145ef4a3542c459), {0x95340, 0x3e80, 0x5fc080ff, 0x0}},
      {0, 142, UINT64_C(0x7cec6230372c7280), {0x57420, 0x3e80, 0x5fc080ff, 0x0}},
      {0, 180, UINT64_C(0x660157c4c8f01ac2), {0xe6d0, 0x3e80, 0x5fc080ff, 0x0}},
      {0, 170, UINT64_C(0xe0881026bb7b9ff7), {0x89480, 0x36b0, 0x5fc080ff, 0x0}},
      {0, 171, UINT64_C(0x2c5729411d3544e7), {0x89af0, 0x36b0, 0x5fc080ff, 0x0}},
  };
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned j = 4; j < 48; j++)
    hash = (hash ^ v->descriptor[j]) * UINT64_C(0x100000001b3);
  unsigned i;
  for (i = 0; i < sizeof(profiles) / sizeof(*profiles); i++)
    if (profiles[i].bank == bank && profiles[i].program == selected && profiles[i].hash == hash)
      break;
  if (i == sizeof(profiles) / sizeof(*profiles) ||
      w(v->descriptor) != (selected << 16 | (uint16_t)v->info.bank) ||
      (sample && memcmp(sample, profiles[i].pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const unsigned row = gh_r700_em0d25_issued_row(m);
  if (!row || !o || v->request_key != &m->pending_sound || o->model != model ||
      o->resource != e->resource.bytes || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_flags || o->variations ||
      o->program != v->requested_program)
    return 0;
  gh_sequence_sound_proof actual;
  if (!gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) || actual.resource != o->resource ||
      actual.resource_bytes != o->resource_bytes || actual.sequence_offset != o->sequence_offset ||
      actual.record_index != o->record_index)
    return 0;
  static const struct {
    uint16_t row;
    uint8_t index, frame, program, bank;
  } records[] = {{0x1f10, 0, 15, 6, 1},    {0x1f10, 1, 15, 0x8e, 0}, {0x1f10, 2, 28, 0xb4, 0},
                 {0x1f18, 0, 7, 4, 1},     {0x1f18, 1, 7, 2, 0},     {0x1f24, 0, 7, 0x8d, 0},
                 {0x1f24, 1, 18, 0xaa, 0}, {0x1f34, 0, 9, 4, 1},     {0x1f34, 1, 15, 2, 0},
                 {0x1f34, 2, 34, 0xaa, 0}, {0x1f34, 3, 5, 0x8d, 0}};
  for (unsigned j = 0; j < sizeof(records) / sizeof(*records); j++) {
    if (records[j].row != row || records[j].index != o->record_index ||
        o->source_program != records[j].program || o->source_bank != records[j].bank)
      continue;
    const uint8_t literal[12] = {
        records[j].frame, 0, records[j].program, 0, 0, 0, 0, 0, records[j].bank, 0, 0, 0};
    const size_t seq = m->sequence_offset, n = e->resource.file_extent;
    if (seq > n || n - seq < 32)
      return 0;
    const unsigned off = h(e->resource.bytes + seq + 12), count = h(e->resource.bytes + seq + 14);
    if (off < 32 || off > n - seq || count > (n - seq - off) / 12 || o->record_index >= count)
      return 0;
    if (memcmp(e->resource.bytes + seq + off + 12 * o->record_index, literal, 12) ||
        memcmp(m->pending_sound.sequence_record, literal, 12))
      return 0;
    if (records[j].program == 0xaa)
      return (o->bank == 1 && o->program == 17 && bank && base == 17) ||
             (!o->bank && o->program == 0xaa && !bank && base == 0xaa);
    return o->bank == records[j].bank && o->program == records[j].program && bank == records[j].bank;
  }
  return 0;
}

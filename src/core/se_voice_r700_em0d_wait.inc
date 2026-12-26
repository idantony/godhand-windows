#include "game_enemy_r700_em0d_wait.h"
static int r700_em0d_wait_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || !gh_r700_em0d25_owner(&m->b) || !v->source_owner || v->part_index != -1 ||
      v->requested_bank != v->info.bank)
    return 0;
  const unsigned bank = v->info.bank > 0, base = (uint16_t)v->requested_program,
                 selected = (uint16_t)v->info.program;
  const unsigned variations = bank && (base == 4 || base == 42) ? 1u : 0u;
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
      {1, 10, UINT64_C(0xb1cc5a78d9c8a854), {0x161c0, 0x2b11, 0x5fcb80ff, 0x0}},
      {1, 11, UINT64_C(0x784ace6c3544984d), {0x17880, 0x2b11, 0x5fcb80ff, 0x0}},
      {1, 42, UINT64_C(0x64ca8cbb7bad470a), {0x0, 0x3e80, 0x5fcb80ff, 0x0}},
      {1, 43, UINT64_C(0x9f01f326298f134c), {0x2b80, 0x3e80, 0x5fcb80ff, 0x0}},
      {0, 142, UINT64_C(0x7cec6230372c7280), {0x57420, 0x3e80, 0x5fc080ff, 0x0}},
  };
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ v->descriptor[i]) * UINT64_C(0x100000001b3);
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
  if (v->direct_request)
    return !o && bank && (base == 10 || base == 11) &&
           gh_enemy_r700_em0d_wait_sound_request(model, (const gh_motion_sound_request *)v->request_key);
  const unsigned row = gh_r700_em0d_wait_row(m);
  if (!row || !o || v->request_key != &m->pending_sound || o->model != model ||
      o->resource != e->resource.bytes || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_flags || o->variations ||
      o->source_bank != bank || o->bank != (int)bank || o->source_program != base ||
      o->program != (int)base)
    return 0;
  static const struct {
    uint16_t row;
    uint8_t index, frame, program, bank;
  } records[] = {{0xb84, 0, 20, 11, 1},  {0xb8c, 0, 20, 10, 1}, {0xb94, 0, 31, 142, 0},
                 {0xb94, 1, 80, 142, 0}, {0xb94, 2, 17, 10, 1}, {0xb9c, 0, 41, 4, 1},
                 {0xb9c, 1, 69, 4, 1},   {0xba4, 0, 30, 11, 1}, {0xba4, 1, 34, 42, 1},
                 {0xba4, 2, 97, 42, 1},  {0xbac, 0, 38, 6, 1}};
  gh_sequence_sound_proof actual;
  if (!gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) || actual.resource != o->resource ||
      actual.resource_bytes != o->resource_bytes || actual.sequence_offset != o->sequence_offset ||
      actual.record_index != o->record_index)
    return 0;
  for (unsigned j = 0; j < sizeof(records) / sizeof(*records); j++)
    if (row == records[j].row && o->record_index == records[j].index && base == records[j].program &&
        bank == records[j].bank) {
      const uint8_t literal[12] = {
          records[j].frame, 0, records[j].program, 0, 0, 0, 0, 0, records[j].bank, 0, 0, 0};
      const size_t seq = m->sequence_offset, n = e->resource.file_extent;
      if (seq > n || n - seq < 32)
        return 0;
      const unsigned off = h(e->resource.bytes + seq + 12), count = h(e->resource.bytes + seq + 14);
      return off >= 32 && off <= n - seq && count <= (n - seq - off) / 12 && o->record_index < count &&
             !memcmp(e->resource.bytes + seq + off + 12 * o->record_index, literal, 12) &&
             !memcmp(m->pending_sound.sequence_record, literal, 12);
    }
  return 0;
}

#include "game_actor_motion_r700_em0d_hurt.h"
#include "game_actor_motion_r700_em24_getup.h"
/* EM76/MD1's original20D hurt: direct local GetSe0 plus26F120 CORE8C;
 * each9D0/9D8/9F0 SEQ contains literal COREAA steps. The appearance7
 * entry/wait1EAC has zero sound records and issues no invented cue. */
#include "se_voice_r700_em0d_wall_getup.inc"
static int r700_em0d_hurt_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                const uint8_t *sample)
{
  if(r700_em0d_wall_getup_voice(v,o,sample))return 1;
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || (!gh_r700_em0d25_owner(&m->b) && !gh_r700_em24_recovery_binding(&m->b)) || m->b.model != model || !v->source_owner ||
      v->part_index != -1 || v->requested_bank != v->info.bank)
    return 0;
  const unsigned bank = v->info.bank > 0, base = (uint16_t)v->requested_program,
                 selected = (uint16_t)v->info.program;
  const unsigned variations = (bank && base == 0) || (!bank && base == 0xaa) ? 1u : 0u;
  if (v->variants != variations || selected < base || selected > base + variations)
    return 0;
  static const struct {
    unsigned bank, program;
    uint64_t hash;
    uint32_t pcm[4];
  } profiles[] = {
      {1, 0, UINT64_C(0x39c988dbef36207e), {0xc440, 0x2b11, 0x5fcb80ff, 0x0}},
      {1, 1, UINT64_C(0xdf47e1af55a0fe4c), {0xca90, 0x2b11, 0x5fcb80ff, 0x0}},
      {1, 2, UINT64_C(0xed500070216ef7f3), {0xd3a0, 0x2b11, 0x5fcb80ff, 0x0}},
      {1, 17, UINT64_C(0x16e54e9fc01549ad), {0x5be0, 0x3e80, 0x5fcb80ff, 0x0}},
      {0, 140, UINT64_C(0x483de254e9955886), {0x80ad0, 0x36b0, 0x5fc080ff, 0x0}},
      {0, 141, UINT64_C(0x9145ef4a3542c459), {0x95340,0x3e80,0x5fc080ff,0}},
      {0, 170, UINT64_C(0xe0881026bb7b9ff7), {0x89480, 0x36b0, 0x5fc080ff, 0x0}},
      {0, 171, UINT64_C(0x2c5729411d3544e7), {0x89af0, 0x36b0, 0x5fc080ff, 0x0}},
  };
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ v->descriptor[i]) * UINT64_C(0x100000001b3);
  const int em24 = gh_r700_em24_recovery_binding(&m->b);
  static const struct {
    unsigned program;
    uint64_t hash;
    uint32_t pcm[4];
  } em24_local[] = {{0, UINT64_C(0x0bd908adf639f13b), {0x4f40, 0x2b11, 0x5fcb80ff, 0}},
                    {1, UINT64_C(0x60a3d01892475785), {0x55f0, 0x2b11, 0x5fcb80ff, 0}},
                    {2, UINT64_C(0x3b493f613d56f53e), {0x5cc0, 0x2b11, 0x5fcb80ff, 0}},
                    {17, UINT64_C(0xfc5ca9fd8fc7e6db), {0x4f40, 0x2b11, 0x5fcb80ff, 0}}};
  const uint32_t *expected_pcm = NULL;
  uint64_t expected_hash = 0;
  if (em24 && bank)
    for (unsigned j = 0; j < sizeof(em24_local) / sizeof(*em24_local); ++j)
      if (em24_local[j].program == selected) {
        expected_hash = em24_local[j].hash;
        expected_pcm = em24_local[j].pcm;
      }
  if (em24 && bank && !expected_pcm)
    return 0;
  unsigned i;
  for (i = 0; i < sizeof(profiles) / sizeof(*profiles); i++)
    if (profiles[i].bank == bank && profiles[i].program == selected &&
        (em24&&bank?expected_hash:profiles[i].hash) == hash)
      break;
  if (i == sizeof(profiles) / sizeof(*profiles) ||
      w(v->descriptor) != (selected << 16 | (uint16_t)v->info.bank) ||
      (sample && memcmp(sample, em24&&bank?expected_pcm:profiles[i].pcm, 16)))
    return 0;
  /* A signed PCM/source receipt, once minted, outlives the current hurt
  * C1 and HP ledger. Existing source epoch, age and detach consumers apply. */
  if (v->registered_finite_voice)
    return 1;
  if (v->direct_request)
    return !o && ((bank && base <= 2) || (!bank && base == 0x8c)) &&
           (gh_enemy_r700_em0d_hurt_sound_request(model,(const gh_motion_sound_request*)v->request_key)||
            gh_enemy_r700_em24_getup_sound_request(model,(const gh_motion_sound_request*)v->request_key));
  const unsigned row = gh_r700_em24_getup_row(m)?gh_r700_em24_getup_row(m):gh_r700_em0d_hurt_row(m);
  if (!row || !o || v->request_key != &m->pending_sound || o->model != model ||
      o->resource != e->resource.bytes || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_bank || o->source_flags || o->variations ||
      o->source_program != (base==0x8d?0x8du:0xaau) || o->program != (int)base)
    return 0;
  if (!((o->bank == 1 && bank && base == 17) || (!o->bank && !bank && (base == 0xaa||base==0x8d))))
    return 0;
  gh_sequence_sound_proof actual;
  if (!gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) || actual.resource != o->resource ||
      actual.resource_bytes != o->resource_bytes || actual.sequence_offset != o->sequence_offset ||
      actual.record_index != o->record_index)
    return 0;
  static const struct {
    uint16_t row;
    uint8_t index, frame;
  } records[] = {
      {0x1788,0,18},{0x1788,1,30},{0x1788,2,40},{0x1788,3,25},
      {0x1790,0,30},{0x1790,1,42},{0x1790,2,26},
      {0x1690,0,20},{0x1690,1,30},{0x1690,2,42},{0x1690,3,51},
      {0x16a8,0,15},{0x16a8,1,23},{0x16a8,2,35},
      {0x9d0, 0, 15}, {0x9d0, 1, 24}, {0x9d0, 2, 31}, {0x9d0, 3, 57}, {0x9d0, 4, 76}, {0x9d0, 5, 88},
      {0x9d8, 0, 12}, {0x9d8, 1, 19}, {0x9d8, 2, 29}, {0x9d8, 3, 35}, {0x9d8, 4, 50}, {0x9d8, 5, 67},
      {0x9d8, 6, 84}, {0x9f0, 0, 7},  {0x9f0, 1, 16}, {0x9f0, 2, 24}, {0x9f0, 3, 30},  {0x9f0,4,38},
 {0xaf4,0,10},{0xaf4,1,22},{0xafc,0,15},{0xafc,1,21},
  };
  for (unsigned j = 0; j < sizeof(records) / sizeof(*records); j++) {
    if (row != records[j].row || o->record_index != records[j].index)
      continue;
    const uint8_t literal[12] = {
        records[j].frame,
        0,
        ((row == 0x1788 && records[j].index == 3) || (row == 0x1790 && records[j].index == 2)) ? 0x8d
                                                                                               : 0xaa,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0};
    const uint8_t *r = e->resource.bytes;
    const size_t seq = m->sequence_offset, n = e->resource.file_extent;
    if (seq > n || n - seq < 32)
      return 0;
    const unsigned off = h(r + seq + 12), count = h(r + seq + 14);
    return off >= 32 && off <= n - seq && count <= (n - seq - off) / 12 && o->record_index < count &&
           !memcmp(r + seq + off + 12 * o->record_index, literal, 12) &&
           !memcmp(m->pending_sound.sequence_record, literal, 12);
  }
  return 0;
}

#include "game_actor_motion_r700_em0f64.h"
/*1209A0 borrows1064/106C. Capture the exact source once; the shared
 *em0f_player0c finite record then keeps the lender epoch after C1 changes. */
static int r700_em0f1a_sequence_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                      const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!m || !v->source_owner || v->direct_request || v->part_index != -1 || v->requested_bank)
    return 0;
  const unsigned base = (uint16_t)v->requested_program, selected = (uint16_t)v->info.program;
  const unsigned bank = base == 209 || base == 214 ? 3u : 0u, actual = bank ? base - 200u : base;
  const unsigned variants = base == 70 || base == 255 ? 1u : 0u;
  if ((base != 209 && base != 214 && base != 255 && base != 45 && base != 70 && base != 80) ||
      v->info.bank != (int)bank || v->variants != variants || selected < actual ||
      selected > actual + variants)
    return 0;
  static const struct {
    unsigned bank, program;
    uint64_t hash;
    uint32_t pcm[4];
  } profiles[] = {{3, 9, UINT64_C(0x3956b8540e662d7d), {0xeaf0, 0x2b11, 0x5fcb80ff, 0}},
                  {3, 14, UINT64_C(0x99b2a9d19fb6dfe1), {0x8d80, 0x2b11, 0x5fcb80ff, 0}},
                  {0, 255, UINT64_C(0xebe3373f1bf2fc3f), {0x79ed0, 0x3e80, 0x5fc080ff, 0}},
                  {0, 256, UINT64_C(0xb66a333fa2e54163), {0x79ed0, 0x3e80, 0x5fc080ff, 0}},
                  {0, 45, UINT64_C(0x18befac7b9e39821), {0x62fc0, 0x4650, 0x5fc080ff, 0}},
                  {0, 70, UINT64_C(0xdc6414793993851d), {0x89480, 0x36b0, 0x5fc080ff, 0}},
                  {0, 71, UINT64_C(0x85f039da3bde9d51), {0x89af0, 0x36b0, 0x5fc080ff, 0}},
                  {0, 80, UINT64_C(0xa515a3b04efde8f0), {0xe6d0, 0x3e80, 0x5fc080ff, 0}}};
  unsigned i = 0;
  for (; i < sizeof(profiles) / sizeof(*profiles); i++)
    if (profiles[i].bank == bank && profiles[i].program == selected)
      break;
  if (i == sizeof(profiles) / sizeof(*profiles))
    return 0;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned j = 4; j < 48; j++)
    hash = (hash ^ v->descriptor[j]) * UINT64_C(0x100000001b3);
  if (w(v->descriptor) != (selected << 16 | bank) || hash != profiles[i].hash ||
      (sample && memcmp(sample, profiles[i].pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return v->em0f_player0c_entry && gh_r700_em0f64_lender(v->em0f_player0c_entry, model->work);
  if (!gh_r700_em0f64_player_bound(m) || !o || v->request_key != &m->pending_sound || o->model != model ||
      o->resource != m->b.resource || o->sequence_offset != m->sequence_offset || o->source_bank ||
      o->bank || o->source_flags || o->variations || o->source_program != (int16_t)base ||
      o->program != (int16_t)base)
    return 0;
  const gh_enemy_entry *e = m->b.borrowed_resource_entry;
  const size_t n = e->resource.file_extent, seq = m->sequence_offset;
  const int dead = m->motion.offset == w(m->b.resource + 0x106c);
  const unsigned count = dead ? 5 : 7;
  if (o->resource_bytes != n || o->record_index >= count || seq > n || n - seq < 0x20)
    return 0;
  const uint8_t *r = m->b.resource + seq;
  const size_t off = h(r + 12) + (size_t)o->record_index * 12;
  if (h(r + 14) != count || off > n - seq || n - seq - off < 12 ||
      memcmp(r + off, m->pending_sound.sequence_record, 12))
    return 0;
  static const uint8_t live_frames[7] = {16, 13, 13, 27, 38, 45, 49}, dead_frames[5] = {16, 13, 13, 32, 60};
  static const uint16_t live_programs[7] = {209, 45, 255, 70, 70, 70, 70},
                        dead_programs[5] = {214, 45, 255, 80, 80};
  return h(r + off) == (dead ? dead_frames : live_frames)[o->record_index] &&
         base == (dead ? dead_programs : live_programs)[o->record_index] && !w(r + off + 4) &&
         !w(r + off + 8);
}

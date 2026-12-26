#include "game_actor_motion_r700_em0d_hurt.h"
#include "game_actor_motion_r702_take19_wall.h"
/* Same original MD1 wall and get-up rows as the shared native callers.
 * Literal receipts mint finite PCM; action changes do not revoke a sample. */
static int r700_em0d_wall_getup_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                      const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || m->b.model != model || !gh_r700_em0d25_owner(&m->b) || !v->source_owner ||
      v->direct_request || v->part_index != -1 || v->requested_bank != v->info.bank ||
      v->requested_program != v->info.program || v->variants)
    return 0;
  const unsigned bank = v->info.bank > 0, program = (uint16_t)v->info.program;
  static const struct {
    unsigned bank, program;
    uint64_t hash;
    uint32_t pcm[4];
  } profiles[] = {{0, 0x7, UINT64_C(0xb35e4902b09f9b13), {0x40b70, 0x4650, 0x5fc080ff, 0x0}},
                  {0, 0xb4, UINT64_C(0x660157c4c8f01ac2), {0xe6d0, 0x3e80, 0x5fc080ff, 0x0}},
                  {0, 0x8d, UINT64_C(0x9145ef4a3542c459), {0x95340, 0x3e80, 0x5fc080ff, 0x0}},
                  {0, 0x29, UINT64_C(0x65176afab8f87389), {0x95340, 0x3e80, 0x5fc080ff, 0x0}},
                  {1, 0x11, UINT64_C(0x16e54e9fc01549ad), {0x5be0, 0x3e80, 0x5fcb80ff, 0x0}}};
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ v->descriptor[i]) * UINT64_C(0x100000001b3);
  unsigned i;
  for (i = 0; i < sizeof(profiles) / sizeof(*profiles); i++)
    if (profiles[i].bank == bank && profiles[i].program == program && profiles[i].hash == hash)
      break;
  if (i == sizeof(profiles) / sizeof(*profiles) ||
      w(v->descriptor) != (program << 16 | (uint16_t)v->info.bank) ||
      (sample && memcmp(sample, profiles[i].pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  if (!o || !gh_r700_em0d_paid_hit(&m->b, 1) || v->request_key != &m->pending_sound || !m->bound ||
      !m->complete || !m->sequence_valid || m->start_frame_bits || model->root.bytes[0x17c3] > 1 ||
      m->flags != 2u * model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(e, m, m->flags, 1, 0) || o->model != model ||
      o->resource != e->resource.bytes || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_bank || o->source_flags || o->variations)
    return 0;
  gh_sequence_sound_proof actual;
  if (!gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) || actual.resource != o->resource ||
      actual.resource_bytes != o->resource_bytes || actual.sequence_offset != o->sequence_offset ||
      actual.record_index != o->record_index)
    return 0;
  static const struct {
    uint16_t row;
    uint8_t index, frame, program;
  } records[] = {{0xa30, 0, 1, 0x7},   {0xa38, 0, 1, 0xb4},  {0xa50, 0, 1, 0x7},   {0xa58, 0, 1, 0xb4},
                 {0xb04, 0, 52, 0x8d}, {0xb04, 1, 32, 0xaa}, {0xb04, 2, 51, 0xaa}, {0xb04, 3, 74, 0xaa},
                 {0xb0c, 0, 51, 0x8d}, {0xb0c, 1, 30, 0xaa}, {0xb0c, 2, 45, 0xaa}, {0xb0c, 3, 62, 0xaa},
                 {0xb14, 0, 26, 0x29}, {0xb14, 1, 31, 0xaa}, {0xb14, 2, 62, 0xaa}, {0xb14, 3, 73, 0xaa}};
  for (unsigned j = 0; j < sizeof(records) / sizeof(*records); j++) {
    const unsigned row = records[j].row, source_program = records[j].program, wall = row < 0xb00;
    if (o->record_index != records[j].index || m->motion.offset != w(e->resource.bytes + row) ||
        m->sequence_offset != w(e->resource.bytes + row + 4) || m->blend_frames != (wall ? 3u : 10u))
      continue;
    if (wall && !gh_r702_19_bound_wall(m) && !gh_r702_19_wall_tail(m))
      return 0;
    if (o->source_program != (int)source_program || o->program != (int)program ||
        (source_program == 0xaa ? (o->bank != 1 || !bank || program != 17)
                                : (o->bank || bank || program != source_program)))
      return 0;
    const size_t seq = m->sequence_offset, n = e->resource.file_extent;
    if (seq > n || n - seq < 32)
      return 0;
    const unsigned off = h(e->resource.bytes + seq + 12), count = h(e->resource.bytes + seq + 14);
    const uint8_t literal[12] = {records[j].frame, 0, source_program, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    return off >= 32 && off <= n - seq && count <= (n - seq - off) / 12 && o->record_index < count &&
           !memcmp(e->resource.bytes + seq + off + o->record_index * 12, literal, 12) &&
           !memcmp(m->pending_sound.sequence_record, literal, 12);
  }
  return 0;
}

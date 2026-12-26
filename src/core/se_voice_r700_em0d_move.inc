/* Original EM0D movement tracks: capture only the issued literal row.
 * Registered finite voices retain PCM/source across a later C1 change. */
static unsigned r700_em0d_move_sound_row(const gh_actor_motion *m)
{
  if (!m || !gh_r700_em0d25_owner(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->b.model->motion_owner != m || m->start_frame_bits ||
      m->flags != 2u * m->b.model->root.bytes[0x17c3] || m->b.model->root.bytes[0x17c3] > 1 ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, m->flags, 1, 0))
    return 0;
  static const unsigned rows[] = {0x828, 0x830, 0x838, 0x840, 0x84c, 0x854, 0x85c, 0x864, 0x86c};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++)
    if (m->blend_frames == (rows[i] == 0x85c || rows[i] == 0x864 ? 5u : 10u) &&
        gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, rows[i]))
      return rows[i];
  return 0;
}
static int r700_em0d_move_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || !gh_r700_em0d25_owner(&m->b) || !v->source_owner || v->direct_request ||
      v->part_index != -1 || v->requested_bank != v->info.bank)
    return 0;
  const unsigned bank = v->info.bank > 0, base = (uint16_t)v->requested_program,
                 selected = (uint16_t)v->info.program;
  const unsigned variations = !bank && base == 0xaa ? 1u : 0u;
  if (v->variants != variations || selected < base || selected > base + variations)
    return 0;
  static const struct {
    unsigned bank, program;
    uint64_t hash;
    uint32_t pcm[4];
  } profiles[] = {
      {1, 17, UINT64_C(0x16e54e9fc01549ad), {0x5be0, 0x3e80, 0x5fcb80ff, 0x0}},
      {0, 170, UINT64_C(0xe0881026bb7b9ff7), {0x89480, 0x36b0, 0x5fc080ff, 0x0}},
      {0, 171, UINT64_C(0x2c5729411d3544e7), {0x89af0, 0x36b0, 0x5fc080ff, 0x0}},
      {0, 141, UINT64_C(0x9145ef4a3542c459), {0x95340, 0x3e80, 0x5fc080ff, 0x0}},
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
  const unsigned row = r700_em0d_move_sound_row(m);
  if (!row || !o || v->request_key != &m->pending_sound || o->model != model ||
      o->resource != e->resource.bytes || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_flags || o->variations || o->source_bank ||
      o->program != (int)base)
    return 0;
  gh_sequence_sound_proof actual;
  if (!gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) || actual.resource != o->resource ||
      actual.resource_bytes != o->resource_bytes || actual.sequence_offset != o->sequence_offset ||
      actual.record_index != o->record_index)
    return 0;
  static const struct {
    uint16_t row;
    uint8_t index, frame, program;
    uint32_t source;
  } records[] = {
      {0x830, 0, 12, 170, 0x0}, {0x830, 1, 31, 170, 0x0},    {0x830, 2, 51, 170, 0x0},
      {0x830, 3, 70, 170, 0x0}, {0x838, 0, 11, 170, 0x0},    {0x838, 1, 28, 170, 0x0},
      {0x838, 2, 43, 170, 0x0}, {0x838, 3, 59, 170, 0x0},    {0x840, 0, 8, 170, 0x0},
      {0x840, 1, 20, 170, 0x0}, {0x840, 2, 31, 170, 0x0},    {0x840, 3, 43, 170, 0x0},
      {0x84c, 0, 10, 170, 0x0}, {0x84c, 1, 21, 170, 0x0},    {0x84c, 2, 35, 170, 0x0},
      {0x84c, 3, 46, 170, 0x0}, {0x854, 0, 6, 170, 0x0},     {0x854, 1, 18, 170, 0x0},
      {0x854, 2, 31, 170, 0x0}, {0x854, 3, 45, 170, 0x0},    {0x85c, 0, 16, 170, 0x0},
      {0x85c, 1, 26, 170, 0x0}, {0x85c, 2, 8, 141, 0x0},     {0x864, 0, 15, 170, 0x0},
      {0x864, 1, 24, 170, 0x0}, {0x864, 2, 6, 141, 0x0},     {0x86c, 0, 2, 141, 0x0},
      {0x86c, 1, 31, 170, 0x0}, {0x86c, 2, 37, 170, 0x8000},
  };
  for (unsigned j = 0; j < sizeof(records) / sizeof(*records); j++) {
    if (row != records[j].row || o->record_index != records[j].index ||
        o->source_program != records[j].program)
      continue;
    const uint8_t *r = m->pending_sound.sequence_record;
    if (h(r) != records[j].frame || h(r + 2) != records[j].program || w(r + 4) ||
        w(r + 8) != records[j].source)
      return 0;
    if (records[j].program == 0xaa)
      return (o->bank == 1 && base == 17 && bank) || (!o->bank && base == 0xaa && !bank);
    return !o->bank && base == 0x8d && !bank;
  }
  return 0;
}

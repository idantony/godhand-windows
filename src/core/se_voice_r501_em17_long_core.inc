/* Original EM17 own long-hold7D8/7F0 CORE records. These are not
 *PL00's independently borrowed7F8/800 voices or a generic CORE permit. */
static int r501_em17_long_core_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                     const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!e || !m || !gh_r501_em17_binding(&m->b) || !v->source_owner || v->direct_request ||
      v->part_index != -1 || v->requested_bank || v->info.bank || v->variants ||
      v->requested_program != v->info.program)
    return 0;
  const unsigned base = (unsigned)v->requested_program;
  static const struct {
    unsigned program;
    uint64_t hash;
    uint32_t pcm[4];
  } profiles[] = {{133u, UINT64_C(0x124af32ff85d6b41), {0xa2f60u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                  {135u, UINT64_C(0x0c35c7af4193d21a), {0xa1ed0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                  {170u, UINT64_C(0xe0881026bb7b9ff7), {0x89480u, 0x36b0u, 0x5fc080ffu, 0x0u}},
                  {172u, UINT64_C(0x9e72ad0b004c51f9), {0x89df0u, 0x36b0u, 0x5fc080ffu, 0x0u}},
                  {185u, UINT64_C(0xf084c5755ea7ffeb), {0x9b9b0u, 0x36b0u, 0x5fc080ffu, 0x0u}},
                  {182u, UINT64_C(0x504a4bd6fda1c31d), {0x9d3f0u, 0x36b0u, 0x5fc080ffu, 0x0u}},
                  {176u, UINT64_C(0x4b1253b5c74bada3), {0x9cf00u, 0x36b0u, 0x5fc080ffu, 0x0u}}};
  unsigned j = 0;
  for (; j < sizeof(profiles) / sizeof(*profiles); j++)
    if (profiles[j].program == base)
      break;
  if (j == sizeof(profiles) / sizeof(*profiles) || w(v->descriptor) != (base << 16))
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ v->descriptor[i]) * UINT64_C(1099511628211);
  if (hash != profiles[j].hash || (sample && memcmp(sample, profiles[j].pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  const unsigned phase = p[0x2f6];
  if (!o || h(p + 0x2f4) != 0x4e00 || p[0x2f7] || p[0x17c3] || !m->bound || !m->complete ||
      !m->sequence_valid || !gh_enemy_entry_model_is_long_grab_lender(model) ||
      !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) || m->start_frame_bits || m->flags ||
      m->blend_frames != (phase < 4 ? 0u : 3u) || v->request_key != &m->pending_sound ||
      o->model != model || o->resource != r || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_flags || o->variations || o->source_bank ||
      o->bank || o->program != (int)base)
    return 0;
  unsigned row = 0, count = 0;
  if (phase == 3) {
    row = 0x7d8;
    count = 2;
  } else if (phase == 5) {
    row = 0x7f0;
    count = 7;
  } else
    return 0;
  if (m->motion.offset != w(r + row) || m->sequence_offset != w(r + row + 4))
    return 0;
  static const struct {
    unsigned row, index;
    uint32_t literal[3];
  } records[] = {{0x7d8, 1, {0x850002, 0, 0x8000}},
                 {0x7f0, 1, {0x870018, 0, 0}},
                 {0x7f0, 2, {0xaa0027, 0, 0}},
                 {0x7f0, 4, {0x850002, 0, 0}},
                 {0x7f0, 6, {0xaa0033, 0, 0}}};
  for (unsigned i = 0; i < sizeof(records) / sizeof(*records); i++)
    if (records[i].row == row && records[i].index == o->record_index &&
        h((const uint8_t *)records[i].literal + 2) == o->source_program &&
        (o->source_program == base ||
         (o->source_program == 0xaa && gh_actor_sequence_core_footstep_base(o) == (int)base)) &&
        literal_pending_sound_row_at(m, 0x20, count, o->record_index, records[i].literal))
      return 1;
  return 0;
}

/* Original EM79 MD0 walk/chase/turn C1s share SE78 local17. */
static int r804_locomotion_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                 const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || !gh_r804_entry_binding(&m->b) || model != m->b.model || model->part_count != 30 ||
      e->resource.file_extent != 2034944u || !v->source_owner || v->direct_request || v->part_index != -1 ||
      v->requested_bank < 1 || v->requested_bank != v->info.bank || v->requested_program != 17 ||
      v->info.program != 17 || v->variants)
    return 0;
  const uint8_t *d = v->descriptor;
  static const uint32_t parameters[11] = {0x21e000du, 0x23cu,   0x200000u, 0x500050u, 0x5a0040u, 0x80ff80u,
                                          0x70000u,   0x10005u, 0x400u,    0xffffu,   0};
  static const uint32_t pcm[4] = {0x5be0u, 16000, 0x5fcb80ffu, 0};
  if (w(d) != (17u << 16 | (uint16_t)v->info.bank) || memcmp(d + 4, parameters, 44) ||
      (sample && memcmp(sample, pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  const unsigned state = h(p + 0x2f4), phase = p[0x2f6];
  const int mirrored=state==0x1401||!state||state==0x500||state==0x600||state==0x700||state==0x800;
  if (!o ||
      p[0x2f7] > (state == 0x700 ||
                  (state == 0x800 && gh_r804_turn_pair(&m->b, m->motion.offset, m->sequence_offset))) ||
      p[0x17c3] > mirrored || h(p + 0x424) || phase < 1 || phase > (state ? 1u : 3u) ||
      v->request_key != &m->pending_sound ||
      !gh_actor_motion_matches_enemy_call(e, m, mirrored ? 2u : 0u, 1, 0) || m->flags != 2u * p[0x17c3] ||
      m->start_frame_bits ||
      m->blend_frames != (state == 0x1401  ? 3u
                          : state == 0x800 ? 5u
                                           : 10u) ||
      o->model != model || o->resource != r || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_bank || o->source_program != 0xaa ||
      o->source_flags || o->variations || o->bank != 1 || o->program != 17)
    return 0;
  const uint8_t *record = m->pending_sound.sequence_record;
  if (h(record + 2) != 0xaa || w(record + 4))
    return 0;
  if (state == 0x1401) {
    const size_t i = o->record_index;
    if (w(record + 8))
      return 0;
    if (m->motion.offset == w(r + 0xb2c) && m->sequence_offset == w(r + 0xb30)) {
      static const uint8_t steps[] = {0, 43, 56, 65};
      return i > 0 && i < 4 && h(record) == steps[i];
    }
    return m->motion.offset == w(r + 0xb34) && m->sequence_offset == w(r + 0xb38) && i < 2 &&
           h(record) == (i ? 66u : 51u);
  }
  /* Original 214298 turn5 uses its own two 29-frame C1s. The third
   * word's 8000 bit alternates between the two footsteps; preserve it
   * rather than treating these records as ordinary zero-flag AA cues. */
  if (state == 0x800) {
    static const unsigned turn_rows[] = {0x1fe4, 0x1fec};
    static const uint8_t turn_frames[2][2] = {{8, 16}, {8, 18}};
    const unsigned index = o->record_index;
    for (unsigned i = 0; i < 2; ++i)
      if (m->motion.offset == w(r + turn_rows[i]) && m->sequence_offset == w(r + turn_rows[i] + 4))
        return index < 2 && h(record) == turn_frames[i][index] &&
               w(record + 8) == (index == i ? 0x8000u : 0u);
  }
  static const unsigned rows[] = {0x1fb8, 0x1fc0, 0x1fc8},
                        frames[3][4] = {{13, 32, 52, 72}, {15, 23, 0, 0}, {6, 18, 24, 38}};
  for (unsigned i = 0; i < 3; i++)
    if (m->motion.offset == w(r + rows[i]) && m->sequence_offset == w(r + rows[i] + 4)) {
      if (!((i == 0 && (state == 0 || state == 0x500 || state == 0x800)) || (i == 1 && state == 0x700) ||
            (i == 2 && state == 0x600)))
        return 0;
      const unsigned n = i == 1 ? 2u : 4u, index = o->record_index;
      return index < n && h(record) == frames[i][index] &&
             w(record + 8) == (i == 0 && index == 2 ? 0x8000u : 0u);
    }
  return 0;
}

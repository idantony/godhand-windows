/* Actual R802 EM3A MD0 attack local4 selects SES8:5. Retain the
 * original sampled PCM, authored duplicate age and emitted SEQ owner. */
static int r802_md0_attack5_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                  const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !gh_r802_take19_binding(&m->b) || w(model->root.bytes + 0x564) != 0x23a ||
      !v->source_owner || v->direct_request || v->part_index != -1 || v->requested_bank != 8 ||
      v->info.bank != 8 || v->requested_program != 4 ||
      (v->info.program != 4 && v->info.program != 5) || v->variants != 1)
    return 0;
  /*se/em3a.ses local4 owns both native random variants. */
  const unsigned alternate = (unsigned)v->info.program - 4;
  const uint32_t descriptor[] = {((unsigned)v->info.program << 16) | 8u,
                                 0x022a0003u + alternate,
                                 0x250,
                                 0x200000,
                                 0x7f007f,
                                 0x5a0040,
                                 0xc8ff38,
                                 0x60000,
                                 alternate ? 0x10085u : 0x10185u,
                                 0x400,
                                 0xffff,
                                 0};
  const uint32_t pcm[] = {alternate ? 0x3000u : 0x25b0u, 0x2b11, 0x5fcb80ff, 0};
  if (memcmp(v->descriptor, descriptor, 48) || (sample && memcmp(sample, pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  if (w(p + 0x2f4) != 0x11500u || p[0x17c3] || m->flags || m->start_frame_bits || m->blend_frames != 10 ||
      !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) || !o || o->model != model || o->resource != r ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_bank != 1 || o->bank != 1 || o->source_program != 4 || o->program != 4 || o->source_flags ||
      o->variations || v->request_key != &m->pending_sound)
    return 0;
  static const unsigned rows[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++)
    if (m->motion.offset == w(r + rows[i]) &&
        (m->sequence_offset == w(r + rows[i] + 4) || m->sequence_offset == w(r + rows[i] + 8)))
      return 1;
  return 0;
}
/* EM3A recovery sequences select bank 1 programs10,11 and16 in SES bank8.
 * Authenticate the literal original descriptor and sample before finite PCM. */
static int r802_recovery_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                               const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !gh_r802_take19_binding(&m->b) || !v->source_owner || v->part_index != -1 ||
      v->variants || v->direct_request || v->requested_bank != 8 || v->info.bank != 8 ||
      (v->requested_program != 10 && v->requested_program != 11 && v->requested_program != 16) || v->info.program != v->requested_program)
    return 0;
  const unsigned cue = v->requested_program;
  const uint8_t *d = v->descriptor;
  const uint32_t descriptor[] = {(cue << 16) | 8u, 0x022b0000u | (cue == 16 ? 12u : cue - 1),
                                 0x00000255,       0x00200000,
                                 0x007d007d,       0x005a0040,
                                 0x0064ff38,       0x00030000,
                                 0x00010085,       0x00000400,
                                 0x0000ffff,       0};
  const uint32_t samples[] = {cue == 10 ? 0xfe60u : cue == 11 ? 0x11d00u : 0x18b70u, 0x00002b11, 0x5fcb80ff, 0};
  if (memcmp(d, descriptor, 48) || (sample && memcmp(sample, samples, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const uint8_t *p = model->root.bytes;
  const unsigned state = h(p + 0x2f4);
  if ((state != 0x6b00 && state != 0x6c00) || p[0x2f6] != 1 || p[0x2f7] || p[0x17c3] > 1 ||
      m->start_frame_bits || m->blend_frames != 10 || m->flags != 2u * p[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || !o || o->model != model ||
      o->resource != e->resource.bytes || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_bank != 1 || o->bank != 1 ||
      o->source_program != (int)cue || o->program != (int)cue || o->source_flags || o->variations ||
      v->request_key != &m->pending_sound)
    return 0;
  const unsigned dep = w(p + 0x564);
  if (dep == 0x242 || dep == 0x243)
    return cue == 11 && gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x36b8);
  for (unsigned i = 0; i < (state == 0x6c00 ? 6u : 5u); i++) {
    const unsigned row = state == 0x6c00 ? default_6c_rows[i] : default_6b_row(i);
    if (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, row))
      return cue == 10 ? (row == 0x3c4 || row == 0x3d4 || row == 0x3ec) :
             cue == 11 ? (row == 0x3cc || row == 0x3dc) : (state == 0x6c00 && row == 0x3e4);
  }
  return 0;
}

/* MD0 row 50C starts the grab with SEQ 1/6, SES 8/6 and sample 5. */
static int r802_grab_voice(const struct voice *v, const gh_sequence_sound_proof *o, const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !gh_r802_short_lender(model) || !v->source_owner || v->part_index != -1 ||
      v->variants != 1 || v->direct_request || v->requested_bank != 8 || v->info.bank != 8 ||
      v->requested_program != 6 || (v->info.program != 6 && v->info.program != 7))
    return 0;
  const unsigned alternate = v->info.program == 7;
  const uint32_t descriptor[] = {alternate ? 0x00070008u : 0x00060008u,
                                 alternate ? 0x022a0006u : 0x022a0005u,
                                 0x250,
                                 0x00200000,
                                 0x007f007f,
                                 0x005a0040,
                                 0x00c8ff38,
                                 0x00060000,
                                 alternate ? 0x00010085u : 0x00010185u,
                                 0x400,
                                 0xffff,
                                 0};
  const uint32_t samples[] = {alternate ? 0x45c0u : 0x3890u, 0x2b11, 0x5fcb80ff, 0};
  if (memcmp(v->descriptor, descriptor, 48) || (sample && memcmp(sample, samples, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  return h(p + 0x2f4) == 0x4b00 && p[0x2f6] == 1 && !p[0x2f7] && p[0x17c3] <= 1 && !m->start_frame_bits &&
         m->blend_frames == 10 && m->flags == 2u * p[0x17c3] &&
         gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) && m->motion.offset == w(r + 0x50c) &&
         (m->sequence_offset == w(r + 0x510) || m->sequence_offset == w(r + 0x514)) && o &&
         o->model == model && o->resource == r && o->resource_bytes == e->resource.file_extent &&
         o->sequence_offset == m->sequence_offset && o->source_bank == 1 && o->bank == 1 &&
         o->source_program == 6 && o->program == 6 && !o->source_flags && !o->variations &&
         v->request_key == &m->pending_sound;
}

/* 44CE48 assigns slots in load order. Resolve the live dependency at
 * birth. A finite voice retains its own descriptor during retirement. */
static int registered_sequence_bank(const struct voice *v)
{
  if (!v->model || !v->model->enemy_entry || !v->model->root.bytes || v->model->root.size < 0x568 ||
      v->requested_bank <= 0 || v->requested_bank != v->info.bank)
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_enemy_entry *e = v->model->enemy_entry;
  int32_t bank = -1;
  return e->b.banks && !gh_enemy_se_resolve_002cb418(e->b.banks, w(v->model->root.bytes + 0x564), &bank) &&
         bank == v->requested_bank;
}

/* EM3A selects one of two SES variants for local 4 and local 6.
 * A strike and a grab share the same bank and sample directory. */
static int em3a_melee_sample(const struct voice *v, const uint8_t *sample)
{
  const int program = v->info.program, request = v->requested_program;
  if (!v->source_owner || v->direct_request || v->part_index != -1 || v->variants != 1 ||
      !registered_sequence_bank(v) || (request != 4 && request != 6) ||
      (program != request && program != request + 1))
    return 0;
  const uint32_t offsets[] = {0x25b0, 0x3000, 0x3890, 0x45c0};
  const uint32_t descriptor[] = {((unsigned)program << 16) | (uint16_t)v->info.bank,
                                 0x022a0003u + (unsigned)(program - 4),
                                 0x250,
                                 0x200000,
                                 0x7f007f,
                                 0x5a0040,
                                 0xc8ff38,
                                 0x60000,
                                 (program & 1) ? 0x10085u : 0x10185u,
                                 0x400,
                                 0xffff,
                                 0};
  const uint32_t pcm[] = {offsets[program - 4], 0x2b11, 0x5fcb80ff, 0};
  return !memcmp(v->descriptor, descriptor, sizeof(descriptor)) &&
         (!sample || !memcmp(sample, pcm, sizeof(pcm)));
}

static int em3a_strike_voice(const struct voice *v, const gh_sequence_sound_proof *o, const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !gh_r802_take19_binding(&m->b) || w(model->root.bytes + 0x564) != 0x23a ||
      !em3a_melee_sample(v, sample))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  if (w(p + 0x2f4) != 0x11500u || p[0x17c3] || m->flags || m->start_frame_bits || m->blend_frames != 10 ||
      !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) || !o || o->model != model || o->resource != r ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_bank != 1 || o->bank != 1 || o->source_program != v->requested_program ||
      o->program != v->requested_program || o->source_flags || o->variations ||
      v->request_key != &m->pending_sound)
    return 0;
  return gh_md0_attack_row(r, e->resource.file_extent, m->motion.offset, m->sequence_offset,
                           GH_MD0_FIVE_WAY) != 0;
}

/* EM3A recovery sequences select bank 1 programs 10, 11 and 16 in the assigned bank.
 * Authenticate the literal original descriptor and sample before finite PCM. */
static int r802_recovery_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                               const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !gh_r802_take19_binding(&m->b) || !v->source_owner || v->part_index != -1 ||
      v->variants || v->direct_request || !registered_sequence_bank(v) ||
      (v->requested_program != 10 && v->requested_program != 11 && v->requested_program != 16) || v->info.program != v->requested_program)
    return 0;
  const unsigned cue = v->requested_program;
  const uint8_t *d = v->descriptor;
  const uint32_t descriptor[] = {(cue << 16) | (uint16_t)v->info.bank, 0x022b0000u | (cue == 16 ? 12u : cue - 1),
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

/* MD0 row 50C starts the grab with SEQ 1/6 and the same local 6 variants. */
static int r802_grab_voice(const struct voice *v, const gh_sequence_sound_proof *o, const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !gh_r802_short_lender(model) || v->requested_program != 6 ||
      !em3a_melee_sample(v, sample))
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

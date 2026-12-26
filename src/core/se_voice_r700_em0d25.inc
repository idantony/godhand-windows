/*2276B0 own MD1/25 rows retain the original registered EM0D local SES.
 *Capture once at the literal SEQ call; subsequent PCM/duplicates preserve
 *the source epoch even after the action changes. */
static int r700_em0d25_finite_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                    const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !gh_r700_em0d25_owner(&m->b) || m->b.model != model || !v->source_owner ||
      v->direct_request || v->part_index != -1 || v->requested_bank <= 0 ||
      v->requested_bank != v->info.bank || (v->requested_program != 4 && v->requested_program != 6) ||
      (v->requested_program == 4 ? (v->variants != 1 || v->info.program < 4 || v->info.program > 5)
                                 : (v->variants || v->info.program != 6)))
    return 0;
  const unsigned slot = (unsigned)v->info.program - 4;
  static const uint32_t descriptors[3][11] = {{0x022a0003u, 0x250u, 0x00200000u, 0x007d007du, 0x005a0040u,
                                               0, 0x00060000u, 0x00010185u, 0x400u, 0xffffu, 0},
                                              {0x022a0004u, 0x250u, 0x00200000u, 0x007d007du, 0x005a0040u,
                                               0, 0x00060000u, 0x00010085u, 0x400u, 0xffffu, 0},
                                              {0x002a0005u, 0x250u, 0x00200000u, 0x007d007du, 0x005a0040u,
                                               0, 0x00060000u, 0x00010085u, 0x400u, 0xffffu, 0}};
  static const uint32_t pcm[3][4] = {{0x9ef0u, 0x2b11u, 0x5fcb80ffu, 0},
                                     {0xa690u, 0x2b11u, 0x5fcb80ffu, 0},
                                     {0xb620u, 0x2b11u, 0x5fcb80ffu, 0}};
  if (slot > 2 || w(v->descriptor) != ((uint32_t)v->info.program << 16 | (uint16_t)v->info.bank) ||
      memcmp(v->descriptor + 4, descriptors[slot], 44) || (sample && memcmp(sample, pcm[slot], 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  if (!o || h(p + 0x2f4) != 0x2500 || p[0x2f7] || p[0x17c3] > 1 || !h(p + 0x54a) ||
      v->request_key != &m->pending_sound || !m->bound || !m->complete || !m->sequence_valid ||
      m->start_frame_bits || m->flags != 2u * p[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(e, m, m->flags, 1, 0) || o->model != model || o->resource != r ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_bank != 1 || o->bank != 1 || o->source_program != v->requested_program ||
      o->program != v->requested_program || o->source_flags || o->variations || o->record_index)
    return 0;
  static const struct {
    uint16_t row;
    uint8_t phase, frame, program, blend;
  } records[] = {{0x1f10, 1, 15, 6, 10}, {0x1f18, 3, 7, 4, 3}, {0x1f34, 9, 9, 4, 3}};
  for (unsigned i = 0; i < 3; i++) {
    if (p[0x2f6] != records[i].phase || v->requested_program != records[i].program ||
        m->blend_frames != records[i].blend || m->motion.offset != w(r + records[i].row) ||
        m->sequence_offset != w(r + records[i].row + 4))
      continue;
    const size_t seq = m->sequence_offset, n = e->resource.file_extent;
    if (seq > n || n - seq < 32 || memcmp(r + seq, "SEQ\0", 4))
      return 0;
    const unsigned off = h(r + seq + 12), count = h(r + seq + 14);
    if (!count || off < 32 || off > n - seq || count > (n - seq - off) / 12)
      return 0;
    const uint8_t literal[12] = {records[i].frame, 0, records[i].program, 0, 0, 0, 0, 0, 1, 0, 0, 0};
    return !memcmp(r + seq + off, literal, 12) && !memcmp(m->pending_sound.sequence_record, literal, 12);
  }
  return 0;
}

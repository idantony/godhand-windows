/* EM79 22FEC0 third 17 clip: SEQ1A1740/1A1840 record6, CORE11C at32. */
static int r804_attack17_core11c_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                       const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || !gh_r804_entry_binding(&m->b) || m->b.model != model || model->part_count != 30 ||
      e->resource.file_extent != 2034944u || !v->source_owner || v->direct_request || v->part_index != -1 ||
      v->requested_bank || v->info.bank || v->requested_program != 0x11c || v->info.program != 0x11c ||
      v->variants)
    return 0;
  static const uint32_t parameters[] = {0x0100008e, 0x264,   0x220000, 0x6e006e, 0x5a0040, 0,
                                        0,          0x60005, 0,        0xffff,   0};
  static const uint32_t pcm[] = {0xcde10, 0x3e80, 0x5fc080ff, 0};
  if (w(v->descriptor) != 0x011c0000u || memcmp(v->descriptor + 4, parameters, 44) ||
      (sample && memcmp(sample, pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  if (!o || w(p + 0x2f4) != 0x11700u || p[0x17c3] > 1 || h(p + 0x424) ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || m->blend_frames != 3 ||
      m->flags != 2u * p[0x17c3] || v->request_key != &m->pending_sound ||
      m->motion.offset != w(r + 0x2054) ||
      (m->sequence_offset != w(r + 0x2058) && m->sequence_offset != w(r + 0x205c)) || o->model != model ||
      o->resource != r || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->record_index != 6 || o->source_flags ||
      o->variations || o->bank || o->program != 0x11c || o->source_bank || o->source_program != 0x11c)
    return 0;
  const size_t at = m->sequence_offset, n = e->resource.file_extent;
  if (at > n || n - at < 32 || w(r + at) != 0x00514553u || h(r + at + 14) != 11)
    return 0;
  const size_t off = h(r + at + 12) + 6u * 12u;
  if (off > n - at || n - at - off < 12)
    return 0;
  const uint8_t *cue = r + at + off;
  return h(cue) == 32 && h(cue + 2) == 0x11c && !w(cue + 4) && !w(cue + 8) &&
         !memcmp(cue, m->pending_sound.sequence_record, 12);
}

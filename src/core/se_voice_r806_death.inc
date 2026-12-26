/* Original EM56 death338/340: literal COREB4 at27/17.
 * Existing finite PCM engine captures the registered source epoch once;
 * queued voices never require the later HP, AI phase or C1 again. */
static int em56_death_b4_finite(const struct voice *v, const gh_sequence_sound_proof *origin,
                                const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_late_boss *b = model ? gh_late_take_profile(model) : NULL;
  if (!b || b->dependency != 0x256 || !model->work || model->work->room != 0x806 || v->direct_request ||
      v->part_index != -1 || v->requested_bank || v->info.bank || v->requested_program != 0xb4 ||
      v->info.program != 0xb4 || v->variants)
    return 0;
  static const uint32_t descriptor[12] = {0x00b40000u, 0x0420006cu, 0x25au,    0x200000u,
                                          0x640064u,   0x5a0040u,   0x80ff80u, 0x10000u,
                                          0x60005u,    0x301u,      0xffffu,   0};
  for (unsigned i = 0; i < 12; i++)
    if (w(v->descriptor + 4 * i) != descriptor[i])
      return 0;
  if (sample &&
      (w(sample) != 0xe6d0u || w(sample + 4) != 16000u || w(sample + 8) != 0x5fc080ffu || w(sample + 12)))
    return 0;
  if (v->registered_finite_voice)
    return v->finite_source_known && v->finite_source.owner;
  const gh_actor_motion *m = model->motion_owner;
  if (!origin || !m || !gh_late_bound_death(m) || v->request_key != &m->pending_sound ||
      origin->model != model || origin->source_bank || origin->bank || origin->source_program != 0xb4 ||
      origin->program != 0xb4 || origin->source_flags || origin->variations || origin->record_index ||
      origin->resource != m->b.resource || origin->resource_bytes != m->b.resource_bytes ||
      origin->sequence_offset != m->sequence_offset)
    return 0;
  const unsigned row = m->motion.offset == w(m->b.resource + 0x338) ? 0x338 : 0x340;
  const uint8_t *seq = m->b.resource + m->sequence_offset;
  if (m->sequence_offset > m->b.resource_bytes || m->b.resource_bytes - m->sequence_offset < 44 ||
      memcmp(seq, "SEQ\0", 4) || h(seq + 12) != 32 || h(seq + 14) != 1)
    return 0;
  const uint8_t literal[12] = {(uint8_t)(row == 0x338 ? 27 : 17),  0, 0xb4, 0, 0, 0, 0, 0, 0,
                               (uint8_t)(row == 0x338 ? 0x80 : 0), 0, 0};
  return !memcmp(seq + 32, literal, 12) && !memcmp(m->pending_sound.sequence_record, literal, 12);
}

/* Original MD2 locomotion CORE AA maps to its own EM0D local17.
 * Preserve the actual SES descriptor, actor bank and finite PCM lifecycle. */
static int r702_md2_turn_local17(const struct voice *v, const gh_sequence_sound_proof *o,
                                 const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || !gh_r702_md2_binding(&m->b) || m->b.model != model || !v->source_owner ||
      v->direct_request || v->part_index != -1 || v->variants || v->requested_bank < 1 ||
      v->requested_bank != v->info.bank || v->requested_program != 17 || v->info.program != 17)
    return 0;
  static const uint32_t descriptor[11] = {0x021f000c, 0x23c,   0x200000, 0x5a005a, 0x5a0040, 0x80ff80,
                                          0x70000,    0x50005, 0x300,    0xffff,   0};
  static const uint32_t pcm[4] = {0x5be0, 16000, 0x5fcb80ff, 0};
  if (w(v->descriptor) != ((17u << 16) | (uint16_t)v->info.bank) ||
      memcmp(v->descriptor + 4, descriptor, sizeof descriptor) ||
      (sample && memcmp(sample, pcm, sizeof pcm)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  unsigned state = h(p + 0x2f4), phase = p[0x2f6], mirror = p[0x17c3];
  if (!o || mirror > 1 || p[0x2f7] > 2 || h(p + 0x424) || m->start_frame_bits || m->flags != 2u * mirror ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || v->request_key != &m->pending_sound ||
      o->model != model || o->resource != r || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_bank || o->source_program != 0xaa ||
      o->source_flags || o->variations || o->bank != 1 || o->program != 17)
    return 0;
  static const struct {
    unsigned state, row, blend;
  } clips[] = {{0, 0x830, 10},      {0x300, 0x830, 10}, {0x500, 0x830, 10}, {0x600, 0x840, 10},
               {0x1300, 0x840, 10}, {0x700, 0x838, 10}, {0x900, 0x84c, 10}, {0x900, 0x854, 10},
               {0x800, 0x85c, 5},   {0x800, 0x864, 5}, {0x4c00,0xc78,3}};
  int pair = 0;
  for (unsigned i = 0; i < sizeof clips / sizeof *clips; i++)
    if (state == clips[i].state && (state==0x4c00?phase==5:(phase >= 1 && phase <= 3 && (state || phase == 3))) &&
        m->blend_frames == clips[i].blend && m->motion.offset == w(r + clips[i].row) &&
        m->sequence_offset == w(r + clips[i].row + 4))
      pair = 1;
  if (!pair)
    return 0;
  gh_sequence_sound_proof actual;
  const uint8_t *record = m->pending_sound.sequence_record;
  return gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) &&
         actual.record_index == o->record_index && actual.sequence_offset == o->sequence_offset &&
         h(record + 2) == 0xaa && !w(record + 4) && !w(record + 8);
}

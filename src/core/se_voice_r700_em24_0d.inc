/* Original216760 literal sounds, with independent EM24 SES and CORE PCM.
 * Birthday uses the actual pending SEQ; finite playback keeps only its
 *registered source/handle/epoch, never a newly selected AI/C1 or live HP. */
/* Original427F00 owns precisely local6@5 and CORE8F@19. */
static int r700_em24_29_sound_birth(const gh_actor_model *model, const gh_sequence_sound_proof *o,
                                    const void *key)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || !o || !gh_r700_em24_0c_owner(&m->b) || !gh_r202_escort29_clip(model, &e->object.view) ||
      w(model->root.bytes + 0x2f4) != 0x12900 || key != &m->pending_sound || o->model != model ||
      o->resource != e->resource.bytes || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_flags || o->variations)
    return 0;
  const uint8_t *r = m->pending_sound.sequence_record;
  const unsigned bank = o->record_index ? 0 : 1, program = o->record_index ? 0x8f : 6,
                 frame = o->record_index ? 19 : 5;
  return o->record_index <= 1 && o->source_bank == bank && o->source_program == program &&
         o->bank == (int)bank && o->program == (int)program && h(r) == frame && h(r + 2) == program &&
         !w(r + 4) && w(r + 8) == bank;
}
static int r700_em24_0d_sound_birth(const gh_actor_model *model, const gh_sequence_sound_proof *o,
                                    const void *key)
{
  if(r700_em24_29_sound_birth(model,o,key))return 1;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || !o || !gh_r700_em24_0c_owner(&m->b) || key != &m->pending_sound || m->b.model != model ||
      o->model != model || o->resource != e->resource.bytes ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      !m->bound || !m->complete || !m->sequence_valid || m->start_frame_bits || m->blend_frames != 3 ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || m->flags != 2u * model->root.bytes[0x17c3] ||
      o->source_flags || o->variations)
    return 0;
  const uint8_t *p = model->root.bytes, *r = m->b.resource, *record = m->pending_sound.sequence_record;
  if (h(p + 0x2f4) != 0xd00 || p[0x2f7] || p[0x2f6] > 7 || w(record + 4))
    return 0;
  static const struct {
    uint16_t row, frame, program;
    uint8_t index, bank;
  } rows[] = {{0x164c, 2, 0x8e, 0, 0},  {0x164c, 2, 6, 1, 1},     {0x1658, 6, 4, 0, 1},
              {0x1658, 8, 0x82, 1, 0},  {0x1658, 13, 0x82, 2, 0}, {0x1658, 18, 0x82, 3, 0},
              {0x1658, 23, 0x82, 4, 0}, {0x1658, 28, 0x82, 5, 0}, {0x1658, 33, 0x82, 6, 0},
              {0x1658, 39, 0x87, 7, 0}, {0x1658, 39, 6, 8, 1},    {0x1658, 44, 0x8e, 9, 0},
              {0x15c4, 1, 0xae, 0, 0}};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++) {
    const unsigned row = rows[i].row;
    const int phase = row == 0x164c   ? (p[0x2f6] == 3 || p[0x2f6] == 6)
                      : row == 0x1658 ? (p[0x2f6] == 5 || p[0x2f6] == 6)
                                      : p[0x2f6] == 7;
    if (!phase || o->record_index != rows[i].index || o->source_bank != rows[i].bank ||
        o->source_program != rows[i].program || h(record) != rows[i].frame ||
        h(record + 2) != rows[i].program || w(record + 8) != rows[i].bank ||
        m->motion.offset != w(r + row) ||
        (m->sequence_offset != w(r + row + 4) && (row != 0x164c || m->sequence_offset != w(r + row + 8))))
      continue;
    if (rows[i].program == 0xae)
      return !o->bank && gh_actor_sequence_core_footstep_base(o) == o->program;
    return o->bank == rows[i].bank && o->program == (int16_t)rows[i].program;
  }
  return 0;
}
static int r700_em24_0d_voice_live(const struct voice *v)
{
  const gh_actor_model *m = v->model;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  return v->registered_em24_0d && v->r700_em24_0d_handle && v->finite_source_known && v->source_owner &&
         !v->direct_request && v->part_index == -1 && e && m == &e->initialize.model.model && m->work &&
         m->work->room == 0x700 && e->b.work == m->work && e->handle == v->r700_em24_0d_handle &&
         e->request.object_kind == 0x276 && e->request.dependency_kind == 0x224 &&
         !e->request.dependency_flags && e->request.entry_number >= 3 && e->request.entry_number <= 6 &&
         !e->request.flags && !e->request.appearance && m->part_count == 30 &&
         (gh_enemy_entry_model_has_registered_resource(m) || gh_enemy_entry_model_has_marked_resource(m)) &&
         e->resource.bytes == v->sequence_resource && e->resource.file_extent == 5777856u &&
         same_finite_source(&e->resource.source, &v->finite_source);
}
static int r700_em24_0d_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                              const uint8_t *sample)
{
  const unsigned base = (unsigned)v->requested_program, selected = (unsigned)v->info.program;
  const int local = base == 4 || base == 6;
  if (v->direct_request || v->part_index != -1 || !v->source_owner ||
      (local ? (v->requested_bank <= 0 || v->requested_bank != v->info.bank ||
                (base == 4 ? (v->variants != 1 || selected < 4 || selected > 5)
                           : (v->variants || selected != 6)))
             : (v->requested_bank || v->info.bank || v->variants || selected != base)))
    return 0;
  static const struct {
    uint16_t program;
    uint64_t hash;
    uint32_t pcm[4];
  } profiles[] = {{4, UINT64_C(0xed401101fc7fd458), {0x2980, 0x2b11, 0x5fcb80ff, 0}},
                  {5, UINT64_C(0x6e80306633116438), {0x3190, 0x2b11, 0x5fcb80ff, 0}},
                  {6, UINT64_C(0xf9843ef0a0b814d1), {0x39f0, 0x2b11, 0x5fcb80ff, 0}},
                  {0x82, UINT64_C(0xb170add9e500380c), {0xa3bc0, 0x3e80, 0x5fc080ff, 0}},
                  {0x87, UINT64_C(0x0c35c7af4193d21a), {0xa1ed0, 0x3e80, 0x5fc080ff, 0}},
                  {0x8f, UINT64_C(0x5c7ef7dd2ec4953e), {0x92400, 0x4650, 0x5fc080ff, 0}},
                  {0x8e, UINT64_C(0x7cec6230372c7280), {0x57420, 0x3e80, 0x5fc080ff, 0}},
                  {0xae, UINT64_C(0xf3ace97749d8b408), {0x9a790, 0x36b0, 0x5fc080ff, 0}},
                  {0xaf, UINT64_C(0x9a2c52240882a51f), {0x9ff70, 0x36b0, 0x5fc080ff, 0}},
                  {0xb2, UINT64_C(0x9df7c12dd1c7545c), {0x99ee0, 0x36b0, 0x5fc080ff, 0}},
                  {0xb8, UINT64_C(0x0462b72c997cce10), {0x9e000, 0x36b0, 0x5fc080ff, 0}},
                  {0xbb, UINT64_C(0x3143a01ed35574b5), {0x9c240, 0x36b0, 0x5fc080ff, 0}}};
  unsigned which = 0;
  for (; which < sizeof(profiles) / sizeof(*profiles); which++)
    if (profiles[which].program == selected)
      break;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ v->descriptor[i]) * UINT64_C(1099511628211);
  if (which == sizeof(profiles) / sizeof(*profiles) ||
      w(v->descriptor) != ((selected << 16) | (uint16_t)v->info.bank) || hash != profiles[which].hash ||
      (sample && memcmp(sample, profiles[which].pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return r700_em24_0d_voice_live(v);
  return o && r700_em24_0d_sound_birth(v->model, o, v->request_key);
}

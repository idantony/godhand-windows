/* Entry, locomotion and grab sequences share the attack bank. Local
 * cues 4..6 have different descriptors and sample offsets for the escort. */
static int r805_combat_sample(const struct voice *v, const uint8_t *sample, unsigned family,
                              unsigned selected)
{
  static const struct {
    unsigned family, program;
    uint32_t descriptor[11], sample[4];
  } sounds[] = {
      {0,
       4,
       {0x22a0003u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0x0u, 0x60000u, 0x10185u, 0x400u, 0xffffu,
        0x0u},
       {0xb1c0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {0,
       5,
       {0x22a0004u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0x0u, 0x60000u, 0x10085u, 0x400u, 0xffffu,
        0x0u},
       {0xb790u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {0,
       6,
       {0x2a0005u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0x0u, 0x60000u, 0x10085u, 0x400u, 0xffffu,
        0x0u},
       {0xc060u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {0,
       17,
       {0x21e000au, 0x23cu, 0x200000u, 0x5a005au, 0x5a0040u, 0x80ff80u, 0x70000u, 0x50005u, 0x300u, 0xffffu,
        0x0u},
       {0x5be0u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
      {1,
       4,
       {0x22a0003u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0x0u, 0x60000u, 0x10185u, 0x400u, 0xffffu,
        0x0u},
       {0xbbd0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1,
       5,
       {0x22a0004u, 0x250u, 0x200000u, 0x730073u, 0x5a0040u, 0x0u, 0x60000u, 0x10085u, 0x400u, 0xffffu,
        0x0u},
       {0xc660u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1,
       6,
       {0x22a0005u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0x0u, 0x60000u, 0x10085u, 0x400u, 0xffffu,
        0x0u},
       {0xd040u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1,
       17,
       {0x223000au, 0x23cu, 0x200000u, 0x5a005au, 0x5a0040u, 0x80ff80u, 0x70000u, 0x50005u, 0x300u, 0xffffu,
        0x0u},
       {0x5be0u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
      {2,
       130,
       {0x20b0055u, 0x246u, 0x200000u, 0x410041u, 0x5a0040u, 0x80ff80u, 0x0u, 0x4u, 0x301u, 0xffffu, 0x0u},
       {0xa3bc0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {2,
       132,
       {0x20b0057u, 0x246u, 0x200000u, 0x5a005au, 0x5a0040u, 0x800080u, 0x0u, 0x4u, 0x301u, 0xffffu, 0x0u},
       {0xa49a0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {2,
       133,
       {0x20b0058u, 0x246u, 0x200000u, 0x460046u, 0x5a0040u, 0x80ff80u, 0x0u, 0x4u, 0x301u, 0xffffu, 0x0u},
       {0xa2f60u, 0x3e80u, 0x5fc080ffu, 0x0u}}};
  unsigned ix;
  for (ix = 0; ix < sizeof(sounds) / sizeof(sounds[0]); ix++)
    if (sounds[ix].family == family && sounds[ix].program == selected)
      break;
  if (ix == sizeof(sounds) / sizeof(sounds[0]) ||
      w(v->descriptor) != (selected << 16 | (uint16_t)v->info.bank) ||
      memcmp(v->descriptor + 4, sounds[ix].descriptor, 44) ||
      (sample && memcmp(sample, sounds[ix].sample, 16)))
    return 0;
  return 1;
}
/*Native R805 EM4F21A538: original1F4C/1EF0/1F00 and their
 *rank5 SEQs. Authenticate actor family before the retained-voice fast path:
 *other actors can share SES envelopes without sharing their SYS PCM. */
static int r805_attack_voice(const struct voice *v, const gh_sequence_sound_proof *o, const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !model->work || model->work->room != 0x805 || e->b.work != model->work ||
      !gh_enemy_stage8_is_cem00_entry(&e->request, 0x805) || e->request.object_kind != 0x24f ||
      (e->request.dependency_kind != 0x24f && e->request.dependency_kind != 0x20c) ||
      model != &e->initialize.model.model || model->part_count != 33 ||
      model->root.bytes != e->object.view.bytes || !gh_enemy_entry_model_has_registered_resource(model) ||
      !e->resource.file_extent_known || e->resource.file_extent != 5173952u ||
      e->resource.file_extent > e->resource.size || !v->source_owner || v->direct_request ||
      v->part_index != -1 || v->requested_bank != v->info.bank)
    return 0;
  const unsigned base = (uint16_t)v->requested_program, selected = (uint16_t)v->info.program;
  const unsigned variants = base == 4 ? 1u : 0u, bank = v->info.bank > 0;
  const unsigned family = bank ? (e->request.dependency_kind == 0x24f ? 0u : 1u) : 2u;
  if (v->variants != variants || selected < base || selected > base + variants)
    return 0;
  if (!r805_combat_sample(v, sample, family, selected))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  if (w(p + 0x2f4) != 0x11500u || p[0x2f7] || p[0x17c3] > 1 || m->start_frame_bits ||
      m->blend_frames != 10 || m->flags != 2u * p[0x17c3] || m->b.model != model ||
      m->b.work != model->work || m->b.resource != r || m->b.resource_bytes != e->resource.file_extent ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || !o || v->request_key != &m->pending_sound ||
      o->model != model || o->resource != r || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_flags || o->variations ||
      o->program != (int16_t)base)
    return 0;
  const unsigned rows[] = {0x1f4c, 0x1ef0, 0x1f00};
  unsigned row = 0;
  for (unsigned i = 0; i < 3; i++)
    if (m->motion.offset == w(r + rows[i]) &&
        (m->sequence_offset == w(r + rows[i] + 4) || m->sequence_offset == w(r + rows[i] + 8)))
      row = rows[i];
  if (!row)
    return 0;
  gh_sequence_sound_proof actual;
  const uint8_t *record = m->pending_sound.sequence_record;
  if (!gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) ||
      actual.record_index != o->record_index || w(record + 4))
    return 0;
  if (base == 17)
    return e->request.dependency_kind == 0x20c && !h(p + 0x424) && !o->source_bank &&
           o->source_program == 0xaa && o->bank == 1 && h(record + 2) == 0xaa && !w(record + 8);
  return (unsigned)o->source_bank == bank && (unsigned)o->bank == bank &&
         o->source_program == (int16_t)base && h(record + 2) == base && w(record + 8) == bank;
}
